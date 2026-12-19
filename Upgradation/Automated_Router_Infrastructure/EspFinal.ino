#include <WiFi.h>
#include <ESPping.h>
#include <HTTPClient.h>

// --- WiFi ---
const char* WIFI_SSID = "YOUR_SSID_HERE";
const char* WIFI_PASS = "YOUR_PASSWORD_HERE";

// --- ThingSpeak ---
const char* THINGSPEAK_URL = "http://api.thingspeak.com/update";
const char* THINGSPEAK_API_KEY = "YOUR_API_KEY_HERE";

// --- Ping Targets (Strictly External Internet) ---
const IPAddress PING_TARGET_1(8, 8, 8, 8); // Google DNS
const IPAddress PING_TARGET_2(9, 9, 9, 9); // Quad9 DNS
const IPAddress PING_TARGET_3(1, 1, 1, 1); // Cloudflare DNS

// --- Pico Hardware Reset (net /PICO_RST: IO32 -> Pico RUN) ---
#define PICO_RESET_PIN 32

// --- Ping Control ---
const int MAX_FAILS = 3;
const int ACK_TIMEOUT = 2000;

int failCount = 0;

// --- Feature 1: Reboot Counter ---
int totalReboots = 0;

// --- Feature 2: Cooldown ---
const unsigned long COOLDOWN_MS = 120000; // 2 minutes

unsigned long lastRebootTime = 0;
bool inCooldown = false;

// --- Software Heartbeat ---
const unsigned long HB_SEND_INTERVAL = 5000;
const unsigned long HB_TIMEOUT = 15000;

unsigned long lastHbSent = 0;
unsigned long lastPicoHeartbeat = 0;

bool picoHeartbeatStarted = false;

// --- Boot Grace Period ---
const unsigned long BOOT_GRACE_MS = 90000; // 90s

unsigned long bootTime = 0;
bool bootGraceDone = false;

// --- ISP Backoff ---
const int MAX_REBOOT_ATTEMPTS = 3;
const unsigned long ISP_BACKOFF_MS = 1800000; // 30 minutes

int rebootAttempts = 0;

bool ispBackoff = false;
unsigned long ispBackoffStart = 0;

// --- UART buffer ---
String incomingMsg = "";

// --- Non-blocking WiFi retry ---
unsigned long lastWifiRetry = 0;
const unsigned long WIFI_RETRY_MS = 5000;



// --- Parser flags ---
bool gotACK = false;
bool gotPicoHeartbeat = false;

// ============================================================

void parseIncoming() {

  while (Serial.available()) {

    char c = Serial.read();

    if (c == '\n') {

      incomingMsg.trim();

      if (incomingMsg == "A") gotACK = true;
      if (incomingMsg == "P") gotPicoHeartbeat = true;

      incomingMsg = "";

    } else {

      incomingMsg += c;
    }
  }
}

void sendHeartbeat() {

  unsigned long now = millis();

  if (now - lastHbSent >= HB_SEND_INTERVAL) {

    lastHbSent = now;

    Serial.println("H");
  }
}

void checkPicoAlive() {

  if (gotPicoHeartbeat) {

    lastPicoHeartbeat = millis();

    gotPicoHeartbeat = false;

    picoHeartbeatStarted = true;
  }

  if (!picoHeartbeatStarted) return;

  if (millis() - lastPicoHeartbeat > HB_TIMEOUT) {

    hardwareResetPico();

    lastPicoHeartbeat = millis();

    picoHeartbeatStarted = false;
  }
}

void hardwareResetPico() {

  pinMode(PICO_RESET_PIN, OUTPUT);

  digitalWrite(PICO_RESET_PIN, LOW);

  delay(100);

  pinMode(PICO_RESET_PIN, INPUT);
}

void sendRebootCommand() {

  gotACK = false;

  Serial.println("R");

  unsigned long start = millis();

  while (millis() - start < ACK_TIMEOUT) {

    parseIncoming();

    if (gotACK) {

      gotACK = false;

      return;
    }

    delay(10);
  }

  Serial.println("No ACK from Pico!");

  hardwareResetPico();
}



