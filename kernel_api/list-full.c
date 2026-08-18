#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/sched.h>
#include <linux/sched/signal.h>
#include <linux/atomic.h>
#include <linux/jiffies.h>

MODULE_DESCRIPTION("Kernel list with counter and expiration");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

#define EXPIRE_JIFFIES  (3 * HZ)
#define EXPIRE_COUNT    5

struct task_info {
	pid_t pid;
	unsigned long timestamp;
	atomic_t count;
	struct list_head list;
};

static LIST_HEAD(task_info_list);

static struct task_info *task_info_find_pid(pid_t pid)
{
	struct task_info *ti;

	list_for_each_entry(ti, &task_info_list, list)
		if (ti->pid == pid)
			return ti;

	return NULL;
}

static int task_info_add_to_list(pid_t pid)
{
	struct task_info *ti = task_info_find_pid(pid);

	if (ti) {
		ti->timestamp = jiffies;
		atomic_inc(&ti->count);
		return 0;
	}

	ti = kmalloc(sizeof(*ti), GFP_KERNEL);
	if (!ti)
		return -ENOMEM;

	ti->pid = pid;
	ti->timestamp = jiffies;
	atomic_set(&ti->count, 1);
	list_add(&ti->list, &task_info_list);
	return 0;
}

static void task_info_remove_expired(void)
{
	struct list_head *p, *n;
	struct task_info *ti;

	list_for_each_safe(p, n, &task_info_list) {
		ti = list_entry(p, struct task_info, list);
		if (time_after(jiffies, ti->timestamp + EXPIRE_JIFFIES) &&
			atomic_read(&ti->count) <= EXPIRE_COUNT) {
			list_del(p);
			kfree(ti);
		}
	}
}

static void task_info_add_for_current(void)
{
	struct task_struct *next = next_task(current);
	struct task_struct *next_next = next_task(next);

	task_info_add_to_list(current->pid);
	task_info_add_to_list(current->parent->pid);
	task_info_add_to_list(next->pid);
	task_info_add_to_list(next_next->pid);
}

static void task_info_purge_list(void)
{
	struct list_head *p, *n;
	struct task_info *ti;

	list_for_each_safe(p, n, &task_info_list) {
		ti = list_entry(p, struct task_info, list);
		pr_info("pid=%d, timestamp=%lu, count=%d\n",
				ti->pid, ti->timestamp, atomic_read(&ti->count));
		list_del(p);
		kfree(ti);
	}
}

static int list_full_init(void)
{
	struct task_info *first;

	task_info_add_for_current();

	// TODO 2: give the first entry a high count so it survives expiration
	first = list_first_entry(&task_info_list, struct task_info, list);
	atomic_set(&first->count, EXPIRE_COUNT + 1);

	set_current_state(TASK_INTERRUPTIBLE);
	schedule_timeout(4 * HZ);

	task_info_remove_expired();
	return 0;
}

static void list_full_exit(void)
{
	task_info_purge_list();
}

module_init(list_full_init);
module_exit(list_full_exit);
