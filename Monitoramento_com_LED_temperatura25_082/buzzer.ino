
void tocarBuzzer() {
  unsigned long agora = millis();
  if (agora - ultimoBeep >= intervaloBeep) {
    ultimoBeep = agora;
    estadoBuzzer = !estadoBuzzer;
    digitalWrite(BUZZER_PIN, estadoBuzzer);
  }
}

void desligarBuzzer() {
  digitalWrite(BUZZER_PIN, LOW);
  estadoBuzzer = false;
}
