#include "gd32f4xx.h"
#include "systick.h"
#include <stdio.h>

/* 根据你 GD32F427 板子的实际 LED 引脚修改 */
#define LED_RCU      RCU_GPIOA
#define LED_PORT     GPIOA
#define LED_PIN      GPIO_PIN_8

/**
 * @brief 自定义 GPIO 初始化（替代 gd_eval_led_init）
 */
static void board_led_init(void)
{
    /* 1. 使能 GPIO 时钟 */
    rcu_periph_clock_enable(LED_RCU);

    /* 2. 配置 GPIO 为推挽输出模式 */
    gpio_mode_set(LED_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_PIN);
    gpio_output_options_set(LED_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, LED_PIN);

    /* 3. 默认拉高/拉低（根据硬件有效电平设置） */
    gpio_bit_reset(LED_PORT, LED_PIN);
}

int main(void)
{
    /* 滴答定时器初始化 */
    systick_config();
    
    /* 板载 LED 初始化 */
    board_led_init();

    while (1) {
        /* 翻转 LED 引脚电平 */
        gpio_bit_toggle(LED_PORT, LED_PIN);
        
        /* 延时 500ms */
        delay_1ms(500);
    }
}