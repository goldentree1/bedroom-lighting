#include <Arduino.h>
#include <EEPROM.h>

struct Settings
{
  uint32_t sanity = 0xDEADBEEF;
  bool lampOn = false;
  int ledStripBrightness = 0; // 0 - 256 analog input
};

// settings storage object
Settings settings;

// inputs
int pin_lampButton = 2;
int pin_ledStripPotentiometer = A5;
int pin_Microphone = A4;

// outputs
int pin_lampRelay = 7;   // relay for main lamp
int pin_ledStripPWM = 9; // pwm for led strip brightness lvl

// bool clapTriggered = false;
// int threshold = 170;
// unsigned long lastClapTime = 0;
// const unsigned long minInterval = 300; // ms
// const unsigned long maxInterval = 800; // ms

// int readMicSmooth()
// {
//   const int samples = 10;
//   int sum = 0;
//   for (int i = 0; i < samples; i++)
//   {
//     sum += analogRead(pin_Microphone);
//   }
//   return sum / samples;
// }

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
  int ledStripBrightness = 255 - map(ledStripPotentiometerReading, 0, 1023, 0, 255);
  settings.ledStripBrightness = ledStripBrightness < 20 ? 0 : ledStripBrightness;
  analogWrite(pin_ledStripPWM, settings.ledStripBrightness);

  if (digitalRead(pin_lampButton))
  {
    Serial.println("Lamp toggle pressed");
    delay(500);
    settings.lampOn = !settings.lampOn;
    digitalWrite(pin_lampRelay, settings.lampOn);
    EEPROM.put(0, settings);
  }
  delay(100);
}

// int micReading = readMicSmooth();

// Serial.println(micReading);

//   // Clap detection
//   if (micReading > threshold && !clapTriggered) {
//     clapTriggered = true;
//     unsigned long now = millis();

//     Serial.println("clap 1");
//     // settings.lampOn = !settings.lampOn;
//     //   digitalWrite(pin_lampRelay, settings.lampOn);

//     if (now - lastClapTime >= minInterval && now - lastClapTime <= maxInterval) {
//       // double clap detected
//       Serial.println("Double clap detected!");
//       // perform action, e.g., toggle lamp
//       settings.lampOn = !settings.lampOn;
//       digitalWrite(pin_lampRelay, settings.lampOn);
//     }

//     // update last clap time
//     lastClapTime = now;
//   }

//   // Reset trigger when signal drops below threshold
//   if (micReading < threshold) {
//     clapTriggered = false;
//   }