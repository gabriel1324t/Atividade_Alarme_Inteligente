
void piscarLedAlarme() {
  unsigned long agora = millis();
  if (agora - ultimoBlinkAlarme >= intervaloBlinkAlarme) {
    ultimoBlinkAlarme = agora;
    estadoLedAlarme = !estadoLedAlarme;
    digitalWrite(LED_ALARME, estadoLedAlarme);
  }
}

void ligarLedAlarme() {
  digitalWrite(LED_ALARME, HIGH);
  estadoLedAlarme = true;
}

void desligarLedAlarme() {
  digitalWrite(LED_ALARME, LOW);
  estadoLedAlarme = false;
}

// ---------------- Callback do Adafruit IO ----------------
void handleAlarme(AdafruitIO_Data *data) {
  String valor = data->toString();

  Serial.print(F("Valor recebido do feed: "));
  Serial.println(valor);

  if (valor == "true") {
    alarmeAtivo = true;
    Serial.println("Alarme ARMADO pelo dash/app!");
  } else {
    alarmeAtivo = false;
    Serial.println("Alarme DESARMADO pelo dash/app!");
  }
}
