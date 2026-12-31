import subprocess
import serial
import time

lastVolume = -1
lastSong = ""
lastArtist = ""
lastStatus = ""
lastSongCheck = time.time()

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

    # Gets current Mac volume
    result = subprocess.run(
        ["osascript", "-e", "output volume of (get volume settings)"], capture_output=True, text=True)

    # Tests if the volume has changed since the last check and sends to arduino
    try:
        currentVolume = int(result.stdout.strip())

        if currentVolume != lastVolume:
            arduino.write(f"VOL:{currentVolume}\n".encode())
            lastVolume = currentVolume

    except ValueError:
        print("Could not read Mac volume")

    # Checks Spotify's song every 2 seconds
    if time.time() - lastSongCheck >= 2:
        # Gets currrent song and artist from Spotify and sends to the arduino
        result = subprocess.run(["osascript", "-e", 'tell application "Spotify" to name of current track'], capture_output=True, text=True )
        currentSong = result.stdout.strip()

        result = subprocess.run(["osascript", "-e", 'tell application "Spotify" to artist of current track'], capture_output=True, text=True)
        currentArtist = result.stdout.strip()

        # Checks if the song has changed and sends the new song to the arduino
        if currentSong != lastSong:
            arduino.write(f"SONG:{currentSong}\n".encode())
            lastSong = currentSong

        # Checks if the artist has changed and sends the new artist to the arduino
        if currentArtist != lastArtist:
            arduino.write(f"ARTIST:{currentArtist}\n".encode())
            lastArtist = currentArtist

        lastSongCheck = time.time()

# Checks Spotify playback status
    result = subprocess.run(
        ["osascript", "-e", 'tell application "Spotify" to player state as string'],
        capture_output=True,
        text=True
    )

    status = result.stdout.strip()

    if status == "playing" and lastStatus != "playing":
        arduino.write("STATUS:PLAYING\n".encode())
        lastStatus = "playing"

    elif (status == "paused" or status == "stopped") and lastStatus != status:
        arduino.write("STATUS:PAUSED\n".encode())
        lastStatus = status

    time.sleep(0.1)
