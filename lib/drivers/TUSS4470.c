#include "TUSS4470.h"
#include "pico/stdlib.h" 
#include "hardware/gpio.h"
#include "pulse_gen.h"
#include <stdio.h>
uint8_t SPI_oddParity(uint8_t hNibble, uint8_t lNibble)
{
	uint16_t SPIframe = (hNibble << 8) | lNibble;
	uint8_t ones = 0;
	for(int i = 0; i < 16; i++)
	{
		if((SPIframe >> i) & 1)
		{
			ones++;
		}
	}
	return (ones + 1) % 2;
}

void TUSS4470_write(TUSS4470_config *cfg, uint8_t addr, uint8_t register_data, uint8_t *tx_buff)
{
	tx_buff[0] = (addr & 0x3f) << 1;
	tx_buff[1] = register_data;
	tx_buff[0] |= SPI_oddParity(tx_buff[0], tx_buff[1]); 
	
	spi_hal_write(cfg->TUSS4470_spi_config, tx_buff, 2);
}

void TUSS4470_read(TUSS4470_config *cfg, uint8_t addr, uint8_t *rx_buff)
{
	uint8_t tx_buff[2];
	tx_buff[0] = ((addr & 0x3f) << 1) + 0x80;
	tx_buff[1] = 0x00;
	tx_buff[0] |= SPI_oddParity(tx_buff[0], tx_buff[1]);

	spi_hal_read(cfg->TUSS4470_spi_config, tx_buff, rx_buff, 2);
}

void TUSS4470_init(TUSS4470_config *cfg, uint8_t *tx_buff)
{
	pulse_gen_program_init(cfg->pg_cfg);

	TUSS4470_write(cfg, BPF_CONFIG_1_addr, cfg->BPF_CONFIG_1, tx_buff);
	TUSS4470_write(cfg, BPF_CONFIG_2_addr, cfg->BPF_CONFIG_2, tx_buff);
	TUSS4470_write(cfg, DEV_CTRL_1_addr, cfg->DEV_CTRL_1, tx_buff);
	TUSS4470_write(cfg, DEV_CTRL_2_addr, cfg->DEV_CTRL_2, tx_buff);
	TUSS4470_write(cfg, DEV_CTRL_3_addr, cfg->DEV_CTRL_3, tx_buff);
	TUSS4470_write(cfg, VDRV_CTRL_addr, cfg->VDRV_CTRL, tx_buff);
	TUSS4470_write(cfg, ECHO_INT_CONFIG_addr, cfg->ECHO_INT_CONFIG, tx_buff);
	TUSS4470_write(cfg, ZC_CONFIG_addr, cfg->ZC_CONFIG, tx_buff);
	TUSS4470_write(cfg, BURST_PULSE_addr, cfg->BURST_PULSE, tx_buff);
	TUSS4470_write(cfg, TOF_CONFIG_addr, cfg->TOF_CONFIG, tx_buff);
}

void TUSS4470_trigger(TUSS4470_config *cfg, uint8_t *tx_buff)
{
	TUSS4470_write(cfg, 0x1B, 0x01, tx_buff); 
    pulse_gen_start(cfg->pg_cfg);
    sleep_us(100);
    TUSS4470_write(cfg, 0x1B, 0x00, tx_buff); 
}

TUSS4470_Diag_t TUSS4470_GetDiagnostics(TUSS4470_config *cfg) 
{
	uint8_t buff[2];
    TUSS4470_Diag_t diag = {0};
	TUSS4470_read(cfg, 0x1D, buff);
    diag.device_id = buff[1];
	TUSS4470_read(cfg, 0x1E, buff);
    diag.rev_id    = buff[1];
    if(diag.device_id == 0xB9) 
	{
        diag.communication_ok = true;
    } 
	else 
	{
        diag.communication_ok = false;
        return diag; 
    }
	TUSS4470_read(cfg, 0x1C, buff);
    diag.fault_status = buff[1];

    diag.vdrv_ready    = (diag.fault_status & (1 << 3)) ? true : false; 
    diag.pulse_num_flt = (diag.fault_status & (1 << 2)) ? true : false; 
    diag.drv_pulse_flt = (diag.fault_status & (1 << 1)) ? true : false; 
    diag.ee_crc_flt    = (diag.fault_status & (1 << 0)) ? true : false; 

    return diag;
}