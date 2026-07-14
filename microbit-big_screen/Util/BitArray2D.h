#ifndef BIT_ARRAY_2D_H
#define BIT_ARRAY_2D_H

#include "BigScreenConstants.h"
#include <vector>

/**
 * A bit-packed array of booleans
 */
class BitArray2D{
    public:
        uint8_t width; 
        uint8_t height;
        std::vector<uint8_t> arr;

        BitArray2D(uint8_t width, uint8_t height); //Construct an empty BitArray
        BitArray2D(uint8_t width, uint8_t height, std::vector<uint8_t> arr); //fill the bitArray with these values
        BitArray2D(uint8_t width, uint8_t height, std::vector<uint8_t> arr, int startIndex); //fill the bitArray with these values from startIndex
        bool set(uint8_t x, uint8_t y, uint8_t value); //value should be 1 or 0, returns success
        bool get(uint8_t x, uint8_t y);
        std::vector<uint8_t> getArray(); //return the raw array
        int getSize(); //size in bytes of array

};

#endif