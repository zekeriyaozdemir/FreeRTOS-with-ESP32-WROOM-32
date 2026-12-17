/*
The project is simple three task with some delays.
Every 300ms led blink on board, 100ms GPIO LED blink       
and every 100ms reading ADC value                 
*/

/*SINGLE CORE FreeRTOS macro=1
  PAIR CORE FreeRTOS macro=0 
  ESP32 WROOM-32 has 2 core*/
#if CONFIG_FREERTOS_UNICORE           //**use only core 1 
static const BaseType_t app_cpu = 0;
#else
static const BaseType_t app_cpu = 1;
#endif

//**Configure Pins
static const int led_pin = 2;
static const int led_pin_2 = 33; 
static const int adc_pin = 32;

//**Blink an LED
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

//**Show the running system on GPIO LED
void serial_LED_Task(void *parameter)
{
  while(1)
  {
    digitalWrite(led_pin_2, HIGH);
    vTaskDelay(pdMS_TO_TICKS(100));
    digitalWrite(led_pin_2, LOW);  
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

//**Read ADC function
void READ_ADC_VALUE(void *parameter)
{
  while(1)
  {
    int ADC_VALUE = analogRead(adc_pin);
    Serial.println(ADC_VALUE);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void setup() 
{
  //**Baudrate
  Serial.begin(115200);

  //**configure pin
  pinMode(led_pin, OUTPUT); 
  pinMode(led_pin_2, OUTPUT); 
  pinMode(adc_pin, INPUT); 

/* Every beneath task-function has same struct.
xTaskCreatePinnedToCore() //**Use xTaskCreate() in vanilla FreeRTOS
1.parameter,              //**Function to be called
2.parameter,              //**Name of task in string " ... "
3.parameter,              //**Stack size (bytes in ESP32, words in FreeRTOS)
4.parameter,              //**Parameter to pass to function
5.parameter,              //**Task priority (0 to configMAX_PRIORITIES - 1)
6.parameter,              //**Task handle
7.parameter);             //**Run on one core for demo purposes (ESP32 only)
*/

//**Toggle pin task
xTaskCreatePinnedToCore(    
            toggleLED,        
            "Toggle LED",     
            2048,             
            NULL,             
            1,                
            NULL,             
            app_cpu);         
 
//**Cheack GPIO LED for system working
xTaskCreatePinnedToCore(    
          serial_LED_Task,        
          "System-Run LED",     
          2048,             
          NULL,             
          1,                
          NULL,             
          app_cpu);         

//**Read ADC value task
xTaskCreatePinnedToCore(      
          READ_ADC_VALUE,     
          "READ ADC Task",    
          2048,               
          NULL,               
          1,                  
          NULL,               
          app_cpu);           
}

void loop()
{}
