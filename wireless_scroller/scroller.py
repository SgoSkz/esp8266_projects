import serial
from pynput import mouse as ms

mouse = ms.Controller()

serial = serial.Serial(port="/dev/ttyUSB0", baudrate=115200)
while 1:
    out = str(serial.readline(), "utf-8").strip()
    print(out)
    if ("Counter" in out):
        print("Counter clockwise")
        mouse.scroll(0, 1)
    else:
        print("Clockwise")
        mouse.scroll(0, -1)
