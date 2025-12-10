/**
 * @file CC_ThermostatMode.c
 * @author memo
 * @brief Thermostat mode command class implementation
 * @date 32-May-2025
 *
 *
 */

/******************************************************************************/
/**********************************Includes************************************/
/******************************************************************************/

#include "CC_ThermostatMode.h"
#include <ZW_TransportLayer.h>
#include <string.h>
#include <ZAF_types.h>
#include <ZAF_TSE.h>
#include <ZW_typedefs.h>
#include "DebugPrint.h"

#include <zaf_transport_tx.h> // Trident SDK Transport Layer header


// Ensure UNUSED macro exists (Silabs SDK defines it, Trident may not ZW_typedefs.h) 
#ifndef UNUSED
#define UNUSED(x) (void)(x)
#endif


/******************************************************************************/
/**********************************Defines*************************************/
/******************************************************************************/
//#define DEBUGPRINT
#define GET_MODE_FROM_FRAME(x) ((x) & 0x1F)
#define GET_MANUFACTURER_NUM_FROM_FRAME(x) (((x) & 0xE0) >> 5)

/******************************************************************************/
/**********************************Globals*************************************/
/******************************************************************************/

/* True Status Engine (TSE) variables */
/* Indicate here which End Points (including root device) support each command class */
s_CC_thermostat_mode_data_t ZAF_TSE_ThermostatModeData;

/**
 * Prepare the data input for the TSE for any Thermostat mode CC command based on the pRxOption pointer.
 * @param pRxOpt pointer used to indicate how the frame was received (if any) and what endpoints are affected
*/
void* CC_ThermostatMode_prepare_zaf_tse_data(RECEIVE_OPTIONS_TYPE_EX* pRxOpt)
{
  /* Copy the RxOption in the data and return the pointer */
  ZAF_TSE_ThermostatModeData.rxOptions = *pRxOpt;
  return &ZAF_TSE_ThermostatModeData;
}

/******************************************************************************/
/**********************************Local Functions*****************************/
/******************************************************************************/
static void extractThermostatModeFrameData(uint8_t const thermostatModeFrame, uint8_t* const pMode, uint8_t* const PnumManufacturerDataFields)
{
  *pMode = thermostatModeFrame & 0x1F;
  *PnumManufacturerDataFields = (thermostatModeFrame & 0xE0) >> 5;
}

static uint8_t createLevelFrame(const uint8_t mode, const uint8_t num_manufacturer_data_fields)
{
  uint8_t level = (num_manufacturer_data_fields << 3) | (mode) ;
  //uint8_t level = (num_manufacturer_data_fields << 3) | (mode & 0x1F); -- recommended by memo but seems unnecessary
  return level;
}

static e_cmd_handler_return_code_t CommandClassThermostatModeSupportSet(
    uint8_t mode,
    uint8_t numManufacturerDataFields,
    uint8_t* manufacturerDataFields,
    uint8_t endpoint)
{
  UNUSED(endpoint);
  appSetThermostatMode(mode, numManufacturerDataFields, manufacturerDataFields);
  return E_CMD_HANDLER_RETURN_CODE_HANDLED;
}

