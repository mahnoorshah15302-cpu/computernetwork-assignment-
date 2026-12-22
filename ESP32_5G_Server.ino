/*
  Assignment 2, Q1: ESP32 Wi-Fi access point + web server about 5G and 6G

  1. The ESP32 creates its own Wi-Fi network (no router or internet needed).
  2. A web server on the ESP32 sends the page stored in webpage.h.
  3. A small DNS server makes most phones open the page automatically.

  Only libraries that come with the "esp32 by Espressif Systems" board
  package are used, so nothing extra has to be installed.
*/

#include <WiFi.h>
#include <DNSServer.h>
#include "esp_http_server.h"
#include "webpage.h"

// ---------- Settings ----------
const char *AP_SSID     = "250201002";   // roll number of one group member
const char *AP_PASSWORD = "12345678";    // WPA2 needs at least 8 characters
const int   AP_CHANNEL  = 6;
const int   MAX_DEVICES = 10;            // the ESP32 access point allows up to 10

IPAddress apIP(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

DNSServer dnsServer;
httpd_handle_t server = NULL;
uint32_t visits = 0;

// ---------- Page handlers ----------

// "/" : send the web page
esp_err_t handleRoot(httpd_req_t *req) {
  visits++;
  httpd_resp_set_type(req, "text/html; charset=utf-8");
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  return httpd_resp_send(req, WEBPAGE, sizeof(WEBPAGE) - 1);
}

// "/status" : live numbers shown at the bottom of the page
esp_err_t handleStatus(httpd_req_t *req) {
  char json[160];
  snprintf(json, sizeof(json),
           "{\"ssid\":\"%s\",\"devices\":%d,\"visits\":%lu,\"uptime\":%lu,\"heap\":%lu}",
           AP_SSID, (int)WiFi.softAPgetStationNum(), (unsigned long)visits,
           (unsigned long)(millis() / 1000), (unsigned long)ESP.getFreeHeap());
  httpd_resp_set_type(req, "application/json");
  httpd_resp_set_hdr(req, "Cache-Control", "no-store");
  return httpd_resp_send(req, json, HTTPD_RESP_USE_STRLEN);
}

// Any other address: send the user to the main page instead of an error
esp_err_t handleNotFound(httpd_req_t *req, httpd_err_code_t err) {
  httpd_resp_set_status(req, "302 Found");
  httpd_resp_set_hdr(req, "Location", "http://192.168.4.1/");
  return httpd_resp_send(req, "Redirecting", HTTPD_RESP_USE_STRLEN);
}

// ---------- Web server ----------
bool startWebServer() {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.max_open_sockets  = 10;     // several browsers can stay connected
  config.lru_purge_enable  = true;   // when full, close the oldest idle connection
  config.stack_size        = 8192;   // extra room so the server task cannot overflow
  config.recv_wait_timeout = 3;      // seconds before giving up on a stuck phone
  config.send_wait_timeout = 3;

  if (httpd_start(&server, &config) != ESP_OK) return false;

  httpd_uri_t root = {};
  root.uri = "/";
  root.method = HTTP_GET;
  root.handler = handleRoot;
  httpd_register_uri_handler(server, &root);

  httpd_uri_t status = {};
  status.uri = "/status";
  status.method = HTTP_GET;
  status.handler = handleStatus;
  httpd_register_uri_handler(server, &status);

  httpd_register_err_handler(server, HTTPD_404_NOT_FOUND, handleNotFound);
  return true;
}

void restartWith(const char *message) {
  Serial.println(message);
  delay(2000);
  ESP.restart();
}

// ---------- Setup and loop ----------
void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\nStarting access point...");

  WiFi.mode(WIFI_AP);
  WiFi.setSleep(false);              // keep the radio awake for faster replies
  WiFi.softAPConfig(apIP, apIP, subnet);
  if (!WiFi.softAP(AP_SSID, AP_PASSWORD, AP_CHANNEL, false, MAX_DEVICES)) {
    restartWith("Access point failed, restarting");
  }

  dnsServer.start(53, "*", apIP);    // every website name leads to the ESP32

  if (!startWebServer()) restartWith("Web server failed, restarting");

  Serial.printf("Wi-Fi name : %s\n", AP_SSID);
  Serial.printf("Password   : %s\n", AP_PASSWORD);
  Serial.print("Open       : http://");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  dnsServer.processNextRequest();

  // Print the number of connected devices whenever it changes
  static int lastCount = -1;
  int count = WiFi.softAPgetStationNum();
  if (count != lastCount) {
    lastCount = count;
    Serial.printf("Devices connected: %d\n", count);
  }
  delay(5);
}
