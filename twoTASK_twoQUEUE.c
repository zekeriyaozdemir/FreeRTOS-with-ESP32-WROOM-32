/*
 * TASK A:
 *          #Prints any new messages from Queue 2
 *          #Reads serial input from user
 *          #Echo input back to serial terminal
 *          #If "delay xxx", send xxx(number) to Queue 1
 * TASK B:
 *          #Updates t with any new values from Queue 1
 *          #Blinks LED with t delay
 *          #Every time LED blinks 100 times
 *          #Send "Blinked" string to Queue 2
*/

#if CONFIG_FREERTOS_UNICORE
    static const BaseType_t cpu_core = 0;
#else
    static const BaseType_t cpu_core = 1;
#endif

//**Settings
static const uint8_t queue_len_1 = 1;
static const uint8_t queue_len_2 = 1;

//**Led configuration
static const int LED_PIN = 2;

//**Globals
static QueueHandle_t queue_1;
static QueueHandle_t queue_2;

//**TASK A
void printMessage(void* parameters)
{
   char arrMessage[20];
   xQueueReceive(queue_2, (void *)&arrMessage, 10);
   Serial.println(arrMessage);
}

//**TASK B
void blinkLedTask(void* parameters)
{

}

void setup()
{
   //**Baudrate COM
   Serial.begin(115200);

   pinMode(LED_PIN, OUTPUT);

   vTaskDelay(pdMS_TO_TICKS(2000)); //**2 seconds delay
   Serial.println();
   Serial.println("----------- FreeRTOS QUEUE with two TASK -----------");

   //**Create Queues
   queue_1 = xQueueCreate(queue_len_1, sizeof(int)); 
   queue_2 = xQueueCreate(queue_len_2, 20);

   //**Create Task A
   xTaskCreatePinnedToCore(printMessage,
                           "Print Message",
                           1024,
                           NULL,
                           1,
                           NULL,
                           cpu_core);

   //**Create Task B
   xTaskCreatePinnedToCore(blinkLedTask,
                           "Blink LED",
                           1024,
                           NULL,
                           1,
                           NULL,
                           cpu_core);
}

void loop()
{
    
}