#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/sched.h>

MODULE_DESCRIPTION("Display current process info");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

static int list_proc_init(void)
{
	pr_info("insmod: pid=%d, comm=%s\n", current->pid, current->comm);
	return 0;
}

static void list_proc_exit(void)
{
	pr_info("rmmod: pid=%d, comm=%s\n", current->pid, current->comm);
}

module_init(list_proc_init);
module_exit(list_proc_exit);
