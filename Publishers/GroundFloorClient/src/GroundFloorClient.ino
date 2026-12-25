//
// This is an example on MQTT publish from an ESP8266 board
// to an MQTT broker (I have used a local Mosquitto running on a Raspberry Pi)
// This example uses Moonlight-MQTT to publish sensor readings
// Sensor values are fetched from an indoor DHT22 sensor and a soil moisture sensor


#include <ESP8266WiFi.h>
#include <MoonlightMQTT.h>
#include "WIFI_and_broker_parameters.h"

using namespace moonlight;

//
// WIFI and MQTT setup
//
#define CLIENT_NAME "GroundFloorClient"
WiFiClient wifiClient;
ArduinoTransport<WiFiClient> mqttTransport(wifiClient);
StaticClient<1024, 512> mqttClient(mqttTransport);

//
// Sensor setup
//
#include <DHT.h>
#define DHTPIN_INDOOR 12
#define DHTTYPE_INDOOR DHT22
DHT dht_indoor(DHTPIN_INDOOR, DHTTYPE_INDOOR);
#define SOILMOISTURE_WARNING_PIN 14


void setup() 
{
  Serial.begin(9600);
  
  WiFi.begin(WLAN_SSID, WLAN_PASS);

  dht_indoor.begin();
}

#define SECONDS_BETWEEN_MEASUREMENTS 600
unsigned long lastTime = 0;
bool firstTime = true;

char *ftoa(char *buffer, float f);

void loop() 
{
  if (!mqttClient.connected())
  {
    connectToWiFiAndBroker();
  }

  int16_t loopResult = mqttClient.loop();
  if (loopResult != moonlight::OK)
  {
    Serial.print("MQTT loop failed: ");
    Serial.println(loopResult);
    return;
  }

  if ( firstTime || (millis() - lastTime > SECONDS_BETWEEN_MEASUREMENTS*1000) ) 
  {
    firstTime = false;
    lastTime = millis();

    if (!mqttClient.connected())
    {
      return;
    }

    float h_indoor = dht_indoor.readHumidity();
    float t_indoor = dht_indoor.readTemperature();

    publishFloatValue(h_indoor,"Home/GroundFloor/Humidity");
    publishFloatValue(t_indoor,"Home/GroundFloor/Temperature");

/*    int moistureWarning = digitalRead(14);
    if (moistureWarning == 1)
    {
      mqttClient.publish("Home/GroundFloor/PlantStatus", "Please water the plant!");
    }
    else
    {
      mqttClient.publish("Home/GroundFloor/PlantStatus", "Plant is ok!");
    }*/
  }

}

void connectToWiFiAndBroker() 
{
  Serial.print("Connecting to WIFI");
  while (WiFi.status() != WL_CONNECTED) 
  {
    Serial.print(".");
    delay(1000);
  }
  Serial.println("Connected to WIFI!");

  Serial.println("Connecting to broker");
  ConnectOptions options;
  options.clientId = CLIENT_NAME;
  while (true)
  {
    if (!wifiClient.connect(BROKER_IP, BROKER_PORT))
    {
      Serial.print(".");
      delay(1000);
      continue;
    }

    int16_t connectResult = mqttClient.connect(options);
    if (connectResult == moonlight::OK)
    {
      break;
    }

    Serial.print("MQTT connect failed: ");
    Serial.println(connectResult);
    delay(1000);
  }
  Serial.println("Connected to broker!");
}

char msg[50];
void publishFloatValue(float value, const char* topic)
{
    if (isnan(value)) 
    {
      Serial.println("Invalid value!");
      return;
    }

    Serial.println("Publishing a new value");
    ftoa(msg,value);
    Serial.println(msg);
    int16_t publishResult = mqttClient.publish(topic, msg);
    if (publishResult != moonlight::OK)
    {
      Serial.print("MQTT publish failed: ");
      Serial.println(publishResult);
    }
}

char *ftoa(char *buffer, float f)
{ 
  char *returnString = buffer;
  long integerPart = (long)f;
  itoa(integerPart, buffer, 10);
  while (*buffer != '\0') buffer++;
  *buffer++ = '.';
  long decimalPart = abs((long)((f - integerPart) * 100));
  itoa(decimalPart, buffer, 10);
  return returnString;
}

