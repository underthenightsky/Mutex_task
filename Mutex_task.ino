SemaphoreHandle_t Mutex =NULL ;

void vSlowPrint(const char *pcString) {
  for (int i = 0; pcString[i] != '\0'; i++) {
    Serial.print(pcString[i]);
    vTaskDelay(pdMS_TO_TICKS(5));
  }
  Serial.println(' ');
}

void TaskA(void *pvParameters) {
  while (1) {
    if(Mutex != NULL){
    if (xSemaphoreTake(Mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
      vSlowPrint("[TASK A IS RUNNING]");
      xSemaphoreGive(Mutex);
    }
    }
      vTaskDelay(pdMS_TO_TICKS(100));
  }
}
void TaskB(void *pvParameters) {
  while (1) {
    if(Mutex != NULL){
    if (xSemaphoreTake(Mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
      vSlowPrint("{task b is running}");
      xSemaphoreGive(Mutex);
    }
    }
    vTaskDelay(pdMS_TO_TICKS(100));
  }

}


void setup() {
  Serial.begin(300);

  Mutex = xSemaphoreCreateMutex();
   if (Mutex == NULL) {
    Serial.println("Failed to create mutex!");
    while (1);
  }
  xTaskCreate(TaskA, "TaskA", 3024, NULL, 1, NULL);
  xTaskCreate(TaskB, "TaskB", 3024, NULL, 1, NULL);
}
void loop() {
}