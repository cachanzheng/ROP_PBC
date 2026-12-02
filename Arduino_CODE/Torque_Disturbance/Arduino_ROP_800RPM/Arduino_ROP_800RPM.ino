#include <math.h>

const byte SPEED_PIN = A0;
const byte PWM_PIN = 9;
const float RPM_TO_RAD_S = 2.0f * PI / 60.0f;

const float Vdc = 24.0f;
const float Vmin = 2.0f;
const float Vmax = 15.0f;
const float Ra = 0.6f;
const float Kt = 0.11505f;
const float Ke = 0.11505f;
const float G = 0.19175f; // Kt / Ra

struct GananciasROP {
  float rpm;
  float kappa;
  float A;
  float beta;
  float mu;
  float a;
  float alpha;
  float epsilon;
};

// ROP de 2 a 15 V; referencia fija de 800 RPM.
const GananciasROP GANANCIAS = {
800.0f,  -9.7044000f, 4.5000000f, 2.0f, 0.50f, 2.0f,  0.1371624f, 0.01f
};

unsigned long inicioMillis = 0;
unsigned long previousMillis = 0;
float z = 0.0f; // Integral de (medida - referencia) en radianes

void controlador_ROP(float z, const GananciasROP &p, float &va, float &d) {
  float gamma = G * z;

  float delta = p.A * tanhf(p.beta * p.alpha);

  // Diferencia de raices racionalizada para reducir cancelacion numerica.
  // Equivale a sqrt((gamma+a)^2+epsilon) - sqrt((gamma-a)^2+epsilon).
  float gp = gamma + p.a;
  float gm = gamma - p.a;
  float raizP = sqrtf(gp * gp + p.epsilon);
  float raizM = sqrtf(gm * gm + p.epsilon);
  float diferencia = (4.0f * gamma * p.a) / (raizP + raizM);

  float gradPhi = p.A * tanhf(p.beta * (gamma - p.alpha))
                + delta + p.mu * diferencia;

  va = -gradPhi - p.kappa;
  va = constrain(va, Vmin, Vmax); // Proteccion numerica dentro de la ROP
  d = va / Vdc;
}

float leerRPM() {
  int adcValue = analogRead(SPEED_PIN);
  float sensorVoltage = adcValue * (5.0f / 1023.0f);
  return sensorVoltage * 501.38f - 8.049f;
}

void registrar(unsigned long tiempo, float measuredRPM, float referencia,
               float va, int pwmValue) {
  // Se conservan las cinco columnas originales; se agregan referencia y estado.
  // Tiempo_ms; RPM_medida; error_RPM; Va; PWM; RPM_ref; estado
  // Estado fijo: 0 = 700 RPM.
  Serial.print(tiempo);
  Serial.print("; "); Serial.print(measuredRPM, 1);
  Serial.print("; "); Serial.print(referencia - measuredRPM, 1);
  Serial.print("; "); Serial.print(va, 3);
  Serial.print("; "); Serial.print(pwmValue);
  Serial.print("; "); Serial.print(referencia, 1);
  Serial.print("; "); Serial.println(0);
}

void setup() {
  Serial.begin(115200);
  pinMode(SPEED_PIN, INPUT);
  analogReference(DEFAULT);
  pinMode(PWM_PIN, OUTPUT);
  analogWrite(PWM_PIN, 0);

  z = 0.0f;
  inicioMillis = millis();
  previousMillis = inicioMillis;
}

void loop() {
  unsigned long currentMillis = millis();
  unsigned long tiempo = currentMillis - inicioMillis;
  unsigned long elapsedMillis = currentMillis - previousMillis;
  if (elapsedMillis == 0) return;
  previousMillis = currentMillis;

  const GananciasROP &p = GANANCIAS;
  float measuredRPM = leerRPM();
  float dt = elapsedMillis / 1000.0f;
  z += (measuredRPM - p.rpm) * RPM_TO_RAD_S * dt;

  float va, d;
  controlador_ROP(z, p, va, d);
  int pwmValue = (int)lroundf(d * 255.0f);
  analogWrite(PWM_PIN, pwmValue);

  registrar(tiempo, measuredRPM, p.rpm, va, pwmValue);
}
