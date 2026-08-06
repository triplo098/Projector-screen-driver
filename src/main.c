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

#define DOWN_COMMAND 0x00
#define UP_COMMAND 0x01
#define STOP_COMMAND 0x02

#define UP_TARGET_POSITION 0
#define DOWN_TARGET_POSITION 200000


/*
  STEPPER MOTOR
*/
static void stepper_callback(const struct device *dev, const enum stepper_ctrl_event event,
			     void *user_data)
{
    switch (event) {
    case STEPPER_CTRL_EVENT_STEPS_COMPLETED:
	case STEPPER_CTRL_EVENT_STOPPED:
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

  bool is_moving;
  stepper_ctrl_is_moving(stepper_ctrl, &is_moving);

  if (evt->code == DOWN_COMMAND)
  {
    if(is_moving) stepper_ctrl_stop(stepper_ctrl);
    stepper_ctrl_move_to(stepper_ctrl, DOWN_TARGET_POSITION);
  }
  else if (evt->code == UP_COMMAND)
  {
    if(is_moving) stepper_ctrl_stop(stepper_ctrl);
    stepper_ctrl_move_to(stepper_ctrl, UP_TARGET_POSITION);
  }
  else if (evt->code == STOP_COMMAND)
  {
    stepper_ctrl_stop(stepper_ctrl);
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
  stepper_ctrl_set_microstep_interval(stepper_ctrl, 500000);
  stepper_enable(stepper_driver);
  stepper_ctrl_run(stepper_ctrl, STEPPER_CTRL_DIRECTION_POSITIVE);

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
