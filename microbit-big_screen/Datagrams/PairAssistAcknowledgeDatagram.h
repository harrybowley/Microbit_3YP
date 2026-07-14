#ifndef PAIR_ASSIST_ACKNOWLEDGE_DATAGRAM_H
#define PAIR_ASSIST_ACKNOWLEDGE_DATAGRAM_H

#include "GenericDatagram.h"
#include "PairAcknowledgeDatagram.h"

class PairAssistAcknowledgeDatagram : public PairAcknowledgeDatagram{
    public:
        //for turning the properties into sendable data:
        PairAssistAcknowledgeDatagram(bool confirmed);
        //for turning received data into properties:
        PairAssistAcknowledgeDatagram(std::vector<uint8_t>& b, int startIndex);
};

#endif