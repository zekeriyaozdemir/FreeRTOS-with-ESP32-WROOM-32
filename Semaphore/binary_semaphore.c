/*
 * ------------------------- Binary Semaphore Demo -------------------------
 * 
 * - Task1: Take data from "SENSOR_1" (humadity, temperature, pressure, ...)
 * - Task2: Take data from "SENSOR_2" (other type sensors ...)
 * - Task3: Want to know any data ready for present from task_1 or task_2
 *
 * - Setup(): set up the system
 * - Loop(): vTaskDelay(MAX);
 *
*/

//**Core Select
#if CONFIG_FREERTOS_UNICORE
    static const BaseType_t cpu_core = 0;
#else
    static const BaseType_t cpu_core = 1;
#endif

//**Semaphore handle
static SemaphoreHandle_t bin_sem;

//**Task handles
static TaskHandle_t task_1;
static TaskHandle_t task_2;
static TaskHandle_t task_3;

//**Task1: Take data from "SENSOR_1" 
void sensor1_task(void *parameters)
{
    // TO DO - 1.Sensor reading 

    xSemaphoreGive(bin_sem);
}

//**Task2: Take data from "SENSOR_2"
void sensor2_task(void *parameters)
{
    // TO DO - 2.Sensor reading 
    
    xSemaphoreGive(bin_sem);
}

//**Task3: Any sensor is ready?
void ready_task(void *parameters)
{
    // TO DO sth.

    xSemaphoreTake(bin_sem, portMAX_DELAY);

    //**Show that accomplished any sensor task
   Serial.println("Sensor 1 or 2 took!");
}

void setup()
{
   //**Baudrate COM
   Serial.begin(115200);
   
   //**wait for starting system
   vTaskDelay(3000 / portTICK_PERIOD_MS);
   Serial.println();
   Serial.println("---------- FreeRTOS BINARY SEMAPHORE ----------");

   //**Create binary semaphore
   bin_sem = xSemaphoreCreateBinary();

   //**Create Tasks
   xTaskCreatePinnedToCore(sensor1_task,
                           "Sensor task 1",
                           1024,
                           NULL,
                           1,
                           &task_1,
                           cpu_core);

   xTaskCreatePinnedToCore(sensor2_task,
                           "Sensor task 2",
                           1024,
                           NULL,
                           1,
                           &task_2,
                           cpu_core);

   xTaskCreatePinnedToCore(ready_task,
                           "Check Ready Task",
                           1024,
                           NULL,
                           1,
                           &task_3,
                           cpu_core);                        

    //**If want to show that accomplished tasks here instead of "ready_task"
    //  xSemaphoreTake(bin_sem, portMAX_DELAY);
    //  Serial.println("Sensor 1 or 2 took!");              
}

void loop()
{
    vTaskDelay(portMAX_DELAY);
}