/**
 * The main file for a Snake game that uses a Big Screen
 */

#include "BigScreenCommons.h"

#include "BigScreen.h"
#include <queue>

//store in FLASH memory:
const uint8_t HAPPY_MAP[] __attribute__ ((aligned (4))) = { 0xff, 0xff, 5, 0, 5, 0, 0, 255, 0, 255, 0, 0, 255, 0, 255, 0, 0, 0, 0, 0, 0, 255, 0, 0, 0, 255, 0, 255, 255, 255, 0};
MicroBitImage HAPPY((ImageData*)HAPPY_MAP);
const uint8_t SAD_MAP[] __attribute__ ((aligned (4))) = { 0xff, 0xff, 5, 0, 5, 0, 0, 255, 0, 255, 0, 0, 255, 0, 255, 0, 0, 0, 0, 0, 0, 0, 255, 255, 255, 0, 255, 0, 0, 0, 255};
MicroBitImage SAD((ImageData*)SAD_MAP);


MicroBit uBit;
BigScreen bigScreen(&uBit);

//set constants:
const uint8_t BODY_BRIGHTNESS = 20;
const uint8_t HEAD_BRIGHTNESS = 255;
const uint8_t APPLE_BRIGHTNESS = 80;

const int MAX_APPLE_ATTEMPTS = 100;

const uint8_t STATE_CLEAR = 0;
const uint8_t STATE_STARTED = 1;
const uint8_t STATE_PLAYING = 2;
const uint8_t STATE_ENDED = 3;


//apples:
const uint8_t numApples = 3;
std::pair<uint8_t,uint8_t> apples[numApples];
int applesCollected=0;

//queue of snake segments:
std::queue<std::pair<uint8_t,uint8_t>> snake;
//back is the head of the snake, front is the tail

//initialise properties:
uint8_t state = STATE_CLEAR;
uint8_t snakeDirection = 10; //no direction
uint8_t pressedDirection = 10; //no direction

int frameTime = 500; //ms between frames
const int MIN_FRAME_TIME = 150;
const int DELTA_FRAME_TIME = 25;

/**
 * called when the screen is completely filled with snake!
 * displays HAPPY for 3s
 * then clears the screen and Big Screen
 * waits 1s
 * and resets, allowing pairing again on the Big Screen
 */
void youWin(){
    state = STATE_ENDED;
    uBit.display.image.paste(HAPPY);
    uBit.sleep(3000);
    uBit.display.clear();
    bigScreen.image.clear();
    bigScreen.sendImage();
    uBit.sleep(1000);
    state = STATE_CLEAR;
    bigScreen.allowPairing(true);
}

/**
 * called when the snake crashes
 * displays SAD for 3s
 * scrolls the number of apples collected across the LEDs
 * then clears the screen and Big Screen
 * waits 1s
 * and resets, allowing pairing again on the Big Screen
 */
void youLose(){
    state = STATE_ENDED;
    uBit.display.image.paste(SAD);
    uBit.sleep(3000);
    uBit.display.scroll(applesCollected);
    uBit.display.clear();
    bigScreen.image.clear();
    bigScreen.sendImage();
    uBit.sleep(100);
    state = STATE_CLEAR;
    bigScreen.allowPairing(true);
}

/**
 * returns whether an apple may be places at the coords
 * apples cannot be placed where there is no screen
 * or where there is already an apple or snake part
 */
bool appleCanBeHere(uint8_t x, uint8_t y){
    //if valid
    if (!bigScreen.getPixelValid(x,y)){return false;}
    //and if not occupied
    if (bigScreen.image.getPixelValue(x,y)!=0){return false;}
    //then
    return true;
}

/**
 * Generate a new apple
 * reduces frameTime by DELTA_FRAME_TIME, speeding up the game
 * generates an apple with a random location
 * if the location check fails MAX_APPLE_ATTEMPTS times
 * then scans across every pixel until a valid location is found
 * or all pixels are full -> youWin()
 */
void newApple(uint8_t index){
    if (frameTime<MIN_FRAME_TIME){frameTime-=DELTA_FRAME_TIME;}
    uint8_t x = -1;
    uint8_t y = -1;
    int attempts=0;
    while (attempts<MAX_APPLE_ATTEMPTS && !appleCanBeHere(x,y)){
        x = random(bigScreen.getWidth());
        y = random(bigScreen.getHeight());
        attempts++;
    }
    if (!appleCanBeHere(x,y)){
        //failed at random, so just try every pixel
        for (x=0;x<bigScreen.getWidth();x++){
            for (y=0;y<bigScreen.getHeight();y++){
                if (appleCanBeHere(x,y)){
                    apples[index].first = x;
                    apples[index].second = y;
                    bigScreen.image.setPixelValue(x,y,APPLE_BRIGHTNESS);
                    return;
                }
            }
        }
        //there are no available spaces for apples
        youWin();
        return;
    }
    apples[index].first = x;
    apples[index].second = y;
    bigScreen.image.setPixelValue(x,y,APPLE_BRIGHTNESS);
}

