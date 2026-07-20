#include <stdio.h>
#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"

void vAssertCalled(const char *pcFile, unsigned long ulLine)
{
  printf("Assertion failed in %s:%lu\n", pcFile, ulLine);
  taskDISABLE_INTERRUPTS();
  for (;;) {}
}

static void task_core0(void *arg)
{
  gpio_init(25);
  gpio_set_dir(25, GPIO_OUT);

  for (;;)
  {
    printf("Core 0: %d\n", get_core_num());
    gpio_put(25, 1);
    vTaskDelay(pdMS_TO_TICKS(200));
    gpio_put(25, 0);
    vTaskDelay(pdMS_TO_TICKS(200));
  }
}

static void task_core1(void *arg)
{
  gpio_init(26);
  gpio_set_dir(26, GPIO_OUT);

  for (;;)
  {
    printf("Core 1: %d\n", get_core_num());
    gpio_put(26, 1);
    vTaskDelay(pdMS_TO_TICKS(300));
    gpio_put(26, 0);
    vTaskDelay(pdMS_TO_TICKS(300));
  }
}

int main(void)
{
  stdio_init_all();

  printf("Boot FreeRTOS dual-core example\n");

  xTaskCreateAffinitySet(task_core0, "core0_task", 256, NULL, 2, 0x01, NULL);
  xTaskCreateAffinitySet(task_core1, "core1_task", 256, NULL, 2, 0x02, NULL);

  printf("Starting scheduler\n");
  vTaskStartScheduler();

  for (;;) {
    tight_loop_contents();
  }
}
