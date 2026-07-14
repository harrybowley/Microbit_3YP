An application to distribute a large image across multiple Micro:bits.
The files should be compiled with the Lancaster University Micro:bit CODAL toolchain, which can be found here: https://github.com/lancaster-university/microbit-v2-samples
Note that MICROBIT_RADIO_MAX_PACKET_SIZE in v2-samples/libraries/codal-microbit-v2/inc/MicroBitConfig.h should be changed to 250 from 32.

The hex files are included pre-compiled, to be uploaded directly to a Micro:bit.
One Micro:bit should run the Controller code; this is the controller of the screen array.
Others should run the Worker code; these display their section of the overall image.
The user program includes a game of Snake that interacts with the Big Screen.

To configure the screen use buttons A and B, and the logo and Ring 2 with capacitive touch, to select a direction to a neighbouring member of the screen.
Select the accompanying direction on the helping Micro:bit to complete the pairing.
In this way the devices know their location in the Big Screen to display the correct segment.