static received_frame_status_t makeResponseFrame(ZW_APPLICATION_TX_BUFFER *pTxBuf, const uint8_t level, const uint8_t num_manufacturer_data_fields, uint8_t* pTxlen, uint8_t* pManufacturer_data)
{
  received_frame_status_t status = RECEIVED_FRAME_STATUS_SUCCESS;
  switch(num_manufacturer_data_fields)
  {
    case 0:
      pTxBuf->ZW_ThermostatModeReportV2Frame.cmdClass = COMMAND_CLASS_THERMOSTAT_MODE;
      pTxBuf->ZW_ThermostatModeReportV2Frame.cmd = THERMOSTAT_MODE_REPORT_V3;
      pTxBuf->ZW_ThermostatModeReportV2Frame.level = level;
      *pTxlen = sizeof(ZW_THERMOSTAT_MODE_REPORT_V2_FRAME);
      break;

    case 1:
      pTxBuf->ZW_ThermostatModeReport1byteV3Frame.cmdClass = COMMAND_CLASS_THERMOSTAT_MODE;
      pTxBuf->ZW_ThermostatModeReport1byteV3Frame.cmd = THERMOSTAT_MODE_REPORT_V3;
      pTxBuf->ZW_ThermostatModeReport1byteV3Frame.level = level;
      pTxBuf->ZW_ThermostatModeReport1byteV3Frame.manufacturerData1 = pManufacturer_data[0];
      *pTxlen = sizeof(ZW_THERMOSTAT_MODE_REPORT_1BYTE_V3_FRAME);
      break;

    case 2:
      pTxBuf->ZW_ThermostatModeReport2byteV3Frame.cmdClass = COMMAND_CLASS_THERMOSTAT_MODE;
      pTxBuf->ZW_ThermostatModeReport2byteV3Frame.cmd = THERMOSTAT_MODE_REPORT_V3;
      pTxBuf->ZW_ThermostatModeReport2byteV3Frame.level = level;
      pTxBuf->ZW_ThermostatModeReport2byteV3Frame.manufacturerData1 = pManufacturer_data[0];
      pTxBuf->ZW_ThermostatModeReport2byteV3Frame.manufacturerData2 = pManufacturer_data[1];
      *pTxlen = sizeof(ZW_THERMOSTAT_MODE_REPORT_2BYTE_V3_FRAME);
      break;

    case 3:
      pTxBuf->ZW_ThermostatModeReport3byteV3Frame.cmdClass = COMMAND_CLASS_THERMOSTAT_MODE;
      pTxBuf->ZW_ThermostatModeReport3byteV3Frame.cmd = THERMOSTAT_MODE_REPORT_V3;
      pTxBuf->ZW_ThermostatModeReport3byteV3Frame.level = level;
      pTxBuf->ZW_ThermostatModeReport3byteV3Frame.manufacturerData1 = pManufacturer_data[0];
      pTxBuf->ZW_ThermostatModeReport3byteV3Frame.manufacturerData2 = pManufacturer_data[1];
      pTxBuf->ZW_ThermostatModeReport3byteV3Frame.manufacturerData3 = pManufacturer_data[2];
      *pTxlen = sizeof(ZW_THERMOSTAT_MODE_REPORT_3BYTE_V3_FRAME);
      break;

    case 4:
      pTxBuf->ZW_ThermostatModeReport4byteV3Frame.cmdClass = COMMAND_CLASS_THERMOSTAT_MODE;
      pTxBuf->ZW_ThermostatModeReport4byteV3Frame.cmd = THERMOSTAT_MODE_REPORT_V3;
      pTxBuf->ZW_ThermostatModeReport4byteV3Frame.level = level;
      pTxBuf->ZW_ThermostatModeReport4byteV3Frame.manufacturerData1 = pManufacturer_data[0];
      pTxBuf->ZW_ThermostatModeReport4byteV3Frame.manufacturerData2 = pManufacturer_data[1];
      pTxBuf->ZW_ThermostatModeReport4byteV3Frame.manufacturerData3 = pManufacturer_data[2];
      pTxBuf->ZW_ThermostatModeReport4byteV3Frame.manufacturerData4 = pManufacturer_data[3];
      *pTxlen = sizeof(ZW_THERMOSTAT_MODE_REPORT_4BYTE_V3_FRAME);
      break;

    default:
      *pTxlen = 0;
      DPRINTF("THERMOSTAT_SETPOINT_GET_V3 ERROR \n");
      status = RECEIVED_FRAME_STATUS_FAIL;
      break;

  }
  return status;

}

/******************************************************************************/
/**********************************Global Functions****************************/
/******************************************************************************/

