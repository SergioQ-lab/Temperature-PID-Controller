#include <Arduino.h>

void setup()
{
  Serial.begin(9600);
  pinMode(A0, INPUT);
  pinMode(A1, OUTPUT);
}

void loop()
{
  static uint32_t lastTime = 0;
  static int incomingByte{'\0'};
  static String buffer{""};
  static int brightness{0};

  if (millis() - lastTime > 1000)
  {
    lastTime = millis();
    Serial.print("NTC: ");
    Serial.println(analogRead(A0));
  }

  while (Serial.available() > 0)
  {
    incomingByte = Serial.read();
    if (incomingByte == '\n')
    {
      brightness = buffer.toInt();
      buffer = "";

      analogWrite(A1, brightness);
      Serial.print("Brightness: ");
      Serial.print(brightness / 255.0 * 100.0);
      Serial.println(" %");
    }
    else
    {
      buffer += (char)incomingByte;
    }
  }
}
