

#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

#define LED0_NODE DT_ALIAS(led0) //LED1 da placa 
static const struct gpio_dt_spec led0 = GPIO_DT_SPEC_GET(LED0_NODE, gpios); // struc que contem a configuracao da GPIO

#define LED1_NODE DT_ALIAS(led1) //LED2 da placa
static const struct gpio_dt_spec led1 = GPIO_DT_SPEC_GET(LED1_NODE, gpios); // struc que contem a configuracao da GPIO


#define CAR_GREEN_NODE DT_ALIAS(car_green)
static const struct gpio_dt_spec car_green = GPIO_DT_SPEC_GET(CAR_GREEN_NODE, gpios);

#define CAR_YELLOW_NODE DT_ALIAS(car_yellow)
static const struct gpio_dt_spec car_yellow = GPIO_DT_SPEC_GET(CAR_YELLOW_NODE, gpios);

#define CAR_RED_NODE DT_ALIAS(car_red)
static const struct gpio_dt_spec car_red = GPIO_DT_SPEC_GET(CAR_RED_NODE, gpios);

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

	int ret ; // usado para saber se a configuracao da saida teve sucesso 

	if (!gpio_is_ready_dt(&led0)) { // saber se o led esta inicializado e disponivel 
		printf("Led1 não está pronto\n");
    	return -1;
	}

	if (!gpio_is_ready_dt(&led1)) { // saber se o led esta inicializado e disponivel 
		printf("Led2 não está pronto\n");
    	return -1;
	}

	if (!gpio_is_ready_dt(&car_green)) { // saber se o led esta inicializado e disponivel 
		printf("Verde dos carros não está pronto\n");
    	return -1;
	}
	
	if (!gpio_is_ready_dt(&car_yellow)) { // saber se o led esta inicializado e disponivel 
		printf("Amarelo dos carros não está pronto\n");
    	return -1;
	}

	if (!gpio_is_ready_dt(&car_red)) { // saber se o led esta inicializado e disponivel 
		printf("Vermelho dos carros não está pronto\n");
    	return -1;
	}




	//Led1 da placa
	ret = gpio_pin_configure_dt(&led0, GPIO_OUTPUT_INACTIVE); // configurar o led como saida 

	if(ret == 0){
		printf("Led0 da placa bem configurado %d\n",ret);
	}else{

		printf("Led0 da placa mal configurado %d\n",ret);
		return ret;
	}

	//Led2 da placa
	ret = gpio_pin_configure_dt(&led1, GPIO_OUTPUT_INACTIVE); // configurar o led como saida 

	if(ret == 0){
		printf("Led2 da placa bem configurad0 %d\n",ret);
	}else{

		printf("Led2 da placa mal configurado %d\n",ret);
		return ret;
	}

	ret = gpio_pin_configure_dt(&car_green, GPIO_OUTPUT_INACTIVE); // configurar o led como saida 

	if(ret == 0){
		printf("Verde dos carros bem configurad0 %d\n",ret);
	}else{

		printf("Verde dos carros mal configurado %d\n",ret);
		return ret;
	}

	ret = gpio_pin_configure_dt(&car_yellow, GPIO_OUTPUT_INACTIVE); // configurar o led como saida 

	if(ret == 0){
		printf("Amarelo dos carros bem configurad0 %d\n",ret);
	}else{

		printf("Amarelo dos carros mal configurado %d\n",ret);
		return ret;
	}

	ret = gpio_pin_configure_dt(&car_red, GPIO_OUTPUT_INACTIVE); // configurar o led como saida 

	if(ret == 0){
		printf("Vermelho dos carros bem configurad0 %d\n",ret);
	}else{

		printf("Vermelho dos carros mal configurado %d\n",ret);
		return ret;
	}


	k_timer_init(&my_timer, timer_expiry, NULL); // inicializar o temporizador e associado à struct mytimer
	printf("Inicializar o timer..\n");
	gpio_pin_set_dt(&led1, 1);
	gpio_pin_set_dt(&car_red, 1);
	k_timer_start(&my_timer, K_MSEC(T_BOOT), K_NO_WAIT);
	k_sem_take(&timer_sem,K_FOREVER);
	gpio_pin_set_dt(&led1, 0);
	gpio_pin_set_dt(&car_red, 0);
	printf("Temporizador terminou..\n");

	
	


	


	return 0;
}
