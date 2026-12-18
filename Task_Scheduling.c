/**
***Task_Scheduling with two task as task_1 and task_2
***and last point delete task_1
***and change priority of task_2 as less priority
***/

/*single core FreeRTOS macro=1
  pair core FreeRTOS   macro=0 
  ESP32 WROOM-32 has 2 core*/
#if CONFIG_FREERTOS_UNICORE           //**use only core 1 for demo purposes
static const BaseType_t app_cpu = 0;
#else
static const BaseType_t app_cpu = 1;
#endif

//**Configure LED Pin
static const int led_pin = 2;

//**some string to print
const char MESSAGE[] = "HELLO PROJECT!";

//**Task handles
static TaskHandle_t task_1 = NULL;
static TaskHandle_t task_2 = NULL;

//**Tasks------------------------------------------------------

//**Task: Print to serial terminal with lower priority
void start_Task_1(void *parameter)
{
  //**count number of characters in string
  int MESSAGE_LENGTH = strlen(MESSAGE);

  //**Print string to Terminal
  while(1)
  {
    Serial.println();
    for(int i = 0; i < MESSAGE_LENGTH; i++)
    {
       Serial.print(MESSAGE[i]);
    }
    Serial.println();
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

//**Task: Print to serial terminal with higher priority, and Turn LED
void start_Task_2(void *parameter)
{
  while(1)
  {
    Serial.print('*');
    digitalWrite(led_pin, HIGH);
    vTaskDelay(pdMS_TO_TICKS(1000));
    digitalWrite(led_pin, LOW);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void setup() 
{
  //**Baudrate
  Serial.begin(300);

  //**configure GPIO pin LED
  pinMode(led_pin, OUTPUT);

  //**Wait a moment to start
  vTaskDelay(pdMS_TO_TICKS(1000));
  Serial.println();
  Serial.println("--------FreeRTOS Task-Scheduling Demo--------");

  //**Print self priority
  Serial.print("Setup and loop task running on core ");
  Serial.print(xPortGetCoreID());
  Serial.print(" with priority ");
  Serial.println(uxTaskPriorityGet(NULL));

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
  //**Output monitor Message ---HELLO PROJECT!---
  xTaskCreatePinnedToCore(    
            start_Task_1,        
            "Task 1",     
            1024,             
            NULL,             
            1,                
            &task_1,             
            app_cpu);         
 
 //**Put char ---*--- and Turn-ON/OFF LED
xTaskCreatePinnedToCore(    
            start_Task_2,        
            "Task 2",     
            1024,             
            NULL,             
            2,                
            &task_2,             
            app_cpu);         
}

void loop()
{
  //**Suspend the higher priority task for some intervals
  for(int i = 0; i < 3; i++)
  {
    vTaskSuspend(task_2);            //**Suspend task as you can see 1 second
    vTaskDelay(pdMS_TO_TICKS(1000));
    vTaskResume(task_2);             //**And resume task as you can see 1 second
    vTaskDelay(pdMS_TO_TICKS(1000));

  }

  //**Delete the lower priority task
  if(task_1 != NULL)
  {
    vTaskDelete(task_1);
    task_1 = NULL;
  }

  //**Change the prioirty of task_2 as 1.
  vTaskPrioritySet(task_2, 1);

}
