#include "analog.h"
#include "generated/hal/mx_adc1.h"
#include "stm32c5xx_hal_adc.h"

#define ADC_MASK 0x0FFFU //lowest 12 bits since adc is 12bit
#define FILTER_SHIFT 4U //
#define FRAC_BITS 8U

static volatile uint8_t first_scan_done = 0;
static volatile uint32_t adc_buffer[AN_COUNT]; //DMA (direct memory access) destination buffer holds result of every scan without involvement of cpu, static - so functions share it, volatile - so its always declared
static uint32_t filtered[AN_COUNT] = {0}; //after filtration

void Analog_DMA_Complete(void){

    first_scan_done = 1;

}

int Analog_Init(void){ //adc works in loop with no ingerention from cpu after this function

    hal_adc_handle_t *gnp_handle = mx_adc1_init(); //initialize adc1
    if (gnp_handle == NULL){ 
        return -1; 
    } //if error in initialization

    if (HAL_ADC_Calibrate(gnp_handle) != HAL_OK){
        return -2;
    } //calibration
    
    if (HAL_ADC_REG_StartConv_DMA(gnp_handle, (void *)adc_buffer, sizeof(adc_buffer)) != HAL_OK) {
        return -3;
    } //adc scans into dma, no cpu involvement
    
    uint32_t t0 = HAL_GetTick();
    while (!first_scan_done) {
        if (HAL_GetTick() - t0 > 10U) {
            return -4;
        }
    } //if first scan not finished

    for (int i = 0; i < AN_COUNT; i++) {
        filtered[i] = (adc_buffer[i] & ADC_MASK) << FRAC_BITS;
    } //filter 

    return 0; //success
}

void Analog_Read_All(uint16_t out[AN_COUNT]){ //this function takes out data from dma for the cpu to use

    for (int i = 0; i < AN_COUNT; i++) {
        uint32_t sample = (adc_buffer[i] & ADC_MASK) << FRAC_BITS;

        int32_t diff = (int32_t)sample - (int32_t)filtered[i];
        filtered[i] = (uint32_t)((int32_t)filtered[i] + (diff >> FILTER_SHIFT));

        out[i] = (uint16_t)((filtered[i] + (1U << (FRAC_BITS - 1))) >> FRAC_BITS);
    }
}
