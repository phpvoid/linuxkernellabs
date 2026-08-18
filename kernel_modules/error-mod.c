#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/slab.h>

MODULE_DESCRIPTION("Error module - fixed");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

static int error_mod_init(void)
{
	// original module called printf()/malloc()/free() from libc; the kernel
	// has no libc, so use printk()/kmalloc()/kfree() instead
	char *buf = kmalloc(16, GFP_KERNEL);

	if (!buf)
		return -ENOMEM;

	pr_debug("Hi\n");
	kfree(buf);
	return 0;
}

static void error_mod_exit(void)
{
	pr_debug("Bye\n");
}

module_init(error_mod_init);
module_exit(error_mod_exit);
