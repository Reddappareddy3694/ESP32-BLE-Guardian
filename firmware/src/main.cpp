#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

namespace {
constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint32_t SCAN_SECONDS = 5;
constexpr uint32_t SCAN_PAUSE_MS = 1000;

BLEScan* scanner = nullptr;

String jsonEscape(const std::string& input) {
  String output;
  output.reserve(input.size() + 8);

  for (const unsigned char ch : input) {
    switch (ch) {
      case '"': output += F("\\\""); break;
      case '\\': output += F("\\\\"); break;
      case '\n': output += F("\\n"); break;
      case '\r': output += F("\\r"); break;
      case '\t': output += F("\\t"); break;
      default:
        if (ch >= 0x20) output += static_cast<char>(ch);
        break;
    }
  }
  return output;
}

class GuardianCallbacks final : public BLEAdvertisedDeviceCallbacks {
 public:
  void onResult(BLEAdvertisedDevice advertisedDevice) override {
    const std::string rawName =
        advertisedDevice.haveName() ? advertisedDevice.getName() : std::string();
    const String safeName = jsonEscape(rawName);
    const int rssi = advertisedDevice.getRSSI();
    const bool hasServiceUuid = advertisedDevice.haveServiceUUID();

    // Deliberately do not emit Bluetooth addresses or raw advertisement payloads.
    Serial.printf(
        "{\"event\":\"ble_advertisement\",\"uptime_ms\":%lu,"
        "\"rssi_dbm\":%d,\"name\":\"%s\",\"has_service_uuid\":%s}\n",
        static_cast<unsigned long>(millis()),
        rssi,
        safeName.c_str(),
        hasServiceUuid ? "true" : "false");
  }
};

GuardianCallbacks callbacks;
}  // namespace

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(300);

  Serial.println(F("{\"event\":\"guardian_start\",\"mode\":\"passive_ble_scan\"}"));

  BLEDevice::init("BLE-Guardian");
  scanner = BLEDevice::getScan();

  if (scanner == nullptr) {
    Serial.println(F("{\"event\":\"error\",\"message\":\"BLE scanner unavailable\"}"));
    return;
  }

  scanner->setAdvertisedDeviceCallbacks(&callbacks, false);
  scanner->setActiveScan(false);
  scanner->setInterval(100);
  scanner->setWindow(80);
}

void loop() {
  if (scanner == nullptr) {
    delay(2000);
    return;
  }

  scanner->start(SCAN_SECONDS, false);
  scanner->clearResults();
  delay(SCAN_PAUSE_MS);
}
