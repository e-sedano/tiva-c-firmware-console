#include "configuration.h"
#include "eeprom.h"
#include "led.h"


/*
 * EEPROM locations used by the configuration system.
 */
#define CONFIG_EEPROM_BLOCK             0U

#define CONFIG_MAGIC_OFFSET             0U
#define CONFIG_BLINK_COLOR_OFFSET       1U
#define CONFIG_BLINK_INTERVAL_OFFSET    2U


/*
 * Private RAM copy of the current configuration.
 */
static Configuration configuration;


/******************************************************************************
 * Configuration_Load
 *
 * Attempts to load configuration from EEPROM.
 *
 * Returns:
 *   1U = valid configuration loaded
 *   0U = no valid configuration found
 ******************************************************************************/
static uint8_t Configuration_Load(void)
{
    uint32_t storedMagic;

    /*
     * Read the magic number first.
     */
    storedMagic = EEPROM_ReadWord(CONFIG_EEPROM_BLOCK,
                                  CONFIG_MAGIC_OFFSET);

    /*
     * If the magic number doesn't match, the EEPROM does not contain
     * configuration data that we recognize.
     */
    if(storedMagic != CONFIG_MAGIC)
    {
        return 0U;
    }

    /*
     * Magic number is valid.
     * Load the saved settings into RAM.
     */
    configuration.magic = storedMagic;

    configuration.blinkColor =
        (uint8_t)EEPROM_ReadWord(CONFIG_EEPROM_BLOCK,
                                 CONFIG_BLINK_COLOR_OFFSET);

    configuration.blinkIntervalMs =
        EEPROM_ReadWord(CONFIG_EEPROM_BLOCK,
                        CONFIG_BLINK_INTERVAL_OFFSET);

    return 1U;
}


/******************************************************************************
 * Configuration_Init
 ******************************************************************************/
void Configuration_Init(void)
{
    /*
     * Initialize the EEPROM hardware.
     */
    if(EEPROM_Init() == 0U)
    {
        /*
         * EEPROM failed.
         * The firmware can still operate using defaults.
         */
        Configuration_SetDefaults();
        return;
    }

    /*
     * Try loading previously saved settings.
     */
    if(Configuration_Load() == 0U)
    {
        /*
         * Nothing valid was stored.
         */
        Configuration_SetDefaults();

        /*
         * Store the defaults so they become the initial
         * persistent configuration.
         */
        (void)Configuration_Save();
    }
}


/******************************************************************************
 * Configuration_SetDefaults
 ******************************************************************************/
void Configuration_SetDefaults(void)
{
    configuration.magic = CONFIG_MAGIC;
    configuration.blinkColor = LED_RED;
    configuration.blinkIntervalMs = 500U;
}


/******************************************************************************
 * Configuration_Save
 ******************************************************************************/
uint8_t Configuration_Save(void)
{
    /*
     * Write the settings first.
     */
    if(EEPROM_WriteWord(CONFIG_EEPROM_BLOCK,
                        CONFIG_BLINK_COLOR_OFFSET,
                        (uint32_t)configuration.blinkColor) == 0U)
    {
        return 0U;
    }

    if(EEPROM_WriteWord(CONFIG_EEPROM_BLOCK,
                        CONFIG_BLINK_INTERVAL_OFFSET,
                        configuration.blinkIntervalMs) == 0U)
    {
        return 0U;
    }

    /*
     * Write the magic number LAST.
     *
     * This marks the configuration as valid.
     */
    if(EEPROM_WriteWord(CONFIG_EEPROM_BLOCK,
                        CONFIG_MAGIC_OFFSET,
                        CONFIG_MAGIC) == 0U)
    {
        return 0U;
    }

    return 1U;
}


/******************************************************************************
 * Configuration_SetBlink
 ******************************************************************************/
void Configuration_SetBlink(uint8_t color,
                            uint32_t intervalMs)
{
    configuration.blinkColor = color;
    configuration.blinkIntervalMs = intervalMs;
}


/******************************************************************************
 * Configuration_GetBlinkColor
 ******************************************************************************/
uint8_t Configuration_GetBlinkColor(void)
{
    return configuration.blinkColor;
}


/******************************************************************************
 * Configuration_GetBlinkInterval
 ******************************************************************************/
uint32_t Configuration_GetBlinkInterval(void)
{
    return configuration.blinkIntervalMs;
}