#ifndef USER_UPDATE_DATAGRAM_H
#define USER_UPDATE_DATAGRAM_H

#include "GenericDatagram.h"
#include "BitArray2D.h"

class UserUpdateDatagram : public GenericDatagram{
    protected:
        uint8_t width;
        uint8_t height;
        BitArray2D screens;

    public:
        //for turning the properties into sendable data:
        UserUpdateDatagram(uint8_t width, uint8_t height, BitArray2D& screens);
        //for turning received data into properties:
        UserUpdateDatagram(std::vector<uint8_t>& b, int startIndex);

        //for getting the properties from received data:
        uint8_t getWidth();
        uint8_t getHeight();
        BitArray2D getScreens();

        //for sending data
        void fillData(std::vector<uint8_t>& b, int startIndex) override;
};

#endif