void handleTemperatura(AdafruitIO_Data *data) {
  float valor = data->toFloat();

  if (valor > 30.0) {
    digitalWrite(pinLed, HIGH);
  } else {
    digitalWrite(pinLed, LOW);
  }
}
