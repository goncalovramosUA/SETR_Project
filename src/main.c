#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include "devices.h"
#include "tlights_controller.h"

K_SEM_DEFINE(timer_sem,0,1);

static struct k_timer my_timer;

void timer_expiry(struct k_timer *timer)
{
	k_sem_give(&timer_sem);
}

int main(void){

	int ret;
	
	ret = setup_devices();
	if (ret != 0) return ret;

	ret = setup_controller();
	if (ret != 0) return ret;


	ret = set_carLeds(0,0,1);
	if (ret != 0) return ret;
	ret = set_pedestrianLeds(0,1);
	if (ret != 0) return ret;

	k_timer_start(&my_timer, K_MSEC(T_BOOT_MS), K_NO_WAIT);
	k_sem_take(&timer_sem,K_FOREVER);

	ret = set_carLeds(1,0,0);
	if (ret != 0) return ret;

	printf("Temporizador terminou..\n");

	return 0;
}
