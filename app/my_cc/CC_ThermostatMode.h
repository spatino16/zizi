/**
 * @file CC_ThermostatMode.h
 * @author vishal
 * @brief Thermostat mode command class interface
 * @date 24-May-2021
 *
 *
 */

#ifndef USER_COMMANDCLASSES_THERMOSTATMODE_CC_THERMOSTATMODE_H_
#define USER_COMMANDCLASSES_THERMOSTATMODE_CC_THERMOSTATMODE_H_

/******************************************************************************/
/**********************************Includes************************************/
/******************************************************************************/
#include <ZAF_types.h>
#include <ZW_TransportEndpoint.h>

/******************************************************************************/
/**********************************Defines*************************************/
/******************************************************************************/

#define MAX_THERMOSTATMODE_MANUFACTURER_NUM   8
#define MAX_THERMOSTATMODE_MASK_NUM           4

/******************************************************************************/
/**********************************Structures**********************************/
/******************************************************************************/

/**
 * Struct used to pass operational data to TSE module
 */
typedef struct s_CC_thermostat_mode_data_t_
{
  RECEIVE_OPTIONS_TYPE_EX rxOptions; /**< rxOptions */
} s_CC_thermostat_mode_data_t;


void CC_ThermostatMode_report_stx(
    TRANSMIT_OPTIONS_TYPE_SINGLE_EX txOptions,
    s_CC_thermostat_mode_data_t* pData);

void* CC_ThermostatMode_prepare_zaf_tse_data(RECEIVE_OPTIONS_TYPE_EX* pRxOpt);

/******************************************************************************/
/**********************************Functions Interface ************************/
/******************************************************************************/
extern void appGetThermostatModeMask(uint8_t* masks,uint8_t* nmask);

extern void appSetThermostatMode(const uint8_t mode, const uint8_t num_manufacturer_data_fields, const uint8_t* manufacturer_data );

extern void appGetThermostatMode(uint8_t endpoint, uint8_t* pMode, uint8_t* pNum_manufacturer_data_fields, uint8_t* pManufacturer_data );

received_frame_status_t
handleCommandClassThermostatMode(
  RECEIVE_OPTIONS_TYPE_EX *rxOpt,
  ZW_APPLICATION_TX_BUFFER *pCmd,
  uint8_t cmdLength);




#endif /* USER_COMMANDCLASSES_THERMOSTATMODE_CC_THERMOSTATMODE_H_ */
