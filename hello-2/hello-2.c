/*
 * hello-2.c - example of loading a kernel module with a non-zero return code.
 *
 * A non-zero return code signals an error and will return something like the following:
 *
 * $ sudo dmesg -c
 * [ 1716.397281] Hello world - module init!
 * [ 1716.397287] do_init_module: 'hello_2'->init suspiciously returned 1337, it should follow 0/-E convention
 *
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Hello world module");

static int __init hello_init(void) {
	printk("Hello world - module init!\n");
	return 1337;	
}

static void __exit hello_exit(void) {
	printk("Goodbye world - module exit!\n");
}

module_init(hello_init);
module_exit(hello_exit);
