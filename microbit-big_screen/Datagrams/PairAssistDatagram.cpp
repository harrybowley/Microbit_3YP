#include "PairAssistDatagram.h"

PairAssistDatagram::PairAssistDatagram(uint8_t direction)
    : PairRequestDatagram(direction) {}

PairAssistDatagram::PairAssistDatagram(std::vector<uint8_t>& b, int startIndex)
    : PairRequestDatagram(b, startIndex){}