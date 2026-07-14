#include "AllowPairingDatagram.h"

AllowPairingDatagram::AllowPairingDatagram(bool allow)
    : GenericDatagram(nullptr, LAYER_NONE, 1), allow(allow) {}

//constructor to reconstruct a received GenericDatagram 
AllowPairingDatagram::AllowPairingDatagram(std::vector<uint8_t>& b, int startIndex)
    : allow(b[startIndex]){
        fillPayload(b, startIndex, 1);
    }

bool AllowPairingDatagram::getAllowed(){return allow;}

void AllowPairingDatagram::fillData(std::vector<uint8_t>& b, int startIndex){
    b[startIndex] = allow;
    GenericDatagram::fillData(b,startIndex);
}
