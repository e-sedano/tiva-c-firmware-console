#include "clock.h"

#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "i2c.h"

#define I2C_TIMEOUT 100000U

static uint8_t i2cReady = 0U;

#define I2C_BUSY    0x01U
#define I2C_ERROR   0x02U
#define I2C_BUSBSY  0x40U

#define I2C_RUN     0x01U
#define I2C_START   0x02U
#define I2C_STOP    0x04U

static uint8_t I2C_WaitWhileBusy(void)
{
    uint32_t timeout = I2C_TIMEOUT;

    /* Allow controller to start */
    (void)I2C0_MCS_R;
    (void)I2C0_MCS_R;

    /* Wait for command completion */
    while((I2C0_MCS_R & I2C_BUSY) != 0U)
    {
        if(timeout-- == 0U)
        {
            return 1U;
        }
    }

    return 0U;
}

static uint8_t I2C_WaitForBus(void)
{
    uint32_t timeout = I2C_TIMEOUT;

    if(i2cReady == 0U)
    {
        return 1U;
    }

    /* Wait until bus is available */
    while((I2C0_MCS_R & I2C_BUSBSY) != 0U)
    {
        if(timeout-- == 0U)
        {
            return 1U;
        }
    }

    return 0U;
}

void I2C_Init(void)
{
    uint32_t timeout = I2C_TIMEOUT;
    i2cReady = 0U;
    /* Enable Port B and I2C0 clocks */
    SYSCTL_RCGCGPIO_R |= 0x02U;
    SYSCTL_RCGCI2C_R |= 0x01U;

    while((SYSCTL_PRGPIO_R & 0x02U) == 0U)
    {
        if(timeout-- == 0U) return;
    }

    timeout = I2C_TIMEOUT;

    while((SYSCTL_PRI2C_R & 0x01U) == 0U)
    {
        if(timeout-- == 0U) return;
    }

    /* Configure PB2 and PB3 for I2C */
    GPIO_PORTB_AFSEL_R |= 0x0CU;

    GPIO_PORTB_PCTL_R =
        (GPIO_PORTB_PCTL_R & ~0x0000FF00U) | 0x00003300U;

    GPIO_PORTB_DEN_R |= 0x0CU;
    GPIO_PORTB_AMSEL_R &= ~0x0CU;

    /* SDA uses open-drain */
    GPIO_PORTB_ODR_R |= 0x08U;

    /* Enable I2C master */
    I2C0_MCR_R = 0x10U;

    /* 50 kHz using configured clock */
    I2C0_MTPR_R = (Clock_GetFrequency() / (20U * 50000U)) - 1U;
    i2cReady = 1U;
}

uint8_t I2C_Write(uint8_t address, uint8_t data)
{
    if(I2C_WaitForBus() != 0U)
    {
        return 1U;
    }

    I2C0_MSA_R = ((uint32_t)address << 1);
    I2C0_MDR_R = data;

    I2C0_MCS_R = I2C_START | I2C_RUN | I2C_STOP;

    if(I2C_WaitWhileBusy() != 0U)
    {
        return 1U;
    }

    if((I2C0_MCS_R & I2C_ERROR) != 0U)
    {
        return 1U;
    }

    return 0U;
}

uint8_t I2C_Read(uint8_t address, uint8_t *data)
{
    if(data == 0)
    {
        return 1U;
    }

    if(I2C_WaitForBus() != 0U)
    {
        return 1U;
    }

    I2C0_MSA_R = ((uint32_t)address << 1) | 0x01U;

    I2C0_MCS_R = I2C_START | I2C_RUN | I2C_STOP;

    if(I2C_WaitWhileBusy() != 0U)
    {
        return 1U;
    }

    if((I2C0_MCS_R & I2C_ERROR) != 0U)
    {
        return 1U;
    }

    *data = (uint8_t)(I2C0_MDR_R & 0xFFU);

    return 0U;
}

