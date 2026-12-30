#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
    SCREEN_HEIGHT,
      &Wire,
        -1
        );

        int deviceCount = 0;
        byte deviceAddresses[10];

        // I2C Scanner
        void scanI2C() {

          deviceCount = 0;

            Serial.println("\n--- I2C SCAN STARTED ---");

              for (byte address = 1; address < 127; address++) {

                  Wire.beginTransmission(address);
                      byte error = Wire.endTransmission();

                          if (error == 0) {

                                Serial.print("Device Found: 0x");

                                      if (address < 16) Serial.print("0");

                                            Serial.println(address, HEX);

                                                  if (deviceCount < 10) {
                                                          deviceAddresses[deviceCount] = address;
                                                                  deviceCount++;
                                                                        }
                                                                            }
                                                                              }

                                                                                Serial.print("Total Devices: ");
                                                                                  Serial.println(deviceCount);

                                                                                    Serial.println("--- SCAN COMPLETE ---");

                                                                                      showDashboard();
                                                                                      }

                                                                                      // OLED Dashboard
                                                                                      void showDashboard() {

                                                                                        display.clearDisplay();

                                                                                          display.setTextColor(SSD1306_WHITE);
                                                                                            display.setTextSize(1);

                                                                                              display.setCursor(0, 0);
                                                                                                display.println("COMM ANALYZER");

                                                                                                  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

                                                                                                    display.setCursor(0, 15);
                                                                                                      display.println("UART: ACTIVE");

                                                                                                        display.setCursor(0, 27);
                                                                                                          display.println("I2C: ACTIVE");

                                                                                                            display.setCursor(0, 39);
                                                                                                              display.print("Devices: ");
                                                                                                                display.println(deviceCount);

                                                                                                                  display.setCursor(0, 51);

                                                                                                                    if (deviceCount > 0) {
                                                                                                                        display.print("Addr: ");

                                                                                                                            for (int i = 0; i < deviceCount; i++) {

                                                                                                                                  display.print("0x");

                                                                                                                                        if (deviceAddresses[i] < 16) {
                                                                                                                                                display.print("0");
                                                                                                                                                      }

                                                                                                                                                            display.print(deviceAddresses[i], HEX);
                                                                                                                                                                  display.print(" ");
                                                                                                                                                                      }
                                                                                                                                                                        }
                                                                                                                                                                          else {
                                                                                                                                                                              display.print("No devices found");
                                                                                                                                                                                }

                                                                                                                                                                                  display.display();
                                                                                                                                                                                  }

                                                                                                                                                                                  void setup() {

                                                                                                                                                                                    Serial.begin(115200);

                                                                                                                                                                                      Wire.begin(21, 22);

                                                                                                                                                                                        if (!display.begin(
                                                                                                                                                                                              SSD1306_SWITCHCAPVCC,
                                                                                                                                                                                                    OLED_ADDRESS)) {

                                                                                                                                                                                                        Serial.println("OLED NOT FOUND!");
                                                                                                                                                                                                            while (true);
                                                                                                                                                                                                              }

                                                                                                                                                                                                                display.clearDisplay();
                                                                                                                                                                                                                  display.setTextSize(1);
                                                                                                                                                                                                                    display.setTextColor(SSD1306_WHITE);

                                                                                                                                                                                                                      display.setCursor(10, 20);
                                                                                                                                                                                                                        display.println("COMM ANALYZER");

                                                                                                                                                                                                                          display.setCursor(10, 35);
                                                                                                                                                                                                                            display.println("Initializing...");

                                                                                                                                                                                                                              display.display();

                                                                                                                                                                                                                                delay(1500);

                                                                                                                                                                                                                                  scanI2C();

                                                                                                                                                                                                                                    Serial.println("\nUART READY");
                                                                                                                                                                                                                                      Serial.println("Type SCAN to scan I2C devices.");
                                                                                                                                                                                                                                        Serial.println("Type HELP for commands.");
                                                                                                                                                                                                                                        }

                                                                                                                                                                                                                                        void loop() {

                                                                                                                                                                                                                                          if (Serial.available()) {

                                                                                                                                                                                                                                              String command = Serial.readStringUntil('\n');
                                                                                                                                                                                                                                                  command.trim();
                                                                                                                                                                                                                                                      command.toUpperCase();

                                                                                                                                                                                                                                                          Serial.print("Received: ");
                                                                                                                                                                                                                                                              Serial.println(command);

                                                                                                                                                                                                                                                                  if (command == "SCAN") {

                                                                                                                                                                                                                                                                        scanI2C();

                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                else if (command == "HELP") {

                                                                                                                                                                                                                                                                                      Serial.println("Available Commands:");
                                                                                                                                                                                                                                                                                            Serial.println("SCAN - Scan I2C devices");
                                                                                                                                                                                                                                                                                                  Serial.println("HELP - Show commands");

                                                                                                                                                                                                                                                                                                      }
                                                                                                                                                                                                                                                                                                          else {

                                                                                                                                                                                                                                                                                                                Serial.println("Unknown Command!");

                                                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                                                      }
                                                                                                                                                                                                                                                                                                                      }
