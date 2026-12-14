#include <stdint.h>
#include "clock.h"
#include "timer.h"
#include "led.h"
#include "button.h"
#include "uart.h"
#include "cli.h"
#include "blink.h"
#include "scheduler.h"
#include "event_manager.h"
#include "app.h"
#include "configuration.h"
#include "spi.h"
#include "i2c.h"
#include "mpu6050.h"
#include "adc.h"
#include "pwm.h"
#include "led_controller.h"

volatile uint8_t clockStatus = 1U;
volatile uint32_t clockFrequency = 0U;

int main(void)
{
    /* Configure clock before peripherals */
    clockStatus = Clock_Init();
    clockFrequency = Clock_GetFrequency();
    if(clockStatus != 0U)
    {
        while(1) {}
    }

    Timer_Init();
    LED_Init();
    Button_Init();
    UART0_Init();
    SPI_Init();
    I2C_Init();
    ADC_Init();
    PWM_Init();

    CLI_Init();
    Scheduler_Init();
    EventManager_Init();
    Blink_Init();
    Configuration_Init();
    App_Init();
    LEDController_Init();
    Blink_Start(Configuration_GetBlinkColor(),
                Configuration_GetBlinkInterval());

    Scheduler_AddTask(CLI_Update, 1U);
    Scheduler_AddTask(Button_Update, 10U);
    Scheduler_AddTask(App_Update, 10U);
    Scheduler_AddTask(MPU6050_Update, 100U);
    Scheduler_AddTask(ADC_Update, 20U);
    Scheduler_AddTask(LEDController_Update, 10U);

    /* Cooperative scheduler */
    while(1)
    {
        Scheduler_Run();
    }
}
