#include "hardw.h"
#include "LCD\text.h"

#define LAB3_MODE 3    // 1 - бегущий нуль, 2 - бегущая единица, 3 - счётчик

void Byte2Leds(uint8_t state);

uint8_t OutputByte = 0;

int main(void)
{
	TIMER_CntInitTypeDef tmrs;
	hardw_init();
	TIMER_Cmd(MDR_TIMER1, DISABLE);
	
	LCD_CLS();
	LCD_PUTS(0, LineMessage1, (uint8_t*)"        Timer");
	for (int i = LED1_PIN; i <= LED8_PIN; i<<=1) {
		LED_PORT->SETTX = i;
		PAUSE_SYSTICK(F_CLK/20);
	}
	for (int i = LED1_PIN; i <= LED8_PIN; i<<=1) {
		LED_PORT->CLRTX = i;
		PAUSE_SYSTICK(F_CLK/20);
	}


	// 125 мс при частоте 80 МГц
	TIMER_CntStructInit(&tmrs);
	tmrs.TIMER_Prescaler = 10000-1;
	tmrs.TIMER_Period = 1000-1;
	TIMER_CntInit(MDR_TIMER1, &tmrs);
	MDR_TIMER1->STATUS = ~0xFFFF;

	if (LAB3_MODE == 1) Byte2Leds(0x7F);
	if (LAB3_MODE == 2) Byte2Leds(0x80);
	if (LAB3_MODE == 3) Byte2Leds(OutputByte);

	TIMER_Cmd(MDR_TIMER1, ENABLE);

	while (1) {

	}
}

void Byte2Leds(uint8_t state)
{
	for (int i = 0; i < 8; ++i) {
		if ( state & 0x80 ) 
			LED_PORT->SETTX = LED1_PIN << i;
		else
			LED_PORT->CLRTX = LED1_PIN << i;
		state <<= 1;
	} 
}

void TIMER1_IRQHandler(void)
{
	static uint8_t state = 0x80;
	static uint8_t ticks = 0;

	MDR_TIMER1->STATUS = ~0xFFFF;

	if (LAB3_MODE == 1) {
		// бегущий нуль
		state = (state >> 1) | (state << 7);
		Byte2Leds(~state);
	}
	if (LAB3_MODE == 2) {
		// бегущая единица
		state = (state >> 1) | (state << 7);
		Byte2Leds(state);
	}
	if (LAB3_MODE == 3) {
		// число меняется раз в секунду
		ticks++;
		if (ticks >= 8) {
			ticks = 0;
			OutputByte++;
			Byte2Leds(OutputByte);
		}
	}
}
