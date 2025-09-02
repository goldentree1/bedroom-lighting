#include <Arduino.h>
#include <EEPROM.h>

struct Settings
{
  uint32_t sanity = 0xDEADBEEF;
  bool lampOn = false;
  int lampOnLastChange = 0;
  int ledStripBrightness = 0; // 0 - 255
};

void setLedStripBrightnessFromAnalog(Settings *s, int analogReading);

// settings storage object
Settings settings;

// inputs
int pin_lampButton = 2;
int pin_ledStripPotentiometer = A5;
int pin_Microphone = A4;

// outputs
int pin_lampRelay = 7;   // relay for main lamp
int pin_ledStripPWM = 9; // pwm for led strip brightness lvl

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
    settings.sanity = 0xDEADBEEF;
    settings.lampOn = false;
    settings.ledStripBrightness = 0;
    EEPROM.put(0, settings);
  }
  Serial.print("sanity: 0x");
  Serial.println(settings.sanity, HEX);
  Serial.print("lampOn: ");
  Serial.println(settings.lampOn);
  Serial.print("ledStripBrightness: ");
  Serial.println(settings.ledStripBrightness);

  digitalWrite(pin_lampRelay, settings.lampOn);
  analogWrite(pin_ledStripPWM, settings.ledStripBrightness);
}

void loop()
{
  int ledStripPotentiometerReading = analogRead(pin_ledStripPotentiometer);
  setLedStripBrightnessFromAnalog(&settings, ledStripPotentiometerReading);
  analogWrite(pin_ledStripPWM, settings.ledStripBrightness);
  Serial.println(millis());
  if (digitalRead(pin_lampButton))
  {
    delay(500);
    Serial.println("Lamp toggle pressed");
    settings.lampOn = !settings.lampOn;
    digitalWrite(pin_lampRelay, settings.lampOn);
    EEPROM.put(0, settings);
  }
  delay(40);
}

void setLedStripBrightnessFromAnalog(Settings *s, int analogReading)
{
  int brightness = 255 - map(analogReading, 0, 1023, 0, 255);
  if(brightness < 20) brightness = 0; // stop PWM flickering
  s->ledStripBrightness = brightness;
}