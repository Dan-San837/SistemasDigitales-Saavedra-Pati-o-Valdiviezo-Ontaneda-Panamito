
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int PIN_LM35 = 6;
const int PIN_LED = 5;

const int SDA_PIN = 16;
const int SCL_PIN = 17;

const int N = 10;

const float T_ON = 28.0;
const float T_OFF = 26.0;

const unsigned long TS = 100;
const unsigned long INTERVALO_LCD = 500;

LiquidCrystal_I2C lcd(0x27, 16, 2);

float muestras[N] = {0};
float suma = 0;

int valorADC = 0;
float milivoltios = 0;
float temperaturaCruda = 0;
float temperaturaFiltrada = 0;

int indice = 0;
int cantidad = 0;

bool alarma = false;

unsigned long ultimoMuestreo = 0;
unsigned long ultimaLCD = 0;

byte grado[8] = {
  0b00110,
  0b01001,
  0b01001,
  0b00110,
  0b00000,
  0b00000,
  0b00000,
  0b00000
};

void setup() {
  Serial.begin(115200);

  delay(1000);

  Serial.println("================================");
  Serial.println("SISTEMA DE MONITOREO DE TEMPERATURA");
  Serial.println("ESP32-S3 - AP5 y AP6");
  Serial.println("================================");

  analogReadResolution(12);
  analogSetPinAttenuation(PIN_LM35, ADC_0db);

  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(50000);

  delay(500);

  lcd.init();
  Wire.setClock(50000);

  lcd.backlight();
  lcd.clear();
  lcd.createChar(0, grado);

  lcd.setCursor(0, 0);
  lcd.print("Iniciando...");

  lcd.setCursor(0, 1);
  lcd.print("ESP32-S3");

  delay(1000);

  Serial.println("Sistema iniciado correctamente");
}

void leerTemperatura() {
  valorADC = analogRead(PIN_LM35);
  milivoltios = analogReadMilliVolts(PIN_LM35);

  temperaturaCruda = milivoltios / 10.0;

  suma -= muestras[indice];
  muestras[indice] = temperaturaCruda;
  suma += temperaturaCruda;

  indice = (indice + 1) % N;

  if (cantidad < N) {
    cantidad++;
  }

  temperaturaFiltrada = suma / cantidad;
}

void controlarAlarma() {
  if (temperaturaFiltrada >= T_ON) {
    alarma = true;
  }
  else if (temperaturaFiltrada <= T_OFF) {
    alarma = false;
  }

  digitalWrite(PIN_LED, alarma ? HIGH : LOW);
}

void actualizarLCD() {
  char linea[17];

  snprintf(
    linea,
    sizeof(linea),
    "Temp:%6.1f",
    temperaturaFiltrada
  );

  lcd.setCursor(0, 0);
  lcd.print(linea);
  lcd.write((uint8_t)0);
  lcd.print("C   ");

  lcd.setCursor(0, 1);
  lcd.print(alarma ? "Alarma: SI      "
                   : "Alarma: NO      ");
}

void imprimirSerial() {
  Serial.print("ADC: ");
  Serial.print(valorADC);

  Serial.print(" | Voltaje: ");
  Serial.print(milivoltios, 1);
  Serial.print(" mV");

  Serial.print(" | T_cruda: ");
  Serial.print(temperaturaCruda, 2);
  Serial.print(" C");

  Serial.print(" | T_filtrada: ");
  Serial.print(temperaturaFiltrada, 2);
  Serial.print(" C");

  Serial.print(" | Alarma: ");
  Serial.print(alarma ? "SI" : "NO");

  if (valorADC >= 4090) {
    Serial.print(" | ADC SATURADO");
  }

  if (milivoltios > 950) {
    Serial.print(" | FUERA DE RANGO");
  }

  Serial.println();
}

void loop() {
  unsigned long ahora = millis();

  if (ahora - ultimoMuestreo >= TS) {
    ultimoMuestreo = ahora;

    leerTemperatura();
    controlarAlarma();
    imprimirSerial();
  }

  if (ahora - ultimaLCD >= INTERVALO_LCD
      && cantidad > 0) {

    ultimaLCD = ahora;

    actualizarLCD();
  }
}
