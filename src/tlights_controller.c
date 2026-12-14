#include <errno.h>
#include <stdio.h>
#include <stdint.h> 
#include "tlights_controller.h"
#include "devices.h"

// Times in Ticks 
#define T_BOOT_TICKS            ((T_BOOT_MS)/(T_TICK_MS))
#define T_GREEN_TICKS           ((T_GREEN_MS)/(T_TICK_MS))
#define T_YELLOW_TICKS          ((T_YELLOW_MS)/(T_TICK_MS))
#define T_RED_TICKS             ((T_RED_MS)/(T_TICK_MS))
#define T_SAFE_TICKS            ((T_SAFE_MS)/(T_TICK_MS))
#define T_BLINK_TICKS           ((T_BLINK_MS)/(T_TICK_MS))
#define T_CLEARANCE_TICKS       ((T_CLEARANCE_MS)/(T_TICK_MS)) 
#define T_PED_GREEN_MIN_TICKS   ((T_PED_GREEN_MIN_MS)/(T_TICK_MS)) 

enum ped_mode{
    P_GREEN,
    P_BLINK,
    P_RED
};

// Global Variables
static enum traffic_state current_st = DISABLED;
static enum ped_mode current_ped_mode = P_RED;
static int ped_request_flg = 0;
static int ped_seq_completed_flg = 0;
static int tick_counter = 0;
static int log_idx = 0;


static int log_event(struct log_msg *logs, enum log_type type, int64_t timestamp, const char *name, const char *value){
    
    if(logs == NULL) return -ENODEV;
    if (log_idx >= MAX_LOGS) return -ENOMEM;

    logs[log_idx].type = type;
    logs[log_idx].timestamp_ms = timestamp;
    logs[log_idx].name = name;
    logs[log_idx].value = value;
    
    logs[log_idx].next = NULL;
    // AI Aided - to avoid using (log_msg *)malloc(sizeof(log_msg)); which ensures a deterministic execution time
    if(log_idx > 0) logs[log_idx-1].next = &logs[log_idx];
    
    log_idx++;
    return 0;
}

static int enter_ped_seq_substate(enum ped_mode new_mode, int64_t timestamp, struct log_msg *logs){
    int ret; 
    switch(new_mode){
        case P_GREEN:
            ret = log_event(logs, STATE, timestamp, "C_RED", "P_GREEN");
            if (ret != 0) return ret;
            ret = set_pedestrianLeds(1,0);
            if (ret != 0) return ret;
            break;
        case P_BLINK:
            ret = log_event(logs, STATE, timestamp, "C_RED", "P_BLINK");
            if (ret != 0) return ret;
            break;
        case P_RED:
            ret = log_event(logs, STATE, timestamp, "C_RED", "P_RED");
            if (ret != 0) return ret;
            ret = set_pedestrianLeds(0,1);
            if (ret != 0) return ret;
        default:
            break;
    }
    return 0;
}

static int enter_state(enum traffic_state new_state, int64_t timestamp, struct log_msg *logs){
    int ret; 
    tick_counter = 0;
    switch(new_state){
        case BOOT:
            ret = log_event(logs, STATE, timestamp, "BOOT", NULL);
            if (ret != 0) return ret;
            ret = set_carLeds(0,0,1);
            if (ret != 0) return ret;
            ret = set_pedestrianLeds(0,1);
            if (ret != 0) return ret;
            break;
        case C_GREEN:
            ret = log_event(logs, STATE, timestamp, "C_GREEN", "P_RED");
            if (ret != 0) return ret;
            ret = set_carLeds(1,0,0);
            if (ret != 0) return ret;
            ret = set_pedestrianLeds(0,1);
            if (ret != 0) return ret;
            break;
        case C_YELLOW:
            ret = log_event(logs, STATE, timestamp, "C_YELLOW", "P_RED");
            if (ret != 0) return ret;
            ret = set_carLeds(0,1,0);
            if (ret != 0) return ret;
            ret = set_pedestrianLeds(0,1);
            if (ret != 0) return ret;
            break;
        case C_RED:
            ret = log_event(logs, STATE, timestamp, "C_RED", "P_RED");
            if (ret != 0) return ret;
            ret = set_carLeds(0,0,1);
            if (ret != 0) return ret;
            ret = set_pedestrianLeds(0,1);
            if (ret != 0) return ret;
            break;
        case PED_SEQ:
            ret = log_event(logs, EVENT, timestamp, "PEDESTRIAN_REQUEST_SERVED", NULL);
            if (ret != 0) return ret;
            ped_request_flg = 0;
            current_ped_mode = P_GREEN;
            ret = set_carLeds(0,0,1);
            if (ret != 0) return ret;
            ret = enter_ped_seq_substate(P_GREEN, timestamp, logs);
            if (ret != 0) return ret;
            break;
	    case DISABLED:
            // Function Blinking!
            log_event(logs, STATE, timestamp, "DISABLED", NULL);
        default:
            // Same as DISABLED
            break;
    }
    return 0;
}

