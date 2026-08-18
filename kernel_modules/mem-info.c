#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/sched.h>
#include <linux/mm.h>

MODULE_DESCRIPTION("Display virtual memory areas of current process");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

static int mem_info_init(void)
{
	struct mm_struct *mm = current->mm;
	struct vm_area_struct *vma;

	// classic vm_next traversal (pre-6.1 kernels); 6.1+ removed vm_next and
	// mm->mmap in favor of the vma_iterator / maple tree API
	for (vma = mm->mmap; vma; vma = vma->vm_next)
		pr_info("start=%lx end=%lx\n", vma->vm_start, vma->vm_end);

	return 0;
}

static void mem_info_exit(void)
{
	pr_debug("Bye\n");
}

module_init(mem_info_init);
module_exit(mem_info_exit);
