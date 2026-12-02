#include <Arduino.h>
#include <SPI.h>
#include <Ethernet.h>

// Temporary SPI pins for the isolated S1/WIZ5500 test.
constexpr int WIZ_SCK_PIN = 5;
constexpr int WIZ_MISO_PIN = 6;
constexpr int WIZ_MOSI_PIN = 7;
constexpr int WIZ_CS_PIN = 4;

// Locally administered MAC address for this prototype.
byte macAddress[] = {
  0x02, 0x47, 0x4C, 0x53, 0x31, 0x01
};

unsigned long lastStatusTime = 0;

void printEthernetStatus() {
  Serial.println();
  Serial.println("Ghost Light S1 Ethernet status");

  Serial.print("IP address: ");
  Serial.println(Ethernet.localIP());

  Serial.print("Subnet mask: ");
  Serial.println(Ethernet.subnetMask());

  Serial.print("Gateway: ");
  Serial.println(Ethernet.gatewayIP());

  Serial.print("DNS server: ");
  Serial.println(Ethernet.dnsServerIP());

  Serial.print("Hardware status: ");

  switch (Ethernet.hardwareStatus()) {
    case EthernetW5100:
      Serial.println("W5100 detected");
      break;

    case EthernetW5200:
      Serial.println("W5200 detected");
      break;

    case EthernetW5500:
      Serial.println("W5500 detected");
      break;

    default:
      Serial.println("No supported Ethernet hardware detected");
      break;
  }

  Serial.print("Link status: ");

  switch (Ethernet.linkStatus()) {
    case LinkON:
      Serial.println("Link active");
      break;

    case LinkOFF:
      Serial.println("Cable disconnected or link inactive");
      break;

    default:
      Serial.println("Link status unknown");
      break;
  }

  Serial.println("--------------------------------");
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println();
  Serial.println("================================");
  Serial.println("Ghost Light S1 Ethernet Test");
  Serial.println("WIZ5500 hardware and DHCP check");
  Serial.println("================================");

  SPI.begin(
    WIZ_SCK_PIN,
    WIZ_MISO_PIN,
    WIZ_MOSI_PIN,
    WIZ_CS_PIN
  );

  Ethernet.init(WIZ_CS_PIN);

  Serial.println("Requesting an IP address through DHCP...");

  if (Ethernet.begin(macAddress) == 0) {
    Serial.println("DHCP failed.");
    Serial.println("Checking hardware and cable status...");
    printEthernetStatus();
    return;
  }

  delay(1000);

  Serial.println("DHCP succeeded.");
  printEthernetStatus();
}

void loop() {
  Ethernet.maintain();

  if (millis() - lastStatusTime >= 5000) {
    lastStatusTime = millis();
    printEthernetStatus();
  }
}