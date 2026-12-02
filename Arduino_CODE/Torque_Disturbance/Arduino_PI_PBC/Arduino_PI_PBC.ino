#include <math.h>

const byte SPEED_PIN = A0;

const byte PWM_PIN  = 9;

const float ADC_REFERENCE_V = 5.0f;
const float DESIRED_RPM = 800.0f;
const float Vdc = 24.0f;

// PI gains (tune for your motor).
// Error is in RPM, so Kp is V/RPM and Ki is V/(RPM*s).
const float Kp = 0.4f;
const float Ki = 0.010f;

unsigned long previousMillis = 0;
float integralError = 0.0f;  // Integral of (desired - measured) RPM over seconds

void setup() {
  Serial.begin(115200);

  pinMode(SPEED_PIN, INPUT);
  analogReference(DEFAULT);

  pinMode(PWM_PIN, OUTPUT);

  analogWrite(PWM_PIN, 0);

  previousMillis = millis();
}

void loop() {
  // Integrate using actual elapsed time.
  unsigned long currentMillis = millis();
  unsigned long elapsedMillis = currentMillis - previousMillis;
  if (elapsedMillis == 0) return;

  float dt = elapsedMillis / 1000.0f;
  previousMillis = currentMillis;

  int adcValue = analogRead(SPEED_PIN);
  float sensorVoltage = adcValue * (ADC_REFERENCE_V / 1023.0f);
  float measuredRPM = sensorVoltage * 501.38 - 8.049;

  // Positive error means the motor needs to speed up.
  float velocityError = DESIRED_RPM - measuredRPM;

  // Standard PI controller
  integralError += velocityError * dt;
  float va = Kp * velocityError + Ki * integralError;

  // Convert motor voltage command to PWM
  float vap = constrain(va, 0.0f, Vdc);
  int pwmValue = (int)(vap / Vdc * 255.0f);
  analogWrite(PWM_PIN, pwmValue);

Serial.print(currentMillis); //Time stamp
  Serial.print("; "); Serial.print(measuredRPM, 1); //RPM medido
  Serial.print("; "); Serial.print(velocityError, 1);//Error RPM
  Serial.print("; "); Serial.print(va, 3);//Va
  Serial.print("; "); Serial.println(pwmValue);//PWM
}
