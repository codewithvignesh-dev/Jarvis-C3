#include <Arduino.h>
#include <ArduinoJson.h>
#include "config.h"
#include "commands.h"

String executeCommand(String cmd) {
  cmd.toLowerCase();
  if (cmd.indexOf("led on") >= 0 || cmd.indexOf("turn on led") >= 0) {
    digitalWrite(LED_PIN, HIGH);
    return "LED turned ON";
  }
  if (cmd.indexOf("led off") >= 0 || cmd.indexOf("turn off led") >= 0) {
    digitalWrite(LED_PIN, LOW);
    return "LED turned OFF";
  }
  if (cmd.indexOf("blink") >= 0) {
    for (int i = 0; i < 5; i++) {
      digitalWrite(LED_PIN, HIGH);
      delay(500);
      digitalWrite(LED_PIN, LOW);
      delay(500);
    }
    return "LED blinked 5 times";
  }
  if (cmd.indexOf("status") >= 0) {
    int ledState = digitalRead(LED_PIN);
    return ledState == HIGH ? "LED is ON" : "LED is OFF";
  }
  if (cmd.indexOf("help") >= 0) {
    return "Available commands: led on, led off, blink, status, help";
  }
    return "Unknown command. Type 'help' for a list of commands.";
}

String executeAICommand(String json)
{
    DynamicJsonDocument doc(512);

    if(deserializeJson(doc, json))
    {
        return "Invalid AI Response";
    }

    String action = doc["action"];

    if(action == "led_on")
    {
        digitalWrite(LED_PIN, LOW);
        return "LED ON";
    }

    if(action == "led_off")
    {
        digitalWrite(LED_PIN, HIGH);
        return "LED OFF";
    }

    if(action == "status")
    {
        return digitalRead(LED_PIN)
            ? "LED ON"
            : "LED OFF";
    }

    if(action == "led_blink")
    {
        int count = doc["count"] | 5;

        for(int i = 0; i < count; i++)
        {
            digitalWrite(LED_PIN, HIGH);
            delay(200);

            digitalWrite(LED_PIN, LOW);
            delay(200);
        }

        return "BLINK COMPLETE";
    }

    return "Unknown Action" + action;
}