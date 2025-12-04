// ESP32 - Sensor MQ-2 + 3 LEDs (Detecção de Gás de Cozinha)

#define BLYNK_TEMPLATE_ID           "TMPL2r3d_KwdK"
#define BLYNK_TEMPLATE_NAME         "Sensor Gas App"
#define BLYNK_AUTH_TOKEN            "Th45Pa1hiSMCSNOYfxy5B78gDc3XLz7p"

/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial

#include <WiFiManager.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>


BlynkTimer timer;

#define LED0 18    // Verde
#define LED1 19   // Amarelo
#define LED2 21   // Amarelo
#define LED3 23   // Vermelho
#define MQ2pin 35  // Sensor MQ-2 (pino analógico)


void LigarLeds(bool Estado){
  if (Estado){
    digitalWrite(LED0, HIGH);
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);
    digitalWrite(LED3, HIGH);
  }else {
    digitalWrite(LED0, LOW);
    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
    digitalWrite(LED3, LOW);
  }
}


//Se não tiver conectado a um Wifi, o ESP cria um AP, pra vc definir o wifi e reinicia
void ConectarWifi(){
  WiFiManager wifiManager;

  Serial.print("Acesse o wifi GasMeterWifi\n e acesse o link 192.168.4.1 para configurar o wifi");

  wifiManager.startConfigPortal("GasMeterWiFi");


  Serial.println("Conectado à rede Wi-Fi!");
  Serial.print("Endereço IP: ");
  Serial.println(WiFi.localIP());
}




void Aquecimento() {
  int tempo = 30;
  String Mensagem = "Inicializando em: " + String(tempo) + "s";
  for (int i = 0; i < 10; i++){
    Mensagem = "Inicializando em: " + String(tempo) + "s";
    Blynk.virtualWrite(V9, Mensagem);
    Serial.print("Inicializando em: ");
    Serial.print(tempo);
    Serial.println("s");
    digitalWrite(LED1, HIGH);
    delay(500);
    digitalWrite(LED1, LOW);
    delay(500);
    tempo = tempo - 1;
  }
  for (int i = 0; i < 10; i++){
    Mensagem = "Inicializando em: " + String(tempo) + "s";
    Blynk.virtualWrite(V9, Mensagem);
    Serial.print("Inicializando em: ");
    Serial.print(tempo);
    Serial.println("s");
    digitalWrite(LED2, HIGH);
    delay(500);
    digitalWrite(LED2, LOW);
    delay(500);
    tempo = tempo - 1;
  }
  for (int i = 0; i < 10; i++){
    Mensagem = "Inicializando em: " + String(tempo) + "s";
    Blynk.virtualWrite(V9, Mensagem);
    Serial.print("Inicializando em: ");
    Serial.print(tempo);
    Serial.println("s");
    digitalWrite(LED3, HIGH);
    delay(500);
    digitalWrite(LED3, LOW);
    delay(500);
    tempo = tempo - 1;
  }

  Blynk.virtualWrite(V9, "Espere...");
  Serial.println("Espere...");
  LigarLeds(true);
  delay(3000);
}

double PorcentagemGas(){
  double base = 300;
  double max = 1000;
  int GasValor = analogRead(MQ2pin);

  if (GasValor < base){
    return 0;
  }
  else if (GasValor > max){
    return 100;
  }
  else{
    double porcentagem = round(((GasValor - base)/(max - base)) * 100);
     return porcentagem;
  }
}

int NivelGas() {
  int GasValor = analogRead(MQ2pin);
  double porcentagem = PorcentagemGas();
  Serial.print("Valor do sensor: ");
  Serial.println(GasValor);
  Serial.print("Porcentagem: ");
  Serial.println(porcentagem);
  Blynk.virtualWrite(V4, porcentagem); 

  if (porcentagem > 0 && porcentagem < 35) {
    return 0;
  } else if (porcentagem > 35 && porcentagem < 50) {
    return 1;
  } else if (porcentagem > 50 && porcentagem < 75) {
    return 2;
  } else if (porcentagem > 75 && porcentagem < 100) {
    return 3;
  }
}

//------SETUP------
void setup() {
  Serial.begin(115200);
  pinMode(LED0, OUTPUT);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  ConectarWifi();
  Blynk.config(BLYNK_AUTH_TOKEN);
  Blynk.connect();
  Aquecimento(); // tempo de aquecimento do sensor (30 segundos)
  LigarLeds(false);
  Serial.println("Inicializado! :)");
  Blynk.virtualWrite(V9, "Inicializado! :)");
  delay(5000);
  Blynk.virtualWrite(V9, "");

}


//------LOOPING------
void loop() {
  int nivel = NivelGas();

  Blynk.run();
  timer.run();

  if (nivel == 0) {
    Blynk.virtualWrite(V5, "Ar Limpo");
    Blynk.virtualWrite(V10, 255);
    Blynk.virtualWrite(V11, 0);
    Blynk.virtualWrite(V12, 0);
    Blynk.virtualWrite(V13, 0);
    digitalWrite(LED0, HIGH);
    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
    digitalWrite(LED3, LOW);
  } 
  else if (nivel == 1) {
    Blynk.virtualWrite(V5, "Leve Vazamento de Gás de baixo Risco!");
    Blynk.virtualWrite(V10, 255);
    Blynk.virtualWrite(V11, 255);
    Blynk.virtualWrite(V12, 0);
    Blynk.virtualWrite(V13, 0);
    digitalWrite(LED0, HIGH);
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, LOW);
    digitalWrite(LED3, LOW);
    Blynk.logEvent("alerta", "Leve Vazamento de Gás de baixo Risco! (nivel 1)");
  } 
  else if (nivel == 2) {
    Blynk.virtualWrite(V5, "Vazamento de Gás Perigoso Detectado!");
    Blynk.virtualWrite(V10, 255);
    Blynk.virtualWrite(V11, 255);
    Blynk.virtualWrite(V12, 255);
    Blynk.virtualWrite(V13, 0);
    digitalWrite(LED0, HIGH);
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);
    digitalWrite(LED3, LOW);
    Blynk.logEvent("alerta", "Vazamento de Gás Perigoso Detectado! (nivel 2)");
  } 
  else if (nivel == 3) {
    Blynk.virtualWrite(V5, "Alerta De Vazamento de Gás EXTREMAMENTE PERIGOSO!");
    Blynk.virtualWrite(V10, 255);
    Blynk.virtualWrite(V11, 255);
    Blynk.virtualWrite(V12, 255);
    Blynk.virtualWrite(V13, 255);
    digitalWrite(LED0, HIGH);
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);
    digitalWrite(LED3, HIGH);
    Blynk.logEvent("alerta", "Alerta De Vazamento de Gás EXTREMAMENTE PERIGOSO! (nivel 3)");
  }
  else if (nivel == 4) {
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, LOW);
    digitalWrite(LED3, HIGH);
  }

  delay(500);
}
