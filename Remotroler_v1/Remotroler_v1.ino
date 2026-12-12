//De um apaixonado por tecnologia parte três
#include <WiFiClient.h>
#include <ArduinoHttpClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <ESP8266WiFi.h>

unsigned long agora=0;
unsigned long antes=0;

int cont=0;
int valGet;
int stsRespServ;
bool sinal=false;
const byte pinLED=2;
unsigned char conexTemp=100;
const String domin="script.google.com";
const String idSheet="AKfycbx2QUAU1Vhba2H1UsWmBi8yztqAacB_1A06ah4NGR_4hrvAPcGeYLjHqucZr8HLT2x-";
String path="https://"+domin+"/macros/s/"+idSheet+"/exec";
String resp;
String url;

const char* rede = "Dalekinho";
const char* senha = "banacafalata";

WiFiClientSecure protec; //Por usar o protocolo HTTPS, é necessário algumas credenciais de segurança
HttpClient http = HttpClient(protec, domin, 443); // 443 é a porta usada pelo protocolo HTTPS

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
  analogWrite(pinLED,40);
  delay(1000);
//PRECISO COLETAR AS INFORMAÇÕES DE COTROLE ANTES DE ENTRAR NO LOOP
//teste
  url=path+"?temp=66";
    Serial.println(url);
  valGet=http.get(url);
    Serial.println(valGet);

  if (valGet==0){
    stsRespServ=http.responseStatusCode();
      if (stsRespServ >= 200 && stsRespServ <= 302) { //Pode até aparentere ser um ERRO quando o servidor do APP SCRIPT responde com um 302, mas o fato é que ele SEMPRE responde com 302!!!!
        resp=http.responseBody(); //É necessário para fechar a conversa entre o ESP e o servidor.
          http.endRequest(); //Finaliza e apaga os dados das requisições
            Serial.println("Disparado :)");
      } else {
        Serial.println("Erro no Servidor :/ ->respServ:"+String(stsRespServ));
      }
  } else {
    Serial.println("Conexão Falha :'( ->respGet:"+String(valGet));
    protec.stop();//Encerra a requisição apagando todos os dados gerados a partir da ultima requisição. MUUUITO IMPORTANTE PARA A ESTABILIDADE A LONGO PRAZO, POIS EM QUEDAS DE CONEXÃO O COMANDO DE RETORNO PODE SER PERDIDO E OS DADOS DE ENTRADA FICARÃO SALVOS NA MEMÓRIA ATÉ CAUSAR UM ERRO QUE CAUSA TODO O TRAVAMENTO DA REDE
  }

  digitalWrite(pinLED,HIGH);
}


void loop(){

}