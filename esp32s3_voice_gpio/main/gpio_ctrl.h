#pragma once
#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Init all output GPIOs + LEDC channels for PWM-enabled ones */
void gpio_ctrl_init(void);

/* Execute an action against a single output (pin_index 0..NUM_OUTPUTS-1) */
void gpio_ctrl_apply(int pin_index, action_t action);

/* Execute an "all on" / "all off" broadcast */
void gpio_ctrl_all(int on);

/* Dispatch a matched voice command by ID  */
void gpio_ctrl_handle_command_id(int cmd_id);

#ifdef __cplusplus
}
#endif
