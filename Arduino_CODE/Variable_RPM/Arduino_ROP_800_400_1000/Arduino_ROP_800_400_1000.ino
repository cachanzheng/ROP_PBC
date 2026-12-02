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

// ROP de 2 a 15 V; torque nominal nulo.
// Misma forma ROP para los tres estados: beta=0.2, mu=0.5, a=2.
/*const GananciasROP GANANCIAS[] = {
  { 800.0f,  -9.7044000f, 4.5000000f, 0.2f, 0.50f, 2.0f,   1.3716239f, 0.01f },
  { 400.0f,  -4.8522000f, 4.5000000f, 0.2f, 0.50f, 2.0f,  -5.6442050f, 0.01f },
  {1000.0f, -12.1305000f, 4.5000000f, 0.2f, 0.50f, 2.0f,   5.5886484f, 0.01f }
};*/ //mu=0.5

// ROP de 2 a 15 V; torque nominal nulo.
// Misma forma ROP para los tres estados: beta=0.2, mu=0.7, a=2.

/*const GananciasROP GANANCIAS[] = {
  { 800.0f,  -9.7044000f, 3.7000000f, 0.2f, 0.70f, 2.0f,   1.6890090f, 0.01f },
  { 400.0f,  -4.8522000f, 3.7000000f, 0.2f, 0.70f, 2.0f, -12.3676842f, 0.01f },
  {1000.0f, -12.1305000f, 3.7000000f, 0.2f, 0.70f, 2.0f,  11.6461810f, 0.01f }
}; // mu=0.7*/

// ROP de 2 a 15 V; torque nominal nulo.
// Misma forma ROP para los tres estados: beta=1.0, mu=0.5, a=2.

/*const GananciasROP GANANCIAS[] = {
  { 800.0f,  -9.7044000f, 4.5000000f, 1.0f, 0.50f, 2.0f,  0.2743248f, 0.01f },
  { 400.0f,  -4.8522000f, 4.5000000f, 1.0f, 0.50f, 2.0f, -1.1288410f, 0.01f },
  {1000.0f, -12.1305000f, 4.5000000f, 1.0f, 0.50f, 2.0f,  1.1177297f, 0.01f }
};*/ // beta=1.0, mu=0.5, a=2.0

// ROP de 2 a 15 V; torque nominal nulo.
// Misma forma ROP para los tres estados: beta=1.5, mu=0.5, a=2.

/*const GananciasROP GANANCIAS[] = {
  { 800.0f,  -9.7044000f, 4.5000000f, 1.5f, 0.50f, 2.0f,  0.1828832f, 0.01f },
  { 400.0f,  -4.8522000f, 4.5000000f, 1.5f, 0.50f, 2.0f, -0.7525607f, 0.01f },
  {1000.0f, -12.1305000f, 4.5000000f, 1.5f, 0.50f, 2.0f,  0.7451531f, 0.01f }
}; */// beta=1.5, mu=0.5, a=2.0

// ROP de 2 a 15 V; torque nominal nulo.
// Misma forma ROP para los tres estados: beta=2.0, mu=0.5, a=2.

const GananciasROP GANANCIAS[] = {
  { 800.0f,  -9.7044000f, 4.5000000f, 2.0f, 0.50f, 2.0f,  0.1371624f, 0.01f },
  { 400.0f,  -4.8522000f, 4.5000000f, 2.0f, 0.50f, 2.0f, -0.5644205f, 0.01f },
  {1000.0f, -12.1305000f, 4.5000000f, 2.0f, 0.50f, 2.0f,  0.5588648f, 0.01f }
}; // beta=2.0, mu=0.5, a=2.0*/
// ROP de 2 a 15 V; torque nominal nulo.
// Misma forma ROP para los tres estados: beta=5.0, mu=0.5, a=2.

