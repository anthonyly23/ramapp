/********************************************************************************
 * File Name        : main.c
 *
 * Description      : This source file contains the main routine for secure
 *                    application in the CM33 CPU
 *
 * Related Document : See README.md
 *
 *********************************************************************************
# $ Copyright 2026-YEAR Cypress Semiconductor Apache2 $

 *******************************************************************************/

/********************************************************************************
 * Header Files
 *******************************************************************************/

#include "cy_dfu.h"
#include "cy_dfu_logging.h"
#include "cybsp.h"
#include "cy_pdl.h"
#include "retarget_io_init.h"
#include "mtb_serial_memory.h"
#include "mtb_hal_spi.h"
#include "cy_scb_spi.h"
#include "transport_spi.h"

/********************************************************************************
 * Macros
 *******************************************************************************/

/* LED Toggle Interval  */
#define LED_TOGGLE_INTERVAL_MS (500u)

/* Timeout for Cy_DFU_Continue(), in milliseconds */
#define DFU_SESSION_TIMEOUT_MS (20u)
/* DFU idle timeout: 300 seconds */
#define DFU_IDLE_TIMEOUT_MS (300000u)
/* DFU command timeout: 5 seconds */
#define DFU_COMMAND_TIMEOUT_MS (5000u)

/********************************************************************************
 * Global Variables
 *******************************************************************************/
/* For the Serial Memory usage */
static mtb_serial_memory_t smif0_obj;
static cy_stc_smif_mem_context_t smif0_mem_cxt;
static cy_stc_smif_mem_info_t smif0_mem_info;

/*DFU transport*/
static cy_en_dfu_transport_t dfu_transport = CY_DFU_SPI;

/* SPI transport HAL object  */
static mtb_hal_spi_t            dfuSpiHalObj;
static cy_stc_scb_spi_context_t dfuSpiContext;

/********************************************************************************
 * Function Prototypes
 *******************************************************************************/
static char *dfu_status_in_str(cy_en_dfu_status_t dfu_status);



static void dfu_transport_init(cy_en_dfu_transport_t transport);

void dfu_spi_transport_init();
void dfuSpiIsr(void);
void dfuSpiTransportCallback(cy_en_dfu_transport_spi_action_t action);

/*******************************************************************************
 * Function Name: main
 ********************************************************************************
 * Summary:
 * This is the main function of the CM33 secure application.
 *
 * It initializes the device and board peripherals. It also initializes the
 * retarget-io middleware to be used with the debug UART port using which messages
 * are printed. The LED pin is initialized with default configurations. It does
 * necessary initializations and demonstrates External flash and RRAM access test, 
 * then the programs enters an infinite while loop which toggles the LED1 with a
 * frequency of 1 Hz.
 *
 * Parameters:
 *  none
 *
 * Return:
 *  int
 *
 *******************************************************************************/
