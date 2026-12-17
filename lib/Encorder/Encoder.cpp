#include "Encoder.h"

Encoder::Encoder(gpio_num_t pinA, gpio_num_t pinB) {
	this->pinA = pinA;
	this->pinB = pinB;
	encH = NULL;
}

void Encoder::begin() {
	//se crea la configuracion del encoder
	pcnt_unit_config_t encC = {};

	//limite inferior
	encC.low_limit = -32767;
	//limite superior
	encC.high_limit = 32767;
	//grupo
	encC.group_id = 0;
	//reloj
	encC.clk_src = PCNT_CLK_SRC_DEFAULT;
	//prioridad de la interrupcion
	encC.intr_priority = 0;
	//flag de control
	encC.flags.accum_count = 1;

	//se aplica la configuracion al handle
	pcnt_new_unit(&encC, &encH);

	//configuracion de los canales

	//canal a
	pcnt_chan_config_t ca = {};
	//pin flanco A
	ca.edge_gpio_num = pinA;
	//pin nivel B
	ca.level_gpio_num = pinB;

	//handel del canal a
	pcnt_channel_handle_t caH = NULL;

	//creacion del canal a
	pcnt_new_channel(encH, &ca, &caH);


	//canal b
	pcnt_chan_config_t cb = {};
	//pin flanco B
	cb.edge_gpio_num = pinB;
	//pin nivel A
	cb.level_gpio_num = pinA;

	//handel del canal b
	pcnt_channel_handle_t cbH = NULL;

	//creacion del canal b
	pcnt_new_channel(encH, &cb, &cbH);

	//accion de flanco A
	esp_err_t err = pcnt_channel_set_edge_action(caH, PCNT_CHANNEL_EDGE_ACTION_DECREASE, PCNT_CHANNEL_EDGE_ACTION_INCREASE);

	//validacion de error
	if (err != ESP_OK) {

	}

	//accion de flanco B
	err = pcnt_channel_set_edge_action(cbH, PCNT_CHANNEL_EDGE_ACTION_INCREASE, PCNT_CHANNEL_EDGE_ACTION_DECREASE);

	//validacion de error
	if(err != ESP_OK) {

	}

	//accion de nivel A
	err = pcnt_channel_set_level_action(caH, PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE);

	//validacion de error
	if(err != ESP_OK) {

	}

	//accion de nivel B
	err = pcnt_channel_set_level_action(cbH, PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE);

	//validacion de error
	if(err != ESP_OK) {

	}

	//configuracion del filtro de ruido
	pcnt_glitch_filter_config_t gf = {};
	gf.max_glitch_ns = 1000;
	pcnt_unit_set_glitch_filter(encH, &gf);

	//secuencia de arranque

	//encender el contador
	pcnt_unit_enable(encH);
	//poner el contador en cero
	pcnt_unit_clear_count(encH);
	//inicial
	pcnt_unit_start(encH);
}

int Encoder::leer() {
	int count = 0;
	pcnt_unit_get_count(encH, &count);
	return count;
}
