#include <linux/init.h>
#include <linux/module.h>
#include <linux/kprobes.h>
#include <linux/string.h>
#include <linux/uaccess.h>
#include <linux/slab.h>

#define REPLACE_STR "tortrobu\n"

/*
 * Object of kprobe to ksys_write
 * ksys_write is the main file write function in the kernel, called in the sys_write() syscall.
 * Has parameters identical to syscall sys_write(int fd, char __user *buf, size_t count).
 */
static struct kprobe kp = {
	.symbol_name = "ksys_write"
};

/*
 * The main handler for the sys_write (ksys_write).
 * Called before it is (pre handler) and replaces the buffer in rsi (regs->si) with REPLACE_STR.
 */
static int write_handler(struct kprobe *p, struct pt_regs *regs) {
#ifndef TORTROB_SYSTEM_CHAOS // If this mod enabled, this handler will replace the buffer for all processes!
	struct task_struct *proc = current;

	if (!strcmp(proc->comm, PROC_NAME)) {
#endif
		char *buff = kzalloc((int)regs->dx, GFP_KERNEL); // Allocate the buffer for string.

		if (buff == NULL) {
			printk(KERN_ERR "[tortrob_hijack]: cannot allocate buffer\n");
			return 1;
		}

		 // Copy the value of REPLACE_STR to the buffer, specifying the size regs->dx (count).
		strncpy(buff, REPLACE_STR, (int)regs->dx);
		copy_to_user((void __user *)regs->si, buff, (int)regs->dx); // Dangerous operation.
		kfree(buff);
#ifndef TORTROB_SYSTEM_CHAOS
	}
#endif
	
	return 0;
};

/*
 * Module initialization function, registers kprobe and handles errors.
 */
static int __init tortrob_hijack_init(void) {
	int ret;

	kp.pre_handler = write_handler;

	ret = register_kprobe(&kp);

	if (ret < 0) {
		printk(KERN_ERR "[tortrob_hijack]: cannot register kprobe to %s\n", kp.symbol_name);
		return ret;
	}

	printk(KERN_INFO "[tortrob_hijack]: kprobe to %s successfuly registered\n", kp.symbol_name);

	return 0;
};

/*
 * Module exiting function, unregisters kprobe.
 */
static void __exit tortrob_hijack_exit(void) {
	unregister_kprobe(&kp);

	printk(KERN_INFO "[tortrob_hijack]: kprobe to %s unregistered\n", kp.symbol_name);
};

module_init(tortrob_hijack_init);
module_exit(tortrob_hijack_exit);

MODULE_AUTHOR("Zhora Pompidu");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Hijacking the sys_write.");
