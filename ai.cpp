#include "ai.h"
#include "config.h"

#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

String askGroq(String prompt)
{
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    if (!https.begin(
            client,
            "https://api.groq.com/openai/v1/chat/completions"))
    {
        return "{\"action\":\"error\"}";
    }

    https.addHeader(
        "Content-Type",
        "application/json");

    https.addHeader(
        "Authorization",
        "Bearer " + String(GROQ_API_KEY));

    DynamicJsonDocument requestDoc(2048);

    requestDoc["model"] =
        "llama-3.1-8b-instant";

    requestDoc["temperature"] = 0;

    JsonArray messages =
        requestDoc.createNestedArray("messages");

    JsonObject system =
        messages.createNestedObject();

    system["role"] = "system";

    system["content"] = R"(
You are JARVIS-C3.

You control an ESP32-C3 IoT assistant.

Return ONLY valid JSON.

Available actions:

{"action":"led_on"}
{"action":"led_off"}
{"action":"led_blink","count":5}
{"action":"status"}
{"action":"restart"}

Never explain.
Never use markdown.
Never add text outside JSON.
)";

    JsonObject user =
        messages.createNestedObject();

    user["role"] = "user";
    user["content"] = prompt;

    String payload;

    serializeJson(
        requestDoc,
        payload);

    int httpCode =
        https.POST(payload);

    if (httpCode <= 0)
    {
        https.end();
        return "{\"action\":\"error\"}";
    }

    String response =
        https.getString();

    https.end();

    DynamicJsonDocument responseDoc(8192);

    DeserializationError err =
        deserializeJson(
            responseDoc,
            response);

    if (err)
    {
        return "{\"action\":\"error\"}";
    }

    String content =
        responseDoc["choices"][0]
                   ["message"]
                   ["content"]
                       .as<String>();

    content.trim();

    return content;
}