/*const GananciasROP GANANCIAS[] = {
  { 800.0f,  -9.7044000f, 4.5000000f, 5.0f, 0.50f, 2.0f,  0.0548650f, 0.01f },
  { 400.0f,  -4.8522000f, 4.5000000f, 5.0f, 0.50f, 2.0f, -0.2257682f, 0.01f },
  {1000.0f, -12.1305000f, 4.5000000f, 5.0f, 0.50f, 2.0f,  0.2235459f, 0.01f }
}; // beta=5.0, mu=0.5, a=2.0*/
// ROP de 2 a 15 V; torque nominal nulo.
// Misma forma ROP para los tres estados: beta=3.0, mu=0.5, a=2.

/*const GananciasROP GANANCIAS[] = {
  { 800.0f,  -9.7044000f, 4.5000000f, 3.0f, 0.50f, 2.0f,  0.0914416f, 0.01f },
  { 400.0f,  -4.8522000f, 4.5000000f, 3.0f, 0.50f, 2.0f, -0.3762803f, 0.01f },
  {1000.0f, -12.1305000f, 4.5000000f, 3.0f, 0.50f, 2.0f,  0.3725766f, 0.01f }
}; // beta=3.0, mu=0.5, a=2.0*/

// ROP de 2 a 15 V; torque nominal nulo.
// Misma forma ROP para los tres estados: beta=10.0, mu=0.5, a=2.

/*const GananciasROP GANANCIAS[] = {
  { 800.0f,  -9.7044000f, 4.5000000f, 10.0f, 0.50f, 2.0f,  0.0274325f, 0.01f },
  { 400.0f,  -4.8522000f, 4.5000000f, 10.0f, 0.50f, 2.0f, -0.1128841f, 0.01f },
  {1000.0f, -12.1305000f, 4.5000000f, 10.0f, 0.50f, 2.0f,  0.1117730f, 0.01f }
}; // beta=10.0, mu=0.5, a=2.0*/

enum Estado { RPM_800 = 0, RPM_400 = 1, RPM_1000 = 2, FIN = 3 };
Estado estado = RPM_800;

const unsigned long DURACION_ESTADO_MS = 10000UL;
unsigned long inicioMillis = 0;
unsigned long previousMillis = 0;
float z = 0.0f; // Integral de (medida - referencia) en radianes

Estado estadoPorTiempo(unsigned long tiempo) {
  if (tiempo < DURACION_ESTADO_MS) return RPM_800;
  if (tiempo < 2UL * DURACION_ESTADO_MS) return RPM_400;
  if (tiempo < 3UL * DURACION_ESTADO_MS) return RPM_1000;
  return FIN;
}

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
  // Estado: 0=800, 1=400, 2=1000, 3=FIN.
  Serial.print(tiempo);
  Serial.print("; "); Serial.print(measuredRPM, 1);
  Serial.print("; "); Serial.print(referencia - measuredRPM, 1);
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

  z = 0.0f;
  estado = RPM_800;
  inicioMillis = millis();
  previousMillis = inicioMillis;
}

void loop() {
  if (estado == FIN) return; // Fin enclavado: PWM queda en cero.

  unsigned long currentMillis = millis();
  unsigned long tiempo = currentMillis - inicioMillis;
  Estado siguiente = estadoPorTiempo(tiempo);

  // Parada al completar los 60 s. Se sale deliberadamente de la ROP.
  if (siguiente == FIN) {
    estado = FIN;
    analogWrite(PWM_PIN, 0);
    registrar(tiempo, leerRPM(), 0.0f, 0.0f, 0);
    return;
  }

  unsigned long elapsedMillis = currentMillis - previousMillis;
  bool cambio = (siguiente != estado);
  if (elapsedMillis == 0 && !cambio) return;
  previousMillis = currentMillis;

  // Se conserva z entre estados; no se integra el intervalo de conmutacion
  // porque puede contener dos referencias distintas.
  estado = siguiente;
  const GananciasROP &p = GANANCIAS[(int)estado];
  float measuredRPM = leerRPM();

  if (!cambio) {
    float dt = elapsedMillis / 1000.0f;
    z += (measuredRPM - p.rpm) * RPM_TO_RAD_S * dt;
  }

  float va, d;
  controlador_ROP(z, p, va, d);
  int pwmValue = (int)lroundf(d * 255.0f);
  analogWrite(PWM_PIN, pwmValue);

  registrar(tiempo, measuredRPM, p.rpm, va, pwmValue);
}
