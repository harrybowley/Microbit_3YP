#script to read commands from serial connection and simulate a gamepad from them

#commands are in the form:
#
# bA 0              | button A is released
# bA 1              | button A is pressed
#                   | similar for other buttons
#
# jX [-100,100]     | joystick position on the x axis, in range -100 to 100
# jY                | similar on Y axis

#note that an emulated gamepad may not work in browser for security reasons
# for this use you should use --mode wasd


import keyboard as kb   #for emulating key presses
import vgamepad as vg   #for emulating gamepad
import argparse         #for parsing command line arguments for port and mode
import sys              #for exit
import serial           #for reading the serial connection

#parse command line arguments:
parser = argparse.ArgumentParser(description="A script to read serial input and emulate a controller from it")
parser.add_argument("--mode", help="wasd: map to keyboard | gamepad: map to gamepad (gamepad may not work if not on windows)", default="wasd")
parser.add_argument("--port", help="The port of the Micro:bit to read. Windows will likely look like 'COM7'. Linux will look like '/dev/ttyACM0'.", default="COM7")

args = parser.parse_args()

if args.mode != "wasd" and args.mode != "gamepad":
    print("Error: invalid mode")
    sys.exit()

#setup serial connection:
ser = serial.Serial(args.port, 115200, timeout=1)

#create gamepad object and initialise joystick position:
if args.mode == "gamepad":
    gp = vg.VDS4Gamepad()
    jX=jY=0
    DEADZONE = 0 #most games have gamepad deadzone built-in
    BUTTON_A = vg.DS4_BUTTONS.DS4_BUTTON_CROSS
    BUTTON_B = vg.DS4_BUTTONS.DS4_BUTTON_SQUARE
    BUTTON_C = vg.DS4_BUTTONS.DS4_BUTTON_CIRCLE
else:
    DEADZONE = 20 #near-required to hold a neutral position
    BUTTON_A = "Z"
    BUTTON_B = "X"
    BUTTON_C = "`"

#emulate the command sent when in --mode gamepad
def handleGamepadCommand(cmd, val):
    global jX, jY
    match cmd:
        #handle button presses and releases:
        case "bA":
            if val==1:
                gp.press_button(BUTTON_A)
            else:
                gp.release_button(BUTTON_A)
        case "bB":
            if val==1:
                gp.press_button(BUTTON_B)
            else:
                gp.release_button(BUTTON_B)
        case "bC":
            if val==1:
                gp.press_button(BUTTON_C)
            else:
                gp.release_button(BUTTON_C)
        #handle joystick movements:
        case "jX":
            #update our store of jX
            #and then update our emulation of combined joystick
            if abs(val)<DEADZONE:
                val=0
            jX = val/100 #[-100,100] -> [-1...1]
            gp.left_joystick_float(jX, jY)
        case "jY":
            #update our store of jY
            #and then update our emulation of combined joystick
            if abs(val)<DEADZONE:
                val=0
            jY = val/100 #[-100,100] -> [-1...1]
            gp.left_joystick_float(jX,jY)
    gp.update() #update the gamepad emulator

#emulate the command sent when in --mode wasd
def handleWasdCommand(cmd, val):
    match cmd:
        #handle button presses and releases:
        case "bA":
            if val==1:
                kb.press(BUTTON_A)
            else:
                kb.release(BUTTON_A)
        case "bB":
            if val==1:
                kb.press(BUTTON_B)
            else:
                kb.release(BUTTON_B)
        case "bC":
            if val==1:
                kb.press(BUTTON_C)
            else:
                kb.release(BUTTON_C)
        #handle "joystick" movements:
        #will hold a cardinal direction if there is any value above DEADZONE in that direction
        #and release it otherwise
        case "jX":
            if val>DEADZONE: #holding right
                kb.press("d") #press right
                kb.release("a") #release left
            elif val<-DEADZONE: #vice versa
                kb.press("a")
                kb.release("d")
            else: #holding nothing so release both
                kb.release("d, a")
        case "jY":
            if val>DEADZONE: #holding down
                kb.press("s") #press down
                kb.release("w") #release up
            elif val<-DEADZONE: #vice versa
                kb.press("w")
                kb.release("s")
            else: #holding nothing so release both
                kb.release("w, s")



#loop forever reading the serial and handling the command sent:
while True:
    line = ser.readline().decode(errors="ignore").strip() #read the line sent
    if line:

        lineParts = line.split() #split by spaces
        #print debug lines and continue:
        if (lineParts[0]=="DEBUG"):
            print(line)
            continue
        #all lines should be cmd, val pairs
        #so ignore if not:
        if len(lineParts)!=2:
            continue

        cmd, val = lineParts
        val = int(val)

        if args.mode=="gamepad":
            handleGamepadCommand(cmd, val)
        else:
            handleWasdCommand(cmd, val)
