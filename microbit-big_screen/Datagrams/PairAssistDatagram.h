#ifndef PAIR_ASSIST_DATAGRAM_H
#define PAIR_ASSIST_DATAGRAM_H

#include "GenericDatagram.h"
#include "PairRequestDatagram.h"

class PairAssistDatagram : public PairRequestDatagram{
    public:
        //for turning the properties into sendable data:
        PairAssistDatagram(uint8_t direction);
        //for turning received data into properties:
        PairAssistDatagram(std::vector<uint8_t>& b, int startIndex);
};

#endif