/*
* Master Gate
* Starts timer when gate triggered
* Stops when receives stop signal from slave gate (transmitter)
*
* TODO: clock sync, setup mode/arm gate after lasers are aligned?
*/

// ESP32-S3 ESP-NOW Receiver: sets the onboard LED from the received byte.
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <time.h>
#include <TM1637Display.h>

/* Define Pins Used */
const int IR_PIN = 47; // infrared signal pin
const int LED_PIN = 48;  // onboard RGB LED: GPIO48 on DevKitC-1 v1.1
// Define TM1637 connection pins
const int CLK_PIN = 36;
const int DIO_PIN = 35;

// create instance of clock class
TM1637Display display(CLK_PIN, DIO_PIN);

TaskHandle_t timerTaskHandle = nullptr; // class for timer interrupt
/* Initialize variables to record time */
volatile int64_t triggerTimeUs = 0;
int64_t startTime, elapsedTime;

void onReceive(const uint8_t *mac, const uint8_t *data, int len) 
{
  triggerTimeUs = esp_timer_get_time();

  if (timerTaskHandle != nullptr) {
    xTaskNotifyGive(timerTaskHandle);
  }
}

void setup() 
{
  // setup ESP32-NOW
  Serial.begin(115200);

  timerTaskHandle = xTaskGetCurrentTaskHandle();

  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);

  pinMode(IR_PIN, INPUT); // setup pin laser pin

  // setup display
  display.setBrightness(5);
  display.clear();

  display.showNumberDecEx(0, 0x20, true);
  Serial.println("Waiting for gate to trigger...");
}

void loop() 
{ 
  // check if first gate broken
  if (digitalRead(IR_PIN) == HIGH) // should be LOW
  {
    ulTaskNotifyTake(pdTRUE, 0);   // clear any stale notification
    startTime = esp_timer_get_time(); // save start time
    neopixelWrite(LED_PIN, 0, 255, 0); // on-board led --> green
    Serial.println("First gate triggered! Starting timer!");
    
    // wait until second gate triggered
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

    neopixelWrite(LED_PIN, 255, 0, 0); // on-board led --> red
    Serial.println("Second Gate Triggered.");

    elapsedTime = triggerTimeUs - startTime; // calculate elapsed time (in microseconds)
    elapsedTime = elapsedTime / 10000; // microseconds to centiseconds
    Serial.printf("Split time was %lld ms.\n", elapsedTime*10);

    /* Display value on clock */
    if (elapsedTime <= 9999) // verify time will fit on screen
    {
      display.showNumberDecEx(elapsedTime, 0x40, true);
    }
    else // time does not fit on screen
    {
      Serial.println("Overflow! The car was too slow! Time greater than 99 seconds can't be shown on display!");
      display.showNumberDecEx(9999, 0x40, true);
    }
    
    // 2.5 sec debounce, then reset gate
    delay(2500); // 2.5 sec debounce
    neopixelWrite(LED_PIN, 0, 0, 0);
    Serial.println("Waiting for gate to trigger...");
  } 
}