#include "BitArray2D.h"

//storage looks like this:
// 7,6,5,4,3,2,1,0   15,14,13,12,11,10,9,8
//where numbers represent the linear index
//which is width*y + x

BitArray2D::BitArray2D(uint8_t width, uint8_t height) : width(width), height(height){
    arr.resize((width*height+7)/8);
}

BitArray2D::BitArray2D(uint8_t width, uint8_t height, std::vector<uint8_t> arrr) : width(width), height(height), arr(arrr){}

BitArray2D::BitArray2D(uint8_t width, uint8_t height, std::vector<uint8_t> arrr, int startIndex) 
    : width(width), height(height), arr(arrr.begin()+startIndex, arrr.end()){}

bool BitArray2D::get(uint8_t x, uint8_t y){
    if (x>=width || y>=height){return false;}
    int index = width*y+x;
    return (arr[index/8] >> (index%8)) & 0x01;
}

bool BitArray2D::set(uint8_t x, uint8_t y, uint8_t val){
    if (x>=width || y>=height){return false;} //false if out of bounds, otherwise true
    int index = width*y+x;
    if (val){
        arr[index/8] = arr[index/8] | (0x01<<(index%8));
    } else{
        arr[index/8] = arr[index/8] & ~(0x01<<(index%8));
    }
    return true;
}

std::vector<uint8_t> BitArray2D::getArray(){
    return arr;
}

int BitArray2D::getSize(){return (width*height+7)/8;}
