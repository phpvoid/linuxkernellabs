#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>

MODULE_DESCRIPTION("Test kernel module");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

static int test_mod_init(void)
{
	pr_debug("Hi\n");
	return 0;
}

static void test_mod_exit(void)
{
	pr_debug("Bye\n");
}

module_init(test_mod_init);
module_exit(test_mod_exit);
