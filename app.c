#include "app.h"
#include "event_manager.h"
#include "blink.h"
#include "led.h"
#include "led_controller.h"

void App_Init(void)
{

}

void App_Update(void)
{
	Event event;

	while(EventManager_Get(&event) != 0U)
    {
        switch(event.type)
        {
            case EVENT_BUTTON_PRESSED:

                if(LEDController_GetMode() != LED_MODE_GPIO)
                {
                    break;
                }
                if(Blink_IsEnabled() == 0U)
                {
                    Blink_Start(LED_RED, 500U);
                }
                else
                {
                    Blink_Stop();
                }

                break;
			case EVENT_BUTTON_RELEASED:

					break;
			case EVENT_NONE:
			case EVENT_UART_RECEIVED:
			case EVENT_TIMEOUT:
					
					break;

			default:
					break;
		}
		
	}

}
