#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>

MODULE_DESCRIPTION("Oops generating module");
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Dasda");

#define OP_READ     0
#define OP_WRITE    1
#define OP_OOPS     OP_WRITE

static int oops_mod_init(void)
{
	int *a = (int *)0x00001234;

	// intentionally invalid access - triggers a kernel oops
#if OP_OOPS == OP_WRITE
	*a = 3;
#elif OP_OOPS == OP_READ
	pr_alert("value = %d\n", *a);
#else
#error "Unknown op for oops!"
#endif

	return 0;
}

static void oops_mod_exit(void)
{
}

module_init(oops_mod_init);
module_exit(oops_mod_exit);