/**
 * if there is an apple at the location of the snake head
 * then a new apple is generated and returns true
 * otherwise returns false
 */
bool eatApple(std::pair<uint8_t,uint8_t> head){
    for (int i=0;i<numApples;i++){
        std::pair<uint8_t,uint8_t> apple = apples[i];
        if (apple==head){
            applesCollected++;
            newApple(i);
            return true;
        }
    }
    return false;
}

/**
 * moves the snake in the given direction
 * by changing the head to a body and making a new head in the new locatino
 * if no apple eaten, removes the tail of the snake
 * checks for collision and calls youLose() if crash
 */
void move(uint8_t dir){
    std::pair<uint8_t,uint8_t> newHead = snake.back();
    //change the old head into a body:
    bigScreen.image.setPixelValue(newHead.first, newHead.second, BODY_BRIGHTNESS);
    //add the new head to the snake:
    switch (dir){
        case 0:
            //up
            newHead.second -= 1;
            break;
        case 1:
            //right
            newHead.first += 1;
            break;
        case 2:
            //down
            newHead.second += 1;
            break;
        case 3:
            //left
            newHead.first -= 1;
            break;
        default:
            break;
    }
    //remove the old tail if no apple eaten:
    if (!eatApple(newHead)){
        std::pair<uint8_t,uint8_t> tail = snake.front();
        bigScreen.image.setPixelValue(tail.first, tail.second, 0);
        snake.pop();
    }
    //check for collision:
    if (!bigScreen.getPixelValid(newHead.first, newHead.second)){
        youLose();
        return;
    }
    if (bigScreen.image.getPixelValue(newHead.first, newHead.second) == BODY_BRIGHTNESS){
        youLose();
        return;
    }

    snake.push(newHead);
    bigScreen.image.setPixelValue(newHead.first, newHead.second, HEAD_BRIGHTNESS);
}

//make the snake but don't start looping yet
//when player presses a direction the game will begin
/**
 * resets properties
 * creates the snake in a random position but doesn't start moving yet
 * when player presses a direction the game will begin
 */
void startGame(){
    uBit.display.print("S"); //S for Start

    bigScreen.allowPairing(false); //forbid Screen from pairing during play
    bigScreen.requestUpdate(); //update screen size and shape
    uBit.sleep(50); //wait for update response

    uBit.display.clear();
    bigScreen.image.clear();


    //make random coords for snake start:
    uint8_t x = -1;
    uint8_t y = -1;
    while (!bigScreen.getPixelValid(x,y)){
        x = random(bigScreen.getWidth());
        y = random(bigScreen.getHeight());
    }

    //assign coords to snake:
    std::pair<uint8_t,uint8_t> head;
    head.first = x;
    head.second = y;

    //empty snake and give it the new head:
    while(!snake.empty()){snake.pop();}
    snake.push(head);

    bigScreen.image.setPixelValue(x,y,HEAD_BRIGHTNESS);

    //generate initial apples:
    for (int i=0;i<numApples;i++){
        newApple(i);
    }

    snakeDirection = 10; //no direction
    state = STATE_STARTED; //ready to play
    applesCollected = 0; //reset score
    bigScreen.sendImage();
}

//if ready for start, sets up new game
void onButtonAB(MicroBitEvent e){
    if (state==STATE_CLEAR){
        startGame();
    }
}

//sets direction from snakes current direction and pressed button
void handleButton(uint8_t dir){
    if (snakeDirection==10){pressedDirection=dir;} else{
        pressedDirection = (snakeDirection + dir)%4;
    }
    if (state==STATE_STARTED){state = STATE_PLAYING;}
}

//turn snake left
void onButtonA(MicroBitEvent e){
    handleButton(3);
}

//turn snake right
void onButtonB(MicroBitEvent e){
    handleButton(1);
}

/**
 * main loop
 * sets up properties
 * and then loops forever
 * when state is STATE_PLAYING:
 * sleeps for frameTime,
 * then moves the snake in the current direction
 * and sends the image to the Big Screen
 */
int main()
{
    uBit.init();
    uBit.seedRandom();

    uBit.display.setDisplayMode(DISPLAY_MODE_GREYSCALE);

    uBit.messageBus.listen(MICROBIT_ID_BUTTON_A, MICROBIT_BUTTON_EVT_CLICK, onButtonA);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_B, MICROBIT_BUTTON_EVT_CLICK, onButtonB);
    uBit.messageBus.listen(MICROBIT_ID_BUTTON_AB, MICROBIT_BUTTON_EVT_CLICK, onButtonAB);

    bigScreen.init();
    bigScreen.allowPairing(true);

    while (true){
        if (state==STATE_ENDED){
            bigScreen.image.clear();
            bigScreen.sendImage();
            bigScreen.requestUpdate();
        }
        uBit.sleep(200);
        while (state==STATE_PLAYING){
            uBit.sleep(frameTime);
            snakeDirection = pressedDirection;
            move(snakeDirection);
            bigScreen.sendImage();
        }
    }

    release_fiber();
}