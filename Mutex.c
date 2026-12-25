/*
 * Increment task using same task but control with Mutex         
*/

#if CONFIG_FREERTOS_UNICORE
    static const BaseType_t cpu_core = 0;
#else
    static const BaseType_t cpu_core = 1;
#endif

//**Global
static int num = 0;

//**Handles
static SemaphoreHandle_t mutex;
static TaskHandle_t task_1;
static TaskHandle_t task_2;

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
                           &task_1,
                           cpu_core);

   xTaskCreatePinnedToCore(incTask,
                           "Increment Task 2",
                           1024,
                           NULL,
                           1,
                           &task_2,
                           cpu_core);
   
   //**Delete Setup Task
   vTaskDelete(NULL);

   //**If Want Delete TASKs use Handle names instead of NULL
   //**vTaskDelete(task_1);
   //**vTaskDelete(task_2);
}

void loop()
{
    
}