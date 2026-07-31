#include <stdio.h>

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/input/input.h>

static const struct device *ir_receiver = DEVICE_DT_GET(DT_ALIAS(ir_receiver));

static void ir_event(struct input_event *evt, void *user_data)
{
    printk("type=%u code=%u value=%d\n",
           evt->type,
           evt->code,
           evt->value);
}

INPUT_CALLBACK_DEFINE(NULL, ir_event, NULL);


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



}