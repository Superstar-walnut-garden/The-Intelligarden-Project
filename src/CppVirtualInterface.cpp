#include "CppVirtualInterface.hpp"
#include <ESP32Time.h>
#include <FirebaseESP32.h>
#include <time.h>

#include <OneWire.h>
#include <DallasTemperature.h>

#include <NTPClient.h>
#include <rom/rtc.h>
#include <LittleFS.h>
#include <nvs.h>

#include "WifiService.hpp"
#include "SystemTimeService.hpp"
#include <Wire.h>
#include <U8g2lib.h>
#include "TempSensorService.hpp"
#include "DisplayService.hpp"

#include "FirebaseService.hpp"
#include "SystemMaintainer.hpp"
#include "ThermostatService.hpp"
#include "WebApiService.hpp"
#include "GpioService.hpp"
#include "SchedulerService.hpp"
#include "CentralizedSignalHubService.hpp"
#include "SignalRouterService.hpp"
#include "FS.h"
#include "SD.h"
#include "SPI.h"
#include "IExternalStorage.hpp"
#include "SpiMicroSd.hpp"
#include "LogDispatcherService.hpp"
#include "SandFlushService.hpp"
#include "ConfigurationRepository.hpp"
#include "Watchdog.hpp"
#include "SystemShutdownService.hpp"


int virtualMain()
{
    delay(500); // delay for hardware stablization
    if (!LittleFS.begin(true))
        Serial.println("Fatal Error: An Error has occurred while mounting LittleFS!");
    auto *systemShutdownService = new SystemShutdownService([]() { delay(100); ESP.restart(); },[]() { ESP.deepSleep(0); });
    auto *watchdog = new Watchdog(30, [&systemShutdownService]
    {
        // Emergency fallback if shutdown preparation gets stuck.
        auto nestedWatchdog = Watchdog(10, [&systemShutdownService]() { systemShutdownService->forceRestart(false); });
        nestedWatchdog.feed();
        systemShutdownService->forceRestart(true); // force restart the system and prepare shutdown-aware services if mainloop stucks
    });
    watchdog->feed();
    auto *systemMaintainer = new SystemMaintainer(std::chrono::hours(48)); // restart the system every 48 hours to avoid heap fragmentation and other issues
    auto *wifiSetup = WifiService::getInstance();
    auto *webApiManager = new WebApiService();
    delay(500); // waiting utill reaching system stability
    auto *systemTime = SystemTimeService::getInstance();
    auto *display = DisplayService::getInstance();
    auto *fbm = FirebaseService::getInstance();;
    auto *scheduler = SchedulerService::getInstance();
    auto *ioManager = GpioService::getInstance();
    auto *thermostatManager = ThermostatService::getInstance();
    auto *centralizedSignalHub = CentralizedSignalHubService::getInstance();
    auto *storage = SpiMicroSd::getInstance();
    auto *logDispatcher = LogDispatcherService::getInstance();
    auto *temperature = TempSensorService::getInstance();
    auto *sandFlush = SandFlushService::getInstance();

    if(storage->isReady())
    {
        Serial.println("SD Card is ready!");
    }

    temperature->attach(display); // attach display as an observer
    temperature->attach(thermostatManager); // attach ThermostatService as an observer

    centralizedSignalHub->registerService(SignalRouterService::getInstance());
    centralizedSignalHub->registerService(ioManager);
    centralizedSignalHub->registerService(thermostatManager);
    centralizedSignalHub->registerService(scheduler);
    centralizedSignalHub->registerService(temperature); // fusionbus service
    centralizedSignalHub->registerService(sandFlush);

    logDispatcher->attachLoggableService(temperature);
    logDispatcher->attachLoggableService(ioManager);
    logDispatcher->attachLoggableService(sandFlush);

    systemShutdownService->registerShutdownAwareObject(*sandFlush);

    display->drawUI();
    watchdog->feed(); // software implemented watchdog
    
    webApiManager->init();
    

    // when internet is available
    wifiSetup->onOnline([systemTime, fbm]() 
    {
        systemTime->obtainTime();
        if(systemTime->isTimeUpdated())
        {
            fbm->init();
            fbm->update(systemTime);
        }
    });

    Serial.println("Sys-OK: All of the system components are initialized!");

    while(true)
    {
        auto loopStart = std::chrono::steady_clock::now();
        watchdog->feed();
        systemShutdownService->process(); // process the shutdown/restart requests
        if (systemMaintainer->shouldRestart())
            systemShutdownService->requestRestart();
        Serial.println(wifiSetup->isConnected() ? "Wifi is Connected!" : "Wifi is disconnected!");
        display->drawUI();

        temperature->loop(true); // read and notify the observers
        systemTime->notifierEngine();
        if(systemTime->isTimeUpdated()) // scheduler should only run if the time is updated (time subsystem initialized)
        {
            SchedulerService::getInstance()->loop();
        }
        else
            Serial.println("warning: time is not available due to connection error at the system startup!");
        
        logDispatcher->loop();
        wifiSetup->loop();
        ioManager->syncHardware();
        sandFlush->process();

        delay(50); // generic loop delay to avoid CPU overuse
        Serial.printf("Free Ram (Heap): %d KB (Max Allocatable: %d KB)\n", ESP.getFreeHeap() / 1024, ESP.getMaxAllocHeap() / 1024);
        Serial.printf("Free Ram (Stack): %d KB\n", uxTaskGetStackHighWaterMark(nullptr) * sizeof(StackType_t) / 1024);
        Serial.printf("Free Flash (Littlefs): %d KB\n", (LittleFS.totalBytes() - LittleFS.usedBytes()) / 1024);
        nvs_stats_t nvsStats;
        if (nvs_get_stats("nvs", &nvsStats) == ESP_OK)
            Serial.printf("Free Flash (NVS): %u Entries\n", nvsStats.free_entries);
        if(storage->isReady())
            Serial.printf("Free SD Card: %d KB\n", storage->getRemainingCapacity() / 1024);
        std::time_t currentTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        std::cout << "Current time: " << std::put_time(std::localtime(&currentTime), "%Y-%m-%d %H:%M:%S") << std::endl;
        Serial.printf("Uptime: %02lu:%02lu:%02lu\n", (millis() / 3600000UL) % 24, (millis() / 60000UL) % 60, (millis() / 1000UL) % 60);
        Serial.printf("Loop Time: %lld ms\n", static_cast<long long>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - std::exchange(loopStart, std::chrono::steady_clock::now())).count()));
    }
    return 0;
}