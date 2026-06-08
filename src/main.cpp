#include <Arduino.h>
#include <NimBLEDevice.h>
#include <string>

static const char* DEVICE_NAME = "ProxiCheck Beacon 2";

static const uint8_t BEACON_ID = 2;
static const uint8_t ROOM_ID   = 30;

void setup() {
  Serial.begin(115200);

  NimBLEDevice::init("");
  NimBLEDevice::setPower(ESP_PWR_LVL_P9);

  NimBLEAdvertising* advertiser = NimBLEDevice::getAdvertising();

  advertiser->setConnectableMode(BLE_GAP_CONN_MODE_NON);

  advertiser->enableScanResponse(true);
  
  uint8_t manufacturerPayload[] = { 255, 255, 80, 67, BEACON_ID, ROOM_ID };

  NimBLEAdvertisementData advertisingPacket;
  advertisingPacket.setFlags(6);
  advertisingPacket.setManufacturerData(
    std::string((const char*)manufacturerPayload, sizeof(manufacturerPayload))
  );

  NimBLEAdvertisementData scanResponsePacket;
  scanResponsePacket.setName(DEVICE_NAME);

  advertiser->setAdvertisementData(advertisingPacket);
  advertiser->setScanResponseData(scanResponsePacket);

  advertiser->setMinInterval(160);
  advertiser->setMaxInterval(160);

  advertiser->start();
  Serial.println("ProxiCheck beacon advertising...");
}

void loop() {}
