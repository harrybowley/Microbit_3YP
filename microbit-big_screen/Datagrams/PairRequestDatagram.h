#ifndef PAIR_REQUEST_DATAGRAM_H
#define PAIR_REQUEST_DATAGRAM_H

#include "GenericDatagram.h"

class PairRequestDatagram : public GenericDatagram{
    protected:
        uint8_t direction;
    public:
        //for turning the properties into sendable data:
        PairRequestDatagram(uint8_t direction);
        //for turning received data into properties:
        PairRequestDatagram(std::vector<uint8_t>& b, int startIndex);

        //for getting the properties from received data:
        uint8_t getDirection();

        //for sending data
        void fillData(std::vector<uint8_t>& b, int startIndex) override;
};

#endif