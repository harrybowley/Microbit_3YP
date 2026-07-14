#include "PairAcknowledgeDatagram.h"

PairAcknowledgeDatagram::PairAcknowledgeDatagram(bool confirmed)
    : GenericDatagram(nullptr, LAYER_NONE, 1), confirmed(confirmed) {}

PairAcknowledgeDatagram::PairAcknowledgeDatagram(std::vector<uint8_t>& b, int startIndex)
        : confirmed(b[startIndex]){
    fillPayload(b, startIndex, 1);
}

bool PairAcknowledgeDatagram::getConfirmed(){return confirmed;}

void PairAcknowledgeDatagram::fillData(std::vector<uint8_t>& b, int startIndex){
    b[startIndex] = confirmed;
    GenericDatagram::fillData(b,startIndex);
}
