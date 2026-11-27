const int PIN_LM35 = 4;
const int N = 10;
const unsigned long TS = 100;

float muestras[N] = {0};
float suma = 0;

int indice = 0;
int cantidad = 0;

unsigned long tiempoAnterior = 0;

void setup() {
  Serial.begin(115200);
  analogSetPinAttenuation(PIN_LM35, ADC_0db);
}

void loop() {
  unsigned long ahora = millis();

  if (ahora - tiempoAnterior >= TS) {
    tiempoAnterior = ahora;

    float mv = analogReadMilliVolts(PIN_LM35);
    float cruda = mv / 10.0;

    suma -= muestras[indice];
    muestras[indice] = cruda;
    suma += cruda;

    indice = (indice + 1) % N;

    if (cantidad < N) {
      cantidad++;
    }

    float filtrada = suma / cantidad;

    Serial.print("T_cruda:");
    Serial.print(cruda, 2);
    Serial.print(",T_filtrada:");
    Serial.println(filtrada, 2);
  }
}