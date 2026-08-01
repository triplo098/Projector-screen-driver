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

/*
  IR RECEIVER
*/ 
static void ir_event(struct input_event *evt, void *user_data)
{
    printk("type=%u code=%u value=%d\n",
           evt->type,
           evt->code,
           evt->value);
}

INPUT_CALLBACK_DEFINE(NULL, ir_event, NULL);


/*
  STEPPER MOTOR
*/
static K_SEM_DEFINE(stepper_generic_sem, 0, 1);

static void stepper_callback(const struct device *dev, const enum stepper_ctrl_event event,
			     void *user_data)
{
	switch (event) {
	case STEPPER_CTRL_EVENT_STEPS_COMPLETED:
		k_sem_give(&stepper_generic_sem);
		break;
	default:
		break;
	}
}


int main(void)
{
	printk("Hello World! %s\n", CONFIG_BOARD_TARGET);

  if (!device_is_ready(ir_receiver)) {
    printk("Device %s is not ready", ir_receiver->name);
    return -1;
	} 
  else 
  {
    printk("Device %s is ready", ir_receiver->name);
  }


  if (!device_is_ready(stepper_ctrl)) {
    printk("Device %s is not ready", stepper_ctrl->name);
    return -1;
	} 
  else 
  {
    printk("Device %s is ready", stepper_ctrl->name);
  }

  if (!device_is_ready(stepper_driver)) {
    printk("Device %s is not ready", stepper_driver->name);
    return -1;
	} 
  else 
  {
    printk("Device %s is ready", stepper_driver->name);
  }

  	stepper_ctrl_set_event_cb(stepper_ctrl, stepper_callback, NULL);
    stepper_ctrl_set_reference_position(stepper_ctrl, 0);
  	stepper_ctrl_set_microstep_interval(stepper_ctrl, 500000);
    stepper_enable(stepper_driver);

    stepper_ctrl_run(stepper_ctrl, STEPPER_CTRL_DIRECTION_POSITIVE);

	 for (;;) {
        k_sleep(K_MSEC(1000));
    }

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

K_THREAD_DEFINE(monitor_tid, 1024, monitor_thread, NULL, NULL, NULL, 5,
		0, 0);