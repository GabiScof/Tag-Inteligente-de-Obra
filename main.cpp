#include <WiFi.h>
#include <WiFiClientSecure.h>
#include "certificados.h"
#include <MQTT.h>
#include <SPI.h>
#include <MFRC522.h>
#include <GFButton.h>
#include <SQLiteManager.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <uri/UriBraces.h>
#include <Preferences.h>
#include <NimBLEDevice.h>
#include <NimBLEScan.h>
#include <NimBLEBeacon.h>
#include <GxEPD2_BW.h>
#include <U8g2_for_Adafruit_GFX.h>
#include <WebServer.h>
#include <BarcodeGFX.h>
#include <QRCodeGFX.h>
#include <Arduino.h>
#include <Adafruit_BME680.h>
#include <SD_MMC.h>

// Variáveis ----------------------------------------------------------------------------------------

// ESP
RTC_DATA_ATTR int obra_aloc = 0;
JsonDocument resp_busca_visit;
String id_atracoes;
String id_cliente;
int obras_vistas = 0;
int cliente_id = 77;
bool evento = true;
int obras_total = 7; 


// Estado Wiifi
int estadoWifi = 0; // Wifi ESP

// Banco de Dados
SQLiteManager banco; 

// RFID
MFRC522 rfid(47, 17); 
MFRC522::MIFARE_Key chaveA = {{0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}};

// WiFi e MQTT
WiFiClientSecure conexaoSegura; 
MQTTClient mqtt(1000); 

// Sensor Movimento
GFButton sensor(21); // Atenção: Redefinir posição mais tarde no projeto

// LED
int pinoLED = 2; // Atenção: Redefinir posição mais tarde no projeto
GFButton botao(1); // Troca Wifi

// ESP Token
//String token = "1274";

// Preferencias
Preferences preferencias;

// Configurações individuais do ESP32
String ssid = "";
String senhaWiFi = "";
String brokerMQTT = "mqtt.janks.dev.br";
String token = "";

// Dados da obra
String titulo = "";
String descricao = "";
String url = "";

// Controle do E-paper
bool telaBranca = false;
bool atualizarTela = false;
bool exibindoRFID = false;
unsigned long instanteRFID = 0;
const unsigned long duracaoRFID = 6000; // 6 segundos mostrando dados do RFID

// Controle do Beacon
unsigned long ultimaDeteccao = 0;
bool beaconProximo = false;

// Tempo sem detectar Beacon para deixar a tela preta
const unsigned long tempoEspera = 5000;

// E-paper
U8G2_FOR_ADAFRUIT_GFX fontes;
GxEPD2_290_T94_V2 modeloTela(10, 14, 15, 16);
GxEPD2_BW<GxEPD2_290_T94_V2, GxEPD2_290_T94_V2::HEIGHT> tela(modeloTela);
BarcodeGFX codigoBarras(tela);
QRCodeGFX qrcode(tela);

// Beacon
BLEScan* scannerBluetooth;
String idDoMeuBeacon = "00100203-0405-0607-0809-0a0b0c0d0e0f"; // Atenção: Alterar com nosso ID
String idEmissor = "aabbccdd-0000-0000-0000-00000000"+token;
int qtdCadastrados = 0;   // quantos beacons estão realmente cadastrados
String idAtual;
float distancia = -1;
volatile bool novaLeitura = false;
float LIMIAR = 20.0;
int cont = 0;

// Buzzer
int campainhaPassiva = 48;
int frequencia = 220;
int duracaoEmMs = 500;

// Sensor de Distânica
int Prox_trigger = 2;
int Prox_echo = 18;

// Web Servidor
WebServer servidor(80);

// Cadastro do ESP
bool novoCadastro = false;

// Janela Móvel
const int JANELA_PROX = 10; 
float leiturasProx[JANELA_PROX];
int indiceProx = 0;
int qtdProx = 0;
float mediaProx = -1;
const int JANELA = 5;       
const int MAX_BEACONS = 10; 
JsonDocument idBeacon[MAX_BEACONS];

// Música
#define BPM 150 
#define NOTE_E3  165
#define NOTE_C4  262
#define NOTE_D4  294
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_FS4 370
#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_D5  587
#define NOTE_E5  659
#define NOTE_G5  784
#define REST     0


// Distância Beacon
const float A_PERTO = -48.5f, N_PERTO = 2.05f;
const float A_LONGE = -67.1f, N_LONGE = 2.55f;
const float RSSI_CORTE = -60.0f;   // entre o 1 m (−49) e o 2 m (−75)

