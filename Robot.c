#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>

#define servo1_ID 1
#define servo2_ID 2
#define servo3_ID 3

#define SERVO_T1_MIN 250  
#define SERVO_T1_MAX 500  
#define SERVO_T2_MIN 16   
#define SERVO_T2_MAX 31   

#define electroiman PD3

void init_hardware(void);
void servo_write(uint8_t servo_id, uint8_t position);
void electroiman_pwm(uint8_t duty_cycle);

int main(void){
	
	init_hardware();
	
    const uint8_t posc1s1 = 0,   posc1s2 = 2,   posc1s3 = 0;
    const uint8_t posc2s1 = 0,   posc2s2 = 90,  posc2s3 = 0;
    const uint8_t posc3s1 = 90,  posc3s2 = 90,  posc3s3 = 0;
    const uint8_t posc4s1 = 90,  posc4s2 = 40,  posc4s3 = 0;
    const uint8_t posc5s1 = 30,  posc5s2 = 90,  posc5s3 = 0;
    const uint8_t posc6s1 = 180, posc6s2 = 0,   posc6s3 = 0;
	
	while(1){
		electroiman_pwm(255);
		_delay_ms(5000);
		servo_write(servo1_ID,posc1s1);
		servo_write(servo2_ID,posc1s2);
		servo_write(servo3_ID,posc1s3);
		_delay_ms(5000);
		
		//Primera_posicion
		servo_write(servo1_ID,posc2s1);
		servo_write(servo2_ID,posc2s2);
		servo_write(servo3_ID,posc2s3);
		_delay_ms(10000);
		
		//Segunda_posicion
		servo_write(servo1_ID,posc3s1);
		servo_write(servo2_ID,posc3s2);
		servo_write(servo3_ID,posc3s3);
		_delay_ms(5000);
		
		//Tercera_posicion
		servo_write(servo1_ID,posc4s1);
		servo_write(servo2_ID,posc4s2);
		servo_write(servo3_ID,posc4s3);
		_delay_ms(5000);
		electroiman_pwm(68);
		_delay_ms(5000);
		electroiman_pwm(255);
		
		servo_write(servo1_ID,posc6s1);
		servo_write(servo2_ID,posc6s2);
		servo_write(servo3_ID,posc6s3);
		_delay_ms(5000);
		electroiman_pwm(0);
		_delay_ms(5000);
		
		servo_write(servo1_ID,posc5s1);
		servo_write(servo2_ID,posc5s2);
		servo_write(servo3_ID,posc5s3);
		_delay_ms(3000);
		
	}
	
	return 0;
}

void servo_write(uint8_t servo_id, uint8_t position) {
	uint16_t ocr_value;

	switch (servo_id) {
		case servo1_ID:
		ocr_value = (uint16_t)(((long)(SERVO_T1_MAX - SERVO_T1_MIN) * position) / 180) + SERVO_T1_MIN;
		OCR1A = ocr_value;
		break;

		case servo2_ID:
		ocr_value = (uint16_t)(((long)(SERVO_T1_MAX - SERVO_T1_MIN) * position) / 180) + SERVO_T1_MIN;
		OCR1B = ocr_value;
		break;

		case servo3_ID:
		ocr_value = (uint8_t)(((long)(SERVO_T2_MAX - SERVO_T2_MIN) * position) / 180) + SERVO_T2_MIN;
		OCR2A = ocr_value;
		break;
	}
}

void electroiman_pwm(uint8_t duty_cycle) {
	OCR0A = duty_cycle;
}

void init_hardware(void) {
	DDRD |= (1 << DDD6);

	TCCR0A |= (1 << WGM01) | (1 << WGM00);

	TCCR0A |= (1 << COM0A1);
	
	TCCR0B |= (1 << CS01) | (1 << CS00);

	OCR0A = 0;

	DDRB |= (1 << DDB1) | (1 << DDB2);
	TCCR1A |= (1 << WGM11) | (1 << COM1A1) | (1 << COM1B1);
	TCCR1B |= (1 << WGM13) | (1 << WGM12) | (1 << CS11) | (1 << CS10);
	ICR1 = 4999;

	DDRB |= (1 << DDB3);
	TCCR2A |= (1 << WGM21) | (1 << WGM20) | (1 << COM2A1);
	TCCR2B |= (1 << CS22) | (1 << CS21) | (1 << CS20);

	servo_write(servo1_ID, 0);
	servo_write(servo2_ID, 0);
	servo_write(servo3_ID, 0);
}
