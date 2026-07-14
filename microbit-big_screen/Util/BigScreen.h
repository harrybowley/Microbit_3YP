#ifndef BIG_SCREEN_H
#define BIG_SCREEN_H


#include "BigScreenCommons.h"

/**
 * A class to provide an interface for a Big Screen
 * Use the provided functions to communicate with and control a Big Screen
 */
class BigScreen{
    protected:
        MicroBit* uBit;
        Fragmenter fragger;


    public:
        MicroBitImage image; //this image should be treated like uBit.display.image
        uint8_t widthInMicrobits;
        uint8_t heightInMicrobits;
        BitArray2D screens; //shows which spots in the Screen are filled and which are empty

        BigScreen(MicroBit* uBit);

        void init();
        void sendImage(); //update the BigScreen to whatever is in image
        int getWidth(); //in pixels
        int getHeight(); //in pixels
        bool getPixelValid(uint8_t x, uint8_t y); //invalid if out of bounds or no device on this spot

        void onDefrag(MicroBitEvent e); //for receiving messages from the Screen
        void requestUpdate(); //to request an update on the Screen's size and shape
        void allowPairing(bool allow); //to forbid/allow new pairing for the Screen
};

#endif