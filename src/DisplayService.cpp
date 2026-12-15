#include "../include/services/DisplayService.h"
#include "../include/config/Config.h"
#include <Wire.h>

DisplayService::DisplayService()
    : display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1),
      ready(false)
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
    display.println("OLED pret");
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

    display.display();
}