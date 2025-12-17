#include <Arduino.h>

float referencia = 0.0;
float Kp = 0.0;
float Ki = 0.0;
float Kd = 0.0;
float temperatura = 0.0;
float error = 0.0;
int pwm = 0;

// esto es el nuevo buffer de comunicacion
String inputBuffer = "";
bool isStringComplete = false;

void setup()
{
  Serial.begin(115200);
  pinMode(A0, INPUT);
  pinMode(A1, OUTPUT);
  inputBuffer.reserve(50);
}
// esta funcionnn interpreta el código enviado por el serial
void interpreteBuffer(String commannd)
{
  char commandType = commannd[0];
  String commandString = commannd.c_str();

  float value = commannd.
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
