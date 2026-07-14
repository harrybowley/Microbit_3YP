#include "ImageBroadcastDatagram.h"

ImageBroadcastDatagram::ImageBroadcastDatagram(uint16_t width, uint16_t height, uint8_t xOff, uint8_t yOff, uint8_t *bitmap)
    : GenericDatagram(nullptr, LAYER_NONE, (width*height + 6)), width(width), height(height), xOff(xOff), yOff(yOff), bitmap(bitmap){}

ImageBroadcastDatagram::ImageBroadcastDatagram(std::vector<uint8_t>& b, int startIndex)
        : xOff(b[startIndex]), yOff(b[startIndex+1]) {
    memcpy(&width, &b[startIndex+2], 2);
    memcpy(&height, &b[startIndex+4], 2);
    bitmap = &b[startIndex+6];
    fillPayload(b, startIndex, width*height +6);
}

uint16_t ImageBroadcastDatagram::getWidth(){return width;}
uint16_t ImageBroadcastDatagram::getHeight(){return height;}
int8_t ImageBroadcastDatagram::getXOff(){return xOff;}
int8_t ImageBroadcastDatagram::getYOff(){return yOff;}
uint8_t* ImageBroadcastDatagram::getBitmap(){return bitmap;}

void ImageBroadcastDatagram::fillData(std::vector<uint8_t>& b, int startIndex){
    b[startIndex] = xOff;
    b[startIndex+1] = yOff;
    memcpy(&b[startIndex+2],&width, 2);
    memcpy(&b[startIndex+4],&height, 2);
    memcpy(&b[startIndex+6],bitmap, width*height);
    GenericDatagram::fillData(b,startIndex);
}
