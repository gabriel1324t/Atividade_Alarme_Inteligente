#include <math.h>
#include "NewPing.h"
// #include "AdafruitIO_WiFi.h"


#define WIFI_SSID ".."      
#define WIFI_PASS ".."      
#define IO_USERNAME ".."    
#define IO_KEY ".."         

// AdafruitIO_WiFi io(IO_USERNAME, IO_KEY, WIFI_SSID, WIFI_PASS);


AdafruitIO_Feed *botaoalarme = io.feed("botaoalarme");
AdafruitIO_Feed *distanciaultrassom = io.feed("distanciaultrassom");
AdafruitIO_Feed *temperatura = io.feed("Temperatura");


bool alarmeAtivo = false;
unsigned int distancia = 0;
unsigned int distanciaAnterior = 0;
const int LIMITE_DISTANCIA = 15;


#define BUZZER_PIN    27
#define LED_VERDE     25
#define LED_AMARELO   33
#define LED_ALARME    13
#define BOTAO_FISICO  26
#define TRIG_PIN      12
#define ECHO_PIN      14

// Configuração do ultrassônico
#define MAX_DISTANCE 100
NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE);


unsigned long ultimoBeep = 0;
const unsigned long intervaloBeep = 500;
bool estadoBuzzer = false;


unsigned long ultimoBlinkAlarme = 0;
const unsigned long intervaloBlinkAlarme = 500;
bool estadoLedAlarme = false;


const float Vcc = 3.3;
const float Rfixo = 10000.0;
const float R0 = 10000.0;
const float T0_kelvin = 298.15;
const float Beta = 3950.0;

const int pinNTC = 34;
const int pinLed = 2;
float temp_anterior = -100.0;


void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_ALARME, OUTPUT);
  pinMode(BOTAO_FISICO, INPUT);
  pinMode(pinLed, OUTPUT);


  desligarBuzzer();
  desligarLedAlarme();
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARELO, LOW);


  Serial.print("Conectando ao Adafruit IO");
  io.connect();
  while (io.status() < AIO_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println();
  Serial.println(io.statusText());


  botaoalarme->onMessage(handleAlarme);
  botaoalarme->get();
}


void loop() {
  io.run();

  if (digitalRead(BOTAO_FISICO) == 1) {
    delay(300);
    alarmeAtivo = !alarmeAtivo;
    botaoalarme->save(String(alarmeAtivo ? "true" : "false"));
    Serial.println(alarmeAtivo ? F("Alarme ARMADO pelo botão físico") : F("Alarme DESARMADO pelo botão físico"));
  }

  // Distância ultrassônica
  distancia = sonar.ping_cm();

  // Atualização condicional no feed e no Serial Monitor
  if (distancia != 0 && distancia != distanciaAnterior) {
    distanciaultrassom->save(distancia);
    distanciaAnterior = distancia;

    Serial.print("Distância lida: ");
    Serial.println(distancia);
  }

  // Controle do alarme e LEDs de status
  if (alarmeAtivo && distancia > 0 && distancia < LIMITE_DISTANCIA) {

    tocarBuzzer();
    piscarLedAlarme();

    // LEDs de status
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AMARELO, LOW);

  } else {
    // Alarme desarmado ou nada detectado
    desligarBuzzer();
    desligarLedAlarme();

    if (alarmeAtivo) {
      // Alarme armado mas sem intrusão: LED amarelo
      digitalWrite(LED_AMARELO, HIGH);
      digitalWrite(LED_VERDE, LOW);
    } else {
      // Alarme desarmado: LED verde
      digitalWrite(LED_VERDE, HIGH);
      digitalWrite(LED_AMARELO, LOW);
    }
  }

  // // Publicação de temperatura
  // publicacao();
}
