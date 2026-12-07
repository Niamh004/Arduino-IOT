#include <Wire.h>
#include "rgb_lcd.h"
#include <math.h>
#include <WiFiS3.h>
#include "Arduino_secret.h"

// ---------------- WIFI SETTINGS ----------------

char SSID[] = SECRET_SSID; 
char PASS[] = SECRET_PASS; 

// ThingSpeak Write API Key 

const char* writeApiKey = "M11L78ORTEBU94QM"; 

 // ThingSpeak server
const char* server = "api.thingspeak.com";

// ---------------- SENSOR SETTINGS ----------------

rgb_lcd lcd;

const int sensorPin = A1;
const int lightSensorPin = A0;
const int ledPin = 2;
const int lightThreshold = 100;

// Grove Temperature Sensor v1.3 

const float BETA = 3975.0; 
const float R0 = 10000.0; 
const float T0 = 298.15;

// ---------------- WIFI SETTINGS ----------------

WiFiClient client;
// ---------------- TIMING ---------------- 

 unsigned long lastUpload = 0; 
const unsigned long uploadInterval = 20000; 

 // ---------------- SETUP ----------------

void setup() {

  Serial.begin(9600);

  // Start LCD
  lcd.begin(16, 2);
  lcd.setRGB(0, 150, 255);

  lcd.setCursor(0, 0);
  lcd.print("Fridge Monitor");

  pinMode(ledPin, OUTPUT);

  delay(2000);
  // Connect to WiFi 

  connectWiFi(); 

} 
// ---------------- WIFI CONNECTION ---------------- 

 

void connectWiFi() { 
  Serial.println("Connecting to WiFi..."); 

  lcd.clear(); 
  lcd.setCursor(0, 0); 
  lcd.print("Connecting WiFi"); 
 
  while (WiFi.begin(SSID, PASS) != WL_CONNECTED) { 

    Serial.println("Trying again..."); 
    lcd.setCursor(0, 1); 
    lcd.print("Please wait     "); 
   
    delay(5000); 

  } 

  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WiFi Connected!");

  delay(2000);
}
// ---------------- MAIN LOOP ---------------- 

 

void loop() { 

  // Check WiFi connection 

  if (WiFi.status() != WL_CONNECTED) { 

    connectWiFi(); 

  } 
  // Read temperature 

  int reading = analogRead(sensorPin); 
  if (reading <= 0 || reading >= 1023) { 

    lcd.setCursor(0, 0); 
    lcd.print("Sensor Error    "); 
    Serial.println("Temperature sensor error"); 
    delay(1000); 
    return; 
  } 
 // Display temperature on LCD 

  lcd.setCursor(0, 0); 

  lcd.print("Temperature:    "); 

 

  lcd.setCursor(0, 1); 

  lcd.print(temperatureC, 1); 

  lcd.print((char)223); 

  lcd.print("C "); 

 

  if (doorStatus == 1) { 

    lcd.print("OPEN "); 

  } else { 

    lcd.print("CLOSED"); 

  } 
  // Print readings to Serial Monitor 

  Serial.print("Temperature: "); 

  Serial.print(temperatureC, 1); 

  Serial.println(" C"); 
  Serial.print("Light reading: "); 
  Serial.println(lightValue); 
  Serial.print("Door status: "); 
  Serial.println(doorStatus == 1 ? "OPEN" : "CLOSED"); 

  // Upload to ThingSpeak every 20 seconds 

  if (millis() - lastUpload >= uploadInterval) { 

    uploadToThingSpeak(temperatureC, lightValue, doorStatus); 
    lastUpload = millis(); 
  } 
  delay(1000); 
}
// ---------------- THINGSPEAK UPLOAD ----------------

void uploadToThingSpeak(float temperature, int light, int door) {

  Serial.println("Uploading to ThingSpeak...");

  if (client.connect(server, 80)) {

    // Send HTTP request
    String postData = "api_key=";
    postData += writeApiKey;

    postData += "&field1=";
    postData += String(temperature, 2);

    postData += "&field2=";
    postData += String(light);

    postData += "&field3=";
    postData += String(door);

    client.println("POST /update HTTP/1.1");
    client.println("Host: api.thingspeak.com");
    client.println("Connection: close");
    client.println("Content-Type: application/x-www-form-urlencoded");
    client.print("Content-Length: ");
    client.println(postData.length());
    client.println();
    client.println(postData);

    Serial.println("Data sent to ThingSpeak!");
 // Read server response 
    unsigned long timeout = millis(); 
    while (client.connected() && millis() - timeout < 5000) { 
      while (client.available()) { 
        String response = client.readStringUntil('\n'); 
        Serial.println(response); 
        timeout = millis(); 
      } 
    } 

    client.stop(); 
  } else { 
    Serial.println("ThingSpeak connection failed!"); 
  } 

} 
