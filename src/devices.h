#ifndef DEVICES_H
#define DEVICES_H

#define LED0_NODE       DT_ALIAS(ped_green) //LED1 da placa 
#define LED1_NODE       DT_ALIAS(ped_red)   //LED2 da placa
#define CAR_GREEN_NODE  DT_ALIAS(car_green)
#define CAR_YELLOW_NODE DT_ALIAS(car_yellow)
#define CAR_RED_NODE    DT_ALIAS(car_red)
#define SW0_NODE        DT_ALIAS(sw0)

int setup_devices(void);
int set_carLeds(int g_value, int y_value, int r_value);
int set_pedestrianLeds(int g_value, int r_value);
int toggle_pedestrian_g(void);
int toggle_car_y(void);

#endif