uint8_t I2C_ReadRegister(uint8_t address,
                         uint8_t reg,
                         uint8_t *data)
{
    if(data == 0)
    {
        return 1U;
    }

    if(I2C_WaitForBus() != 0U)
    {
        return 1U;
    }

    /* Select register in write mode */
    I2C0_MSA_R = ((uint32_t)address << 1);
    I2C0_MDR_R = reg;

    I2C0_MCS_R = I2C_START | I2C_RUN;

    if(I2C_WaitWhileBusy() != 0U)
    {
        return 1U;
    }

    if((I2C0_MCS_R & I2C_ERROR) != 0U)
    {
        I2C0_MCS_R = I2C_STOP;
        (void)I2C_WaitWhileBusy();
        return 1U;
    }

    /* Switch to read mode */
    I2C0_MSA_R = ((uint32_t)address << 1) | 0x01U;

    /* Repeated START, read, STOP */
    I2C0_MCS_R = I2C_START | I2C_RUN | I2C_STOP;

    if(I2C_WaitWhileBusy() != 0U)
    {
        return 1U;
    }

    if((I2C0_MCS_R & I2C_ERROR) != 0U)
    {
        return 1U;
    }

    *data = (uint8_t)(I2C0_MDR_R & 0xFFU);

    return 0U;
}

uint8_t I2C_WriteRegister(uint8_t address,
                          uint8_t reg,
                          uint8_t data)
{
    if(I2C_WaitForBus() != 0U)
    {
        return 1U;
    }

    /* Select register */
    I2C0_MSA_R = ((uint32_t)address << 1);
    I2C0_MDR_R = reg;

    I2C0_MCS_R = I2C_START | I2C_RUN;

    if(I2C_WaitWhileBusy() != 0U)
    {
        return 1U;
    }

    if((I2C0_MCS_R & I2C_ERROR) != 0U)
    {
        I2C0_MCS_R = I2C_STOP;
        (void)I2C_WaitWhileBusy();
        return 1U;
    }

    /* Write register value */
    I2C0_MDR_R = data;
    I2C0_MCS_R = I2C_RUN | I2C_STOP;

    if(I2C_WaitWhileBusy() != 0U)
    {
        return 1U;
    }

    if((I2C0_MCS_R & I2C_ERROR) != 0U)
    {
        return 1U;
    }

    return 0U;
}


uint8_t I2C_ReadRegisters(uint8_t address,
                          uint8_t startReg,
                          uint8_t *buffer,
                          uint8_t length)
{
    uint8_t index;

    if((buffer == 0) || (length == 0U))
    {
        return 1U;
    }

    /* Wait until bus is available */
    if(I2C_WaitForBus() != 0U)
    {
        return 1U;
    }

    /* Select starting register */
    I2C0_MSA_R = ((uint32_t)address << 1);
    I2C0_MDR_R = startReg;
    I2C0_MCS_R = I2C_START | I2C_RUN;

    if(I2C_WaitWhileBusy() != 0U)
    {
        return 1U;
    }

    if((I2C0_MCS_R & I2C_ERROR) != 0U)
    {
        I2C0_MCS_R = I2C_STOP;
        (void)I2C_WaitWhileBusy();
        return 1U;
    }

    /* Switch to read mode */
    I2C0_MSA_R = ((uint32_t)address << 1) | 0x01U;

    for(index = 0U; index < length; index++)
    {
        uint32_t command = I2C_RUN;

        if(index == 0U)
        {
            command |= I2C_START;
        }

        if(index < (uint8_t)(length - 1U))
        {
            command |= 0x08U; /* ACK */
        }
        else
        {
            command |= I2C_STOP;
        }

        I2C0_MCS_R = command;

        if(I2C_WaitWhileBusy() != 0U)
        {
            return 1U;
        }

        if((I2C0_MCS_R & I2C_ERROR) != 0U)
        {
            return 1U;
        }

        buffer[index] = (uint8_t)(I2C0_MDR_R & 0xFFU);
    }

    return 0U;
}
void I2C_Recover(void)
{
    /* Reset master peripheral, not the external sensor */
    i2cReady = 0U;
    SYSCTL_SRI2C_R |= 0x01U;
    (void)SYSCTL_SRI2C_R;
    (void)SYSCTL_SRI2C_R;
    SYSCTL_SRI2C_R &= ~0x01U;
    I2C_Init();
}
