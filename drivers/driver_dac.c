#include "driver_dac.h"
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/timer.h>
#include <libopencm3/stm32/dac.h>
#include <libopencm3/stm32/dma.h>
#include <libopencm3/cm3/nvic.h>

// Prioridade 1 é muito agressiva e pode quebrar o RTOS. 
// Usamos 6 para ser seguro (maior prioridade que tasks, menor que kernel critical).
#define DMA_IRQ_PRIORITY 6

void dac_timer_hw_init(uint32_t sample_rate_hz)
{
    rcc_periph_clock_enable(RCC_TIM6);

    // Clock 84MHz / Sample Rate
    uint32_t period = (84000000 / sample_rate_hz) - 1;

    timer_set_prescaler(TIM6, 0); 
    timer_set_period(TIM6, period); 
    timer_continuous_mode(TIM6); 
    timer_set_master_mode(TIM6, TIM_CR2_MMS_UPDATE); 
    timer_enable_counter(TIM6);
}

static void dac_hw_init(void)
{
    rcc_periph_clock_enable(RCC_DAC);
    rcc_periph_clock_enable(RCC_GPIOA);
    gpio_mode_setup(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO4);

    dac_set_trigger_source(DAC1, DAC_CR_TSEL1_T6);
    dac_trigger_enable(DAC1, DAC_CHANNEL1);
    dac_dma_enable(DAC1, DAC_CHANNEL1);
    dac_enable(DAC1, DAC_CHANNEL1);
}

static void dma_hw_init(void)
{
    rcc_periph_clock_enable(RCC_DMA1);
    dma_stream_reset(DMA1, DMA_STREAM5);

    dma_set_priority(DMA1, DMA_STREAM5, DMA_SxCR_PL_VERY_HIGH);
    
    // 16-bit data size (Half-Word) para Memória e Periférico
    dma_set_memory_size(DMA1, DMA_STREAM5, DMA_SxCR_MSIZE_16BIT);
    dma_set_peripheral_size(DMA1, DMA_STREAM5, DMA_SxCR_PSIZE_16BIT);
    
    dma_enable_memory_increment_mode(DMA1, DMA_STREAM5);
    dma_disable_peripheral_increment_mode(DMA1, DMA_STREAM5);
    dma_set_transfer_mode(DMA1, DMA_STREAM5, DMA_SxCR_DIR_MEM_TO_PERIPHERAL);
    dma_set_peripheral_address(DMA1, DMA_STREAM5, (uint32_t)&DAC_DHR12R1(DAC1));
    dma_channel_select(DMA1, DMA_STREAM5, DMA_SxCR_CHSEL_7);

    dma_enable_circular_mode(DMA1, DMA_STREAM5);

    dma_enable_half_transfer_interrupt(DMA1, DMA_STREAM5);
    dma_enable_transfer_complete_interrupt(DMA1, DMA_STREAM5);

    nvic_set_priority(NVIC_DMA1_STREAM5_IRQ, DMA_IRQ_PRIORITY);
    nvic_enable_irq(NVIC_DMA1_STREAM5_IRQ);
}

void driver_dac_pipeline_init(uint32_t sample_rate_hz)
{
    dac_timer_hw_init(sample_rate_hz);
    dac_hw_init();
    dma_hw_init();
}

void driver_dac_pipeline_start(void* memory_address, uint32_t size)
{
    // assegura que o stream está desligado antes de reconfigurar
    dma_disable_stream(DMA1, DMA_STREAM5);

    // limpa flags pendentes (HT/TC/FE/TE/...)
    dma_clear_interrupt_flags(DMA1, DMA_STREAM5, DMA_TCIF | DMA_HTIF | DMA_TEIF | DMA_DMEIF);

    // configura endereço e tamanho
    dma_set_memory_address(DMA1, DMA_STREAM5, (uint32_t)memory_address);
    dma_set_number_of_data(DMA1, DMA_STREAM5, size);

    // habilita Stream e Timer
    dma_enable_stream(DMA1, DMA_STREAM5);
    timer_enable_counter(TIM6);
}