int main(void)
{
    cy_rslt_t result;
    uint32_t count = 0;
    cy_en_smif_status_t status;
    cy_en_dfu_status_t dfu_status = CY_DFU_ERROR_UNKNOWN;
    uint32_t dfu_state = CY_DFU_STATE_NONE;

    /* Buffer to store DFU commands. */
    CY_ALIGN(4)
    static uint8_t dfu_buffer[CY_DFU_SIZEOF_DATA_BUFFER];
    /* Buffer for DFU data packets for transport API. */
    CY_ALIGN(4)
    static uint8_t dfu_packet[CY_DFU_SIZEOF_CMD_BUFFER];

    /* DFU params, used to configure DFU. */
    cy_stc_dfu_params_t dfu_params =
    {
        .timeout = DFU_SESSION_TIMEOUT_MS,
        .dataBuffer = &dfu_buffer[0],
        .packetBuffer = &dfu_packet[0],
    };

    /* Set up internal routing, pins, and clock-to-peripheral connections */
    result = cybsp_init();

     /* Clear IRQ state*/
     NVIC_ClearTargetState(DFU_SPI_IRQ);
    
    /* Board initialization failed. Stop program execution */
    if (CY_RSLT_SUCCESS != result)
    {
        handle_app_error();
    }

    /* Enable global interrupts */
    __enable_irq();

    /* Initialize retarget-io middleware */
    init_retarget_io();

    /* \x1b[2J\x1b[;H - ANSI ESC sequence for clear screen. */
    printf("\x1b[2J\x1b[;H");

    printf("****************** CM33 RAM Application Example ****************** \r\n\n");

    printf("For more projects, visit our code examples repositories:\r\n\n");

    printf("https://github.com/Infineon/Code-Examples-for-ModusToolbox-Software\r\n\n");
 
    Cy_System_EnablePD1();

    Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_SMIF0_PERI_NR, CY_MMIO_SMIF0_GROUP_NR,
                                 CY_MMIO_SMIF0_SLAVE_NR, CY_MMIO_SMIF0_CLK_HF_NR);


    status = Cy_SMIF_MemNumInit(CYBSP_SMIF_CORE_0_XSPI_FLASH_hal_config.base,
                                         &smif0BlockConfig, &smif0_mem_cxt);

    if (CY_SMIF_SUCCESS!=status)
    {
        handle_app_error();
    }

    Cy_SMIF_Enable(CYBSP_SMIF_CORE_0_XSPI_FLASH_hal_config.base, &smif0_mem_cxt.smif_context);


    /* Initialize serial memory middleware */
    result = mtb_serial_memory_setup(&smif0_obj, MTB_SERIAL_MEMORY_CHIP_SELECT_1,
                                     CYBSP_SMIF_CORE_0_XSPI_FLASH_hal_config.base,
                                     CYBSP_SMIF_CORE_0_XSPI_FLASH_hal_config.clock,
                                     &smif0_mem_cxt, &smif0_mem_info, &smif0BlockConfig);
    if (result != CY_RSLT_SUCCESS)
    {
        printf("Serial memory setup failed\r\n");
        handle_app_error();
    }

    printf("\n\n************ Start DFU Transport  ************\r\n\n");
    
    /* Add External memory to DFU middleware */
    Cy_DFU_AddExtMemory(&smif0_obj);

    /* Initialize DFU Structure. */
    dfu_status = Cy_DFU_Init(&dfu_state, &dfu_params);
    if (CY_DFU_SUCCESS != dfu_status)
    {
        printf("DFU initialization failed \r\n");
        CY_ASSERT(0);
    }


    /* Initialize DFU communication. */
    dfu_transport_init(dfu_transport);
    
    /* Start DFU communication. */
    Cy_DFU_TransportStart(dfu_transport);

    for (;;)
    {
        dfu_status = Cy_DFU_Continue(&dfu_state, &dfu_params);
        count++;
        if (CY_DFU_STATE_FINISHED == dfu_state)
        {
            printf("\r\n DFU_STATE_FINISHED - %s \r\n Launching Bootloader\r", dfu_status_in_str(dfu_status));
            Cy_SysLib_Delay(1000);

            /* All went well, Restarting the device to complete the upgrade */
            NVIC_SystemReset();
        }
        else if (CY_DFU_STATE_FAILED == dfu_state)
        {
            printf("\r DFU_STATE_FAILED - %s \r", dfu_status_in_str(dfu_status));

            /* An error occurred. Handle it here.
             * This code just restarts the DFU */
            count = 0u;
            Cy_DFU_Init(&dfu_state, &dfu_params);
        }
        else if (dfu_state == CY_DFU_STATE_UPDATING)
        {
            if (dfu_status == CY_DFU_SUCCESS)
            {
                count = 0u;
            }
            else if (dfu_status == CY_DFU_ERROR_TIMEOUT)
            {
                if (count >= (DFU_COMMAND_TIMEOUT_MS / DFU_SESSION_TIMEOUT_MS))
                {
                    /* No command has been received since last 5 seconds. Restart DFU */
                    count = 0u;
                    Cy_DFU_Init(&dfu_state, &dfu_params);
                }
            }
            else
            {
                /* Delay because Transport still may be sending error response to a host. */
                Cy_SysLib_Delay(DFU_SESSION_TIMEOUT_MS);

                /* Restart DFU. */
                count = 0u;
            }
        }
        else
        {
            /* dfu_state == CY_DFU_STATE_NONE */
            if (count >= (DFU_IDLE_TIMEOUT_MS / DFU_SESSION_TIMEOUT_MS))
            {
                /* No DFU request received in 300 seconds, lets start over.
                 * Final application can change it to either assert, reboot,
                 * enter low power mode etc, based on usecase requirements. */
                count = 0;
            }

        }

        /* Blink once per second */
        if ((count % (LED_TOGGLE_INTERVAL_MS / DFU_SESSION_TIMEOUT_MS)) == 0u)
        {
            /* Invert the USER LED state */
            Cy_GPIO_Inv(CYBSP_USER_LED1_PORT, CYBSP_USER_LED1_PIN);
        }

        Cy_SysLib_Delay(1);
    }
}

/*******************************************************************************
 * Function Name: dfu_status_in_str
 ********************************************************************************
 * Summary:
 * This is the function to convert DFU status in elaborative text
 *
 * Parameters:
 *  dfu_status
 *
 * Return:
 *  string pointer
 *
 *******************************************************************************/
