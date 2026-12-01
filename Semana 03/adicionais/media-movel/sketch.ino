// Filtra a leitura do potenciometro com uma media movel de 5 amostras.
const int POT = A0;
const int N = 5;

int buffer[N] = {0, 0, 0, 0, 0};
int indice = 0;
long soma = 0;
int preenchidos = 0;
unsigned long amostra = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("amostra,bruto,filtrado");
}

void loop() {
  int bruto = analogRead(POT);

  soma -= buffer[indice];
  buffer[indice] = bruto;
  soma += buffer[indice];
  indice = (indice + 1) % N;
  if (preenchidos < N) preenchidos++;

  int filtrado = soma / preenchidos; // evita que os zeros iniciais puxem a media para baixo

  Serial.print(amostra++);
  Serial.print(",");
  Serial.print(bruto);
  Serial.print(",");
  Serial.println(filtrado);

  delay(500);
}
