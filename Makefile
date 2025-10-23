obj-m += tortrob-hijack.o

ccflags-y += -DPROC_NAME="\"top\""

ifdef TORTROB_SYSTEM_CHAOS
ccflags-y += -DTORTROB_SYSTEM_CHAOS
endif

ifdef PROC_NAME
ccflags-y += -DPROC_NAME=\"$(PROC_NAME)\"
endif

all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules
clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
