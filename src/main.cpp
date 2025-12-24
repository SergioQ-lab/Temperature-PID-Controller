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
  Serial.begin(115200); // creo que es la velocidad mas alta que me permite la tarjeta, la bajaré si da problemas
  pinMode(A0, INPUT);
  pinMode(A1, OUTPUT);
  inputBuffer.reserve(50);
}
// esta funcionnn interpreta el código enviado por el serial
void interpreteBuffer(String commannd)
{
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
  static uint32_t lastTime = 0;
  temperatura = analogRead(A0) / 20; // más o menos si 500 es 25 grados divido entre 20, luego lo retoco
  error = referencia - temperatura;

  if (error > 0)
  {
    pwm = (int)(error * 10);
  }
  else
  {
    pwm = 0;
  }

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

  while (Serial.available() > 0)
  {
    char incomingByte = (char)Serial.read();
    if (incomingByte == '\n')
    {
      isStringComplete = true;
    }
    else
    {
      inputBuffer += incomingByte;
    }
  }
  if (isStringComplete == true)
  {
    interpreteBuffer(inputBuffer);
    inputBuffer = "";
    isStringComplete = false;
  }
}
