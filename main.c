
/*single core FreeRTOS macro=1
  pair core FreeRTOS   macro=0 
  ESP32 WROOM-32 has 2 core*/
#if CONFIG_FREERTOS_UNICORE           //**use only core 1 for demo purposes
static const BaseType_t app_cpu = 0;
#else
static const BaseType_t app_cpu = 1;
#endif

//**Configure Pin
static const int led_pin = 2; 

//**Task: Blink an LED
void toggleLED(void *parameter)
{
  while(1)
  {
    digitalWrite(led_pin, HIGH);
    vTaskDelay(pdMS_TO_TICKS(150));   //**pdMS_TO_TICKS(X) converts the X to the tick value (i.e. 150ms = 150 tick at 1KHz)
    digitalWrite(led_pin, LOW);
    vTaskDelay(pdMS_TO_TICKS(150));   //**vTaskDelay() defines the waiting time of Task
  }
}
void serialTask(void *parameter)
{
  while(1)
  {
    Serial.println("Hello from FreeRTOS");
    vTaskDelay(pdMS_TO_TICKS(5000));       //**every 5s
  }
}

void setup() {
  
  //**Baudrate
  Serial.begin(115200);

  //**configure pin
  pinMode(led_pin, OUTPUT); 

  //**Toggle pin task
  xTaskCreatePinnedToCore(    //**Use xTaskCreate() in vanilla FreeRTOS
            toggleLED,        //**Function to be called
            "Toggle LED",     //**Name of task
            2048,             //**Stack size (bytes in ESP32, words in FreeRTOS)
            NULL,             //**Parameter to pass to function
            1,                //**Task priority (0 to configMAX_PRIORITIES - 1)
            NULL,             //**Task handle
            app_cpu);         //**Run on one core for demo purposes (ESP32 only)
 
 //**Serial monitoring
xTaskCreatePinnedToCore(    //**Use xTaskCreate() in vanilla FreeRTOS
          serialTask,        //**Function to be called
          "Serial Task",     //**Name of task
          2048,             //**Stack size (bytes in ESP32, words in FreeRTOS)
          NULL,             //**Parameter to pass to function
          1,                //**Task priority (0 to configMAX_PRIORITIES - 1)
          NULL,             //**Task handle
          app_cpu);         //**Run on one core for demo purposes (ESP32 only)

}
void loop()
{}