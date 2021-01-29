#include <ESP8266WiFi.h>
#include <uMQTTBroker.h>

// WiFi credentials
const char* ssid = "realme 5";
const char* password = "12345678";

// Create MQTT broker
uMQTTBroker myBroker;

/*
 * Optional: log MQTT activity
 */
class MyBroker : public uMQTTBroker {
public:
  bool onConnect(IPAddress addr, uint16_t client_count) {
    Serial.print("Client connected: ");
    Serial.println(addr);
    return true;
  }

  void onDisconnect(IPAddress addr, String client_id) {
    Serial.print("Client disconnected: ");
    Serial.println(addr);
  }

  bool onPublish(IPAddress addr, String topic, String data) {
    Serial.print("Publish from ");
    Serial.print(addr);
    Serial.print(" | Topic: ");
    Serial.print(topic);
    Serial.print(" | Data: ");
    Serial.println(data);
    return true;
  }
};

MyBroker broker;

void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.println("\nConnecting to WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.print("ESP IP Address: ");
  Serial.println(WiFi.localIP());

  // Start MQTT broker
  Serial.println("Starting MQTT Broker...");
  broker.init();

  Serial.println("MQTT Broker started on port 1883");
}

void loop() {
  // Broker runs internally, nothing needed here
}
