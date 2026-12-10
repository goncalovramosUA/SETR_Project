

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include "devices.h"

#define T_GREEN 5000 // tempo de verde 
#define T_YELLOW 2000
#define T_RED 5000
#define T_SAFE 1000
#define T_BOOT 1000
#define T_BLINK 1000 //verde intermitente dos peões
#define T_CLEARANCE 1000 //margem  para os carros terem verde 

K_SEM_DEFINE(timer_sem,0,1);

static struct k_timer my_timer;

void timer_expiry(struct k_timer *timer)
{
	k_sem_give(&timer_sem);
}

enum pedestrian_state{
	P_GREEN,
	P_RED,
	P_BLINK
};

enum car_state{
	C_GREEN,
	C_YELLOW,
	C_RED
};


enum system_mode{
	BOOT,
	NORMAL,// para separar o funcionamente normal dos especiais nao e obrigatorio 
	DISABLED
};

static enum system_mode current_mode = BOOT;
static enum car_state current_car_state = C_RED;
static enum pedestrian_state current_pedestrian_states = P_RED;

int main(void){

	int ret;
	ret = setup_leds();
	if (ret != 0) return ret;



	k_timer_init(&my_timer, timer_expiry, NULL); // inicializar o temporizador e associado à struct mytimer
	printf("Inicializar o timer..\n");

	ret = set_carLeds(0,0,1);
	if (ret != 0) return ret;
	ret = set_pedetrianLeds(0,1);
	if (ret != 0) return ret;

	k_timer_start(&my_timer, K_MSEC(T_BOOT), K_NO_WAIT);
	k_sem_take(&timer_sem,K_FOREVER);

	ret = set_carLeds(1,0,0);
	if (ret != 0) return ret;

	printf("Temporizador terminou..\n");

	return 0;
}
