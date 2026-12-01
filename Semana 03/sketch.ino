#include <string.h>
#include "classificacao.h"

const int BTN = 2;
const int POT = A0;
const int LED = 8;

unsigned long amostra = 0;

void setup() {
  pinMode(BTN, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
  Serial.println("amostra,botao,bruto,pct,tempC,estado");
}

void loop() {
  bool botao = digitalRead(BTN) == LOW;
  int bruto = analogRead(POT);

  float pct = 100.0 * bruto / 1023.0;
  float tempC = pct; // mesma faixa 0-100, por isso coincide numericamente com pct

  const char* estado = classificar(pct);
  digitalWrite(LED, strcmp(estado, "PERIGO") == 0); // LED acende somente em PERIGO

  Serial.print(amostra++);
  Serial.print(",");
  Serial.print(botao);
  Serial.print(",");
  Serial.print(bruto);
  Serial.print(",");
  Serial.print(pct, 2);
  Serial.print(",");
  Serial.print(tempC, 2);
  Serial.print(",");
  Serial.println(estado);

  delay(500);
}
