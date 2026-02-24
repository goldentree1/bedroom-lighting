#include <Arduino.h>
#include <EEPROM.h>
#include <HardwareSerial.h>

struct Settings
{
  bool lampOn;
  int lampOnLastChange;
  int ledStripBrightness; // 0 - 255
  int ledStripBrightness2; // 0 - 255
  uint32_t sanity;
};

void setDefaultSettings(Settings *s)
{
  s->lampOn = false;
  s->ledStripBrightness = 0;
  s->ledStripBrightness2 = 0;
  s->sanity = 0xDEADBEEF;
}

void setLedStripBrightnessFromAnalog(int *setMe,int analogReading){
    // transform and invert: analog (1023 - 0) ==> digital (0 - 255).
    int brightness = 255 - map(analogReading, 0, 1023, 0, 255);

    // an attempt to stop PWM flickering with low analogue readings (doesnt work well tho lol)
    if (brightness >= 15)
      *setMe = brightness;
    if (brightness < 15 && *setMe == 2)
      *setMe = 2;
    if(brightness < 11)
      *setMe = 2;
    if (brightness < 10 && *setMe == 0)
      *setMe = 0;
    if (brightness < 5)
      *setMe = 0;
}

// settings storage object
Settings settings;

// inputs
int pin_lampButton = 2;
int pin_ledStripPotentiometer1 = A3;
int pin_ledStripPotentiometer2 = A4;
int pin_useLedStrip2Button = 13;
int pin_Microphone = A4;

// outputs
int pin_lampRelay = 12; // relay for main lamp
int pin_ledStripPWM = 9; // pwm for led strip (#1) brightness lvl
int pin_ledStripPWM2 = 10; // pwm for led strip (#2) brightness lvl

void setup()
{
  Serial.begin(9600);

  Serial.println("Starting up...");
  pinMode(pin_lampRelay, OUTPUT); // relay for main lamp
  digitalWrite(pin_lampRelay, 0);
  pinMode(pin_ledStripPWM, OUTPUT); // PWM for LED strip brightness control
  analogWrite(pin_ledStripPWM, 0);
  pinMode(pin_lampButton, INPUT);

  Serial.println("Reading settings from EEPROM...");
  EEPROM.get(0, settings);
  if (settings.sanity != 0xDEADBEEF)
  {
    Serial.println("Sanity check failed, using default settings");
    setDefaultSettings(&settings);
    EEPROM.put(0, settings);
  }
  Serial.print("sanity: 0x");
  Serial.println(settings.sanity, HEX);
  Serial.print("lampOn: ");
  Serial.println(settings.lampOn);
  Serial.print("ledStripBrightness1: ");
  Serial.println(settings.ledStripBrightness);
  Serial.print("ledStripBrightness2: ");
  Serial.println(settings.ledStripBrightness2);

  digitalWrite(pin_lampRelay, settings.lampOn);
  analogWrite(pin_ledStripPWM, settings.ledStripBrightness);
}

void loop()
{

  if(digitalRead(pin_useLedStrip2Button)){
    // set LED strip brightness 1 from potentiometer 1
    int ledStripPotentiometer1Reading = 0;
    for (int i = 0; i < 10; i++)
      ledStripPotentiometer1Reading += analogRead(pin_ledStripPotentiometer2);
    ledStripPotentiometer1Reading /= 10;
    setLedStripBrightnessFromAnalog(&settings.ledStripBrightness, ledStripPotentiometer1Reading);
    analogWrite(pin_ledStripPWM, settings.ledStripBrightness);
    Serial.print("ledStrip1: ");
    Serial.println(settings.ledStripBrightness);
  }else{
    // set LED strip brightness 2 from potentiometer 2
    int ledStripPotentiometer2Reading = 0;
    for (int i = 0; i < 10; i++)
      ledStripPotentiometer2Reading += analogRead(pin_ledStripPotentiometer2);
    ledStripPotentiometer2Reading /= 10;
    setLedStripBrightnessFromAnalog(&settings.ledStripBrightness2, ledStripPotentiometer2Reading);
    analogWrite(pin_ledStripPWM2, settings.ledStripBrightness2);
    Serial.print("ledStrip2: ");
    Serial.println(settings.ledStripBrightness2);
  }

  // toggle lamp via button
  if (digitalRead(pin_lampButton))
  {
    delay(500);
    settings.lampOn = !settings.lampOn;
    digitalWrite(pin_lampRelay, settings.lampOn);
    EEPROM.put(0, settings);
  }

  delay(40);
}
