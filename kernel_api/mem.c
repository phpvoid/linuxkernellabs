#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/slab.h>

MODULE_DESCRIPTION("Kernel memory allocation demo");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

static int mem_init_module(void)
{
	char *buf = kmalloc(64, GFP_KERNEL);

	if (!buf)
		return -ENOMEM;

	pr_debug("allocated buffer at %p\n", buf);
	kfree(buf);
	return 0;
}

static void mem_exit_module(void)
{
	pr_debug("Bye\n");
}

module_init(mem_init_module);
module_exit(mem_exit_module);