String nome = "LIENG";

// Millis
unsigned long instanteAnterior = 0;
unsigned long instanteAnterior2 = 0;
unsigned long instanteAnterior3 = 0;

// Funções ----------------------------------------------------------------------------------------

// Desenho no Epaper

int desenharTextoQuebrado(const String& texto, int x, int yInicial, int larguraMax, int alturaLinha, int maxLinhas) {
  int y = yInicial;
  int linhaAtualCount = 0;
  String linha = "";
  int inicio = 0;

  while (inicio < (int)texto.length() && linhaAtualCount < maxLinhas) {
    int espaco = texto.indexOf(' ', inicio);
    String palavra = (espaco == -1) ? texto.substring(inicio) : texto.substring(inicio, espaco);
    String teste = (linha.length() == 0) ? palavra : (linha + " " + palavra);
    
    if (fontes.getUTF8Width(teste.c_str()) <= larguraMax) {
      linha = teste;
    } 
    
    else {
      if (linha.length() > 0) {
        fontes.setCursor(x, y);
        fontes.print(linha);
        y += alturaLinha;
        linhaAtualCount++;
        linha = palavra;
      } 
      else {
        // Palavra única maior que a largura máxima
        fontes.setCursor(x, y);
        fontes.print(palavra);
        y += alturaLinha;
        linhaAtualCount++;
        linha = "";
      }
    }
    if (espaco == -1) break;
    inicio = espaco + 1;
  }

  if (linha.length() > 0 && linhaAtualCount < maxLinhas) {
    fontes.setCursor(x, y);
    fontes.print(linha);
    y += alturaLinha;
  }
  return y; 
}



// Cálcula distância do Beacon
float calcularDistancia(float rssi) {
  if (rssi >= 0) return -1.0f;
  float d;
  if (rssi >= RSSI_CORTE) d = powf(10.0f, (A_PERTO - rssi) / (10.0f * N_PERTO));
  else                    d = powf(10.0f, (A_LONGE - rssi) / (10.0f * N_LONGE));
  return roundf(d * 100.0f) / 100.0f;
}


// Música
struct Nota {
  int frequencia;
  int divisor; 
};

Nota melodia[] = {
  {NOTE_E3, 8}, {NOTE_E3, 8}, {NOTE_E4, 8}, {NOTE_E3, 8}, {NOTE_E3, 8}, {NOTE_E4, 8}, {NOTE_E3, 8}, {NOTE_E3, 8},
  {NOTE_E4, 8}, {NOTE_E3, 8}, {NOTE_E3, 8}, {NOTE_E4, 8}, {NOTE_E3, 8}, {NOTE_E4, 4}, {NOTE_F4, 8},
  {NOTE_E3, 8}, {NOTE_E3, 8}, {NOTE_E4, 8}, {NOTE_E3, 8}, {NOTE_E3, 8}, {NOTE_E4, 8}, {NOTE_E3, 8}, {NOTE_E3, 8},
  {NOTE_E4, 8}, {NOTE_E3, 8}, {NOTE_E3, 8}, {NOTE_E4, 8}, {NOTE_E3, 8}, {NOTE_E4, 4}, {NOTE_F4, 8},
  {NOTE_G4, 12}, {NOTE_E4, 12}, {NOTE_C4, 12},
  {NOTE_G4, 12}, {NOTE_E4, 12}, {NOTE_C4, 12},
  {NOTE_G4, 12}, {NOTE_E4, 12}, {NOTE_C4, 12},
  {NOTE_G4, 12}, {NOTE_E4, 12}, {NOTE_C4, 12},
  {NOTE_A4, 12}, {NOTE_FS4, 12}, {NOTE_D4, 12},
  {NOTE_A4, 12}, {NOTE_FS4, 12}, {NOTE_D4, 12},
  {NOTE_A4, 12}, {NOTE_FS4, 12}, {NOTE_D4, 12},
  {NOTE_A4, 12}, {NOTE_FS4, 12}, {NOTE_D4, 12},
  {NOTE_B4, 12}, {NOTE_FS4, 12}, {NOTE_D4, 12},
  {NOTE_B4, 12}, {NOTE_FS4, 12}, {NOTE_D4, 12},
  {NOTE_B4, 12}, {NOTE_FS4, 12}, {NOTE_D4, 12},
  {NOTE_B4, 12}, {NOTE_FS4, 12}, {NOTE_D4, 12},
  {NOTE_B4, 12}, {NOTE_G4, 12}, {NOTE_E4, 12},
  {NOTE_B4, 12}, {NOTE_G4, 12}, {NOTE_E4, 12},
  {NOTE_A4, 12}, {NOTE_FS4, 12}, {NOTE_D4, 12},
  {NOTE_A4, 12}, {NOTE_FS4, 12}, {NOTE_D4, 12},
  {NOTE_E5, 4}, {NOTE_E5, 4}, {NOTE_D5, 8}, {NOTE_E5, 4}, {NOTE_G5, 8},
  {NOTE_E5, 2}, {REST, 2},
  {NOTE_E5, 4}, {NOTE_E5, 4}, {NOTE_D5, 8}, {NOTE_E5, 4}, {NOTE_C5, 8},
  {NOTE_D5, 2}, {REST, 2},
  {NOTE_E5, 4}, {NOTE_E5, 4}, {NOTE_D5, 8}, {NOTE_E5, 4}, {NOTE_G5, 8},
  {NOTE_E5, 2}, {REST, 4}, {NOTE_D5, 8}, {NOTE_E5, 8},
  {NOTE_F4, 4}, {NOTE_G4, 4}, {NOTE_A4, 4}, {NOTE_C5, 4},
  {NOTE_D5, 4}, {NOTE_B4, 4}, {NOTE_E4, 2}
};


