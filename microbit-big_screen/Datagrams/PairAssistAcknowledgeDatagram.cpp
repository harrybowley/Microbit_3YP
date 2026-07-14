#include "PairAssistAcknowledgeDatagram.h"

PairAssistAcknowledgeDatagram::PairAssistAcknowledgeDatagram(bool confirmed)
    : PairAcknowledgeDatagram(confirmed) {}

PairAssistAcknowledgeDatagram::PairAssistAcknowledgeDatagram(std::vector<uint8_t>& b, int startIndex)
    : PairAcknowledgeDatagram(b, startIndex) {}