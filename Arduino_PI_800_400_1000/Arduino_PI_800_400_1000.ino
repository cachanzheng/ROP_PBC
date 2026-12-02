#include <math.h>

const byte SPEED_PIN = A0;
const byte PWM_PIN = 9;
const float ADC_REFERENCE_V = 5.0f;
const float Vdc = 24.0f;
const float Vmin = 2.0f;
const float Vmax = 15.0f;

// Ganancias PI originales (error en RPM).
const float Kp = 0.4f; // V/RPM
const float Ki = 0.010f; // V/(RPM*s)

enum Estado { RPM_800 = 0, RPM_400 = 1, RPM_1000 = 2, FIN = 3 };
Estado estado = RPM_800;
const float REFERENCIAS[] = {800.0f, 400.0f, 1000.0f};
const unsigned long DURACION_ESTADO_MS = 10000UL;
unsigned long inicioMillis = 0;
unsigned long previousMillis = 0;
float integralError = 0.0f;

Estado estadoPorTiempo(unsigned long tiempo) {
  if (tiempo < DURACION_ESTADO_MS) return RPM_800;
  if (tiempo < 2UL * DURACION_ESTADO_MS) return RPM_400;
  if (tiempo < 3UL * DURACION_ESTADO_MS) return RPM_1000;
  return FIN;
}

float leerRPM() {
  int adcValue = analogRead(SPEED_PIN);
  float sensorVoltage = adcValue * (ADC_REFERENCE_V / 1023.0f);
  return sensorVoltage * 501.38f - 8.049f;
}

void registrar(unsigned long tiempo, float measuredRPM, float referencia,
               float vaPI, int pwmValue,float va) {
  // Mismo formato que el ROP: tiempo_ms; RPM_medida; error_RPM;
  // Va limitada (antes de cuantizacion PWM); PWM; RPM_ref; estado.
  Serial.print(tiempo);
  Serial.print("; "); Serial.print(measuredRPM, 1);
  Serial.print("; "); Serial.print(referencia - measuredRPM, 1);
  Serial.print("; "); Serial.print(vaPI, 3);
   Serial.print("; "); Serial.print(va, 3);
  Serial.print("; "); Serial.print(pwmValue);
  Serial.print("; "); Serial.print(referencia, 1);
  Serial.print("; "); Serial.println((int)estado);
}

void setup() {
  Serial.begin(115200);
  pinMode(SPEED_PIN, INPUT);
  analogReference(DEFAULT);
  pinMode(PWM_PIN, OUTPUT);
  analogWrite(PWM_PIN, 0);

  integralError = 0.0f;
  estado = RPM_800;
  inicioMillis = millis();
  previousMillis = inicioMillis;
}

void loop() {
  if (estado == FIN) return; // Fin enclavado hasta reiniciar Arduino.

  unsigned long currentMillis = millis();
  unsigned long tiempo = currentMillis - inicioMillis;
  Estado siguiente = estadoPorTiempo(tiempo);

  // Parada del experimento a los 60 s, fuera del rango de control.
  if (siguiente == FIN) {
    estado = FIN;
    analogWrite(PWM_PIN, 0);
    registrar(tiempo, leerRPM(), 0.0f, 0.0f, 0,0.0f);
    return;
  }

  unsigned long elapsedMillis = currentMillis - previousMillis;
  bool cambio = (siguiente != estado);
  if (elapsedMillis == 0 && !cambio) return;
  previousMillis = currentMillis;
  estado = siguiente;

  float referencia = REFERENCIAS[(int)estado];
  float measuredRPM = leerRPM();
  float velocityError = referencia - measuredRPM;

  // PI original: sin anti-windup. Se conserva el integrador entre
  // estados; se omite el intervalo que puede cruzar una transicion.
  if (!cambio) {
    float dt = elapsedMillis / 1000.0f;
    integralError += velocityError * dt;
  }
  float vaPI = Kp * velocityError + Ki * integralError;

  // Mismos limites de voltaje y redondeo PWM que el experimento ROP.
  float va = constrain(vaPI, 0, Vdc);
  int pwmValue = (int)lroundf((va / Vdc) * 255.0f);
  analogWrite(PWM_PIN, pwmValue);

  registrar(tiempo, measuredRPM, referencia, vaPI, pwmValue, va);
}
