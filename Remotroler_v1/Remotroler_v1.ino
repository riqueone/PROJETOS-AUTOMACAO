//De um apaixonado por tecnologia parte três
#include <WiFiClient.h>
#include <ArduinoHttpClient.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecureBearSSL.h>
#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <NTPClient.h>

unsigned long agora=0;
unsigned long antes=0;

int cont=0;
int pont=0;
int tLigLamp;
int tDesLamp;
int tLigBomb;
int pDesBomb;
char carac;
String tex;
byte tamResp;
bool sinal=false;
bool bomb=false;
bool umaVez=true;
byte conexTemp=100;
const String domin="script.google.com";
const String idSheet="AKfycbwiff_i75QkZ3Am_YzdYB086x4J9zUP2xNnvCX99QbKGFV9u_3GO1gL0KcSvqwTNmXZ";
String path="https://"+domin+"/macros/s/"+idSheet+"/exec";
String constantes;

const byte pinLED=2;
const byte pinExt = 5;
const byte pinBom = 12;

const int fuso=-3*3600;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP,fuso);
byte hora;
byte minuto;
int contMin;
int regMin;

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
  pinMode(pinBom, OUTPUT);
  pinMode(pinExt, OUTPUT);

  protec.setInsecure();

  digitalWrite(pinBom, LOW);
  digitalWrite(pinExt, LOW);
  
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
  
  //COLETA DE HORÁRIO DA REDE
  timeClient.update();
  hora=timeClient.getHours();
  minuto=timeClient.getMinutes();
  contMin=(hora*60)+minuto;

  Serial.println("Inicio da Luz: "+String(tLigLamp));
  Serial.println("Fim da Luz: "+String(tDesLamp));
  Serial.println("Inicio da Bomba: "+String(tLigBomb));
  Serial.println("Periodo da Bomba: "+String(pDesBomb));
  Serial.println("Hora: "+String(hora));
  Serial.println("Minuto: "+String(minuto));
  Serial.println("Contador de Minuto: "+String(contMin));

  digitalWrite(pinLED,HIGH);
  contMin--; //Descontar a primeira rodada indevida porém aumenta a velocidade de resposta
}

void loop(){
agora = millis();
  //Relógio interno
  if(agora-antes>=60000 || umaVez){
    umaVez=false;
    contMin++;
    Serial.println(contMin);
    if(contMin>1439){
      contMin=0;
      Serial.println("Virada do Dia");
    }

    //Reinicialização programada
    if(contMin==15){
      Serial.println("Reiniciando...");
      delay(60000);
      ESP.restart();
    }

    //Ativação Iluminação Externa
    if(contMin>=tLigLamp || contMin<=tDesLamp){
      digitalWrite(pinExt, HIGH);
      Serial.println("Lampada ON");
    } else {
      digitalWrite(pinExt, LOW);
      Serial.println("Lampada OFF");
    }

    //Ativação da bomba
    if(contMin==tLigBomb){
      bomb=true;
      digitalWrite(pinBom, bomb);
      Serial.println("Bomba ON");
    }

    //Desativação da Bomba para 2 situações
    if(bomb){
      if(tLigBomb+pDesBomb>1439){
        if (tLigBomb+pDesBomb-1440>=contMin){
          bomb=false;
          digitalWrite(pinBom, bomb);
          Serial.println("Bomba OFF");
        }
      } else {
        if (tLigBomb+pDesBomb<=contMin){
          bomb=false;
          digitalWrite(pinBom, bomb);
          Serial.println("Bomba OFF");
        }
      }
    }

  antes=agora;
  }

  
}
