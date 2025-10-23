# Tortrob syscall hijack

A kernel module for Linux 6.16.8 x86-64 that hooks the sys_write() syscall and changes the buffer at the address in rsi to "tortrobu\n".

---

## Warning!
It is strictly not recommended to run this module on a host system, use virtual machines. The possible consequences of running the module on the main OS are listed below.
- Data corruption on the disk (databases, configs, documents)
- File system failure
- Graphical environment malfunction
- Network malfunction

You can view screenshots from the virtual machine (arch linux) in the /examples directory.

---

## How does it works

The module hooks the kernel function ksys_write which is called when the system call sys_write() is made. The code from the Linux kernel is given below

```c
SYSCALL_DEFINE3(write, unsigned int, fd, const char __user *, buf, size_t, count)
{
	return ksys_write(fd, buf, count);
}
```

The module registers kprobe on ksys_write as a pre handler, and processes the request.

```
Without module:

Process -> sys_write(fd, buffer, count) -> ksys_write(fd, buffer, count) -> vfs_write() and other work

With module:

Process -> sys_write(fd, buffer, count) -> module write handler -> ksys_write(fd, "tortrobu\n", count) -> vfs_write() and other work
```
## Build and Run
```bash
$ make
$ sudo insmod tortrob-hijack.ko
```

You can also specify the module settings using the `PROC_NAME` or `TORTROB_SYSTEM_CHAOS` macros. If the `TORTROB_SYSTEM_CHAOS` macro is defined, the write handler will process requests from all processes in the system, and if `PROC_NAME="process name"` is specified, it will only be for this process. The default value of `PROC_NAME` is "top", this value was chosen randomly.

```bash
$ make TORTROB_SYSTEM_CHAOS=1
```
or
```bash
$ make PROC_NAME="process name"
```

### Uninstall
```bash
$ sudo rmmod tortrob-hijack
```

---

## License
This project is licensed under the **GPL License**.

---

## Author
Developed by Vadym Hvas, low-level & tортроб enthusiast🖥️🐂.