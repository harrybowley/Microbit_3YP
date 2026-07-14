#ifndef FRAGMENTER_H
#define FRAGMENTER_H

#include "BigScreenConstants.h"
#include <map>
#include <vector>
#include "Defragger.h"

/**
 * Class to fragment data into packets that fit the MTU of the Micro:bit
 * and reconstruct them on receipt
 * 
 * Register a handler to be called when a messaged has been reconstructed with listen(handler)
 * The handler retrieves data with getData(event.value)
 */
class Fragmenter{
    protected:
        std::map<uint8_t, Defragger> defrags; //list of active defraggers for concurrent receipts
        MicroBit* uBit; //the uBit for access to messageBus

    public:
        Fragmenter(MicroBit* uBit); //constructor sets up messageBus listener

        //register handler onDefrag:
        void listen(void (*handler)(codal::Event));
        template <typename T>
        void listen(T *object, void (T::*handler)(codal::Event));

        std::vector<uint8_t> getData(int id); //called by user to retrieve defragmented data
        //split the data into packets of size maxPacketSize (or MICROBIT_RADIO_MAX_PACKET_SIZE, whichever is lower)
        //and send them individually   
        static void fragmentAndSend(MicroBit* uBit, std::vector<uint8_t>& data, int maxPacketSize);


        void onData(MicroBitEvent e); //called by messageBus, moves to defrag
        void defrag(PacketBuffer b); //passes packet to the defragger collecting that ID

        void onTimeout(MicroBitEvent e); //called by messageBus when a defragger times out, kills it
        static const int DEFRAG_TIMEOUT = 46730; //event ID for defrag timeout
};

//registers a handler onDefrag, which calls the handler function on the given object
template <typename T>
void Fragmenter::listen(T *object, void (T::*handler)(codal::Event)){
    uBit->messageBus.listen(MICROBIT_ID_RADIO, MICROBIT_RADIO_EVT_DATAGRAM, this, &Fragmenter::onData);
    uBit->messageBus.listen(Defragger::DEFRAG_FINISHED, MICROBIT_EVT_ANY, object, handler);
}

#endif