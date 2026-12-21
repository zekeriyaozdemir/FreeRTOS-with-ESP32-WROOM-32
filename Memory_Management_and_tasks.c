/*
* I will create two tasks and to implement memory management skills.
* one task implements stack issue and other heap issue.
* More far it will can be implementing on subject that is QUEUE. It will be soon...
*/

//**Get core definition
#if CONFIG_FREERTOS_UNICORE
      static const BaseType_t cpu_core = 0;
#else
      static const BaseType_t cpu_core = 1;
#endif

//**Define pins
static const int LED_PIN = 2;
static const int ADC2_CH0 = 4;

//**Task handles
static TaskHandle_t task_1 = NULL;
static TaskHandle_t task_2 = NULL;

//**TASK: Get last value on array and check memory
void _array_task(void *parameter)
{
      //**BEFORE allocation as Stack
      Serial.print("High Water Mark BEFORE (words): ");
      Serial.println(uxTaskGetStackHighWaterMark(NULL));

      int FIRST_STEP = 0;  
      int arrSTEPS[100];

      for(FIRST_STEP; FIRST_STEP < 100; FIRST_STEP++)
      {
          arrSTEPS[FIRST_STEP] = FIRST_STEP;
      }
      
      Serial.print("Last step: ");
      Serial.println(arrSTEPS[99]);
      Serial.println();

      //**AFTER allocation as Stack
      Serial.print("High Water Mark AFTER (words): ");
      Serial.println(uxTaskGetStackHighWaterMark(NULL));
 
      Serial.println("Array task completed!");
      Serial.println();
      
      vTaskDelete(NULL);
}

void ADC_Blink_task(void *parameter)
{
   while(1)
    {
        Serial.print("Heap BEFORE malloc (bytes): ");
        Serial.println(xPortGetFreeHeapSize());

        uint16_t *ptrADC = (uint16_t *)pvPortMalloc(4096 * sizeof(uint16_t));

        if(ptrADC != NULL)
        {
            *ptrADC = analogRead(ADC2_CH0);

            Serial.print("ADC Value: ");
            Serial.println(*ptrADC);

            if(*ptrADC < 2150)
                digitalWrite(LED_PIN, HIGH);
            else
                digitalWrite(LED_PIN, LOW);

            vPortFree(ptrADC);
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void setup()
{
    //**Baudrate
    Serial.begin(115200);

    //Enable pins
    pinMode(LED_PIN, OUTPUT); 
    pinMode(ADC2_CH0, INPUT);

    //**Wait to ready for system
    vTaskDelay(pdMS_TO_TICKS(3000));

    Serial.println();
    Serial.println("----------FreeRTOS Memeory Mapping Demo----------");
    Serial.println();

    xTaskCreatePinnedToCore(_array_task,
                            "Task Array",
                            1500,
                            NULL,
                            1,
                            &task_1,
                            cpu_core);

    xTaskCreatePinnedToCore(ADC_Blink_task,
                            "Task ADC Blink",
                            1500,
                            NULL,
                            1,
                            &task_2,
                            cpu_core);

}

void loop()
{
  // Suspend task 2
    vTaskSuspend(task_2);

    Serial.println("ADC TASK SUSPENDED!");
    Serial.println();

    // Wait 5 seconds
    vTaskDelay(pdMS_TO_TICKS(5000));

    // Resume task 2
    vTaskResume(task_2);

    Serial.println("ADC TASK RESUMED!");
    Serial.println();

    // Give task 2 CPU time
    vTaskDelay(pdMS_TO_TICKS(1000));

}