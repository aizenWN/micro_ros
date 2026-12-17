#ifndef ENCODER_H
#define ENCODER_H

#include "driver/pulse_cnt.h"
#include "driver/gpio.h"


class Encoder {
	public:
		Encoder(gpio_num_t pinA, gpio_num_t pinB);
		void begin();
		int leer();
	private:
		//handle del encoder
		pcnt_unit_handle_t encH;
		gpio_num_t pinA;
		gpio_num_t pinB;
};

#endif