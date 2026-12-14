#include "eeprom.h"
#include "tm4c123gh6pm.h"


/*
 * EEPROM status bits.
 */
#define EEPROM_WORKING      0x00000001U

#define EEPROM_PRETRY       0x00000008U
#define EEPROM_ERETRY       0x00000004U


/******************************************************************************
 * EEPROM_Delay
 *
 * Small delay required after enabling/resetting the EEPROM peripheral.
 ******************************************************************************/
static void EEPROM_Delay(void)
{
    volatile uint32_t delay;

    for(delay = 0U; delay < 10U; delay++)
    {
        /* Intentionally empty. */
    }
}


/******************************************************************************
 * EEPROM_WaitUntilReady
 *
 * Waits until the EEPROM controller finishes its current operation.
 ******************************************************************************/
static void EEPROM_WaitUntilReady(void)
{
    while((EEPROM_EEDONE_R & EEPROM_WORKING) != 0U)
    {
        /* Wait. */
    }
}


/******************************************************************************
 * EEPROM_Init
 ******************************************************************************/
uint8_t EEPROM_Init(void)
{
    /*
     * Enable the EEPROM peripheral clock.
     */
    SYSCTL_RCGCEEPROM_R |= 0x01U;

    EEPROM_Delay();

    /*
     * Wait for EEPROM power-on initialization.
     */
    EEPROM_WaitUntilReady();

    /*
     * Check for EEPROM recovery errors.
     */
    if((EEPROM_EESUPP_R & (EEPROM_PRETRY | EEPROM_ERETRY)) != 0U)
    {
        return 0U;
    }

    /*
     * Reset the EEPROM peripheral.
     */
    SYSCTL_SREEPROM_R |= 0x01U;
    SYSCTL_SREEPROM_R &= ~0x01U;

    EEPROM_Delay();

    /*
     * Wait for reset processing to finish.
     */
    EEPROM_WaitUntilReady();

    /*
     * Check again for EEPROM errors.
     */
    if((EEPROM_EESUPP_R & (EEPROM_PRETRY | EEPROM_ERETRY)) != 0U)
    {
        return 0U;
    }

    return 1U;
}


/******************************************************************************
 * EEPROM_WriteWord
 ******************************************************************************/
uint8_t EEPROM_WriteWord(uint32_t block,
                         uint32_t offset,
                         uint32_t data)
{
    /*
     * Select EEPROM location.
     */
    EEPROM_EEBLOCK_R = block;
    EEPROM_EEOFFSET_R = offset;

    /*
     * Writing EERDWR begins the EEPROM write operation.
     */
    EEPROM_EERDWR_R = data;

    /*
     * Wait until programming finishes.
     */
    EEPROM_WaitUntilReady();

    /*
     * Check whether the operation completed successfully.
     */
    if((EEPROM_EEDONE_R & 0x00000018U) != 0U)
    {
        return 0U;
    }

    return 1U;
}


/******************************************************************************
 * EEPROM_ReadWord
 ******************************************************************************/
uint32_t EEPROM_ReadWord(uint32_t block,
                         uint32_t offset)
{
    EEPROM_EEBLOCK_R = block;
    EEPROM_EEOFFSET_R = offset;

    return EEPROM_EERDWR_R;
}