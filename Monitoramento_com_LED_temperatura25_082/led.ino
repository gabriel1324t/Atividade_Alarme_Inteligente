// LEDs
// ----------------------------
unsigned long ultimoBlinkLed = 0;
const unsigned long intervaloBlinkLed = 500;
bool estadoLedVermelho = false;

void ligarLedVerde() {
  digitalWrite(LED_VERDE, HIGH);
  digitalWrite(LED_AMARELO, LOW);
  digitalWrite(LED_ALARME, LOW);
}

void ligarLedAmarelo() {
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARELO, HIGH);
  digitalWrite(LED_ALARME, LOW);
}

void piscarLedVermelho() {
  unsigned long agora = millis();
  if (agora - ultimoBlinkLed >= intervaloBlinkLed) {
    ultimoBlinkLed = agora;
    estadoLedVermelho = !estadoLedVermelho;
    digitalWrite(LED_ALARME, estadoLedVermelho);
  }
}

void desligarLedVermelho() {
  digitalWrite(LED_ALARME, LOW);
}
