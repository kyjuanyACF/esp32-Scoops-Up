/* 
  LILYGO Joystick + Ice Cream Instructions
  Joystick pins 39, 32, and 33 - Potentiometer is on pin 36
  Prints out X, Y, Z, pot values to Serial
  Shows game instructions on the display
*/

#include <TFT_eSPI.h>
TFT_eSPI tft = TFT_eSPI();

int xyzPins[] = {39, 32, 33};   // x, y, z(switch) pins
int potPin = 36;

// Ice cream colors 
uint16_t CREAM, PINK, BROWN, MINT, CHOCO, CONE, CHERRY;

void setup() {
  Serial.begin(9600);
  pinMode(xyzPins[2], INPUT_PULLUP);  // pullup resistor for switch

  tft.init();
  tft.setRotation(1);   // landscape, 240 x 135

  CREAM  = tft.color565(255, 245, 225);
  PINK   = tft.color565(255, 120, 170);
  BROWN  = tft.color565(110,  60,  40);
  MINT   = tft.color565(150, 230, 190);
  CHOCO  = tft.color565(120,  70,  40);
  CONE   = tft.color565(225, 170,  90);
  CHERRY = tft.color565(220,  30,  50);

  drawInstructions(); 
}

void loop() {
  int xVal = analogRead(xyzPins[0]);
  int yVal = analogRead(xyzPins[1]);
  int zVal = digitalRead(xyzPins[2]);
  int potVal = analogRead(potPin); // potentiometer value = analog data --> analogRead(pin#)
  Serial.printf("%d,%d,%d,%d", xVal, yVal, zVal, potVal);
  Serial.println();
  delay(100);
}

void drawInstructions() {
  tft.fillScreen(CREAM);

  //Title
  tft.setTextColor(PINK, CREAM);
  tft.drawString("Scoops Up!", 6, 6, 4);

  // Instructions
  tft.setTextColor(BROWN, CREAM);
  tft.drawString("Stick: move your cone", 8, 42, 2);
  tft.drawString("Knob: scoop speed",     8, 62, 2);
  tft.drawString("Click stick: start",    8, 82, 2);
  tft.setTextColor(PINK, CREAM);
  tft.drawString("Match the order ticket!", 8, 108, 2);

  //Icecreame
  tft.fillTriangle(204, 95, 232, 95, 218, 132, CONE);
  tft.fillCircle(218, 88, 13, CHOCO);
  tft.fillCircle(218, 70, 12, MINT);
  tft.fillCircle(218, 53, 12, PINK);
  tft.fillCircle(218, 39, 4, CHERRY);
}