static enum traffic_state next_state(enum traffic_state current_state, int pedestrian_req){ 
    switch (current_state) {
        case BOOT:
            return C_GREEN;
        case C_GREEN:
            return C_YELLOW;
        case C_YELLOW:
            return C_RED;
        case C_RED:
            if (pedestrian_req) return PED_SEQ;
            return C_GREEN;
        case PED_SEQ:
            if (!ped_seq_completed_flg) return PED_SEQ;
            return C_GREEN;
        case DISABLED:
        default:
            return DISABLED;
            break;
    }
}

static int state_ticks(enum traffic_state current_state){
    switch (current_state) {
        case BOOT:
            return T_BOOT_TICKS;
            break;
        case C_GREEN:
            return T_GREEN_TICKS;
            break;
        case C_YELLOW:
            return T_YELLOW_TICKS;
            break;
        case C_RED:
            return T_RED_TICKS;
            break;
        default:
            return -ENODEV;
            break;
    }
}

static int ped_seq_handle_event(int64_t green_time_tick, int64_t timestamp, struct log_msg *logs){
    static int red_tick_count = 0;
    static enum ped_mode next_mode;
    int ret;

    if(red_tick_count >= T_CLEARANCE_TICKS){
        ped_seq_completed_flg = 1;
        red_tick_count = 0;
        return 0;
    }

    if(tick_counter < green_time_tick){
        next_mode = P_GREEN;
    }else if(tick_counter < (green_time_tick + T_BLINK_TICKS)){
        next_mode = P_BLINK;
    }else{
        red_tick_count++;
        next_mode = P_RED;
    }

    if(next_mode != current_ped_mode){
        current_ped_mode = next_mode;
        ret = enter_ped_seq_substate(current_ped_mode, timestamp, logs);
        if(ret != 0) return ret;
    }
    return 0;
}

int tlights_handle_event(enum events event, int64_t timestamp, struct log_msg *logs){
    int ret;
    static int64_t remaining_ticks;
    
    log_idx = 0;
    if (logs != NULL) logs[0].name = NULL;

    switch(event){
        case EVT_PED_BUTTON:
            ped_request_flg = 1;
            ret = log_event(logs, EVENT, timestamp, "PEDESTRIAN_BUTTON", NULL);
            if (ret != 0) return ret;
            break;
        case EVT_TIMER_TICK:
            tick_counter++;

            if (current_st == PED_SEQ){
                ret = ped_seq_handle_event(remaining_ticks, timestamp, logs);
                if(ret != 0) return ret;

                current_st = next_state(current_st, ped_request_flg);
                if(current_st != PED_SEQ){  
                    ped_seq_completed_flg = 0;
                    ret = enter_state(current_st, timestamp, logs);
                    if(ret != 0) return ret;
                    return 0;
                }
                return 0;
            }

            if (current_st == DISABLED){
                return 0;
            }

            if(tick_counter < state_ticks(current_st)){
                // Handle T_SAFE & Verify if PED_GREEN will be on for at least the minimum time
                if(next_state(current_st, ped_request_flg) == PED_SEQ){
                    remaining_ticks = T_RED_TICKS - T_BLINK_TICKS - T_CLEARANCE_TICKS - tick_counter;
                    if(tick_counter >= T_SAFE_TICKS && remaining_ticks >= T_PED_GREEN_MIN_TICKS){
                        current_st = next_state(current_st, ped_request_flg);
                        ret = enter_state(current_st,  timestamp, logs);
                        if(ret != 0) return ret;
                    }
                }
                return 0;
            }
            
            current_st = next_state(current_st, 0);
            ret = enter_state(current_st, timestamp, logs);
            if(ret != 0) return ret;
            break;
        case EVT_BLINK_TIMER_TICK:
            if(current_st != PED_SEQ && current_st != DISABLED) return 0;
            
            if(current_st == PED_SEQ){
                if(current_ped_mode == P_BLINK){
                    ret = toggle_pedestrian_g();
                    if(ret != 0) return ret;
                }
                return 0;
            } 
            
            ret = toggle_car_y();
            if(ret != 0) return ret;
            break;
        case EVT_UART_CMD:
            break;
        default:
            break;
   }
    return 0;
}

int setup_controller(int64_t timestamp, struct log_msg *logs){
    int ret;
    current_st = BOOT;
    current_ped_mode = P_RED;
    ped_request_flg = 0;
    ped_seq_completed_flg = 0;
    tick_counter = 0;
    
    log_idx = 0;
    if (logs != NULL) logs[0].name = NULL;

    ret = enter_state(current_st, timestamp, logs);
    if(ret != 0) return ret;
    return 0;
}
