/*
Conflict-free file that any file in the Big Screen can include
It contains some constants used across them
And includes MicroBit.h

In libraries/codal-microbit-v2/inc/MicroBitRadio.h
MICROBIT_RADIO_MAX_PACKET_SIZE should be set to 250
For correct and efficient packet fragmentation
*/

#ifndef BIG_SCREEN_CONSTANTS_H
#define BIG_SCREEN_CONSTANTS_H


#include "MicroBit.h" //for uint8_t

//Addressing targets:
static const uint8_t TARGET_USER = 0;
static const uint8_t TARGET_CONTROLLER = 1;
static const uint8_t TARGET_ALL_SCREENS = 2;

//Packet types:
static const int LAYER_NONE = 255;
static const int LAYER_ADDRESSING = 0;

static const int TYPE_IMAGE_BROADCAST = 1;
static const int TYPE_PAIR_REQUEST = 2;
static const int TYPE_PAIR_ACKNOWLEDGE = 3;
static const int TYPE_PAIR_ASSIST = 4;
static const int TYPE_PAIR_ASSIST_ACKNOWLEDGE = 5;
static const int TYPE_PAIR_COMPLETE = 6;
static const int TYPE_USER_REQUEST = 7;
static const int TYPE_USER_UPDATE = 8;
static const int TYPE_ALLOW_PAIRING = 9;

#endif