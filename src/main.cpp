/*
 * Garage Door Opener - ESP8266 NodeMCU
 *
 * Sets up a WiFi Access Point and listens for HTTP GET requests
 * on /activate to trigger a relay for a short duration.
 *
 * Hardware:
 *   - NodeMCU ESP8266
 *   - Relay module on D2 (GPIO4), active-LOW
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "config.h"

// ── Configuration ───────────────────────────────────────────────
static const int   RELAY_PIN          = D2;      // GPIO4
static const int   TRIGGER_DURATION_MS = 1000;
static const int   AP_CHANNEL         = 6;       // WiFi channel (1, 6, or 11 recommended)
static const int   AP_MAX_CONNECTIONS  = 2;

// ── Globals ─────────────────────────────────────────────────────
ESP8266WebServer server(80);

// ── Handlers ────────────────────────────────────────────────────
void handleActivate() {
    Serial.println(">> /activate — triggering relay");

    digitalWrite(RELAY_PIN, LOW);       // relay ON  (active-LOW)
    delay(TRIGGER_DURATION_MS);
    digitalWrite(RELAY_PIN, HIGH);      // relay OFF

    server.send(200, "text/plain", "OK");
    Serial.println(">> relay released");
}

void handlePing() {
    server.send(200, "text/plain", "pong");
}

void handleNotFound() {
    server.send(404, "text/plain", "Not Found");
}

// ── Setup ───────────────────────────────────────────────────────
void setup() {
    Serial.begin(115200);
    Serial.println();
    Serial.println("=== Garage Door Opener ===");

    // Relay pin: idle HIGH (relay off for active-LOW module)
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, HIGH);

    // Configure and start the Access Point
    WiFi.mode(WIFI_AP);
    WiFi.softAPConfig(
        IPAddress(192, 168, 4, 1),   // AP IP
        IPAddress(192, 168, 4, 1),   // Gateway
        IPAddress(255, 255, 255, 0)  // Subnet
    );
    WiFi.softAP(AP_SSID, AP_PASSWORD, AP_CHANNEL, false, AP_MAX_CONNECTIONS);

    Serial.print("AP SSID    : ");
    Serial.println(AP_SSID);
    Serial.print("AP IP      : ");
    Serial.println(WiFi.softAPIP());
    Serial.print("AP Channel : ");
    Serial.println(AP_CHANNEL);

    // Register HTTP routes
    server.on("/activate", HTTP_GET, handleActivate);
    server.on("/ping", HTTP_GET, handlePing);
    server.onNotFound(handleNotFound);
    server.begin();

    Serial.println("HTTP server started on port 80");
    Serial.println("Ready — waiting for requests.");
}

// ── Loop ────────────────────────────────────────────────────────
void loop() {
    server.handleClient();
}
