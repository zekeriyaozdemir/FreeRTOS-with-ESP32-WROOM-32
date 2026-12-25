/*
 * Increment task using same task but control with Mutex         
*/

#if CONFIG_FREERTOS_UNICORE
    static const BaseType_t cpu_core = 0;
#else
    static const BaseType_t cpu_core = 1;
#endif

//**Globals
static int num = 0;
static SemaphoreHandle_t mutex;

//** TASK: Increment number
void incTask(void *parameter)
{
    int local_value;

    while(1)
    {
        //**Take mutex - CRITICAL SECTION START
        if(xSemaphoreTake(mutex, 0) == pdTRUE)
        {
            local_value = num;
            local_value++;
            num = local_value;

            //**Give mutex back - CRITICAL SECTION END
            xSemaphoreGive(mutex);

            //**Print variable
            Serial.println(num);
        }
        else 
        { 
            Serial.println("Mutex couldn't took!"); 
        }
        
        vTaskDelay(random(100, 500) / portTICK_PERIOD_MS);

    }
}

void setup()
{
   //**Baudrate COM
   Serial.begin(115200);
   
   //**wait for starting system
   vTaskDelay(3000 / portTICK_PERIOD_MS);
   Serial.println();
   Serial.println("---------- FreeRTOS MUTEX ----------");

   //**create mutex
   mutex = xSemaphoreCreateMutex();
   
   //**Create Tasks
   xTaskCreatePinnedToCore(incTask,
                           "Increment Task 1",
                           1024,
                           NULL,
                           1,
                           NULL,
                           cpu_core);

   xTaskCreatePinnedToCore(incTask,
                           "Increment Task 2",
                           1024,
                           NULL,
                           1,
                           NULL,
                           cpu_core);
   
   //**Delete Task
   vTaskDelete(NULL);
}

void loop()
{
    
}