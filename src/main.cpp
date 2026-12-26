#include <Arduino.h>
#include <DNSServer.h>
#include <WebServer.h>
#include <WiFi.h>

#include "config.h"
#include "feed_scheduler.h"
#include "rtc_clock.h"
#include "servo_feeder.h"
#include "status_led.h"
#include "web_page.h"

namespace feeder {

class FeederApp {
 public:
  void begin();
  void update();

 private:
  void startWifi();
  void startWeb();
  void handleStatus();
  void handleFeed();
  void handleSetTime();
  void handleAddSchedule();
  void redirectToRoot();
  void sendJson(const String& body, int code = 200);
  String statusJson();

  WebServer server_{config::WEB_PORT};
  DNSServer dns_;
  RtcClock rtc_;
  ServoFeeder feeder_;
  StatusLed led_;
  FeedScheduler scheduler_;
};

void FeederApp::begin() {
  Serial.begin(115200);
  delay(200);
  feeder_.begin();
  led_.begin();
  rtc_.begin();
  scheduler_.begin(&rtc_, &feeder_);
  startWifi();
  startWeb();
  Serial.println("[BOOT] Feeder siap");
}

void FeederApp::update() {
  dns_.processNextRequest();
  server_.handleClient();
  feeder_.update();
  scheduler_.update();
  led_.setState(feeder_.isMoving() ? LedState::Feeding : LedState::Idle);
  led_.update();
}

void FeederApp::startWifi() {
  WiFi.mode(WIFI_AP);
  WiFi.setSleep(false);
  WiFi.setTxPower(WIFI_POWER_11dBm);
  WiFi.softAP(config::AP_SSID, config::AP_PASSWORD, config::AP_CHANNEL, false, config::AP_MAX_CLIENTS);
  dns_.setErrorReplyCode(DNSReplyCode::NoError);
  dns_.start(config::DNS_PORT, "*", WiFi.softAPIP());
}

void FeederApp::startWeb() {
  server_.on("/", HTTP_GET, [this]() {
    server_.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    server_.sendHeader("Connection", "close");
    server_.send_P(200, "text/html", WebPage::html());
  });
  server_.on("/api/status", HTTP_GET, [this]() { handleStatus(); });
  server_.on("/api/feed", HTTP_POST, [this]() { handleFeed(); });
  server_.on("/api/time", HTTP_POST, [this]() { handleSetTime(); });
  server_.on("/api/schedule", HTTP_POST, [this]() { handleAddSchedule(); });
  server_.on("/generate_204", HTTP_GET, [this]() { redirectToRoot(); });
  server_.on("/gen_204", HTTP_GET, [this]() { redirectToRoot(); });
  server_.onNotFound([this]() { redirectToRoot(); });
  server_.begin();
}

void FeederApp::handleStatus() {
  DateTime now;
  rtc_.getTime(now);

  String json = "{\"time\":\"" + now.timeString() + "\",\"date\":\"" + now.dateString() + "\",";
  json += "\"rtcConnected\":" + String(rtc_.isConnected() ? "true" : "false") + ",";
  json += "\"feeder\":{\"angle\":" + String(feeder_.angle()) + ",\"moving\":";
  json += String(feeder_.isMoving() ? "true" : "false") + ",\"attached\":";
  json += String(feeder_.isAttached() ? "true" : "false");
  json += ",\"state\":\"" + String(feeder_.stateName()) + "\"},\"schedules\":[";

  for (uint8_t i = 0; i < scheduler_.scheduleCount(); ++i) {
    if (i > 0) json += ',';
    const FeedSchedule& item = scheduler_.schedules()[i];
    json += "{\"hour\":" + String(item.hour) + ",\"minute\":" + String(item.minute);
    json += ",\"fedToday\":" + String(item.fedToday ? "true" : "false") + "}";
  }
  json += "]}";
  sendJson(json);
}

void FeederApp::handleFeed() {
  Serial.println("[WEB] Tombol beri pakan ditekan!");
  feeder_.feed();
  sendJson("{\"ok\":true}");
}

void FeederApp::handleSetTime() {
  DateTime dt;
  dt.year = server_.arg("year").toInt();
  dt.month = server_.arg("month").toInt();
  dt.day = server_.arg("day").toInt();
  dt.hour = server_.arg("hour").toInt();
  dt.minute = server_.arg("minute").toInt();
  dt.second = server_.arg("second").toInt();
  const bool updated = rtc_.setTime(dt);
  sendJson(updated ? "{\"ok\":true}" : "{\"ok\":false}", updated ? 200 : 400);
}

void FeederApp::handleAddSchedule() {
  const bool added = scheduler_.addSchedule(server_.arg("hour").toInt(), server_.arg("minute").toInt());
  sendJson(added ? "{\"ok\":true}" : "{\"ok\":false}", added ? 200 : 400);
}

void FeederApp::redirectToRoot() {
  server_.sendHeader("Location", "http://192.168.4.1/", true);
  server_.sendHeader("Connection", "close");
  server_.send(302, "text/plain", "");
}

void FeederApp::sendJson(const String& body, int code) {
  server_.sendHeader("Connection", "close");
  server_.send(code, "application/json", body);
}

}  // namespace feeder

feeder::FeederApp app;

void setup() {
  app.begin();
}

void loop() {
  app.update();
}
