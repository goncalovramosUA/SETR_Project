#ifndef TLIGHTS_CONTROLLER_H
#define TLIGHTS_CONTROLLER_H

// Sugested Time Definitions
#define T_BOOT_MS       1000    // Time (ms) in BOOT State
#define T_GREEN_MS      5000    // Time (ms) in CAR GREEN State
#define T_YELLOW_MS     2000    // Time (ms) in CAR YELLOW State
#define T_RED_MS        5000    // Time (ms) in CAR RED State
#define T_SAFE_MS       1000    // Time (ms) to switch from CAR RED State to PED_SEQ State (to PEDESTRIAN GREEN)
#define T_CLEARANCE_MS  1000    // Time (ms) to switch from PED_SEQ State (from PEDESTRIAN RED) to CAR GREEN State 
#define T_BLINK_MS      1000    // Time (ms) of blinking green in PED_SEQ State (!= of blinking period)

#define T_PED_GREEN_MIN_MS 750  // Time (ms) minimum to green be ON in Pedestrian Light
#define T_TICK_MS          250  // Minimum Common Divider of all Times - ainda pode ser optimizado consoante os time defs

#define MAX_LOGS 4

enum log_type{
    STATE,
    EVENT,
    WARNING
};

struct log_msg{
    enum log_type type;
    int64_t timestamp_ms;
    const char* name;
    const char* value;
    struct log_msg *next;
};

enum events{
    EVT_PED_BUTTON, 
    EVT_TIMER_TICK, 
    EVT_BLINK_TIMER_TICK,
    EVT_UART_CMD
};

enum traffic_state{
	BOOT,
	C_GREEN,
    C_YELLOW,
    C_RED,
    PED_SEQ,
	DISABLED
};

int setup_controller(void);
int tlights_handle_event(enum events event, int64_t timestamp);

#endif