void tocarMusica() {
  float duracaoCompasso = (60000.0 / BPM) * 4.0;
  int totalNotas = sizeof(melodia) / sizeof(melodia[0]);

  for (int i = 0; i < totalNotas; i++) {
    int duracaoNota = duracaoCompasso / melodia[i].divisor;
    if (melodia[i].frequencia != REST) {
      tone(campainhaPassiva, melodia[i].frequencia, duracaoNota * 0.9);
    }
    delay(duracaoNota);
    noTone(campainhaPassiva);
  }
}

// Leitura e Janela Móvel
float adicionarLeituraProx(float valor) {
  leiturasProx[indiceProx] = valor;
  indiceProx = (indiceProx + 1) % JANELA_PROX;   // buffer circular
  if (qtdProx < JANELA_PROX) qtdProx++;

  float soma = 0;
  for (int i = 0; i < qtdProx; i++) soma += leiturasProx[i];
  mediaProx = soma / qtdProx;
  return mediaProx;
}

struct MediaMovel {
  float leituras[JANELA];
  int indice = 0;
  int quantidade = 0;
  int rejeitadas = 0;         // outliers seguidos
  float media = 0;            // agora em dBm; "sem leitura" = quantidade == 0

  void adicionar(float valor) {
    leituras[indice] = valor;
    indice = (indice + 1) % JANELA;
    if (quantidade < JANELA) quantidade++;

    float soma = 0;
    for (int i = 0; i < quantidade; i++) soma += leituras[i];
    media = soma / quantidade;
  }
};MediaMovel mediaBeacon[MAX_BEACONS];   // uma média para cada beacon


// Botão
void botaoPressionado (GFButton& botaoDoEvento) {
 Serial.println("Botão foi pressionado!");
 if (estadoWifi == 1){
  estadoWifi = 0;
  
 }
 else {
  estadoWifi = 1;
 }
 preferencias.putInt("estadoWifi", estadoWifi);
  esp_restart();
} 


// Página Web ESP
void paginaESP() {
    File arquivo = LittleFS.open("/cadastroESP.html", "r");
    if (!arquivo) {
        servidor.send(404, "text/plain","Arquivo HTML nao encontrado!");
        return;
    }
    servidor.streamFile(arquivo, "text/html; charset=UTF-8");
    arquivo.close();
}

// Receber e salvar os dados do formulário
void salvarCadastroESP() {

    // Recuperar os dados enviados pelo HTML
    String novoSSID = servidor.arg("ssid");
    String novaSenha = servidor.arg("senha");
    String novoBroker = servidor.arg("broker");
    String novoToken = servidor.arg("token");

    // Apagar dados antigos da obra se o token mudou
    if (novoToken != token) {
        preferencias.remove("titulo");
        preferencias.remove("descricao");
        preferencias.remove("url");
    }

    // Salvar as configurações do totem
    preferencias.putString("ssid", novoSSID);
    preferencias.putString("senhaWiFi", novaSenha);
    preferencias.putString("brokerMQTT", novoBroker);
    preferencias.putString("token", novoToken);

    // Exibir informações no monitor serial
    Serial.println("Configuracoes salvas!");
    Serial.println("SSID: " + novoSSID);
    Serial.println("Broker MQTT: " + novoBroker);
    Serial.println("Token: " + novoToken);

    // Responder ao navegador
    servidor.send(200,"text/html; charset=UTF-8","<h2>Configuração salva com sucesso!</h2>");

    novoCadastro = true;
}


