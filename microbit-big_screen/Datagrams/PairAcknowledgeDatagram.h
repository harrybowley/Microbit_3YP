#ifndef PAIR_ACKNOWLEDGE_DATAGRAM_H
#define PAIR_ACKNOWLEDGE_DATAGRAM_H

#include "GenericDatagram.h"

class PairAcknowledgeDatagram : public GenericDatagram{
    protected:
        bool confirmed;
    public:
        //for turning the properties into sendable data:
        PairAcknowledgeDatagram(bool confirmed);
        //for turning received data into properties:
        PairAcknowledgeDatagram(std::vector<uint8_t>& b, int startIndex);

        //for getting the properties from received data:
        bool getConfirmed();

        //for sending data
        void fillData(std::vector<uint8_t>& b, int startIndex) override;
};

#endif