void CC_ThermostatMode_report_stx(
    TRANSMIT_OPTIONS_TYPE_SINGLE_EX txOptions,
    s_CC_thermostat_mode_data_t* pData)
{
  DPRINTF("* %s() *\n"
          "\ttxOpt.src = %d\n"
          "\ttxOpt.options %#02x\n"
          "\ttxOpt.secOptions %#02x\n",
          __func__, txOptions.sourceEndpoint, txOptions.txOptions, txOptions.txSecOptions);

  /* Prepare payload for report */
  ZAF_TRANSPORT_TX_BUFFER  TxBuf;
  ZW_APPLICATION_TX_BUFFER *pTxBuf = &(TxBuf.appTxBuf);
  memset((uint8_t*)pTxBuf, 0, sizeof(ZW_APPLICATION_TX_BUFFER));

  uint8_t mode;
  uint8_t num_manufacturer_data_fields = 0x00;
  uint8_t manufacturer_data[MAX_THERMOSTATMODE_MANUFACTURER_NUM] = {0};
  uint8_t txlen;

  appGetThermostatMode(
      pData->rxOptions.destNode.endpoint,
      &mode,
      &num_manufacturer_data_fields,
      manufacturer_data);

  uint8_t level = createLevelFrame(mode, num_manufacturer_data_fields);

  makeResponseFrame(
      pTxBuf,
      level,
      num_manufacturer_data_fields,
      &txlen,
      manufacturer_data);

  // -----------------------------
  // TRIDENT SDK TRANSPORT LAYER
  // -----------------------------
  zaf_tx_options_t zaf_tx_options = {0};

  // Convert Rx options -> TX options
  zaf_transport_rx_to_tx_options(&pData->rxOptions, &zaf_tx_options);

  // Now send using Trident API
  if (!zaf_transport_tx((uint8_t*)pTxBuf,
                        txlen,
                        ZAF_TSE_TXCallback,
                        &zaf_tx_options))
  {
      DPRINTF("%s(): zaf_transport_tx() failed.\n", __func__);
  }
}

