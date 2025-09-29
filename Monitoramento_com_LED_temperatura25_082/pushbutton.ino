void testeBotao(int pinoBotao){
  Serial.print(F("Estado Botao: "));
  Serial.print(digitalRead(pinoBotao));
  delay(500);
}