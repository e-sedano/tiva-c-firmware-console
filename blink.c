#include "blink.h"
#include "led.h"
#include "software_timer.h"

static SoftwareTimer blinkTimer;
	
static uint8_t blinkEnabled;	// indicates whether the blink feature is enabled; 0U = disabled, 1U = enabled
static uint8_t blinkColor;		// stores the color currently blinked
static uint8_t ledIsOn;				// tracks current physical LED state; 0U = LED is off, 1U = LED is on
static uint32_t blinkIntervalMs;	// stores the requested blink interval in ms

void Blink_Init(void)
{
    
	SoftwareTimer_Init(&blinkTimer);
	blinkColor = LED_OFF;
	blinkIntervalMs = 0U;
	blinkEnabled = 0U;
	ledIsOn = 0U;

	LED_OffAll();
}

void Blink_Start(uint8_t color, uint32_t intervalMs)
{
	
	blinkColor = color;
	blinkIntervalMs = intervalMs;

	blinkEnabled = 1U;

	LED_SetColor(blinkColor);
	ledIsOn = 1U;
  
	SoftwareTimer_Start(&blinkTimer, blinkIntervalMs);
}

void Blink_Stop(void)
{
	
	blinkEnabled = 0U;

	ledIsOn = 0U;
	
	SoftwareTimer_Stop(&blinkTimer);
	
	LED_OffAll();
}

void Blink_Update(void)
{
    
	if(blinkEnabled == 0U){
		return;
	}

	if(SoftwareTimer_Expired(&blinkTimer) != 0U){
		
		if(ledIsOn != 0U){
				LED_OffAll();
				ledIsOn = 0U;
		}
		else{
				LED_SetColor(blinkColor);
				ledIsOn = 1U;
		}

		SoftwareTimer_Start(&blinkTimer, blinkIntervalMs);
	}
}
uint8_t Blink_IsEnabled(void)
{
    return blinkEnabled;
}
