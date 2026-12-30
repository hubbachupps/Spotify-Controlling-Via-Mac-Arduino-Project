#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <SPI.h>

const int rotaryA = 2;
const int rotaryB = 3;
const int buttonPin = 7;

int AState;
int lastAState;
bool currentButtonState;
bool lastButtonState;

String songName = "";
String artistName = "";
String message = "";

int Volume = 8;
int Pauses = 0;

Adafruit_SSD1306 display(128, 64, &SPI, 9, 8, 10);

void setup() {
  Serial.begin(115200);

  pinMode(rotaryA, INPUT_PULLUP);
  pinMode(rotaryB, INPUT_PULLUP);
  pinMode(buttonPin, INPUT_PULLUP);

  lastAState = digitalRead(rotaryA);

  display.begin(SSD1306_SWITCHCAPVCC);
  display.clearDisplay();
  display.display();
}

void loop() {

  // Receives volume and song information from Python
  if (Serial.available() > 0) {
    message = Serial.readStringUntil('\n');
    message.trim();

    if (message.startsWith("VOL:")) {
      Volume = message.substring(4).toInt();
      Volume = constrain(Volume, 0, 100);
    }

    else if (message.startsWith("SONG:")) {
      songName = message.substring(5);
      songName.trim();
    }

    else if (message.startsWith("ARTIST:")) {
      artistName = message.substring(7);
      artistName.trim();

      // Displays song
      display.fillRect(0, 0, 128, 13, SSD1306_BLACK);
      display.setTextSize(1);
      display.setCursor(0, 0);
      display.print(songName);
      display.print(" by:");
      display.display();

      // Displays artist
      display.fillRect(0, 8, 128, 9, SSD1306_BLACK);
      display.setCursor(0, 8);
      display.setTextSize(1);
      display.print(artistName);
      display.display();
    }

    // Checks if the song has been resumed
    else if (message == "STATUS:PLAYING") {

      display.fillRect(0, 38, 128, 9, SSD1306_BLACK);
      display.setTextColor(SSD1306_WHITE);
      display.setTextSize(1);
      display.setCursor(0, 38);
      display.print("Song resumed ");
      display.fillTriangle(
        78, 38,
        78, 38 + 8,
        78 + 7, 42,
        SSD1306_WHITE
      );
      display.display();
      delay(1000);

      // After a second, outputs that the song is playing
      display.fillRect(0, 38, 128, 9, SSD1306_BLACK);
      display.setTextColor(SSD1306_WHITE);
      display.setTextSize(1);
      display.setCursor(0, 38);
      display.print("Song is playing ");
      display.fillTriangle(
        96, 38,
        96, 38 + 8,
        96 + 7, 42,
        SSD1306_WHITE
      );
      display.display();
    }

    // Checks if the song has been paused
    else if (message == "STATUS:PAUSED") {
      display.fillRect(0, 38, 128, 9, SSD1306_BLACK);
      display.setTextColor(SSD1306_WHITE);
      display.setTextSize(1);
      display.setCursor(0, 38);
      display.print("Song paused ");
      display.fillRect(70, 38, 3, 8, SSD1306_WHITE);
      display.fillRect(75, 38, 3, 8, SSD1306_WHITE);
      display.display();
    }

    // Updates the volume on the OLED
    display.fillRect(0, 21, 128, 14, SSD1306_BLACK);
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 21);
    display.print("VOLUME:");
    display.print(Volume);
    display.display();
  }

  // Rotary encoder code
  int currentAState = digitalRead(rotaryA);

  if (currentAState != lastAState) {
    if (digitalRead(rotaryB) != currentAState) {
      Volume = Volume + 6;
      Volume = constrain(Volume, 0, 100);
      Serial.println("VOLUME UP");
    }

    else {
      Volume = Volume - 6;
      Volume = constrain(Volume, 0, 100);
      Serial.println("VOLUME DOWN");
    }
    lastAState = currentAState;
  }

  // Button controls
  if (digitalRead(buttonPin) == LOW) {

    unsigned long pressStart = millis();

    delay(250);

    if (digitalRead(buttonPin) == LOW) {
      // Long press to skip song
      display.fillRect(0, 56, 128, 9, SSD1306_BLACK);
      display.setTextColor(SSD1306_WHITE);
      display.setTextSize(1);
      display.setCursor(0, 56);
      display.print("Song Skipped");
      Serial.println("NEXT");
      display.display();
      delay(1500);

      display.fillRect(0, 50, 128, 20, SSD1306_BLACK);
      display.display();

      while (digitalRead(buttonPin) == LOW) {
        delay(10);
      }
    }
    else {
      // Short press which resumes Spotify
      Serial.println("PLAYPAUSE");
    }
  }
}