// Desenho no E-paper
void desenharObra() {
    // QR Code
    tela.fillScreen(GxEPD_WHITE);
    fontes.setForegroundColor(GxEPD_BLACK);
    fontes.setBackgroundColor(GxEPD_WHITE);
    fontes.setFontMode(1);

    const int qrX = 176;  
    const int qrLargura = 116;
    qrcode.setScale(3);
    qrcode.draw(url, qrX, 0);
    fontes.setFont(u8g2_font_helvB08_te); 
    const char* cta = "Saiba mais";
    int ctaLargura = fontes.getUTF8Width(cta);
    int ctaX = qrX + (qrLargura - ctaLargura) / 2;
    fontes.setCursor(ctaX, 120);  
    fontes.print(cta);

    // Titulo
    const int margemEsq = 4;
    const int larguraTexto = qrX - margemEsq - 6; // ~166px livres sem encostar no QR
    fontes.setFont(u8g2_font_helvB12_te);
    int proxY = desenharTextoQuebrado(titulo, margemEsq, 15, larguraTexto, 15, 2);
    tela.drawFastHLine(margemEsq, proxY - 9, larguraTexto, GxEPD_BLACK);

    // Resumo 
    fontes.setFont(u8g2_font_helvR10_te);
    desenharTextoQuebrado(descricao, margemEsq, proxY + 4, larguraTexto, 13, 6);

    // -------------------------------------------------
    // tela.fillScreen(GxEPD_WHITE);

    // // QR Code
    // qrcode.setScale(3);
    // qrcode.draw(url, 180, 0);

    // // Título
    // fontes.setFont(u8g2_font_helvR12_te);
    // fontes.setFontMode(1);
    // fontes.setCursor(5, 20);

    // if (titulo.length() > 20) {
    //   int idx = titulo.lastIndexOf(" ", 20);
    //   if (idx < 0) {
    //       idx = 20;
    //   }
    //   fontes.print(titulo.substring(0, idx));
    //   fontes.setCursor(5, 35);
    //   fontes.print(titulo.substring(idx));
    // } 
    // else {
    //   fontes.print(titulo);
    // }

    // // Descrição
    // fontes.setFont(u8g2_font_helvR10_te);
    // fontes.setFontMode(1);
    // int j = 0;
    // for (unsigned int i = 0; i < descricao.length(); i += 25) {
    //     fontes.setCursor(6, 60 + j);
    //     fontes.print(descricao.substring(i, i + 25));
    //     j += 15;
    //     // Evita ultrapassar a altura da tela
    //     if (60 + j > 120) {
    //       break;
    //     }
    // }

    tela.display(true);
    telaBranca = true;
    evento = false;

    Serial.println("E-paper atualizado!");
}

void telaPreta() {
    tela.fillScreen(GxEPD_BLACK);
    tela.display(true);
    telaBranca = false;
    Serial.println("E-paper: tela preta");
}

// Beacon 
float calcularDistancia(int potenciaSinal) {
  if (potenciaSinal == 0) { return -1.0; } // erro
    int referencia = -59; // dBm
    float razao = potenciaSinal * 1.0 / referencia;
    float distancia;
    if (razao < 1.0) { distancia = pow(razao, 10); }
    else {distancia = (0.89976) * pow(razao, 7.7095) + 0.111;}
  return (float)(int)(distancia * 10 + 0.5) / 10.0;
}

