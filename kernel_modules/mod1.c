#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>

MODULE_DESCRIPTION("Multi-module example");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

extern int mod2_function(void);

static int multi_mod_init(void)
{
	pr_debug("Hi\n");
	mod2_function();
	return 0;
}

static void multi_mod_exit(void)
{
	pr_debug("Bye\n");
}

module_init(multi_mod_init);
module_exit(multi_mod_exit);
