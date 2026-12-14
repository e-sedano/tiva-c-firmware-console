#include "button.h"
#include "gpio.h"
#include "event_manager.h"

static unsigned char previousButtonState = 0U;

void Button_Init(void)
{
    GPIO_PortF_InputInit(BUTTON_SW1);
}

unsigned char Button_IsPressed(unsigned char button)
{
    if(GPIO_PortF_Read(button) == 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void Button_Update(void)
{
		unsigned char currentButtonState;
		Event buttonEvent;
	
		currentButtonState = Button_IsPressed(BUTTON_SW1);
	
		/*	
				-	Detect a new button press	
				-	Previous = released
				-	Current = pressed
		*/
	
		if((previousButtonState == 0U) && (currentButtonState == 1U))
		{
				/*	describing what happened	*/
				buttonEvent.type = EVENT_BUTTON_PRESSED;
			
				/*	1U represents SW1 for now		*/
				buttonEvent.data = 1U;
			
				/*	Post the Event to the system Event Queue		*/
				(void)EventManager_Post(&buttonEvent);
		}
		
		else if ((previousButtonState == 1U) && (currentButtonState == 0U))
		{
				buttonEvent.type = EVENT_BUTTON_RELEASED;
			
				buttonEvent.data = 1U;
			
				(void)EventManager_Post(&buttonEvent);
		}
		
		/*	save the current state so it becomes previous state during next Button_Update()		*/
		previousButtonState = currentButtonState;
}