#include <Arduino.h>
// parámetros de la NTC
const float R_SERIE = 10000.0;
const float R_NOMINAL = 10000.0;
const float TEMP_NOMINAL = 25.0;
const float BETA = 3380.0;
const float ADC_MAX = 1023.0;

// parámetros del PID y de la comunicación
float referencia = 0.0;
float Kp = 35.0;
float Ki = 1.5;
float Kd = 25.0;
float temperatura = 0.0;
float error = 0.0;
float errorAnterior = 0.0;
float integral = 0.0;
int pwm = 0;
bool modoManual = false;
String inputBuffer = "";

float leerNTC()
{
  int lecturaADC = analogRead(A0);
  if (lecturaADC == 0)
    return -273.15;
  float resistenciaNTC = R_SERIE * ((ADC_MAX / (float)lecturaADC) - 1.0);
  float temperaturaK = 1.0 / ((1.0 / (TEMP_NOMINAL + 273.15)) + ((1.0 / BETA) * log(resistenciaNTC / R_NOMINAL)));
  return temperaturaK - 273.15;
}

void setup()
{
  Serial.begin(115200);
  pinMode(A0, INPUT);
  pinMode(A1, OUTPUT);
  inputBuffer.reserve(50);
}

void interpreteBuffer(String commannd)
{
  if (commannd.length() < 2)
  {
    return;
  }

  char commandType = commannd[0];
  float bufferValue = commannd.substring(1).toFloat();

  if (commandType == 'R')
  {
    referencia = bufferValue;
    modoManual = false;
    integral = 0;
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
  else if (commandType == 'M')
  {
    pwm = (int)bufferValue;
    modoManual = true;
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
      inputBuffer = "";
    }
    else
    {
      inputBuffer += incomingByte;
    }
  }

  static uint32_t lastTime = 0;

  if (millis() - lastTime > 100)
  {
    float dt = (float)(millis() - lastTime) / 1000.0;
    lastTime = millis();

    temperatura = leerNTC();
    error = referencia - temperatura;

    if (modoManual == false)
    {
      float P = Kp * error;

      float derivative = (error - errorAnterior) / dt;
      float D = Kd * derivative;

      integral += error * dt;
      float I = Ki * integral;

      float output = P + I + D;

      if (output > 255)
      {
        pwm = 255;
        integral -= error * dt;
      }
      else if (output < 0)
      {
        pwm = 0;
        integral -= error * dt;
      }
      else
      {
        pwm = (int)output;
      }
    }
    else
    {
      if (pwm > 255)
      {
        pwm = 255;
      }
      if (pwm < 0)
      {
        pwm = 0;
      }
    }

    analogWrite(A1, pwm);
    Serial.print(referencia);
    Serial.print(",");
    Serial.print(error);
    Serial.print(",");
    Serial.print(pwm);
    Serial.print(",");
    Serial.println(temperatura);

    errorAnterior = error;
  }
}