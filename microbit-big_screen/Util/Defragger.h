#ifndef DEFRAGGER_H
#define DEFRAGGER_H

#include "BigScreenConstants.h"
#include <vector>

/**
 * Class to reconstruct fragmented packets
 * For use with Fragmenter
 * 
 * Will reconstruct the data given to it, and riase a DEFRAG_FINISHED event when finished
 */
class Defragger{
    protected:
        int id;
        std::vector<uint8_t> data;
        int maxPacketSize;
        int collected=0;
        void collectedAll();
        bool waitingToGiveData = false;

    public:
        Defragger(PacketBuffer b);
        void defrag(PacketBuffer b); //called by Fragmenter with new data in this collection
        std::vector<uint8_t> getData(); //returns the reconstructed data
        static const int DEFRAG_FINISHED = 46731;
        bool isWaitingToGiveData(); //"Don't kill me I'm waiting on the user"
};

#endif