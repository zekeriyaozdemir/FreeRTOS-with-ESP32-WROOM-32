/*
 * TASK A:
 *          #Prints any new messages from Queue 2
 *          #Reads serial input from user
 *          #Echo input back to serial terminal
 *          #Send xxx(number) to Queue 1 for delay time
 * TASK B:
 *          #Updates t with any new values from Queue 1
 *          #Blinks LED with t delay
 *          #Every time LED blinks 100 times send "Blinked" string to Queue 2
 *          
*/

#if CONFIG_FREERTOS_UNICORE
    static const BaseType_t cpu_core = 0;
#else
    static const BaseType_t cpu_core = 1;
#endif

//**Settings
static const uint8_t queue_len_1 = 5;
static const uint8_t queue_len_2 = 5;

//**Led configuration
static const int LED_PIN = 2;

//**Globals
static QueueHandle_t queue_1;
static QueueHandle_t queue_2;

//**TASK A
void printMessage(void* parameters)
{
   char arrMessage[20];
   char RX_Message[20];
   
   while(1)
   {
        //**If there is new message from Queue 2, print it
        if(xQueueReceive(queue_2, (void *)&arrMessage, 10) == pdTRUE)
        {
            Serial.println(arrMessage);
        }

        //**Get message from user
        if (Serial.available()) 
        {
            int len = Serial.readBytesUntil('\n', RX_Message, 19);
            RX_Message[len] = '\0';
            Serial.println(RX_Message);

            //**Convert directly to the number if it is valid send it to the Queue 1
            int delayVal = atoi(RX_Message);
            if (delayVal > 0) {
                xQueueSend(queue_1, &delayVal, 0);
            }
        }    
   }
   vTaskDelay(pdMS_TO_TICKS(1000));
}

//**TASK B
void blinkLedTask(void* parameters)
{
    int T_time = 500;    //**default time delay
    int counter = 0;
    char msg[20] = "Blinked";

    while(1)
    {
        //**t with any new values from Queue 1 and updates
        xQueueReceive(queue_1, (void *)&T_time ,0);

        //**LED Blinks acording to time 't'
        digitalWrite(LED_PIN, HIGH);
        vTaskDelay(pdMS_TO_TICKS(T_time));
        digitalWrite(LED_PIN, LOW);
        vTaskDelay(pdMS_TO_TICKS(T_time));
        
        //**When LED blink 100 times send message to the Queue 2
        counter++;
        if(counter == 100)
        {
            xQueueSend(queue_2, (void *)&msg, 0);
            counter = 0;
        }
        
    }
}

void setup()
{
   //**Baudrate COM
   Serial.begin(115200);

   pinMode(LED_PIN, OUTPUT);

   vTaskDelay(pdMS_TO_TICKS(2000)); //**2 seconds delay for ready system
   Serial.println();
   Serial.println("----------- FreeRTOS QUEUE with two TASK -----------");

   //**Create Queues
   queue_1 = xQueueCreate(queue_len_1, sizeof(int)); 
   queue_2 = xQueueCreate(queue_len_2, sizeof(char[20]));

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
    //**Do not anything
}