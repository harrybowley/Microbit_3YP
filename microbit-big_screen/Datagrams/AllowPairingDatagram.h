#ifndef ALLOW_PAIRING_DATAGRAM_H
#define ALLOW_PAIRING_DATAGRAM_H

#include "GenericDatagram.h"

class AllowPairingDatagram : public GenericDatagram{
    protected:
        bool allow;
    public:
        //for turning the properties into sendable data:
        AllowPairingDatagram(bool allow);
        //for turning received data into properties:
        AllowPairingDatagram(std::vector<uint8_t>& b, int startIndex);

        //for getting the properties from received data:
        bool getAllowed();

        //for sending data
        void fillData(std::vector<uint8_t>& b, int startIndex) override;
};

#endif