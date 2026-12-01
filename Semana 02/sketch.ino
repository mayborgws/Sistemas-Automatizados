#include <DHT.h>

const int BTN = 2;
const int LED = 8;
const int POT = A0;
#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  pinMode(BTN, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
  dht.begin();
}

void loop() {
  bool detectado = digitalRead(BTN) == LOW;
  digitalWrite(LED, detectado);

  int bruto = analogRead(POT);
  float t = dht.readTemperature();

  Serial.print("Botao: ");
  Serial.print(detectado ? "PRESSIONADO" : "LIVRE");
  Serial.print(" | Pot: ");
  Serial.print(bruto);
  Serial.print(" | Temp: ");
  Serial.print(t);
  Serial.print(" C | Estado: ");

  // falha supera alarme; alarme supera atencao; normal so quando tudo normal
  if (isnan(t)) {
    Serial.println("FALHA DE SENSOR");
  } else if (t >= 40 || bruto >= 750) {
    Serial.println("ALARME");
  } else if (t >= 30 || bruto >= 400) {
    Serial.println("ATENCAO");
  } else {
    Serial.println("NORMAL");
  }

  delay(1000);
}