bool networkIsDown() {

  Serial.println("--- Starting Ping Sequence ---");

  Serial.print("Pinging Google (8.8.8.8)... ");

  bool f1 = !Ping.ping(PING_TARGET_1, 1);

  if (f1) Serial.println("FAIL");
  else Serial.println("OK");

  Serial.print("Pinging Quad9 (9.9.9.9)... ");

  bool f2 = !Ping.ping(PING_TARGET_2, 1);

  if (f2) Serial.println("FAIL");
  else Serial.println("OK");

  Serial.print("Pinging Cloudflare (1.1.1.1)... ");

  bool f3 = !Ping.ping(PING_TARGET_3, 1);

  if (f3) Serial.println("FAIL");
  else Serial.println("OK");

  Serial.println("------------------------------");

  return (f1 && f2 && f3);
}

void logToThingSpeak(String event, int reboots) {

  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;

  String url = String(THINGSPEAK_URL)
               + "?api_key=" + THINGSPEAK_API_KEY
               + "&field1=" + event
               + "&field2=" + String(reboots);

  http.begin(url);

  http.GET();

  http.end();
}

void setup() {

  Serial.begin(115200);

  incomingMsg.reserve(50);

  pinMode(PICO_RESET_PIN, INPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASS);

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
  }

  bootTime = millis();

  lastPicoHeartbeat = millis();

  logToThingSpeak("System_Started", 0);

  Serial.println("System Booted. Entering 90s Grace Period...");
}

unsigned long lastPingCheck = 0;

const unsigned long PING_INTERVAL = 10000;

bool pendingCloudUpdate = false;

void loop() {

  parseIncoming();

  sendHeartbeat();

  checkPicoAlive();

  if (WiFi.status() != WL_CONNECTED) {

    if (millis() - lastWifiRetry >= WIFI_RETRY_MS) {

      lastWifiRetry = millis();

      WiFi.begin(WIFI_SSID, WIFI_PASS);
    }

    return;



  }

  if (!bootGraceDone) {

    if (millis() - bootTime < BOOT_GRACE_MS) return;

    bootGraceDone = true;

    Serial.println("Grace Period Over. Starting Ping Monitoring.");
  }

  if (ispBackoff) {

    if (millis() - ispBackoffStart < ISP_BACKOFF_MS) return;

    ispBackoff = false;

    rebootAttempts = 0;

    failCount = 0;

    Serial.println("ISP Backoff Ended. Resuming Monitoring.");

    logToThingSpeak("ISP_Backoff_Ended", totalReboots);
  }

  if (inCooldown) {

    if (millis() - lastRebootTime < COOLDOWN_MS) return;

    inCooldown = false;

    Serial.println("Reboot Cooldown Ended.");
  }

  if (millis() - lastPingCheck >= PING_INTERVAL) {

    lastPingCheck = millis();

    if (networkIsDown()) {

      failCount++;

      Serial.print("Ping Failed! Count: ");
      Serial.println(failCount);

    } else {

      if(failCount > 0 || pendingCloudUpdate) {

        Serial.println("Network Recovered! Updating ThingSpeak...");

        logToThingSpeak("Network_Recovered", totalReboots);

        pendingCloudUpdate = false;
      }

      failCount = 0;

      rebootAttempts = 0;
    }

    if (failCount >= MAX_FAILS) {

      if (rebootAttempts >= MAX_REBOOT_ATTEMPTS) {

        Serial.println("ISP DOWN DETECTED! Entering 30 min backoff...");

        ispBackoff = true;

        ispBackoffStart = millis();

        failCount = 0;

        return;
      }

      totalReboots++;

      rebootAttempts++;

      pendingCloudUpdate = true;

      Serial.println("INTERNET FAILURE! TRIGGERING REBOOT...");

      sendRebootCommand();

      failCount = 0;

      lastRebootTime = millis();

      inCooldown = true;
    }
  }
}