class MeuRastreador: public NimBLEScanCallbacks {
  void onResult(const NimBLEAdvertisedDevice* dispositivoBluetooth) override {
    std::string dadosFabricante = dispositivoBluetooth->getManufacturerData();
    if (dadosFabricante.length() != 25) { return; } // não é Beacon
      NimBLEBeacon oBeacon = NimBLEBeacon();
      oBeacon.setData((uint8_t*)dadosFabricante.data(), (uint8_t)dadosFabricante.length());
      String idDispositivo = oBeacon.getProximityUUID().toString().c_str();
      if (idDispositivo == idDoMeuBeacon) {
        scannerBluetooth->stop();
        int potencia = dispositivoBluetooth->getRSSI();
        float distancia = calcularDistancia(potencia);
        Serial.printf("Beacon a %.1f metros!\n", distancia);
        // Se pessoa perto da obra, E-paper acende com dados da obra
        if (distancia >= 0 && distancia < 2) {
          ultimaDeteccao = millis();
          beaconProximo = true;
        }
      }

      
    idDispositivo.toLowerCase();
    const int qtdBeacons = min(qtdCadastrados, MAX_BEACONS);
    int j = -1;

    for (int k = 0; k < qtdBeacons; k++) {
      if (idDispositivo == idBeacon[k]["id_beacon"].as<String>()) {
        j = k;
        break;
      }
    }

    if (j < 0) return; 
    int rssi = dispositivoBluetooth->getRSSI();
    if (rssi >= 0) return; 
    MediaMovel& mm = mediaBeacon[j];

    if (mm.quantidade >= 3 && fabs(rssi - mm.media) > 10) {
     mm.rejeitadas++;
      if (mm.rejeitadas < 5) return;
     mm.quantidade = 0;
    mm.indice = 0;
   }
    mm.rejeitadas = 0;
    mm.adicionar(rssi);                    
    int maisProximo = -1;

    for (int k = 0; k < qtdBeacons; k++) {
     if (mediaBeacon[k].quantidade == 0) continue;   
     if (maisProximo < 0 || mediaBeacon[k].media > mediaBeacon[maisProximo].media)
       maisProximo = k;
   }

   idAtual = idBeacon[maisProximo]["id_beacon"].as<String>();
   distancia = calcularDistancia(mediaBeacon[maisProximo].media); 
   novaLeitura = true;

    Serial.printf("Beacon %d: RSSI %d dBm | média %.1f dBm (%d amostras) | dist %.2f m | Amostra número : %d\n",
                 j, rssi, mm.media, mm.quantidade, calcularDistancia(mm.media), cont++);
    }

};


// Sensor de Movimento
void movimento (GFButton& sensor) { 
  Serial.println("Movimento detectado!"); 
  digitalWrite(pinoLED, LOW); 
} 

void inercia (GFButton& sensor) { 
  Serial.println("Inércia detectada!"); 
  digitalWrite(pinoLED, HIGH); 
} 

// RFID
String lerTextoDoBloco(byte bloco) { 
  byte tamanhoDados = 18; 
  char dados[tamanhoDados]; 
  MFRC522::StatusCode status = rfid.PCD_Authenticate( 
    MFRC522::PICC_CMD_MF_AUTH_KEY_A, 
    bloco, &chaveA, &(rfid.uid) 
  ); 
  if (status != MFRC522::STATUS_OK) { return ""; } 
  status = rfid.MIFARE_Read(bloco, 
              (byte*)dados, &tamanhoDados); 
  if (status != MFRC522::STATUS_OK) { return ""; } 
  dados[tamanhoDados - 2] = '\0'; 
  return String(dados); 
}

// RFID
String lerRFID() { 
  String id = ""; 
  for (byte i = 0; i < rfid.uid.size; i++) { 
    if (i > 0) { 
      id += " "; 
    } 
    if (rfid.uid.uidByte[i] < 0x10) { 
      id += "0"; 
    } 
    id += String(rfid.uid.uidByte[i], HEX); 
  } 
  id.toUpperCase(); 
  return id; 
}


// WiFi e MQTT
void reconectarWiFi() { 
  if (WiFi.status() != WL_CONNECTED) { 
    WiFi.begin(ssid, senhaWiFi); 
    Serial.print("Conectando ao WiFi...");
    
    int contador = 0;
    while (WiFi.status() != WL_CONNECTED) { 
      Serial.print("."); 
      delay(1000); 
      if (contador == 5){
        return;
      }
      contador ++;

    } 
    Serial.print("conectado!\nEndereço IP: "); 
    Serial.println(WiFi.localIP()); 
  } 
} 

