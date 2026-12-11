#include <Arduino.h>
#include "CppVirtualInterface.hpp"
#include "esp_pthread.h"

void setup()
{
    auto config = esp_pthread_get_default_config();

    config.stack_size = 16 * 1024; // 12 KB
    config.inherit_cfg = true;

    ESP_ERROR_CHECK(esp_pthread_set_cfg(&config));
    Serial.begin(115200);
    virtualMain();
}
void loop()
{
    
}
