// AUDIO BEGIN
#include <SD.h>
#define SD_ChipSelectPin 5
#include <TMRpcm.h>
#include <SPI.h>
TMRpcm tmrpcm;
// AUDIO END
//LED
#include <FastLED.h>
#define NUM_LEDS 4
#define DATA_LED 2
CRGB leds[NUM_LEDS];
//LED END
//PROX SENSOR
const int trigPin = 3;
const int echoPin = 4;
//PROX SENSOR END

float duration, distance;

void setup() {
  //AUDIO BEGIN
  tmrpcm.speakerPin = 9;
  //AUDIO END
  //PROX SENSOR 
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
  // PROX SENSOR END
  //LED
  FastLED.addLeds<NEOPIXEL, DATA_LED>(leds, NUM_LEDS);
  //LED END
}

void loop() {

  // PROX SENSOR
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = (duration*.0343)/2;
  Serial.print("Distance: ");
  Serial.println(distance);
  if(distance < 50){
  // LED BEGIN
    fill_solid(leds, NUM_LEDS, CRGB::Red);
    FastLED.show();
    tmrpcm.play("music");
  // LED END
  } else {
  fill_solid(leds, NUM_LEDS, CRGB::Black); // turn off
  FastLED.show();
}
  delay(100);
  // PROX SENSOR END

}