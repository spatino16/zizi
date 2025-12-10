#include "CC_ThermostatMode.h"

/* Minimal internal storage */
static uint8_t currentMode = 0;

/* Example: support 3 modes: Off / Heat / Cool  → 0x07 mask (bits 0–2) */
static uint8_t supportedModesMask[1] = { 0x07 };

void appGetThermostatModeMask(uint8_t* masks, uint8_t* nmask)
{
    masks[0] = supportedModesMask[0];
    *nmask = 1;
}

void appGetThermostatMode(uint8_t endpoint,
                          uint8_t* pMode,
                          uint8_t* pNum_manufacturer_data_fields,
                          uint8_t* pManufacturer_data)
{
    (void)endpoint;

    *pMode = currentMode;
    *pNum_manufacturer_data_fields = 0;  // minimal for now
    // manufacturer data not used → no need to set pManufacturer_data
}

void appSetThermostatMode(const uint8_t mode,
                          const uint8_t num_manufacturer_data_fields,
                          const uint8_t* manufacturer_data)
{
    (void)num_manufacturer_data_fields;
    (void)manufacturer_data;

    currentMode = mode;   // just store it
}
/**
 * @brief Function that gets params of setpoint.If unsupported defalaut values are sent back
 * @param setpointType :uint8_t setpointType whose params need to be get
 * @param pPrecision : uint8_t* pPrecision to fill precision of setpoint
 * @param pScale :  uint8_t* pScale to fill scale of setpoint
 * @param pSize : uint8_t* pSize to fill size of setpoint
 * @param pValues : uint8_t* pValues buffer is filled up in accordance with size
 * @return : None
 */