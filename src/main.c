#include "zephyr/logging/log.h"
#include "zephyr/sys/util.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include <zephyr/input/input.h>
#include <zephyr/drivers/stepper/stepper.h>
#include <zephyr/drivers/stepper/stepper_ctrl.h>
#include <zephyr/drivers/gpio.h>

static const struct device *ir_receiver = DEVICE_DT_GET(DT_ALIAS(ir_receiver));
static const struct device *stepper_driver = DEVICE_DT_GET(DT_ALIAS(stepper_driver));
static const struct device *stepper_ctrl = DEVICE_DT_GET(DT_ALIAS(stepper_ctrl));

#define IR_ADDRESS 0x5583

#define UP_TARGET_POSITION 0
#define DOWN_TARGET_POSITION 50000

#define IR_UP_COMMAND_FULL 0x3F     // Driving until UP_TARGET_POSITION
#define IR_DOWN_COMMAND_FULL 0x43   // Driving until DOWN_TARGET_POSITION
#define IR_STOP_COMMAND_FULL 0x9E

#define IR_UP_COMMAND 0x23
#define IR_DOWN_COMMAND 0x60
#define IR_STOP_COMMAND 0x8F

/*
  STEPPER MOTOR
*/
static void stepper_callback(const struct device *dev, const enum stepper_ctrl_event event,
			     void *user_data)
{
    switch (event) {
    case STEPPER_CTRL_EVENT_STEPS_COMPLETED:
	case STEPPER_CTRL_EVENT_STOPPED:
        stepper_disable(stepper_driver);
        break;
	default:
		break;
	}
}

/*
  IR RECEIVER
*/
static void ir_event(struct input_event *evt, void *user_data)
{
  printk("type=%u code=%u value=%d\n",
        evt->type,
        evt->code,
        evt->value);

  uint16_t address = (evt->value >> (2 * BITS_PER_BYTE)) & 0xFFFF;
  uint16_t command = evt->value & 0xFFFF;

  if (address != IR_ADDRESS) {
      return;
  }

  if(command == IR_DOWN_COMMAND_FULL ||
      command == IR_UP_COMMAND_FULL ||
      command == IR_DOWN_COMMAND ||
      command == IR_UP_COMMAND)
    stepper_enable(stepper_driver);

  switch (command) {
      case IR_DOWN_COMMAND_FULL:
          stepper_ctrl_move_to(stepper_ctrl, DOWN_TARGET_POSITION);
          break;
      case IR_UP_COMMAND_FULL:
          stepper_ctrl_move_to(stepper_ctrl, UP_TARGET_POSITION);
          break;
      case IR_DOWN_COMMAND:
          stepper_ctrl_run(stepper_ctrl, true);
          break;
      case IR_UP_COMMAND:
          stepper_ctrl_run(stepper_ctrl, false);
          break;
      case IR_STOP_COMMAND_FULL:
      case IR_STOP_COMMAND:
          stepper_ctrl_stop(stepper_ctrl);
          break;
      default:
          printk("Unknown IR command\n");
          break;
  }
}

INPUT_CALLBACK_DEFINE(NULL, ir_event, NULL);

int main(void)
{
	printk("Hello World! %s\n", CONFIG_BOARD_TARGET);

  if (!device_is_ready(ir_receiver)) {
    printk("Device %s is not ready", ir_receiver->name);
    return -1;
	}

  if (!device_is_ready(stepper_ctrl)) {
    printk("Device %s is not ready", stepper_ctrl->name);
    return -1;
	}

  if (!device_is_ready(stepper_driver)) {
    printk("Device %s is not ready", stepper_driver->name);
    return -1;
	}

  stepper_ctrl_set_event_cb(stepper_ctrl, stepper_callback, NULL);
  stepper_ctrl_set_reference_position(stepper_ctrl, 0);
  stepper_ctrl_set_microstep_interval(stepper_ctrl, 450000);

  return 0;
}

static void monitor_thread(void)
{
	for (;;) {
		int32_t actual_position;

		stepper_ctrl_get_actual_position(stepper_ctrl, &actual_position);
		printk("Actual position: %d\n", actual_position);
		k_sleep(K_MSEC(1000));
	}
}

K_THREAD_DEFINE(monitor_tid, 1024, monitor_thread, NULL, NULL, NULL, 5, 0, 0);
