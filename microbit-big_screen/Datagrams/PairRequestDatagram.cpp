#include "PairRequestDatagram.h"

PairRequestDatagram::PairRequestDatagram(uint8_t direction)
    : GenericDatagram(nullptr, LAYER_NONE, 1), direction(direction) {}

PairRequestDatagram::PairRequestDatagram(std::vector<uint8_t>& b, int startIndex)
        : direction(b[startIndex]){
    fillPayload(b, startIndex, 1);
}

uint8_t PairRequestDatagram::getDirection(){return direction;}

void PairRequestDatagram::fillData(std::vector<uint8_t>& b, int startIndex){
    b[startIndex] = direction;
    GenericDatagram::fillData(b,startIndex);
}
