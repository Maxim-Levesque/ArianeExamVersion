#pragma once

#include "../interfaces/IOutputTarget.h"
#include "../services/MqttService.h"
#include "../services/SystemStateService.h"

// Sortie MQTT : publie chaque observation valide en JSON
// sur le topic des observations (iteration 7).
class MqttOutput : public IOutputTarget
{
private:
    MqttService &mqtt;
    SystemStateService &stateService;

public:
    MqttOutput(MqttService &mqtt, SystemStateService &stateService);

    void begin() override;
    bool send(const SensorData &data) override;
    String getName() const override;
};
