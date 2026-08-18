#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/vmalloc.h>
#include <linux/fs.h>
#include <linux/mm.h>
#include <linux/miscdevice.h>

MODULE_DESCRIPTION("Non-contiguous physical memory mmap driver");
MODULE_AUTHOR("Dasda");
MODULE_LICENSE("GPL");

#define NPAGES  4

static char *vmalloc_area;

static int vmmap_mmap(struct file *filp, struct vm_area_struct *vma)
{
	unsigned long start = vma->vm_start;
	unsigned long size = vma->vm_end - vma->vm_start;
	char *vma_addr = vmalloc_area;
	unsigned long pfn;
	int ret;

	// vmalloc memory is not physically contiguous - map each page separately
	while (size > 0) {
		pfn = vmalloc_to_pfn(vma_addr);

		ret = remap_pfn_range(vma, start, pfn, PAGE_SIZE, vma->vm_page_prot);
		if (ret < 0)
			return -EIO;

		start += PAGE_SIZE;
		vma_addr += PAGE_SIZE;
		size -= PAGE_SIZE;
	}

	return 0;
}

static const struct file_operations vmmap_fops = {
	.owner = THIS_MODULE,
	.mmap  = vmmap_mmap,
};

static struct miscdevice vmmap_dev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name  = "vmmap",
	.fops  = &vmmap_fops,
};

static int vmmap_init(void)
{
	int i, ret;

	vmalloc_area = vmalloc(NPAGES * PAGE_SIZE);
	if (!vmalloc_area)
		return -ENOMEM;

	for (i = 0; i < NPAGES * PAGE_SIZE; i += PAGE_SIZE)
		SetPageReserved(vmalloc_to_page(vmalloc_area + i));

	vmalloc_area[0 * PAGE_SIZE] = 0xaa;
	vmalloc_area[1 * PAGE_SIZE] = 0xbb;
	vmalloc_area[2 * PAGE_SIZE] = 0xcc;
	vmalloc_area[3 * PAGE_SIZE] = 0xdd;

	ret = misc_register(&vmmap_dev);
	if (ret) {
		for (i = 0; i < NPAGES * PAGE_SIZE; i += PAGE_SIZE)
			ClearPageReserved(vmalloc_to_page(vmalloc_area + i));
		vfree(vmalloc_area);
		return ret;
	}

	return 0;
}

static void vmmap_exit(void)
{
	int i;

	misc_deregister(&vmmap_dev);

	for (i = 0; i < NPAGES * PAGE_SIZE; i += PAGE_SIZE)
		ClearPageReserved(vmalloc_to_page(vmalloc_area + i));

	vfree(vmalloc_area);
}

module_init(vmmap_init);
module_exit(vmmap_exit);
