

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

static struct k_timer my_timer;

void timer_expiry_verde_peoes(struct k_timer *timer)
{
		gpio_pin_set_dt(&led0, 0);
}

void timer_expiry_vermelho_peoes(struct k_timer *timer)
{
		gpio_pin_set_dt(&led1, 0);
}

void timer_expiry_verde_carros(struct k_timer *timer)
{
		gpio_pin_set_dt(&car_green, 0);
}

void timer_expiry_amarelo_carros(struct k_timer *timer)
{
		gpio_pin_set_dt(&car_yellow, 0);
}

void timer_expiry_vermelho_carros(struct k_timer *timer)
{
		gpio_pin_set_dt(&car_red, 0);
}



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



	
	k_timer_init(&my_timer, timer_expiry_verde_peoes, NULL); // inicializar o temporizador e associado à struct mytimer
	gpio_pin_set_dt(&led0, 1);
	k_timer_start(&my_timer, K_MSEC(2000), K_NO_WAIT);
	k_timer_status_sync(&my_timer); // bloqueia a thread ate a expiracao ou paragem do temporizador 	
	
	k_timer_init(&my_timer, timer_expiry_vermelho_peoes, NULL); 
	gpio_pin_set_dt(&led1, 1);
	k_timer_start(&my_timer, K_MSEC(2000), K_NO_WAIT);
	k_timer_status_sync(&my_timer);
	
	k_timer_init(&my_timer, timer_expiry_verde_carros, NULL); 
	gpio_pin_set_dt(&car_green, 1);
	k_timer_start(&my_timer, K_MSEC(2000), K_NO_WAIT);
	k_timer_status_sync(&my_timer);

	k_timer_init(&my_timer, timer_expiry_amarelo_carros, NULL); // inicializar o temporizador e associado à struct mytimer
	gpio_pin_set_dt(&car_yellow, 1);
	k_timer_start(&my_timer, K_MSEC(2000), K_NO_WAIT);
	k_timer_status_sync(&my_timer);

	k_timer_init(&my_timer, timer_expiry_vermelho_carros, NULL); // inicializar o temporizador e associado à struct mytimer
	gpio_pin_set_dt(&car_red, 1);
	k_timer_start(&my_timer, K_MSEC(2000), K_NO_WAIT);
	k_timer_status_sync(&my_timer);
	



	return 0;
}
