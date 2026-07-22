#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include<string>
#include<Ticker.h>
#define RELAY1 25
#define RELAY2 26
#define ACS712 34
#define ESP32_DIODE 2

using namespace std;

WiFiClientSecure espClient;
PubSubClient client(espClient);

Ticker timerWorker;

const char *ssid ="Whitney";
const char *password = "Twi3rdz4K4rol4";
const char * mqtt_server = "e89fdb98f6da407abbedd68e8656dcd3.s1.eu.hivemq.cloud";

#define MSG_BUFFER_SIZE (50)
char msg[MSG_BUFFER_SIZE];

bool sendPowerStatus = false;

void reConnect();

void setRelayMode(int relayPort, string mode){
   if (mode=="ON") {digitalWrite(relayPort, HIGH);} else{digitalWrite(relayPort, LOW);}
  Serial.print("For relay on port: ");
  Serial.print(relayPort);
  Serial.print(" mode set to: ");
  Serial.println(mode.c_str());
}

void mqtt_callback(char* topic, byte* payload, unsigned int length){
  Serial.println("Message arrived!");
  Serial.print(topic);
  Serial.print(": ");
  string strPayload(reinterpret_cast<const char*>(payload), length);
  Serial.println(strPayload.c_str());
  if(String(topic)=="kn/switch/request/1"){
     setRelayMode(RELAY1, strPayload);
     client.publish("kn/switch/response/1", strPayload.c_str());
  }
  if(String(topic)=="kn/switch/request/2"){
     setRelayMode(RELAY2, strPayload);
     client.publish("kn/switch/response/2", strPayload.c_str());
  }
}

void reconnectToWiFi(){
  while(WiFi.status()!=WL_CONNECTED){
    Serial.println("No connection to WiFi");
    digitalWrite(ESP32_DIODE, LOW);
    
    if(WiFi.status() == WL_DISCONNECTED){
      Serial.println("Reconnecting to WiFi...");
      WiFi.disconnect();
      delay(100);
       WiFi.begin(ssid, password);
      //WiFi.reconnect();
    }
    delay(1000);
    //  Serial.print("WiFi status: ");
    // Serial.println(WiFi.status()); 
  }
  digitalWrite(ESP32_DIODE, HIGH);
   Serial.println("Succesfully connected to WiFi!");
}


void setupWiFi(){
  Serial.println("Connecting to WiFi... ");
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true); 
  WiFi.persistent(false); 
  WiFi.begin(ssid, password);

 reconnectToWiFi();
}

void changeSendPowerStatus(){
  sendPowerStatus=true;
}

int readACS712(){

  int rawVal= analogRead(ACS712);

  float voltage = (rawVal/4095.0)*3.3;
  Serial.print("Raw: ");
  Serial.print(rawVal);
  Serial.print(" | Voltage: ");
  Serial.println(voltage);
  return rawVal;


}

void readAndSendPoerStatusLoop(){
  if(sendPowerStatus){
      int rawVal = readACS712();
      client.publish("kn/powerUsage", String(rawVal).c_str());
      sendPowerStatus=false;
  }
}


void connectToBroker(){
  const char* user = "karnow";
  const char* pass =  "kn173682IoT";
  //String clientId="esp32" + String(random(0, 0xffff));

  if (client.connect("esp32", user, pass, "kn/esp32/connection", 1,true, "DISCONNECTED")) {
    Serial.println("Connected to broker!");
    client.publish("kn/esp32/connection", "CONNECTED", true);
    client.subscribe("kn/switch/request/#");
    client.setCallback(mqtt_callback);
    timerWorker.detach(); 
    timerWorker.attach(10, changeSendPowerStatus);
} else {
    Serial.print("Failed to connect, state: ");
    Serial.println(client.state()); 
}
}


void reConnect(){
  if(WiFi.status() != WL_CONNECTED){
    reconnectToWiFi();
  }

   Serial.println("Reconnecting to broker...");
   while(!client.connected()){
    connectToBroker();
    if(!client.connected())
    { delay(5000); }
   }
}

void setup() {
  Serial.begin(115200);
   pinMode(RELAY1, OUTPUT);
   pinMode(RELAY2, OUTPUT);
   pinMode(ESP32_DIODE, OUTPUT);
  pinMode(ACS712, INPUT);

  setupWiFi();
  espClient.setInsecure();
  client.setServer(mqtt_server, 8883);

 

  connectToBroker();
}

void loop() {
   if (!client.connected() || WiFi.status() != WL_CONNECTED) {
    reConnect();
  }
  client.loop();
  readAndSendPoerStatusLoop();
}




