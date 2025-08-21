#ifndef _PROC_OPS_VERSION_H
#define _PROC_OPS_VERSION_H

#include <linux/version.h>
#include <linux/slab.h>
#include <linux/tty_driver.h>

#ifdef CONFIG_COMPAT
#define __add_proc_ops_compat_ioctl(pops, fops)					\
	(pops)->proc_compat_ioctl = (fops)->compat_ioctl
#else
#define __add_proc_ops_compat_ioctl(pops, fops)
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 6, 0)
#define proc_ops_wrapper(fops, newname)	(fops)
#define compatible_llseek no_llseek
#define compatible_alloc_tty_driver(n) alloc_tty_driver(n)
#else
#define proc_ops_wrapper(fops, newname)						\
({										\
 	static struct proc_ops newname;						\
										\
	newname.proc_open = (fops)->open;					\
	newname.proc_read = (fops)->read;					\
	newname.proc_write = (fops)->write;					\
	newname.proc_release = (fops)->release;					\
	newname.proc_poll = (fops)->poll;					\
	newname.proc_ioctl = (fops)->unlocked_ioctl;				\
	newname.proc_mmap = (fops)->mmap;					\
	newname.proc_get_unmapped_area = (fops)->get_unmapped_area;		\
	newname.proc_lseek = (fops)->llseek;					\
	__add_proc_ops_compat_ioctl(&newname, fops);				\
	&newname;								\
})
#define compatible_llseek noop_llseek
static inline struct tty_driver *compatible_alloc_tty_driver(int n) {
    struct tty_driver *driver;

    driver = kzalloc(sizeof(*driver), GFP_KERNEL);
    if(driver)
        driver->num = n;
    return driver;
}
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5,11,0)
#include <linux/genhd.h>
#else
#include <linux/blkdev.h>
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 15, 0)
#define compatible_put_tty_driver put_tty_driver
#else
#define compatible_put_tty_driver tty_driver_kref_put
#endif

#endif
