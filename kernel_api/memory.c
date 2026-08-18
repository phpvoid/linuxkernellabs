#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/sched.h>
#include <linux/sched/signal.h>

MODULE_DESCRIPTION("Kernel memory - task_info structures");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

struct task_info {
	pid_t pid;
	unsigned long timestamp;
};

static struct task_info *ti_current, *ti_parent, *ti_next, *ti_next_next;

static struct task_info *task_info_alloc(pid_t pid)
{
	struct task_info *ti = kmalloc(sizeof(*ti), GFP_KERNEL);

	if (!ti)
		return NULL;

	ti->pid = pid;
	ti->timestamp = jiffies;
	return ti;
}

static void task_info_print(struct task_info *ti, const char *name)
{
	pr_info("%s: pid=%d, timestamp=%lu\n", name, ti->pid, ti->timestamp);
}

static int memory_init(void)
{
	struct task_struct *next = next_task(current);
	struct task_struct *next_next = next_task(next);

	ti_current = task_info_alloc(current->pid);
	ti_parent = task_info_alloc(current->parent->pid);
	ti_next = task_info_alloc(next->pid);
	ti_next_next = task_info_alloc(next_next->pid);

	if (!ti_current || !ti_parent || !ti_next || !ti_next_next)
		return -ENOMEM;

	task_info_print(ti_current, "current");
	task_info_print(ti_parent, "parent");
	task_info_print(ti_next, "next");
	task_info_print(ti_next_next, "next_next");

	return 0;
}

static void memory_exit(void)
{
	kfree(ti_current);
	kfree(ti_parent);
	kfree(ti_next);
	kfree(ti_next_next);
}

module_init(memory_init);
module_exit(memory_exit);
