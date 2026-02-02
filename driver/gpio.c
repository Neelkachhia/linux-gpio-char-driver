#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/cdev.h>

#define DEVICE_NAME "mygpio"
#define CLASS_NAME  "mygpio_class"

/* ioctl commands */
#define GPIO_ON  1
#define GPIO_OFF 0

static dev_t dev_num;
static struct cdev my_cdev;
static struct class *my_class;

static int gpio_state = 0;

/* ---------------- File operations ---------------- */

static int my_open(struct inode *inode, struct file *file)
{
    printk(KERN_INFO "mygpio: device opened\n");
    return 0;
}

static int my_release(struct inode *inode, struct file *file)
{
    printk(KERN_INFO "mygpio: device closed\n");
    return 0;
}

static long my_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    if (cmd == GPIO_ON) {
        gpio_state = 1;
        printk(KERN_INFO "mygpio: GPIO ON\n");
    } 
    else if (cmd == GPIO_OFF) {
        gpio_state = 0;
        printk(KERN_INFO "mygpio: GPIO OFF\n");
    } 
    else {
        return -EINVAL;
    }

    return 0;
}

/* File operations structure */
static struct file_operations fops = {
    .owner          = THIS_MODULE,
    .open           = my_open,
    .release        = my_release,
    .unlocked_ioctl = my_ioctl,
};

/* ---------------- Module init / exit ---------------- */

static int __init mygpio_init(void)
{
    /* Allocate device number */
    alloc_chrdev_region(&dev_num, 0, 1, DEVICE_NAME);

    /* Initialize cdev */
    cdev_init(&my_cdev, &fops);
    cdev_add(&my_cdev, dev_num, 1);

    /* Create device class */
    my_class = class_create(CLASS_NAME);
    device_create(my_class, NULL, dev_num, NULL, DEVICE_NAME);

    printk(KERN_INFO "mygpio: driver loaded\n");
    return 0;
}

static void __exit mygpio_exit(void)
{
    device_destroy(my_class, dev_num);
    class_destroy(my_class);
    cdev_del(&my_cdev);
    unregister_chrdev_region(dev_num, 1);

    printk(KERN_INFO "mygpio: driver unloaded\n");
}

module_init(mygpio_init);
module_exit(mygpio_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("Simple Linux GPIO Character Driver");
