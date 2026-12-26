#include <Arduino.h>
#include <NimBLEDevice.h>

class ClientCallback : public NimBLEClientCallbacks {
private:

    bool isConnected = false;

public:
    void onConnect(NimBLEClient* pClient) override {
        this->isConnected = true;
    }

    void onConnectFail(NimBLEClient* pClient, int reason) override {
        this->isConnected = false;
    }

    void onDisconnect(NimBLEClient* pClient, int reason) override {
        this->isConnected = false;
    }

    bool isConnect() const {
        return this->isConnected;
    }
};

class ScanCallback : public NimBLEScanCallbacks {
private:

    const std::string controllerManufacturerDataNormal = "060000";
    const std::string controllerManufacturerDataSearching = "0600030080";
    const uint16_t controllerAppearance = 964;

public:

    bool foundController = false;
    NimBLEAdvertisedDevice targetDevice;

    void onResult(const NimBLEAdvertisedDevice* advertisedDevice) override {
        if (!advertisedDevice->haveManufacturerData()) return;

        std::string manufacturer = advertisedDevice->getManufacturerData();

        if (manufacturer.empty()) return;

        std::string manufacturerHex = NimBLEUtils::dataToHexString((uint8_t *)&manufacturer[0], manufacturer.length());

        bool isManufacturerCorrect = (manufacturerHex == controllerManufacturerDataNormal) || (manufacturerHex == controllerManufacturerDataSearching);

        if (isManufacturerCorrect && advertisedDevice->haveAppearance() && advertisedDevice->getAppearance() == controllerAppearance) {
            targetDevice = *advertisedDevice; 
            foundController = true;
            NimBLEDevice::getScan()->stop();
        }

        return;
    }

    void onScanEnd(const NimBLEScanResults& scanResults, int reason) override {
        Serial.printf("Scan ended (found=%d, reason=%d)\n", scanResults.getCount(), reason);
        return;
    }
};

class Controller {
private:

    ScanCallback scanCallbacks;
    ClientCallback clientCallbacks;
    NimBLEClient* pClient = nullptr;
    NimBLERemoteCharacteristic* pInputReport = nullptr;
    NimBLEUUID ServiceUUID = NimBLEUUID((uint16_t)0x1812);
    NimBLEUUID ChrUUID = NimBLEUUID((uint16_t)0x2A4D);

    uint8_t failedCount = 0;

    void scan() {
        NimBLEScan* pScan = NimBLEDevice::getScan();
        if (pScan->isScanning()) return;

        pScan->setDuplicateFilter(false);
        pScan->setScanCallbacks(&scanCallbacks, false);
        pScan->start(5000, false);

        return;
    }

    void connected_trigger () {

        NimBLERemoteService* pHidSvc = pClient->getService(this->ServiceUUID);
        
        if (!pClient->secureConnection() || pHidSvc == nullptr) { 
            pClient->disconnect();
            return;
        } 

        const std::vector<NimBLERemoteCharacteristic*>& chrList = pHidSvc->getCharacteristics(true);

        for (uint8_t i = 0; i < chrList.size(); i++) {
            if (!chrList[i]->canNotify()) continue;
            if (chrList[i]->getUUID() != this->ChrUUID) continue;

            this->pInputReport = chrList[i];
            break;
        }

        if (pInputReport != nullptr && pInputReport->canNotify()) {
            //pInputReport->subscribe();
        }

        return;
    }

public:

    bool begin() {
        NimBLEDevice::init("");
        NimBLEDevice::setOwnAddrType(0x00);
        NimBLEDevice::setSecurityAuth(true, false, true); // bonding=true, mitm=false, sc=true

        pClient = NimBLEDevice::createClient();

        if (!pClient) return false;

        pClient->setClientCallbacks(&clientCallbacks, false);

        return true;
    }

    void update() {

        if (clientCallbacks.isConnect()) return;

        if (scanCallbacks.foundController) {

            scanCallbacks.foundController = false;
            Serial.println("Connecting...");

            if (!pClient->connect(&scanCallbacks.targetDevice)) {

                Serial.println("Connect failed");
                this->failedCount++;
                this->pInputReport = nullptr;

            }else{
                this->failedCount = 0;
                this->connected_trigger();
            }
            return;
        }

        scan();

        return;
    }

    uint8_t getFailedCount() {
        return this->failedCount;
    }
};

Controller controller;

void setup() {
    Serial.begin(115200);
    Serial1.begin(115200 , SERIAL_8N1 ,  16 , 17);
    if (!controller.begin()) ESP.restart();
}

void loop() {
    controller.update();

    if (controller.getFailedCount() > 2) ESP.restart();

    delay(10);
}