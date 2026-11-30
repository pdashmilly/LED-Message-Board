#include <WiFi.h>                  // Library for Wi-Fi functions
#include <WiFiClientSecure.h>
#include <PubSubClient.h>          // Library for MQTT client

// Wi-Fi credentials
const char* ssid = "iPhone";          // Name of the Wi-Fi network
const char* password = "syoung2005";  // Password for the Wi-Fi network

// EMQX broker settings
const char* mqtt_server = "y0781883.ala.us-east-1.emqxsl.com";  // Broker address
const int mqtt_port = 8883;                                     // Secure MQTT port
const char* mqtt_user = "SuperSerious";                   // Broker username
const char* mqtt_password = "SuperSerious1!";               // Broker password
const char* mqtt_topic = "messageboard/data";                   // Topic to subscribe to

WiFiClientSecure espClient;       // Secure Wi-Fi client (needed for TLS)
PubSubClient client(espClient);   // MQTT client that uses the secure Wi-Fi client

// This function runs every time a message arrives on a subscribed topic
void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message received on topic: ");
  Serial.println(topic);          // Print the topic name

  String message;                 // Create an empty string
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];  // Convert each byte of the payload into a character
  }
  Serial.print("Payload: ");
  Serial.println(message);        // Print the full message (JSON string)
}

// This function tries to connect to the MQTT broker
void reconnect() {
  while (!client.connected()) {   // Keep trying until connected
    Serial.print("Connecting to MQTT...");
    String clientId = "ESP32-" + String(random(0xffff), HEX);  // Create a random client ID
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_password)) {
      Serial.println("connected");
      client.subscribe(mqtt_topic);   // Subscribe to the topic after connecting
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());   // Print the error code
      Serial.println(" retrying in 5 seconds");
      delay(5000);                    // Wait 5 seconds before trying again
    }
  }
}

void setup() {
  Serial.begin(115200);           // Start serial communication at 115200 baud
  WiFi.begin(ssid, password);     // Start connecting to Wi-Fi
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {  // Wait until connected
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP()); // Print the IP address the ESP32 received

  espClient.setInsecure();        // Skip certificate verification (POC only)
  client.setServer(mqtt_server, mqtt_port);  // Set the MQTT broker address and port
  client.setCallback(callback);   // Tell the MQTT client which function to call when a message arrives
}

void loop() {
  if (!client.connected()) {      // If not connected to MQTT
    reconnect();                  // Try to reconnect
  }
  client.loop();                  // Keep the MQTT connection alive and process incoming messages
}