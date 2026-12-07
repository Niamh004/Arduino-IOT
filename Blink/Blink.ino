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

