#include <linux/module.h>
#include <linux/init.h>
#include <linux/gpio.h>

#include "includes/proc.h"

ssize_t procRead(struct file *file, char __user *user, size_t size, loff_t *off);
ssize_t procWrite(struct file *file, const char __user *user, size_t size, loff_t *off);
int startModule(void);
void closeModule(void);

static struct proc_dir_entry *gpioProc = NULL;

const uint16_t pin = 592;

ssize_t procRead(struct file *file, char __user *user, size_t size, loff_t *off)
{
    char message[] = "Read called";
    printk(message);
    if (copy_to_user(user, message, sizeof(message)))
    {
        printk("Read unsuccessful");
        return 0;
    }
    return sizeof(message);
}

#define MAX_BUFF_SIZE 1024
ssize_t procWrite(struct file *file, const char __user *user, size_t size, loff_t *off)
{
    char buff[MAX_BUFF_SIZE] = "";
    if (size > MAX_BUFF_SIZE)
        size = MAX_BUFF_SIZE;
    if (copy_from_user(buff, user, size))
    {
        printk("Write unsuccessfull");
        return 0;
    }
    printk("Write called: %s", buff);
    int value = buff[0] == '0' ? 0 : 1;
    gpio_set_value(pin, value);
    return size;
}

const struct proc_ops ops = {.proc_read = procRead, .proc_write = procWrite};

int startModule(void)
{
    printk("Gpio module started\n");

    gpioProc = makeProc("gpioProc", 0666, NULL, &ops);
    int code = gpio_request(pin, "gpio-592");
    if (code)
    {
        printk("GPIO init issue %x", code);
    }
    gpio_direction_output(pin, 0);
    gpio_set_value(pin, 1);

    return 0;
}

void closeModule(void)
{
    procRemove(gpioProc);

    gpio_set_value(pin, 0);
    gpio_free(pin);

    printk("Gpio module closed\n");
}

module_init(startModule);
module_exit(closeModule);

MODULE_LICENSE("GPL");