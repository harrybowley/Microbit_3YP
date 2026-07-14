#ifndef ADDRESSING_DATAGRAM_H
#define ADDRESSING_DATAGRAM_H

#include "GenericDatagram.h"


/**
 * A datagram with a target and sender
 * that contains an application packet
 */
class AddressingDatagram : public GenericDatagram{
    protected:
        uint8_t target;
        uint8_t sender;

    public:
        //for turning properties into sendable data:
        AddressingDatagram(uint8_t target, uint8_t sender, uint8_t type, GenericDatagram* payload);
        //for turning received data into properties:
        AddressingDatagram(std::vector<uint8_t>& b, int startIndex);

        //for getting the properties from received data:
        uint8_t getTarget();
        uint8_t getSender();

        void fillData(std::vector<uint8_t>& b, int startIndex) override;
};

#endif