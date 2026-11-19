// not working in any way
// code to use two cores

#include <Arduino.h>

// Task on Core 0: Read sensors continuously
void sensorTask(void* pvParam) {
    dht.begin();
    for(;;) {
        float t = dht.readTemperature();
        float h = dht.readHumidity();
        if (!isnan(t) && !isnan(h)) {
            xSemaphoreTake(xMutex, portMAX_DELAY);
            g_temperature = t;
            g_humidity    = h;
            xSemaphoreGive(xMutex);
        }
        vTaskDelay(pdMS_TO_TICKS(2000)); // Read every 2 seconds
    }
}

// Task on Core 1: Publish to MQTT every 30 seconds
void mqttTask(void* pvParam) {
    mqttClient.setServer("192.168.1.100", 1883);
    for(;;) {
        if (!mqttClient.connected()) mqttClient.connect("ESP32_Node");
        mqttClient.loop();
        
        xSemaphoreTake(xMutex, portMAX_DELAY);
        float t = g_temperature;
        float h = g_humidity;
        xSemaphoreGive(xMutex);
        
        mqttClient.publish("home/temp", String(t).c_str());
        mqttClient.publish("home/hum",  String(h).c_str());
        
        vTaskDelay(pdMS_TO_TICKS(30000));
    }
}

void setup() {
    Serial.begin(115200);
    xMutex = xSemaphoreCreateMutex();
    
    // Pin sensor reading to Core 0 (alongside Wi-Fi)
    xTaskCreatePinnedToCore(sensorTask, "SensorTask", 4096, NULL, 2, NULL, 0);
    
    // Pin MQTT publishing to Core 1 (the app core)
    xTaskCreatePinnedToCore(mqttTask, "MQTTTask", 8192, NULL, 1, NULL, 1);
}

void loop() {
    // Intentionally left empty — all work done in tasks
    vTaskDelay(portMAX_DELAY);
}