import subprocess
import serial
import time

lastVolume = -1

arduino = serial.Serial('/dev/cu.usbmodem101', 115200, timeout=1)
time.sleep(2)

while arduino.is_open:
    message = arduino.readline().decode("utf-8").strip()

    if message == "PLAYPAUSE":
        subprocess.run(["osascript", "-e", 'tell application "Spotify" to playpause'])

    if message == "NEXT":
        subprocess.run(["osascript", "-e", 'tell application "Spotify" to next track'])

    if message == "VOLUME UP":
        subprocess.run(["osascript", "-e", 'set volume output volume (output volume of (get volume settings) + 6.25)'])
    elif message == "VOLUME DOWN":
        subprocess.run(["osascript", "-e", 'set volume output volume (output volume of (get volume settings) - 6.25)'])

    #if message:
    #    print("Arduino sent:", message)

    result = subprocess.run(["osascript", "-e", "output volume of (get volume settings)"], capture_output=True, text=True)

    try:
        currentVolume = int(result.stdout.strip())

        if currentVolume != lastVolume:
            arduino.write(f"VOL:{currentVolume}\n".encode())
            lastVolume = currentVolume
            #print("Mac volume:", currentVolume)

    except ValueError:
        print("Could not read Mac volume")

    time.sleep(0.1)
