#include <Arduino.h>

float referencia = 0.0;
float Kp = 0.0;
float Ki = 0.0;
float Kd = 0.0;
float temperatura = 0.0;
float error = 0.0;
int pwm = 0;

String inputBuffer = "";

void setup()
{
  Serial.begin(115200);
  pinMode(A0, INPUT);
  pinMode(A1, OUTPUT);
  inputBuffer.reserve(50);
}
/*Esta funcion interpreta el código enviado por el serial
R es el valor de referencia
P el proporcional
I el integrativo
D el derivativo*/

void interpreteBuffer(String commannd)
{
  if (commannd.length() < 2)
  {
    return;
  }
  char commandType = commannd[0];
  String commandString = commannd.substring(1);
  float bufferValue = commandString.toFloat();
  if (commandType == 'R')
  {
    referencia = bufferValue;
  }
  else if (commandType == 'P')
  {
    Kp = bufferValue;
  }
  else if (commandType == 'I')
  {
    Ki = bufferValue;
  }
  else if (commandType == 'D')
  {
    Kd = bufferValue;
  }
}

void loop()
{
  while (Serial.available() > 0)
  {
    char incomingByte = (char)Serial.read();

    if (incomingByte == '\n')
    {
      interpreteBuffer(inputBuffer);
      inputBuffer = ""; // Si no limpio el buffer se me lia
    }
    else
    {
      inputBuffer += incomingByte;
    }
  }

  static uint32_t lastTime = 0;
  temperatura = analogRead(A0) / 20.0;
  error = referencia - temperatura;

  if (error > 0)
    pwm = (int)(error * 10);
  else
    pwm = 0;

  if (pwm > 255)
    pwm = 255;
  if (pwm < 0)
    pwm = 0;

  analogWrite(A1, pwm);

  if (millis() - lastTime > 100)
  {
    lastTime = millis();
    Serial.print(referencia);
    Serial.print(",");
    Serial.print(error);
    Serial.print(",");
    Serial.print(pwm);
    Serial.print(",");
    Serial.println(temperatura);
  }
}