#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "OrionEEGuest";
const char* password = "ORION2023";

WebServer server(80);
const int ledPin = 2;

void handleRoot()
{
  String html = "<h1>ESP32 LED Kontrol</h1>";
  html += "<p><a href=\"/on\"><button>LED AC</button></a></p>";
  html += "<p><a href=\"/off\"><button>LED KAPAT</button></a></p>";
  server.send(200, "text/html", html);
}

void handleLedOn()
{
  digitalWrite(ledPin, HIGH);
  server.send(200, "text/html", "<h1>LED YANDI </h1><a href=\"/\">Geri</a>");
}

void handleLedOff()
{
  digitalWrite(ledPin, LOW);
  server.send(200, "text/html", "<h1>LED SONDU </h1><a href=\"/\">Geri</a>");
}

void setup()
{
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
  }

  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", handleLedOn);
  server.on("/off", handleLedOff);
  server.begin();
}

void loop()
{
  server.handleClient();
}