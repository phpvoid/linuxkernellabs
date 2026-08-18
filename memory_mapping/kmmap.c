#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/fs.h>
#include <linux/mm.h>
#include <linux/io.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/miscdevice.h>
#include <linux/sched/mm.h>

MODULE_DESCRIPTION("Contiguous physical memory mmap driver");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

#define NPAGES          4
#define PROC_ENTRY_NAME "kmmap_total"

static char *kmalloc_ptr;
static char *kmalloc_area;

static int kmmap_mmap(struct file *filp, struct vm_area_struct *vma)
{
	unsigned long len = vma->vm_end - vma->vm_start;
	unsigned long pfn = virt_to_phys((void *)kmalloc_area) >> PAGE_SHIFT;
	int ret;

	ret = remap_pfn_range(vma, vma->vm_start, pfn, len, vma->vm_page_prot);
	if (ret < 0) {
		pr_err("could not map the address area\n");
		return -EIO;
	}

	return 0;
}

static ssize_t kmmap_read(struct file *filp, char __user *buf, size_t len, loff_t *off)
{
	if (len > NPAGES * PAGE_SIZE)
		len = NPAGES * PAGE_SIZE;

	if (copy_to_user(buf, kmalloc_area, len))
		return -EFAULT;

	return len;
}

static ssize_t kmmap_write(struct file *filp, const char __user *buf, size_t len, loff_t *off)
{
	if (len > NPAGES * PAGE_SIZE)
		len = NPAGES * PAGE_SIZE;

	if (copy_from_user(kmalloc_area, buf, len))
		return -EFAULT;

	return len;
}

static const struct file_operations kmmap_fops = {
	.owner = THIS_MODULE,
	.mmap  = kmmap_mmap,
	.read  = kmmap_read,
	.write = kmmap_write,
};

static struct miscdevice kmmap_dev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name  = "kmmap",
	.fops  = &kmmap_fops,
};

static int kmmap_proc_show(struct seq_file *m, void *v)
{
	struct mm_struct *mm = get_task_mm(current);
	struct vm_area_struct *vma;
	unsigned long total = 0;

	if (!mm)
		return -EINVAL;

	// classic vm_next traversal (pre-6.1 kernels); 6.1+ uses vma_iterator
	for (vma = mm->mmap; vma; vma = vma->vm_next)
		total += vma->vm_end - vma->vm_start;

	mmput(mm);
	seq_printf(m, "%lu", total);
	return 0;
}

static int kmmap_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, kmmap_proc_show, NULL);
}

static const struct proc_ops kmmap_proc_fops = {
	.proc_open    = kmmap_proc_open,
	.proc_read    = seq_read,
	.proc_lseek   = seq_lseek,
	.proc_release = single_release,
};

static int kmmap_init(void)
{
	int i, ret;

	kmalloc_ptr = kmalloc((NPAGES + 2) * PAGE_SIZE, GFP_KERNEL);
	if (!kmalloc_ptr)
		return -ENOMEM;

	kmalloc_area = (char *)PAGE_ALIGN((unsigned long)kmalloc_ptr);

	for (i = 0; i < NPAGES * PAGE_SIZE; i += PAGE_SIZE)
		SetPageReserved(virt_to_page(kmalloc_area + i));

	kmalloc_area[0 * PAGE_SIZE] = 0xaa;
	kmalloc_area[1 * PAGE_SIZE] = 0xbb;
	kmalloc_area[2 * PAGE_SIZE] = 0xcc;
	kmalloc_area[3 * PAGE_SIZE] = 0xdd;

	ret = misc_register(&kmmap_dev);
	if (ret) {
		kfree(kmalloc_ptr);
		return ret;
	}

	proc_create(PROC_ENTRY_NAME, 0, NULL, &kmmap_proc_fops);
	return 0;
}

static void kmmap_exit(void)
{
	int i;

	remove_proc_entry(PROC_ENTRY_NAME, NULL);
	misc_deregister(&kmmap_dev);

	for (i = 0; i < NPAGES * PAGE_SIZE; i += PAGE_SIZE)
		ClearPageReserved(virt_to_page(kmalloc_area + i));

	kfree(kmalloc_ptr);
}

module_init(kmmap_init);
module_exit(kmmap_exit);
