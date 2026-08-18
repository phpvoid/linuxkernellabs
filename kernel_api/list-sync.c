#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/sched.h>
#include <linux/sched/signal.h>
#include <linux/atomic.h>
#include <linux/jiffies.h>
#include <linux/spinlock.h>
#include <linux/export.h>

MODULE_DESCRIPTION("Kernel list synchronized with a spinlock");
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
static DEFINE_SPINLOCK(list_lock);

struct task_info *task_info_find_pid(pid_t pid)
{
	struct task_info *ti;

	// lock data, not code: only the list traversal is protected
	spin_lock(&list_lock);
	list_for_each_entry(ti, &task_info_list, list) {
		if (ti->pid == pid) {
			spin_unlock(&list_lock);
			return ti;
		}
	}
	spin_unlock(&list_lock);

	return NULL;
}
EXPORT_SYMBOL(task_info_find_pid);

int task_info_add_to_list(pid_t pid)
{
	struct task_info *ti = task_info_find_pid(pid);

	if (ti) {
		spin_lock(&list_lock);
		ti->timestamp = jiffies;
		atomic_inc(&ti->count);
		spin_unlock(&list_lock);
		return 0;
	}

	ti = kmalloc(sizeof(*ti), GFP_KERNEL);
	if (!ti)
		return -ENOMEM;

	ti->pid = pid;
	ti->timestamp = jiffies;
	atomic_set(&ti->count, 1);

	spin_lock(&list_lock);
	list_add(&ti->list, &task_info_list);
	spin_unlock(&list_lock);
	return 0;
}
EXPORT_SYMBOL(task_info_add_to_list);

void task_info_remove_expired(void)
{
	struct list_head *p, *n;
	struct task_info *ti;

	spin_lock(&list_lock);
	list_for_each_safe(p, n, &task_info_list) {
		ti = list_entry(p, struct task_info, list);
		if (time_after(jiffies, ti->timestamp + EXPIRE_JIFFIES) &&
			atomic_read(&ti->count) <= EXPIRE_COUNT) {
			list_del(p);
			kfree(ti);
		}
	}
	spin_unlock(&list_lock);
}
EXPORT_SYMBOL(task_info_remove_expired);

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

	spin_lock(&list_lock);
	list_for_each_safe(p, n, &task_info_list) {
		ti = list_entry(p, struct task_info, list);
		list_del(p);
		kfree(ti);
	}
	spin_unlock(&list_lock);
}

static int list_sync_init(void)
{
	task_info_add_for_current();
	return 0;
}

static void list_sync_exit(void)
{
	task_info_purge_list();
}

module_init(list_sync_init);
module_exit(list_sync_exit);
