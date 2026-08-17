#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// --- KONFIGURASI WIFI ASLI ---
const char* ssid = "";        
const char* password = "";

// --- KONFIGURASI MQTT ---
const char* mqtt_server = "broker.hivemq.com"; 
// Jika menggunakan EMQX, ganti menjadi: "broker.emqx.io"
const int mqtt_port = 1883;
const char* mqtt_topic = "gotion/plant/machine1/telemetry";

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("");
  Serial.println("WiFi connected successfully!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    
    String clientId = "ESP32-EdgeDevice-";
    clientId += String(random(0xffff), HEX);
    
    if (client.connect(clientId.c_str())) {
      Serial.println("Connected to MQTT Broker!");
    } else {
      Serial.print("Failed, rc=");
      Serial.print(client.state());
      Serial.println(" - trying again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Simulasi pembacaan 9 sensor metrik mesin
  long metric1 = random(170000000, 220000000); 
  int metric2 = random(0, 60);                 
  int metric3 = random(0, 5);                  
  int metric4 = random(0, 60);                 
  int metric5 = random(5, 15);                 
  long metric6 = random(200000, 450000);       
  int metric7 = random(0, 2);                  
  int metric8 = random(0, 2);                  
  int metric9 = random(0, 10);                 

  // Parsing ke JSON
  StaticJsonDocument<512> doc;
  doc["metric1"] = metric1;
  doc["metric2"] = metric2;
  doc["metric3"] = metric3;
  doc["metric4"] = metric4;
  doc["metric5"] = metric5;
  doc["metric6"] = metric6;
  doc["metric7"] = metric7;
  doc["metric8"] = metric8;
  doc["metric9"] = metric9;

  char jsonBuffer[512];
  serializeJson(doc, jsonBuffer);

  Serial.print("Publishing telemetry: ");
  Serial.println(jsonBuffer);
  
  client.publish(mqtt_topic, jsonBuffer);

  delay(3000);
}