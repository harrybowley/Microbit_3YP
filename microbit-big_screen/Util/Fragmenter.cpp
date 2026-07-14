#include "Fragmenter.h"

//listen for defragger timeouts
Fragmenter::Fragmenter(MicroBit* uBit) : uBit(uBit){
    uBit->messageBus.listen(DEFRAG_TIMEOUT, MICROBIT_EVT_ANY, this, &Fragmenter::onTimeout);
}

//register handler on messageBus for DEFRAG_FINISHED event
//and ourself on messageBus for radio received
void Fragmenter::listen(void (*handler)(codal::Event)){
    uBit->messageBus.listen(MICROBIT_ID_RADIO, MICROBIT_RADIO_EVT_DATAGRAM, this, &Fragmenter::onData);
    uBit->messageBus.listen(Defragger::DEFRAG_FINISHED, MICROBIT_EVT_ANY, handler);
}

//handle radio event
void Fragmenter::onData(MicroBitEvent e){
    PacketBuffer b = uBit->radio.datagram.recv();
    defrag(b);
}

//kill a timed out defragger
void Fragmenter::onTimeout(MicroBitEvent e){
    if (defrags.find(e.value)==defrags.end()){
        //defragger is already killed
        return;
    }
    if (defrags.find(e.value)->second.isWaitingToGiveData()){
        //it has finished collecting packets
        //has sent a DEFRAG_FINISHED event
        //and is waiting in the queue to deliver its data
        //so don't kill it yet
        //it will be auto-killed when data retrieved
        return;
    }
    defrags.erase(e.value);
}

/**
 * Make a defragger for this collection
 * Or pass it to the relevant existing defragger
 * 
 * Set a timeout timer for this defragger
 */
void Fragmenter::defrag(PacketBuffer b){
    int id = b[0];
    if (defrags.find(id)!=defrags.end()){
        //defragger exists
        defrags.find(id)->second.defrag(b);
        return;
    }
    //defragger doesn't exist yet
    defrags.emplace(id,b);
    //timeout after 2 seconds, erasing the defragger:
    system_timer_event_after(2000, DEFRAG_TIMEOUT, id);
}

//return the defragmented data with this id
//and kill that defragger
std::vector<uint8_t> Fragmenter::getData(int id){
    if (defrags.find(id)==defrags.end()){
        //this id does not exist
        return {};
    }
    std::vector<uint8_t> data = defrags.find(id)->second.getData();
    defrags.erase(id);
    return data;
}

/**
 * Splits the data into packets of size maxPacketSize (or MICROBIT_RADIO_MAX_PACKET_SIZE, whichever is lower)
 * and sends them over the radio
 */
void Fragmenter::fragmentAndSend(MicroBit* uBit, std::vector<uint8_t>& data, int maxPacketSize){
    maxPacketSize = max(maxPacketSize, MICROBIT_RADIO_MAX_PACKET_SIZE-3);
    int id = microbit_random(255); //collection ID
    int total = (data.size()-1)/maxPacketSize +1; //total packets needed
    int remainder = data.size()%maxPacketSize; //size of final packet
    int seqNum = 0;
    for (;seqNum<total-1;seqNum++){ //for each packet until last
        //make and send this packet
        PacketBuffer b(maxPacketSize+3);
        b[0] = id;
        b[1] = seqNum;
        b[2] = total;
        memcpy(&b[3], &data[seqNum*maxPacketSize],maxPacketSize);

        uBit->radio.datagram.send(b);
    }
    if (remainder==0){return;} //all data sent
    //send the rest of the data in one packet
    PacketBuffer b(remainder+3);
    b[0] = id;
    b[1] = seqNum;
    b[2] = total;
    memcpy(&b[3], &data[seqNum*maxPacketSize],remainder);
    uBit->radio.datagram.send(b);
}