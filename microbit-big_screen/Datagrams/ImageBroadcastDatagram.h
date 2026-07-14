#ifndef IMAGE_BROADCAST_DATAGRAM_H
#define IMAGE_BROADCAST_DATAGRAM_H

#include "GenericDatagram.h"

class ImageBroadcastDatagram : public GenericDatagram{
    protected:
        uint16_t width;
        uint16_t height;
        int8_t xOff;
        int8_t yOff;
        uint8_t* bitmap;
    public:
        //for turning the properties into sendable data:
        ImageBroadcastDatagram(uint16_t width, uint16_t height, uint8_t xOff, uint8_t yOff, uint8_t *bitmap);
        //for turning received data into properties:
        ImageBroadcastDatagram(std::vector<uint8_t>& b, int startIndex);

        //for getting the properties from received data:
        uint16_t getWidth();
        uint16_t getHeight();
        int8_t getXOff();
        int8_t getYOff();
        uint8_t* getBitmap();

        //for sending data
        void fillData(std::vector<uint8_t>& b, int startIndex) override;
};

#endif