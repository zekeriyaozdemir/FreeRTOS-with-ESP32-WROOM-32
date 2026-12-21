/*
 * In this project I have observed 'Memory Allocation' in Stack and Heap.
 * Glance for some API such as... 
 * uxTaskGetStackHighWaterMark() is return remaining area (words) of stack,
 * xPortGetFreeHeapSize() is return remaining area (bytes) of heap,
 * pvPortMalloc() is dynamic memory allocation in FreeRTOS,
 * vPortFree() is to release memory to the heap.
*/

//**Using Core 1 (CONFIG_FREERTOS_UNICORE is '0' because of macro is.)
#if CONFIG_FREERTOS_UNICORE
    static const BaseType_t app_cpu = 0;
#else
    static const BaseType_t app_cpu = 1;
#endif    

//**Task: mundane task for testing
void testTask(void *parameter)
{
  while(1)
  {
    int A = 1;
    int B[150];

    for(int i = 0; i < 100; i++)
    {
       B[i] = A + 1; 
    }
    Serial.println(B[0]);

    //**Print out remaining stack memory (words)
    Serial.print("High Water mark (words): ");
    Serial.println(uxTaskGetStackHighWaterMark(NULL));

    //**Print out number of free heap memory bytes before malloc
    Serial.print("Heap before malloc (bytes): ");
    Serial.println(xPortGetFreeHeapSize());
    
    //**Dynamic memory allocation in FreeRTOS
    int *ptr = (int *)pvPortMalloc(1024 * sizeof(int));
    
    //**check malloc output
    if(ptr == NULL) {
      Serial.println("Not Enough Heap!");
    }
    else {
       //**Do sth with the memory so it's not optimized out by the compiler
       for(int i = 0; i < 1024; i++)
       {
         ptr[i] = 3;
       }
    }

    //**Print out number of free heap memory bytes after malloc
    Serial.print("Heap after malloc (bytes): ");
    Serial.println(xPortGetFreeHeapSize());
    
    //**Free up our allocated memory
    vPortFree(ptr);

    //**wait for a while
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void setup()
{
  //**Configure Serial
  Serial.begin(115200);

  //**Wait a moment to start
  vTaskDelay(pdMS_TO_TICKS(2000));
  Serial.println();
  Serial.println("----------FreeRTOS Memory Demo----------");

  //**Start task
  xTaskCreatePinnedToCore(testTask,
                          "Test Task",
                          1500,
                          NULL,
                          1,
                          NULL,
                          app_cpu);
  
  //**Delete "setup and loop" task
  vTaskDelete(NULL);
}

void loop()
{}