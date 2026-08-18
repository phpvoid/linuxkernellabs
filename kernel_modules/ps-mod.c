#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/sched.h>
#include <linux/sched/signal.h>

MODULE_DESCRIPTION("Display all processes");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

static int ps_mod_init(void)
{
	struct task_struct *p;

	for_each_process(p)
		pr_info("pid=%d, comm=%s\n", p->pid, p->comm);

	return 0;
}

static void ps_mod_exit(void)
{
	pr_debug("Bye\n");
}

module_init(ps_mod_init);
module_exit(ps_mod_exit);
