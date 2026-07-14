#ifndef USER_REQUEST_DATAGRAM_H
#define USER_REQUEST_DATAGRAM_H

#include "GenericDatagram.h"

class UserRequestDatagram : public GenericDatagram{
    protected:
    public:
        //for turning the properties into sendable data:
        UserRequestDatagram();
        //for turning received data into properties:
        UserRequestDatagram(std::vector<uint8_t>& b, int startIndex);

        //for getting the properties from received data:

        //for sending data
        void fillData(std::vector<uint8_t>& b, int startIndex) override;
};

#endif