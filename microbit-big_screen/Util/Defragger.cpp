#include "Defragger.h"


//Create this defragger and reconstruct this packet
Defragger::Defragger(PacketBuffer b){
    id = b[0];
    maxPacketSize = b.length()-3;
    int maxSize = maxPacketSize*b[2]; //payload size * num packets

    data.resize(maxSize);

    defrag(b);
}

//Add this packet to our reconstruction
void Defragger::defrag(PacketBuffer b){
    for (int i=0;i<b.length()-3;i++){
        data[maxPacketSize*b[1]+i] = b[i+3];
    }
    collected++;
    if (collected==b[2]){collectedAll();}
}

//sends a DEFRAG_FINISHED event
//sets waitingToGiveData
void Defragger::collectedAll(){
    MicroBitEvent(DEFRAG_FINISHED, id);
    waitingToGiveData=true; //don't kill me I'm queueing
}

//return the reconstructed data
std::vector<uint8_t> Defragger::getData(){return data;}

//"Don't kill me I'm waiting on the user"
bool Defragger::isWaitingToGiveData(){return waitingToGiveData;}