#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>

MODULE_DESCRIPTION("Dynamic debug demo module");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

static void my_debug_func(void)
{
	pr_debug("Not important message\n");
	pr_debug("Important message\n");
	pr_debug("Another not important message\n");
}

static int dyndbg_init(void)
{
	my_debug_func();
	return 0;
}

static void dyndbg_exit(void)
{
	my_debug_func();
}

module_init(dyndbg_init);
module_exit(dyndbg_exit);
