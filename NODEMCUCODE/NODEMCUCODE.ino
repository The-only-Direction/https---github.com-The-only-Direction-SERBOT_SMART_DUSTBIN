#include <ESP8266WiFi.h>
#include <ThingSpeak.h>

// WiFi credentials
const char* ssid = "IOT";
const char* password = "01234567899";

// ThingSpeak channel details
unsigned long channelID = 3148878;
const char* apiKey = "43830HGZYXUS571S";

// Create WiFi client
WiFiClient client;

// Gas sensor
int gasValue = 0;

// Ultrasonic sensor pins
const int trigPin2 = 16;  // Second Ultrasonic trigger (level)
const int echoPin2 = 5;   // Second Ultrasonic echo

// Ultrasonic distance variable
long duration2;
int distance2;

void setup() {
Serial.begin(9600);
delay(100);

 
Serial.print("Connecting to WiFi");  
WiFi.begin(ssid, password);  
while (WiFi.status() != WL_CONNECTED) {  
    delay(500);  
    Serial.print(".");  
}  
Serial.println("\nConnected to WiFi");  

// Initialize ThingSpeak  
ThingSpeak.begin(client);  

// Pin modes  
pinMode(A0, INPUT);          // Gas sensor  
pinMode(trigPin2, OUTPUT);   // Ultrasonic trigger  
pinMode(echoPin2, INPUT);    // Ultrasonic echo  
 

}

void loop() {
// Ensure WiFi connection
if (WiFi.status() != WL_CONNECTED) {
Serial.println("WiFi not connected! Reconnecting...");
WiFi.begin(ssid, password);
while (WiFi.status() != WL_CONNECTED) {
delay(500);
Serial.print(".");
}
Serial.println("\nReconnected to WiFi!");
}

 
// Read gas sensor  
gasValue = analogRead(A0);  
Serial.print("Gas Sensor Value: ");  
Serial.println(gasValue);  

// Read ultrasonic sensor  
digitalWrite(trigPin2, LOW);  
delayMicroseconds(2);  
digitalWrite(trigPin2, HIGH);  
delayMicroseconds(10);  
digitalWrite(trigPin2, LOW);  

duration2 = pulseIn(echoPin2, HIGH);  
distance2 = duration2 * 0.034 / 2;  // cm  
Serial.print("Ultrasonic Distance: ");  
Serial.print(distance2);  
Serial.println(" cm");  

// Send to ThingSpeak  
ThingSpeak.setField(1, gasValue);       // Field 1: Gas sensor  
ThingSpeak.setField(2, distance2);      // Field 2: Ultrasonic level  

int response = ThingSpeak.writeFields(channelID, apiKey);  
if (response == 200) {  
    Serial.println("Data sent to ThingSpeak successfully!");  
} else {  
    Serial.print("Error sending data. HTTP response code: ");  
    Serial.println(response);  
}  

delay(15000);  // Wait 15 seconds before next reading  
 

}
