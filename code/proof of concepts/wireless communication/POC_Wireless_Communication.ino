#include <Arduino.h>
#include <BLE2902.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

namespace {
constexpr uint8_t LED_PIN = 2;
constexpr char DEVICE_NAME[] = "LineFollower-POC";
constexpr char SERVICE_UUID[] = "6E400001-B5A3-F393-E0A9-E50E24DCCA9E";
constexpr char RX_CHARACTERISTIC_UUID[] =
    "6E400002-B5A3-F393-E0A9-E50E24DCCA9E";
constexpr char TX_CHARACTERISTIC_UUID[] =
    "6E400003-B5A3-F393-E0A9-E50E24DCCA9E";

BLECharacteristic* txCharacteristic = nullptr;
bool ledIsOn = false;

void setLed(bool on) {
  ledIsOn = on;
  digitalWrite(LED_PIN, ledIsOn ? HIGH : LOW);
}

void sendReply(const String& message) {
  Serial.println(message);
  if (txCharacteristic != nullptr) {
    txCharacteristic->setValue(message);
    txCharacteristic->notify();
  }
}

class ServerCallbacks final : public BLEServerCallbacks {
  void onConnect(BLEServer*) override {
    Serial.println("BLE client connected");
  }

  void onDisconnect(BLEServer*) override {
    Serial.println("BLE client disconnected; advertising restarted");
    BLEDevice::startAdvertising();
  }
};

class RxCallbacks final : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* characteristic) override {
    String command = characteristic->getValue();
    command.trim();
    command.toUpperCase();

    if (command == "ON") {
      setLed(true);
      sendReply("OK LED ON");
    } else if (command == "OFF") {
      setLed(false);
      sendReply("OK LED OFF");
    } else if (command == "TOGGLE") {
      setLed(!ledIsOn);
      sendReply(ledIsOn ? "OK LED ON" : "OK LED OFF");
    } else if (command == "STATUS") {
      sendReply(ledIsOn ? "LED ON" : "LED OFF");
    } else {
      sendReply("ERROR Use ON, OFF, TOGGLE or STATUS");
    }
  }
};
}  // namespace

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  setLed(false);

  BLEDevice::init(DEVICE_NAME);
  BLEServer* server = BLEDevice::createServer();
  server->setCallbacks(new ServerCallbacks());

  BLEService* uartService = server->createService(SERVICE_UUID);

  BLECharacteristic* rxCharacteristic = uartService->createCharacteristic(
      RX_CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  rxCharacteristic->setCallbacks(new RxCallbacks());

  txCharacteristic = uartService->createCharacteristic(
      TX_CHARACTERISTIC_UUID, BLECharacteristic::PROPERTY_NOTIFY);
  txCharacteristic->addDescriptor(new BLE2902());

  uartService->start();

  BLEAdvertising* advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(SERVICE_UUID);
  advertising->setScanResponse(true);
  BLEDevice::startAdvertising();

  Serial.println("BLE UART POC ready");
  Serial.printf("Device name: %s\n", DEVICE_NAME);
  Serial.printf("LED pin: GPIO %u\n", LED_PIN);
}

void loop() {
  delay(10);
}