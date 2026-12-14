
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
