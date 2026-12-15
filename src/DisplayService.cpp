#include "../include/services/DisplayService.h"
#include "../include/config/Config.h"
#include <Wire.h>

const unsigned char iconActivity[] PROGMEM = {
    0x00, 0x00,
    0x07, 0xE0,
    0x08, 0x10,
    0x13, 0xC8,
    0x24, 0x24,
    0x29, 0xA4,
    0x29, 0xA4,
    0x24, 0x24,
    0x13, 0xC8,
    0x08, 0x10,
    0x07, 0xE0,
    0x01, 0x80,
    0x03, 0xC0,
    0x06, 0x60,
    0x0C, 0x30,
    0x00, 0x00
};

DisplayService::DisplayService()
    : display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1),
      ready(false),
      hasValidMessage(false),
      lastValidMessage("")
{
}

void DisplayService::begin()
{
    ready = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);

    if (!ready)
    {
        Serial.println("[OLED] Initialisation echouee.");
        return;
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("Ariane V5");
    display.println("En attente...");
    display.display();
}

bool DisplayService::isReady() const
{
    return ready;
}

void DisplayService::showMessage(const String &line1, const String &line2)
{
    if (!ready)
    {
        return;
    }

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(line1);
    display.println(line2);
    display.display();
}

void DisplayService::showRemoteMessage(const String &message)
{
    if (!ready)
    {
        return;
    }

    hasValidMessage = true;
    lastValidMessage = message;

    display.fillRect(0, 44, OLED_WIDTH, 20, SSD1306_BLACK);
    display.drawBitmap(0, 46, iconActivity, ICON_ACTIVITY_WIDTH, ICON_ACTIVITY_HEIGHT, SSD1306_WHITE);
    display.setCursor(20, 50);
    display.println(lastValidMessage);
    display.display();
}

void DisplayService::showObservation(const SensorData &data)
{
    if (!ready)
    {
        return;
    }

    display.clearDisplay();
    display.setCursor(0, 0);

    display.println("Ariane");
    display.println("----------------");

    display.print("Source: ");
    display.println(data.getSource());

    display.print("Type: ");
    display.println(data.getType());

    display.print("Valeur: ");
    display.print(data.getValue());
    display.print(" ");
    display.println(data.getUnit());

    if (!hasValidMessage)
    {
        display.setCursor(0, 50);
        display.println("En attente...");
    }
    else
    {
        display.drawBitmap(0, 46, iconActivity, ICON_ACTIVITY_WIDTH, ICON_ACTIVITY_HEIGHT, SSD1306_WHITE);
        display.setCursor(20, 50);
        display.println(lastValidMessage);
    }

    display.display();
}
