#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/sched.h>

MODULE_DESCRIPTION("Test module for list-sync exported symbols");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

struct task_info;

extern int task_info_add_to_list(pid_t pid);
extern struct task_info *task_info_find_pid(pid_t pid);
extern void task_info_remove_expired(void);

static int list_test_init(void)
{
	task_info_add_to_list(current->pid);
	task_info_remove_expired();
	pr_debug("Hi\n");
	return 0;
}

static void list_test_exit(void)
{
	pr_debug("Bye\n");
}

module_init(list_test_init);
module_exit(list_test_exit);
