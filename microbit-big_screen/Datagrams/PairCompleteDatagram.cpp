#include "PairCompleteDatagram.h"

PairCompleteDatagram::PairCompleteDatagram(uint8_t id, int8_t xOff, int8_t yOff)
    : GenericDatagram(nullptr, LAYER_NONE, 3), id(id), xOff(xOff), yOff(yOff) {}

PairCompleteDatagram::PairCompleteDatagram(std::vector<uint8_t>& b, int startIndex)
        : id(b[startIndex]), xOff(b[startIndex+1]), yOff(b[startIndex+2]) {
    fillPayload(b, startIndex, 3);
}

uint8_t PairCompleteDatagram::getID(){return id;}
int8_t PairCompleteDatagram::getXOff(){return xOff;}
int8_t PairCompleteDatagram::getYOff(){return yOff;}

void PairCompleteDatagram::fillData(std::vector<uint8_t>& b, int startIndex){
    b[startIndex] = id;
    b[startIndex+1] = xOff;
    b[startIndex+2] = yOff;
    GenericDatagram::fillData(b,startIndex);
}
