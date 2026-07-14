#ifndef GENERIC_DATAGRAM_H
#define GENERIC_DATAGRAM_H

#include "BigScreenConstants.h"
#include <vector>

/**
 * A generic datagram has header properties
 * A payload Type (or LAYER_NONE)
 * And a payload (another GenericDatagram, or nullptr)
 */
class GenericDatagram{
    protected:
        int size=1; //total size in bytes of header + payload + payloadType
        int headerLen=0; //size in bytes of header (not including payloadType)

        uint8_t payloadType=LAYER_NONE;
        GenericDatagram* payload=nullptr;
        bool cleanUp = false; //to track whether we need to delete a new payload in the destructor

        //to create the payload when reconstructing datagram from data
        void fillPayload(std::vector<uint8_t>& b, int startIndex, int headerLen);

    public:
        //for turning properties into sendable data:
        GenericDatagram(GenericDatagram *payload, uint8_t payloadType, int headerLen);
        //for turning received data into properties:
        GenericDatagram();


        //methods for getting the data:
        int getSize(); //size of this layer and all contained within
        int getHeaderLen(); //size of header properties (not including payloadType)
        uint8_t getPayloadType();
        GenericDatagram* getPayload();
        //fills property data into the given array from the startIndex:
        virtual void fillData(std::vector<uint8_t>& b, int startIndex);


        //Destructor to delete new Payload
        ~GenericDatagram();
};

#endif