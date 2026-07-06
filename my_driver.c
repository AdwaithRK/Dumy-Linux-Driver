#include<linux/module.h>
#include<linux/kernel.h>
#include<linux/fs.h>
#include<linux/cdev.h>
#include<linux/device.h>

static dev_t dev_num;
static struct cdev my_cdev;
static struct class *my_class;
static struct device *my_device;


static void my_exit(void){
	device_destroy(my_class, dev_num);
	class_destroy(my_class);
	unregister_chrdev_region(dev_num, 1);
	cdev_del(&my_cdev);
	pr_info("My driver is unloaded\n");
}


int my_open(struct inode *inode, struct file *file){
	pr_info("my open is invoked\n");
	return 0;
}

int my_release(struct inode *inode, struct file *file){
	pr_info("my read is invoked \n");
	return 0;
}

static ssize_t my_read(struct file *file,
                       char __user *buf,
                       size_t len,
                       loff_t *off)
{
    char msg[] = "Hello from kernel\n";

    return simple_read_from_buffer(
            buf,
            len,
            off,
            msg,
            strlen(msg));
}

static struct file_operations fops = {
	.owner = THIS_MODULE,
	.open = my_open,
	.release= my_release,       
	.read = my_read
};

static int my_init(void){
	pr_info("my driver is loaded \n");
	alloc_chrdev_region(&dev_num, 0, 1, "mydev");
	pr_info("Major=%d, Minor =%d \n", MAJOR(dev_num), MINOR(dev_num));	
	
	cdev_init(&my_cdev, &fops);
	cdev_add(&my_cdev, dev_num, 1);

	my_class = class_create("adwaith_class");
	my_device = device_create(my_class, NULL, dev_num, NULL, "my_driver");
	return 0;
}


module_init(my_init);
module_exit(my_exit);


MODULE_LICENSE("GPL");
MODULE_AUTHOR("Adwaith");
MODULE_DESCRIPTION("Simple Driver");