void recebeuMensagem(String topico, String conteudo) { 
  Serial.println(topico + ": " + conteudo); 
  if (topico == "obra/"+token){
    JsonDocument dados_obras;
    deserializeJson(dados_obras,conteudo);

    // Armazena os dados recebidos da obra em preferencias
    preferencias.putString("titulo", String(dados_obras["titulo"]));
    preferencias.putString("descricao", String(dados_obras["descricao"]));
    preferencias.putString("url", String(dados_obras["url"]));

    titulo = preferencias.getString("titulo", "");
    descricao = preferencias.getString("descricao", "");
    url = preferencias.getString("url", "");

    atualizarTela = true;
  }
  else if(topico==("resultado_busca_visitante/"+ String(obra_aloc))){
    JsonDocument mensagem;
    deserializeJson(mensagem,conteudo);
    nome = String(mensagem["nome"]);
    int cont = 0; //contador de obras vistas
    JsonDocument lista;
    String aaa = String(mensagem["obras_vistas"]);
    deserializeJson (lista,String(mensagem["obras_vistas"]));
    if(lista[obra_aloc]==0){
      //Serial.print("cheguei");
      lista[obra_aloc] =1;
      String atualizado1;
      serializeJson(lista,atualizado1);
      mensagem["obras_vistas"] = atualizado1;
      mensagem["cliente_id"]= mensagem["ID_CLIENTE"];
      String atualizado;
      serializeJson(mensagem,atualizado);
      mqtt.publish("Atualiza_vis/"+ String(obra_aloc),atualizado, false,1);
    }
    for(int i =0;i<lista.size();i++){
      if(lista[i]==1){
        cont++;
      }
    }
    obras_vistas = cont;
    if(obras_vistas == obras_total){
      JsonDocument mensagem_evento;
      String mensangem_mqtt;
      mensagem_evento["ver"] = true;
      serializeJson(mensagem_evento,mensangem_mqtt);
      mqtt.publish(("Teste_evento/"+ String(obras_vistas)), mensangem_mqtt);
    }
    tela.fillScreen(GxEPD_WHITE);
    fontes.setFont( u8g2_font_helvB18_te );
    fontes.setFontMode(1);
    fontes.setCursor(90, 25);
    fontes.print("Bem vindo");

    fontes.setFont( u8g2_font_helvR18_te );
    fontes.setFontMode(1);
    fontes.setCursor(120, 65);
    fontes.print(nome);
    


    fontes.setCursor(70, 110);
    fontes.print("Obras vistas "+ String(obras_vistas) +"/"+String(obras_total));
    tela.display(true);

    telaBranca = true;
    exibindoRFID = true;
    instanteRFID = millis();
    evento = true;
  }
   else if (topico == ("Teste_evento/"+ String(obras_vistas)))
    {
    JsonDocument mensagem;
    deserializeJson(mensagem,conteudo);
    Serial.print(String(mensagem["ver"]));
    if(mensagem["ver"]){
      
      tela.fillScreen(GxEPD_WHITE);
      fontes.setFont(u8g2_font_helvB18_te);
      fontes.setFontMode(1);
      fontes.setCursor(100, 20);
      fontes.print("Parabéns");

      fontes.setFont(u8g2_font_helvB10_te);
      fontes.setFontMode(1);
      fontes.setCursor(20, 45);
      fontes.print("Você viu todas as obras da exposição.");
      fontes.setCursor(50, 60);
      fontes.print("Vá até a loja de lembrancinha");
      fontes.setCursor(90, 75);
      fontes.print("buscar seu prêmio");
      fontes.setFont( u8g2_font_helvR12_te );
      fontes.setFontMode(1);
      tela.display(true);
      tocarMusica();
      evento = true;
      

    }
  }
}

void reconectarMQTT() { 
  if (!mqtt.connected()) { 
    Serial.print("Conectando MQTT..."); 
    while(!mqtt.connected()) { 
      mqtt.connect("Brownie1", "aula", "zowmad-tavQez"); 
      Serial.print("."); 
      delay(1000); 
    } 
    Serial.println(" conectado!"); 
    
    // Tópicos Inscritos
    mqtt.subscribe("obra/"+token, 1);
    mqtt.subscribe("Atualiza_vis/"+ String(obra_aloc), 1); // qos = 1
    mqtt.subscribe(("resultado_busca_visitante/"+ String(obra_aloc)), 1);
  } 
}


// Setup ----------------------------------------------------------------------------------------

