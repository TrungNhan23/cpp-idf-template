#include <string>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"



#include "logger/logger.hpp"


static const char* TAG = "MAIN";

extern "C" void app_main(void) {
    logger::Logger::getInstance().init(); 
    logger::Logger::getInstance().setLogLevel(logger::LogLevel::INFO); 
    logger::Logger::getInstance().setTagLevel(logger::LogLevel::INFO, TAG);


    INFO(TAG, "app start");
    int i = 0;
    for (;;) {
        ERROR(TAG, "Tick %d", ++i);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
