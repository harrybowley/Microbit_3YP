#include "UserUpdateDatagram.h"

UserUpdateDatagram::UserUpdateDatagram(uint8_t width, uint8_t height, BitArray2D& sscreens)
    : GenericDatagram(nullptr, LAYER_NONE, 2+sscreens.getSize()), width(width), height(height), screens(sscreens) {}

UserUpdateDatagram::UserUpdateDatagram(std::vector<uint8_t>& b, int startIndex) 
        : width(b[startIndex]), height(b[startIndex+1]), screens(BitArray2D(width, height, b, startIndex+2)) {
    fillPayload(b, startIndex, 2+screens.getSize());
}


uint8_t UserUpdateDatagram::getWidth(){return width;}
uint8_t UserUpdateDatagram::getHeight(){return height;}
BitArray2D UserUpdateDatagram::getScreens(){return screens;}

void UserUpdateDatagram::fillData(std::vector<uint8_t>& b, int startIndex){
    b[startIndex] = width;
    b[startIndex+1] = height;
    std::vector<uint8_t> bits = screens.getArray();
    memcpy(&b[startIndex+2], bits.data(), screens.getSize());
    GenericDatagram::fillData(b,startIndex);
}
