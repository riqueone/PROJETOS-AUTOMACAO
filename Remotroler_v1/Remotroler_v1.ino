//De um apaixonado por tecnologia parte três
#include <WiFiClient.h>
#include <ArduinoHttpClient.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <ESP8266WiFi.h>
#include <NTPClient.h>

unsigned long agora=0;
unsigned long antes=0;

int cont=0;
int pont=0;
int tLigLamp;
int tDesLamp;
int tLigBomb;
int pDesBomb;
int valGet;
int stsRespServ;
char carac;
String tex;
byte tamResp;
bool sinal=false;
const byte pinLED=2;
byte conexTemp=100;
const String domin="script.google.com";
const String idSheet="AKfycbwiff_i75QkZ3Am_YzdYB086x4J9zUP2xNnvCX99QbKGFV9u_3GO1gL0KcSvqwTNmXZ";
String path="https://"+domin+"/macros/s/"+idSheet+"/exec";
String constantes;

const char* rede = "Dalekinho";
const char* senha = "banacafalata";

WiFiClientSecure protec; //Por usar o protocolo HTTPS, é necessário algumas credenciais de segurança
HttpClient http = HttpClient(protec, domin, 443); // 443 é a porta usada pelo protocolo HTTPS

String valoresInit() {
  std::unique_ptr<BearSSL::WiFiClientSecure> client(new BearSSL::WiFiClientSecure);
  client->setInsecure(); // Ignora validação de certificado SSL

  HTTPClient http;
  // Obrigatório para o ESP8266 seguir o redirecionamento 302 do Google Apps Script
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

  String info = "-1"; // -1 indica falha na leitura

  if (http.begin(*client, path)) {
    int httpCode = http.GET();

    if (httpCode == HTTP_CODE_OK) {
      String externo = http.getString();
      externo.trim(); // Remove espaços ou quebras de linha extras

      info = externo;
    } else {
      Serial.printf("Erro HTTP: %d (%s)\n", httpCode, http.errorToString(httpCode).c_str());
      ESP.restart();
    }
    http.end();
  } else {
    Serial.println("Falha ao iniciar conexão HTTPS.");
    ESP.restart();
  }

  return info;
}

void setup(){
  Serial.begin(115200);
  
  pinMode(pinLED, OUTPUT);

  protec.setInsecure();
  
  WiFi.begin(rede, senha);
  while(!WiFi.isConnected()){
    agora=millis();
      if (agora-antes>conexTemp){
        Serial.print("=");
        digitalWrite(pinLED,sinal);
        sinal=!sinal;
        cont++;
        antes=agora;
      }
      if (cont>3000){
        ESP.restart();
      }
  }
  Serial.println("| Conectado.");
  analogWrite(pinLED,240);
  delay(1000);
//PRECISO COLETAR AS INFORMAÇÕES DE COTROLE ANTES DE ENTRAR NO LOOP
//teste
  constantes=valoresInit();
  Serial.println(constantes);
  
  //DECODIFICANDO CONSTANTES
  cont=0;
  tamResp=constantes.length();

    while (cont < tamResp){
      carac = constantes.charAt(cont);

      if (pont==0){
        if (carac != '_'){
          tex=tex+carac;
        } else {
          tLigLamp=tex.toInt();
          tex="";
          pont++;
        }
      } else {
        if (pont==1){
          if (carac != '_'){
            tex=tex+carac;
          } else {
            tDesLamp=tex.toInt();
            tex="";
            pont++;
          } 
        } else {
          if (pont==2){
            if (carac != '_'){
              tex=tex+carac;
            } else {
              tLigBomb=tex.toInt();
              tex="";
              pont++;
            }
          } else {
            if (pont==3){
              if (carac != '_'){
                tex=tex+carac;
              } else {
                pDesBomb=tex.toInt();
              }
            }
          }
            
        }
          
      }

    cont++;  
    }

  Serial.println("Inicio da Luz: "+String(tLigLamp));
  Serial.println("Fim da Luz: "+String(tDesLamp));
  Serial.println("Inicio da Bomba: "+String(tLigBomb));
  Serial.println("Periodo da Bomba: "+String(pDesBomb));

  digitalWrite(pinLED,HIGH);
}


void loop(){

}