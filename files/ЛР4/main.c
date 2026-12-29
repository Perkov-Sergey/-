#include "hardw.h"
#include "LCD\text.h"


int main(void)
{
	hardw_init();
	
	LCD_CLS();
	LCD_PUTS(0, LineMessage1, "    Port        ");
	for (int i = LED1_PIN; i <= LED8_PIN; i<<=1) {
		LED_PORT->SETTX = i;
		PAUSE_SYSTICK(F_CLK/20);
	}
	for (int i = LED1_PIN; i <= LED8_PIN; i<<=1) {
		LED_PORT->CLRTX = i;
		PAUSE_SYSTICK(F_CLK/20);
	}

//while (1) {
//	Byte2Leds(185);
//	delay_ms(1000);
//}

	while (1) { 
		if ((PORT_ReadInputDataBit(KEYS_PORT, KEY1_PIN)) == RESET)
			LED_PORT->SETTX = LED1_PIN;
		else
			LED_PORT->CLRTX = LED1_PIN;
		
		if ((PORT_ReadInputDataBit(KEYS_PORT, KEY2_PIN)) == RESET)
			LED_PORT->SETTX = LED2_PIN;
		else
			LED_PORT->CLRTX = LED2_PIN;
		
		if ((PORT_ReadInputDataBit(KEYS_PORT, KEY3_PIN)) == RESET)
			LED_PORT->SETTX = LED3_PIN;
		else
			LED_PORT->CLRTX = LED3_PIN;
		
		if ((PORT_ReadInputDataBit(KEYS_PORT, KEY4_PIN)) == RESET)
			LED_PORT->SETTX = LED4_PIN;
		else
			LED_PORT->CLRTX = LED4_PIN;
			
		
		if ((PORT_ReadInputDataBit(KEYS_PORT, SEL_PIN)) == RESET) {
			LED_PORT->SETTX = LED1_PIN;
			char data[5] = {1,2,3,4,5};
			uart_senddata(data, 5);
		}
	  else
			LED_PORT->CLRTX = LED1_PIN;
		
		if (uart_rvcount()) {
			char data = uart_read();
			uart_senddata(&data, 1);
		}
		
		if ((PORT_ReadInputDataBit(KEYS_PORT, RIGHT_PIN)) == RESET) {
			LED_PORT->SETTX = LED5_PIN;
			ADC1_Start();
			while (!ADC1_GetFlagStatus(ADCx_FLAG_END_OF_CONVERSION))
				;
			LED_PORT->CLRTX = LED5_PIN;
			uint32_t r = ADC1_GetResult();
			uart_senddata((char*)&r, 2);
			
			PAUSE_SYSTICK(F_CLK/10);
		}
	}
}

void TIMER1_IRQHandler(void)
{
	static uint8_t state = 1; 
	static uint32_t vdac = 0; 

	MDR_TIMER1->STATUS = ~0xFFFF;
	
	state = 1-state;
//	if (state)  
//		LED_PORT->SETTX = LED5_PIN;
//	else
//		LED_PORT->CLRTX = LED5_PIN;
	
	DAC2_SetData(vdac & 0xFFF); 
	vdac++;
}
