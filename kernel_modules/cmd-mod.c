#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>

MODULE_DESCRIPTION("Command line parameter module");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

static char *str = "Early bird gets a worm";
module_param(str, charp, 0000);
MODULE_PARM_DESC(str, "A string to print on load");

static int cmd_mod_init(void)
{
	pr_debug("%s\n", str);
	return 0;
}

static void cmd_mod_exit(void)
{
	pr_debug("Bye\n");
}

module_init(cmd_mod_init);
module_exit(cmd_mod_exit);
