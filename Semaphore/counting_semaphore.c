/*
 * ------------------------- Counting Semaphore Demo -------------------------
 * 
 * - Task1: ADC measurement
 * - Task2: temperature measurement
 * - Task3: Process sensor data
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
static SemaphoreHandle_t count_sem;

//**Task handles
static TaskHandle_t task_1;
static TaskHandle_t task_2;
static TaskHandle_t task_3;

//**Global sensor values
int adcValue = 0;
float temperature = 0;

//**TASK 1: ADC meausrement
void adc_measure(void *parameters)
{
    while(1)
    {
        // Simulated ADC measurement
        adcValue = analogRead(34);

        Serial.print("ADC Value: ");
        Serial.println(adcValue);

        //**Measurement completed
        xSemaphoreGive(count_sem);

        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

//**TASK 2: temperature measurement
void temp_meausre(void *parameters)
{
     while(1)
    {
        // Simulated temperature measurement
        temperature = 25.5;

        Serial.print("Temperature: ");
        Serial.println(temperature);

        //**Measurement completed
        xSemaphoreGive(count_sem);

        vTaskDelay(1500 / portTICK_PERIOD_MS);
    }
}

//**TASK 3: Process sensor data
void Process_Task(void *parameters)
{
    while(1)
    {
        //**Wait for ADC measurement
        xSemaphoreTake(count_sem, portMAX_DELAY);

        //**Wait for Temperature measurement
        xSemaphoreTake(count_sem, portMAX_DELAY);

        //**Both measurements completed
        Serial.println("Both measurements completed!");

        Serial.print("ADC: ");
        Serial.println(adcValue);

        Serial.print("Temperature: ");
        Serial.println(temperature);

        Serial.println("-*-*-*-*-*-**-*-*-*-*-*-*-*-*-*-*-*-*-*-*-");
    }
}

void setup()
{
   //**Baudrate COM
   Serial.begin(115200);
   
   //**wait for starting system
   vTaskDelay(3000 / portTICK_PERIOD_MS);
   Serial.println();
   Serial.println("---------- FreeRTOS BINARY SEMAPHORE ----------");

   //**Create Counting Semaphore
   count_sem = xSemaphoreCreateCounting(2, 0);


   //**Create Tasks
   xTaskCreatePinnedToCore(adc_measure,
                           "ADC task",
                           2048,
                           NULL,
                           1,
                           &task_1,
                           cpu_core);

   xTaskCreatePinnedToCore(temp_meausre,
                           "temperature task",
                           2048,
                           NULL,
                           1,
                           &task_2,
                           cpu_core);

   xTaskCreatePinnedToCore(Process_Task,
                           "Process Task",
                           2048,
                           NULL,
                           1,
                           &task_3,
                           cpu_core);                        
             
}

void loop()
{
    vTaskDelay(portMAX_DELAY);
}