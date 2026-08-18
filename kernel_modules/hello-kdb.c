#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/proc_fs.h>
#include <linux/uaccess.h>

MODULE_DESCRIPTION("KDB debugging demo module");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

static int kdb_write_address;

static ssize_t hello_kdb_bug_write(struct file *file, const char __user *buf,
									size_t count, loff_t *ppos)
{
	int *p = NULL;

	// dereferencing NULL here simulates a bug for KDB to catch
	*p = 1;
	return count;
}

static ssize_t hello_kdb_break_write(struct file *file, const char __user *buf,
									  size_t count, loff_t *ppos)
{
	kdb_write_address++;
	return count;
}

static const struct proc_ops hello_kdb_bug_fops = {
	.proc_write = hello_kdb_bug_write,
};

static const struct proc_ops hello_kdb_break_fops = {
	.proc_write = hello_kdb_break_write,
};

static int hello_kdb_init(void)
{
	proc_create("hello_kdb_bug", 0200, NULL, &hello_kdb_bug_fops);
	proc_create("hello_kdb_break", 0200, NULL, &hello_kdb_break_fops);
	pr_debug("Hi\n");
	return 0;
}

static void hello_kdb_exit(void)
{
	remove_proc_entry("hello_kdb_bug", NULL);
	remove_proc_entry("hello_kdb_break", NULL);
	pr_debug("Bye\n");
}

module_init(hello_kdb_init);
module_exit(hello_kdb_exit);