void setup() { 
  Serial.begin(115200); 
  delay(500); 

  // Preferences
  preferencias.begin("museu");

  // Carregar estado WiFi
  estadoWifi = preferencias.getInt("estadoWifi", 0);

  // Carregar os dados salvos
  ssid = preferencias.getString("ssid", "");
  senhaWiFi = preferencias.getString("senhaWiFi", "");
  brokerMQTT = preferencias.getString("brokerMQTT", "mqtt.janks.dev.br");
  token = preferencias.getString("token", "");

  // Dados da obra
  titulo = preferencias.getString("titulo", "");
  descricao = preferencias.getString("descricao", "");
  url = preferencias.getString("url", "");

  id_atracoes  = preferencias.getString("id_atracoes",String(obra_aloc));

  // Pin Mode
  botao.setHoldHandler(botaoPressionado);
  pinMode(campainhaPassiva, OUTPUT);
  pinMode(Prox_trigger, OUTPUT);
  pinMode(Prox_echo, INPUT);
  digitalWrite(Prox_trigger, LOW);

  // Beacon Id
  JsonDocument novo;
  novo["id_beacon"] = "00100203-0405-0607-0809-0a0b0c0d0e0f";
  idBeacon[qtdCadastrados++] = novo;
  novo["id_beacon"] = "c59d8c97-6a1e-4519-8651-6efcba9f606d";
  idBeacon[qtdCadastrados++] = novo;

  
  if (estadoWifi == 0){
    // Página Web
    WiFi.softAP("museu", "senha123"); 
    Serial.println("WiFi Access Point iniciado!"); 
    Serial.println("IP: " + WiFi.softAPIP().toString()); 
    servidor.on("/cadastroESP", HTTP_GET, paginaESP); 
    servidor.on("/cadastroESP", HTTP_POST, salvarCadastroESP);
    servidor.begin();

    // QR Code WiFi
    tela.init();
    tela.setRotation(3);
    fontes.begin(tela);
    fontes.setForegroundColor(GxEPD_BLACK);
    tela.fillScreen(GxEPD_BLACK);
    tela.display(true);
    telaBranca = false;
    qrcode.setScale(3);
    qrcode.draw("192.168.4.1/cadastroESP", 180, 0);
    tela.display(true);
  }
  else{
    // E-paper
    tela.init();
    tela.setRotation(3);
    fontes.begin(tela);
    fontes.setForegroundColor(GxEPD_BLACK);
    tela.fillScreen(GxEPD_BLACK);
    tela.display(true);
    telaBranca = false;

    // Beacon
    NimBLEDevice::init("");
    scannerBluetooth = NimBLEDevice::getScan();
    scannerBluetooth->setScanCallbacks(new MeuRastreador());
    // NimBLEBeacon beacon;
    // beacon.setProximityUUID(NimBLEUUID(idEmissor.c_str()));
    // beacon.setMajor(1);
    // beacon.setMinor(1);
    // beacon.setSignalPower(-59);
    // NimBLEAdvertisementData dados;
    // dados.setFlags(0x06);
    // dados.setManufacturerData(beacon.getData());
    // NimBLEAdvertising* transmissor =NimBLEDevice::getAdvertising();
    // transmissor->setAdvertisementData(dados);
    // transmissor->start();
   
    Serial.println("UUID emitido: " + idEmissor);

    // Sensor Movimento
    sensor.setPressHandler(inercia); 
    sensor.setReleaseHandler(movimento); 

    // LED
    pinMode(pinoLED, OUTPUT);  
    digitalWrite(pinoLED, HIGH); 

    pinMode(10,OUTPUT);
    pinMode(14,OUTPUT);
    pinMode(15,OUTPUT);

    // RFID
    SPI.begin(); 
    rfid.PCD_Init();

    // WiFi e MQTT
    reconectarWiFi(); 
    conexaoSegura.setCACert(certificado1); 
    mqtt.begin(brokerMQTT.c_str(), 8883, conexaoSegura); 
    mqtt.onMessage(recebeuMensagem); 
    mqtt.setKeepAlive(10); 
    mqtt.setWill("tópico da desconexão", "conteúdo"); 
    reconectarMQTT(); 
  }

  // Banco de Dados
    if (!LittleFS.begin(false)) { 
      Serial.println("Erro LittleFS!"); 
      while (true); 
    } 
    try { 
      banco.open("/littlefs/banco.db"); 
    } 
    catch (const std::exception &e) { 
      Serial.println(e.what()); 
      while (true); 
    }

} 


// loop ----------------------------------------------------------------------------------------