received_frame_status_t
handleCommandClassThermostatMode(
  RECEIVE_OPTIONS_TYPE_EX *rxOpt,
  ZW_APPLICATION_TX_BUFFER *pCmd,
  uint8_t cmdLength)
{
  uint8_t txlen;                        /* length of transmit buffer */
  switch (pCmd->ZW_Common.cmd)
  {
    case THERMOSTAT_MODE_GET:
      if(false == Check_not_legal_response_job(rxOpt))
      {
        ZAF_TRANSPORT_TX_BUFFER  TxBuf;
        ZW_APPLICATION_TX_BUFFER *pTxBuf = &(TxBuf.appTxBuf);
        memset((uint8_t*)pTxBuf, 0, sizeof(ZW_APPLICATION_TX_BUFFER) );

        // TRANSMIT_OPTIONS_TYPE_SINGLE_EX *pTxOptionsEx; -- delete after testing
        // RxToTxOptions(rxOpt, &pTxOptionsEx); -- delete after testing

        // new type for Trident SDK
        zaf_tx_options_t tx_options = {0};

        //convert Rx options -> TX options
        zaf_transport_rx_to_tx_options(rxOpt, &tx_options);

        uint8_t mode;
        uint8_t num_manufacturer_data_fields;
        uint8_t manufacturer_data[MAX_THERMOSTATMODE_MANUFACTURER_NUM] = {0};

        appGetThermostatMode(rxOpt->destNode.endpoint, &mode, &num_manufacturer_data_fields, manufacturer_data );
        uint8_t level = (num_manufacturer_data_fields << 5) | (mode) ;

        received_frame_status_t status = makeResponseFrame(pTxBuf, level, num_manufacturer_data_fields, &txlen, manufacturer_data);

        if(RECEIVED_FRAME_STATUS_FAIL == status)
          {
            DPRINTF("THERMOSTAT_MODE_GET_V3 ERROR \n");
            return status;
          }

        if (!zaf_transport_tx((uint8_t*)pTxBuf,
                              txlen,
                              NULL, // No callback for response
                              &tx_options))
        {
            DPRINTF("ThermostatMode GET: zaf_transport_tx() failed\n");
        }

        return RECEIVED_FRAME_STATUS_SUCCESS;
      }
      return RECEIVED_FRAME_STATUS_FAIL;
      break;

    case THERMOSTAT_MODE_SUPPORTED_GET:
        if(false == Check_not_legal_response_job(rxOpt))
        {
          ZAF_TRANSPORT_TX_BUFFER  TxBuf;
          ZW_APPLICATION_TX_BUFFER *pTxBuf = &(TxBuf.appTxBuf);
          memset((uint8_t*)pTxBuf, 0, sizeof(ZW_APPLICATION_TX_BUFFER) );

          // new type for Trident SDK
          zaf_tx_options_t tx_options = {0};
          zaf_transport_rx_to_tx_options(rxOpt, &tx_options);

          // TRANSMIT_OPTIONS_TYPE_SINGLE_EX *pTxOptionsEx; -- delete after testing
          // RxToTxOptions(rxOpt, &pTxOptionsEx); -- delete after testing

          uint8_t masks[MAX_THERMOSTATMODE_MASK_NUM];                    /* bit masks for supported modes */
          uint8_t nmask;                                                /* number masks used */

          appGetThermostatModeMask(&masks[0], &nmask);

          switch (nmask) {
          case 1:
            pTxBuf->ZW_ThermostatModeSupportedReport1byteFrame.cmdClass = COMMAND_CLASS_THERMOSTAT_MODE;
            pTxBuf->ZW_ThermostatModeSupportedReport1byteFrame.cmd = THERMOSTAT_MODE_SUPPORTED_REPORT_V3;
            pTxBuf->ZW_ThermostatModeSupportedReport1byteFrame.bitMask1 = masks[0];
            txlen = sizeof(ZW_THERMOSTAT_MODE_SUPPORTED_REPORT_1BYTE_FRAME);
            break;

          case 2:
            pTxBuf->ZW_ThermostatModeSupportedReport2byteFrame.cmdClass = COMMAND_CLASS_THERMOSTAT_MODE;
            pTxBuf->ZW_ThermostatModeSupportedReport2byteFrame.cmd = THERMOSTAT_MODE_SUPPORTED_REPORT_V3;
            pTxBuf->ZW_ThermostatModeSupportedReport2byteFrame.bitMask1 = masks[0];
            pTxBuf->ZW_ThermostatModeSupportedReport2byteFrame.bitMask2 = masks[1];
            txlen = sizeof(ZW_THERMOSTAT_MODE_SUPPORTED_REPORT_2BYTE_FRAME);
            break;

          case 3:
            pTxBuf->ZW_ThermostatModeSupportedReport3byteFrame.cmdClass = COMMAND_CLASS_THERMOSTAT_MODE;
            pTxBuf->ZW_ThermostatModeSupportedReport3byteFrame.cmd = THERMOSTAT_MODE_SUPPORTED_REPORT_V3;
            pTxBuf->ZW_ThermostatModeSupportedReport3byteFrame.bitMask1 = masks[0];
            pTxBuf->ZW_ThermostatModeSupportedReport3byteFrame.bitMask2 = masks[1];
            pTxBuf->ZW_ThermostatModeSupportedReport3byteFrame.bitMask3 = masks[2];
            txlen = sizeof(ZW_THERMOSTAT_MODE_SUPPORTED_REPORT_3BYTE_FRAME);
            break;

          case 4:
            pTxBuf->ZW_ThermostatModeSupportedReport4byteFrame.cmdClass = COMMAND_CLASS_THERMOSTAT_MODE;
            pTxBuf->ZW_ThermostatModeSupportedReport4byteFrame.cmd = THERMOSTAT_MODE_SUPPORTED_REPORT_V3;
            pTxBuf->ZW_ThermostatModeSupportedReport4byteFrame.bitMask1 = masks[0];
            pTxBuf->ZW_ThermostatModeSupportedReport4byteFrame.bitMask2 = masks[1];
            pTxBuf->ZW_ThermostatModeSupportedReport4byteFrame.bitMask3 = masks[2];
            pTxBuf->ZW_ThermostatModeSupportedReport4byteFrame.bitMask4 = masks[3];
            txlen = sizeof(ZW_THERMOSTAT_MODE_SUPPORTED_REPORT_4BYTE_FRAME);
            break;
          default:
            DPRINTF("sensor mask needs %d bytes but ZWave API only allows up to 4\n",
                    nmask);
            return RECEIVED_FRAME_STATUS_FAIL;
          }

        if(!zaf_transport_tx((uint8_t*)pTxBuf,
                             txlen,
                             NULL, // No callback for response
                             &tx_options))
        {
            DPRINTF("ThermostatMode SUPPORTED_GET: zaf_transport_tx() failed\n");
          /*Job failed */
        }
        
        return RECEIVED_FRAME_STATUS_SUCCESS;
      }
      return RECEIVED_FRAME_STATUS_FAIL;
      break;

    case THERMOSTAT_MODE_SET:
      if (3 > cmdLength)
      {
        return RECEIVED_FRAME_STATUS_FAIL;
      }

      uint8_t mode = 0;
      uint8_t num_manufacturer_data_fields = 0;

      extractThermostatModeFrameData(pCmd->ZW_ThermostatModeSetFrame.level, &mode, &num_manufacturer_data_fields);

      uint8_t manufacturer_data[MAX_THERMOSTATMODE_MANUFACTURER_NUM] = {0};

      switch(num_manufacturer_data_fields)
      {
        case 0:
          break;
        case 1:
          manufacturer_data[0] = pCmd->ZW_ThermostatModeSet1byteV3Frame.manufacturerData1;
          break;
        case 2:
          manufacturer_data[0] = pCmd->ZW_ThermostatModeSet2byteV3Frame.manufacturerData1;
          manufacturer_data[1] = pCmd->ZW_ThermostatModeSet2byteV3Frame.manufacturerData2;
          break;
        case 3:
          manufacturer_data[0] = pCmd->ZW_ThermostatModeSet3byteV3Frame.manufacturerData1;
          manufacturer_data[1] = pCmd->ZW_ThermostatModeSet3byteV3Frame.manufacturerData2;
          manufacturer_data[2] = pCmd->ZW_ThermostatModeSet3byteV3Frame.manufacturerData3;
          break;
        case 4:
          manufacturer_data[0] = pCmd->ZW_ThermostatModeSet4byteV3Frame.manufacturerData1;
          manufacturer_data[1] = pCmd->ZW_ThermostatModeSet4byteV3Frame.manufacturerData2;
          manufacturer_data[2] = pCmd->ZW_ThermostatModeSet4byteV3Frame.manufacturerData3;
          manufacturer_data[3] = pCmd->ZW_ThermostatModeSet4byteV3Frame.manufacturerData4;
          break;
        default:
          DPRINTF("  THERMOSTAT_MODE_SET not legal command, received over 4 manufacturer data!\n");
          return RECEIVED_FRAME_STATUS_FAIL;
      }


      e_cmd_handler_return_code_t return_code = CommandClassThermostatModeSupportSet(
          mode,
          num_manufacturer_data_fields,
          manufacturer_data,
          rxOpt->destNode.endpoint);

      /* If handler has finished, call TSE */
      if (E_CMD_HANDLER_RETURN_CODE_FAIL == return_code || E_CMD_HANDLER_RETURN_CODE_HANDLED == return_code)
      {
        // Build up new CC data structure
        void* pThermostatModeData = CC_ThermostatMode_prepare_zaf_tse_data(rxOpt);
        if (false == ZAF_TSE_Trigger((void *)CC_ThermostatMode_report_stx, pThermostatModeData, true))
        {
          DPRINTF("%s(): ZAF_TSE_Trigger failed\n", __func__);
        }
      }

      // if command handler fail, return fail exit status
      if (E_CMD_HANDLER_RETURN_CODE_FAIL == return_code)
      {
        return RECEIVED_FRAME_STATUS_FAIL;
      }

      return RECEIVED_FRAME_STATUS_SUCCESS;
      break;

  }
  return RECEIVED_FRAME_STATUS_NO_SUPPORT;
}

REGISTER_CC(COMMAND_CLASS_THERMOSTAT_MODE, THERMOSTAT_MODE_VERSION_V3, handleCommandClassThermostatMode);