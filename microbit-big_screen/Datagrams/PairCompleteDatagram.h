#ifndef PAIR_COMPLETE_DATAGRAM_H
#define PAIR_COMPLETE_DATAGRAM_H

#include "GenericDatagram.h"

class PairCompleteDatagram : public GenericDatagram{
    protected:
        uint8_t id;
        int8_t xOff;
        int8_t yOff;

    public:
        //for turning the properties into sendable data:
        PairCompleteDatagram(uint8_t id, int8_t xOff, int8_t yOff);
        //for turning received data into properties:
        PairCompleteDatagram(std::vector<uint8_t>& b, int startIndex);

        //for getting the properties from received data:
        uint8_t getID();
        int8_t getXOff();
        int8_t getYOff();

        //for sending data
        void fillData(std::vector<uint8_t>& b, int startIndex) override;
};

#endif