static char *dfu_status_in_str(cy_en_dfu_status_t dfu_status)
{
    switch (dfu_status)
    {
        case CY_DFU_SUCCESS:
            return "DFU: success";

        case CY_DFU_ERROR_VERIFY:
            return "DFU:Verification failed";

        case CY_DFU_ERROR_LENGTH:
            return "DFU: The length the packet is outside of the expected range";

        case CY_DFU_ERROR_DATA:
            return "DFU: The data in the received packet is invalid";

        case CY_DFU_ERROR_CMD:
            return "DFU: The command is not recognized";

        case CY_DFU_ERROR_CHECKSUM:
            return "DFU: The checksum does not match the expected value ";

        case CY_DFU_ERROR_ADDRESS:
            return "DFU: The wrong address";

        case CY_DFU_ERROR_TIMEOUT:
            return "DFU: The command timed out";

        case CY_DFU_ERROR_BAD_PARAM:
            return "DFU: One or more of input parameters are invalid";

        case CY_DFU_ERROR_UNKNOWN:
            return "DFU: did not recognize error";

        default:
            return "Not recognized DFU status code";
    }
}



/*******************************************************************************
 * Function Name: dfu_transport_init
 ********************************************************************************
 * Summary:
 *  Configure requested DFU transport to receive data from DFU Host Tool
 *
 * Parameters:
 *  transport   DFU transport to initialize
 *
 * Return:
 *  void
 *
 *******************************************************************************/
static void dfu_transport_init(cy_en_dfu_transport_t transport)
{
    dfu_spi_transport_init();
    printf("DFU Transport : SPI\r\n");

}


/*******************************************************************************
 * Function Name: dfu_spi_transport_init
 ********************************************************************************
 * Summary:
 *  Configure DFU I2C transport to receive data from DFU Host Tool
 *
 * Parameters:
 *  void
 *
 * Return:
 *  void
 *
 *******************************************************************************/
void dfu_spi_transport_init()
{
    cy_en_scb_spi_status_t pdlSpiStatus;
    cy_en_sysint_status_t pdlSysIntStatus;
    cy_rslt_t halStatus;

    pdlSpiStatus = Cy_SCB_SPI_Init(DFU_SPI_HW, &DFU_SPI_config, &dfuSpiContext);
    if (CY_SCB_SPI_SUCCESS != pdlSpiStatus)
    {
        CY_DFU_LOG_ERR("Error during SPI PDL initialization. Status: %X", pdlSpiStatus);
    }
    else
    {
        halStatus = mtb_hal_spi_setup(&dfuSpiHalObj, &DFU_SPI_hal_config, &dfuSpiContext, NULL);
        if (CY_RSLT_SUCCESS != halStatus)
        {
            CY_DFU_LOG_ERR("Error during SPI HAL initialization. Status: %lX", halStatus);
        }
        else
        {
            /* Workaround. See BSP-6784 */
            dfuSpiHalObj.is_target = true;
            cy_stc_sysint_t spiIsrCfg =
            {
                .intrSrc = DFU_SPI_IRQ,
                .intrPriority = 3U
            };

            pdlSysIntStatus = Cy_SysInt_Init(&spiIsrCfg, dfuSpiIsr);
            if (CY_SYSINT_SUCCESS != pdlSysIntStatus)
            {
                CY_DFU_LOG_ERR("Error during SPI Interrupt initialization. Status: %X", pdlSysIntStatus);
            }
            else
            {
                NVIC_EnableIRQ((IRQn_Type)spiIsrCfg.intrSrc);
                CY_DFU_LOG_INF("SPI transport is initialized");
            }
        }
    }

    cy_stc_dfu_transport_spi_cfg_t spiTransportCfg =
    {
        .spi = &dfuSpiHalObj,
        .callback = dfuSpiTransportCallback,
    };

    Cy_DFU_TransportSpiConfig(&spiTransportCfg);
}

/*******************************************************************************
 * Function Name: dfuSpiIsr
 ********************************************************************************
 * Summary:
 *  SPI interrupt callback
 *
 * Parameters:
 *  void
 *
 * Return:
 *  void
 *
 *******************************************************************************/
void dfuSpiIsr(void)
{
    mtb_hal_spi_process_interrupt(&dfuSpiHalObj);
}
/*******************************************************************************
 * Function Name: dfuSpiTransportCallback
 ********************************************************************************
 * Summary:
 *  Callback to enable or disable transport
 *
 * Parameters:
 *  action  Callback trigger
 *
 * Return:
 *  void
 *
 *******************************************************************************/
void dfuSpiTransportCallback(cy_en_dfu_transport_spi_action_t action)
{
    if (action == CY_DFU_TRANSPORT_SPI_INIT)
    {
        Cy_SCB_SPI_Enable(DFU_SPI_HW);
        CY_DFU_LOG_INF("SPI transport is enabled");
    }
    else if (action == CY_DFU_TRANSPORT_SPI_DEINIT)
    {
        Cy_SCB_SPI_Disable(DFU_SPI_HW, &dfuSpiContext);
        CY_DFU_LOG_INF("SPI transport is disabled");
    }
}


/* [] END OF FILE */