void loop() {
  // Botão
  botao.process(); 

 

  // Verificar se houve um novo cadastro pelo site
  if (estadoWifi == 0){
     // Página Web
    servidor.handleClient(); 
    int numeroDeConexoes = WiFi.softAPgetStationNum(); 
  }
  else{

    // Beacon
    scannerBluetooth->getResults(500, false);
    unsigned long instanteAtual = millis(); 
    if (instanteAtual > instanteAnterior + 100) { 
      instanteAnterior = instanteAtual;

      if(distancia < LIMIAR){
        JsonDocument dados; 
        dados["dist"] = distancia; 
        dados["id_beacon"] = idAtual;
        dados["id_atracoes"] = id_atracoes;
        String textoJson; 
        serializeJson(dados, textoJson);
        mqtt.publish("B1/beacons", textoJson); 
        Serial.println("Json Enviado");
    }
    
    if (instanteAtual > instanteAnterior2 + 10) { 
      instanteAnterior2 = instanteAtual;
      digitalWrite(Prox_trigger, LOW);
      delayMicroseconds(5);
      digitalWrite(Prox_trigger, HIGH);
      delayMicroseconds(10);
      digitalWrite(Prox_trigger, LOW);
      unsigned long tempo = pulseIn(Prox_echo, HIGH, 30000);
      Serial.print("Tempo ECHO: ");
      Serial.print(tempo);
      Serial.println(" us");

      if (tempo == 0) {
        Serial.println("ERRO: Sem retorno do sensor!");
      } 
      else {
        float distancia2 = tempo * 0.0343 / 2.0;
        adicionarLeituraProx(distancia2);
        Serial.printf("Distancia: %.1f cm | média móvel: %.1f cm (%d amostras)\n",distancia2, mediaProx, qtdProx);
        if (qtdProx >= (JANELA_PROX - 3) && distancia2 <= 10) {
          tone(campainhaPassiva, 300, 500);
          delay(500);
          noTone(campainhaPassiva);
          fontes.setFont( u8g2_font_helvB24_te ); 
          fontes.setFontMode(1);
          tela.fillScreen(GxEPD_WHITE);
          fontes.setCursor(60, 75); 
          fontes.print("Afaste-se!!!!"); 
          tela.display(true);
          evento = true;
          telaBranca = true;
        }
      }
    }

    // Sensor Movimento
    sensor.process(); 

    // RFID
    if (rfid.PICC_IsNewCardPresent() && 
      rfid.PICC_ReadCardSerial()){ 
      String id = lerRFID(); 
      Serial.println("UID: " + id); 
      String texto = lerTextoDoBloco(6); 
      Serial.println("Bloco 6: " + texto); 
      
      JsonDocument mqtt_rfid;
      mqtt_rfid["id"] = id;
      mqtt_rfid["id_obra"] = obra_aloc;
      String string_busca;
      serializeJson(mqtt_rfid, string_busca); 
      mqtt.publish("busca_visitante",string_busca, false,1);

      rfid.PICC_HaltA(); 
      rfid.PCD_StopCrypto1(); 

      // MQTT
      mqtt.publish("saida/RFID", texto);
    }

    // Se passaram 5 segundos sem detectar o Beacon próximo
    // Se passaram X segundos sem detectar o Beacon próximo
    if (beaconProximo && millis() - ultimaDeteccao >= tempoEspera) {
      beaconProximo = false;
      Serial.println("Visitante se afastou!");
    }

    // Verifica se o tempo de exibição da tela do RFID terminou
    if (exibindoRFID && (millis() - instanteRFID >= duracaoRFID)) {
      exibindoRFID = false;
      atualizarTela = true; // Força redesenhar a obra ou apagar a tela no próximo passo
    }

    // Se estiver exibindo a tela do RFID, mantém ela na tela até vencer o tempo
    if (exibindoRFID) {
      // Não faz nada aqui para não sobrescrever nem apagar a tela do RFID
    }
    // Caso contrário, se houver obra cadastrada e beacon próximo, mantém a obra na tela
    else if (beaconProximo && titulo.length() > 0) {
      if (!telaBranca || atualizarTela) {
        desenharObra();
        atualizarTela = false;
      }
    }
    // Se não estiver exibindo RFID e não houver beacon próximo (ou não houver obra), deixa a tela preta
    else {
      if (telaBranca) {
        telaPreta();
      }
    }
    
    // WiFi e MQTT
    reconectarWiFi(); 
    reconectarMQTT(); 
    mqtt.loop(); 
    }
  }
}
