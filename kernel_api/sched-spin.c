#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/sched.h>
#include <linux/spinlock.h>

MODULE_DESCRIPTION("Sleep in atomic context demo");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

// set to 1 to reproduce the "scheduling while atomic" bug
#define ATOMIC_CONTEXT_BUG  0

static DEFINE_SPINLOCK(lock);

static int sched_spin_init(void)
{
#if ATOMIC_CONTEXT_BUG
	// holding a spinlock while calling schedule_timeout() sleeps in atomic
	// context, which triggers a BUG in the kernel
	spin_lock(&lock);
#endif

	set_current_state(TASK_INTERRUPTIBLE);
	schedule_timeout(5 * HZ);

#if ATOMIC_CONTEXT_BUG
	spin_unlock(&lock);
#endif

	pr_debug("Hi\n");
	return 0;
}

static void sched_spin_exit(void)
{
	pr_debug("Bye\n");
}

module_init(sched_spin_init);
module_exit(sched_spin_exit);
