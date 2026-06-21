#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

#include "ai.h"
#include "config.h"
#include "commands.h"
#include "web_page.h"

WebServer server(80);

void handleRoot() {
  server.send(200, "text/html", WEB_PAGE);
}

void handleCommand() {
  String cmd = server.arg("cmd");
  Serial.println("Command : ");
  Serial.println(cmd);
  String aiResponse = askGroq(cmd);
  Serial.println("AI Response : ");
  Serial.println(aiResponse);
  String result = "";
  if (!aiResponse.isEmpty()) {
    result = executeAICommand(aiResponse);
  } else {
    result = executeCommand(cmd);
  }

  server.send(200, "text/plain", result);
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);

  WiFi.mode(WIFI_AP_STA);

  WiFi.softAP(AP_NAME, AP_PASSWORD);

  Serial.println();
  Serial.println("Jarvis-C3 Started...");
  Serial.println("IP : ");
  Serial.println(WiFi.softAPIP());

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED)
  {
      digitalWrite(LED_PIN, LOW);
      delay(500);
      digitalWrite(LED_PIN, HIGH);
      Serial.print(".");
  }

  Serial.println();
  Serial.println("Connected to Internet");
  Serial.print("STA IP: ");
  Serial.println(WiFi.localIP());

  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/command", handleCommand);
  server.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
  server.handleClient();
}
