/* Copyright (C) Edoardo Mantovani - All Rights Reserved
* Unauthorized copying of this file, via any medium is strictly prohibited
* Proprietary and confidential
*/

#ifndef __LAYER_H__
#define __LAYER_H__

#ifdef _WIN64
#define LINUX_ABI __attribute__((sysv_abi))
#else
#define LINUX_ABI
#endif

#ifdef __linux__
#define _GNU_SOURCE
#include <asm-generic/errno-base.h>
#include <asm-generic/errno.h>
#include <asm-generic/param.h>
#include <sys/syscall.h>
#include <linux/futex.h>
#include <alloca.h>
#include <stdarg.h>
#include <errno.h>
#include <signal.h>
#include <elf.h>
#include <link.h>
#include <fcntl.h>
#include <poll.h>
#include <execinfo.h>
#include <libusb-1.0/libusb.h>
#include <linux/elf-em.h>
#include <linux/udp.h>
#include <linux/in.h>
#include <linux/in6.h>
#include <linux/ip.h>
#include <linux/ipv6.h>
#include <linux/tcp.h>
#include <linux/const.h>
#include <linux/if_ether.h>
#include <linux/wireless.h>
#include <linux/nl80211.h>
#include <linux/swab.h>
#include <linux/types.h>
#include <linux/ethtool.h>
#include <linux/netlink.h>
#include <linux/usb/ch9.h>
#include <pthread.h>
#include <signal.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/random.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/resource.h>
#include <unistd.h>
#include <stdatomic.h>
#include <netinet/ether.h>
#ifndef EXSUL_NO_DWARF
#include <dwarf.h>
#include <libdwarf/libdwarf.h>
#endif
#include <sys/un.h>
#include <sys/socket.h>
#ifdef ENABLE_UNWIND_DEBUGGING
#include <libunwind.h>
#endif
#else
#include <windows.h>
#include <synchapi.h>
#include <stddef.h>
#include <bcrypt.h>
#include <direct.h>
#include <elf.h>
#include <errno.h>
#include <fcntl.h>
#include <io.h>
#include <signal.h>
#include <process.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <sys/mman.h>
#include <linux/const.h>
#include <linux/types.h>
#include <linux/stddef.h>
#include <linux/in6.h>
#include <linux/ip.h>
#include <linux/ipv6.h>
#include <linux/tcp.h>
#include <linux/udp.h>
#include <linux/elf-em.h>
#include <linux/if_ether.h>
#include <linux/nl80211.h>
#include <linux/wireless.h>
#include <linux/ethtool.h>
#include <linux/netlink.h>
#include <linux/usb/ch9.h>
#include <asm-generic/errno-base.h>
#include <asm-generic/errno.h>
#include <asm-generic/param.h>
#ifndef EXSUL_NO_DWARF
#include <dwarf.h>
#include <libdwarf/libdwarf.h>
#endif

#include <libusb-1.0/libusb.h>

typedef off_t loff_t;
#ifndef __cplusplus
#define __struct_group_tag(TAG) TAG
#else
#define __struct_group_tag(TAG)
#endif

#define __struct_group(TAG, NAME, ATTRS, MEMBERS...)                           \
        union {                                                                \
                struct {                                                       \
                        MEMBERS                                                \
                } ATTRS;                                                       \
                struct __struct_group_tag(TAG){MEMBERS} ATTRS NAME;            \
        } ATTRS

/* overwrite the 'pthread_xxx' types with windows based definitions */
typedef int		   pthread_attr_t;
typedef SRWLOCK            pthread_mutex_t;
typedef CONDITION_VARIABLE pthread_cond_t;
typedef HANDLE             pthread_t;
/* 'pthread_condattr_t' hasn't a direct translation, is just an attribute to 'pthread_cond_t' */
typedef int		   pthread_condattr_t;
typedef volatile LONG	   pthread_once_t;

typedef void (*pthread_once_fn)(void);

#define PTHREAD_ONCE_INIT  0
#ifndef SIGKILL
#define SIGKILL 9
#endif
/* for windows also '_UL' and '_ULL' needs to be defined... */
#ifdef __ASSEMBLY__
#define _AC(X,Y)        X
#define _AT(T,X)        X
#else
#define __AC(X,Y)       (X##Y)
#define _AC(X,Y)        __AC(X,Y)
#define _AT(T,X)        ((T)(X))
#endif

#define _UL(x)          (_AC(x, UL))
#define _ULL(x)		(_AC(x, ULL))

#define UL(x) (_UL(x))
#define ULL(x) (_ULL(x))
#define BIT(nr) (UL(1) << (nr))
#define BIT_ULL(nr) (ULL(1) << (nr))

#define BIT_MASK(nr) (UL(1) << ((nr) % BITS_PER_LONG))
#define BIT_WORD(nr) ((nr) / BITS_PER_LONG)
#define BIT_ULL_MASK(nr) (ULL(1) << ((nr) % BITS_PER_LONG_LONG))
#define BIT_ULL_WORD(nr) ((nr) / BITS_PER_LONG_LONG)
#define BITS_PER_BYTE 8
#define BITS_PER_TYPE(type) (sizeof(type) * BITS_PER_BYTE)

#define __always_inline inline
#ifndef NL80211_SCAN_FLAG_RANDOM_ADDR
#define NL80211_SCAN_FLAG_RANDOM_ADDR 1<<3
#endif

#ifdef __TINYC__
#define __ATOMIC_ACQUIRE 2
#define __ATOMIC_RELEASE 3
#define _Atomic(T)                                                             \
        struct {                                                               \
                T volatile __val;                                              \
        }
typedef _Atomic(unsigned int) atomic_uint;
#endif

#endif /* __linux__ */

#if __BYTE_ORDER == __LITTLE_ENDIAN
#include <linux/byteorder/little_endian.h>
#else
#include <linux/byteorder/big_endian.h>
#endif

#if UINTPTR_MAX == 0xffffffff
        #define Elf(field)      Elf32_##field
        #define BITS_PER_LONG   32
        #define RAND_BASE_ADDR  uintptr_t
#elif UINTPTR_MAX == 0xffffffffffffffff
        #define Elf(field)      Elf64_##field
        #define BITS_PER_LONG   64
        #define RAND_BASE_ADDR  uintptr_t
#else
        #error NO UINTPTR???
#endif

#define u8  uint8_t
#define u16 uint16_t
#define u32 uint32_t
#define u64 uint64_t

#define s8  int8_t
#define s16 int16_t
#define s32 int32_t
#define s64 int64_t

#define __u8  u8
#define __u16 u16
#define __u32 u32
#define __u64 u64

#define __s8  s8
#define __s16 s16
#define __s32 s32
#define __s64 s64

#define be8  __be8
#define be16 __be16
#define be32 __be32
#define be64 __be64

#include <utils.h>
#include <jhash.h>
#include <struct_definition.h>

#ifdef TCC_SCRIPTING
#include <libtcc.h>
#endif

/* defines the maximun size of the buffer data which can be transferred from the user to the kernel stub */
#define MAX_DEBUGFS_SIZE		128

/* defines the maximun number of usb devices which can be present in the current kernel module */
#define MAX_USB_DEV_LIST		48

/* diagnostic scan cache used by the userspace mac80211 translation */
#define EXSUL_MAX_SCAN_RESULTS		128
#define EXSUL_MAX_SCAN_SSID_LEN		32

/* fixed capacity for device-managed (devm_*) allocations only */
#define MAX_KMEM_ARRAY_SIZE		36

/* define the number of maximun lkm which can be loaded in memory for one istance of this application */
#define MAX_ALLOCATED_LKM_NUMBER	12

/* size for the sk_buff struct, usually is around 384 bytes */
#define SK_BUFF_STRUCT_SIZE		512

/* size for the 'net_device' struct, usually around 2600 bytes */
#define NET_DEVICE_STRUCT_SIZE		3 * 1024

/* maximun number of files that can be opened by the kernel module */
#define MAX_FILE_IDX			32

/* maximun size of the backtrace, called only in case of crash */
#define BACKTRACE_MAX_DEPTH     	24

/* maximun number of usb endpoints possible */
#define USB_MAX_ENDPOINT_NUM    	30

/* maximun number of tasklets which are spawned at the start of Exsul */
#define MAX_SPAWNED_TASKLETS		2

/* minimun area size for tcc jit */
#define TCC_MINIMUN_AREA_SIZE		512

/* total number of available symbols entries */
#define SYM_ENTRIES			4096

/* length of the firmware file path */
#define FW_PATH_LEN			64

/* path for the firmware files, this will be used mainly in Linux, for Windows expect a local folder */
#define DEFAULT_FW_PATH			"/lib/firmware/"

/* default file name for the dumped pcap file */
#define PCAP_DUMP_DEFAULT_NAME		"exsul_rx_dump.pcap"

/* magic number used for identifying the header of crash dump */
#define DUMP_MAGIC			"DCCCCB"

/* name of the crashdump file */
#define DUMP_FILENAME			"crashreport-%d-%02d-%02d_%02d:%02d:%02d.bin"

/* socket name for the ipc socket used by the standalone ELF */
#define SOCKET_PATH			"/tmp/exsul_socket"

/* size of the socket buffer sent from a client to the ipc server initialized by the standalone ELF */
#define BUFF_SIZE			1024 * 512

/* maximun socket connections that can be accepted by the standalone ELF */
#define MAXIMUN_SOCKET_CONNECTIONS	2

/* maximun scan interval (default to 10 seconds) */
#define WIFI_SCAN_THREAD_INTERVAL       (10 * USEC_PER_SEC)

#define USB_TRANSFER_POOL_SIZE 		128
#define USB_TRANSFER_PREALLOC		64
#define USB_ACTIVE_TRANSFER_MAX		2048
#define USB_EVENT_WAIT_USEC		10000

#define MAX_TCC_RUNTIME_CONTEXTS	4

/* include here the errno.h header data */
#define ERESTARTSYS             512
#define ERESTARTNOINTR          513
#define ERESTARTNOHAND          514     /* restart if no handler.. */
#define ENOIOCTLCMD             515     /* No ioctl command */
#define ERESTART_RESTARTBLOCK   516 /* restart by calling sys_restart_syscall */
#define EPROBE_DEFER            517     /* Driver requests probe retry */
#define EOPENSTALE              518     /* open found a stale dentry */
#define ENOPARAM                519     /* Parameter not supported */

/* Defined for the NFSv3 protocol */
#define EBADHANDLE              521     /* Illegal NFS file handle */
#define ENOTSYNC                522     /* Update synchronization mismatch */
#define EBADCOOKIE              523     /* Cookie is stale */
#define ENOTSUPP                524     /* Operation is not supported */
#define ETOOSMALL               525     /* Buffer or request is too small */
#define ESERVERFAULT            526     /* An untranslatable error occurred */
#define EBADTYPE                527     /* Type not supported by server */
#define EJUKEBOX                528     /* Request initiated, but will not complete before timeout */
#define EIOCBQUEUED             529     /* iocb queued, will get completion event */
#define ERECALLCONFLICT         530     /* conflict with recalled state */
#define ENOGRACE                531     /* NFS file lock reclaim refused */

#define NR_KMALLOC_TYPES	8
#define	NUMA_NO_NODE		(-1)

#define MAX_ERRNO		4095

#define GFP_KERNEL		0
#define GFP_ATOMIC		0
#define __GFP_NOWARN		0
#define __GFP_ZERO		0

#define POISON_POINTER_DELTA	0
#define LIST_POISON1		((void *) 0x100 + POISON_POINTER_DELTA)
#define LIST_POISON2		((void *) 0x122 + POISON_POINTER_DELTA)

#define L1_CACHE_SHIFT		5
#define L1_CACHE_BYTES		(1 << L1_CACHE_SHIFT)

#define PAGE_SIZE		4096
#define SMP_CACHE_BYTES		L1_CACHE_BYTES
#define L1_CACHE_ALIGN(x)	__ALIGN_KERNEL(x, L1_CACHE_BYTES)

#define WHITEOUT_MODE		0
#define WHITEOUT_DEV		0

#define NOTIFY_DONE		0x0000		/* Don't care */
#define NOTIFY_OK		0x0001		/* Suits me */
#define NOTIFY_STOP_MASK	0x8000		/* Don't call further */
#define NOTIFY_BAD		(NOTIFY_STOP_MASK|0x0002) /* Bad/Veto action */
/*
 * Clean way to return from the notifier and stop further calls.
 */
#define NOTIFY_STOP		(NOTIFY_OK|NOTIFY_STOP_MASK)

#define CSUM_MANGLED_0		((__force __sum16)0xffff)
#define TIMER_CPUMASK		0x0003FFFF
#define TIMER_MIGRATING		0x00040000
#define TIMER_BASEMASK		(TIMER_CPUMASK | TIMER_MIGRATING)
#define TIMER_DEFERRABLE	0x00080000
#define TIMER_PINNED		0x00100000
#define TIMER_IRQSAFE		0x00200000
#define TIMER_INIT_FLAGS	(TIMER_DEFERRABLE | TIMER_PINNED | TIMER_IRQSAFE)
#define TIMER_ARRAYSHIFT	22
#define TIMER_ARRAYMASK		0xFFC00000

#define WORK_STRUCT_FLAG_MASK	0xFUL
#define WORK_STRUCT_PENDING	0x1UL
#define WORK_STRUCT_RUNNING	0x2UL
#define WORK_STRUCT_DELAYED	0x4UL

#define WQ_FLAG_EXCLUSIVE	0x01
#define WQ_FLAG_WOKEN		0x02
#define WQ_FLAG_CUSTOM		0x04
#define WQ_FLAG_DONE		0x08
#define WQ_FLAG_PRIORITY	0x10
#define TASK_RUNNING		0x00000000
#define TASK_INTERRUPTIBLE	0x00000001
#define TASK_UNINTERRUPTIBLE	0x00000002
#define TASK_NORMAL		(TASK_INTERRUPTIBLE | TASK_UNINTERRUPTIBLE)

/* for knowing the vid/pid of the usb device associated to a loaded lkm, we can read the data pointed by the symbol 'usb_device_id' */
#define USB_TABLE_SYM_NAME	"__mod_device_table__"

#define MAX_DRIVER_TO_USERSPACE_IO_SIZE	256
#define MAX_USERSPACE_TO_DRIVER_IO_SIZE	256

#define SZ_1M				0x00100000
#define SZ_2M				0x00200000
#define SZ_3M				0x00300000
#define SZ_4M				0x00400000
#define SZ_6M				0x00600000
#define SZ_8M				0x00800000
#define SZ_12M				0x00c00000
#define SZ_16M				0x01000000
#define SZ_18M				0x01200000
#define SZ_24M				0x01800000
#define SZ_32M				0x02000000
#define SZ_64M				0x04000000
#define SZ_128M				0x08000000
#define SZ_256M				0x10000000
#define SZ_512M				0x20000000
#define SZ_1G				0x40000000
#define SZ_2G				0x80000000
#define SZ_4G				_AC(0x100000000, ULL)
#define SZ_8G				_AC(0x200000000, ULL)
#define SZ_16G				_AC(0x400000000, ULL)
#define SZ_32G				_AC(0x800000000, ULL)
#define SZ_64G				_AC(0x1000000000, ULL)
#define SZ_128G				_AC(0x2000000000, ULL)
#define SZ_256G				_AC(0x4000000000, ULL)
#define SZ_512G				_AC(0x8000000000, ULL)

#define SZ_1T				_AC(0x10000000000, ULL)
#define SZ_2T				_AC(0x20000000000, ULL)
#define SZ_4T				_AC(0x40000000000, ULL)
#define SZ_8T				_AC(0x80000000000, ULL)
#define SZ_16T				_AC(0x100000000000, ULL)
#define SZ_32T				_AC(0x200000000000, ULL)
#define SZ_64T				_AC(0x400000000000, ULL)
#define SZ_128T				_AC(0x800000000000, ULL)

/* macro used for getting the current '__task_struct' */
#define current (current_thread_info())

/* macros used for waking up a task */
#define wake_up(x)                      __wake_up(x, TASK_NORMAL, 1, NULL)
#define wake_up_nr(x, nr)               __wake_up(x, TASK_NORMAL, nr, NULL)
#define wake_up_all(x)                  __wake_up(x, TASK_NORMAL, 0, NULL)
#define wake_up_locked(x)               __wake_up_locked((x), TASK_NORMAL, 1)
#define wake_up_all_locked(x)           __wake_up_locked((x), TASK_NORMAL, 0)
#define wake_up_sync(x)                 __wake_up_sync(x, TASK_NORMAL)

#define wake_up_interruptible(x)        __wake_up(x, TASK_INTERRUPTIBLE, 1, NULL)
#define wake_up_interruptible_nr(x, nr) __wake_up(x, TASK_INTERRUPTIBLE, nr, NULL)
#define wake_up_interruptible_all(x)    __wake_up(x, TASK_INTERRUPTIBLE, 0, NULL)
#define wake_up_interruptible_sync(x)   __wake_up_sync((x), TASK_INTERRUPTIBLE)

/* mantain the algorithmic implementations of the crc32 little/big endian*/
#define crc32_le_arch			crc32_le_base
#define crc32_be_arch			crc32_be_base
#define crc32c_arch			crc32c_base

#define spinlock_t			pthread_mutex_t

/*
 * The values are arbitrary as long as they can't be confused with
 * a pointer, but small integers make for the smallest compare
 * instructions.
 */
#define SWAP_WORDS_64 (swap_r_func_t)0
#define SWAP_WORDS_32 (swap_r_func_t)1
#define SWAP_BYTES    (swap_r_func_t)2
#define SWAP_WRAPPER  (swap_r_func_t)3

#define _CMP_WRAPPER  ((cmp_r_func_t)0L)

/* sections for the crashdump */
enum {
	CRASH_SECTION_SYMBOL_TABLE,
	/* ... */
	CRASH_SECTION_MAX,
};

/* memory allocation type for the generic list used for tracking the allocated memory */
enum {
	ALLOCATION_TYPE_MMAP,
	ALLOCATION_TYPE_MALLOC, /* used only for the kernel module segments in memory */

	ALLOCATION_TYPE_MAX,
};

enum {
	DUMP_PREFIX_NONE,
	DUMP_PREFIX_ADDRESS,
	DUMP_PREFIX_OFFSET
};

/* values associated with 'ieee80211_ops' callback invocations */
enum fast_run_ops {
	/* ieee80211 callbacks code */
	IEEE80211_START,
	IEEE80211_STOP,
	IEEE80211_SUSPEND,
	IEEE80211_ADD_INTERFACE,
	IEEE80211_REMOVE_INTERFACE,
	IEEE80211_CONFIG,
	IEEE80211_CONFIGURE_FILTER,
	IEEE80211_HW_SCAN,
	IEEE80211_CANCEL_HW_SCAN,
	IEEE80211_START_AP,
	IEEE80211_STOP_AP,
	IEEE80211_MONITOR,

	/* cfg80211 callbacks enum */
	NDO_INIT,
	NDO_UNINIT,
	NDO_OPEN,
	NDO_STOP,
	NDO_VALIDATE_ADDR,
	NDO_SET_RX_MODE,
	CFG80211_SCAN,
	CFG80211_ABORT_SCAN,
	CFG80211_ADD_INTERFACE,
	CFG80211_CHANGE_INTERFACE,
	CFG80211_DELETE_INTERFACE,
	CFG80211_START_AP,
	CFG80211_STOP_AP,
	CFG80211_AUTH,
	CFG80211_ASSOC,
	CFG80211_DEAUTH,
	CFG80211_DISASSOC,
	CFG80211_CONNECT,
	CFG80211_GET_TX_POWER,
	CFG80211_SET_TX_POWER,

	/* bluetooth operations */
	HCI_START_SCAN,
	HCI_STOP_SCAN,
	HCI_CONNECT,
	HCI_DISCONNECT,
	HCI_CHANGE_ADDR,
	HCI_SET_LINK_ENC,
	HCI_ACCEPT_CONN_REQ,
	HCI_REJECT_CONN_REQ,
	HCI_SET_MONITOR_MODE,
	HCI_READ_REMOTE_FEATURES,
	HCI_READ_EXT_REMOTE_FEATURES,
	HCI_READ_REMOVE_FW_VERSION,
};

/* ktime_t based interfaces */
enum tk_offsets {
	TK_OFFS_REAL,
	TK_OFFS_BOOT,
	TK_OFFS_TAI,
	TK_OFFS_MAX,
};

/*
 * enum probe_type - device driver probe type to try
 *	Device drivers may opt in for special handling of their
 *	respective probe routines. This tells the core what to
 *	expect and prefer.
 *
 * @PROBE_DEFAULT_STRATEGY: Used by drivers that work equally well
 *	whether probed synchronously or asynchronously.
 * @PROBE_PREFER_ASYNCHRONOUS: Drivers for "slow" devices which
 *	probing order is not essential for booting the system may
 *	opt into executing their probes asynchronously.
 * @PROBE_FORCE_SYNCHRONOUS: Use this to annotate drivers that need
 *	their probe routines to run synchronously with driver and
 *	device registration (with the exception of -EPROBE_DEFER
 *	handling - re-probing always ends up being done asynchronously).
 *
 * Note that the end goal is to switch the kernel to use asynchronous
 * probing by default, so annotating drivers with
 * %PROBE_PREFER_ASYNCHRONOUS is a temporary measure that allows us
 * to speed up boot process while we are validating the rest of the
 * drivers.
 */
enum probe_type {
	PROBE_DEFAULT_STRATEGY,
	PROBE_PREFER_ASYNCHRONOUS,
	PROBE_FORCE_SYNCHRONOUS,
};

/*
 * Workqueue flags and constants.  For details, please refer to
 * Documentation/core-api/workqueue.rst.
 */
enum wq_flags {
	WQ_BH			= 1 << 0, /* execute in bottom half (softirq) context */
	WQ_UNBOUND		= 1 << 1, /* not bound to any cpu */
	WQ_FREEZABLE		= 1 << 2, /* freeze during suspend */
	WQ_MEM_RECLAIM		= 1 << 3, /* may be used for memory reclaim */
	WQ_HIGHPRI		= 1 << 4, /* high priority */
	WQ_CPU_INTENSIVE	= 1 << 5, /* cpu intensive workqueue */
	WQ_SYSFS		= 1 << 6, /* visible in sysfs, see workqueue_sysfs_register() */

	/*
	 * Per-cpu workqueues are generally preferred because they tend to
	 * show better performance thanks to cache locality.  Per-cpu
	 * workqueues exclude the scheduler from choosing the CPU to
	 * execute the worker threads, which has an unfortunate side effect
	 * of increasing power consumption.
	 *
	 * The scheduler considers a CPU idle if it doesn't have any task
	 * to execute and tries to keep idle cores idle to conserve power;
	 * however, for example, a per-cpu work item scheduled from an
	 * interrupt handler on an idle CPU will force the scheduler to
	 * execute the work item on that CPU breaking the idleness, which in
	 * turn may lead to more scheduling choices which are sub-optimal
	 * in terms of power consumption.
	 *
	 * Workqueues marked with WQ_POWER_EFFICIENT are per-cpu by default
	 * but become unbound if workqueue.power_efficient kernel param is
	 * specified.  Per-cpu workqueues which are identified to
	 * contribute significantly to power-consumption are identified and
	 * marked with this flag and enabling the power_efficient mode
	 * leads to noticeable power saving at the cost of small
	 * performance disadvantage.
	 *
	 * http://thread.gmane.org/gmane.linux.kernel/1480396
	 */
	WQ_POWER_EFFICIENT	= 1 << 7,
	WQ_PERCPU		= 1 << 8, /* bound to a specific cpu */

	__WQ_DESTROYING		= 1 << 15, /* internal: workqueue is destroying */
	__WQ_DRAINING		= 1 << 16, /* internal: workqueue is draining */
	__WQ_ORDERED		= 1 << 17, /* internal: workqueue is ordered */
	__WQ_LEGACY		= 1 << 18, /* internal: create*_workqueue() */

	/* BH wq only allows the following flags */
	__WQ_BH_ALLOWS		= WQ_BH | WQ_HIGHPRI | WQ_PERCPU,
};

enum {
	TASKLET_STATE_SCHED,	/* Tasklet is scheduled for execution */
	TASKLET_STATE_RUN,	/* Tasklet is running (SMP only) */
	TASKLET_STATE_KILL,	/* Tasklet is killed */
};

enum dma_data_direction {
	DMA_BIDIRECTIONAL = 0,
	DMA_TO_DEVICE = 1,
	DMA_FROM_DEVICE = 2,
	DMA_NONE = 3,
};

enum mod_mem_type {
        MOD_TEXT                = 0,
        MOD_DATA                = 1,
        MOD_RODATA              = 2,
        MOD_RO_AFTER_INIT       = 3,
        MOD_INIT_TEXT           = 4,
        MOD_INIT_DATA           = 5,
        MOD_INIT_RODATA         = 6,

        MOD_MEM_NUM_TYPES       = 7,
        MOD_INVALID             = -1,
};

enum insn_mode {
        INSN_MODE_32,
        INSN_MODE_64,
        INSN_MODE_KERN,
        INSN_NUM_MODES,
};

enum module_state {
        MODULE_STATE_LIVE,
        MODULE_STATE_COMING,
        MODULE_STATE_GOING,
        MODULE_STATE_UNFORMED,
};

/*
 * Flags available for kernel_param_ops
 *
 * NOARG - the parameter allows for no argument (foo instead of foo=1)
 */
enum {
	KERNEL_PARAM_OPS_FL_NOARG = (1 << 0)
};

/*
 * enum irqreturn - irqreturn type values
 * @IRQ_NONE:		interrupt was not from this device or was not handled
 * @IRQ_HANDLED:	interrupt was handled by this device
 * @IRQ_WAKE_THREAD:	handler requests to wake the handler thread
 */
enum irqreturn {
	IRQ_NONE		= (0 << 0),
	IRQ_HANDLED		= (1 << 0),
	IRQ_WAKE_THREAD		= (1 << 1),
};

/* Flags for eventfd.  */
enum {
	EFD_SEMAPHORE = 00000001,
	#define EFD_SEMAPHORE EFD_SEMAPHORE
	EFD_CLOEXEC = 02000000,
	#define EFD_CLOEXEC EFD_CLOEXEC
	EFD_NONBLOCK = 00004000
	#define EFD_NONBLOCK EFD_NONBLOCK
};

enum dmi_device_type {
	DMI_DEV_TYPE_ANY = 0,
	DMI_DEV_TYPE_OTHER,
	DMI_DEV_TYPE_UNKNOWN,
	DMI_DEV_TYPE_VIDEO,
	DMI_DEV_TYPE_SCSI,
	DMI_DEV_TYPE_ETHERNET,
	DMI_DEV_TYPE_TOKENRING,
	DMI_DEV_TYPE_SOUND,
	DMI_DEV_TYPE_PATA,
	DMI_DEV_TYPE_SATA,
	DMI_DEV_TYPE_SAS,
	DMI_DEV_TYPE_IPMI = -1,
	DMI_DEV_TYPE_OEM_STRING = -2,
	DMI_DEV_TYPE_DEV_ONBOARD = -3,
	DMI_DEV_TYPE_DEV_SLOT = -4,
};

enum dmi_entry_type {
	DMI_ENTRY_BIOS = 0,
	DMI_ENTRY_SYSTEM,
	DMI_ENTRY_BASEBOARD,
	DMI_ENTRY_CHASSIS,
	DMI_ENTRY_PROCESSOR,
	DMI_ENTRY_MEM_CONTROLLER,
	DMI_ENTRY_MEM_MODULE,
	DMI_ENTRY_CACHE,
	DMI_ENTRY_PORT_CONNECTOR,
	DMI_ENTRY_SYSTEM_SLOT,
	DMI_ENTRY_ONBOARD_DEVICE,
	DMI_ENTRY_OEMSTRINGS,
	DMI_ENTRY_SYSCONF,
	DMI_ENTRY_BIOS_LANG,
	DMI_ENTRY_GROUP_ASSOC,
	DMI_ENTRY_SYSTEM_EVENT_LOG,
	DMI_ENTRY_PHYS_MEM_ARRAY,
	DMI_ENTRY_MEM_DEVICE,
	DMI_ENTRY_32_MEM_ERROR,
	DMI_ENTRY_MEM_ARRAY_MAPPED_ADDR,
	DMI_ENTRY_MEM_DEV_MAPPED_ADDR,
	DMI_ENTRY_BUILTIN_POINTING_DEV,
	DMI_ENTRY_PORTABLE_BATTERY,
	DMI_ENTRY_SYSTEM_RESET,
	DMI_ENTRY_HW_SECURITY,
	DMI_ENTRY_SYSTEM_POWER_CONTROLS,
	DMI_ENTRY_VOLTAGE_PROBE,
	DMI_ENTRY_COOLING_DEV,
	DMI_ENTRY_TEMP_PROBE,
	DMI_ENTRY_ELECTRICAL_CURRENT_PROBE,
	DMI_ENTRY_OOB_REMOTE_ACCESS,
	DMI_ENTRY_BIS_ENTRY,
	DMI_ENTRY_SYSTEM_BOOT,
	DMI_ENTRY_64_MEM_ERROR,
	DMI_ENTRY_MGMT_DEV,
	DMI_ENTRY_MGMT_DEV_COMPONENT,
	DMI_ENTRY_MGMT_DEV_THRES,
	DMI_ENTRY_MEM_CHANNEL,
	DMI_ENTRY_IPMI_DEV,
	DMI_ENTRY_SYS_POWER_SUPPLY,
	DMI_ENTRY_ADDITIONAL,
	DMI_ENTRY_ONBOARD_DEV_EXT,
	DMI_ENTRY_MGMT_CONTROLLER_HOST,
	DMI_ENTRY_TPM_DEVICE,
	DMI_ENTRY_PROCESSOR_ADDITIONAL,
	DMI_ENTRY_FIRMWARE_INVENTORY,
	DMI_ENTRY_STRING_PROPERTY,
	DMI_ENTRY_INACTIVE = 126,
	DMI_ENTRY_END_OF_TABLE = 127,
};

enum dmi_field {
	DMI_NONE,
	DMI_BIOS_VENDOR,
	DMI_BIOS_VERSION,
	DMI_BIOS_DATE,
	DMI_BIOS_RELEASE,
	DMI_EC_FIRMWARE_RELEASE,
	DMI_SYS_VENDOR,
	DMI_PRODUCT_NAME,
	DMI_PRODUCT_VERSION,
	DMI_PRODUCT_SERIAL,
	DMI_PRODUCT_UUID,
	DMI_PRODUCT_SKU,
	DMI_PRODUCT_FAMILY,
	DMI_BOARD_VENDOR,
	DMI_BOARD_NAME,
	DMI_BOARD_VERSION,
	DMI_BOARD_SERIAL,
	DMI_BOARD_ASSET_TAG,
	DMI_CHASSIS_VENDOR,
	DMI_CHASSIS_TYPE,
	DMI_CHASSIS_VERSION,
	DMI_CHASSIS_SERIAL,
	DMI_CHASSIS_ASSET_TAG,
	DMI_STRING_MAX,
	DMI_OEM_STRING,	/* special case - will not be in dmi_ident */
};

/* callbacks used in the 'work_struct' */
typedef void (*work_func_t)(struct work_struct *work);

/* unused function callback used in IRQ context with sdio/pcie devices */
typedef enum irqreturn irqreturn_t;
typedef irqreturn_t (*irq_handler_t)(int, void *);

/* function pointer used for the sort function */
typedef void (*swap_r_func_t)(void *a, void *b, int size, const void *priv);
typedef void (*swap_func_t)(void *a, void *b, int size);

typedef int (*cmp_r_func_t)(const void *a, const void *b, const void *priv);
typedef int (*cmp_func_t)(const void *a, const void *b);

typedef unsigned long __bitwise netmem_ref;

struct wait_queue_entry;
typedef int (*wait_queue_func_t)(struct wait_queue_entry *wq_entry, unsigned mode, int flags, void *key);

struct wait_queue_head;
typedef struct wait_queue_head wait_queue_head_t;

struct va_format {
	const char *fmt;
	va_list *va;
};

typedef struct {
	void *cache_ptr;
	char _pad[128];
} _kmalloc_cache_row_t;

typedef struct {
	int counter;
} atomic_t;

struct list_head {
        struct list_head *next;
        struct list_head *prev;
};

struct hlist_head {
	struct hlist_node *first;
};

struct hlist_node {
	struct hlist_node *next;
	struct hlist_node **pprev;
};

/* implement mutex too as shown in the kernel headers */
struct optimistic_spin_queue {
	/*
	 * Stores an encoded value of the CPU # of the tail node in the queue.
	 * If the queue is empty, then it's set to OSQ_UNLOCKED_VAL.
	 */
	atomic_t tail;
};

/*
 * Simple, straightforward mutexes with strict semantics:
 *
 * - only one task can hold the mutex at a time
 * - only the owner can unlock the mutex
 * - multiple unlocks are not permitted
 * - recursive locking is not permitted
 * - a mutex object must be initialized via the API
 * - a mutex object must not be initialized via memset or copying
 * - task may not exit with mutex held
 * - memory areas where held locks reside must not be freed
 * - held mutexes must not be reinitialized
 * - mutexes may not be used in hardware or software interrupt
 *   contexts such as tasklets and timers
 *
 * These semantics are fully enforced when DEBUG_MUTEXES is
 * enabled. Furthermore, besides enforcing the above rules, the mutex
 * debugging code also implements a number of additional features
 * that make lock debugging easier and faster:
 *
 * - uses symbolic names of mutexes, whenever they are printed in debug output
 * - point-of-acquire tracking, symbolic lookup of function names
 * - list of all locks held in the system, printout of them
 * - owner tracking
 * - detects self-recursing locks and prints out all relevant info
 * - detects multi-task circular deadlocks and prints out all affected
 *   locks and tasks (and only those tasks)
 */
struct mutex {
	atomic_long		owner;
	/* always consider a spinlock_t as an unsigned integer of 32 bits */
	u32			wait_lock;
	struct optimistic_spin_queue osq; /* Spinner MCS lock */
	struct list_head	wait_list;

};

struct kobject {
	const char		*name;
	struct list_head	entry;
	struct kobject		*parent;
	struct kset		*kset;
	const struct kobj_type	*ktype;
	struct kernfs_node	*sd; /* sysfs directory entry */
	struct kref		kref;

	unsigned int state_initialized:1;
	unsigned int state_in_sysfs:1;
	unsigned int state_add_uevent_sent:1;
	unsigned int state_remove_uevent_sent:1;
	unsigned int uevent_suppress:1;

	/* 'CONFIG_DEBUG_KOBJECT_RELEASE' usually isn't enabled in most kernels... */
	#ifdef CONFIG_DEBUG_KOBJECT_RELEASE
	struct delayed_work	release;
	#endif
};

/* use this trick for bypassing the 'struct device' not implemented limitation, should work for every kernel after 5.4 */
struct device {
	struct kobject		 kobj;
	struct device		*parent;
};

struct kobj_type {
	void (*release)(struct kobject *kobj);
	const struct sysfs_ops *sysfs_ops;
	struct attribute **default_attrs;
	const struct kobj_ns_type_operations *(*child_ns_type)(struct kobject *kobj);
	const void *(*namespace)(struct kobject *kobj);
	void (*get_ownership)(struct kobject *kobj, int *uid, int *gid);
};

struct notifier_block {
	int (*notifier_call)(struct notifier_block *nb, unsigned long action, void *data);
	struct notifier_block *next;
	int priority;
};

struct cdev {
	struct kobject kobj;
	struct module *owner;
	const struct file_operations *ops;
	struct list_head list;
	u32 dev;
	unsigned int count;
};

struct usb_dev_tuple {
	__u16 usb_pid;
	__u16 usb_vid;
	bool is_used;
};

/*
 * Meta data about the request passed to the iw_handler.
 * Most handlers can safely ignore what's in there.
 * The 'cmd' field might come handy if you want to use the same handler
 * for multiple command...
 * This struct is also my long term insurance. I can add new fields here
 * without breaking the prototype of iw_handler...
 */
struct iw_request_info {
        __u16           cmd;            /* Wireless Extension command */
        __u16           flags;          /* More to come ;-) */
};

/* a single wait-queue entry structure: */
struct wait_queue_entry {
	unsigned int flags;
	void *private;
	wait_queue_func_t func;
	struct list_head entry;
};

struct swait_queue_head {
	u32			lock;
	struct list_head	task_list;
};

/* custom __task_struct, this can be possible to use because the kernel programming style uses those structs as opaque objects */
struct __task_struct {
	pthread_t tid;			/* pthread id associated with the __task_struct, this is used for the coordination between the pthread and the kthread_xx API */
	pthread_mutex_t lock;		/* lock variable used for concurrency */
	pthread_cond_t  cond;		/* condition variable used for the thread synchronization */

	atomic_int  __state;		/* task_state, used for declaring if a task is running or not */
	atomic_bool started;		/* emulate "stopped state" until wake_up_process() */
	atomic_bool should_stop;	/* used for indicating that the pthread had been killed or is almost killed */

	int (*threadfn)(void *data);	/* pthread callback */
	void *data;			/* pthread callback arg */

	int exit_code;			/* exit code of the pthread callback */
	char name[64];			/* thread name */
};

struct wait_queue_head {
	int32_t			lock;
	struct list_head	head;
};

struct completion {
        atomic_int done;
        wait_queue_head_t wait;
};

struct timer_list {
	struct hlist_node	entry;
	unsigned long		expires;
	void			(*function)(struct timer_list *);
	u32			flags;
};

struct timespec64 {
	s64	tv_sec;	 /* seconds */
	long	tv_nsec; /* nanoseconds */
};

struct rb_node {
	unsigned long  __rb_parent_color;
	struct rb_node *rb_right;
	struct rb_node *rb_left;
} __attribute__((aligned(sizeof(long)))); /* The alignment might seem pointless, but allegedly CRIS needs it */

struct rb_root {
	struct rb_node *rb_node;
};

/*
 * Leftmost-cached rbtrees.
 *
 * We do not cache the rightmost node based on footprint
 * size vs number of potential users that could benefit
 * from O(1) rb_last(). Just not worth it, users that want
 * this feature can always implement the logic explicitly.
 * Furthermore, users that want to cache both pointers may
 * find it a bit asymmetric, but that's ok.
 */
struct rb_root_cached {
	struct rb_root rb_root;
	struct rb_node *rb_leftmost;
};

/*
 * struct callback_head - callback structure for use with RCU and task_work
 * @next: next update requests in a list
 * @func: actual update function to call after the grace period.
 *
 * The struct is aligned to size of pointer. On most architectures it happens
 * naturally due ABI requirements, but some architectures (like CRIS) have
 * weird ABI and we need to ask it explicitly.
 *
 * The alignment is required to guarantee that bit 0 of @next will be
 * clear under normal conditions -- as long as we use call_rcu() or
 * call_srcu() to queue the callback.
 *
 * This guarantee is important for few reasons:
 *  - future call_rcu_lazy() will make use of lower bits in the pointer;
 *  - the structure shares storage space in struct page with @compound_head,
 *    which encode PageTail() in bit 0. The guarantee is needed to avoid
 *    false-positive PageTail().
 */
struct callback_head {
	struct callback_head *next;
	void (*func)(struct callback_head *head);
} __attribute__((aligned(sizeof(void *))));
#define rcu_head callback_head

struct work_struct {
	atomic_long data;
	struct list_head entry;
	work_func_t func;
};

struct delayed_work {
	struct work_struct work;
	struct timespec expires;
};

struct workqueue_struct {
	char name[64];

	pthread_mutex_t lock;
	pthread_cond_t  cond;
	clockid_t clock_id;

	struct list_head work_list;
	struct list_head delayed_list;

	int stop;
	int nr_active;

	pthread_t thread;
};

/*
 * struct wakeup_source - Representation of wakeup sources
 *
 * @name: Name of the wakeup source
 * @id: Wakeup source id
 * @entry: Wakeup source list entry
 * @lock: Wakeup source lock
 * @wakeirq: Optional device specific wakeirq
 * @timer: Wakeup timer list
 * @timer_expires: Wakeup timer expiration
 * @total_time: Total time this wakeup source has been active.
 * @max_time: Maximum time this wakeup source has been continuously active.
 * @last_time: Monotonic clock when the wakeup source's was touched last time.
 * @prevent_sleep_time: Total time this source has been preventing autosleep.
 * @event_count: Number of signaled wakeup events.
 * @active_count: Number of times the wakeup source was activated.
 * @relax_count: Number of times the wakeup source was deactivated.
 * @expire_count: Number of times the wakeup source's timeout has expired.
 * @wakeup_count: Number of times the wakeup source might abort suspend.
 * @dev: Struct device for sysfs statistics about the wakeup source.
 * @active: Status of the wakeup source.
 * @autosleep_enabled: Autosleep is active, so update @prevent_sleep_time.
 */
struct wakeup_source {
	const char *name;
	int id;
	struct list_head entry;
	u32 lock;
	struct wake_irq	*wakeirq;
	struct timer_list timer;
	unsigned long timer_expires;
	ktime_t total_time;
	ktime_t max_time;
	ktime_t last_time;
	ktime_t start_prevent_time;
	ktime_t prevent_sleep_time;
	unsigned long event_count;
	unsigned long active_count;
	unsigned long relax_count;
	unsigned long expire_count;
	unsigned long wakeup_count;
	struct device *dev;
	bool active:1;
	bool autosleep_enabled:1;
};

/* Tasklets --- multithreaded analogue of BHs.

   This API is deprecated. Please consider using threaded IRQs instead:
   https://lore.kernel.org/lkml/20200716081538.2sivhkj4hcyrusem@linutronix.de

   Main feature differing them of generic softirqs: tasklet
   is running only on one CPU simultaneously.

   Main feature differing them of BHs: different tasklets
   may be run simultaneously on different CPUs.

   Properties:
   * If tasklet_schedule() is called, then tasklet is guaranteed
     to be executed on some cpu at least once after this.
   * If the tasklet is already scheduled, but its execution is still not
     started, it will be executed only once.
   * If this tasklet is already running on another CPU (or schedule is called
     from tasklet itself), it is rescheduled for later.
   * Tasklet is strictly serialized wrt itself, but not
     wrt another tasklets. If client needs some intertask synchronization,
     he makes it with spinlocks.
 */

struct tasklet_struct {
	struct tasklet_struct *next;
	unsigned long state;
	atomic_t count;
	bool use_callback;
	union {
		void (*func)(unsigned long data);
		void (*callback)(struct tasklet_struct *t);
	};
	unsigned long data;
};

/* this represent the global tasklet queue */
struct tasklet_head {
	struct tasklet_struct *head;
	struct tasklet_struct **tail;
};

struct load_info {
	const char *name;
	struct module *mod;
	Elf(Ehdr) *hdr;
	unsigned long len;
	Elf(Shdr) *sechdrs;
	char *secstrings;
	char *strtab;
	unsigned long symoffs;
	unsigned long stroffs;
	unsigned long init_typeoffs;
	unsigned long core_typeoffs;
	bool sig_ok;
	unsigned long mod_kallsyms_init_off;
	struct {
		unsigned int sym;
		unsigned int str;
		unsigned int mod;
		unsigned int vers;
		unsigned int info;
		unsigned int pcpu;
	} index;
};

struct kernel_symbol {
	#ifdef CONFIG_HAVE_ARCH_PREL32_RELOCATIONS
	int value_offset;
	int name_offset;
	int namespace_offset;
	#else
	unsigned long value;
	const char *name;
	const char *namespace;
	#endif
};

struct kernel_param {
	const char *name;
	struct module *mod;
	const struct kernel_param_ops *ops;
	const u16 perm;
	s8 level;
	u8 flags;
	union {
		void *arg;
		const struct kparam_string *str;
		const struct kparam_array *arr;
	};
};

struct firmware {
	size_t size;
	const u8 *data;

	/* firmware loader private fields */
	void *priv;
};

struct kernel_param_ops {
	/* How the ops should behave */
	unsigned int flags;
	/* Returns 0, or -errno.  arg is in kp->arg. */
	int (*set)(const char *val, const struct kernel_param *kp);
	/* Returns length written or -errno.  Buffer is 4k (ie. be short!) */
	int (*get)(char *buffer, const struct kernel_param *kp);
	/* Optional function to free kp->arg when module unloaded. */
	void (*free)(void *arg);
};

struct seq_operations {
	void *(*start) (struct seq_file *m, int *pos);
	void (*stop) (struct seq_file *m, void *v);
	void *(*next) (struct seq_file *m, void *v, int *pos);
	int (*show) (struct seq_file *m, void *v);
};

struct seq_file {
	char *buf;
	size_t size;
	size_t from;
	size_t count;
	size_t pad_until;
	int index;
	int read_pos;
	pthread_mutex_t lock;
	const struct seq_operations *op;
	int poll_event;
	const struct file *file;
	void *private;
};

struct seq_list {
	int seq_list_entries;
	struct seq_file *next;
	struct seq_file *prev;
};

struct module_memory {
	void *base;
	bool is_rox;
	unsigned int size;
};

struct mod_kallsyms {
	Elf(Sym) *symtab;
	unsigned int num_symtab;
	char *strtab;
	char *typetab;
};

struct internal_cb_table {
	unsigned char function_name[42];
	void *function_ptr;
	/* new update: add also the size of the symbol, useful for some operations at runtime */
	u16 function_size;
};

/* the 'device_driver' struct is defined inside the virtual struct generator at runtime, this is used just for 'usb_driver' */
struct device_driver {
	const char *name;
	const struct bus_type *bus;

	struct module *owner;
	const char *mod_name;	/* used for built-in modules */

	bool suppress_bind_attrs;	/* disables bind/unbind via sysfs */
	enum probe_type probe_type;

	const struct of_device_id *of_match_table;
	const struct acpi_device_id *acpi_match_table;

	int (*probe) (struct device *dev);
	void (*sync_state)(struct device *dev);
	int (*remove) (struct device *dev);
	void (*shutdown) (struct device *dev);
	int (*suspend) (struct device *dev, int state);
	int (*resume) (struct device *dev);
	const struct attribute_group **groups;
	const struct attribute_group **dev_groups;

	/* ... */
};

/* even if the DMI informations cannot be accessed from the userspace without any root permissions, I want to still have an API which support them */
struct dmi_strmatch {
	unsigned char slot:7;
	unsigned char exact_match:1;
	char substr[79];
};

struct dmi_system_id {
	int (*callback)(const struct dmi_system_id *);
	const char *ident;
	struct dmi_strmatch matches[4];
	void *driver_data;
};

struct dmi_device {
	struct list_head list;
	int type;
	const char *name;
	void *device_data;	/* Type specific data */
};

struct module_controller;
extern struct module_controller director;
/* put here the typedefs for the pcie layer */
#if defined(_WIN64) || defined(__x86_64__) || defined(__aarch64__) || defined(_M_ARM64)
typedef u64 dma_addr_t;
typedef u64 phys_addr_t;
typedef u64 pci_bus_addr_t;
#else
typedef u32 dma_addr_t;
typedef u32 phys_addr_t;
typedef u32 pci_bus_addr_t;
#endif
typedef int pci_power_t;
typedef phys_addr_t resource_size_t;
typedef phys_addr_t resource_size_t;
typedef unsigned int pcie_reset_state_t;
typedef unsigned int pci_channel_state_t;
struct wait_bit_key {
	unsigned long *flags;
	int bit_nr;
	unsigned long timeout;
};
typedef int wait_bit_action_f(struct wait_bit_key *key, int mode);
#include <prototypes.h>

/* defines pthread functions for Windows below */
#ifdef _WIN64

#define __ALIGN_KERNEL(x, a)		__ALIGN_KERNEL_MASK(x, (__typeof__(x))(a) - 1)
#define __ALIGN_KERNEL_MASK(x, mask)	(((x) + (mask)) & ~(mask))

#ifdef __USE_FILE_OFFSET64
#define DWORD_HI(x) (x >> 32)
#define DWORD_LO(x) ((x) & 0xffffffff)
#else
#define DWORD_HI(x) (0)
#define DWORD_LO(x) (x)
#endif

/* taken from 'https://github.com/m-labs/uclibc-lm32/blob/master/utils/mmap-windows.c' */
static void *mmap(void *start, size_t length, int prot, int flags, int fd, off_t offset){
	void *ret = NULL;

	if (prot & ~(PROT_READ | PROT_WRITE | PROT_EXEC)){
		return MAP_FAILED;
	}
	if (fd == -1) {
		if (!(flags & MAP_ANON) || offset){
			return MAP_FAILED;
		}
	}else if (flags & MAP_ANON){
		return MAP_FAILED;
	}
	DWORD flProtect;
	if (prot & PROT_WRITE) {
		if (prot & PROT_EXEC){
			flProtect = PAGE_EXECUTE_READWRITE;
		}else{
			flProtect = PAGE_READWRITE;
		}
	}else if (prot & PROT_EXEC) {
		if (prot & PROT_READ){
			flProtect = PAGE_EXECUTE_READ;
		}else if (prot & PROT_EXEC){
			flProtect = PAGE_EXECUTE;
		}
	}else{
		flProtect = PAGE_READONLY;
	}

	off_t end = length + offset;
	HANDLE mmap_fd, h;
	if (fd == -1){
		mmap_fd = INVALID_HANDLE_VALUE;
	}else{
		mmap_fd = (HANDLE)_get_osfhandle(fd);
	}
	h = CreateFileMapping(mmap_fd, NULL, flProtect, DWORD_HI(end), DWORD_LO(end), NULL);
	if (h == NULL){
		return MAP_FAILED;
	}
	DWORD dwDesiredAccess;
	if (prot & PROT_WRITE){
		dwDesiredAccess = FILE_MAP_WRITE;
	}else{
		dwDesiredAccess = FILE_MAP_READ;
	}
	if (prot & PROT_EXEC){
		dwDesiredAccess |= FILE_MAP_EXECUTE;
	}
	if (flags & MAP_PRIVATE){
		dwDesiredAccess |= FILE_MAP_COPY;
	}
	ret = MapViewOfFile(h, dwDesiredAccess, DWORD_HI(offset), DWORD_LO(offset), length);
	if (ret == NULL) {
		CloseHandle(h);
		ret = MAP_FAILED;
	}
	return ret;
}

static int munmap(void *addr, size_t length){
	int ret = 0;

	if (addr == NULL || addr == MAP_FAILED) {
		ret = EINVAL;
		return ret;
	}
	if (VirtualFree(addr, 0, MEM_RELEASE) == NULL) {
		ret = EINVAL;
		return ret;
	}
	return ret;
}

static inline int getrandom(void *buf, int len, int unused) {
	int ret = 0;

	if (BCryptGenRandom(NULL, (PUCHAR)buf, (ULONG)len, BCRYPT_USE_SYSTEM_PREFERRED_RNG) != 0) {
		ret = -EINVAL;
		return ret;
	}
	return len;
}

static inline void usleep(unsigned long usec) {
	DWORD ms = 0;

	ms = (DWORD)((usec + 999) / 1000);
	Sleep(ms);
}

/* taken from 'https://github.com/digilus/getline/blob/master/getline.c' */
static int getline(char **lineptr, size_t *n, FILE *fp) {
	int ret = 0;
	int ch = 0;
	int i = 0;
	char free_on_err = 0;
	char *p = NULL;

	errno = 0;
	if (lineptr == NULL || n == NULL || fp == NULL) {
		errno = EINVAL;
		ret = -EINVAL;
		return ret;
	}

	if (*lineptr == NULL) {
		*n = 16; /* 'GETLINE_MINSIZE = 16 */
		*lineptr = (char *)malloc(sizeof(char) * (*n));
		if (*lineptr == NULL) {
			errno = ENOMEM;
			ret = -ENOMEM;
			return ret;
		}
		free_on_err = 1;
	}

	for (i = 0; ; i++) {
		ch = fgetc(fp);
		while (i >= (*n) - 2) {
			*n *= 2;
			p = realloc(*lineptr, sizeof(char) * (*n));
			if (p == NULL) {
				if (free_on_err){
					free(*lineptr);
				}
				errno = ENOMEM;
				ret = -ENOMEM;
				return ret;
			}
			*lineptr = p;
		}
		if (ch == EOF) {
			if (i == 0) {
				if (free_on_err){
					free(*lineptr);
				}
				return -1;
			}
			(*lineptr)[i] = '\0';
			*n = i;
			return i;
		}

		if (ch == '\n') {
			(*lineptr)[i] = '\n';
			(*lineptr)[i+1] = '\0';
			*n = i+1;
			return i + 1;
		}
		(*lineptr)[i] = (char)ch;
	}
}

/* rewrite also the 'pthread_xxx' functions but adapted for the Windows style */
struct pthread_start {
        void *(*fn)(void *);
        void *arg;
};

static inline int pthread_mutex_init(pthread_mutex_t *mutex, void *unused) {
	int ret = 0;

	InitializeSRWLock(mutex);
	return ret;
}

static inline int pthread_mutex_lock(pthread_mutex_t *mutex) {
	int ret = 0;

	AcquireSRWLockExclusive(mutex);
	return ret;
}

static inline int pthread_mutex_unlock(pthread_mutex_t *mutex) {
	int ret = 0;

	ReleaseSRWLockExclusive(mutex);
	return ret;
}

static inline int pthread_cond_init(pthread_cond_t *cond, void *unused) {
	int ret = 0;

	InitializeConditionVariable(cond);
	return ret;
}

static inline int pthread_cond_signal(pthread_cond_t *cond) {
	int ret = 0;

	WakeConditionVariable(cond);
	return ret;
}

static inline int pthread_cond_wait(pthread_cond_t  *cond, pthread_mutex_t *mutex) {
        int  ret = 0;
        BOOL ok  = false;

	ok = SleepConditionVariableSRW(cond, mutex, INFINITE, 0);
        if (ok == true) {
                ret = 0;
        } else {
                ret = -1;
        }
        return ret;
}

static inline int pthread_cond_timedwait(pthread_cond_t *cond, pthread_mutex_t *mutex, DWORD timeout_ms){
	int ret = 0;
	BOOL ok = false;

	ok = SleepConditionVariableSRW(cond, mutex, timeout_ms, 0);
	if (ok == true){
		return ret;
	}
	return (GetLastError() == ERROR_TIMEOUT) ? 1 : -1;
}

static int pthread_cond_destroy(pthread_cond_t *cond){
	int ret = 0;

	return ret;
}

static int pthread_mutex_destroy(pthread_mutex_t *mutex){
	int ret = 0;

	return ret;
}

static int pthread_equal(pthread_t t1, pthread_t t2){
	int ret = 0;
	DWORD id1 = 0;
	DWORD id2 = 0;

	if (t1 == NULL || t2 == NULL){
		return ret;
	}
	id1 = GetThreadId(t1);
	id2 = GetThreadId(t2);
	if (id1 == 0 || id2 == 0){
		return ret;
	}
	return id1 == id2;
}

static int pthread_condattr_init(pthread_condattr_t *attr){
	int ret = 0;

	if (attr == NULL) {
		ret = -EINVAL;
		return ret;
	}
	*attr = CLOCK_REALTIME;
	return ret;
}

static int pthread_condattr_setclock(pthread_condattr_t *attr, int clock_id){
	int ret = 0;

	if (attr == NULL || clock_id != CLOCK_MONOTONIC) {
		ret = -EINVAL;
		return ret;
	}
	*attr = clock_id;
	return ret;
}

static int pthread_condattr_destroy(pthread_condattr_t *attr){
	int ret = 0;

	if (attr == NULL) {
		ret = -EINVAL;
		return ret;
	}
	*attr = 0;
	return ret;
}

static int pthread_cond_broadcast(pthread_cond_t *cond){
	int ret = 0;

	if (cond == NULL) {
		ret = -EINVAL;
		return ret;
	}
	WakeAllConditionVariable(cond);
	return ret;
}

static int pthread_attr_init(pthread_attr_t *attr){
	int ret = 0;

	if (attr == NULL) {
		ret = -EINVAL;
		return ret;
	}
	*attr = CLOCK_REALTIME;
	return ret;
}

static int pthread_attr_destroy(pthread_attr_t *attr){
	int ret = 0;

	if (attr == NULL) {
		ret = EINVAL;
		return ret;
	}
	*attr = 0;
	return ret;
}

static pthread_t pthread_self(void){
	return GetCurrentThreadId();
}

static unsigned int pthread_trampoline(void *p) {
        int ret = 0;
	void *return_val = NULL;
        struct pthread_start *s = NULL;

        s = (struct pthread_start *)p;
        return_val = s->fn(s->arg);
        HeapFree(GetProcessHeap(), 0, s);
        ret = (unsigned)(uintptr_t)return_val;
        return ret;
}

static BOOL CALLBACK pthread_once_trampoline(PINIT_ONCE once, PVOID param, PVOID *ctx){
	pthread_once_fn fn = (pthread_once_fn)param;
	fn();
	return TRUE;
}

static inline int pthread_create(pthread_t *out, void *attr, void *(*start_routine)(void *), void *arg) {
        int ret = 0;
        unsigned int tid = 0;
        struct pthread_start *s = NULL;
        HANDLE h;

        s = (struct pthread_start *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(*s));
        if (!s) {
                ret = -1;
                return ret;
        }
        s->fn  = start_routine;
        s->arg = arg;

        h = (HANDLE)_beginthreadex(NULL, 0, pthread_trampoline, s, 0, &tid);
        if (!h) {
                HeapFree(GetProcessHeap(), 0, s);
                ret = -1;
                return ret;
        }

        *out = h;
        return ret;
}

static inline int pthread_once(pthread_once_t *once_control, pthread_once_fn init_routine){
	BOOL ok = false;

	ok = InitOnceExecuteOnce(once_control, pthread_once_trampoline, (PVOID)init_routine, NULL);
	return ok ? 0 : -1;
}

static inline int pthread_join(HANDLE th, DWORD *exit_code_out) {
        int   ret  = 0;
        DWORD code = 0;
        DWORD wr   = 0;

        wr = WaitForSingleObject(th, INFINITE);
        if (wr != WAIT_OBJECT_0) {
                ret = -1;
                return ret;
        }

        if (exit_code_out) {
                code = 0;
                if (!GetExitCodeThread(th, &code)) {
                        ret = -1;
                        return ret;
                }
                *exit_code_out = code;
        }

        CloseHandle(th);
        return ret;
}

static void __pthread_cancel_apc(ULONG_PTR unused){
        _endthreadex((unsigned)0xDEAD);
}

static inline int pthread_cancel(pthread_t th){
        int ret = 0;
        DWORD wr = 0;

        CancelSynchronousIo(th);
        QueueUserAPC(__pthread_cancel_apc, th, 0);

        wr = WaitForSingleObject(th, 50);
        if (wr == WAIT_OBJECT_0){
                return ret;
        }

        if (wr == WAIT_FAILED){
                ret = -EAGAIN;
                return ret;
        }

        if (!TerminateThread(th, (DWORD)0xDEAD)){
                ret = -EAGAIN;
                return ret;
        }

        return ret;
}

static int clock_gettime_realtime(struct timespec *ts) {
	int ret = 0;
	FILETIME ft;
	ULARGE_INTEGER ui;

	GetSystemTimePreciseAsFileTime(&ft);
	ui.LowPart  = ft.dwLowDateTime;
	ui.HighPart = ft.dwHighDateTime;

	uint64_t t = ui.QuadPart - 116444736000000000ULL;
	ts->tv_sec  = (time_t)(t / 10000000ULL);
	ts->tv_nsec = (long)((t % 10000000ULL) * 100);
	return ret;
}

static int clock_gettime_monotonic(struct timespec *ts) {
	int ret = 0;
	int init = 0;
	LARGE_INTEGER freq;
	LARGE_INTEGER now;

	if (!init) {
		QueryPerformanceFrequency(&freq);
		init = 1;
	}

	QueryPerformanceCounter(&now);

	ts->tv_sec  = (time_t)(now.QuadPart / freq.QuadPart);
	ts->tv_nsec = (long)(((now.QuadPart % freq.QuadPart) * 1000000000LL) / freq.QuadPart);
	return ret;
}

static int timer_delete (void *__timerid){

}
#endif

/*
 * refcount_set - set a refcount's value
 * @r: the refcount
 * @n: value to which the refcount will be set
 */
static inline void refcount_set(refcount_t *r, int n){
	atomic_store(&r->refs, n);
}

/*
 * refcount_read - get a refcount's value
 * @r: the refcount
 *
 * Return: the refcount's value
 */
static inline unsigned int refcount_read(const refcount_t *r){
	return atomic_load(&r->refs);
}

/*
 * INIT_LIST_HEAD - Initialize a list_head structure
 * @list: list_head structure to be initialized.
 *
 * Initializes the list_head to point to itself.  If it is a list header,
 * the result is an empty list.
 */
static inline void INIT_LIST_HEAD(struct list_head *list){
	WRITE_ONCE(list->next, list);
	WRITE_ONCE(list->prev, list);
}

/*
 * list_is_first -- tests whether @list is the first entry in list @head
 * @list: the entry to test
 * @head: the head of the list
 */
static inline int list_is_first(const struct list_head *list, const struct list_head *head){
	return list->prev == head;
}

/*
 * list_is_last - tests whether @list is the last entry in list @head
 * @list: the entry to test
 * @head: the head of the list
 */
static inline int list_is_last(const struct list_head *list, const struct list_head *head){
	return list->next == head;
}

/*
 * list_is_head - tests whether @list is the list @head
 * @list: the entry to test
 * @head: the head of the list
 */
static inline int list_is_head(const struct list_head *list, const struct list_head *head){
	return list == head;
}

/*
 * list_empty - tests whether a list is empty
 * @head: the list to test.
 */
static inline int list_empty(const struct list_head *head){
	return READ_ONCE(head->next) == head;
}

static inline void INIT_HLIST_NODE(struct hlist_node *h){
	h->next = NULL;
	h->pprev = NULL;
}

/*
 * hlist_unhashed - Has node been removed from list and reinitialized?
 * @h: Node to be checked
 *
 * Not that not all removal functions will leave a node in unhashed
 * state.  For example, hlist_nulls_del_init_rcu() does leave the
 * node in unhashed state, but hlist_nulls_del() does not.
 */
static inline int hlist_unhashed(const struct hlist_node *h){
	return !h->pprev;
}

/*
 * hlist_unhashed_lockless - Version of hlist_unhashed for lockless use
 * @h: Node to be checked
 *
 * This variant of hlist_unhashed() must be used in lockless contexts
 * to avoid potential load-tearing.  The READ_ONCE() is paired with the
 * various WRITE_ONCE() in hlist helpers that are defined below.
 */
static inline int hlist_unhashed_lockless(const struct hlist_node *h){
	return !READ_ONCE(h->pprev);
}

/*
 * hlist_empty - Is the specified hlist_head structure an empty hlist?
 * @h: Structure to check.
 */
static inline int hlist_empty(const struct hlist_head *h){
	return !READ_ONCE(h->first);
}

static inline void __hlist_del(struct hlist_node *n){
	struct hlist_node *next = NULL;
	struct hlist_node **pprev = NULL;

	next = n->next;
	pprev = n->pprev;
	WRITE_ONCE(*pprev, next);
	if (next){
		WRITE_ONCE(next->pprev, pprev);
	}
}

/*
 * hlist_del - Delete the specified hlist_node from its list
 * @n: Node to delete.
 *
 * Note that this function leaves the node in hashed state.  Use
 * hlist_del_init() or similar instead to unhash @n.
 */
static inline void hlist_del(struct hlist_node *n){
	__hlist_del(n);
	n->next = LIST_POISON1;
	n->pprev = LIST_POISON2;
}

/*
 * hlist_del_init - Delete the specified hlist_node from its list and initialize
 * @n: Node to delete.
 *
 * Note that this function leaves the node in unhashed state.
 */
static inline void hlist_del_init(struct hlist_node *n){
	if (!hlist_unhashed(n)) {
		__hlist_del(n);
		INIT_HLIST_NODE(n);
	}
}

/*
 * hlist_add_head - add a new entry at the beginning of the hlist
 * @n: new entry to be added
 * @h: hlist head to add it after
 *
 * Insert a new entry after the specified head.
 * This is good for implementing stacks.
 */
static inline void hlist_add_head(struct hlist_node *n, struct hlist_head *h){
	struct hlist_node *first = NULL;

	first = h->first;
	WRITE_ONCE(n->next, first);
	if (first){
		WRITE_ONCE(first->pprev, &n->next);
	}
	WRITE_ONCE(h->first, n);
	WRITE_ONCE(n->pprev, &h->first);
}

/*
 * hlist_add_before - add a new entry before the one specified
 * @n: new entry to be added
 * @next: hlist node to add it before, which must be non-NULL
 */
static inline void hlist_add_before(struct hlist_node *n, struct hlist_node *next){
	WRITE_ONCE(n->pprev, next->pprev);
	WRITE_ONCE(n->next, next);
	WRITE_ONCE(next->pprev, &n->next);
	WRITE_ONCE(*(n->pprev), n);
}

/*
 * hlist_add_behind - add a new entry after the one specified
 * @n: new entry to be added
 * @prev: hlist node to add it after, which must be non-NULL
 */
static inline void hlist_add_behind(struct hlist_node *n, struct hlist_node *prev){
	WRITE_ONCE(n->next, prev->next);
	WRITE_ONCE(prev->next, n);
	WRITE_ONCE(n->pprev, &prev->next);

	if (n->next){
		WRITE_ONCE(n->next->pprev, &n->next);
	}
}

/*
 * hlist_add_fake - create a fake hlist consisting of a single headless node
 * @n: Node to make a fake list out of
 *
 * This makes @n appear to be its own predecessor on a headless hlist.
 * The point of this is to allow things like hlist_del() to work correctly
 * in cases where there is no list.
 */
static inline void hlist_add_fake(struct hlist_node *n){
	n->pprev = &n->next;
}

/*
 * hlist_fake: Is this node a fake hlist?
 * @h: Node to check for being a self-referential fake hlist.
 */
static inline bool hlist_fake(struct hlist_node *h){
	return h->pprev == &h->next;
}

/*
 * list_cut_before - cut a list into two, before given entry
 * @list: a new list to add all removed entries
 * @head: a list with entries
 * @entry: an entry within head, could be the head itself
 *
 * This helper moves the initial part of @head, up to but
 * excluding @entry, from @head to @list.  You should pass
 * in @entry an element you know is on @head.  @list should
 * be an empty list or a list you do not care about losing
 * its data.
 * If @entry == @head, all entries on @head are moved to
 * @list.
 */
static inline void list_cut_before(struct list_head *list, struct list_head *head, struct list_head *entry){
	if (head->next == entry) {
		INIT_LIST_HEAD(list);
		return;
	}
	list->next = head->next;
	list->next->prev = list;
	list->prev = entry->prev;
	list->prev->next = list;
	head->next = entry;
	entry->prev = head;
}

static inline void __list_splice(const struct list_head *list, struct list_head *prev, struct list_head *next){
	struct list_head *last = NULL;
	struct list_head *first = NULL;

	first = list->next;
	last = list->prev;
	first->prev = prev;
	prev->next = first;

	last->next = next;
	next->prev = last;
}

/*
 * list_splice_init - join two lists and reinitialise the emptied list.
 * @list: the new list to add.
 * @head: the place to add it in the first list.
 *
 * The list at @list is reinitialised
 */
static inline void list_splice_init(struct list_head *list, struct list_head *head){

	if (!list_empty(list)) {
		__list_splice(list, head, head->next);
		INIT_LIST_HEAD(list);
	}
}

/*
 * Performs list corruption checks before __list_add(). Returns false if a
 * corruption is detected, true otherwise.
 *
 * With CONFIG_LIST_HARDENED only, performs minimal list integrity checking
 * inline to catch non-faulting corruptions, and only if a corruption is
 * detected calls the reporting function __list_add_valid_or_report().
 */
static inline bool __list_add_valid(struct list_head *new, struct list_head *prev, struct list_head *next){
	bool ret = true;

	if (likely(next->prev == prev && prev->next == next && new != prev && new != next)){
		return ret;
	}else{
		ret = false;
		#ifdef LIST_SECURE_CHECK
		ret &= __list_add_valid_or_report(new, prev, next);
		#endif
		return ret;
	}
}

/*
 * Performs list corruption checks before __list_del_entry(). Returns false if a
 * corruption is detected, true otherwise.
 *
 * With CONFIG_LIST_HARDENED only, performs minimal list integrity checking
 * inline to catch non-faulting corruptions, and only if a corruption is
 * detected calls the reporting function __list_del_entry_valid_or_report().
 */
static inline bool __list_del_entry_valid(struct list_head *entry){
	bool ret = true;
	struct list_head *prev = NULL;
	struct list_head *next = NULL;

	prev = entry->prev;
	next = entry->next;
	if (likely(prev->next == entry && next->prev == entry)){
		return ret;
	}else{
		ret = false;
		#ifdef LIST_SECURE_CHECK
		ret &= __list_del_entry_valid_or_report(entry);
		#endif
		return ret;
	}
}

/*
 * Insert a new entry between two known consecutive entries.
 *
 * This is only for internal list manipulation where we know
 * the prev/next entries already!
 */
static inline void __list_add(struct list_head *new, struct list_head *prev, struct list_head *next){
	if (!__list_add_valid(new, prev, next)){
		return;
	}

	next->prev = new;
	new->next = next;
	new->prev = prev;
	WRITE_ONCE(prev->next, new);
}

/*
 * list_add - add a new entry
 * @new: new entry to be added
 * @head: list head to add it after
 *
 * Insert a new entry after the specified head.
 * This is good for implementing stacks.
 */
static inline void list_add(struct list_head *new, struct list_head *head){
	__list_add(new, head, head->next);
}

/*
 * list_add_tail - add a new entry
 * @new: new entry to be added
 * @head: list head to add it before
 *
 * Insert a new entry before the specified head.
 * This is useful for implementing queues.
 */
static inline void list_add_tail(struct list_head *new, struct list_head *head){
	__list_add(new, head->prev, head);
}

/*
 * Delete a list entry by making the prev/next entries
 * point to each other.
 *
 * This is only for internal list manipulation where we know
 * the prev/next entries already!
 */
static inline void __list_del(struct list_head * prev, struct list_head * next){
	next->prev = prev;
	WRITE_ONCE(prev->next, next);
}

/*
 * Delete a list entry and clear the 'prev' pointer.
 *
 * This is a special-purpose list clearing method used in the networking code
 * for lists allocated as per-cpu, where we don't want to incur the extra
 * WRITE_ONCE() overhead of a regular list_del_init(). The code that uses this
 * needs to check the node 'prev' pointer instead of calling list_empty().
 */
static inline void __list_del_clearprev(struct list_head *entry){
	__list_del(entry->prev, entry->next);
	entry->prev = NULL;
}

static inline void __list_del_entry(struct list_head *entry){
	if (!__list_del_entry_valid(entry)){
		return;
	}
	__list_del(entry->prev, entry->next);
}

/*
 * list_del - deletes entry from list.
 * @entry: the element to delete from the list.
 * Note: list_empty() on entry does not return true after this, the entry is
 * in an undefined state.
 */
static inline void list_del(struct list_head *entry){
	__list_del_entry(entry);
	entry->next = (void *)0x100;
	entry->prev = (void *)0x122;
}

/*
 * list_del_init - deletes entry from list and reinitialize it.
 * @entry: the element to delete from the list.
 */
static inline void list_del_init(struct list_head *entry){
	__list_del_entry(entry);
	INIT_LIST_HEAD(entry);
}

/*
 * list_move - delete from one list and add as another's head
 * @list: the entry to move
 * @head: the head that will precede our entry
 */
static inline void list_move(struct list_head *list, struct list_head *head){
	__list_del_entry(list);
	list_add(list, head);
}

/*
 * list_replace - replace old entry by new one
 * @old : the element to be replaced
 * @new : the new element to insert
 *
 * If @old was empty, it will be overwritten.
 */
static inline void list_replace(struct list_head *old, struct list_head *new){
	new->next = old->next;
	new->next->prev = new;
	new->prev = old->prev;
	new->prev->next = new;
}

/*
 * Insert a new entry between two known consecutive entries.
 *
 * This is only for internal list manipulation where we know
 * the prev/next entries already!
 */
static inline void __list_add_rcu(struct list_head *new, struct list_head *prev, struct list_head *next){

	if (!__list_add_valid(new, prev, next)){
		return;
	}
	new->next = next;
	new->prev = prev;
	next->prev = new;
	WRITE_ONCE(prev->next, new);
}

/*
 * list_del_rcu - deletes entry from list without re-initialization
 * @entry: the element to delete from the list.
 *
 * Note: list_empty() on entry does not return true after this,
 * the entry is in an undefined state. It is useful for RCU based
 * lockfree traversal.
 *
 * In particular, it means that we can not poison the forward
 * pointers that may still be used for walking the list.
 *
 * The caller must take whatever precautions are necessary
 * (such as holding appropriate locks) to avoid racing
 * with another list-mutation primitive, such as list_del_rcu()
 * or list_add_rcu(), running on this same list.
 * However, it is perfectly legal to run concurrently with
 * the _rcu list-traversal primitives, such as
 * list_for_each_entry_rcu().
 *
 * Note that the caller is not permitted to immediately free
 * the newly deleted entry.  Instead, either synchronize_rcu()
 * or call_rcu() must be used to defer freeing until an RCU
 * grace period has elapsed.
 */
static inline void list_del_rcu(struct list_head *entry){
	__list_del_entry(entry);
	entry->prev = LIST_POISON2;
}

/*
 * list_add_rcu - add a new entry to rcu-protected list
 * @new: new entry to be added
 * @head: list head to add it after
 *
 * Insert a new entry after the specified head.
 * This is good for implementing stacks.
 *
 * The caller must take whatever precautions are necessary
 * (such as holding appropriate locks) to avoid racing
 * with another list-mutation primitive, such as list_add_rcu()
 * or list_del_rcu(), running on this same list.
 * However, it is perfectly legal to run concurrently with
 * the _rcu list-traversal primitives, such as
 * list_for_each_entry_rcu().
 */
static inline void list_add_rcu(struct list_head *new, struct list_head *head){
	__list_add_rcu(new, head, head->next);
}

/*
 * list_add_tail_rcu - add a new entry to rcu-protected list
 * @new: new entry to be added
 * @head: list head to add it before
 *
 * Insert a new entry before the specified head.
 * This is useful for implementing queues.
 *
 * The caller must take whatever precautions are necessary
 * (such as holding appropriate locks) to avoid racing
 * with another list-mutation primitive, such as list_add_tail_rcu()
 * or list_del_rcu(), running on this same list.
 * However, it is perfectly legal to run concurrently with
 * the _rcu list-traversal primitives, such as
 * list_for_each_entry_rcu().
 */
static inline void list_add_tail_rcu(struct list_head *new, struct list_head *head){
	__list_add_rcu(new, head->prev, head);
}

/*
 * hlist_del_rcu - deletes entry from hash list without re-initialization
 * @n: the element to delete from the hash list.
 *
 * Note: list_unhashed() on entry does not return true after this,
 * the entry is in an undefined state. It is useful for RCU based
 * lockfree traversal.
 *
 * In particular, it means that we can not poison the forward
 * pointers that may still be used for walking the hash list.
 *
 * The caller must take whatever precautions are necessary
 * (such as holding appropriate locks) to avoid racing
 * with another list-mutation primitive, such as hlist_add_head_rcu()
 * or hlist_del_rcu(), running on this same list.
 * However, it is perfectly legal to run concurrently with
 * the _rcu list-traversal primitives, such as
 * hlist_for_each_entry().
 */
static inline void hlist_del_rcu(struct hlist_node *n){
	__hlist_del(n);
	WRITE_ONCE(n->pprev, LIST_POISON2);
}

static inline void __refcount_add(int i, refcount_t *r, int *oldp){
	int old = 0;

	old = atomic_fetch_add_explicit(&r->refs, i, memory_order_relaxed);
	if (oldp){
		*oldp = old;
	}
}

static inline void __refcount_inc(refcount_t *r, int *oldp){
	__refcount_add(1, r, oldp);
}

static inline void refcount_inc(refcount_t *r){
	__refcount_inc(r, NULL);
}

static inline void __refcount_dec(refcount_t *r, int *oldp){
        int old = 0;

        old = atomic_fetch_sub_explicit(&r->refs, 1, memory_order_release);
        if (oldp){
                *oldp = old;
        }
}

static inline bool __refcount_sub_and_test(int i, refcount_t *r, int *oldp){
	int old = 0;

	old = atomic_fetch_sub_explicit(&r->refs, i, memory_order_release);
	if (oldp){
		*oldp = old;
	}
	if (old > 0 && old == i) {
		return true;
	}
	return false;
}

static inline bool refcount_sub_and_test(int i, refcount_t *r){
	return __refcount_sub_and_test(i, r, NULL);
}

static inline bool __refcount_dec_and_test(refcount_t *r, int *oldp){
	return __refcount_sub_and_test(1, r, oldp);
}

static inline bool refcount_dec_and_test(refcount_t *r){
	return __refcount_dec_and_test(r, NULL);
}

/*
 * kref_init - initialize object.
 * @kref: object in question.
 */
static inline void kref_init(struct kref *kref){
	#ifdef __clang__
	__c11_atomic_store(&kref->refcount.refs, 1, __ATOMIC_RELEASE);
	#else
	__atomic_store_n(&kref->refcount.refs, 1, __ATOMIC_RELEASE);
	#endif
}

static inline void kref_get(struct kref *kref){
	refcount_inc(&kref->refcount);
}

/*
 * kref_put - Decrement refcount for object
 * @kref: Object
 * @release: Pointer to the function that will clean up the object when the
 *	     last reference to the object is released.
 *
 * Decrement the refcount, and if 0, call @release.  The caller may not
 * pass NULL or kfree() as the release function.
 *
 * Return: 1 if this call removed the object, otherwise return 0.  Beware,
 * if this function returns 0, another caller may have removed the object
 * by the time this function returns.  The return value is only certain
 * if you want to see if the object is definitely released.
 */
static inline int kref_put(struct kref *kref, void (*release)(struct kref *kref)){
	int ret = false;

	if (refcount_dec_and_test(&kref->refcount)) {
		release(kref);
		ret = true;
		return ret;
	}
	return ret;
}

/*
 * ERR_PTR - Create an error pointer.
 * @error: A negative error code.
 *
 * Encodes @error into a pointer value. Users should consider the result
 * opaque and not assume anything about how the error is encoded.
 *
 * Return: A pointer with @error encoded within its value.
 */
static inline void *ERR_PTR(long error){
	return (void *)(intptr_t)error;
}

static inline long PTR_ERR(const void *ptr){
	return (long)(intptr_t)ptr;
}

/*
 * ERR_CAST - Explicitly cast an error-valued pointer to another pointer type
 * @ptr: The pointer to cast.
 *
 * Explicitly cast an error-valued pointer to another pointer type in such a
 * way as to make it clear that's what's going on.
 */
static inline void *ERR_CAST(const void *ptr){
	/* cast away the const */
	return (void *) ptr;
}

/*
 * IS_ERR - Detect an error pointer.
 * @ptr: The pointer to check.
 * Return: true if @ptr is an error pointer, false otherwise.
 */
static inline bool IS_ERR(__force const void *ptr){
	return IS_ERR_VALUE((unsigned long)ptr);
}

/*
 * Notes on lockless lookups:
 *
 * All stores to the tree structure (rb_left and rb_right) must be done using
 * WRITE_ONCE(). And we must not inadvertently cause (temporary) loops in the
 * tree structure as seen in program order.
 *
 * These two requirements will allow lockless iteration of the tree -- not
 * correct iteration mind you, tree rotations are not atomic so a lookup might
 * miss entire subtrees.
 *
 * But they do guarantee that any such traversal will only see valid elements
 * and that it will indeed complete -- does not get stuck in a loop.
 *
 * It also guarantees that if the lookup returns an element it is the 'correct'
 * one. But not returning an element does _NOT_ mean it's not present.
 *
 * NOTE:
 *
 * Stores to __rb_parent_color are not important for simple lookups so those
 * are left undone as of now. Nor did I check for loops involving parent
 * pointers.
 */
static inline void rb_set_black(struct rb_node *rb){
	rb->__rb_parent_color += RB_BLACK;
}

static inline struct rb_node *rb_red_parent(struct rb_node *red){
	return (struct rb_node *)red->__rb_parent_color;
}

static inline void rb_set_parent(struct rb_node *rb, struct rb_node *p){
	rb->__rb_parent_color = rb_color(rb) + (unsigned long)p;
}

static inline void rb_set_parent_color(struct rb_node *rb, struct rb_node *p, int color){
	rb->__rb_parent_color = (unsigned long)p + color;
}

static inline void rb_link_node(struct rb_node *node, struct rb_node *rb_parent, struct rb_node **rb_link){
	node->__rb_parent_color = (unsigned long)rb_parent;
	node->rb_left = node->rb_right = NULL;

	*rb_link = node;
}

static inline void __rb_change_child(struct rb_node *old, struct rb_node *new, struct rb_node *rb_parent, struct rb_root *root){
	if (rb_parent) {
		if (rb_parent->rb_left == old){
			WRITE_ONCE(rb_parent->rb_left, new);
		}else{
			WRITE_ONCE(rb_parent->rb_right, new);
		}
	}else{
		WRITE_ONCE(root->rb_node, new);
	}
}

/*
 * Helper function for rotations:
 * - old's parent and color get assigned to new
 * - old gets assigned new as a parent and 'color' as a color.
 */
static inline void __rb_rotate_set_parents(struct rb_node *old, struct rb_node *new, struct rb_root *root, int color){
	struct rb_node *rb_parent = NULL;

	rb_parent = rb_parent(old);
	new->__rb_parent_color = old->__rb_parent_color;
	rb_set_parent_color(old, new, color);
	__rb_change_child(old, new, rb_parent, root);
}

static inline void __rb_insert(struct rb_node *node, struct rb_root *root, void (*augment_rotate)(struct rb_node *old, struct rb_node *new)){
	struct rb_node *tmp = NULL;
	struct rb_node *gparent = NULL;
	struct rb_node *rb_parent = NULL;

	rb_parent = rb_red_parent(node);
	while (true) {
		/*
		 * Loop invariant: node is red.
		 */
		if (unlikely(!rb_parent)) {
			/*
			 * The inserted node is root. Either this is the
			 * first node, or we recursed at Case 1 below and
			 * are no longer violating 4).
			 */
			rb_set_parent_color(node, NULL, RB_BLACK);
			break;
		}

		/*
		 * If there is a black parent, we are done.
		 * Otherwise, take some corrective action as,
		 * per 4), we don't want a red root or two
		 * consecutive red nodes.
		 */
		if(rb_is_black(rb_parent)){
			break;
		}

		gparent = rb_red_parent(rb_parent);

		tmp = gparent->rb_right;
		if (rb_parent != tmp) {	/* parent == gparent->rb_left */
			if (tmp && rb_is_red(tmp)) {
				/*
				 * Case 1 - node's uncle is red (color flips).
				 *
				 *       G            g
				 *      / \          / \
				 *     p   u  -->   P   U
				 *    /            /
				 *   n            n
				 *
				 * However, since g's parent might be red, and
				 * 4) does not allow this, we need to recurse
				 * at g.
				 */
				rb_set_parent_color(tmp, gparent, RB_BLACK);
				rb_set_parent_color(rb_parent, gparent, RB_BLACK);
				node = gparent;
				rb_parent = rb_parent(node);
				rb_set_parent_color(node, rb_parent, RB_RED);
				continue;
			}

			tmp = rb_parent->rb_right;
			if (node == tmp) {
				/*
				 * Case 2 - node's uncle is black and node is
				 * the parent's right child (left rotate at parent).
				 *
				 *      G             G
				 *     / \           / \
				 *    p   U  -->    n   U
				 *     \           /
				 *      n         p
				 *
				 * This still leaves us in violation of 4), the
				 * continuation into Case 3 will fix that.
				 */
				tmp = node->rb_left;
				WRITE_ONCE(rb_parent->rb_right, tmp);
				WRITE_ONCE(node->rb_left, rb_parent);
				if (tmp){
					rb_set_parent_color(tmp, rb_parent, RB_BLACK);
				}
				rb_set_parent_color(rb_parent, node, RB_RED);
				augment_rotate(rb_parent, node);
				rb_parent = node;
				tmp = node->rb_right;
			}

			/*
			 * Case 3 - node's uncle is black and node is
			 * the parent's left child (right rotate at gparent).
			 *
			 *        G           P
			 *       / \         / \
			 *      p   U  -->  n   g
			 *     /                 \
			 *    n                   U
			 */
			WRITE_ONCE(gparent->rb_left, tmp); /* == parent->rb_right */
			WRITE_ONCE(rb_parent->rb_right, gparent);
			if (tmp){
				rb_set_parent_color(tmp, gparent, RB_BLACK);
			}
			__rb_rotate_set_parents(gparent, rb_parent, root, RB_RED);
			augment_rotate(gparent, rb_parent);
			break;
		} else {
			tmp = gparent->rb_left;
			if (tmp && rb_is_red(tmp)) {
				/* Case 1 - color flips */
				rb_set_parent_color(tmp, gparent, RB_BLACK);
				rb_set_parent_color(rb_parent, gparent, RB_BLACK);
				node = gparent;
				rb_parent = rb_parent(node);
				rb_set_parent_color(node, rb_parent, RB_RED);
				continue;
			}

			tmp = rb_parent->rb_left;
			if (node == tmp) {
				/* Case 2 - right rotate at parent */
				tmp = node->rb_right;
				WRITE_ONCE(rb_parent->rb_left, tmp);
				WRITE_ONCE(node->rb_right, rb_parent);
				if (tmp){
					rb_set_parent_color(tmp, rb_parent, RB_BLACK);
				}
				rb_set_parent_color(rb_parent, node, RB_RED);
				augment_rotate(rb_parent, node);
				rb_parent = node;
				tmp = node->rb_left;
			}

			/* Case 3 - left rotate at gparent */
			WRITE_ONCE(gparent->rb_right, tmp); /* == parent->rb_left */
			WRITE_ONCE(rb_parent->rb_left, gparent);
			if (tmp){
				rb_set_parent_color(tmp, gparent, RB_BLACK);
			}
			__rb_rotate_set_parents(gparent, rb_parent, root, RB_RED);
			augment_rotate(gparent, rb_parent);
			break;
		}
	}
}

static inline const char *kobject_name(const struct kobject *kobj){
	return (const char *)kobj->name;
}

static void __kobject_del(struct kobject *kobj){
	kobj->state_in_sysfs = 0;
	list_del_init(&kobj->entry);
	kobj->parent = NULL;
}

/* kobject_cleanup - free kobject resources.
 * @kobj: object to cleanup */
static void kobject_cleanup(struct kobject *kobj){
	const char *name = NULL;
	struct kobject *rb_parent = NULL;
	const struct kobj_type *t = NULL;

	t = kobj->ktype;
	rb_parent = kobj->parent;
	name = kobj->name;
	/* remove from sysfs if the caller did not do it */
	if (kobj->state_in_sysfs) {
		__kobject_del(kobj);
	}else{
		/* avoid dropping the parent reference unnecessarily */
		rb_parent = NULL;
	}

	if (t && t->release != NULL) {
		t->release(kobj);
	}
	/* free name if we allocated it */
	if (name != NULL) {
		kfree_const(name);
	}
	kobject_put(rb_parent);
}

static void kobject_release(struct kref *kref){
	struct kobject *kobj = NULL;

	kobj = container_of(kref, struct kobject, kref);
	kobject_cleanup(kobj);
}

/* mutex helpers */
static inline void mutex_init(struct mutex *lock, const char *name, void *key){
	mutex_init_generic(lock);
}

static void __mutex_init_generic(struct mutex *lock){
	atomic_store_explicit(&lock->owner, 0, memory_order_release);
	INIT_LIST_HEAD(&lock->wait_list);
}

/* spinlock helpers */
static inline int spin_lock_init(pthread_mutex_t *lock){
	pthread_mutex_init(lock, NULL);
}

static inline int spin_lock(pthread_mutex_t *lock){
	pthread_mutex_lock(lock);
}

static inline int spin_unlock(pthread_mutex_t *lock){
	pthread_mutex_unlock(lock);
}

static inline void waitqueue_lock_init(int32_t *lock){
	__atomic_store_n(lock, 0, __ATOMIC_RELEASE);
}

static inline void waitqueue_lock(int32_t *lock){
	while(__atomic_exchange_n(lock, 1, __ATOMIC_ACQUIRE) != 0){
		sched_yield();
	}
}

static inline void waitqueue_unlock(int32_t *lock){
	__atomic_store_n(lock, 0, __ATOMIC_RELEASE);
}

/* wq helpers */
static inline struct timespec wq_now(struct workqueue_struct *wq){
        struct timespec now = {};

	clock_gettime(wq->clock_id, &now);
	return now;
}

static inline bool queue_work(struct workqueue_struct *wq, struct work_struct *work){
	return queue_work_on(0, wq, work);
}

static inline long work_encode(struct workqueue_struct *wq, long flags){
	return ((long)(uintptr_t)wq) | (flags & (long)WORK_STRUCT_FLAG_MASK);
}

static inline struct workqueue_struct *work_wq(struct work_struct *work){
	long v = 0;

	v = atomic_load_explicit(&work->data, memory_order_relaxed);
	return (struct workqueue_struct *)(uintptr_t)(v & ~(long)WORK_STRUCT_FLAG_MASK);
}

static inline long work_flags(struct work_struct *work){
	return atomic_load_explicit(&work->data, memory_order_relaxed) & (long)WORK_STRUCT_FLAG_MASK;
}

static inline bool work_is_linked(struct work_struct *work){
        return !list_empty(&work->entry);
}

static inline bool wq_in_worker(struct workqueue_struct *wq){
        return pthread_equal(pthread_self(), wq->thread);
}

static inline int timespec_cmp(const struct timespec *a, const struct timespec *b){
	int ret = 0;

	if (a->tv_sec != b->tv_sec){
		ret = (a->tv_sec > b->tv_sec) - (a->tv_sec < b->tv_sec);
		return ret;
	}
	ret = (a->tv_nsec > b->tv_nsec) - (a->tv_nsec < b->tv_nsec);
	return ret;
}

static void delayed_list_insert_sorted(struct workqueue_struct *wq, struct delayed_work *dwork){
	struct list_head *n = NULL;
	struct work_struct *w = NULL;
	struct list_head *pos = NULL;
	struct delayed_work *dw = NULL;

	list_for_each_safe(pos, n, &wq->delayed_list) {
		w = container_of(pos, struct work_struct, entry);
		dw = container_of(w, struct delayed_work, work);
		if (timespec_cmp(&dwork->expires, &dw->expires) < 0) {
			__list_add(&dwork->work.entry, pos->prev, pos);
			return;
		}
	}
	list_add_tail(&dwork->work.entry, &wq->delayed_list);
}

/* taken from 'https://android.googlesource.com/platform/external/mtools/+/8c780b311a17226862cbfd6ae6fafda2f09d50d7/strtonum.c#35' */
static unsigned long strtoul_with_range(const char *nptr, char **endptr, int base, unsigned long max) {
	unsigned long l = 0;

	l = strtoul(nptr, endptr, base);
	if(l > max) {
		errno = ERANGE;
		return max;
	}
	return l;
}

static int try_consume_completion(struct completion *x){
	int ret = 0;
	int v = 0;

	v = atomic_load_explicit(&x->done, memory_order_acquire);
	while (v > 0) {
		if (atomic_compare_exchange_weak_explicit(&x->done, &v, v - 1, memory_order_acq_rel, memory_order_acquire)) {
			ret = true;
			return ret;
		}
	}
	return ret;
}

/* pcg32_random_r: prng for emulating the 'get_random_uxx' function taken from 'https://www.pcg-random.org/download.html' */
static u32 pcg32_random_r(void *arg){
	u32 rot = 0;
	u32 xorshifted = 0;
	struct pcg32_random {
		u64 state;
		u64 inc;
	};
	struct pcg32_random *rng = (struct pcg32_random *)arg;

	u64 oldstate = rng->state;
	rng->state = oldstate * 6364136223846793005ULL + (rng->inc|1);
	xorshifted = ((oldstate >> 18u) ^ oldstate) >> 27u;
	rot = oldstate >> 59u;
	return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}

/* read_uleb128: used for decoding the DWARF information of a loaded kernel module */
static u64 read_uleb128(u8 *p, int len){
	int counter = 0;
	u8 b = 0;
	u64 v = 0;
	u32 shift = 0;

	while (counter < len) {
		b = p[counter++];
		v |= (u64)(b & 0x7f) << shift;
		if (!(b & 0x80)){
			break;
		}
		shift += 7;
	}
	return v;
}

static void __sort_r(void *base, size_t num, size_t size, int (*cmp_func)(const void *, const void *, const void *), void (*swap_func)(void *, void *, int), const void *priv, bool may_schedule){
	unsigned char tmp = 0;
	unsigned char *p = NULL;

	p = base;
	for(size_t i = 1; i < num; i++){
		for(size_t j = i; j > 0 &&
			cmp_func(p + (j - 1) * size, p + j * size, priv) > 0; j--){
			if(swap_func != NULL){
				swap_func(p + (j - 1) * size, p + j * size, size);
			}else{
				for(size_t k = 0; k < size; k++){
					tmp = p[(j - 1) * size + k];
					p[(j - 1) * size + k] = p[j * size + k];
					p[j * size + k] = tmp;
				}
			}
		}
	}
}

/*
 *	dmi_matches - check if dmi_system_id structure matches system DMI data
 *	@dmi: pointer to the dmi_system_id structure to check
 */
static bool dmi_matches(const struct dmi_system_id *dmi){
	int s = 0;
	const struct dmi_device *valid = NULL;

	for (int i = 0; i < ARRAY_SIZE(dmi->matches); i++) {
		s = dmi->matches[i].slot;
		if (s == DMI_NONE){
			break;
		}
		if (s == DMI_OEM_STRING) {
			/* DMI_OEM_STRING must be exact match */
			valid = dmi_find_device(DMI_DEV_TYPE_OEM_STRING, dmi->matches[i].substr, NULL);
			if (valid){
				continue;
			}
		}
		#if 0
		else if (dmi_ident[s]){
			if (dmi->matches[i].exact_match) {
				if (!strcmp(dmi_ident[s], dmi->matches[i].substr)){
					continue;
				}
			}else{
				if (strstr(dmi_ident[s], dmi->matches[i].substr)){
					continue;
				}
			}
		}
		#endif
		/* No match */
		return false;
	}
	return true;
}

/*
 *	dmi_is_end_of_table - check for end-of-table marker
 *	@dmi: pointer to the dmi_system_id structure to check
 */
static bool dmi_is_end_of_table(const struct dmi_system_id *dmi){
	return dmi->matches[0].slot == DMI_NONE;
}

#include <single_offset.h>
#include <struct_offset.h>
#include <mod_controller.h>
#include <distro_struct_offsets.h>
#include <controller_utils.h>
#include <hashtable.h>
#include <wq.h>
#include <jiffies.h>
#include <crc.h>
#include <usb.h>
#include <pci.h>
#include <bits.h>
#include <skb.h>
#include <net.h>
#include <hci.h>
#include <crypto.h>
#include <ieee80211.h>
#include <pcap.h>

#endif


#ifndef __UTILS_H__
#define __UTILS_H__

#if defined(__x86_64__)
#define CONFIG_HAVE_ARCH_PREL32_RELOCATIONS	1
#elif defined(__arm64__)
#define CONFIG_HAVE_ARCH_PREL32_RELOCATIONS	1
#endif

/* due to the fact that tracking every memory allocation can cause some troubles, I decided to create a simple API which allocates memory and
 * add them to a queue present in the main context.
 */
#define MALLOC(alloc_ptr, alloc_size, alloc_flags)	alloc_ptr = malloc(alloc_size);										\
							new_allocation(ALLOCATION_TYPE_MALLOC, alloc_ptr, alloc_size, alloc_flags, director.allocation_list);

#define MMAP(alloc_ptr, alloc_size, alloc_flags)	alloc_ptr = mmap(NULL, alloc_size, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);		\
							new_allocation(ALLOCATION_TYPE_MMAP, alloc_ptr, alloc_size, alloc_flags, director.allocation_list);


#define kfree_rcu(ptr, rhf)				kvfree_rcu_arg_2(ptr, rhf)
#define kvfree_rcu(ptr, rhf)				kvfree_rcu_arg_2(ptr, rhf)

#define kvfree_rcu_arg_2(ptr, rhf) 			kvfree_call_rcu(&(ptr)->rhf, (void *)(ptr))

/* empty macro used for indicating to Build.pl to add a specific symbol to the cb_table */
#define SYMBOL_EXPORT(sym)

#define __FIELD_PREP(mask, val, pfx)					\
	({								\
		((typeof(mask))(val) << __bf_shf(mask)) & (mask);	\
	})

#define __FIELD_GET(mask, reg, pfx)					\
	({								\
		(typeof(mask))(((reg) & (mask)) >> __bf_shf(mask));	\
	})

/*
 * FIELD_GET() - extract a bitfield element
 * @_mask: shifted mask defining the field's length and position
 * @_reg:  value of entire bitfield
 *
 * FIELD_GET() extracts the field specified by @_mask from the
 * bitfield passed in as @_reg by masking and shifting it down.
 */
#define FIELD_GET(_mask, _reg)						\
	({								\
		__FIELD_GET(_mask, _reg, "FIELD_GET: ");		\
	})

/*
 * DECLARE_FLEX_ARRAY() - Declare a flexible array usable in a union
 *
 * @TYPE: The type of each flexible array element
 * @NAME: The name of the flexible array member
 *
 * In order to have a flexible array member in a union or alone in a
 * struct, it needs to be wrapped in an anonymous struct with at least 1
 * named member, but that member can be empty.
 */
#define DECLARE_FLEX_ARRAY(TYPE, NAME)			__DECLARE_FLEX_ARRAY(TYPE, NAME)

#ifndef SPEED_1600000
#define SPEED_1600000		1600000
#endif

#define	RB_RED			0
#define	RB_BLACK		1

#define OFFSET_TABLE_SECTION	__attribute__((section(".offset")))
#define MODULE_INPUT_MIN_LEN 	4

#define UL(x)			(_UL(x))
#define ULL(x)			(_ULL(x))
#define BIT(nr)			(UL(1) << (nr))
#define BIT_ULL(nr)		(ULL(1) << (nr))

#define BIT_MASK(nr)		(UL(1) << ((nr) % BITS_PER_LONG))
#define BIT_WORD(nr)		((nr) / BITS_PER_LONG)
#define BIT_ULL_MASK(nr)	(ULL(1) << ((nr) % BITS_PER_LONG_LONG))
#define BIT_ULL_WORD(nr)	((nr) / BITS_PER_LONG_LONG)
#define BITS_PER_BYTE		8
#define BITS_PER_TYPE(type)	(sizeof(type) * BITS_PER_BYTE)

#define DIV_ROUND_UP(n,d)	(((n) + (d) - 1) / (d))
#define BITS_TO_LONGS(nr)	__KERNEL_DIV_ROUND_UP(nr, BITS_PER_TYPE(long))
#define BITS_TO_U64(nr)		__KERNEL_DIV_ROUND_UP(nr, BITS_PER_TYPE(u64))
#define BITS_TO_U32(nr)		__KERNEL_DIV_ROUND_UP(nr, BITS_PER_TYPE(u32))
#define BITS_TO_BYTES(nr)	__KERNEL_DIV_ROUND_UP(nr, BITS_PER_TYPE(char))

#define _MAX(a, b)		(((a)>(b))?(a):(b))

#define ARRAY_SIZE(array)	(sizeof(array)/sizeof(array[0]))

/* Keep unconverted code working */
#define radix_tree_root		xarray
#define radix_tree_node		xa_node

#define __cmp_op_min <
#define __cmp_op_max >

#define __cmp(op, x, y)	((x) __cmp_op_##op (y) ? (x) : (y))
#define __cmp_once_unique(op, type, x, y, ux, uy) ({ type ux = (x); type uy = (y); __cmp(op, ux, uy); })
#define __cmp_once(op, type, x, y) __cmp_once_unique(op, type, x, y, __UNIQUE_ID(x_), __UNIQUE_ID(y_))

#define offsetof(TYPE, MEMBER)	__builtin_offsetof(TYPE, MEMBER)
#define __bf_shf		__builtin_ctzll

#define __put_unaligned_t(type, val, ptr) do {                                          \
        struct { type x; } __packed * __put_pptr = (typeof(__put_pptr))(ptr);           \
        __put_pptr->x = (val);                                                          \
} while (0)

/* The "volatile" is due to gcc bugs */
# define barrier()		__asm__ __volatile__("": : :"memory")

/*
 * sizeof_field() - Report the size of a struct field in bytes
 *
 * @TYPE: The structure containing the field of interest
 * @MEMBER: The field to return the size of
 */
#define sizeof_field(TYPE, MEMBER) sizeof((((TYPE *)0)->MEMBER))

/*
 * offsetofend() - Report the offset of a struct field within the struct
 *
 * @TYPE: The type of the structure
 * @MEMBER: The member within the structure to get the end offset of
 */
#define offsetofend(TYPE, MEMBER) (offsetof(TYPE, MEMBER) + sizeof_field(TYPE, MEMBER))

/*
 * min_t - return minimum of two values, using the specified type
 * @type: data type to use
 * @x: first value
 * @y: second value
 */
#define min_t(type, x, y) __cmp_once(min, type, x, y)

/*
 * max_t - return maximum of two values, using the specified type
 * @type: data type to use
 * @x: first value
 * @y: second value
 */
#define max_t(type, x, y) __cmp_once(max, type, x, y)

/*
 * LIST_HEAD_INIT - initialize a &struct list_head's links to point to itself
 * @name: name of the list_head
 */
#define LIST_HEAD_INIT(name) { &(name), &(name) }

/*
 * LIST_HEAD - definition of a &struct list_head with initialization values
 * @name: name of the list_head
 */
#define LIST_HEAD(name) struct list_head name = LIST_HEAD_INIT(name)

#define CHECK_DATA_CORRUPTION(condition, addr, fmt, ...)		 \
	check_data_corruption(({					 \
		bool corruption = unlikely(condition);			 \
		corruption;						 \
	}))

#define MAX_JIFFY_OFFSET ((LONG_MAX >> 1)-1)

#define IS_ERR_VALUE(x) unlikely((unsigned long)(void *)(x) >= (unsigned long)-MAX_ERRNO)

/* NOTE:  these are not the standard USB_ENDPOINT_XFER_* values!! */
/* (yet ... they're the values used by usbfs) */
#define PIPE_ISOCHRONOUS			0
#define PIPE_INTERRUPT				1
#define PIPE_CONTROL				2
#define PIPE_BULK				3

#define NULLS_MARKER(value)			(1UL | (((long)value) << 1))
#define INIT_HLIST_NULLS_HEAD(ptr, nulls) 	((ptr)->first = (struct hlist_nulls_node *) NULLS_MARKER(nulls))
#define HLIST_NULLS_HEAD_INIT(nulls) 		{.first = (struct hlist_nulls_node *)NULLS_MARKER(nulls)}

#define DECLARE_BITMAP(name,bits)		unsigned long name[BITS_TO_LONGS(bits)]
#define __ETHTOOL_DECLARE_LINK_MODE_MASK(name)	DECLARE_BITMAP(name, __ETHTOOL_LINK_MODE_MASK_NBITS)

#define alloc_ordered_workqueue(fmt, flags, args)			\
	alloc_workqueue(fmt, WQ_UNBOUND | __WQ_ORDERED | (flags), 1, args)

#define create_workqueue(name)						\
	alloc_workqueue("%s", __WQ_LEGACY | WQ_MEM_RECLAIM | WQ_PERCPU, 1, (name))

#define create_freezable_workqueue(name)				\
	alloc_workqueue("%s", __WQ_LEGACY | WQ_FREEZABLE | WQ_UNBOUND |	\
			WQ_MEM_RECLAIM, 1, (name))
#define create_singlethread_workqueue(name)				\
	alloc_ordered_workqueue("%s", __WQ_LEGACY | WQ_MEM_RECLAIM, name)

#define from_work(var, callback_work, work_fieldname)	\
	container_of(callback_work, typeof(*var), work_fieldname)

/*
 * small_const_nbits(n) is true precisely when it is known at compile-time
 * that BITMAP_SIZE(n) is 1, i.e. 1 <= n <= BITS_PER_LONG. This allows
 * various bit/bitmap APIs to provide a fast inline implementation. Bitmaps
 * of size 0 are very rare, and a compile-time-known-size 0 is most likely
 * a sign of error. They will be handled correctly by the bit/bitmap APIs,
 * but using the out-of-line functions, so that the inline implementations
 * can unconditionally dereference the pointer(s).
 */
#define small_const_nbits(nbits) (__builtin_constant_p(nbits) && (nbits) <= BITS_PER_LONG && (nbits) > 0)
#define hlist_nulls_entry(ptr, type, member) container_of(ptr,type,member)

#define hlist_nulls_entry_safe(ptr, type, member) \
	({ typeof(ptr) ____ptr = (ptr); \
	   !is_a_nulls(____ptr) ? hlist_nulls_entry(____ptr, type, member) : NULL; \
	})

#define timer_container_of(var, callback_timer, timer_fieldname)	\
container_of(callback_timer, typeof(*var), timer_fieldname)

/*
 * NULLS_MARKER() expects a hash value with the low
 * bits mostly likely to be significant, and it discards
 * the msb.
 * We give it an address, in which the bottom bit is
 * always 0, and the msb might be significant.
 * So we shift the address down one bit to align with
 * expectations and avoid losing a significant bit.
 *
 * We never store the NULLS_MARKER in the hash table
 * itself as we need the lsb for locking.
 * Instead we store a NULL
 */
#define	RHT_NULLS_MARKER(ptr)		((void *)NULLS_MARKER(((unsigned long) (ptr)) >> 1))
#define INIT_RHT_NULLS_HEAD(ptr)	((ptr) = NULL)

/*
 *       even if it isn't "correct", let's simplify 'usleep_range' in this way
 */
#define usleep_range(min_sleep, max_sleep)	usleep((min_sleep + max_sleep) / 2)

#define ms_to_us(ms)				((useconds_t)((ms) * 1000))
#define udelay(us)				usleep(us)
#define prep_zero_mask(a, bits, c)		(bits)
#define fls(x)					generic_fls(x)
#define __fls(word)				generic___fls(word)
#define find_zero(bits)				(__ffs(bits) >> 3)

#define copy_from_user				_copy_from_user
#define copy_to_user				_copy_to_user

#define linkmode_test_bit			test_bit
#define linkmode_set_bit			__set_bit
#define linkmode_clear_bit			__clear_bit
#define linkmode_mod_bit			__assign_bit

/* pr_xxx functions */
#define pr_fmt(fmt)        	fmt
#define pr_notice(fmt, ...)	printk(pr_fmt(fmt), ##__VA_ARGS__)
#define pr_warn(fmt, ...)	printk(pr_fmt(fmt), ##__VA_ARGS__)
#define pr_err(fmt, ...)	printk(pr_fmt(fmt), ##__VA_ARGS__)
#define pr_crit(fmt, ...)	printk(pr_fmt(fmt), ##__VA_ARGS__)
#define pr_info(fmt, ...)	printk(pr_fmt(fmt), ##__VA_ARGS__)
#define pr_debug(fmt, ...)	printk(pr_fmt(fmt), ##__VA_ARGS__)
#define pr_alert(fmt, ...)	printk(pr_fmt(fmt), ##__VA_ARGS__)

#define kobj_to_dev(__kobj)	container_of_const(__kobj, struct device, kobj)

/* define the function attributes macro in the linux kernel as empty macro here */
#define __must_check
#define __signed_wrap
#define __fix_address
#define __kernel
#define __user
#define __iomem
#define __percpu
#define __rcu

#define __packed __attribute__((packed))
#define __force __attribute__((force))
#define __aligned(x) __attribute__((aligned(x)))
#define fallthrough __attribute__((fallthrough))

/*
 * Optional: only supported since gcc >= 15
 * Optional: only supported since clang >= 18
 *
 *   gcc: https://gcc.gnu.org/bugzilla/show_bug.cgi?id=108896
 * clang: https://github.com/llvm/llvm-project/pull/76348
 *
 * __bdos on clang < 19.1.2 can erroneously return 0:
 * https://github.com/llvm/llvm-project/pull/110497
 *
 * __bdos on clang < 19.1.3 can be off by 4:
 * https://github.com/llvm/llvm-project/pull/112636
 */
#ifdef CONFIG_CC_HAS_COUNTED_BY
#define __counted_by(member)		__attribute__((__counted_by__(member)))
#else
#define __counted_by(member)
#endif

#ifndef cpu_to_be16
#define cpu_to_be16 __cpu_to_be16
#endif

#ifndef cpu_to_le16
#define cpu_to_le16 __cpu_to_le16
#endif

#ifndef le16_to_cpu
#define le16_to_cpu __le16_to_cpu
#endif

#ifndef le32_to_cpu
#define le32_to_cpu __le32_to_cpu
#endif

#ifndef cpu_to_le32
#define cpu_to_le32 __cpu_to_le32
#endif

#ifndef be32_to_cpu
#define be32_to_cpu __be32_to_cpu
#endif

#ifndef le64_to_cpu
#define le64_to_cpu __le64_to_cpu
#endif

#ifndef cpu_to_be16
#define cpu_to_be16 __cpu_to_be16
#endif

#ifndef cpu_to_be32
#define cpu_to_be32 __cpu_to_be32
#endif

#ifndef cpu_to_be64
#define cpu_to_be64 __cpu_to_be64
#endif

/*
 * do_div - returns 2 values: calculate remainder and update new dividend
 * @n: uint64_t dividend (will be updated)
 * @base: uint32_t divisor
 *
 * Summary:
 * ``uint32_t remainder = n % base;``
 * ``n = n / base;``
 *
 * Return: (uint32_t)remainder
 *
 * NOTE: macro parameter @n is evaluated multiple times,
 * beware of side effects!
 */
# define do_div(n,base) ({					\
	uint32_t __base = (base);				\
	uint32_t __rem;						\
	__rem = ((uint64_t)(n)) % __base;			\
	(n) = ((uint64_t)(n)) / __base;				\
	__rem;							\
 })

#ifndef htonl
#if __BYTE_ORDER == __BIG_ENDIAN
#define htonl(x) x
#else
#define htonl(x) __builtin_bswap32(x)
#endif
#endif

#define rb_parent(r)   ((struct rb_node *)((r)->__rb_parent_color & ~3))
#define	rb_entry(ptr, type, member) container_of(ptr, type, member)
#define RB_ROOT (struct rb_root) { NULL, }
#define RB_ROOT_CACHED (struct rb_root_cached) { {NULL, }, NULL }

#define __rb_color(pc)     ((pc) & 1)
#define __rb_is_black(pc)  __rb_color(pc)
#define __rb_is_red(pc)    (!__rb_color(pc))
#define rb_color(rb)       __rb_color((rb)->__rb_parent_color)
#define rb_is_red(rb)      __rb_is_red((rb)->__rb_parent_color)
#define rb_is_black(rb)    __rb_is_black((rb)->__rb_parent_color)

#define rcu_assign_pointer(p, v)					      \
do {									      \
	uintptr_t _r_a_p__v = (uintptr_t)(v);				      \
									      \
	if (!__builtin_constant_p(v) || (_r_a_p__v) != (uintptr_t)NULL)      \
		WRITE_ONCE((p), (typeof(p))(_r_a_p__v));		      \
	else								      \
		WRITE_ONCE((p), (typeof(p))(uintptr_t)NULL);		      \
} while (0)

/*
 * rcu_dereference_all() - fetch RCU-all-protected pointer for dereferencing
 * @p: The pointer to read, prior to dereferencing
 *
 * Makes rcu_dereference_check() do the dirty work.
 */
#define rcu_dereference_all(p) rcu_dereference_all_check(p, 0)

/*
 * rcu_access_pointer() - fetch RCU pointer with no dereferencing
 * @p: The pointer to read
 *
 * Return the value of the specified RCU-protected pointer, but omit the
 * lockdep checks for being in an RCU read-side critical section.  This is
 * useful when the value of this pointer is accessed, but the pointer is
 * not dereferenced, for example, when testing an RCU-protected pointer
 * against NULL.  Although rcu_access_pointer() may also be used in cases
 * where update-side locks prevent the value of the pointer from changing,
 * you should instead use rcu_dereference_protected() for this use case.
 * Within an RCU read-side critical section, there is little reason to
 * use rcu_access_pointer().
 *
 * It is usually best to test the rcu_access_pointer() return value
 * directly in order to avoid accidental dereferences being introduced
 * by later inattentive changes.  In other words, assigning the
 * rcu_access_pointer() return value to a local variable results in an
 * accident waiting to happen.
 *
 * It is also permissible to use rcu_access_pointer() when read-side
 * access to the pointer was removed at least one grace period ago, as is
 * the case in the context of the RCU callback that is freeing up the data,
 * or after a synchronize_rcu() returns.  This can be useful when tearing
 * down multi-linked structures after a grace period has elapsed.  However,
 * rcu_dereference_protected() is normally preferred for this use case.
 */
#define rcu_access_pointer(p) __rcu_access_pointer((p), __UNIQUE_ID(rcu), __rcu)

/*
 * Prefer C11 _Generic for better compile-times and simpler code. Note: 'char'
 * is not type-compatible with 'signed char', and we define a separate case.
 */
#define __scalar_type_to_expr_cases(type)				\
		unsigned type:	(unsigned type)0,			\
		signed type:	(signed type)0

#define __unqual_scalar_typeof(x) typeof(				\
		_Generic((x),						\
			 char:	(char)0,				\
			 __scalar_type_to_expr_cases(char),		\
			 __scalar_type_to_expr_cases(short),		\
			 __scalar_type_to_expr_cases(int),		\
			 __scalar_type_to_expr_cases(long),		\
			 __scalar_type_to_expr_cases(long long),	\
			 default: (x)))

#ifndef __READ_ONCE
#define __READ_ONCE(x)	(*(const volatile __unqual_scalar_typeof(x) *)&(x))
#endif

#define READ_ONCE(x)							\
({									\
	__READ_ONCE(x);							\
})

#define __WRITE_ONCE(x, val)						\
do {									\
	*(volatile typeof(x) *)&(x) = (val);				\
} while (0)

#define WRITE_ONCE(x, val)						\
do {									\
	__WRITE_ONCE(x, val);						\
} while (0)

#define container_of(ptr, type, member)                                        \
        ({                                                                     \
                const typeof(((type *)0)->member) *__mptr = ((void *)(ptr));   \
                (type *)((char *)__mptr - offsetof(type, member));             \
        })

/*
 * container_of_const - cast a member of a structure out to the containing
 *			structure and preserve the const-ness of the pointer
 * @ptr:		the pointer to the member
 * @type:		the type of the container struct this is embedded in.
 * @member:		the name of the member within the struct.
 *
 * Always prefer container_of_const() instead of container_of() in new code.
 */
#define container_of_const(ptr, type, member)				\
	_Generic(ptr,							\
		const typeof(*(ptr)) *: ((const type *)container_of(ptr, type, member)),\
		default: ((type *)container_of(ptr, type, member))	\
	)

#define __branch_check__(x, expect, is_constant)                               \
        ({                                                                     \
                long ______r;                                                  \
                ______r = __builtin_expect(!!(x), expect);                     \
                ______r;                                                       \
        })

/*
 * Check at compile time that something is of a particular type.
 * Always evaluates to 1 so you may use it easily in comparisons.
 */
#define typecheck(type,x) \
({	type __dummy; \
	typeof(x) __dummy2; \
	(void)(&__dummy == &__dummy2); \
	1; \
})

/*
 * Check at compile time that 'function' is a certain type, or is a pointer
 * to that type (needs to use typedef for the function type.)
 */
#define typecheck_fn(type,function) \
({	typeof(type) __tmp = function; \
	(void)__tmp; \
})

/*
 * Check at compile time that something is a pointer type.
 */
#define typecheck_pointer(x) \
({	typeof(x) __dummy; \
	(void)sizeof(*__dummy); \
	1; \
})

/*
 * time_after - returns true if the time a is after time b.
 * @a: first comparable as unsigned long
 * @b: second comparable as unsigned long
 *
 * Do this with "<0" and ">=0" to only test the sign of the result. A
 * good compiler would generate better code (and a really good compiler
 * wouldn't care). Gcc is currently neither.
 *
 * Return: %true is time a is after time b, otherwise %false.
 */
#define time_after(a,b)		\
	(typecheck(unsigned long, a) && \
	 typecheck(unsigned long, b) && \
	 ((long)((b) - (a)) < 0))
/*
 * time_before - returns true if the time a is before time b.
 * @a: first comparable as unsigned long
 * @b: second comparable as unsigned long
 *
 * Return: %true is time a is before time b, otherwise %false.
 */
#define time_before(a,b)	time_after(b,a)

#ifndef likely
#define likely(x) (__branch_check__(x, 1, __builtin_constant_p(x)))
#endif

#ifndef unlikely
#define unlikely(x) (__branch_check__(x, 0, __builtin_constant_p(x)))
#endif

#define __get_unaligned_t(type, ptr) ({                                                         \
        const struct { type x; } __attribute__((packed)) *__pptr = (typeof(__pptr))(ptr);       \
        __pptr->x;                                                                              \
})

#define REPEAT_BYTE(x)		((~0ul / 0xff) * (x))
#define WORD_AT_A_TIME_CONSTANTS { REPEAT_BYTE(0x01), REPEAT_BYTE(0x80) }

#define hex_asc_lo(x)		hex_asc[((x) & 0x0f)]
#define hex_asc_hi(x)		hex_asc[((x) & 0xf0) >> 4]

#define get_unaligned(ptr)      __get_unaligned_t(typeof(*(ptr)), (ptr))
#define __get_next(t, insn)     ({ t r = get_unaligned((t *)(insn)->next_byte); (insn)->next_byte += sizeof(t); leXX_to_cpu(t, r); })

#define validate_next(t, insn, n) ((insn)->next_byte + sizeof(t) + n <= (insn)->end_kaddr)
#define get_next(t, insn)       ({ if (unlikely(!validate_next(t, insn, 0))) goto err_out; __get_next(t, insn); })

/* element iteration helpers */
#define for_each_element(_elem, _data, _datalen)			\
	for (_elem = (const struct element *)(_data);			\
	     (const u8 *)(_data) + (_datalen) - (const u8 *)_elem >=	\
		(int)sizeof(*_elem) &&					\
	     (const u8 *)(_data) + (_datalen) - (const u8 *)_elem >=	\
		(int)sizeof(*_elem) + _elem->datalen;			\
	     _elem = (const struct element *)(_elem->data + _elem->datalen))

#define for_each_element_id(element, _id, data, datalen)		\
	for_each_element(element, data, datalen)			\
		if (element->id == (_id))

#define mod_mem_type_is_data(type) (!mod_mem_type_is_text(type))

#define for_each_mod_mem_type(type)                     \
        for (enum mod_mem_type (type) = 0;              \
             (type) < MOD_MEM_NUM_TYPES; (type)++)

#define for_class_mod_mem_type(type, class)             \
        for_each_mod_mem_type(type)                     \
                if (mod_mem_type_is_##class(type))

#define mod_mem_type_is_core_data(type)                 \
        (mod_mem_type_is_core(type) &&                  \
         mod_mem_type_is_data(type))

#define mod_mem_type_is_init(type)      \
        ((type) == MOD_INIT_TEXT ||     \
         (type) == MOD_INIT_DATA ||     \
         (type) == MOD_INIT_RODATA)

#define mod_mem_type_is_core(type) (!mod_mem_type_is_init(type))

#define mod_mem_type_is_text(type)      \
         ((type) == MOD_TEXT ||         \
          (type) == MOD_INIT_TEXT)

#ifdef __WIN64__
#define PAGE_ALIGN(addr)	ALIGN(addr, 4096)
#else
#define PAGE_ALIGN(addr)        ALIGN(addr, sysconf(_SC_PAGE_SIZE))
#endif
#define ALIGN(x, a)             __ALIGN_KERNEL((x), (a))
#define ALIGN_DOWN(x, a)	__ALIGN_KERNEL((x) - ((a) - 1), (a))
#define SH_ENTSIZE_TYPE_BITS    4
#define SH_ENTSIZE_TYPE_SHIFT   (BITS_PER_LONG - SH_ENTSIZE_TYPE_BITS)
#define SH_ENTSIZE_TYPE_MASK    ((1ULL << SH_ENTSIZE_TYPE_BITS) - 1ULL)
#define SH_ENTSIZE_OFFSET_MASK  ((1ULL << (BITS_PER_LONG - SH_ENTSIZE_TYPE_BITS)) - 1ULL)

#define NSEC_PER_SEC 1000000000ULL
#define USEC_PER_SEC 1000000ULL
#define MSEC_PER_SEC 1000ULL

#define MIN(a,b) (((a)<(b))?(a):(b))
#define MAX(a,b) (((a)>(b))?(a):(b))

#define min(a,b) (((a)<(b))?(a):(b))
#define max(a,b) (((a)>(b))?(a):(b))

#define BITMAP_FIRST_WORD_MASK(start) (~0UL << ((start) & (BITS_PER_LONG - 1)))
#define BITMAP_LAST_WORD_MASK(nbits) (~0UL >> (-(nbits) & (BITS_PER_LONG - 1)))

#define bitmap_size(nbits)	(ALIGN(nbits, BITS_PER_LONG) / BITS_PER_BYTE)

/*
 * Common helper for find_bit() function family
 * @FETCH: The expression that fetches and pre-processes each word of bitmap(s)
 * @MUNGE: The expression that post-processes a word containing found bit (may be empty)
 * @size: The bitmap size in bits
 */
#define FIND_FIRST_BIT(FETCH, MUNGE, size)					\
({										\
	unsigned long idx, val, sz = (size);					\
										\
	for (idx = 0; idx * BITS_PER_LONG < sz; idx++) {			\
		val = (FETCH);							\
		if (val) {							\
			sz = min(idx * BITS_PER_LONG + __ffs(MUNGE(val)), sz);	\
			break;							\
		}								\
	}									\
										\
	sz;									\
})

/*
 * Common helper for find_next_bit() function family
 * @FETCH: The expression that fetches and pre-processes each word of bitmap(s)
 * @MUNGE: The expression that post-processes a word containing found bit (may be empty)
 * @size: The bitmap size in bits
 * @start: The bitnumber to start searching at
 */
#define FIND_NEXT_BIT(FETCH, MUNGE, size, start)				\
({										\
	unsigned long mask, idx, tmp, sz = (size), __start = (start);		\
										\
	if (unlikely(__start >= sz))						\
		goto out;							\
										\
	mask = MUNGE(BITMAP_FIRST_WORD_MASK(__start));				\
	idx = __start / BITS_PER_LONG;						\
										\
	for (tmp = (FETCH) & mask; !tmp; tmp = (FETCH)) {			\
		if ((idx + 1) * BITS_PER_LONG >= sz)				\
			goto out;						\
		idx++;								\
	}									\
										\
	sz = min(idx * BITS_PER_LONG + __ffs(MUNGE(tmp)), sz);			\
out:										\
	sz;									\
})

#define FIND_NTH_BIT(FETCH, size, num)						\
({										\
	unsigned long sz = (size), nr = (num), idx, w, tmp;			\
										\
	for (idx = 0; (idx + 1) * BITS_PER_LONG <= sz; idx++) {			\
		if (idx * BITS_PER_LONG + nr >= sz)				\
			goto out;						\
										\
		tmp = (FETCH);							\
		w = hweight_long(tmp);						\
		if (w > nr)							\
			goto found;						\
										\
		nr -= w;							\
	}									\
										\
	if (sz % BITS_PER_LONG)							\
		tmp = (FETCH) & BITMAP_LAST_WORD_MASK(sz);			\
found:										\
	sz = idx * BITS_PER_LONG + fns(tmp, nr);				\
out:										\
	sz;									\
})

#ifndef PAGE_SHIFT
#define PAGE_SHIFT 12
#endif

#undef  SHF_WRITE
#undef  SHF_ALLOC
#undef  SHF_EXECINSTR

#define SHF_WRITE               0x1
#define SHF_ALLOC               0x2
#define SHF_EXECINSTR           0x4
#define SHF_RELA_LIVEPATCH      0x00100000
#define SHF_RO_AFTER_INIT       0x00200000
#define SHF_MASKPROC            0xf0000000

#undef ELF_ST_BIND
#undef ELF_ST_TYPE
#undef ELF32_ST_BIND
#undef ELF32_ST_TYPE
#undef ELF64_ST_BIND
#undef ELF64_ST_TYPE

#define ELF_ST_BIND(x)          ((x) >> 4)
#define ELF_ST_TYPE(x)          ((x) & 0xf)
#define ELF32_ST_BIND(x)        ELF_ST_BIND(x)
#define ELF32_ST_TYPE(x)        ELF_ST_TYPE(x)
#define ELF64_ST_BIND(x)        ELF_ST_BIND(x)
#define ELF64_ST_TYPE(x)        ELF_ST_TYPE(x)

/*
 * list_entry - get the struct for this entry
 * @ptr:	the &struct list_head pointer.
 * @type:	the type of the struct this is embedded in.
 * @member:	the name of the list_head within the struct.
 */
#define list_entry(ptr, type, member) \
	container_of(ptr, type, member)

/*
 * list_entry_rcu - get the struct for this entry
 * @ptr:        the &struct list_head pointer.
 * @type:       the type of the struct this is embedded in.
 * @member:     the name of the list_head within the struct.
 *
 * This primitive may safely run concurrently with the _rcu list-mutation
 * primitives such as list_add_rcu() as long as it's guarded by rcu_read_lock().
 */
#define list_entry_rcu(ptr, type, member) \
	container_of(READ_ONCE(ptr), type, member)

/*
 * list_first_entry - get the first element from a list
 * @ptr:	the list head to take the element from.
 * @type:	the type of the struct this is embedded in.
 * @member:	the name of the list_head within the struct.
 *
 * Note, that list is expected to be not empty.
 */
#define list_first_entry(ptr, type, member) \
	list_entry((ptr)->next, type, member)

/*
 * list_last_entry - get the last element from a list
 * @ptr:	the list head to take the element from.
 * @type:	the type of the struct this is embedded in.
 * @member:	the name of the list_head within the struct.
 *
 * Note, that list is expected to be not empty.
 */
#define list_last_entry(ptr, type, member) \
	list_entry((ptr)->prev, type, member)

/*
 * list_first_entry_or_null - get the first element from a list
 * @ptr:	the list head to take the element from.
 * @type:	the type of the struct this is embedded in.
 * @member:	the name of the list_head within the struct.
 *
 * Note that if the list is empty, it returns NULL.
 */
#define list_first_entry_or_null(ptr, type, member) ({ \
	struct list_head *head__ = (ptr); \
	struct list_head *pos__ = READ_ONCE(head__->next); \
	pos__ != head__ ? list_entry(pos__, type, member) : NULL; \
})

/*
 * list_last_entry_or_null - get the last element from a list
 * @ptr:	the list head to take the element from.
 * @type:	the type of the struct this is embedded in.
 * @member:	the name of the list_head within the struct.
 *
 * Note that if the list is empty, it returns NULL.
 */
#define list_last_entry_or_null(ptr, type, member) ({ \
	struct list_head *head__ = (ptr); \
	struct list_head *pos__ = READ_ONCE(head__->prev); \
	pos__ != head__ ? list_entry(pos__, type, member) : NULL; \
})

/*
 * list_next_entry - get the next element in list
 * @pos:	the type * to cursor
 * @member:	the name of the list_head within the struct.
 */
#define list_next_entry(pos, member) \
	list_entry((pos)->member.next, typeof(*(pos)), member)

/*
 * list_next_entry_circular - get the next element in list
 * @pos:	the type * to cursor.
 * @head:	the list head to take the element from.
 * @member:	the name of the list_head within the struct.
 *
 * Wraparound if pos is the last element (return the first element).
 * Note, that list is expected to be not empty.
 */
#define list_next_entry_circular(pos, head, member) \
	(list_is_last(&(pos)->member, head) ? \
	list_first_entry(head, typeof(*(pos)), member) : list_next_entry(pos, member))

/*
 * list_prev_entry - get the prev element in list
 * @pos:	the type * to cursor
 * @member:	the name of the list_head within the struct.
 */
#define list_prev_entry(pos, member) \
	list_entry((pos)->member.prev, typeof(*(pos)), member)

/*
 * list_prev_entry_circular - get the prev element in list
 * @pos:	the type * to cursor.
 * @head:	the list head to take the element from.
 * @member:	the name of the list_head within the struct.
 *
 * Wraparound if pos is the first element (return the last element).
 * Note, that list is expected to be not empty.
 */
#define list_prev_entry_circular(pos, head, member) \
	(list_is_first(&(pos)->member, head) ? \
	list_last_entry(head, typeof(*(pos)), member) : list_prev_entry(pos, member))

/*
 * list_entry_is_head - test if the entry points to the head of the list
 * @pos:	the type * to cursor
 * @head:	the head for your list.
 * @member:	the name of the list_head within the struct.
 */
#define list_entry_is_head(pos, head, member)				\
	list_is_head(&pos->member, (head))

/*
 * list_for_each	-	iterate over a list
 * @pos:	the &struct list_head to use as a loop cursor.
 * @head:	the head for your list.
 */
#define list_for_each(pos, head) \
	for (pos = (head)->next; !list_is_head(pos, (head)); pos = pos->next)

/*
 * list_for_each_continue - continue iteration over a list
 * @pos:	the &struct list_head to use as a loop cursor.
 * @head:	the head for your list.
 *
 * Continue to iterate over a list, continuing after the current position.
 */
#define list_for_each_continue(pos, head) \
	for (pos = pos->next; !list_is_head(pos, (head)); pos = pos->next)

/*
 * list_for_each_prev	-	iterate over a list backwards
 * @pos:	the &struct list_head to use as a loop cursor.
 * @head:	the head for your list.
 */
#define list_for_each_prev(pos, head) \
	for (pos = (head)->prev; !list_is_head(pos, (head)); pos = pos->prev)

/*
 * list_for_each_safe - iterate over a list safe against removal of list entry
 * @pos:	the &struct list_head to use as a loop cursor.
 * @n:		another &struct list_head to use as temporary storage
 * @head:	the head for your list.
 */
#define list_for_each_safe(pos, n, head) \
	for (pos = (head)->next, n = pos->next; \
	     !list_is_head(pos, (head)); \
	     pos = n, n = pos->next)

/*
 * list_for_each_prev_safe - iterate over a list backwards safe against removal of list entry
 * @pos:	the &struct list_head to use as a loop cursor.
 * @n:		another &struct list_head to use as temporary storage
 * @head:	the head for your list.
 */
#define list_for_each_prev_safe(pos, n, head) \
	for (pos = (head)->prev, n = pos->prev; \
	     !list_is_head(pos, (head)); \
	     pos = n, n = pos->prev)

/*
 * list_for_each_entry	-	iterate over list of given type
 * @pos:	the type * to use as a loop cursor.
 * @head:	the head for your list.
 * @member:	the name of the list_head within the struct.
 */
#define list_for_each_entry(pos, head, member)				\
	for (pos = list_first_entry(head, typeof(*pos), member);	\
	     !list_entry_is_head(pos, head, member);			\
	     pos = list_next_entry(pos, member))

/*
 * list_for_each_entry_safe - iterate over list of given type safe against removal of list entry
 * @pos:	the type * to use as a loop cursor.
 * @n:		another type * to use as temporary storage
 * @head:	the head for your list.
 * @member:	the name of the list_head within the struct.
 */
#define list_for_each_entry_safe(pos, n, head, member)			\
	for (pos = list_first_entry(head, typeof(*pos), member),	\
		n = list_next_entry(pos, member);			\
	     !list_entry_is_head(pos, head, member); 			\
	     pos = n, n = list_next_entry(n, member))

/*
 * list_for_each_entry_rcu	-	iterate over rcu list of given type
 * @pos:	the type * to use as a loop cursor.
 * @head:	the head for your list.
 * @member:	the name of the list_head within the struct.
 * @cond:	optional lockdep expression if called from non-RCU protection.
 *
 * This list-traversal primitive may safely run concurrently with
 * the _rcu list-mutation primitives such as list_add_rcu()
 * as long as the traversal is guarded by rcu_read_lock().
 */
#define list_for_each_entry_rcu(pos, head, member, cond...)		\
	for (pos = list_entry_rcu((head)->next, typeof(*pos), member);	\
		&pos->member != (head);					\
		pos = list_entry_rcu(pos->member.next, typeof(*pos), member))


#define hlist_entry(ptr, type, member) container_of(ptr,type,member)

#define hlist_for_each(pos, head) \
	for (pos = (head)->first; pos ; pos = pos->next)

#define hlist_for_each_safe(pos, n, head) \
	for (pos = (head)->first; pos && ({ n = pos->next; 1; }); \
	     pos = n)

#define hlist_entry_safe(ptr, type, member) \
	({ typeof(ptr) ____ptr = (ptr); \
	   ____ptr ? hlist_entry(____ptr, type, member) : NULL; \
	})

/*
 * hlist_for_each_entry	- iterate over list of given type
 * @pos:	the type * to use as a loop cursor.
 * @head:	the head for your list.
 * @member:	the name of the hlist_node within the struct.
 */
#define hlist_for_each_entry(pos, head, member)				\
	for (pos = hlist_entry_safe((head)->first, typeof(*(pos)), member);\
	     pos;							\
	     pos = hlist_entry_safe((pos)->member.next, typeof(*(pos)), member))

/*
 * hlist_for_each_entry_continue - iterate over a hlist continuing after current point
 * @pos:	the type * to use as a loop cursor.
 * @member:	the name of the hlist_node within the struct.
 */
#define hlist_for_each_entry_continue(pos, member)			\
	for (pos = hlist_entry_safe((pos)->member.next, typeof(*(pos)), member);\
	     pos;							\
	     pos = hlist_entry_safe((pos)->member.next, typeof(*(pos)), member))

/*
 * hlist_for_each_entry_from - iterate over a hlist continuing from current point
 * @pos:	the type * to use as a loop cursor.
 * @member:	the name of the hlist_node within the struct.
 */
#define hlist_for_each_entry_from(pos, member)				\
	for (; pos;							\
	     pos = hlist_entry_safe((pos)->member.next, typeof(*(pos)), member))

/*
 * hlist_for_each_entry_safe - iterate over list of given type safe against removal of list entry
 * @pos:	the type * to use as a loop cursor.
 * @n:		a &struct hlist_node to use as temporary storage
 * @head:	the head for your list.
 * @member:	the name of the hlist_node within the struct.
 */
#define hlist_for_each_entry_safe(pos, n, head, member) 		\
	for (pos = hlist_entry_safe((head)->first, typeof(*pos), member);\
	     pos && ({ n = pos->member.next; 1; });			\
	     pos = hlist_entry_safe(n, typeof(*pos), member))


#define rht_dereference(p, ht) \
	rcu_dereference_protected(p, lockdep_rht_mutex_is_held(ht))

#define rht_dereference_rcu(p, ht) \
	rcu_dereference_all_check(p, lockdep_rht_mutex_is_held(ht))

#define rht_dereference_bucket(p, tbl, hash) \
	rcu_dereference_protected(p, lockdep_rht_bucket_is_held(tbl, hash))

#define rht_dereference_bucket_rcu(p, tbl, hash) \
	rcu_dereference_all_check(p, lockdep_rht_bucket_is_held(tbl, hash))

#define rht_entry(tpos, pos, member) \
	({ tpos = container_of(pos, typeof(*tpos), member); 1; })

/*
 * rhl_for_each_rcu - iterate over rcu hash table list
 * @pos:	the &struct rlist_head to use as a loop cursor.
 * @list:	the head of the list
 *
 * This hash chain list-traversal primitive should be used on the
 * list returned by rhltable_lookup.
 */
#define rhl_for_each_rcu(pos, list)					\
	for (pos = list; pos; pos = rcu_dereference_all(pos->next))

/*
 * rhl_for_each_entry_rcu - iterate over rcu hash table list of given type
 * @tpos:	the type * to use as a loop cursor.
 * @pos:	the &struct rlist_head to use as a loop cursor.
 * @list:	the head of the list
 * @member:	name of the &struct rlist_head within the hashable struct.
 *
 * This hash chain list-traversal primitive should be used on the
 * list returned by rhltable_lookup.
 */
#define rhl_for_each_entry_rcu(tpos, pos, list, member)			\
	for (pos = list; pos && rht_entry(tpos, pos, member);		\
	     pos = rcu_dereference_all(pos->next))

#define struct_group_tagged(TAG, NAME, MEMBERS...)                             \
        __struct_group(TAG, NAME, /* no attrs */, MEMBERS)
#define struct_group(NAME, MEMBERS...)                                         \
        __struct_group(/* no tag */, NAME, /* no attrs */, MEMBERS)

#define __scalar_type_to_expr_cases(type)                               		\
                unsigned type:  (unsigned type)0,                       		\
                signed type:    (signed type)0

#define __unqual_scalar_typeof(x) typeof(                               		\
                _Generic((x),                                           		\
                         char:  (char)0,                                		\
                         __scalar_type_to_expr_cases(char),             		\
                         __scalar_type_to_expr_cases(short),            		\
                         __scalar_type_to_expr_cases(int),              		\
                         __scalar_type_to_expr_cases(long),             		\
                         __scalar_type_to_expr_cases(long long),        		\
                         default: (x)))

#ifndef __READ_ONCE
        #define __READ_ONCE(x)  (*(const volatile __unqual_scalar_typeof(x) *)&(x))
#endif

#define READ_ONCE(x)                                                    		\
({                                                                      		\
        __READ_ONCE(x);                                                 		\
})

#define ___PASTE(a,b) 			a##b
#define __PASTE(a,b) 			___PASTE(a,b)

#define __UNIQUE_ID(prefix) 		__PASTE(__PASTE(__UNIQUE_ID_, prefix), __COUNTER__)

#define rcu_check_sparse(p, space)
#define RCU_INITIALIZER(v)		(typeof(*(v)) __force __rcu *)(v)
#define __rcu_dereference_check(p, local, c, space) \
({ \
	/* Dependency order vs. p above. */ \
	typeof(*p) *local = (typeof(*p) *__force)READ_ONCE(p); \
	rcu_check_sparse(p, space); \
	((typeof(*p) __force __kernel *)(local)); \
})
#define __rcu_access_pointer(p, local, space) \
({ \
	typeof(*p) *local = (typeof(*p) *__force)READ_ONCE(p); \
	rcu_check_sparse(p, space); \
	((typeof(*p) __force __kernel *)(local)); \
})
#define __rcu_dereference_protected(p, local, c, space) \
({ \
	rcu_check_sparse(p, space); \
	((typeof(*p) __force __kernel *)(p)); \
})

/*
 * RCU_INIT_POINTER() - initialize an RCU protected pointer
 * @p: The pointer to be initialized.
 * @v: The value to initialized the pointer to.
 *
 * Initialize an RCU-protected pointer in special cases where readers
 * do not need ordering constraints on the CPU or the compiler.  These
 * special cases are:
 *
 * 1.	This use of RCU_INIT_POINTER() is NULLing out the pointer *or*
 * 2.	The caller has taken whatever steps are required to prevent
 *	RCU readers from concurrently accessing this pointer *or*
 * 3.	The referenced data structure has already been exposed to
 *	readers either at compile time or via rcu_assign_pointer() *and*
 *
 *	a.	You have not made *any* reader-visible changes to
 *		this structure since then *or*
 *	b.	It is OK for readers accessing this structure from its
 *		new location to see the old state of the structure.  (For
 *		example, the changes were to statistical counters or to
 *		other state where exact synchronization is not required.)
 *
 * Failure to follow these rules governing use of RCU_INIT_POINTER() will
 * result in impossible-to-diagnose memory corruption.  As in the structures
 * will look OK in crash dumps, but any concurrent RCU readers might
 * see pre-initialized values of the referenced data structure.  So
 * please be very careful how you use RCU_INIT_POINTER()!!!
 *
 * If you are creating an RCU-protected linked structure that is accessed
 * by a single external-to-structure RCU-protected pointer, then you may
 * use RCU_INIT_POINTER() to initialize the internal RCU-protected
 * pointers, but you must use rcu_assign_pointer() to initialize the
 * external-to-structure pointer *after* you have completely initialized
 * the reader-accessible portions of the linked structure.
 *
 * Note that unlike rcu_assign_pointer(), RCU_INIT_POINTER() provides no
 * ordering guarantees for either the CPU or the compiler.
 */
#define RCU_INIT_POINTER(p, v) \
	do { \
		rcu_check_sparse(p, __rcu); \
		WRITE_ONCE(p, RCU_INITIALIZER(v)); \
	} while (0)

#define rcu_dereference_check(p, c) 	__rcu_dereference_check((p), __UNIQUE_ID(rcu), c || 0, __rcu)

#define rcu_dereference(p)		rcu_dereference_check(p, 0)
#define rcu_dereference_protected(p, c)	__rcu_dereference_protected((p), __UNIQUE_ID(rcu), (c), __rcu)

#define __COUNT_ARGS(_0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _n, X...) _n

#define COUNT_ARGS(X...) 		__COUNT_ARGS(, ##X, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0)

#define CONCATENATE(a, b)		__CONCAT(a, b)

#ifdef __WIN64__
#define strscpy(dst, src, ...)		exsul_sized_strscpy(dst, src, __VA_ARGS__)
#else
#define strscpy(dst, src, ...)		CONCATENATE(__strscpy, COUNT_ARGS(__VA_ARGS__))(dst, src, __VA_ARGS__)
#endif

#define __strscpy1(dst, src, size)	exsul_sized_strscpy(dst, src, size)

#define tolower(c)			__tolower(c)
#define toupper(c)			__toupper(c)

#define __ismask(x)			(_ctype[(int)(unsigned char)(x)])

#define isalnum(c)			((__ismask(c)&(_U|_L|_D)) != 0)
#define isalpha(c)			((__ismask(c)&(_U|_L)) != 0)
#define iscntrl(c)			((__ismask(c)&(_C)) != 0)

#define isgraph(c)			((__ismask(c)&(_P|_U|_L|_D)) != 0)
#define islower(c)			((__ismask(c)&(_L)) != 0)
#define isprint(c)			((__ismask(c)&(_P|_U|_L|_D|_SP)) != 0)
#define ispunct(c)			((__ismask(c)&(_P)) != 0)

/* Note: isspace() must return false for %NUL-terminator */
#define isspace(c)			((__ismask(c)&(0x20)) != 0)
#define isupper(c)			((__ismask(c)&(_U)) != 0)
#define isxdigit(c)			((__ismask(c)&(_D|_X)) != 0)

#ifdef ENABLE_UNWIND_DEBUGGING
#undef _U
#undef _L
#undef _D
#undef _C
#undef _P
#undef _S
#undef _X
#undef _SP
#endif

#define _U				0x01	/* upper */
#define _L				0x02	/* lower */
#define _D				0x04	/* digit */
#define _C				0x08	/* cntrl */
#define _P				0x10	/* punct */
#define _S				0x20	/* white space (space/lf/tab) */
#define _X				0x40	/* hex digit */
#define _SP				0x80	/* hard space (0x20) */

/*
 * roundup_pow_of_two - round the given value up to nearest power of two
 * @n: parameter
 *
 * round the given value up to the nearest power of two
 * - the result is undefined when n == 0
 * - this can be used to initialise global variables from constant data
 */
#define roundup_pow_of_two(n)			\
(						\
	__builtin_constant_p(n) ? (		\
		((n) == 1) ? 1 :		\
		(1UL << (ilog2((n) - 1) + 1))	\
				   ) :		\
	__roundup_pow_of_two(n)			\
 )

/*
 * rounddown_pow_of_two - round the given value down to nearest power of two
 * @n: parameter
 *
 * round the given value down to the nearest power of two
 * - the result is undefined when n == 0
 * - this can be used to initialise global variables from constant data
 */
#define rounddown_pow_of_two(n)			\
(						\
	__builtin_constant_p(n) ? (		\
		(1UL << ilog2(n))) :		\
	__rounddown_pow_of_two(n)		\
 )

#ifndef ARCH_INDEPENDENT_BITOPS
/*
 * Many architecture-specific non-atomic bitops contain inline asm code and due
 * to that the compiler can't optimize them to compile-time expressions or
 * constants. In contrary, generic_*() helpers are defined in pure C and
 * compilers optimize them just well.
 * Therefore, to make `unsigned long foo = 0; __set_bit(BAR, &foo)` effectively
 * equal to `unsigned long foo = BIT(BAR)`, pick the generic C alternative when
 * the arguments can be resolved at compile time. That expression itself is a
 * constant and doesn't bring any functional changes to the rest of cases.
 * The casts to `uintptr_t` are needed to mitigate `-Waddress` warnings when
 * passing a bitmap from .bss or .data (-> `!!addr` is always true).
 */
#define bitop(op, nr, addr)						\
	((__builtin_constant_p(nr) &&					\
	  __builtin_constant_p((uintptr_t)(addr) != (uintptr_t)NULL) &&	\
	  (uintptr_t)(addr) != (uintptr_t)NULL &&			\
	  __builtin_constant_p(*(const unsigned long *)(addr))) ?	\
	 const##op(nr, addr) : op(nr, addr))

/*
 * The following macros are non-atomic versions of their non-underscored
 * counterparts.
 */
#define __set_bit(nr, addr)		bitop(___set_bit, nr, addr)
#define __clear_bit(nr, addr)		bitop(___clear_bit, nr, addr)
#define __change_bit(nr, addr)		bitop(___change_bit, nr, addr)
#define __test_and_set_bit(nr, addr)	bitop(___test_and_set_bit, nr, addr)
#define __test_and_clear_bit(nr, addr)	bitop(___test_and_clear_bit, nr, addr)
#define __test_and_change_bit(nr, addr)	bitop(___test_and_change_bit, nr, addr)

#define test_bit(nr, addr)		bitop(_test_bit, nr, addr)
#define test_bit_acquire(nr, addr)	bitop(_test_bit_acquire, nr, addr)

#endif

/* Nanosecond scalar representation for kernel time values */
typedef s64	ktime_t;

/*
 * The type used for indexing onto a disc or disc partition.
 *
 * Linux always considers sectors to be 512 bytes long independently
 * of the devices real block size.
 *
 * blkcnt_t is the type of the inode's block count.
 */
typedef u64 sector_t;

typedef struct refcount_struct {
	atomic_uint refs;
}refcount_t;

struct kref {
	refcount_t refcount;
};

enum {
	LINK_CAPA_10HD,
	LINK_CAPA_10FD,
	LINK_CAPA_100HD,
	LINK_CAPA_100FD,
	LINK_CAPA_1000HD,
	LINK_CAPA_1000FD,
	LINK_CAPA_2500FD,
	LINK_CAPA_5000FD,
	LINK_CAPA_10000FD,
	LINK_CAPA_20000FD,
	LINK_CAPA_25000FD,
	LINK_CAPA_40000FD,
	LINK_CAPA_50000FD,
	LINK_CAPA_56000FD,
	LINK_CAPA_100000FD,
	LINK_CAPA_200000FD,
	LINK_CAPA_400000FD,
	LINK_CAPA_800000FD,
	LINK_CAPA_1600000FD,

	__LINK_CAPA_MAX,
};

static const unsigned char _ctype[] = {
_C,_C,_C,_C,_C,_C,_C,_C,				/* 0-7 */
_C,_C|_S,_C|_S,_C|_S,_C|_S,_C|_S,_C,_C,			/* 8-15 */
_C,_C,_C,_C,_C,_C,_C,_C,				/* 16-23 */
_C,_C,_C,_C,_C,_C,_C,_C,				/* 24-31 */
_S|_SP,_P,_P,_P,_P,_P,_P,_P,				/* 32-39 */
_P,_P,_P,_P,_P,_P,_P,_P,				/* 40-47 */
_D,_D,_D,_D,_D,_D,_D,_D,				/* 48-55 */
_D,_D,_P,_P,_P,_P,_P,_P,				/* 56-63 */
_P,_U|_X,_U|_X,_U|_X,_U|_X,_U|_X,_U|_X,_U,		/* 64-71 */
_U,_U,_U,_U,_U,_U,_U,_U,				/* 72-79 */
_U,_U,_U,_U,_U,_U,_U,_U,				/* 80-87 */
_U,_U,_U,_P,_P,_P,_P,_P,				/* 88-95 */
_P,_L|_X,_L|_X,_L|_X,_L|_X,_L|_X,_L|_X,_L,		/* 96-103 */
_L,_L,_L,_L,_L,_L,_L,_L,				/* 104-111 */
_L,_L,_L,_L,_L,_L,_L,_L,				/* 112-119 */
_L,_L,_L,_P,_P,_P,_P,_C,				/* 120-127 */
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,			/* 128-143 */
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,			/* 144-159 */
_S|_SP,_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,	/* 160-175 */
_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,_P,	/* 176-191 */
_U,_U,_U,_U,_U,_U,_U,_U,_U,_U,_U,_U,_U,_U,_U,_U,	/* 192-207 */
_U,_U,_U,_U,_U,_U,_U,_P,_U,_U,_U,_U,_U,_U,_U,_L,	/* 208-223 */
_L,_L,_L,_L,_L,_L,_L,_L,_L,_L,_L,_L,_L,_L,_L,_L,	/* 224-239 */
_L,_L,_L,_L,_L,_L,_L,_P,_L,_L,_L,_L,_L,_L,_L,_L};	/* 240-255 */

static const char hex_asc[] = "0123456789abcdef";

struct word_at_a_time {
	const unsigned long one_bits;
	const unsigned long high_bits;
};

/* allocation list used for mantaining the track of the memory allocated during the module runtime loading/execution */
struct allocation_list {
	u8 alloc_type;
	u8 alloc_flags;
	u8 alloc_inmem_type;
	int alloc_len;
	void *alloc_ptr;
	struct allocation_list *alloc_next;
};

/* section for the crash dump file */
struct crashdump_section {
	int start_offset;
	int length;
};

static inline bool check_data_corruption(bool v){
	return v;
}

#ifdef ARCH_INDEPENDENT_BITOPS
/* functions taken from 'https://github.com/chris1111/AppleIntelE1000e/blob/0604bc4bdfb1a12be7af6b7fe2ce5b9ad8582310/kcompat.h#L423-L440C2' */
static inline int test_bit(int nr, const volatile unsigned long *addr) {
	const volatile unsigned long *p = addr + BIT_WORD(nr);

	return (__atomic_load_n(p, __ATOMIC_RELAXED) & BIT_MASK(nr)) != 0;
}

static inline void set_bit(int nr, volatile unsigned long *addr) {
	volatile unsigned long *p = addr + BIT_WORD(nr);

	__atomic_fetch_or(p, BIT_MASK(nr), __ATOMIC_SEQ_CST);
}

static inline void clear_bit(int nr, volatile unsigned long *addr) {
	volatile unsigned long *p = addr + BIT_WORD(nr);

	__atomic_fetch_and(p, ~BIT_MASK(nr), __ATOMIC_SEQ_CST);
}

/*
 * change_bit - Toggle a bit in memory
 */
static inline void change_bit(int nr, unsigned long *addr){
	unsigned long *p = addr + BIT_WORD(nr);

	__atomic_fetch_xor(p, BIT_MASK(nr), __ATOMIC_SEQ_CST);
}

static inline int test_and_set_bit(int nr, volatile unsigned long *addr) {
	volatile unsigned long *p = addr + BIT_WORD(nr);

	return (__atomic_fetch_or(p, BIT_MASK(nr), __ATOMIC_SEQ_CST) & BIT_MASK(nr)) != 0;
}

/*
 * test_and_clear_bit - Clear a bit and return its old value
 */
static inline int test_and_clear_bit(int nr, unsigned long *addr){
	unsigned long mask = BIT_MASK(nr);
	unsigned long *p = addr + BIT_WORD(nr);
	unsigned long old = __atomic_fetch_and(p, ~mask, __ATOMIC_SEQ_CST);

	return (old & mask) != 0;
}

/*
 * test_and_change_bit - Toggle a bit and return its old value
 */
static inline int test_and_change_bit(int nr, unsigned long *addr){
	unsigned long mask = BIT_MASK(nr);
	unsigned long *p = addr + BIT_WORD(nr);
	unsigned long old = __atomic_fetch_xor(p, mask, __ATOMIC_SEQ_CST);

	return (old & mask) != 0;
}
#endif

static inline const int generic_fls(unsigned int x){
	int r = 32;

	if (!x){
		return 0;
	}
	if (!(x & 0xffff0000u)) {
		x <<= 16;
		r -= 16;
	}
	if (!(x & 0xff000000u)) {
		x <<= 8;
		r -= 8;
	}
	if (!(x & 0xf0000000u)) {
		x <<= 4;
		r -= 4;
	}
	if (!(x & 0xc0000000u)) {
		x <<= 2;
		r -= 2;
	}
	if (!(x & 0x80000000u)) {
		x <<= 1;
		r -= 1;
	}
	return r;
}

static inline unsigned int generic___fls(unsigned long word){
	unsigned int num = BITS_PER_LONG - 1;

	#if BITS_PER_LONG == 64
	if (!(word & (~0ul << 32))) {
		num -= 32;
		word <<= 32;
	}
	#endif
	if (!(word & (~0ul << (BITS_PER_LONG-16)))) {
		num -= 16;
		word <<= 16;
	}
	if (!(word & (~0ul << (BITS_PER_LONG-8)))) {
		num -= 8;
		word <<= 8;
	}
	if (!(word & (~0ul << (BITS_PER_LONG-4)))) {
		num -= 4;
		word <<= 4;
	}
	if (!(word & (~0ul << (BITS_PER_LONG-2)))) {
		num -= 2;
		word <<= 2;
	}
	if (!(word & (~0ul << (BITS_PER_LONG-1))))
		num -= 1;
	return num;
}

static inline int ilog2(u64 n){
	return n ? (63 - __builtin_clzll(n)) : -1;
}

#if BITS_PER_LONG == 32
static inline const int fls64(u64 x){
	__u32 h = x >> 32;
	if (h){
		return fls(h) + 32;
	}
	return fls(x);
}
#elif BITS_PER_LONG == 64
static inline const int fls64(u64 x){
	if (x == 0){
		return 0;
	}
	return __fls(x) + 1;
}
#endif

static inline unsigned int fls_long(unsigned long l){
	if (sizeof(l) == 4){
		return fls(l);
	}
	return fls64(l);
}

/*
 * __roundup_pow_of_two() - round up to nearest power of two
 * @n: value to round up
 */
static inline const unsigned long __roundup_pow_of_two(unsigned long n){
	return 1UL << fls_long(n - 1);
}

/*
 * __rounddown_pow_of_two() - round down to nearest power of two
 * @n: value to round down
 */
static inline const unsigned long __rounddown_pow_of_two(unsigned long n){
	return 1UL << (fls_long(n) - 1);
}

/*
 * generic___set_bit - Set a bit in memory
 * @nr: the bit to set
 * @addr: the address to start counting from
 *
 * Unlike set_bit(), this function is non-atomic and may be reordered.
 * If it's called on the same region of memory simultaneously, the effect
 * may be that only one operation succeeds.
 */
static inline void generic___set_bit(unsigned long nr, volatile unsigned long *addr){
	unsigned long mask = BIT_MASK(nr);
	unsigned long *p = ((unsigned long *)addr) + BIT_WORD(nr);

	*p  |= mask;
}

static inline void generic___clear_bit(unsigned long nr, volatile unsigned long *addr){
	unsigned long mask = BIT_MASK(nr);
	unsigned long *p = ((unsigned long *)addr) + BIT_WORD(nr);

	*p &= ~mask;
}

/*
 * generic___change_bit - Toggle a bit in memory
 * @nr: the bit to change
 * @addr: the address to start counting from
 *
 * Unlike change_bit(), this function is non-atomic and may be reordered.
 * If it's called on the same region of memory simultaneously, the effect
 * may be that only one operation succeeds.
 */
static inline void generic___change_bit(unsigned long nr, volatile unsigned long *addr){
	unsigned long mask = BIT_MASK(nr);
	unsigned long *p = ((unsigned long *)addr) + BIT_WORD(nr);

	*p ^= mask;
}

/*
 * generic___test_and_set_bit - Set a bit and return its old value
 * @nr: Bit to set
 * @addr: Address to count from
 *
 * This operation is non-atomic and can be reordered.
 * If two examples of this operation race, one can appear to succeed
 * but actually fail.  You must protect multiple accesses with a lock.
 */
static inline bool generic___test_and_set_bit(unsigned long nr, volatile unsigned long *addr){
	unsigned long mask = BIT_MASK(nr);
	unsigned long *p = ((unsigned long *)addr) + BIT_WORD(nr);
	unsigned long old = *p;

	*p = old | mask;
	return (old & mask) != 0;
}

/*
 * generic___test_and_clear_bit - Clear a bit and return its old value
 * @nr: Bit to clear
 * @addr: Address to count from
 *
 * This operation is non-atomic and can be reordered.
 * If two examples of this operation race, one can appear to succeed
 * but actually fail.  You must protect multiple accesses with a lock.
 */
static inline bool generic___test_and_clear_bit(unsigned long nr, volatile unsigned long *addr){
	unsigned long mask = BIT_MASK(nr);
	unsigned long *p = ((unsigned long *)addr) + BIT_WORD(nr);
	unsigned long old = *p;

	*p = old & ~mask;
	return (old & mask) != 0;
}

/* WARNING: non atomic and it can be reordered! */
static inline bool generic___test_and_change_bit(unsigned long nr, volatile unsigned long *addr){
	unsigned long mask = BIT_MASK(nr);
	unsigned long *p = ((unsigned long *)addr) + BIT_WORD(nr);
	unsigned long old = *p;

	*p = old ^ mask;
	return (old & mask) != 0;
}

/*
 * generic_test_bit - Determine whether a bit is set
 * @nr: bit number to test
 * @addr: Address to start counting from
 */
static inline bool generic_test_bit(unsigned long nr, const volatile unsigned long *addr){
	/*
	 * Unlike the bitops with the '__' prefix above, this one *is* atomic,
	 * so `volatile` must always stay here with no cast-aways. See
	 * `Documentation/atomic_bitops.txt` for the details.
	 */
	return 1UL & (addr[BIT_WORD(nr)] >> (nr & (BITS_PER_LONG-1)));
}

/*
 * ror32 - rotate a 32-bit value right
 * @word: value to rotate
 * @shift: bits to roll
 */
static inline __u32 ror32(__u32 word, unsigned int shift){
	return (word >> (shift & 31)) | (word << ((-shift) & 31));
}

/*
 * rol32 - rotate a 32-bit value left
 * @word: value to rotate
 * @shift: bits to roll
 */
static inline u32 rol32(__u32 word, unsigned int shift){
	return (word << (shift & 31)) | (word >> ((-shift) & 31));
}

static inline __sum16 csum_fold(__wsum csum){
        u32 sum = (__force u32)csum;
        return (__force __sum16)((~sum - ror32(sum, 16)) >> 16);
}

static inline u16 get_unaligned_le16(const void *p){
	return le16_to_cpu(__get_unaligned_t(__le16, p));
}

static inline u32 get_unaligned_le32(const void *p){
	return le32_to_cpu(__get_unaligned_t(__le32, p));
}

static inline u64 get_unaligned_le64(const void *p){
	return le64_to_cpu(__get_unaligned_t(__le64, p));
}

static inline void put_unaligned_le16(u16 val, void *p){
	__put_unaligned_t(__le16, cpu_to_le16(val), p);
}

static inline void put_unaligned_le32(u32 val, void *p){
	__put_unaligned_t(__le32, cpu_to_le32(val), p);
}

static inline void put_unaligned_le64(u64 val, void *p){
	__put_unaligned_t(__le64, cpu_to_le64(val), p);
}

static inline void put_unaligned_be16(u16 val, void *p){
	__put_unaligned_t(__be16, cpu_to_be16(val), p);
}

static inline void put_unaligned_be32(u32 val, void *p){
	__put_unaligned_t(__be32, cpu_to_be32(val), p);
}

static inline void put_unaligned_be64(u64 val, void *p){
	__put_unaligned_t(__be64, cpu_to_be64(val), p);
}

static inline int lockdep_rht_mutex_is_held(struct rhashtable *ht){
	int ret = true;

	return ret;
}

static inline int lockdep_rht_bucket_is_held(const struct bucket_table *tbl, u32 hash){
	int ret = true;

	return ret;
}

static inline bool strstarts(const char *str, const char *prefix){
        return strncmp(str, prefix, strlen(prefix)) == 0;
}

#ifndef __WIN64__
static inline int isdigit(int c){
        return '0' <= c && c <= '9';
}
#endif

static inline unsigned char __tolower(unsigned char c){
	if (isupper(c)){
		c -= 'A'-'a';
	}
	return c;
}

static inline unsigned char __toupper(unsigned char c){
	if (islower(c)){
		c -= 'a'-'A';
	}
	return c;
}

/* rewrite memdup here */
static void *memdup(void *memarea, unsigned int size){
	void *new_memarea = NULL;

	if(memarea == NULL){
		return NULL;
	}
	if(size > 0){
		new_memarea = (void *)malloc(size);
		memcpy(new_memarea, memarea, size);
		return new_memarea;
	}else{
		return NULL;
	}
}

static uint64_t nsec_now_monotonic(void){
	struct timespec ts = {};

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (uint64_t)ts.tv_sec * NSEC_PER_SEC + (uint64_t)ts.tv_nsec;
}

static inline struct timespec timespec_add_ms(struct timespec t, unsigned long ms){
	t.tv_sec += (time_t)(ms / 1000);
	t.tv_nsec += (long)(ms % 1000) * 1000000L;
	if (t.tv_nsec >= 1000000000L) {
		t.tv_sec++;
		t.tv_nsec -= 1000000000L;
	}
	return t;
}

static inline unsigned int __ffs(unsigned long word){
	unsigned int num = 0;

	#if BITS_PER_LONG == 64
	if ((word & 0xffffffff) == 0) {
		num += 32;
		word >>= 32;
	}
	#endif
	if ((word & 0xffff) == 0) {
		num += 16;
		word >>= 16;
	}
	if ((word & 0xff) == 0) {
		num += 8;
		word >>= 8;
	}
	if ((word & 0xf) == 0) {
		num += 4;
		word >>= 4;
	}
	if ((word & 0x3) == 0) {
		num += 2;
		word >>= 2;
	}
	if ((word & 0x1) == 0)
		num += 1;
	return num;
}

/*
 * fns - find N'th set bit in a word
 * @word: The word to search
 * @n: Bit to find
 */
static inline unsigned int fns(unsigned long word, unsigned int n){
	while (word && n--){
		word &= word - 1;
	}
	return word ? __ffs(word) : BITS_PER_LONG;
}

static unsigned long read_word_at_a_time(const void *addr){
        return *(unsigned long *)addr;
}

static inline unsigned long has_zero(unsigned long a, unsigned long *bits, const struct word_at_a_time *c){
	unsigned long mask = 0;

	mask = ((a - c->one_bits) & ~a) & c->high_bits;
	*bits = mask;
	return mask;
}

#if defined(__LP64__) || defined(__LLP64__)
#define create_zero_mask(bits) (bits)
#else
static inline unsigned long create_zero_mask(unsigned long bits){
	bits = (bits - 1) & ~bits;
	return bits >> 7;
}
#endif

static unsigned long zero_bytemask(unsigned long bits);

static ssize_t exsul_sized_strscpy(char *dest, const char *src, size_t count){
	int ret = 0;
	int max = 0;
	long res = 0;
	const struct word_at_a_time constants = WORD_AT_A_TIME_CONSTANTS;

	max = count;
	if (count == 0 || (count > 99999999)){
		ret = -EINVAL;
		return ret;
	}

        if ((long)src & (sizeof(long) - 1)) {
                size_t limit = 4096 - ((long)src & (4096 - 1));
                if (limit < max){
                        max = limit;
                }
        }

        while (max >= sizeof(unsigned long)) {
                unsigned long c = 0;
                unsigned long data = 0;

                c  = read_word_at_a_time(src+res);
                if (has_zero(c, &data, &constants)) {
                        data = prep_zero_mask(c, data, &constants);
                        data = create_zero_mask(data);
                        *(unsigned long *)(dest + res) = c & zero_bytemask(data);
                        return res + find_zero(data);
                }
                *(unsigned long *)(dest + res) = c;
                res += sizeof(unsigned long);
                count -= sizeof(unsigned long);
                max -= sizeof(unsigned long);
        }

        while (count) {
                char c = 0;

                c = src[res];
                dest[res] = c;

                if (! ( c ) ){
                        return res;
                }

                res++;
                count--;
        }

        if (res){
                dest[res-1] = '\0';
        }

        ret = -E2BIG;
	return ret;
}

/*
 * is_power_of_2() - check if a value is a power of two
 * @n: the value to check
 *
 * Determine whether some value is a power of two, where zero is
 * *not* considered a power of two.
 * Return: true if @n is a power of 2, otherwise false.
 */
static inline const bool is_power_of_2(unsigned long n){
	return (n != 0 && ((n & (n - 1)) == 0));
}

/* variant of 'futex_wait' which isn't exported in the kernel API. */
static inline int futex_wait_timeout(atomic_int *addr, int expected, struct timespec *rel_timeout){
	#ifdef _WIN64
	if (expected == 1) {
		WakeByAddressSingle(addr);
		return true;
	}
	WakeByAddressAll(addr);
	return expected;
	#else
	return syscall(SYS_futex, (int *)addr, FUTEX_WAIT, expected, rel_timeout, NULL, 0);
	#endif
}

static bool is_a_number(unsigned char character){
	bool ret = false;

	if(character >= '0' && character <= '9'){
		ret = true;
	}
	return ret;
}

static int speed_duplex_to_capa(int speed, unsigned int duplex){
	int ret = 0;

	if (duplex == DUPLEX_UNKNOWN || (speed > SPEED_1000 && duplex != DUPLEX_FULL)){
		ret = -EINVAL;
		return ret;
	}
	switch (speed) {
		case SPEED_10: return duplex == DUPLEX_FULL ? LINK_CAPA_10FD : LINK_CAPA_10HD;
		case SPEED_100: return duplex == DUPLEX_FULL ? LINK_CAPA_100FD : LINK_CAPA_100HD;
		case SPEED_1000: return duplex == DUPLEX_FULL ? LINK_CAPA_1000FD : LINK_CAPA_1000HD;
		case SPEED_2500: return LINK_CAPA_2500FD;
		case SPEED_5000: return LINK_CAPA_5000FD;
		case SPEED_10000: return LINK_CAPA_10000FD;
		case SPEED_20000: return LINK_CAPA_20000FD;
		case SPEED_25000: return LINK_CAPA_25000FD;
		case SPEED_40000: return LINK_CAPA_40000FD;
		case SPEED_50000: return LINK_CAPA_50000FD;
		case SPEED_56000: return LINK_CAPA_56000FD;
		case SPEED_100000: return LINK_CAPA_100000FD;
		case SPEED_200000: return LINK_CAPA_200000FD;
		case SPEED_400000: return LINK_CAPA_400000FD;
		case SPEED_800000: return LINK_CAPA_800000FD;
		case SPEED_1600000: return LINK_CAPA_1600000FD;
	}

	ret = -EINVAL;
	return ret;
}

/* functions for handling the allocation list */
static struct allocation_list *add_top_memory_zone(struct allocation_list *current_allocation, struct allocation_list *head){
	if(head != NULL){
		struct allocation_list *next_memory_zone = head;
		head = (struct allocation_list *)malloc(sizeof(struct allocation_list));
                head->alloc_type  = current_allocation->alloc_type;
                head->alloc_ptr   = current_allocation->alloc_ptr;
                head->alloc_len   = current_allocation->alloc_len;
		head->alloc_flags = current_allocation->alloc_flags;
		head->alloc_inmem_type  = current_allocation->alloc_inmem_type;
		head->alloc_next  = next_memory_zone;
	}else{
		head = (struct allocation_list *)malloc(sizeof(struct allocation_list));
                head->alloc_type  = current_allocation->alloc_type;
                head->alloc_ptr   = current_allocation->alloc_ptr;
                head->alloc_len   = current_allocation->alloc_len;
		head->alloc_flags = current_allocation->alloc_flags;
		head->alloc_inmem_type  = current_allocation->alloc_inmem_type;
		head->alloc_next  = NULL;
	}
	return head;
}

static struct allocation_list *add_memory_zone(struct allocation_list *current_allocation, struct allocation_list *head){
	struct allocation_list *next_memory_area = NULL;

	if(head != NULL){
		next_memory_area = head;
		while(next_memory_area->alloc_next != NULL){
			next_memory_area = next_memory_area->alloc_next;
		}
		next_memory_area->alloc_next = add_top_memory_zone(current_allocation, NULL);
	}else{
		head = add_top_memory_zone(current_allocation, head);
	}
	return head;
}

static void dump_memory_allocation_list(struct allocation_list *head){
	int counter = 0;
	int total_bytes_used = 0;

	#ifdef ENABLE_DBG_PRINT
	if(head != NULL){
		while(head != NULL){
			printf("memory area: %d\n", counter);
			printf(" - alloc_ptr: 0x%08x\n", head->alloc_ptr);
			printf(" - alloc_len: %d\n", head->alloc_len);
			printf(" - alloc_flags: %d\n", head->alloc_flags);
			total_bytes_used += head->alloc_len;
			head = head->alloc_next;
			counter++;
		}
	}
	printf("[*] actually used %d bytes\n", total_bytes_used);
	#endif
}

/* high level function which adds an allocation node to the main context */
static struct allocation_list *new_allocation(u8 allocation_type, void *allocation_ptr, int allocation_length, u8 allocation_flags, u8 allocation_inmem_type, struct allocation_list *allocation_head){
	struct allocation_list *head = NULL;
	struct allocation_list current_allocation = {
		.alloc_type  = allocation_type,
		.alloc_ptr   = allocation_ptr,
		.alloc_flags = allocation_flags,
		.alloc_len   = allocation_length,
		.alloc_inmem_type = allocation_inmem_type,
	};
	head = add_memory_zone(&current_allocation, allocation_head);
	return head;
}

/*
 * simple function which converts the vermagic into a series of numbers
 * example of a vermagic: vermagic=6.14.0-36-generic
 */
static int convert_vermagic(unsigned char *vermagic_string, u8 *version, u8 *subversion, u8 *modification){
	int ret = 0;
	unsigned char *current_ver = NULL;

	if(vermagic_string == NULL){
		ret = -EINVAL;
		return ret;
	}

	current_ver = strtok(vermagic_string, ".");
	if(current_ver != NULL){
		*version = atoi(current_ver);
	}else{
		*version = 0;
	}

	return ret;
}

static void DumpHex(const void* data, size_t size) {
	char ascii[17];
	size_t i, j;
	ascii[16] = '\0';
	for (i = 0; i < size; ++i) {
		printf("%02X ", ((unsigned char*)data)[i]);
		if (((unsigned char*)data)[i] >= ' ' && ((unsigned char*)data)[i] <= '~') {
			ascii[i % 16] = ((unsigned char*)data)[i];
		} else {
			ascii[i % 16] = '.';
		}
		if ((i+1) % 8 == 0 || i+1 == size) {
			printf(" ");
			if ((i+1) % 16 == 0) {
				printf("|  %s \n", ascii);
			} else if (i+1 == size) {
				ascii[(i+1) % 16] = '\0';
				if ((i+1) % 16 <= 8) {
					printf(" ");
				}
				for (j = (i+1) % 16; j < 16; ++j) {
					printf("   ");
				}
				printf("|  %s \n", ascii);
			}
		}
	}
}

#ifdef ENABLE_UNWIND_DEBUGGING
#undef _U
#undef _L
#undef _D
#undef _C
#undef _P
#undef _S
#undef _X
#undef _SP
#endif
#endif



/* from ./stubs/functions/__SCT__WARN_trap.c */
void __SCT__WARN_trap(void){

}


/* from ./stubs/functions/__SCT__might_resched.c */
void __SCT__might_resched(void){

}


/* from ./stubs/functions/___pskb_trim.c */
int ___pskb_trim(struct sk_buff *skb, unsigned int len){
	int ret = 0;
	int i = 0;
	int frag_sz = 0;
	int frag_end = 0;
	unsigned int headlen = 0;
	struct skb_shared_info *shinfo = NULL;

	headlen = skb->len - skb->data_len;
	shinfo  = skb_shinfo(skb);

	if (len <= headlen) {
		for (i = 0; i < shinfo->nr_frags; i++) {
			skb_frag_unref(skb, i);
		}
		shinfo->nr_frags = 0;
		skb->data_len    = 0;
		skb->len         = len;
		skb->tail        = skb->data + len;
		return ret;
	}

	for (i = 0; i < shinfo->nr_frags; i++) {
		frag_sz  = skb_frag_size(&shinfo->frags[i]);
		frag_end = (int)headlen + frag_sz;
		if (len <= frag_end) {
			skb_frag_size_set(&shinfo->frags[i], len - headlen);
			i++;
			break;
		}
		headlen = frag_end;
	}
	for (; i < shinfo->nr_frags; i++) {
		skb_frag_unref(skb, i);
	}
	shinfo->nr_frags = i;
	skb->data_len   -= skb->len - len;
	skb->len         = len;
	return ret;
}


/* from ./stubs/functions/___ratelimit.c */
int ___ratelimit(void *rs, const char *func){
	int ret = 0;

	ret = 1;
	return ret;
}


/* from ./stubs/functions/__acpi_handle_debug.c */
void __acpi_handle_debug(void *descriptor, void *handle, const char *fmt, ...){

}


/* from ./stubs/functions/__alloc_skb.c */
struct sk_buff *__alloc_skb(unsigned int size, int gfp_mask, int flags, int node){
	int skb_size = 0;
	int shared_size = 0;
	struct sk_buff *skb = NULL;

	skb_size = director.struct_sizes.sk_buff;
	shared_size = director.struct_sizes.skb_shared_info;
	if (skb_size == 0 || shared_size == 0 || size > UINT32_MAX - (SMP_CACHE_BYTES - 1)){
		return NULL;
	}
	size = SKB_DATA_ALIGN(size);
	if (size + skb_size + shared_size > UINT32_MAX){
		return NULL;
	}
	skb = calloc(1, skb_size);
	if (skb == NULL){
		return NULL;
	}
	skb->head = malloc(size + shared_size);
	if (skb->head == NULL){
		free(skb);
		return NULL;
	}
	skb->data = skb->head;
	skb_set_end_offset(skb, size);
	skb_set_tail_offset(skb, 0);
	skb->truesize = skb_size + size + shared_size;
	refcount_set(&skb->users, 1);
	memset(skb_shinfo(skb), 0, shared_size);
	atomic_init(&skb_shinfo(skb)->dataref, 1);
	return skb;
}


/* from ./stubs/functions/__bitmap_and.c */
bool __bitmap_and(unsigned long *dst, const unsigned long *bitmap1, const unsigned long *bitmap2, unsigned int bits){
	unsigned int k = 0;
	unsigned int lim = 0;
	unsigned long result = 0;

	lim = bits / BITS_PER_LONG;
	for (k = 0; k < lim; k++){
		result |= (dst[k] = bitmap1[k] & bitmap2[k]);
	}
	if (bits % BITS_PER_LONG){
		result |= (dst[k] = bitmap1[k] & bitmap2[k] & BITMAP_LAST_WORD_MASK(bits));
	}
	return result != 0;
}


/* from ./stubs/functions/__bitmap_andnot.c */
bool __bitmap_andnot(unsigned long *dst, unsigned long *bitmap1, unsigned long *bitmap2, unsigned int bits){
	unsigned int k = 0;
	unsigned int lim = bits/BITS_PER_LONG;
	unsigned long result = 0;

	for (k = 0; k < lim; k++){
		result |= (dst[k] = bitmap1[k] & ~bitmap2[k]);
	}
	if (bits % BITS_PER_LONG){
		result |= (dst[k] = bitmap1[k] & ~bitmap2[k] & BITMAP_LAST_WORD_MASK(bits));
	}

	return result != 0;
}



/* from ./stubs/functions/__bitmap_complement.c */
void __bitmap_complement(unsigned long *dst, const unsigned long *src, unsigned int bits){
	unsigned int lim = 0;

	lim = BITS_TO_LONGS(bits);
	for (int k = 0; k < lim; ++k){
		dst[k] = ~src[k];
	}
}


/* from ./stubs/functions/__bitmap_intersects.c */
bool __bitmap_intersects(unsigned long *bitmap1, unsigned long *bitmap2, unsigned int bits){
	unsigned int k = 0;
	unsigned int lim = 0;

	lim = bits/BITS_PER_LONG;
	for (k = 0; k < lim; ++k){
		if (bitmap1[k] & bitmap2[k]){
			return true;
		}
	}

	if (bits % BITS_PER_LONG){
		if ((bitmap1[k] & bitmap2[k]) & BITMAP_LAST_WORD_MASK(bits)){
			return true;
		}
	}
	return false;
}


/* from ./stubs/functions/__bitmap_or.c */
void __bitmap_or(unsigned long *dst, const unsigned long *bitmap1, const unsigned long *bitmap2, unsigned int bits){
	unsigned int k = 0;
	unsigned int nr = 0;

	nr = BITS_TO_LONGS(bits);
	for (k = 0; k < nr; k++){
		dst[k] = bitmap1[k] | bitmap2[k];
	}
}


/* from ./stubs/functions/__bitmap_replace.c */
void __bitmap_replace(unsigned long *dst, unsigned long *old, const unsigned long *new, unsigned long *mask, unsigned int nbits){
	unsigned int k = 0;
	unsigned int nr = 0;

	nr = BITS_TO_LONGS(nbits);
	for (k = 0; k < nr; k++){
		dst[k] = (old[k] & ~mask[k]) | (new[k] & mask[k]);
	}
}


/* from ./stubs/functions/__bitmap_shift_left.c */
void __bitmap_shift_left(unsigned long *dst, const unsigned long *src, unsigned int shift, unsigned int nbits){
	int k = 0;
	unsigned int lim = 0;
	unsigned int off = 0;
	unsigned int rem = 0;
	unsigned long upper = 0;
	unsigned long lower = 0;

	lim = BITS_TO_LONGS(nbits);
	off = shift / BITS_PER_LONG;
	rem = shift % BITS_PER_LONG;
	for (k = lim - off - 1; k >= 0; --k) {
		upper = 0;
		lower = 0;

		/*
		 * If shift is not word aligned, take upper rem bits of
		 * word below and make them the bottom rem bits of result.
		 */
		if (rem && k > 0){
			lower = src[k - 1] >> (BITS_PER_LONG - rem);
		}else{
			lower = 0;
		}
		upper = src[k] << rem;
		dst[k + off] = lower | upper;
	}
	if (off){
		memset(dst, 0, off * sizeof(unsigned long));
	}
}


/* from ./stubs/functions/__bitmap_shift_right.c */
void __bitmap_shift_right(unsigned long *dst, const unsigned long *src, unsigned shift, unsigned nbits){
	unsigned int lim = 0;
	unsigned int off = 0;
	unsigned int rem = 0;
	unsigned long mask = 0;
	unsigned long upper = 0;
	unsigned long lower = 0;

	lim = BITS_TO_LONGS(nbits);
	off = shift / BITS_PER_LONG;
	rem = shift % BITS_PER_LONG;
	mask = BITMAP_LAST_WORD_MASK(nbits);
	for (int k = 0; off + k < lim; ++k) {
		upper = 0;
		lower = 0;

		/*
		 * If shift is not word aligned, take lower rem bits of
		 * word above and make them the top rem bits of result.
		 */
		if (!rem || off + k + 1 >= lim){
			upper = 0;
		}else {
			upper = src[off + k + 1];
			if (off + k + 1 == lim - 1){
				upper &= mask;
			}
			upper <<= (BITS_PER_LONG - rem);
		}
		lower = src[off + k];
		if (off + k == lim - 1){
			lower &= mask;
		}
		lower >>= rem;
		dst[k] = lower | upper;
	}
	if (off){
		memset(&dst[lim - off], 0, off * sizeof(unsigned long));
	}
}


/* from ./stubs/functions/__bitmap_subset.c */
bool __bitmap_subset(unsigned long *bitmap1, unsigned long *bitmap2, unsigned int bits){
	unsigned int k = 0;
	unsigned int lim = 0;

	lim = bits/BITS_PER_LONG;
	for (k = 0; k < lim; ++k){
		if (bitmap1[k] & ~bitmap2[k]){
			return false;
		}
	}

	if (bits % BITS_PER_LONG){
		if ((bitmap1[k] & ~bitmap2[k]) & BITMAP_LAST_WORD_MASK(bits)){
			return false;
		}
	}

	return true;
}


/* from ./stubs/functions/__bitmap_xor.c */
void __bitmap_xor(unsigned long *dst, unsigned long *bitmap1, unsigned long *bitmap2, unsigned int bits){
	unsigned int k = 0;
	unsigned int nr = 0;

	nr = BITS_TO_LONGS(bits);
	for (k = 0; k < nr; k++){
		dst[k] = bitmap1[k] ^ bitmap2[k];
	}
}


/* from ./stubs/functions/__build_skb.c */
struct sk_buff *__build_skb(void *data, unsigned int frag_size){
	struct sk_buff *skb = NULL;

	skb = (struct sk_buff *)malloc(SK_BUFF_STRUCT_SIZE);
	if (unlikely(!skb)){
		return NULL;
	}
	memset(skb, 0, SK_BUFF_STRUCT_SIZE);
	__build_skb_around(skb, data, frag_size);
	return skb;
}



/* from ./stubs/functions/__cfg80211_alloc_event_skb.c */
struct sk_buff *__cfg80211_alloc_event_skb(void *wiphy, void *wdev, int approxlen, int event_idx, int gfp){
	return __alloc_skb(approxlen > 0 ? approxlen : 256, gfp, 0, 0);
}


/* from ./stubs/functions/__cfg80211_alloc_reply_skb.c */
struct sk_buff *__cfg80211_alloc_reply_skb(void *wiphy, int approxlen){
	return __alloc_skb(approxlen > 0 ? approxlen : 256, 0, 0, 0);
}


/* from ./stubs/functions/__cfg80211_get_bss.c */
void *__cfg80211_get_bss(void *wiphy, void *channel, const unsigned char *bssid, const unsigned char *ssid, size_t ssid_len, int bss_type, int privacy){
	return NULL;
}


/* from ./stubs/functions/__cfg80211_radar_event.c */
void __cfg80211_radar_event(void *wiphy, void *chandef, bool offchan, int gfp){

}


/* from ./stubs/functions/__cfg80211_send_event_skb.c */
void __cfg80211_send_event_skb(void *skb, int gfp){
	consume_skb(skb);
}


/* from ./stubs/functions/__check_object_size.c */
void __check_object_size(const void *ptr, unsigned long n, bool to_user){

}


/* from ./stubs/functions/__const_udelay.c */
void __const_udelay(unsigned long xloops){
	arch__const_udelay(xloops);
}


/* from ./stubs/functions/__copy_overflow.c */
void __copy_overflow(int size, unsigned long count){

}


/* from ./stubs/functions/__dev_queue_xmit.c */
int __dev_queue_xmit(struct sk_buff *skb, struct net_device *sb_dev){
	int ret = 0;


	return ret;
}


/* from ./stubs/functions/__dma_sync_single_for_device.c */
void __dma_sync_single_for_device(struct device *dev, long addr, size_t size, int dir){

}


/* from ./stubs/functions/__dynamic_dev_dbg.c */
void __dynamic_dev_dbg(void *descriptor, void *dev, const char *fmt, ...){
	va_list ap;

	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
}


/* from ./stubs/functions/__dynamic_pr_debug.c */
void __dynamic_pr_debug(void *descriptor, const char *fmt, ...){
	va_list ap;

	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
}


/* from ./stubs/functions/__fentry__.c */
void __fentry__(void){

}


/* from ./stubs/functions/__find_nth_and_andnot_bit.c */
unsigned long __find_nth_and_andnot_bit(const unsigned long *addr1, const unsigned long *addr2, const unsigned long *addr3, unsigned long size, unsigned long n){
	return FIND_NTH_BIT(addr1[idx] & addr2[idx] & ~addr3[idx], size, n);
}


/* from ./stubs/functions/__find_nth_and_bit.c */
unsigned long __find_nth_and_bit(const unsigned long *addr1, const unsigned long *addr2, unsigned long size, unsigned long n){
	return FIND_NTH_BIT(addr1[idx] & addr2[idx], size, n);
}


/* from ./stubs/functions/__find_nth_andnot_bit.c */
unsigned long __find_nth_andnot_bit(const unsigned long *addr1, const unsigned long *addr2, unsigned long size, unsigned long n){
	return FIND_NTH_BIT(addr1[idx] & ~addr2[idx], size, n);
}


/* from ./stubs/functions/__find_nth_bit.c */
unsigned long __find_nth_bit(const unsigned long *addr, unsigned long size, unsigned long n){
	return FIND_NTH_BIT(addr[idx], size, n);
}


/* from ./stubs/functions/__flush_workqueue.c */
int __flush_workqueue(struct workqueue_struct *wq){
	int ret = 0;
	struct work_struct *w = NULL;
	struct delayed_work *dw = NULL;

	if (wq == NULL){
		return ret;
	}
	if (wq_in_worker(wq) == true) {
		return ret;
	}
	pthread_mutex_lock(&wq->lock);
	for (;;) {
		delayed_work_timer_fn(wq);

		if (list_empty(&wq->work_list) && list_empty(&wq->delayed_list) && wq->nr_active == 0){
			break;
		}
		pthread_cond_broadcast(&wq->cond);
		if (!list_empty(&wq->work_list) || wq->nr_active != 0) {
			pthread_cond_wait(&wq->cond, &wq->lock);
		}else{
			w = NULL;
			dw = NULL;
			w = list_first_entry(&wq->delayed_list, struct work_struct, entry);
			dw = container_of(w, struct delayed_work, work);
			pthread_cond_timedwait(&wq->cond, &wq->lock, &dw->expires);
		}
	}
	pthread_mutex_unlock(&wq->lock);
	ret = true;
	return ret;
}


/* from ./stubs/functions/__fortify_panic.c */
void __fortify_panic(const u8 reason, const size_t avail, const size_t size){

}


/* from ./stubs/functions/__fortify_report.c */
void __fortify_report(const u8 reason, const size_t avail, const size_t size){

}


/* from ./stubs/functions/__hci_cmd_send.c */
int __hci_cmd_send(struct hci_dev *hdev, u16 opcode, u32 plen, const void *param){
	int ret = 0;
	struct sk_buff *skb = NULL;

	if (hdev == NULL || (plen != 0 && param == NULL)){
		printf("[!] __hci_cmd_send: invalid hdev/parameter, opcode=0x%04x plen=%u\n", opcode, plen);
		ret = -EINVAL;
		return ret;
	}
	if (hci_opcode_ogf(opcode) != 0x3f){
		printf("[!] __hci_cmd_send: non-vendor opcode=0x%04x\n", opcode);
		ret = -EINVAL;
		return ret;
	}
	skb = hci_cmd_sync_alloc(hdev, opcode, plen, param, NULL);
	if (skb == NULL){
		ret = -ENOMEM;
		return ret;
	}
	ret = hci_send_frame(hdev, skb);
	return ret;
}


/* from ./stubs/functions/__hci_cmd_sync.c */
struct sk_buff *__hci_cmd_sync(struct hci_dev *hdev, u16 opcode, u32 plen, const void *param, u32 timeout){
	return __hci_cmd_sync_sk(hdev, opcode, plen, param, 0, timeout, NULL);
}


/* from ./stubs/functions/__hci_cmd_sync_ev.c */
struct sk_buff *__hci_cmd_sync_ev(struct hci_dev *hdev, u16 opcode, u32 plen, const void *param, u8 event, u32 timeout){
	return __hci_cmd_sync_sk(hdev, opcode, plen, param, event, timeout, NULL);
}


/* from ./stubs/functions/__hci_cmd_sync_sk.c */
struct sk_buff *__hci_cmd_sync_sk(struct hci_dev *hdev, u16 opcode, u32 plen, const void *param, u8 event, u32 timeout, struct sock *sk){
	int err = 0;
	long remaining = timeout;
	struct hci_request req = {};
	struct sk_buff *skb = NULL;
	struct wait_queue_entry wait = {};

	if(hdev == NULL || (plen != 0 && param == NULL)){
		return ERR_PTR(-EINVAL);
	}
	mutex_lock(&hdev->req_lock);
	hci_request_init(&req, hdev);
	hci_cmd_sync_add(&req, opcode, plen, param, event, sk);
	hdev->req_rsp = NULL;
	hdev->req_result = 0;
	hdev->req_status = HCI_REQ_PEND;
	err = hci_req_sync_run(&req);
	if(err < 0){
		hdev->req_status = 0;
		mutex_unlock(&hdev->req_lock);
		return ERR_PTR(err);
	}
	init_wait_entry(&wait, 0);
	while(hdev->req_status == HCI_REQ_PEND){
		err = prepare_to_wait_event(&hdev->req_wait_q, &wait, TASK_INTERRUPTIBLE);
		if(err < 0 || hdev->req_status != HCI_REQ_PEND){
			break;
		}
		remaining = schedule_timeout(remaining);
		if(remaining == 0){
			err = -ETIMEDOUT;
			break;
		}
	}
	finish_wait(&hdev->req_wait_q, &wait);
	if(err == -ERESTARTSYS || err == -ERESTART){
		hci_cmd_sync_cancel(hdev, EINTR);
		err = -EINTR;
	}else if(err == -ETIMEDOUT){
		hci_cmd_sync_cancel(hdev, ETIMEDOUT);
	}else if(hdev->req_status == HCI_REQ_DONE){
		err = -bt_to_errno(hdev->req_result);
	}else if(hdev->req_status == HCI_REQ_CANCELED){
		err = -hdev->req_result;
	}else{
		err = -ETIMEDOUT;
	}
	hdev->req_status = 0;
	hdev->req_result = 0;
	skb = hdev->req_rsp;
	hdev->req_rsp = NULL;
	hci_drop_request(hdev);
	if(err < 0){
		kfree_skb(skb);
		mutex_unlock(&hdev->req_lock);
		return ERR_PTR(err);
	}
	if(skb == NULL){
		mutex_unlock(&hdev->req_lock);
		return ERR_PTR(-ENODATA);
	}
	mutex_unlock(&hdev->req_lock);
	return skb;
}


/* from ./stubs/functions/__hci_cmd_sync_status.c */
int __hci_cmd_sync_status(struct hci_dev *hdev, u16 opcode, u32 plen, const void *param, u32 timeout){
	int ret = 0;

	ret = __hci_cmd_sync_status_sk(hdev, opcode, plen, param, 0, timeout, NULL);
	return ret;
}


/* from ./stubs/functions/__hci_cmd_sync_status_sk.c */
int __hci_cmd_sync_status_sk(struct hci_dev *hdev, u16 opcode, u32 plen, const void *param, u8 event, u32 timeout, struct sock *sk){
	int ret = 0;
	u8 status = 0;
	struct sk_buff *skb = NULL;

	skb = __hci_cmd_sync_sk(hdev, opcode, plen, param, event, timeout, sk);

	/* If command return a status event, skb will be set to -ENODATA */
	if (skb == ERR_PTR(-ENODATA)){
		return ret;
	}

	if (IS_ERR(skb)) {
		if (!event){
			printf("[hdev] Opcode 0x%4.4x failed: %ld", opcode, PTR_ERR(skb));
		}
		ret = PTR_ERR(skb);
		return ret;
	}

	status = skb->data[0];
	kfree_skb(skb);
	return status;
}


/* from ./stubs/functions/__hw_addr_init.c */
void __hw_addr_init(struct netdev_hw_addr_list *list){
	INIT_LIST_HEAD(&list->list);
	list->count = 0;
}


/* from ./stubs/functions/__ieee80211_iterate_stations.c */
struct ieee80211_sta *__ieee80211_iterate_stations(struct ieee80211_hw *hw, struct ieee80211_sta *prev){
	bool fsm_seen = false;
	bool return_next = prev == NULL;
	struct connection_fsm *fsm = NULL;
	struct ieee80211_local *local = NULL;
	struct sta_info *sta = NULL;

	local = director.ieee80211_local;
	fsm = connection_get();
	if(local == NULL || local->sta_list.next == NULL || local->sta_list.prev == NULL){
		goto fallback;
	}

	list_for_each_entry(sta, &local->sta_list, list) {
		if(sta->sta == NULL || !sta->uploaded){
			continue;
		}
		if(fsm != NULL && sta->sta == fsm->sta){
			fsm_seen = true;
		}
		if(return_next){
			return sta->sta;
		}
		if(sta->sta == prev){
			return_next = true;
		}
	}

	fallback:
	if(!fsm_seen && fsm != NULL && fsm->sta != NULL){
		if(return_next){
			return fsm->sta;
		}
	}
	return NULL;
}


/* from ./stubs/functions/__init_swait_queue_head.c */
void __init_swait_queue_head(struct swait_queue_head *q, const char *name, void *key){
	INIT_LIST_HEAD(&q->task_list);
}


/* from ./stubs/functions/__init_waitqueue_head.c */
void __init_waitqueue_head(struct wait_queue_head *wq_head, const char *name, void *key){
	waitqueue_lock_init(&wq_head->lock);
	INIT_LIST_HEAD(&wq_head->head);
}


/* from ./stubs/functions/__irq_apply_affinity_hint.c */
int __irq_apply_affinity_hint(unsigned int irq, void *m, bool setaffinity){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/__kfree_skb.c */
void __kfree_skb(struct sk_buff *skb){
	if (skb == NULL){
		return;
	}
	if (skb->head != NULL && atomic_fetch_sub_explicit(&skb_shinfo(skb)->dataref, 1, memory_order_acq_rel) == 1){
		free(skb->head);
	}
	free(skb);
}


/* from ./stubs/functions/__kmalloc_cache_noprof.c */
void *__kmalloc_cache_noprof(void *s, unsigned int gfpflags, size_t size){
	void *p = NULL;

	p = calloc(1, size);
	return p;
}


/* from ./stubs/functions/__kmalloc_large_noprof.c */
void *__kmalloc_large_noprof(size_t size, int flags){
	void *p = NULL;

	p = calloc(1, size);
	return p;
}


/* from ./stubs/functions/__kmalloc_noprof.c */
void *__kmalloc_noprof(size_t size, int flags){
	void *p = NULL;

	p = calloc(1, size);
	return p;
}


/* from ./stubs/functions/__kvmalloc_node_noprof.c */
void *__kvmalloc_node_noprof(size_t size, int flags, int node){
	void*p = NULL;

	p = calloc(1, size);
	return p;
}


/* from ./stubs/functions/__list_add_valid_or_report.c */
bool __list_add_valid_or_report(struct list_head *new, struct list_head *prev, struct list_head *next){
	if (CHECK_DATA_CORRUPTION(prev == NULL, NULL, "list_add corruption. prev is NULL.\n") ||
	    CHECK_DATA_CORRUPTION(next == NULL, NULL, "list_add corruption. next is NULL.\n") ||
	    CHECK_DATA_CORRUPTION(next->prev != prev, next, "list_add corruption. next->prev should be prev (%px), but was %px. (next=%px).\n", prev, next->prev, next) ||
	    CHECK_DATA_CORRUPTION(prev->next != next, prev, "list_add corruption. prev->next should be next (%px), but was %px. (prev=%px).\n", next, prev->next, prev) ||
	    CHECK_DATA_CORRUPTION(new == prev || new == next, NULL, "list_add double add: new=%px, prev=%px, next=%px.\n", new, prev, next)){
		return false;
	}
	return true;
}


/* from ./stubs/functions/__list_del_entry_valid_or_report.c */
bool __list_del_entry_valid_or_report(struct list_head *entry){
	struct list_head *prev, *next;

	prev = entry->prev;
	next = entry->next;

	if (CHECK_DATA_CORRUPTION(next == NULL, NULL,
			"list_del corruption, %px->next is NULL\n", entry) ||
	    CHECK_DATA_CORRUPTION(prev == NULL, NULL,
			"list_del corruption, %px->prev is NULL\n", entry) ||
	    CHECK_DATA_CORRUPTION(next == LIST_POISON1, next,
			"list_del corruption, %px->next is LIST_POISON1 (%px)\n",
			entry, LIST_POISON1) ||
	    CHECK_DATA_CORRUPTION(prev == LIST_POISON2, prev,
			"list_del corruption, %px->prev is LIST_POISON2 (%px)\n",
			entry, LIST_POISON2) ||
	    CHECK_DATA_CORRUPTION(prev->next != entry, prev,
			"list_del corruption. prev->next should be %px, but was %px. (prev=%px)\n",
			entry, prev->next, prev) ||
	    CHECK_DATA_CORRUPTION(next->prev != entry, next,
			"list_del corruption. next->prev should be %px, but was %px. (next=%px)\n",
			entry, next->prev, next)){
		return false;
	}
	return true;
}


/* from ./stubs/functions/__local_bh_disable_ip.c */
void __local_bh_disable_ip(unsigned long ip, unsigned int cnt){
	/* do nothing */
}


/* from ./stubs/functions/__local_bh_enable_ip.c */
void __local_bh_enable_ip(unsigned long ip, unsigned int cnt){

}


/* from ./stubs/functions/__msecs_to_jiffies.c */
unsigned long __msecs_to_jiffies(const unsigned int m){
	if ((int)m < 0){
		return MAX_JIFFY_OFFSET;
	}
	return _msecs_to_jiffies(m);
}


/* from ./stubs/functions/__mutex_init.c */
void __mutex_init(struct mutex *lock, const char *name, void *key){
	if(lock != NULL){
		mutex_init_generic(lock);
	}
}


/* from ./stubs/functions/__napi_alloc_skb.c */
struct sk_buff *__napi_alloc_skb(struct napi_struct *napi, unsigned int size, int gfp_mask){
	return __alloc_skb(size, gfp_mask, SKB_ALLOC_RX, NUMA_NO_NODE);
}


/* from ./stubs/functions/__napi_schedule.c */
void __napi_schedule(void *napi){
}


/* from ./stubs/functions/__netdev_alloc_skb.c */
struct sk_buff *__netdev_alloc_skb(struct net_device *netdev, unsigned int len, int gfp_mask){
	struct sk_buff *skb = NULL;

	len += NET_SKB_PAD;
	/* always alloc an skb */
	skb = __alloc_skb(len, gfp_mask, SKB_ALLOC_RX, 0);
	if (skb == NULL){
		goto skb_fail;
	}
	skb_success:
	skb_reserve(skb, NET_SKB_PAD);
	skb->dev = netdev;
	skb_fail:
	return skb;
}



/* from ./stubs/functions/__netif_napi_del_locked.c */
void __netif_napi_del_locked(struct napi_struct *napi){

}


/* from ./stubs/functions/__netif_receive_skb_list_core.c */
void __netif_receive_skb_list_core(struct list_head *head, bool pfmemalloc){
	struct sk_buff *skb = NULL;
	struct list_head *pos = NULL;
	struct list_head *tmp = NULL;

	pos = head->next;
	while (pos != head) {
		tmp = pos->next;
		skb = (struct sk_buff *)pos;
		skb_list_del_init(skb);
		consume_skb(skb);
		pos = tmp;
	}
}


/* from ./stubs/functions/__netlink_kernel_create.c */
void *__netlink_kernel_create(void *net, int unit, void *module, void *cfg){
	static unsigned char netlink_socket;

	return &netlink_socket;
}


/* from ./stubs/functions/__nlmsg_put.c */
struct nlmsghdr *__nlmsg_put(struct sk_buff *skb, u32 portid, u32 seq, int type, int len, int flags){
	int size = 0;
	struct nlmsghdr *nlh = NULL;;

	size = len + NLMSG_HDRLEN;
	nlh = skb_put(skb, NLMSG_ALIGN(size));
	nlh->nlmsg_type = type;
	nlh->nlmsg_len = size;
	nlh->nlmsg_flags = flags;
	nlh->nlmsg_pid = portid;
	nlh->nlmsg_seq = seq;
	if (!__builtin_constant_p(size) || NLMSG_ALIGN(size) - size != 0){
		memset((unsigned char *)(nlh + NLMSG_HDRLEN) + len, 0, NLMSG_ALIGN(size) - size);
	}
	return nlh;
}



/* from ./stubs/functions/__pci_register_driver.c */
int __pci_register_driver(struct pci_driver *pci_driver, struct module *owner, const char *mod_name){
	int ret = 0;
	u32 class = 0;
	u32 device = 0;
	u32 vendor = 0;
	u32 subvendor = 0;
	u32 subdevice = 0;
	const char *bdf = NULL;
	struct pci_dev *pci_dev = NULL;
	const struct pci_device_id *id = NULL;
	int (LINUX_ABI *probe)(struct pci_dev *, const struct pci_device_id *) = NULL;

	#ifdef EXSUL_PCI_SUPPORT
	if(pci_driver == NULL || pci_driver->probe == NULL || pci_driver->id_table == NULL){
		ret = -EINVAL;
		return ret;
	}
	if(director.struct_sizes.pci_dev <= 0){
		ret = -EINVAL;
		return ret;
	}
	ret = pci_read_identity(bdf, &vendor, &device, &subvendor, &subdevice, &class);
	if(ret){
		return ret;
	}
	id = pci_match_id(pci_driver->id_table, vendor, device, subvendor, subdevice, class);
	if(id == NULL){
		ret = -ENODEV;
		return ret;
	}
	ret = vfio_open(bdf);
	if(ret){
		#ifdef ENABLE_DBG_PRINT
		printf("[!] failed to open vfio device %s\n", bdf);
		#endif
		return ret;
	}
	pci_dev = calloc(1, director.struct_sizes.pci_dev);
	if(pci_dev == NULL){
		vfio_close();
		ret = -ENOMEM;
		return ret;
	}
	ret = pci_prepare_device(pci_dev, bdf);
	if(ret){
		free(pci_dev);
		vfio_close();
		return ret;
	}

	director.bound_pci_driver = pci_driver;
	director.pci_device = pci_dev;
	director.pci_device_id = id;
	probe = pci_driver->probe;
	ret = probe(pci_dev, id);
	if(ret){
		director.pci_device = NULL;
		director.pci_device_id = NULL;
		director.bound_pci_driver = NULL;
		//free(pci_dev->dev.dma_mask);
		free(pci_dev);
		vfio_close();
	}
	#endif
	return ret;
}


/* from ./stubs/functions/__pm_runtime_suspend.c */
int __pm_runtime_suspend(struct device *dev, int rpmflags){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/__printk_ratelimit.c */
int __printk_ratelimit(const char *func){
	int ret = 0;

	ret = 10;
	return ret;
}


/* from ./stubs/functions/__pskb_copy_fclone.c */
struct sk_buff *__pskb_copy_fclone(struct sk_buff *skb, int headroom, int gfp_mask, bool fclone){
	int i = 0;
	int flags = 0;
	unsigned int size = 0;
	struct sk_buff *n = NULL;

	size = skb_headlen(skb) + headroom;
	flags = skb_alloc_rx_flag(skb) | (fclone ? SKB_ALLOC_FCLONE : 0);
	n = __alloc_skb(size, gfp_mask, flags, 0);

	if (n == NULL){
		goto out;
	}

	/* Set the data pointer */
	skb_reserve(n, headroom);
	/* Set the tail pointer and length */
	skb_put(n, skb_headlen(skb));
	/* Copy the bytes */
	skb_copy_from_linear_data(skb, n->data, n->len);

	n->truesize += skb->data_len;
	n->data_len  = skb->data_len;
	n->len	     = skb->len;

	if (skb_shinfo(skb)->nr_frags) {
		if (skb_orphan_frags(skb, gfp_mask) || skb_zerocopy_clone(n, skb, gfp_mask)) {
			kfree_skb(n);
			n = NULL;
			goto out;
		}
		for (i = 0; i < skb_shinfo(skb)->nr_frags; i++) {
			skb_shinfo(n)->frags[i] = skb_shinfo(skb)->frags[i];
			skb_frag_ref(skb, i);
		}
		skb_shinfo(n)->nr_frags = i;
	}

	if (skb_has_frag_list(skb)) {
		skb_shinfo(n)->frag_list = skb_shinfo(skb)->frag_list;
		skb_clone_fraglist(n);
	}

	skb_copy_header(n, skb);
	out:
	return n;
}


/* from ./stubs/functions/__pskb_pull_tail.c */
void *__pskb_pull_tail(struct sk_buff *skb, int delta){
	int eat = 0;
	struct sk_buff *list  = NULL;
	struct sk_buff *clone = NULL;
	struct sk_buff *insp  = NULL;

	eat = (skb->tail + delta) - skb->end;
	if (!skb_frags_readable(skb)){
		return NULL;
	}
	if ((eat > 0 || skb_cloned(skb)) && pskb_expand_head(skb, 0, eat > 0 ? eat + 128 : 0, 0)){
		return NULL;
	}
	skb_copy_bits(skb, skb_headlen(skb), skb_tail_pointer(skb), delta);
	if (!skb_has_frag_list(skb)){
		goto pull_pages;
	}
	eat = delta;
	for (int i = 0; i < skb_shinfo(skb)->nr_frags; i++) {
		eat -= skb_frag_size(&skb_shinfo(skb)->frags[i]);
		if (eat <= 0){
			goto pull_pages;
		}
	}

	if (eat) {
		list  = skb_shinfo(skb)->frag_list;
		do {
			if (list->len <= eat) {
				eat -= list->len;
				insp = list = list->next;
			}else{
				if (skb_is_gso(skb) && !list->head_frag && skb_headlen(list)){
					skb_shinfo(skb)->gso_type |= SKB_GSO_DODGY;
				}
				if (skb_shared(list)) {
					if (!(clone = skb_clone(list, GFP_ATOMIC))){
						return NULL;
					}
					insp = list->next;
					list = clone;
				}else{
					insp = list;
			}
			if (!pskb_pull(list, eat)) {
				kfree_skb(clone);
				return NULL;
			}
			break;
		}
	}while (eat);
		while ((list = skb_shinfo(skb)->frag_list) != insp) {
			skb_shinfo(skb)->frag_list = list->next;
			consume_skb(list);
		}
		if (clone) {
			clone->next = list;
			skb_shinfo(skb)->frag_list = clone;
		}
	}

	pull_pages:
	eat = delta;
	int k = 0;
	for (int i = 0; i < skb_shinfo(skb)->nr_frags; i++) {
		int size         = skb_frag_size(&skb_shinfo(skb)->frags[i]);
		skb_frag_t *frag = &skb_shinfo(skb)->frags[k];
		if (size <= eat) {
			skb_frag_unref(skb, i);
			eat -= size;
		}else{
			*frag = skb_shinfo(skb)->frags[i];
			if (eat) {
				skb_frag_off_add(frag, eat);
				skb_frag_size_sub(frag, eat);
				if (i == 0){
					goto end;
				}
				eat = 0;
			}
			k++;
		}
	}
	skb_shinfo(skb)->nr_frags = k;
	end:
	skb->tail     += delta;
	skb->data_len -= delta;
	if (skb->data_len == 0){
		skb_zcopy_clear(skb, false);
	}
	return skb_tail_pointer(skb);
}


/* from ./stubs/functions/__raw_spin_lock_irq.c */
void __raw_spin_lock_irq(void *lock){

}


/* from ./stubs/functions/__rcu_read_lock.c */
void __rcu_read_lock(void){

}


/* from ./stubs/functions/__rcu_read_unlock.c */
void __rcu_read_unlock(void){

}


/* from ./stubs/functions/__rht_bucket_nested.c */
struct rhash_lock_head __rcu **__rht_bucket_nested(struct bucket_table *tbl, unsigned int hash){
	const unsigned int shift = PAGE_SHIFT - ilog2(sizeof(void *));
	unsigned int index = hash & ((1 << tbl->nest) - 1);
	unsigned int size = tbl->size >> tbl->nest;
	unsigned int subhash = hash;
	union nested_table *ntbl = NULL;

	ntbl = nested_table_top(tbl);
	ntbl = rht_dereference_bucket_rcu(ntbl[index].table, tbl, hash);
	subhash >>= tbl->nest;

	while (ntbl && size > (1 << shift)) {
		index = subhash & ((1 << shift) - 1);
		ntbl = rht_dereference_bucket_rcu(ntbl[index].table, tbl, hash);
		size >>= shift;
		subhash >>= shift;
	}

	if (ntbl == NULL){
		return NULL;
	}

	return &ntbl[subhash].bucket;

}


/* from ./stubs/functions/__round_jiffies_relative.c */
unsigned long __round_jiffies_relative(unsigned long j, int cpu){
	unsigned long j0 = 0;

	j0 = director.jiffies;
	/* Use j0 because jiffies might change while we run */
	return round_jiffies_common(j + j0, cpu, false) - j0;
}


/* from ./stubs/functions/__seq_open_private.c */
void *__seq_open_private(struct file *f, const struct seq_operations *ops, int psize){
	int ret = 0;
	void *private = NULL;
	struct seq_file *seq = NULL;

	private = calloc(1, psize);
	if (private == NULL){
		goto out;
	}
	ret = seq_open(f, ops);
	if (ret < 0){
		goto out_free;
	}
	seq = f->private_data;
	seq->private = private;
	return private;

	out_free:
	kfree(private);
	out:
	return NULL;
}



/* from ./stubs/functions/__seq_puts.c */
void __seq_puts(struct seq_file *m, const char *s){
	seq_write(m, s, strlen(s));
}


/* from ./stubs/functions/__serdev_device_driver_register.c */
int __serdev_device_driver_register(struct serdev_device_driver *sdrv, struct module *owner){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/__skb_pad.c */
int __skb_pad(struct sk_buff *skb, int pad, bool free_on_error){
	int ret = 0;
	int ntail = 0;

	/* If the skbuff is non linear tailroom is always zero.. */
	if (!skb_cloned(skb) && skb_tailroom(skb) >= pad) {
		memset(skb->data+skb->len, 0, pad);
		return 0;
	}

	ntail = skb->data_len + pad - (skb->end - skb->tail);
	if (likely(skb_cloned(skb) || ntail > 0)) {
		ret = pskb_expand_head(skb, 0, ntail, GFP_ATOMIC);
		if (unlikely(ret)){
			goto free_skb;
		}
	}

	ret = skb_linearize(skb);
	if (unlikely(ret)){
		goto free_skb;
	}
	memset(skb->data + skb->len, 0, pad);
	return 0;

free_skb:
	if (free_on_error){
		kfree_skb(skb);
	}
	return ret;
}


/* from ./stubs/functions/__skb_trim.c */
void __skb_trim(struct sk_buff *skb, unsigned int len){
	__skb_set_length(skb, len);
}



/* from ./stubs/functions/__skb_zcopy_downgrade_managed.c */
void __skb_zcopy_downgrade_managed(struct sk_buff *skb){
	skb_shinfo(skb)->flags &= ~SKBFL_MANAGED_FRAG_REFS;
	for (int i = 0; i < skb_shinfo(skb)->nr_frags; i++){
		skb_frag_ref(skb, i);
	}
}


/* from ./stubs/functions/__stack_chk_fail.c */
void __stack_chk_fail(void){

}


/* from ./stubs/functions/__sw_hweight16.c */
unsigned int __sw_hweight16(unsigned int w){
	unsigned int res = w - ((w >> 1) & 0x5555);

	res = (res & 0x3333) + ((res >> 2) & 0x3333);
	res = (res + (res >> 4)) & 0x0F0F;
	return (res + (res >> 8)) & 0x00FF;
}


/* from ./stubs/functions/__sw_hweight32.c */
unsigned int __sw_hweight32(unsigned int w){
	#ifdef CONFIG_ARCH_HAS_FAST_MULTIPLIER
	w -= (w >> 1) & 0x55555555;
	w =  (w & 0x33333333) + ((w >> 2) & 0x33333333);
	w =  (w + (w >> 4)) & 0x0f0f0f0f;
	return (w * 0x01010101) >> 24;
	#else
	unsigned int res = w - ((w >> 1) & 0x55555555);
	res = (res & 0x33333333) + ((res >> 2) & 0x33333333);
	res = (res + (res >> 4)) & 0x0F0F0F0F;
	res = res + (res >> 8);
	return (res + (res >> 16)) & 0x000000FF;
	#endif
}


/* from ./stubs/functions/__sw_hweight64.c */
unsigned long __sw_hweight64(__u64 w){
	#if BITS_PER_LONG == 32
	return __sw_hweight32((unsigned int)(w >> 32)) + __sw_hweight32((unsigned int)w);
	#elif BITS_PER_LONG == 64
	#ifdef CONFIG_ARCH_HAS_FAST_MULTIPLIER
	w -= (w >> 1) & 0x5555555555555555ul;
	w =  (w & 0x3333333333333333ul) + ((w >> 2) & 0x3333333333333333ul);
	w =  (w + (w >> 4)) & 0x0f0f0f0f0f0f0f0ful;
	return (w * 0x0101010101010101ul) >> 56;
	#else
	__u64 res = w - ((w >> 1) & 0x5555555555555555ul);
	res = (res & 0x3333333333333333ul) + ((res >> 2) & 0x3333333333333333ul);
	res = (res + (res >> 4)) & 0x0F0F0F0F0F0F0F0Ful;
	res = res + (res >> 8);
	res = res + (res >> 16);
	return (res + (res >> 32)) & 0x00000000000000FFul;
	#endif
	#endif
}


/* from ./stubs/functions/__sw_hweight8.c */
unsigned int __sw_hweight8(unsigned int w){
	unsigned int res = w - ((w >> 1) & 0x55);

	res = (res & 0x33) + ((res >> 2) & 0x33);
	return (res + (res >> 4)) & 0x0F;
}


/* from ./stubs/functions/__sysfs_match_string.c */
int __sysfs_match_string(const char * const *array, size_t n, const char *str){
	int ret = 0;
	int index = 0;
	const char *item = NULL;

	for (index = 0; index < n; index++) {
		item = array[index];
		if (!item){
			break;
		}
		if (sysfs_streq(item, str)){
			return index;
		}
	}

	ret = -EINVAL;
	return ret;
}


/* from ./stubs/functions/__tasklet_hi_schedule.c */
void __tasklet_hi_schedule(struct tasklet_struct *tasklet){
	if (tasklet == NULL || tasklet_test_state(tasklet, TASKLET_STATE_KILL)){
		goto end;
	}
	tasklet_set_state(tasklet, TASKLET_STATE_SCHED);
	queue_tasklet(tasklet, TASKLET_PRIO_HIGH);
	end:
}


/* from ./stubs/functions/__tasklet_schedule.c */
void __tasklet_schedule(struct tasklet_struct *tasklet){
	if (tasklet == NULL || tasklet_test_state(tasklet, TASKLET_STATE_KILL)){
		goto end;
	}
	tasklet_set_state(tasklet, TASKLET_STATE_SCHED);
	queue_tasklet(tasklet, TASKLET_PRIO_NORMAL);
	end:
}



/* from ./stubs/functions/__timer_delete_sync.c */
int __timer_delete_sync(struct timer_list *timer, bool shutdown){
	int was_pending = 0;
	struct hlist_node *next = NULL;
	struct hlist_node **pprev = NULL;

	pthread_mutex_lock(&director.timer_lock);

	if (timer->entry.pprev != NULL) {
		was_pending = 1;
		next  = timer->entry.next;
		pprev = timer->entry.pprev;
		*pprev = next;
		if (next != NULL) {
			next->pprev = pprev;
		}
		timer->entry.next  = NULL;
		timer->entry.pprev = NULL;
		pthread_cond_signal(&director.timer_cond);
	}

	/* if this timer's callback is currently running, wait for it to finish */
	while (director.timer_executing == timer) {
		pthread_cond_wait(&director.timer_cond, &director.timer_lock);
	}

	pthread_mutex_unlock(&director.timer_lock);
	return was_pending;
}


/* from ./stubs/functions/__trace_set_current_state.c */
void __trace_set_current_state(long state_value){

}


/* from ./stubs/functions/__trace_trigger_soft_disabled.c */
bool __trace_trigger_soft_disabled(void *file){
	return false;
}


/* from ./stubs/functions/__ubsan_handle_load_invalid_value.c */
void __ubsan_handle_load_invalid_value(void *_data, void *val){

}


/* from ./stubs/functions/__ubsan_handle_out_of_bounds.c */
void __ubsan_handle_out_of_bounds(void *_data, void *index){

}


/* from ./stubs/functions/__ubsan_handle_shift_out_of_bounds.c */
void __ubsan_handle_shift_out_of_bounds(void *_data, void *lhs, void *rhs){

}


/* from ./stubs/functions/__udelay.c */
void __udelay(unsigned long usecs){
	__const_udelay(usecs * 0x10C7UL); /* 2**32 / 1000000 (rounded up) */
}



/* from ./stubs/functions/__usecs_to_jiffies.c */
unsigned long __usecs_to_jiffies(const unsigned int u){
	if (u > jiffies_to_usecs(MAX_JIFFY_OFFSET)){
		return MAX_JIFFY_OFFSET;
	}
	return _usecs_to_jiffies(u);
}


/* from ./stubs/functions/__vcalloc_noprof.c */
void *__vcalloc_noprof(size_t n, size_t size, int flags){
	return calloc(n, size);
}


/* from ./stubs/functions/__wake_up.c */
int __wake_up(struct wait_queue_head *wq_head, unsigned int mode, int nr_exclusive, void *key){
	int ret = 0;
	int wake_up_executed = 0;
	unsigned long flags = 0;
	struct wait_queue_entry *pos = NULL;
	struct wait_queue_entry *n = NULL;

	waitqueue_lock(&wq_head->lock);

	list_for_each_entry_safe(pos, n, &wq_head->head, entry) {
		flags = pos->flags;

		if (pos->func != NULL){
			ret = pos->func(pos, mode, 0, key);
		}
		if (ret > 0 && (flags & WQ_FLAG_EXCLUSIVE)){
			wake_up_executed++;
		}
		if (nr_exclusive > 0 && wake_up_executed >= nr_exclusive){
			break;
		}
	}

	waitqueue_unlock(&wq_head->lock);
	return wake_up_executed;
}


/* from ./stubs/functions/__warn_flushing_systemwide_wq.c */
void __warn_flushing_systemwide_wq(void){
	printk("WARNING: Flushing system-wide workqueues will be prohibited in near future.\n");
}


/* from ./stubs/functions/__warn_printk.c */
int __warn_printk(const char *fmt, ...){
	int ret = 0;
	va_list ap;

	va_start(ap, fmt);
	ret = vprintf(fmt, ap);
	va_end(ap);
	return ret;
}


/* from ./stubs/functions/__x86_indirect_thunk_r10.c */
void __x86_indirect_thunk_r10(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_r11.c */
void __x86_indirect_thunk_r11(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_r12.c */
void __x86_indirect_thunk_r12(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_r13.c */
void __x86_indirect_thunk_r13(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_r14.c */
void __x86_indirect_thunk_r14(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_r15.c */
void __x86_indirect_thunk_r15(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_r8.c */
void __x86_indirect_thunk_r8(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_r9.c */
void __x86_indirect_thunk_r9(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_rax.c */
void __x86_indirect_thunk_rax(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_rbp.c */
void __x86_indirect_thunk_rbp(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_rbx.c */
void __x86_indirect_thunk_rbx(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_rcx.c */
void __x86_indirect_thunk_rcx(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_rdi.c */
void __x86_indirect_thunk_rdi(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_rdx.c */
void __x86_indirect_thunk_rdx(void){

}


/* from ./stubs/functions/__x86_indirect_thunk_rsi.c */
void __x86_indirect_thunk_rsi(void){

}


/* from ./stubs/functions/__x86_return_thunk.c */
void __x86_return_thunk(void){

}


/* from ./stubs/functions/_copy_from_user.c */
unsigned long _copy_from_user(void *to, const void __user *from, unsigned long n){
	return _inline_copy_from_user(to, from, n);
}


/* from ./stubs/functions/_copy_to_user.c */
unsigned long _copy_to_user(void __user *to, const void *from, unsigned long n){
	return _inline_copy_to_user(to, from, n);
}


/* from ./stubs/functions/_dev_err.c */
void _dev_err(const struct device *dev, const char *fmt, ...){
	va_list ap;
	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
}


/* from ./stubs/functions/_dev_info.c */
void _dev_info(const struct device *dev, const char *fmt, ...){
	int len = 0;
	va_list ap;
	char buf[2048] = {};

	va_start(ap, fmt);
	len = vsnprintf(buf, sizeof(buf), fmt, ap);
	va_end(ap);

	if(len < 0){
		return;
	}

	if(len >= sizeof(buf)){
		len = sizeof(buf) - 1;
	}

	if(len >= 2 && buf[len - 2] == '\\' && buf[len - 1] == 'n'){
		buf[len - 2] = '\n';
		buf[len - 1] = '\0';
	}

	printf("%s", buf);
}


/* from ./stubs/functions/_dev_printk.c */
void _dev_printk(const char *level, const void *dev, const char *fmt, ...){
	va_list ap;
	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
}


/* from ./stubs/functions/_dev_warn.c */
void _dev_warn(const struct device *dev, const char *fmt, ...){
	fmt += 2;
	va_list ap;
	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
}


/* from ./stubs/functions/_find_first_zero_bit.c */
unsigned long _find_first_zero_bit(const unsigned long *addr, unsigned long size){
	return FIND_FIRST_BIT(~addr[idx], /* nop */, size);
}


/* from ./stubs/functions/_find_last_bit.c */
unsigned long _find_last_bit(const unsigned long *addr, unsigned long size){
	if (size) {
		unsigned long val = BITMAP_LAST_WORD_MASK(size);
		unsigned long idx = (size-1) / BITS_PER_LONG;

		do {
			val &= addr[idx];
			if (val)
				return idx * BITS_PER_LONG + __fls(val);

			val = ~0ul;
		} while (idx--);
	}
	return size;
}


/* from ./stubs/functions/_find_next_and_bit.c */
unsigned long _find_next_and_bit(const unsigned long *addr1, const unsigned long *addr2, unsigned long nbits, unsigned long start){
	return FIND_NEXT_BIT(addr1[idx] & addr2[idx], /* nop */, nbits, start);
}


/* from ./stubs/functions/_find_next_bit.c */
unsigned long _find_next_bit(const unsigned long *addr, unsigned long nbits, unsigned long start){
	return FIND_NEXT_BIT(addr[idx], /* nop */, nbits, start);
}


/* from ./stubs/functions/_find_next_or_bit.c */
unsigned long _find_next_or_bit(const unsigned long *addr1, const unsigned long *addr2, unsigned long nbits, unsigned long start){
	return FIND_NEXT_BIT(addr1[idx] | addr2[idx], /* nop */, nbits, start);
}


/* from ./stubs/functions/_find_next_zero_bit.c */
unsigned long _find_next_zero_bit(const unsigned long *addr, unsigned long nbits, unsigned long start){
	return FIND_NEXT_BIT(~addr[idx], /* nop */, nbits, start);
}


/* from ./stubs/functions/_inline_copy_from_user.c */
unsigned long _inline_copy_from_user(void *to, const void *from, unsigned long n){
	memcpy(to, from, n);
}


/* from ./stubs/functions/_inline_copy_to_user.c */
unsigned long _inline_copy_to_user(void *to, void *from, unsigned long n){
	int ret = 0;

	if(n < sizeof(director.driver_to_userspace_buffer)){
		memcpy(&director.driver_to_userspace_buffer, from, n);
		return ret;
	}else{
		memset(&director.driver_to_userspace_buffer, 0xFF, sizeof(director.driver_to_userspace_buffer));
		ret = -EINVAL;
		return ret;
	}
}


/* from ./stubs/functions/_local_bh_enable.c */
void _local_bh_enable(void){
	/* do nothing */
}


/* from ./stubs/functions/_printk.c */
int _printk(const char *fmt, ...){
	int ret = 0;
	va_list ap;

	if(fmt != NULL && fmt[0] == '\001' && fmt[1] >= '0' && fmt[1] <= '7'){
		fmt += 2;
	}
	va_start(ap, fmt);
	ret = vprintf(fmt, ap);
	va_end(ap);
	return ret;
}



/* from ./stubs/functions/_raw_spin_lock.c */
void _raw_spin_lock(void *spin_lock){

}


/* from ./stubs/functions/_raw_spin_lock_bh.c */
void _raw_spin_lock_bh(void *spin_lock){

}


/* from ./stubs/functions/_raw_spin_lock_irq.c */
void _raw_spin_lock_irq(void *lock){

}


/* from ./stubs/functions/_raw_spin_lock_irqsave.c */
void _raw_spin_lock_irqsave(void *spin_lock){

}


/* from ./stubs/functions/_raw_spin_unlock.c */
void _raw_spin_unlock(void *spin_lock){

}


/* from ./stubs/functions/_raw_spin_unlock_bh.c */
void _raw_spin_unlock_bh(void *spin_lock){

}


/* from ./stubs/functions/_raw_spin_unlock_irq.c */
void _raw_spin_unlock_irq(void *lock){

}


/* from ./stubs/functions/_raw_spin_unlock_irqrestore.c */
void _raw_spin_unlock_irqrestore(void *spin_lock, unsigned long flags){

}


/* from ./stubs/functions/_timer_delete.c */
int _timer_delete(struct timer_list *timer){
	int ret = 0;

	ret = __timer_delete(timer, false);
	return ret;
}


/* from ./stubs/functions/acpi_check_dsm.c */
bool acpi_check_dsm(void *handle, void *guid, u64 rev, u64 funcs){
	return false;
}


/* from ./stubs/functions/acpi_evaluate_dsm.c */
union acpi_object *acpi_evaluate_dsm(void *handle, ...){
	return NULL;
}



/* from ./stubs/functions/acpi_evaluate_object.c */
int acpi_evaluate_object(void *obj, ...){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/acpi_evaluation_failure_warn.c */
void acpi_evaluation_failure_warn(void *handle, const char *name, int status){

}


/* from ./stubs/functions/acpi_execute_simple_method.c */
int acpi_execute_simple_method(void *handle, char *method, u64 arg){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/acpi_get_handle.c */
int acpi_get_handle(void *parent, const char *pathname, void *ret_handle){
	int ret = 0;

	return ret;
}



/* from ./stubs/functions/acpi_has_method.c */
bool acpi_has_method(void *handle, char *name){
	return false;
}



/* from ./stubs/functions/add_timer.c */
void add_timer(struct timer_list *timer){
	mod_timer(timer, timer->expires);
}


/* from ./stubs/functions/alloc_etherdev_mqs.c */
struct net_device *alloc_etherdev_mqs(int sizeof_priv, unsigned int txqs, unsigned int rxqs){
	return alloc_netdev_mqs(sizeof_priv, "wlan%d", 0, NULL, txqs, rxqs);
}


/* from ./stubs/functions/alloc_netdev_dummy.c */
struct net_device *alloc_netdev_dummy(int sizeof_priv){
	return alloc_netdev_mqs(sizeof_priv, "dummy#", 0, init_dummy_netdev, 1, 1);
}


/* from ./stubs/functions/alloc_netdev_mqs.c */
struct net_device *alloc_netdev_mqs(int sizeof_priv, char *name, unsigned char name_assign_type, void (*setup)(struct net_device *), unsigned int txqs, unsigned int rxqs){
	int netdev_size = 0;
	unsigned int maxqs = 0;
	size_t napi_config_sz = 0;
	struct net_device *netdev = NULL;

	if (txqs < 1) {
		#ifdef ENABLE_DBG_PRINT
		pr_err("[!] unable to allocate device with zero queues\n");
		#endif
		return NULL;
	}

	if (rxqs < 1) {
		#ifdef ENABLE_DBG_PRINT
		pr_err("[!] unable to allocate device with zero RX queues\n");
		#endif
		return NULL;
	}

	maxqs = max(txqs, rxqs);
	if(director.struct_sizes.net_device == 0){
		netdev_size = NET_DEVICE_STRUCT_SIZE;
	}else{
		netdev_size = director.struct_sizes.net_device;
	}
	netdev = calloc(1, ALIGN(netdev_size, 32) + sizeof_priv);
	if (netdev == NULL){
		#ifdef ENABLE_DBG_PRINT
		printf("[!] failed to allocate netdev!\n");
		#endif
		return NULL;
	}

	netdev->priv_len = sizeof_priv;
	refcount_set(&netdev->dev_refcnt, 1);
	if (dev_addr_init(netdev)){
		#ifdef ENABLE_DBG_PRINT
		printf("[!] failed to init netdev addr!\n");
		#endif
		goto free_all;
	}

	dev_mc_init(netdev);
	dev_uc_init(netdev);

	INIT_LIST_HEAD(&netdev->unreg_list);
	INIT_LIST_HEAD(&netdev->close_list);
	INIT_LIST_HEAD(&netdev->ptype_all);
	INIT_LIST_HEAD(&netdev->ptype_specific);
	INIT_LIST_HEAD(&netdev->net_notifier_list);

	netdev->gso_max_size = GSO_MAX_SIZE;
	netdev->gso_max_segs = GSO_MAX_SEGS;

	netdev->priv_flags = IFF_XMIT_DST_RELEASE | IFF_XMIT_DST_RELEASE_PERM;
	if(setup != NULL){
		setup(netdev);
	}

	if (netdev->tx_queue_len == 0) {
		netdev->priv_flags |= IFF_NO_QUEUE;
		netdev->tx_queue_len = DEFAULT_TX_QUEUE_LEN;
	}
	netdev->num_tx_queues = txqs;
	netdev->real_num_tx_queues = txqs;
	if(netdev->name == NULL){
		netdev->name = calloc(1, IFNAMSIZ);
	}
	strncpy((char *)&netdev->name, name, IFNAMSIZ);
	netdev->name_assign_type = name_assign_type;
	netdev->group = INIT_NETDEV_GROUP;

	director.net_device = netdev;
	return netdev;

	free_all:
	free(netdev);
	return NULL;
}


/* from ./stubs/functions/alloc_skb_for_msg.c */
struct sk_buff *alloc_skb_for_msg(struct sk_buff *first){
	struct sk_buff *n = NULL;

	n = alloc_skb(0, GFP_ATOMIC);
	if (n == NULL){
		return NULL;
	}

	n->len = first->len;
	n->data_len = first->len;
	n->truesize = first->truesize;

	skb_shinfo(n)->frag_list = first;

	__copy_skb_header(n, first);
	n->destructor = NULL;
	return n;
}


/* from ./stubs/functions/alloc_workqueue.c */
struct workqueue_struct *alloc_workqueue(const char *name, unsigned int flags, int max_active){
	struct workqueue_struct *wq = NULL;
	pthread_condattr_t cattr = {};

	wq = (struct workqueue_struct *)calloc(1, sizeof(struct workqueue_struct));
	if (wq == NULL){
		return NULL;
	}

	strncpy(wq->name, name, sizeof(wq->name));
	pthread_mutex_init(&wq->lock, NULL);

	pthread_condattr_init(&cattr);
	wq->clock_id = CLOCK_MONOTONIC;
	pthread_condattr_setclock(&cattr, wq->clock_id);
	pthread_cond_init(&wq->cond, &cattr);
	pthread_condattr_destroy(&cattr);

	INIT_LIST_HEAD(&wq->work_list);
	INIT_LIST_HEAD(&wq->delayed_list);

	wq->thread = 0;
	return wq;
}


/* from ./stubs/functions/alloc_workqueue_noprof.c */
struct workqueue_struct *alloc_workqueue_noprof(const char *fmt, unsigned int flags, int max_active){
	struct workqueue_struct *wq = NULL;

	wq = alloc_workqueue(fmt, flags, max_active);
	return wq;
}


/* from ./stubs/functions/autoremove_wake_function.c */
int autoremove_wake_function(struct wait_queue_entry *wq_entry, unsigned mode, int sync, void *key){
	int ret = 0;
	struct __task_struct *task_struct = NULL;

	ret = true;
	if (wq_entry_is_linked(wq_entry) == true){
		list_del_init(&wq_entry->entry);
	}

	task_struct = (struct __task_struct *)wq_entry->private;
	if (task_struct != NULL){
		wake_up_process(task_struct);
	}

	return ret;
}


/* from ./stubs/functions/baswap.c */
void baswap(char *dst, const char *src){
	unsigned char *d = NULL;
	const unsigned char *s = NULL;

	s = (const unsigned char *)src;
	d = (unsigned char *)dst;

	for (u8 i = 0; i < 6; i++){
		d[i] = s[5 - i];
	}
}


/* from ./stubs/functions/bcmp.c */
int bcmp(const void *a, const void *b, size_t len){
	int ret = 0;

	ret = memcmp(a, b, len);
	return ret;
}


/* from ./stubs/functions/bit_wait_timeout.c */
int bit_wait_timeout(struct wait_bit_key *key, int mode){
	int ret = 0;

	if(key == NULL){
		return -EINVAL;
	}
	if(!test_bit(key->bit_nr, key->flags)){
		return ret;
	}
	return key->timeout == 0 ? -EAGAIN : 1;
}


/* from ./stubs/functions/bitmap_cut.c */
void bitmap_cut(unsigned long *dst, unsigned long *src, unsigned int first, unsigned int cut, unsigned int nbits){
	unsigned int len = BITS_TO_LONGS(nbits);
	unsigned long keep = 0, carry;

	if (first % BITS_PER_LONG) {
		keep = src[first / BITS_PER_LONG] & (~0UL >> (BITS_PER_LONG - first % BITS_PER_LONG));
	}

	memmove(dst, src, len * sizeof(*dst));

	while (cut--) {
		for (unsigned int i = first / BITS_PER_LONG; i < len; i++) {
			if (i < len - 1){
				carry = dst[i + 1] & 1UL;
			}else{
				carry = 0;
			}
			dst[i] = (dst[i] >> 1) | (carry << (BITS_PER_LONG - 1));
		}
	}

	dst[first / BITS_PER_LONG] &= ~0UL << (first % BITS_PER_LONG);
	dst[first / BITS_PER_LONG] |= keep;
}


/* from ./stubs/functions/bpf_trace_run1.c */
void bpf_trace_run1(void *link, u64 arg1){

}


/* from ./stubs/functions/bpf_trace_run2.c */
void bpf_trace_run2(void *link, u64 arg1, u64 arg2){

}


/* from ./stubs/functions/bpf_trace_run3.c */
void bpf_trace_run3(void *link, u64 arg1, u64 arg2, u64 arg3){

}


/* from ./stubs/functions/bpf_trace_run4.c */
void bpf_trace_run4(void *link, u64 arg1, u64 arg2, u64 arg3, u64 arg4){

}


/* from ./stubs/functions/bpf_trace_run5.c */
void bpf_trace_run5(void *link, u64 arg1, u64 arg2, u64 arg3, u64 arg4, u64 arg5){

}


/* from ./stubs/functions/bpf_trace_run6.c */
void bpf_trace_run6(void *link, u64 arg1, u64 arg2, u64 arg3, u64 arg4, u64 arg5, u64 arg6){

}


/* from ./stubs/functions/bpf_trace_run7.c */
void bpf_trace_run7(void *link, u64 arg1, u64 arg2, u64 arg3, u64 arg4, u64 arg5, u64 arg6, u64 arg7){

}


/* from ./stubs/functions/bpf_trace_run8.c */
void bpf_trace_run8(void *link, u64 arg1, u64 arg2, u64 arg3, u64 arg4, u64 arg5, u64 arg6, u64 arg7, u64 arg8){

}


/* from ./stubs/functions/bt_dbg.c */
void bt_dbg(const char *format, ...){
	va_list args;

	va_start(args, format);
	vprintf(format, args);
	va_end(args);
}


/* from ./stubs/functions/bt_err.c */
void bt_err(const char *format, ...){
	va_list args;

	va_start(args, format);
	vprintf(format, args);
	va_end(args);
}


/* from ./stubs/functions/bt_err_ratelimited.c */
void bt_err_ratelimited(const char *format, ...){
	va_list args;

	va_start(args, format);
	vprintf(format, args);
	va_end(args);
}


/* from ./stubs/functions/bt_info.c */
void bt_info(const char *format, ...){
	va_list args;

	va_start(args, format);
	vprintf(format, args);
	va_end(args);
}


/* from ./stubs/functions/bt_status.c */
__u8 bt_status(int err){
	if (err >= 0){
		return err;
	}

	switch (err) {
	case -EBADRQC:
		return 0x01;
	case -ENOTCONN:
		return 0x02;
	case -EIO:
		return 0x03;
	case -EHOSTDOWN:
		return 0x04;
	case -EACCES:
		return 0x05;
	case -EBADE:
		return 0x06;
	case -ENOMEM:
		return 0x07;
	case -ETIMEDOUT:
		return 0x08;
	case -EMLINK:
		return 0x09;
	case -EALREADY:
		return 0x0b;
	case -EBUSY:
		return 0x0c;
	case -ECONNREFUSED:
		return 0x0d;
	case -EOPNOTSUPP:
		return 0x11;
	case -EINVAL:
		return 0x12;
	case -ECONNRESET:
		return 0x13;
	case -ECONNABORTED:
		return 0x16;
	case -ELOOP:
		return 0x17;
	case -EPROTONOSUPPORT:
		return 0x1a;
	case -EPROTO:
		return 0x19;
	default:
		return 0x1f;
	}
}


/* from ./stubs/functions/bt_to_errno.c */
int bt_to_errno(__u16 code){
	int ret = 0;

	switch (code) {
	case 0:
		return ret;
	case 0x01:
		ret = EBADRQC;
		return ret;
	case 0x02:
		ret = ENOTCONN;
		return ret;
	case 0x03:
		ret = EIO;
		return ret;
	case 0x04:
	case 0x3c:
		ret = EHOSTDOWN;
		return ret;
	case 0x05:
		ret = EACCES;
		return ret;
	case 0x06:
		ret = EBADE;
		return ret;
	case 0x07:
		ret = ENOMEM;
		return ret;
	case 0x08:
		ret = ETIMEDOUT;
		return ret;
	case 0x09:
		ret = EMLINK;
		return ret;
	case 0x0a:
		ret = EMLINK;
		return ret;
	case 0x0b:
		ret = EALREADY;
		return ret;
	case 0x0c:
		ret = EBUSY;
		return ret;
	case 0x0d:
	case 0x0e:
	case 0x0f:
		ret = ECONNREFUSED;
		return ret;
	case 0x10:
		ret = ETIMEDOUT;
		return ret;
	case 0x11:
	case 0x27:
	case 0x29:
	case 0x20:
		ret = EOPNOTSUPP;
		return ret;
	case 0x12:
		ret = EINVAL;
		return ret;
	case 0x13:
	case 0x14:
	case 0x15:
		ret = ECONNRESET;
		return ret;
	case 0x16:
		ret = ECONNABORTED;
		return ret;
	case 0x17:
		ret = ELOOP;
		return ret;
	case 0x18:
		ret = EACCES;
		return ret;
	case 0x1a:
		ret = EPROTONOSUPPORT;
		return ret;
	case 0x1b:
		ret = ECONNREFUSED;
		return ret;
	case 0x19:
	case 0x1e:
	case 0x23:
	case 0x24:
	case 0x25:
		ret = EPROTO;
		return ret;
	default:
		ret = ENOSYS;
		return ret;
	}
}


/* from ./stubs/functions/bt_warn.c */
void bt_warn(const char *format, ...){
	va_list args;

	va_start(args, format);
	vprintf(format, args);
	va_end(args);
}


/* from ./stubs/functions/bt_warn_ratelimited.c */
void bt_warn_ratelimited(const char *format, ...){
	va_list args;

	va_start(args, format);
	vprintf(format, args);
	va_end(args);
}


/* from ./stubs/functions/build_skb.c */
struct sk_buff *build_skb(void *data, unsigned int frag_size){
	struct sk_buff *skb = NULL;

	skb = __build_skb(data, frag_size);
	if (likely(skb && frag_size)) {
		skb->head_frag = 1;
	}
	return skb;
}


/* from ./stubs/functions/build_skb_around.c */
struct sk_buff *build_skb_around(struct sk_buff *skb, void *data, unsigned int frag_size){
	if (unlikely(!skb)){
		return NULL;
	}
	__build_skb_around(skb, data, frag_size);
	if (frag_size) {
		skb->head_frag = 1;
	}
	return skb;
}


/* from ./stubs/functions/cancel_delayed_work.c */
int cancel_delayed_work(struct delayed_work *dwork){
	int ret = 0;
	long flags = 0;
	bool cancel = false;
	struct work_struct *work = NULL;
	struct workqueue_struct *wq = NULL;

	if (dwork == NULL){
		return ret;
	}

	work = &dwork->work;
	if (!(work_flags(work) & (WORK_STRUCT_PENDING | WORK_STRUCT_RUNNING))){
		return ret;
	}
	wq = work_wq(work);
	if (wq == NULL){
		return ret;
	}

	pthread_mutex_lock(&wq->lock);
	flags = work_flags(work);
	if (flags & WORK_STRUCT_PENDING) {
		if (work_is_linked(work)){
			list_del_init(&work->entry);
		}
		atomic_store_explicit(&work->data, 0, memory_order_release);
		pthread_cond_broadcast(&wq->cond);
		cancel = true;
	}
	pthread_mutex_unlock(&wq->lock);
	return cancel;
}


/* from ./stubs/functions/cancel_delayed_work_sync.c */
int cancel_delayed_work_sync(struct delayed_work *dwork){
	int ret = 0;

	if (dwork == NULL){
		return ret;
	}
	ret = cancel_delayed_work(dwork);
	flush_work(&dwork->work);
	return ret;
}


/* from ./stubs/functions/cancel_work_sync.c */
int cancel_work_sync(struct work_struct *work){
	long ret = 0;
	int cancel = 0;
	long flags = 0;
	struct workqueue_struct *wq = NULL;

	if (work == NULL){
		return ret;
	}
	ret = atomic_load_explicit(&work->data, memory_order_acquire);
	if (!(ret & (WORK_STRUCT_PENDING | WORK_STRUCT_RUNNING))){
		return ret;
	}
	wq = (struct workqueue_struct *)(uintptr_t)(ret & ~(long)WORK_STRUCT_FLAG_MASK);
	if (wq == NULL){
		return ret;
	}
	pthread_mutex_lock(&wq->lock);
	if (work_flags(work) & WORK_STRUCT_PENDING) {
		flags = work_flags(work);
		if (work_is_linked(work)){
			list_del_init(&work->entry);
		}
		atomic_store_explicit(&work->data,
				      flags & WORK_STRUCT_RUNNING ? work_encode(wq, WORK_STRUCT_RUNNING) : 0,
				      memory_order_release);
		pthread_cond_broadcast(&wq->cond);
		cancel = true;
	}

	pthread_mutex_unlock(&wq->lock);
	flush_work(work);
	return cancel;
}


/* from ./stubs/functions/capable.c */
bool capable(int cap){
	return true;
}


/* from ./stubs/functions/cdev_add.c */
int cdev_add(struct cdev *p, u32 dev, unsigned count){
	int ret = 0;

	p->dev = dev;
	p->count = count;
	if (dev == WHITEOUT_DEV) {
		ret = -EBUSY;
		goto err;
	}

	kobject_get(p->kobj.parent);
	return ret;
	err:
	kfree_const(p->kobj.name);
	p->kobj.name = NULL;
	return ret;
}


/* from ./stubs/functions/cdev_init.c */
void cdev_init(struct cdev *cdev, const struct file_operations *fops){
	memset(cdev, 0, sizeof(struct cdev));
	INIT_LIST_HEAD(&cdev->list);
	cdev->ops = fops;
}


/* from ./stubs/functions/cfg80211_bss_iter.c */
void cfg80211_bss_iter(struct wiphy *wiphy, struct cfg80211_chan_def *chandef, void (*iter)(struct wiphy *wiphy, struct cfg80211_bss *bss, void *data), void *iter_data){
	struct ieee80211_local *local = NULL;
	struct cfg80211_internal_bss *bss = NULL;
	struct cfg80211_registered_device *rdev = NULL;

	local = director.ieee80211_local;

	rdev = local->rdev;
	if(rdev == NULL){
		goto end;
	}
	pthread_mutex_lock(&local->bss_lock);
	list_for_each_entry(bss, &rdev->bss_list, list) {
		if (!chandef || cfg80211_is_sub_chan(chandef, bss->pub.channel, false)){
			iter(wiphy, &bss->pub, iter_data);
		}
	}
	pthread_mutex_unlock(&local->bss_lock);
	end:
}


/* from ./stubs/functions/cfg80211_cac_event.c */
void cfg80211_cac_event(void *dev, void *chandef, int event, int gfp){

}


/* from ./stubs/functions/cfg80211_calculate_bitrate.c */
u32 cfg80211_calculate_bitrate(struct rate_info *rate){
	int ret = 0;

	if (rate->flags & RATE_INFO_FLAGS_MCS){
		ret = cfg80211_calculate_bitrate_ht(rate);
		return ret;
	}
	if (rate->flags & RATE_INFO_FLAGS_DMG){
		ret = cfg80211_calculate_bitrate_dmg(rate);
		return ret;
	}
	if (rate->flags & RATE_INFO_FLAGS_EXTENDED_SC_DMG){
		ret = cfg80211_calculate_bitrate_extended_sc_dmg(rate);
		return ret;
	}
	if (rate->flags & RATE_INFO_FLAGS_EDMG){
		ret = cfg80211_calculate_bitrate_edmg(rate);
		return ret;
	}
	if (rate->flags & RATE_INFO_FLAGS_VHT_MCS){
		ret = cfg80211_calculate_bitrate_vht(rate);
		return ret;
	}
	if (rate->flags & RATE_INFO_FLAGS_HE_MCS){
		ret = cfg80211_calculate_bitrate_he(rate);
		return ret;
	}
	if (rate->flags & RATE_INFO_FLAGS_EHT_MCS){
		ret = cfg80211_calculate_bitrate_eht(rate);
		return ret;
	}
	if (rate->flags & RATE_INFO_FLAGS_S1G_MCS){
		ret = cfg80211_calculate_bitrate_s1g(rate);
		return ret;
	}
	ret = rate->legacy;
	return ret;
}


/* from ./stubs/functions/cfg80211_ch_switch_notify.c */
void cfg80211_ch_switch_notify(void *dev, void *chandef, unsigned int link_id){

}


/* from ./stubs/functions/cfg80211_ch_switch_started_notify.c */
void cfg80211_ch_switch_started_notify(void *dev, void *chandef, unsigned int link_id, unsigned int count, bool quiet){

}


/* from ./stubs/functions/cfg80211_chandef_create.c */
void cfg80211_chandef_create(struct cfg80211_chan_def *chandef, struct ieee80211_channel *chan, enum nl80211_channel_type chan_type){

	if (chan == NULL){
		goto end;
	}
	chandef->chan = chan;
	chandef->freq1_offset = chan->freq_offset;
	switch (chan_type) {
	case NL80211_CHAN_NO_HT:
		chandef->width = NL80211_CHAN_WIDTH_20_NOHT;
		chandef->center_freq1 = chan->center_freq;
		break;
	case NL80211_CHAN_HT20:
		chandef->width = NL80211_CHAN_WIDTH_20;
		chandef->center_freq1 = chan->center_freq;
		break;
	case NL80211_CHAN_HT40PLUS:
		chandef->width = NL80211_CHAN_WIDTH_40;
		chandef->center_freq1 = chan->center_freq + 10;
		break;
	case NL80211_CHAN_HT40MINUS:
		chandef->width = NL80211_CHAN_WIDTH_40;
		chandef->center_freq1 = chan->center_freq - 10;
		break;
	default:
		goto end;
	}
	end:
}


/* from ./stubs/functions/cfg80211_connect_done.c */
void cfg80211_connect_done(void *dev, const void *params, int gfp){

}


/* from ./stubs/functions/cfg80211_cqm_beacon_loss_notify.c */
void cfg80211_cqm_beacon_loss_notify(struct net_device *dev, int gfp){

}


/* from ./stubs/functions/cfg80211_cqm_rssi_notify.c */
void cfg80211_cqm_rssi_notify(struct net_device *netdev, enum nl80211_cqm_rssi_threshold_event rssi_event, s32 rssi_level, int gfp){
	struct ieee80211_local *local = NULL;
	struct cfg80211_cqm_config *cqm_config = NULL;

	if (rssi_event != NL80211_CQM_RSSI_THRESHOLD_EVENT_LOW && rssi_event != NL80211_CQM_RSSI_THRESHOLD_EVENT_HIGH){
		goto end;
	}
	local = director.ieee80211_local;
	cqm_config = &local->cqm_config;
	if (cqm_config != NULL) {
		cqm_config->last_rssi_event_value = rssi_level;
		cqm_config->last_rssi_event_type = rssi_event;
		wiphy_work_queue(local->wiphy, &local->cqm_rssi_work);
	}
	end:
}


/* from ./stubs/functions/cfg80211_defragment_element.c */
ssize_t cfg80211_defragment_element(const struct element *elem, const u8 *ies, size_t ieslen, u8 *data, size_t data_len, u8 frag_id) {
	int ret = 0;
	int copied = 0;
	u8 elem_datalen = 0;
	const struct element *next = NULL;

	if (elem == NULL){
		ret = -EINVAL;
		return ret;
	}
	/* elem might be invalid after the memmove */
	next = (void *)(elem->data + elem->datalen);
	elem_datalen = elem->datalen;
	if (elem->id == WLAN_EID_EXTENSION) {
		copied = elem->datalen - 1;

		if (data != NULL) {
			if (copied > data_len){
				ret = -ENOSPC;
				return ret;
			}
			memmove(data, elem->data + 1, copied);
		}
	}else{
		copied = elem->datalen;

		if (data != NULL) {
			if (copied > data_len){
				ret = -ENOSPC;
				return ret;
			}
			memmove(data, elem->data, copied);
		}
	}

	/* Fragmented elements must have 255 bytes */
	if (elem_datalen < 255){
		return copied;
	}
	for (elem = next; elem->data < ies + ieslen && elem->data + elem->datalen <= ies + ieslen; elem = next) {
		/* elem might be invalid after the memmove */
		next = (void *)(elem->data + elem->datalen);

		if (elem->id != frag_id){
			break;
		}
		elem_datalen = elem->datalen;

		if (data != NULL) {
			if (copied + elem_datalen > data_len){
				ret = -ENOSPC;
				return ret;
			}
			memmove(data + copied, elem->data, elem_datalen);
		}
		copied += elem_datalen;
		/* Only the last fragment may be short */
		if (elem_datalen != 255){
			break;
		}
	}
	return copied;
}


/* from ./stubs/functions/cfg80211_del_sta_sinfo.c */
int cfg80211_del_sta_sinfo(void *dev, const unsigned char *mac_addr, void *sinfo, int gfp){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/cfg80211_disconnected.c */
void cfg80211_disconnected(void *dev, unsigned short reason, const unsigned char *ie, size_t ie_len, bool locally_generated, int gfp){

}


/* from ./stubs/functions/cfg80211_external_auth_request.c */
int cfg80211_external_auth_request(void *dev, void *params, int gfp){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/cfg80211_find_elem_match.c */
const struct element * cfg80211_find_elem_match(u8 eid, const u8 *ies, unsigned int len,  const u8 *match, unsigned int match_len, unsigned int match_offset){
	const struct element *elem = NULL;

	for_each_element_id(elem, eid, ies, len) {
		if (elem->datalen >= match_offset + match_len && !memcmp(elem->data + match_offset, match, match_len)){
			return elem;
		}
	}
	return NULL;
}


/* from ./stubs/functions/cfg80211_find_vendor_elem.c */
const struct element *cfg80211_find_vendor_elem(unsigned int oui, int oui_type, const u8 *ies, unsigned int len) {
	int match_len = 0;
	const struct element *elem = NULL;
	u8 match[] = { oui >> 16, oui >> 8, oui, oui_type };

	match_len = (oui_type < 0) ? 3 : sizeof(match);
	if (oui_type > 0xff){
		return NULL;
	}
	elem = cfg80211_find_elem_match(WLAN_EID_VENDOR_SPECIFIC, ies, len, match, match_len, 0);
	if (elem == NULL || elem->datalen < 4){
		return NULL;
	}
	return elem;
}


/* from ./stubs/functions/cfg80211_ft_event.c */
void cfg80211_ft_event(void *dev, void *ft_event){

}


/* from ./stubs/functions/cfg80211_get_ies_channel_number.c */
int cfg80211_get_ies_channel_number(const u8 *ie, size_t ielen, enum nl80211_band band){
	int ret = 0;
	const struct element *tmp = NULL;
	struct ieee80211_ht_operation *htop = NULL;
	struct ieee80211_s1g_oper_ie *s1gop = NULL;
	struct ieee80211_he_operation *he_oper = NULL;
	const struct ieee80211_he_6ghz_oper *he_6ghz_oper = NULL;

	if (band == NL80211_BAND_6GHZ) {
		he_oper = NULL;
		tmp = cfg80211_find_ext_elem(WLAN_EID_EXT_HE_OPERATION, ie, ielen);
		if (tmp && tmp->datalen >= sizeof(*he_oper) && tmp->datalen >= ieee80211_he_oper_size(&tmp->data[1])) {
			he_oper = (void *)&tmp->data[1];

			he_6ghz_oper = ieee80211_he_6ghz_oper(he_oper);
			if (!he_6ghz_oper){
				ret = -EINVAL;
				return ret;
			}
			return he_6ghz_oper->primary;
		}
	}else if (band == NL80211_BAND_S1GHZ) {
		tmp = cfg80211_find_elem(WLAN_EID_S1G_OPERATION, ie, ielen);
		if (tmp && tmp->datalen >= sizeof(struct ieee80211_s1g_oper_ie)) {
			s1gop = (void *)tmp->data;
			ret = s1gop->oper_ch;
			return ret;
		}
	}else{
		tmp = cfg80211_find_elem(WLAN_EID_DS_PARAMS, ie, ielen);
		if (tmp && tmp->datalen == 1){
			ret = tmp->data[0];
			return ret;
		}
		tmp = cfg80211_find_elem(WLAN_EID_HT_OPERATION, ie, ielen);
		if (tmp && tmp->datalen >= sizeof(struct ieee80211_ht_operation)) {
			htop = (void *)tmp->data;
			ret = htop->primary_chan;
			return ret;
		}
	}

	ret = -EINVAL;
	return ret;
}


/* from ./stubs/functions/cfg80211_gtk_rekey_notify.c */
void cfg80211_gtk_rekey_notify(struct net_device *dev, const u8 *bssid, const u8 *replay_ctr, int gfp){
	nl80211_gtk_rekey_notify(dev, dev, bssid, replay_ctr, gfp);
}


/* from ./stubs/functions/cfg80211_ibss_joined.c */
void cfg80211_ibss_joined(void *dev, const unsigned char *bssid, void *chan, int gfp){

}


/* from ./stubs/functions/cfg80211_inform_bss_frame_data.c */
void *cfg80211_inform_bss_frame_data(void *wiphy, void *data, void *mgmt, size_t len, int gfp){
	static unsigned char bss = 0;

	return &bss;
}


/* from ./stubs/functions/cfg80211_merge_profile.c */
size_t cfg80211_merge_profile(const u8 *ie, size_t ielen, const struct element *mbssid_elem, const struct element *sub_elem, u8 *merged_ie, size_t max_copy_len){
	int ret = 0;
	int copied_len = 0;
	const struct element *next_sub = NULL;
	const struct element *next_mbssid = NULL;

	copied_len = sub_elem->datalen;
	if (sub_elem->datalen > max_copy_len){
		return ret;
	}

	memcpy(merged_ie, sub_elem->data, sub_elem->datalen);

	while ((next_mbssid = cfg80211_get_profile_continuation(ie, ielen, mbssid_elem, sub_elem))) {
		next_sub = (void *)&next_mbssid->data[1];
		if (copied_len + next_sub->datalen > max_copy_len){
			break;
		}
		memcpy(merged_ie + copied_len, next_sub->data, next_sub->datalen);
		copied_len += next_sub->datalen;
	}
	return copied_len;
}


/* from ./stubs/functions/cfg80211_mgmt_tx_status_ext.c */
void cfg80211_mgmt_tx_status_ext(void *wdev, void *status, int gfp){

}


/* from ./stubs/functions/cfg80211_michael_mic_failure.c */
void cfg80211_michael_mic_failure(void *dev, const unsigned char *addr, int key_type, int key_id, const unsigned char *tsc, int gfp){

}


/* from ./stubs/functions/cfg80211_new_sta.c */
int cfg80211_new_sta(void *dev, const unsigned char *mac_addr, void *sinfo, int gfp){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/cfg80211_put_bss.c */
void cfg80211_put_bss(void *wiphy, void *bss){

}


/* from ./stubs/functions/cfg80211_ready_on_channel.c */
void cfg80211_ready_on_channel(void *wdev, unsigned long cookie, void *chan, unsigned int duration, int gfp){

}


/* from ./stubs/functions/cfg80211_remain_on_channel_expired.c */
void cfg80211_remain_on_channel_expired(void *wdev, unsigned long cookie, void *chan, int gfp){

}


/* from ./stubs/functions/cfg80211_report_wowlan_wakeup.c */
void cfg80211_report_wowlan_wakeup(void *vid, struct cfg80211_wowlan_wakeup *wowlan, int gfp){

}


/* from ./stubs/functions/cfg80211_roamed.c */
void cfg80211_roamed(void *dev, const void *info, int gfp){

}


/* from ./stubs/functions/cfg80211_rx_mgmt_ext.c */
bool cfg80211_rx_mgmt_ext(void *wdev, void *info){
	return true;
}


/* from ./stubs/functions/cfg80211_scan_done.c */
void cfg80211_scan_done(void *request, const void *info){
	scan_complete_defer();
}


/* from ./stubs/functions/cfg80211_unlink_bss.c */
void cfg80211_unlink_bss(void *wiphy, void *bss){

}


/* from ./stubs/functions/cfg80211_vendor_cmd_reply.c */
int cfg80211_vendor_cmd_reply(void *skb){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/check_bytes8.c */
void *check_bytes8(const u8 *start, u8 value, unsigned int bytes){
	while (bytes) {
		if (*start != value){
			return (void *)start;
		}
		start++;
		bytes--;
	}
	return NULL;
}


/* from ./stubs/functions/complete.c */
void complete(struct completion *x){
	atomic_fetch_add_explicit(&x->done, 1, memory_order_release);
	futex_wake(&x->done, 1, 0, 0);
}


/* from ./stubs/functions/complete_all.c */
void complete_all(struct completion *x){
	atomic_store_explicit(&x->done, INT_MAX, memory_order_release);
	futex_wake(&x->done, INT_MAX, 0, 0);
}


/* from ./stubs/functions/completion_done.c */
bool completion_done(struct completion *x){
	if (x == NULL) {
		return true;
	}
	if (!atomic_load_explicit(&x->done, memory_order_acquire)) {
		return false;
	}
	atomic_thread_fence(memory_order_seq_cst);
	return true;
}


/* from ./stubs/functions/consume_skb.c */
void consume_skb(struct sk_buff *skb){
	if (!skb_unref(skb)){
		return;
	}
	__kfree_skb(skb);
}


/* from ./stubs/functions/crc32_be.c */
u32 crc32_be(u32 crc, const void *p, size_t len){
	return crc32_be_arch(crc, p, len);
}


/* from ./stubs/functions/crc32_le.c */
u32 crc32_le(u32 crc, const void *p, size_t len){
	return crc32_le_arch(crc, p, len);
}


/* from ./stubs/functions/crc32_optimizations.c */
u32 crc32_optimizations(void){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/crc32c.c */
u32 crc32c(u32 crc, const void *p, size_t len){
	return crc32c_arch(crc, p, len);
}


/* from ./stubs/functions/crypto_aead_setauthsize.c */
int crypto_aead_setauthsize(struct crypto_aead *tfm, unsigned int authsize){
	int ret = 0;

	if ((!authsize && crypto_aead_maxauthsize(tfm)) || authsize > crypto_aead_maxauthsize(tfm)){
		ret = -EINVAL;
		return ret;
	}
	if (crypto_aead_alg(tfm)->setauthsize) {
		ret = crypto_aead_alg(tfm)->setauthsize(tfm, authsize);
		if (ret){
			return ret;
		}
	}
	tfm->authsize = authsize;
	return ret;
}


/* from ./stubs/functions/crypto_aead_setkey.c */
int crypto_aead_setkey(struct crypto_aead *tfm, const u8 *key, unsigned int keylen){
	int ret = 0;
	unsigned long alignmask = 0;

	alignmask = crypto_aead_alignmask(tfm);
	if ((unsigned long)key & alignmask){
		ret = setkey_unaligned(tfm, key, keylen);
	}else{
		ret = crypto_aead_alg(tfm)->setkey(tfm, key, keylen);
	}
	if (unlikely(ret)) {
		crypto_aead_set_flags(tfm, CRYPTO_TFM_NEED_KEY);
		return ret;
	}
	crypto_aead_clear_flags(tfm, CRYPTO_TFM_NEED_KEY);
	return ret;
}


/* from ./stubs/functions/crypto_alg_extsize.c */
unsigned int crypto_alg_extsize(struct crypto_alg *alg){
	int ret = 0;

	ret = alg->cra_ctxsize + (alg->cra_alignmask & ~(crypto_tfm_ctx_alignment() - 1));
	return ret;
}


/* from ./stubs/functions/crypto_alg_mod_lookup.c */
struct crypto_alg *crypto_alg_mod_lookup(const char *name, u32 type, u32 mask){
	int ok = 0;
	struct crypto_alg *alg = NULL;
	struct crypto_alg *larval = NULL;

	// TODO!
	/*
	 * If the internal flag is set for a cipher, require a caller to
	 * invoke the cipher with the internal flag to use that cipher.
	 * Also, if a caller wants to allocate a cipher that may or may
	 * not be an internal cipher, use type | CRYPTO_ALG_INTERNAL and
	 * !(mask & CRYPTO_ALG_INTERNAL).
	 */
	if (!((type | mask) & CRYPTO_ALG_INTERNAL)){
		mask |= CRYPTO_ALG_INTERNAL;
	}

	//larval = crypto_larval_lookup(name, type, mask);

	if (IS_ERR(larval) || !crypto_is_larval(larval)){
		return larval;
	}

	ok = crypto_probing_notify(CRYPTO_MSG_ALG_REQUEST, larval);

	if (ok == NOTIFY_STOP){
	//	alg = crypto_larval_wait(larval, type, mask);
	}else{
		crypto_mod_put(larval);
		alg = ERR_PTR(-ENOENT);
	}
	//	crypto_larval_kill(container_of(larval, struct crypto_larval, alg));
	return alg;
}


/* from ./stubs/functions/crypto_alloc_aead.c */
struct crypto_aead *crypto_alloc_aead(const char *alg_name, u32 type, u32 mask){
	static const struct crypto_type crypto_aead_type = {
		.extsize = crypto_alg_extsize,
		.init_tfm = crypto_aead_init_tfm,
		.free = crypto_aead_free_instance,
		.maskclear = ~CRYPTO_ALG_TYPE_MASK,
		.maskset = CRYPTO_ALG_TYPE_MASK,
		.type = CRYPTO_ALG_TYPE_AEAD,
		.tfmsize = offsetof(struct crypto_aead, base),
		.algsize = offsetof(struct aead_alg, base),
	};

	return crypto_alloc_tfm(alg_name, &crypto_aead_type, type, mask);
}


/* from ./stubs/functions/crypto_alloc_shash.c */
struct crypto_shash *crypto_alloc_shash(const char *alg_name, u32 type, u32 mask){
	return crypto_alloc_tfm(alg_name, NULL, type, mask);
}


/* from ./stubs/functions/crypto_alloc_tfm_node.c */
void *crypto_alloc_tfm_node(const char *alg_name, const struct crypto_type *frontend, u32 type, u32 mask, int node){
	int ret = 0;
	void *tfm = NULL;
	struct crypto_alg *alg = NULL;

	for (;;) {
		alg = crypto_find_alg(alg_name, frontend, type, mask);
		if (IS_ERR(alg)) {
			ret = PTR_ERR(alg);
			goto err;
		}

		tfm = crypto_create_tfm_node(alg, frontend, node);
		if (!IS_ERR(tfm)){
			return tfm;
		}

		crypto_mod_put(alg);
		ret = PTR_ERR(tfm);

		err:
		if (ret != -EAGAIN){
			break;
		}
		#if 0
		if (fatal_signal_pending(current)) {
			ret = -EINTR;
			break;
		}
		#endif
	}

	return ERR_PTR(ret);
}


/* from ./stubs/functions/crypto_create_tfm_node.c */
void *crypto_create_tfm_node(struct crypto_alg *alg, struct crypto_type *frontend, int node){
	int ret = 0;
	char *mem = NULL;
	struct crypto_tfm *tfm = NULL;
	struct crypto_type *type = NULL;

	mem = crypto_alloc_tfmmem(alg, frontend, node, GFP_KERNEL);
	if (IS_ERR(mem)){
		goto out;
	}

	tfm = (struct crypto_tfm *)(mem + frontend->tfmsize);
	tfm->fb = tfm;

	ret = frontend->init_tfm(tfm);
	if (ret){
		goto out_free_tfm;
	}

	if (!tfm->exit && alg->cra_init && (ret = alg->cra_init(tfm))){
		goto cra_init_failed;
	}

	goto out;

	cra_init_failed:
	/* inline 'crypto_exit_ops' here */
	type = tfm->__crt_alg->cra_type;

	if (type && tfm->exit){
		tfm->exit(tfm);
	}

	out_free_tfm:
	if (ret == -EAGAIN){
		crypto_shoot_alg(alg);
	}
	kfree(mem);
	mem = ERR_PTR(ret);

	out:
	return mem;
}


/* from ./stubs/functions/crypto_destroy_alg.c */
void crypto_destroy_alg(struct crypto_alg *alg){
	if (alg->cra_type && alg->cra_type->destroy){
		alg->cra_type->destroy(alg);
	}

	if (alg->cra_destroy != NULL){
		alg->cra_destroy(alg);
	}
}


/* from ./stubs/functions/crypto_destroy_tfm.c */
void crypto_destroy_tfm(void *mem, struct crypto_tfm *tfm){
	struct crypto_alg *alg = NULL;
	struct crypto_type *type = NULL;

	if (unlikely(!mem) || IS_ERR_VALUE((unsigned long)mem)){
		goto end;
	}

	if (!refcount_dec_and_test(&tfm->refcnt)){
		goto end;
	}

	alg = tfm->__crt_alg;

	if (!tfm->exit && alg->cra_exit){
		alg->cra_exit(tfm);
	}

	/* inline 'crypto_exit_ops' here */
	type = tfm->__crt_alg->cra_type;

	if (type && tfm->exit){
		tfm->exit(tfm);
	}

	/* inline also 'crypto_alg_put' here */
	if (refcount_dec_and_test(&alg->cra_refcnt)){
		crypto_destroy_alg(alg);
	}

	kfree_sensitive(mem);
	end:
}


/* from ./stubs/functions/crypto_find_alg.c */
struct crypto_alg *crypto_find_alg(const char *alg_name, const struct crypto_type *frontend, u32 type, u32 mask){
	if (frontend) {
		type &= frontend->maskclear;
		mask &= frontend->maskclear;
		type |= frontend->type;
		mask |= frontend->maskset;
	}

	return crypto_alg_mod_lookup(alg_name, type, mask);
}


/* from ./stubs/functions/crypto_mod_put.c */
void crypto_mod_put(struct crypto_alg *alg){
	if (refcount_dec_and_test(&alg->cra_refcnt)){
		crypto_destroy_alg(alg);
	}
}


/* from ./stubs/functions/crypto_probing_notify.c */
int crypto_probing_notify(unsigned long val, void *v){
	int ret = 0;

	return ret;
}



/* from ./stubs/functions/crypto_req_done.c */
void crypto_req_done(void *data, int err){
	struct crypto_wait *wait = NULL;

	wait = data;
	if (err == -EINPROGRESS){
		goto end;
	}
	wait->err = err;
	complete(&wait->completion);
	end:
}


/* from ./stubs/functions/crypto_shash_init.c */
int crypto_shash_init(struct shash_desc *desc){
	int ret = 0;

	if (crypto_shash_get_flags(desc->tfm) & CRYPTO_TFM_NEED_KEY){
		ret = -ENOKEY;
		return ret;
	}
	ret = __crypto_shash_init(desc);
	return ret;
}


/* from ./stubs/functions/crypto_shash_setkey.c */
int crypto_shash_setkey(struct crypto_shash *tfm, const u8 *key, unsigned int keylen){
	int ret = 0;
	struct shash_alg *shash = NULL;

	shash = crypto_shash_alg(tfm);
	ret = shash->setkey(tfm, key, keylen);
	if (unlikely(ret)) {
		shash_set_needkey(tfm, shash);
		return ret;
	}
	crypto_shash_clear_flags(tfm, CRYPTO_TFM_NEED_KEY);
	return ret;
}


/* from ./stubs/functions/crypto_shoot_alg.c */
void crypto_shoot_alg(struct crypto_alg *alg){
	alg->cra_flags |= CRYPTO_ALG_DYING;
}


/* from ./stubs/functions/csum_ipv6_magic.c */
__sum16 csum_ipv6_magic(struct in6_addr *saddr, struct in6_addr *daddr, __u32 len, __u8 proto, __wsum csum){
	int carry = 0;
	__u32 ulen = 0;
	__u32 uproto = 0;
	__u32 sum = (__force u32)csum;

	sum += (__force u32)saddr->s6_addr32[0];
	carry = (sum < (__force u32)saddr->s6_addr32[0]);
	sum += carry;

	sum += (__force u32)saddr->s6_addr32[1];
	carry = (sum < (__force u32)saddr->s6_addr32[1]);
	sum += carry;

	sum += (__force u32)saddr->s6_addr32[2];
	carry = (sum < (__force u32)saddr->s6_addr32[2]);
	sum += carry;

	sum += (__force u32)saddr->s6_addr32[3];
	carry = (sum < (__force u32)saddr->s6_addr32[3]);
	sum += carry;

	sum += (__force u32)daddr->s6_addr32[0];
	carry = (sum < (__force u32)daddr->s6_addr32[0]);
	sum += carry;

	sum += (__force u32)daddr->s6_addr32[1];
	carry = (sum < (__force u32)daddr->s6_addr32[1]);
	sum += carry;

	sum += (__force u32)daddr->s6_addr32[2];
	carry = (sum < (__force u32)daddr->s6_addr32[2]);
	sum += carry;

	sum += (__force u32)daddr->s6_addr32[3];
	carry = (sum < (__force u32)daddr->s6_addr32[3]);
	sum += carry;

	ulen = (__force u32)htonl((__u32) len);
	sum += ulen;
	carry = (sum < ulen);
	sum += carry;

	uproto = (__force u32)htonl(proto);
	sum += uproto;
	carry = (sum < uproto);
	sum += carry;

	return csum_fold((__force __wsum)sum);
}


/* from ./stubs/functions/csum_partial.c */
__wsum csum_partial(const void *buff, int len, __wsum wsum){
	unsigned int sum = (__force unsigned int)wsum;
	unsigned int result = do_csum(buff, len);

	/* add in old sum, and carry.. */
	result += sum;
	if (sum > result){
		result += 1;
	}
	return (__force __wsum)result;
}


/* from ./stubs/functions/debugfs_attr_read.c */
ssize_t debugfs_attr_read(struct file *file, char __user *buf, size_t len, loff_t *ppos){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/debugfs_create_devm_seqfile.c */
void debugfs_create_devm_seqfile(struct device *dev, const char *name, struct dentry *parent, int (*read_fn)(struct seq_file *s, void *data)){

}


/* from ./stubs/functions/debugfs_create_dir.c */
struct dentry *debugfs_create_dir(const char *name, struct dentry *parent){
	return ERR_PTR(-ENODEV);
}



/* from ./stubs/functions/debugfs_create_file_full.c */
void *debugfs_create_file_full(const char *name, int mode, void *parent, void *data, const void *aux, void *fops){
	return NULL;
}


/* from ./stubs/functions/debugfs_create_file_short.c */
void *debugfs_create_file_short(const char *name, int mode, void *parent, void *data, void *aux, void *fops){

}


/* from ./stubs/functions/delayed_work_timer_fn.c */
void delayed_work_timer_fn(struct workqueue_struct *wq){
	struct timespec now = {};
	struct work_struct *work = NULL;
	struct delayed_work *dwork = NULL;

	now = wq_now(wq);
	while (!list_empty(&wq->delayed_list)) {
		work = list_first_entry(&wq->delayed_list, struct work_struct, entry);
		dwork = container_of(work, struct delayed_work, work);

		if (timespec_cmp(&dwork->expires, &now) > 0){
			break;
		}
		list_del_init(&work->entry);
		atomic_store_explicit(&work->data, work_encode(wq, WORK_STRUCT_PENDING), memory_order_relaxed);
		list_add_tail(&work->entry, &wq->work_list);
	}
}


/* from ./stubs/functions/destroy_workqueue.c */
void destroy_workqueue(struct workqueue_struct *wq){
	pthread_t thread;
	bool free_wq = true;
	struct list_head *n = NULL;
	struct list_head *pos = NULL;
	struct work_struct *work = NULL;

	if(wq == NULL){
		goto out;
	}
	if(wq == &director.system_wq || wq == &director.system_percpu_wq || wq == &director.system_dfl_wq || wq == &director.system_freezable_wq){
		free_wq = false;
	}

	pthread_mutex_lock(&wq->lock);

	list_for_each_safe(pos, n, &wq->work_list) {
		work = container_of(pos, struct work_struct, entry);
		list_del_init(&work->entry);
		atomic_store_explicit(&work->data, 0, memory_order_release);
	}

	list_for_each_safe(pos, n, &wq->delayed_list) {
		work = container_of(pos, struct work_struct, entry);
		list_del_init(&work->entry);
		atomic_store_explicit(&work->data, 0, memory_order_release);
	}

	wq->stop = true;
	thread = wq->thread;
	pthread_cond_broadcast(&wq->cond);
	pthread_mutex_unlock(&wq->lock);

	if (thread != 0){
		pthread_join(thread, NULL);
	}

	pthread_cond_destroy(&wq->cond);
	pthread_mutex_destroy(&wq->lock);
	if(free_wq == true){
		free(wq);
	}

	out:
}


/* from ./stubs/functions/dev_addr_mod.c */
void dev_addr_mod(void *dev, unsigned int offset, const void *addr, size_t len){
	int free_slot = 0;
	u8 *dev_addr = NULL;
	struct net_device *netdev = NULL;

	netdev = (struct net_device *)dev;

	if(netdev == NULL || addr == NULL){
		goto end;
	}

	if(offset >= MAX_ADDR_LEN){
		goto end;
	}
	if(len > MAX_ADDR_LEN - offset){
		len = MAX_ADDR_LEN - offset;
	}

	free_slot = -1;
	for(int i = 0; i < 16; i++){
		if(netdev_addr_slots[i].dev == netdev){
			dev_addr = netdev_addr_slots[i].addr;
			goto setup_dev_addr;
		}
		if(netdev_addr_slots[i].dev == NULL && free_slot < 0){
			free_slot = i;
                }
	}

	if(free_slot < 0){
		free_slot = 0;
	}

	netdev_addr_slots[free_slot].dev = dev;
	memset(netdev_addr_slots[free_slot].addr, 0, MAX_ADDR_LEN);
	dev_addr = netdev_addr_slots[free_slot].addr;

	setup_dev_addr:
	if(dev_addr == NULL){
		goto end;
	}

	memcpy(dev_addr + offset, addr, len);
	netdev->dev_addr = dev_addr;
	end:
}


/* from ./stubs/functions/dev_alloc_name.c */
int dev_alloc_name(void *dev, const char *name){
	int ret = 0;
	char tmpl[IFNAMSIZ] = {};
	struct net_device *netdev = NULL;

	netdev = dev;
	if(netdev == NULL || name == NULL){
		ret = -EINVAL;
		return ret;
	}

	strncpy(tmpl, name, sizeof(tmpl) - 1);
	tmpl[sizeof(tmpl) - 1] = '\0';
	if(strchr(tmpl, '%') != NULL){
		snprintf((char *)&netdev->name, IFNAMSIZ, tmpl, 0);
	}else{
		strncpy((char *)&netdev->name, tmpl, IFNAMSIZ - 1);
		((char *)&netdev->name)[IFNAMSIZ - 1] = '\0';
	}
	return ret;
}


/* from ./stubs/functions/dev_coredumpv.c */
void dev_coredumpv(void *dev, void *data, size_t datalen, int gfp){

}


/* from ./stubs/functions/dev_driver_string.c */
const char *dev_driver_string(const struct device *dev){
	struct device_driver *drv = NULL;

	drv = dev->driver;
	return drv ? drv->name : "generic-usb";
}



/* from ./stubs/functions/dev_get_by_name.c */
void *dev_get_by_name(void *net, const char *name){
	struct net_device *dev = director.net_device;

	if(dev == NULL || name == NULL){
		return NULL;
	}
	if(strncmp((char *)&dev->name, name, IFNAMSIZ) == 0){
		return dev;
	}
	return NULL;
}



/* from ./stubs/functions/dev_kfree_skb_any_reason.c */
void dev_kfree_skb_any_reason(struct sk_buff *skb, int reason){
	kfree_skb_reason(skb, reason);
}


/* from ./stubs/functions/dev_kfree_skb_irq_reason.c */
void dev_kfree_skb_irq_reason(struct sk_buff *skb, int reason){
	if (unlikely(!skb)){
		return;
	}

	if (likely(refcount_read(&skb->users) == 1)) {
		refcount_set(&skb->users, 0);
	} else if (likely(!refcount_dec_and_test(&skb->users))) {
		return;
	}
	get_kfree_skb_cb(skb)->reason = reason;
	__kfree_skb(skb);
}


/* from ./stubs/functions/dev_mc_init.c */
void dev_mc_init(struct net_device *dev){
	__hw_addr_init(&dev->mc);
}


/* from ./stubs/functions/dev_uc_init.c */
void dev_uc_init(struct net_device *dev){
	__hw_addr_init(&dev->uc);
}


/* from ./stubs/functions/device_set_wakeup_capable.c */
void device_set_wakeup_capable(void *dev, bool capable){

}


/* from ./stubs/functions/device_set_wakeup_enable.c */
int device_set_wakeup_enable(struct device *dev, bool enable){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/device_wakeup_disable.c */
void device_wakeup_disable(struct device *device){
	struct wakeup_source *ws = NULL;

	if (device == NULL){
		return;
	}
	#if 0
	ws = device_wakeup_detach(dev);
	#endif
}


/* from ./stubs/functions/device_wakeup_enable.c */
int device_wakeup_enable(void *dev){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/devm_hwmon_device_register_with_groups.c */
void *devm_hwmon_device_register_with_groups(void *dev, const char *name, void *drvdata, void **groups) {
	return NULL;
}


/* from ./stubs/functions/devm_kasprintf.c */
char *devm_kasprintf(struct device *dev, int gfp, const char *fmt, ...){
	va_list ap;
	char *p = NULL;

	va_start(ap, fmt);
	p = devm_kvasprintf(dev, gfp, fmt, ap);
	va_end(ap);

	return p;
}


/* from ./stubs/functions/devm_kfree.c */
void devm_kfree(void *dev, void *p){
	if(p != NULL){
		untrack_kmem_alloc(p);
		free(p);
	}
}


/* from ./stubs/functions/devm_kmalloc.c */
void *devm_kmalloc(void *dev, size_t size, int gfp){
	void *p = NULL;

	p = calloc(1, size);
	if(p != NULL && !track_kmem_alloc(p)){
		free(p);
		return NULL;
	}
	return p;
}


/* from ./stubs/functions/devm_kmemdup.c */
void *devm_kmemdup(void *dev, const void *src, size_t len, int gfp){
	void *p = NULL;

	p = devm_kmalloc(dev, len, gfp);
	if (p != NULL){
		memcpy(p, src, len);
	}
	return p;
}


/* from ./stubs/functions/devm_kvasprintf.c */
char *devm_kvasprintf(struct device *dev, int gfp, const char *fmt, va_list ap){
	unsigned int len = 0;
	char *p = NULL;
	va_list aq;

	va_copy(aq, ap);
	len = vsnprintf(NULL, 0, fmt, aq);
	va_end(aq);

	p = devm_kmalloc(dev, len+1, gfp);
	if (p == NULL){
		return NULL;
	}
	vsnprintf(p, len+1, fmt, ap);
	return p;
}


/* from ./stubs/functions/devm_request_threaded_irq.c */
int devm_request_threaded_irq(struct device *dev, unsigned int irq, irq_handler_t handler, irq_handler_t thread_fn, unsigned long irqflags, const char *devname, void *dev_id){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	if(irq == 0){
		ret = -EINVAL;
		return ret;
	}
	ret = vfio_irq_bind(irq - 1, handler, thread_fn, dev_id);
	#endif
	return ret;
}


/* from ./stubs/functions/disable_hardirq.c */
bool disable_hardirq(unsigned int irq){
	return true;
}


/* from ./stubs/functions/disable_irq.c */
void disable_irq(unsigned int irq){

}


/* from ./stubs/functions/disable_irq_nosync.c */
void disable_irq_nosync(unsigned int irq){

}


/* from ./stubs/functions/disable_percpu_irq.c */
void disable_percpu_irq(unsigned int irq){

}


/* from ./stubs/functions/dma_set_mask.c */
int dma_set_mask(struct device *dev, u64 mask){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	if (!dev->dma_mask){
		ret = -EIO;
		return ret;
	}
	dev->dma_mask = mask;
	#endif
	return ret;
}


/* from ./stubs/functions/dmam_alloc_attrs.c */
void *dmam_alloc_attrs(void *dev, size_t size, void *dma_handle, int gfp, unsigned long attrs){
	int ret = 0;
	int map_size = 0;
	u64 iova = 0;
	void *address = NULL;
	struct exsul_pci_dma *dma = NULL;

	#ifdef EXSUL_PCI_SUPPORT
	if(size == 0 || dma_handle == NULL){
		return NULL;
	}

	map_size = page_align(size);
	address = mmap(NULL, map_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if(address == MAP_FAILED){
		return NULL;
	}

	iova = iova_alloc(map_size);
	ret = vfio_dma_map(address, size, iova, true, &dma);
	if(ret){
		munmap(address, map_size);
		return NULL;
	}

	*(dma_addr_t *)dma_handle = dma->iova;
	#endif
	return address;
}


/* from ./stubs/functions/dmi_check_system.c */
int dmi_check_system(const struct dmi_system_id *list){
	int ret = 0;
	int count = 0;
	const struct dmi_system_id *d = NULL;

	for (d = list; !dmi_is_end_of_table(d); d++){
		if (dmi_matches(d)) {
			count++;
			if (d->callback && d->callback(d)){
				break;
			}
		}
	}
	ret = count;
	return ret;
}



/* from ./stubs/functions/dmi_find_device.c */
const struct dmi_device *dmi_find_device(int type, const char *name, const struct dmi_device *from){
	struct list_head *d = NULL;
	const struct list_head *head = NULL;
	const struct dmi_device *dmi_device = NULL;

	if(from != NULL){
		head = &from->list;
	}else{
		/*
		 * for now, toggle this line 'head = &dmi_devices;', this because
		 * 'dmi_devices' is a list that CAN be retrieved during the build part of Exsul, but for now
		 * it isn't necessary to implement */
		return NULL;
	}
	for (d = head->next; d != NULL /*&dmi_devices*/; d = d->next) {
		dmi_device = list_entry(d, struct dmi_device, list);

		if (((type == DMI_DEV_TYPE_ANY) || (dmi_device->type == type)) && ((name == NULL) || (strcmp(dmi_device->name, name) == 0))){
			return dmi_device;
		}
	}

	return NULL;
}


/* from ./stubs/functions/dmi_first_match.c */
const void *dmi_first_match(const void *list){
	return NULL;
}


/* from ./stubs/functions/down_interruptible.c */
int down_interruptible(void *sem){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/dump_stack.c */
void dump_stack(void){
	unwind_backtrace();
}


/* from ./stubs/functions/enable_irq.c */
void enable_irq(unsigned int irq){

}


/* from ./stubs/functions/eth_type_trans.c */
unsigned short eth_type_trans(void *skb_ptr, void *dev){
	int ret = 0;
	struct sk_buff *skb = skb_ptr;
	struct ethhdr *eth = NULL;

	if(skb == NULL || skb->data == NULL || skb->len < sizeof(struct ethhdr)){
		return ret;
	}
	skb->dev = dev;
	eth = (struct ethhdr *)skb->data;
	skb->protocol = eth->h_proto;
	return skb->protocol;
}



/* from ./stubs/functions/ethtool_op_get_link.c */
unsigned int ethtool_op_get_link(void *dev){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/event_triggers_call.c */
int event_triggers_call(void *file, void *buffer, void *rec, void *event){
	int ret = 0;

	return ret;
}



/* from ./stubs/functions/event_triggers_post_call.c */
void event_triggers_post_call(void *file, int tt){

}


/* from ./stubs/functions/filp_close.c */
int filp_close(struct file *file, void *id){
	int ret = 0;
	struct inode *inode = NULL;

	if(file != NULL){
		inode = file->f_inode;
		ret = close(file->f_flags);
		free(inode);
		free(file);
		return ret;
	}else{
		ret = -EINVAL;
		return ret;
	}
}


/* from ./stubs/functions/filp_open.c */
struct file *filp_open(const char *filename, int flags, u16 mode){
	int ret = 0;
	int fd = 0;
	int used_fallback = 0;
	struct file *file = NULL;
	struct inode *inode = NULL;
	struct runtime_struct_layout *layout = NULL;
	struct stat st = {};

	for(int i = 0; director.runtime_generated_structs != NULL && director.runtime_generated_structs->structs[i].struct_name != NULL; i++){
		layout = &director.runtime_generated_structs->structs[i];
		if(strcmp(layout->struct_name, "file") == 0){
			if(layout->struct_size < 0x78){
				layout->struct_size = 0x78;
				used_fallback = 1;
			}
			for(int k = 0; k < layout->struct_field_num; k++){
				if(strcmp(layout->fields[k].field_name, "f_inode") == 0 && layout->fields[k].field_offset == 0){
					layout->fields[k].field_offset = 0x20;
					used_fallback = 1;
				}
				if(strcmp(layout->fields[k].field_name, "f_pos") == 0 && layout->fields[k].field_offset == 0){
					layout->fields[k].field_offset = 0x70;
					used_fallback = 1;
				}
			}
			director.struct_sizes.file = layout->struct_size;
		}
		if(strcmp(layout->struct_name, "inode") == 0){
			if(layout->struct_size < 0x58){
				layout->struct_size = 0x58;
				used_fallback = 1;
			}
			for(int k = 0; k < layout->struct_field_num; k++){
				if(strcmp(layout->fields[k].field_name, "i_size") == 0 && layout->fields[k].field_offset == 0){
					layout->fields[k].field_offset = 0x50;
					used_fallback = 1;
				}
			}
			director.struct_sizes.inode = layout->struct_size;
		}
	}
	fd = open(filename, flags, mode);
	if(fd < 0){
		printf("[!] failed to open file: %s\n", filename);
		file = (void *)-ENOENT;
		return file;
	}
	file = calloc(1, director.struct_sizes.file);
	if(file == NULL){
		close(fd);
		file = (void *)-ENOENT;
		return file;
	}
	inode = calloc(1, director.struct_sizes.inode);
	if(inode == NULL){
		close(fd);
		free(file);
		file = (void *)-ENOMEM;
		return file;
	}
	ret = fstat(fd, &st);
	if(ret < 0){
		close(fd);
		free(inode);
		free(file);
		file = (void *)-EIO;
		return file;
	}

	/* due to the fact that 'struct file' doesn't have the place for the fd, use the 'f_flags' field */
	file->f_flags = fd;
	file->f_inode = inode;
	file->f_pos = 0;
	inode->i_size = st.st_size;
	return file;
}


/* from ./stubs/functions/find_vpid.c */
void *find_vpid(int nr){
	static unsigned long pid = 0;

	return &pid;
}


/* from ./stubs/functions/finish_wait.c */
void finish_wait(struct wait_queue_head *wq_head, struct wait_queue_entry *wq_entry){
	struct __task_struct *task_struct = NULL;
	task_struct = current;

	waitqueue_lock(&wq_head->lock);
	if (wq_entry_is_linked(wq_entry) == true){
		list_del_init(&wq_entry->entry);
	}
	waitqueue_unlock(&wq_head->lock);
	if (task_struct != NULL){
		atomic_store(&task_struct->__state, TASK_RUNNING);
	}
}


/* from ./stubs/functions/firmware_request_nowarn.c */
int firmware_request_nowarn(const struct firmware **firmware, const char *name, void *device){
	int ret = 0;

	ret = request_firmware(firmware, name, device);
	return ret;
}


/* from ./stubs/functions/flush_signals.c */
void flush_signals(void *task){

}


/* from ./stubs/functions/flush_work.c */
int flush_work(struct work_struct *work){
	long ret = 0;
	struct workqueue_struct *wq = NULL;

	if(work == NULL){
		return ret;
	}
	ret = atomic_load_explicit(&work->data, memory_order_acquire);
	if(!(ret & (WORK_STRUCT_PENDING | WORK_STRUCT_RUNNING))){
		return 0;
	}
	wq = (struct workqueue_struct *)(uintptr_t)(ret & ~(long)WORK_STRUCT_FLAG_MASK);

	if(wq == NULL){
		return 0;
	}
	ret = wq_in_worker(wq);
	if(ret){
		errno = EDEADLK;
		return ret;
	}
	pthread_mutex_lock(&wq->lock);
	while(atomic_load_explicit(&work->data, memory_order_acquire)){
		pthread_cond_wait(&wq->cond, &wq->lock);
	}
	pthread_mutex_unlock(&wq->lock);
	return ret;
}


/* from ./stubs/functions/free_irq.c */
const void *free_irq(unsigned int irq, void *dev_id){
	int ret = 0;
	u64 wake_up = true;
	struct exsul_pci_irq *entry = NULL;

	#ifdef EXSUL_PCI_SUPPORT
	if(irq == 0 || irq > PCI_MAX_IRQS){
		return NULL;
	}
	entry = &director.vfio->irqs[irq - 1];
	if(entry->started){
		atomic_store(&entry->stop, true);
		write(entry->event_fd, &wake_up, sizeof(wake_up));
		pthread_join(entry->thread, NULL);
		close(entry->event_fd);
		memset(entry, 0, sizeof(*entry));
		entry->event_fd = -1;
	}
	#endif
	return NULL;
}


/* from ./stubs/functions/free_netdev.c */
void free_netdev(struct net_device *dev){
	if(dev != NULL){
		if(director.net_device == dev){
			director.net_device = NULL;
		}
		free(dev);
	}
}


/* from ./stubs/functions/free_percpu_irq.c */
void free_percpu_irq(unsigned int irq, void *dev_id){

}


/* from ./stubs/functions/futex_wait.c */
int futex_wait(atomic_int *addr, int expected){
	#ifdef __WIN64__
	if(expected == 1){
		WakeByAddressSingle(addr);
		return true;
	}
	WakeByAddressAll(addr);
	return expected;
	#else
	return (int)syscall(SYS_futex, (int *)addr, FUTEX_WAIT, expected, NULL, NULL, 0);
	#endif
}


/* from ./stubs/functions/futex_wake.c */
int futex_wake(atomic_int *addr, int flags, int nr_wake, u32 bitset){
	#ifdef __WIN64__
	if(flags == 1){
		WakeByAddressSingle(addr);
		return true;
	}
	WakeByAddressAll(addr);
	return flags;
	#else
	return (int)syscall(SYS_futex, (int *)addr, FUTEX_WAKE, flags, NULL, NULL, 0);
	#endif
}


/* from ./stubs/functions/generic_file_llseek.c */
int generic_file_llseek(struct file *file, int offset, int whence){
	int ret = 0;

	if(file == NULL){
		ret = -EINVAL;
		return ret;
	}

	if(file->f_flags <= 0){
		ret = -EIO;
		return ret;
	}
	ret = lseek(file->f_flags, offset, whence);
	return ret;
}



/* from ./stubs/functions/get_device.c */
struct device *get_device(struct device *dev){
	return dev;
}


/* from ./stubs/functions/get_netmem.c */
void get_netmem(netmem_ref netmem){

}



/* from ./stubs/functions/get_random_bytes.c */
void get_random_bytes(void *buf, size_t len){
	u32 val = 0;

	if(buf == NULL || len == 0){
		goto end;
	}

	for(u16 j = 0; j < len; j += sizeof(u32)){
		val = get_random_u32();
		memcpy(buf + j, &val, sizeof(u32));
	}
	end:
}


/* from ./stubs/functions/get_random_u32.c */
u32 get_random_u32(void){
	struct pcg32_random {
                u64 state;
                u64 inc;
        }prng_seed = {
		.state = 0,
		.inc = 0
	};

	return pcg32_random_r(&prng_seed);
}


/* from ./stubs/functions/get_random_u64.c */
u64 get_random_u64(void){
	struct pcg32_random {
                u64 state;
                u64 inc;
        }prng_seed = {
                .state = 0,
                .inc = 0
        };

        return (u64)pcg32_random_r(&prng_seed);
}


/* from ./stubs/functions/gpiod_get_optional.c */
void *gpiod_get_optional(void *dev, const char *con_id, int flags){
	int ret = 0;

	return NULL;
}


/* from ./stubs/functions/gpiod_put.c */
void gpiod_put(void *desc){
	int ret = 0;
}


/* from ./stubs/functions/gpiod_set_value_cansleep.c */
void gpiod_set_value_cansleep(void *desc, int value){
	int ret = 0;
}


/* from ./stubs/functions/gro_receive_skb.c */
int gro_receive_skb(struct sk_buff *skb){
	int ret = 0;

	consume_skb(skb);
	return ret;
}


/* from ./stubs/functions/hci_alloc_dev_priv.c */
struct hci_dev *hci_alloc_dev_priv(int sizeof_priv){
	unsigned int alloc_size = 0;
	struct hci_dev *hdev = NULL;
	struct hci_conn_hash *conn_hash = NULL;

	alloc_size = director.struct_sizes.hci_dev;
	if(alloc_size <= 0){
		return NULL;
	}
	if (sizeof_priv) {
		/* Fixme: May need ALIGN-ment? */
		alloc_size += sizeof_priv;
	}

	hdev = calloc(1, alloc_size);
	if (hdev == NULL){
		return NULL;
	}

	hdev->pkt_type  = (HCI_DM1 | HCI_DH1 | HCI_HV1);
	hdev->esco_type = (ESCO_HV1);
	hdev->link_mode = (HCI_LM_ACCEPT);
	hdev->num_iac = 0x01;		/* One IAC support is mandatory */
	hdev->io_capability = 0x03;	/* No Input No Output */
	hdev->manufacturer = 0xffff;	/* Default to internal use */
	hdev->inq_tx_power = HCI_TX_POWER_INVALID;
	hdev->adv_tx_power = HCI_TX_POWER_INVALID;
	hdev->adv_instance_cnt = 0;
	hdev->cur_adv_instance = 0x00;
	hdev->adv_instance_timeout = 0;

	hdev->advmon_allowlist_duration = 300;
	hdev->advmon_no_filter_duration = 500;
	hdev->enable_advmon_interleave_scan = 0x00; /* Default to disable */

	hdev->sniff_max_interval = 800;
	hdev->sniff_min_interval = 80;

	hdev->le_adv_channel_map = 0x07;
	hdev->le_adv_min_interval = 0x0800;
	hdev->le_adv_max_interval = 0x0800;
	hdev->le_scan_interval = DISCOV_LE_SCAN_INT_FAST;
	hdev->le_scan_window = DISCOV_LE_SCAN_WIN_FAST;
	hdev->le_scan_int_suspend = DISCOV_LE_SCAN_INT_SLOW1;
	hdev->le_scan_window_suspend = DISCOV_LE_SCAN_WIN_SLOW1;
	hdev->le_scan_int_discovery = DISCOV_LE_SCAN_INT;
	hdev->le_scan_window_discovery = DISCOV_LE_SCAN_WIN;
	hdev->le_scan_int_adv_monitor = DISCOV_LE_SCAN_INT_FAST;
	hdev->le_scan_window_adv_monitor = DISCOV_LE_SCAN_WIN_FAST;
	hdev->le_scan_int_connect = DISCOV_LE_SCAN_INT_CONN;
	hdev->le_scan_window_connect = DISCOV_LE_SCAN_WIN_CONN;
	hdev->le_conn_min_interval = 0x0018;
	hdev->le_conn_max_interval = 0x0028;
	hdev->le_conn_latency = 0x0000;
	hdev->le_supv_timeout = 0x002a;
	hdev->le_def_tx_len = 0x001b;
	hdev->le_def_tx_time = 0x0148;
	hdev->le_max_tx_len = 0x001b;
	hdev->le_max_tx_time = 0x0148;
	hdev->le_max_rx_len = 0x001b;
	hdev->le_max_rx_time = 0x0148;
	hdev->le_max_key_size = SMP_MAX_ENC_KEY_SIZE;
	hdev->le_min_key_size = SMP_MIN_ENC_KEY_SIZE;
	hdev->le_tx_def_phys = HCI_LE_SET_PHY_1M;
	hdev->le_rx_def_phys = HCI_LE_SET_PHY_1M;
	hdev->le_num_of_adv_sets = HCI_MAX_ADV_INSTANCES;
	hdev->def_multi_adv_rotation_duration = HCI_DEFAULT_ADV_DURATION;
	hdev->def_le_autoconnect_timeout = HCI_LE_CONN_TIMEOUT;
	hdev->min_le_tx_power = HCI_TX_POWER_INVALID;
	hdev->max_le_tx_power = HCI_TX_POWER_INVALID;

	hdev->rpa_timeout = HCI_DEFAULT_RPA_TIMEOUT;
	hdev->discov_interleaved_timeout = DISCOV_INTERLEAVED_TIMEOUT;
	hdev->conn_info_min_age = DEFAULT_CONN_INFO_MIN_AGE;
	hdev->conn_info_max_age = DEFAULT_CONN_INFO_MAX_AGE;
	hdev->auth_payload_timeout = DEFAULT_AUTH_PAYLOAD_TIMEOUT;
	hdev->min_enc_key_size = HCI_MIN_ENC_KEY_SIZE;

	/* default 1.28 sec page scan */
	hdev->def_page_scan_type = PAGE_SCAN_TYPE_STANDARD;
	hdev->def_page_scan_int = 0x0800;
	hdev->def_page_scan_window = 0x0012;

	mutex_init(&hdev->lock, "lock", NULL);
	mutex_init(&hdev->req_lock, "req_lock", NULL);
	mutex_init(&hdev->mgmt_pending_lock, "mgmt_pending_lock", NULL);

	conn_hash = &hdev->conn_hash;
	INIT_LIST_HEAD(&hdev->mesh_pending);
	INIT_LIST_HEAD(&hdev->mgmt_pending);
	INIT_LIST_HEAD(&hdev->reject_list);
	INIT_LIST_HEAD(&hdev->accept_list);
	INIT_LIST_HEAD(&hdev->uuids);
	INIT_LIST_HEAD(&hdev->link_keys);
	INIT_LIST_HEAD(&hdev->long_term_keys);
	INIT_LIST_HEAD(&hdev->identity_resolving_keys);
	INIT_LIST_HEAD(&hdev->remote_oob_data);
	INIT_LIST_HEAD(&hdev->le_accept_list);
	INIT_LIST_HEAD(&hdev->le_resolv_list);
	INIT_LIST_HEAD(&hdev->le_conn_params);
	INIT_LIST_HEAD(&hdev->pend_le_conns);
	INIT_LIST_HEAD(&hdev->pend_le_reports);
	INIT_LIST_HEAD(&hdev->adv_instances);
	INIT_LIST_HEAD(&hdev->blocked_keys);
	INIT_LIST_HEAD(&hdev->monitored_devices);
	INIT_LIST_HEAD(&hdev->local_codecs);

	INIT_LIST_HEAD(&conn_hash->list);
	INIT_LIST_HEAD(&hdev->list);

	INIT_WORK(&hdev->rx_work, hci_rx_work);
	INIT_WORK(&hdev->cmd_work, hci_cmd_work);
	INIT_WORK(&hdev->tx_work, hci_tx_work);
	INIT_WORK(&hdev->power_on, hci_power_on);
	INIT_WORK(&hdev->error_reset, hci_error_reset);
	hci_cmd_sync_init(hdev);
	INIT_DELAYED_WORK(&hdev->power_off, hci_power_off);

	skb_queue_head_init(&hdev->rx_q);
	skb_queue_head_init(&hdev->cmd_q);
	skb_queue_head_init(&hdev->raw_q);
	hci_devcd_setup(hdev);

	__init_waitqueue_head(&hdev->req_wait_q, "read_wait_q", NULL);
	INIT_DELAYED_WORK(&hdev->cmd_timer, hci_cmd_timeout);
	INIT_DELAYED_WORK(&hdev->ncmd_timer, hci_ncmd_timeout);
	discovery_init(hdev);
	return hdev;
}


/* from ./stubs/functions/hci_cmd_sync.c */
struct sk_buff *hci_cmd_sync(struct hci_dev *hdev, u16 opcode, u32 plen, const void *param, u32 timeout){
	struct sk_buff *skb = NULL;

	if(hdev == NULL || (!test_bit(HCI_UP, &hdev->flags) && !test_bit(HCI_INIT, &hdev->flags))){
		return ERR_PTR(-ENETDOWN);
	}

	skb = __hci_cmd_sync(hdev, opcode, plen, param, timeout);
	return skb;
}


/* from ./stubs/functions/hci_cmd_sync_cancel.c */
void hci_cmd_sync_cancel(struct hci_dev *hdev, int err){
	int ret = 0;

	if(hdev != NULL && hdev->req_status == HCI_REQ_PEND){
		hdev->req_result = err;
		hdev->req_status = HCI_REQ_CANCELED;
		cancel_delayed_work(&hdev->cmd_timer);
		wake_up_interruptible(&hdev->req_wait_q);
	}
}


/* from ./stubs/functions/hci_cmd_sync_lookup_entry.c */
struct hci_cmd_sync_work_entry *hci_cmd_sync_lookup_entry(struct hci_dev *hdev, int (*func)(struct hci_dev *hdev, void *data), void *data, void (*destroy)(struct hci_dev *hdev, void *data, int err)){
	struct hci_cmd_sync_work_entry *entry = NULL;

	entry = _hci_cmd_sync_lookup_entry(hdev, func, data, destroy);
	return entry;
}


/* from ./stubs/functions/hci_cmd_sync_queue.c */
int hci_cmd_sync_queue(struct hci_dev *hdev, int (*func)(struct hci_dev *hdev, void *data), void *data, void (*destroy)(struct hci_dev *hdev, void *data, int err)){
	int ret = 0;

	if (!test_bit(HCI_RUNNING, &hdev->flags)){
		ret = -ENETDOWN;
		return ret;
	}
	ret = hci_cmd_sync_submit(hdev, func, data, destroy);
	return ret;
}


/* from ./stubs/functions/hci_cmd_sync_queue_once.c */
int hci_cmd_sync_queue_once(struct hci_dev *hdev, int (*func)(struct hci_dev *hdev, void *data), void *data, void (*destroy)(struct hci_dev *hdev, void *data, int err)){
	int ret = 0;

	if (hci_cmd_sync_lookup_entry(hdev, func, data, destroy)){
		ret = -EEXIST;
		return ret;
	}
	ret = hci_cmd_sync_queue(hdev, func, data, destroy);
	return ret;
}


/* from ./stubs/functions/hci_cmd_sync_status.c */
int hci_cmd_sync_status(struct hci_dev *hdev, u16 opcode, u32 plen, const void *param, u32 timeout){
	int ret = 0;

	ret = __hci_cmd_sync_status(hdev, opcode, plen, param, timeout);
	return ret;
}


/* from ./stubs/functions/hci_cmd_sync_submit.c */
int hci_cmd_sync_submit(struct hci_dev *hdev, int(*func)(struct hci_dev *hdev, void *data), void *data, void (*destroy)(struct hci_dev *hdev, void *data, int err)){
	int ret = 0;
	struct hci_cmd_sync_work_entry *entry = NULL;

	if(hdev == NULL || func == NULL || hdev->req_workqueue == NULL){
		return -EINVAL;
	}
	entry = calloc(1, sizeof(struct hci_cmd_sync_work_entry));
	if (entry == NULL) {
		ret = -ENOMEM;
		goto unlock;
	}
	entry->func = func;
	entry->data = data;
	entry->destroy = destroy;
	mutex_lock(&hdev->cmd_sync_work_lock);
	list_add_tail(&entry->list, &hdev->cmd_sync_work_list);
	mutex_unlock(&hdev->cmd_sync_work_lock);
	queue_work(hdev->req_workqueue, &hdev->cmd_sync_work);
	unlock:
	return ret;
}


/* from ./stubs/functions/hci_devcd_abort.c */
int hci_devcd_abort(struct hci_dev *hdev){
	int ret = 0;
	struct sk_buff *skb = NULL;
	struct hci_devcoredump_skb_cb *skb_cb = NULL;

	if (hci_devcd_enabled(hdev) == false){
		ret = -EOPNOTSUPP;
		return ret;
	}
	skb = alloc_skb(0, GFP_ATOMIC);
	if (skb == NULL){
		ret = -ENOMEM;
		return ret;
	}
	skb_cb = (struct hci_devcoredump_skb_cb *)skb->cb;
	skb_cb->pkt_type = HCI_DEVCOREDUMP_PKT_ABORT;
	ret = hci_devcd_queue(hdev, skb);
	return ret;
}


/* from ./stubs/functions/hci_devcd_append.c */
int hci_devcd_append(struct hci_dev *hdev, struct sk_buff *skb){
	int ret = 0;
	struct hci_devcoredump_skb_cb *skb_cb = NULL;

	if (skb == NULL){
		ret = -ENOMEM;
		return ret;
	}
	if (hci_devcd_enabled(hdev) == false){
		kfree_skb(skb);
		ret = -EOPNOTSUPP;
		return ret;
	}
	skb_cb = (struct hci_devcoredump_skb_cb *)skb->cb;
	skb_cb->pkt_type = HCI_DEVCOREDUMP_PKT_SKB;
	ret = hci_devcd_queue(hdev, skb);
	return ret;
}


/* from ./stubs/functions/hci_devcd_append_pattern.c */
int hci_devcd_append_pattern(struct hci_dev *hdev, u8 pattern, u32 len){
	int ret = 0;
	struct sk_buff *skb = NULL;
	struct hci_devcoredump_skb_pattern p = {};
	struct hci_devcoredump_skb_cb *skb_cb = NULL;

	if (hci_devcd_enabled(hdev) == false){
		ret = -EOPNOTSUPP;
		return ret;
	}
	skb = alloc_skb(sizeof(p), GFP_ATOMIC);
	if (skb == NULL){
		ret = -ENOMEM;
		return ret;
	}
	p.pattern = pattern;
	p.len = len;

	skb_cb = (struct hci_devcoredump_skb_cb *)skb->cb;
	skb_cb->pkt_type = HCI_DEVCOREDUMP_PKT_PATTERN;
	skb_put_data(skb, &p, sizeof(p));
	ret = hci_devcd_queue(hdev, skb);
	return ret;
}


/* from ./stubs/functions/hci_devcd_complete.c */
int hci_devcd_complete(struct hci_dev *hdev){
	int ret = 0;
	struct sk_buff *skb = NULL;
	struct hci_devcoredump_skb_cb *skb_cb = NULL;

	if (hci_devcd_enabled(hdev) == false){
		ret = -EOPNOTSUPP;
		return ret;
	}
	skb = alloc_skb(0, GFP_ATOMIC);
	if (skb == NULL){
		ret = -ENOMEM;
		return ret;
	}
	skb_cb = (struct hci_devcoredump_skb_cb *)skb->cb;
	skb_cb->pkt_type = HCI_DEVCOREDUMP_PKT_COMPLETE;
	ret = hci_devcd_queue(hdev, skb);
	return ret;
}


/* from ./stubs/functions/hci_devcd_init.c */
int hci_devcd_init(struct hci_dev *hdev, u32 dump_size){
	int ret = 0;
	struct sk_buff *skb = NULL;
	struct hci_devcoredump_skb_cb *skb_cb = NULL;

	if (!hci_devcd_enabled(hdev)){
		ret = -EOPNOTSUPP;
		return ret;
	}
	skb = alloc_skb(sizeof(dump_size), GFP_ATOMIC);
	if (skb == NULL){
		ret = -ENOMEM;
		return ret;
	}
	skb_cb = (struct hci_devcoredump_skb_cb *)skb->cb;
	skb_cb->pkt_type = HCI_DEVCOREDUMP_PKT_INIT;
	put_unaligned_le32(dump_size, skb_put(skb, 4));
	ret = hci_devcd_queue(hdev, skb);
	return ret;
}


/* from ./stubs/functions/hci_devcd_register.c */
int hci_devcd_register(struct hci_dev *hdev, void (*coredump)(struct hci_dev *hdev), void (*dmp_hdr)(struct hci_dev *hdev, struct sk_buff *skb), void (*notify_change)(struct hci_dev *hdev, int state)){
	int ret = 0;
	struct hci_devcoredump *dump = NULL;

	if (hdev == NULL || coredump == NULL || dmp_hdr == NULL){
		ret = -EINVAL;
		return ret;
	}
	dump = hci_devcd(hdev);
	dump->coredump = coredump;
	dump->dmp_hdr = dmp_hdr;
	dump->notify_change = notify_change;
	dump->timeout = DEVCOREDUMP_TIMEOUT;
	dump->supported = true;
	return ret;
}


/* from ./stubs/functions/hci_discovery_active.c */
bool hci_discovery_active(struct hci_dev *hdev){
	struct discovery_state *discov = NULL;

	discov = &hdev->discovery;
	switch (discov->state) {
		case DISCOVERY_FINDING:
		case DISCOVERY_RESOLVING:
			return true;
		default:
			return false;
	}
	return false;
}


/* from ./stubs/functions/hci_drv_cmd_complete.c */
int hci_drv_cmd_complete(struct hci_dev *hdev, u16 cmd, u8 status, void *rp, int rp_len){
	int ret = 0;
	struct sk_buff *skb = NULL;
	struct hci_drv_ev_hdr *hdr = NULL;
	struct bt_skb_cb *bt_skb_cb = NULL;
	struct hci_drv_ev_cmd_complete *ev = NULL;

	skb = bt_skb_alloc(sizeof(*hdr) + sizeof(*ev) + rp_len, GFP_KERNEL);
	if (skb == NULL){
		ret = -ENOMEM;
		return ret;
	}
	bt_skb_cb = (struct bt_skb_cb *)(skb->cb);
	hdr = skb_put(skb, sizeof(*hdr));
	hdr->opcode = __cpu_to_le16(HCI_DRV_EV_CMD_COMPLETE);
	hdr->len = __cpu_to_le16(sizeof(*ev) + rp_len);
	ev = skb_put(skb, sizeof(*ev));
	ev->opcode = __cpu_to_le16(cmd);
	ev->status = status;
	skb_put_data(skb, rp, rp_len);
	bt_skb_cb->pkt_type = HCI_DRV_PKT;
	ret = hci_recv_frame(hdev, skb);
	return ret;
}


/* from ./stubs/functions/hci_drv_cmd_status.c */
int hci_drv_cmd_status(struct hci_dev *hdev, u16 cmd, u8 status){
	int ret = 0;
	struct sk_buff *skb = NULL;
	struct bt_skb_cb *bt_cb = NULL;
	struct hci_drv_ev_hdr *hdr = NULL;
	struct hci_drv_ev_cmd_status *ev = NULL;

	skb = bt_skb_alloc(sizeof(*hdr) + sizeof(*ev), GFP_KERNEL);
	if (skb == NULL){
		ret = -ENOMEM;
		return ret;
	}
	bt_cb = (struct bt_skb_cb *)skb->cb;
	hdr = skb_put(skb, sizeof(*hdr));
	hdr->opcode = __cpu_to_le16(HCI_DRV_EV_CMD_STATUS);
	hdr->len = __cpu_to_le16(sizeof(*ev));

	ev = skb_put(skb, sizeof(*ev));
	ev->opcode = __cpu_to_le16(cmd);
	ev->status = status;
	bt_cb->pkt_type = HCI_DRV_PKT;

	ret = hci_recv_frame(hdev, skb);
	return ret;
}



/* from ./stubs/functions/hci_drv_process_cmd.c */
int hci_drv_process_cmd(struct hci_dev *hdev, struct sk_buff *skb){
	int ret = 0;
	u16 len = 0;
	u16 ogf = 0;
	u16 ocf = 0;
	u16 opcode = 0;
	struct hci_drv *hci_drv = NULL;
	struct hci_drv_cmd_hdr *hdr = NULL;
	const struct hci_drv_handler *handler = NULL;

	hci_drv = hdev->hci_drv;
	hdr = skb_pull_data(skb, sizeof(*hdr));
	if (hdr == NULL){
		ret = -EILSEQ;
		return ret;
	}
	opcode = __le16_to_cpu(hdr->opcode);
	len = __le16_to_cpu(hdr->len);
	if (len != skb->len){
		ret = -EILSEQ;
		return ret;
	}
	ogf = hci_opcode_ogf(opcode);
	ocf = hci_opcode_ocf(opcode);

	if (!hdev->hci_drv){
		ret = hci_drv_cmd_status(hdev, opcode, HCI_DRV_STATUS_UNKNOWN_COMMAND);
		return ret;
	}

	if (ogf != HCI_DRV_OGF_DRIVER_SPECIFIC) {
		if (opcode < hci_drv->common_handler_count){
			handler = &hci_drv->common_handlers[opcode];
		}
	}else{
		if (ocf < hci_drv->specific_handler_count){
			handler = &hci_drv->specific_handlers[ocf];
		}
	}

	if (handler == NULL || handler->func == NULL){
		ret = hci_drv_cmd_status(hdev, opcode, HCI_DRV_STATUS_UNKNOWN_COMMAND);
		return ret;
	}
	if (len != handler->data_len){
		ret = hci_drv_cmd_status(hdev, opcode, HCI_DRV_STATUS_INVALID_PARAMETERS);
		return ret;
	}
	ret = handler->func(hdev, skb->data, len);
	return ret;
}


/* from ./stubs/functions/hci_free_dev.c */
void hci_free_dev(struct hci_dev *hdev){
	int ret = 0;

	if(hdev == NULL){
		return;
	}
	if(!test_bit(HCI_UNREGISTER, hdev->dev_flags)){
		hci_unregister_dev(hdev);
	}else if(hdev->workqueue != NULL || hdev->req_workqueue != NULL){
		hci_devcd_shutdown(hdev);
		skb_queue_purge(&hdev->rx_q);
		skb_queue_purge(&hdev->cmd_q);
		skb_queue_purge(&hdev->raw_q);
	}
	kfree_const(hdev->hw_info);
	hdev->hw_info = NULL;
	kfree_const(hdev->fw_info);
	hdev->fw_info = NULL;
	free(hdev);
}


/* from ./stubs/functions/hci_recv_diag.c */
int hci_recv_diag(struct hci_dev *hdev, struct sk_buff *skb){
	int ret = 0;
	struct bt_skb_cb *bt_skb_cb = NULL;

	bt_skb_cb = (struct bt_skb_cb *)skb->cb;
	/* Mark as diagnostic packet */
	bt_skb_cb->pkt_type = HCI_DIAG_PKT;
	/* Time stamp */
	__net_timestamp(skb);
	skb_queue_tail(&hdev->rx_q, skb);
	queue_work(hdev->workqueue, &hdev->rx_work);
	return ret;
}


/* from ./stubs/functions/hci_recv_frame.c */
int hci_recv_frame(struct hci_dev *hdev, struct sk_buff *skb){
	int ret = 0;
	__u8 type = 0;
	__u16 handle = 0;
	u8 dev_pkt_type = 0;
	struct bt_skb_cb *bt_cb = NULL;

	bt_cb = (struct bt_skb_cb *)skb->cb;
	if (hdev == NULL || (!test_bit(HCI_UP, &hdev->flags) && !test_bit(HCI_INIT, &hdev->flags))) {
		kfree_skb(skb);
		ret = -ENXIO;
		return ret;
	}
	/* Check if the driver agree with packet type classification */
	dev_pkt_type = hci_dev_classify_pkt_type(hdev, skb);
	if (bt_cb->pkt_type != dev_pkt_type) {
		bt_cb->pkt_type = dev_pkt_type;
	}
	switch (bt_cb->pkt_type) {
		case HCI_EVENT_PKT:
		break;
		case HCI_ACLDATA_PKT:
			/* Detect if ISO packet has been sent as ACL */
			if (hci_conn_num(hdev, CIS_LINK) || hci_conn_num(hdev, BIS_LINK) || hci_conn_num(hdev, PA_LINK)) {
				handle = __le16_to_cpu(hci_acl_hdr(skb)->handle);

				type = hci_conn_lookup_type(hdev, hci_handle(handle));
				if (type == CIS_LINK || type == BIS_LINK || type == PA_LINK){
					bt_cb->pkt_type = HCI_ISODATA_PKT;
				}
			}
		break;
		case HCI_SCODATA_PKT:
		break;
		case HCI_ISODATA_PKT:
		break;
		case HCI_DRV_PKT:
		break;
		default:
			kfree_skb(skb);
			ret = -EINVAL;
			return ret;
	}
	/* Incoming skb */
	bt_cb->incoming = 1;
	/* Time stamp */
	__net_timestamp(skb);
	skb_queue_tail(&hdev->rx_q, skb);
	queue_work(hdev->workqueue, &hdev->rx_work);
	return ret;
}


/* from ./stubs/functions/hci_register_cb.c */
int hci_register_cb(struct hci_cb *cb){
	int ret = 0;

	list_add_tail(&cb->list, &director.hci_cb_list);
	return ret;
}


/* from ./stubs/functions/hci_register_dev.c */
int hci_register_dev(struct hci_dev *hdev){
	int ret = 0;
	struct device *dev = NULL;

	if (hdev == NULL){
		ret = -EINVAL;
		return ret;
	}
	if (hdev->open == NULL || hdev->close == NULL || hdev->send == NULL){
		ret = -EINVAL;
		return ret;
	}
	if(director.hci_state_initialized == false){
		ret = hci_runtime_init(&director);
		if(ret < 0){
			return ret;
		}
	}
	dev = &hdev->dev;
	snprintf(director.hci_name, sizeof(director.hci_name), "hci0");
	hdev->name = director.hci_name;
	hdev->workqueue = alloc_workqueue("%s", WQ_HIGHPRI, hdev->name);
	if (hdev->workqueue == NULL) {
		ret = -ENOMEM;
		goto err;
	}
	hdev->req_workqueue = alloc_workqueue("%s", WQ_HIGHPRI, hdev->name);
	if (hdev->req_workqueue == NULL) {
		destroy_workqueue(hdev->workqueue);
		hdev->workqueue = NULL;
		ret = -ENOMEM;
		goto err;
	}

	set_bit(HCI_SETUP, hdev->dev_flags);
	set_bit(HCI_AUTO_OFF, hdev->dev_flags);
	set_bit(HCI_BREDR_ENABLED, hdev->dev_flags);

	pthread_mutex_lock(&director.hci_state_lock);
	director.hci_dev = hdev;
	director.hci_stopping = false;
	director.hci_setup_complete = false;
	director.hci_setup_status = -EINPROGRESS;
	pthread_mutex_unlock(&director.hci_state_lock);
	if (test_bit(HCI_QUIRK_RAW_DEVICE, hdev->quirk_flags)){
		set_bit(HCI_UNCONFIGURED, hdev->dev_flags);
	}

	if (hdev->wakeup){
		hdev->conn_flags |= HCI_CONN_FLAG_REMOTE_WAKEUP;
	}
	ret = queue_work(hdev->req_workqueue, &hdev->power_on) ? 0 : -EIO;
	err:
	if(ret < 0){
		hci_publish_state(hdev, ret);
	}
	return ret;
}


/* from ./stubs/functions/hci_set_fw_info.c */
void hci_set_fw_info(struct hci_dev *hdev, const char *fmt, ...){
	int ret = 0;
	char *info = NULL;
	va_list vargs;

	if(hdev == NULL || fmt == NULL){
		return;
	}
	va_start(vargs, fmt);
	ret = vasprintf(&info, fmt, vargs);
	va_end(vargs);
	if(ret < 0){
		return;
	}
	kfree_const(hdev->fw_info);
	hdev->fw_info = info;
}


/* from ./stubs/functions/hci_set_hw_info.c */
void hci_set_hw_info(struct hci_dev *hdev, const char *fmt, ...){
	int ret = 0;
	char *info = NULL;
	va_list vargs;

	if(hdev == NULL || fmt == NULL){
		return;
	}
	va_start(vargs, fmt);
	ret = vasprintf(&info, fmt, vargs);
	va_end(vargs);
	if(ret < 0){
		return;
	}
	kfree_const(hdev->hw_info);
	hdev->hw_info = info;
}


/* from ./stubs/functions/hci_unregister_cb.c */
int hci_unregister_cb(struct hci_cb *cb){
	int ret = 0;

	list_del(&cb->list);
	return ret;
}


/* from ./stubs/functions/hci_unregister_dev.c */
void hci_unregister_dev(struct hci_dev *hdev){
	int ret = 0;
	int (*close)(struct hci_dev *hdev) = NULL;
	int (*shutdown)(struct hci_dev *hdev) = NULL;

	if(hdev == NULL){
		return;
	}
	if(test_and_set_bit(HCI_UNREGISTER, hdev->dev_flags)){
		return;
	}
	if(director.hci_state_initialized == true){
		pthread_mutex_lock(&director.hci_state_lock);
		director.hci_stopping = true;
		director.hci_setup_complete = true;
		director.hci_setup_status = -ENODEV;
		pthread_cond_broadcast(&director.hci_state_cond);
		pthread_mutex_unlock(&director.hci_state_lock);
	}
	if(director.hci_raw_initialized == true){
		pthread_mutex_lock(&director.hci_raw_lock);
		pthread_cond_broadcast(&director.hci_raw_cond);
		pthread_mutex_unlock(&director.hci_raw_lock);
	}
	hci_cmd_sync_cancel(hdev, ENODEV);
	cancel_delayed_work_sync(&hdev->cmd_timer);
	cancel_delayed_work_sync(&hdev->ncmd_timer);
	cancel_delayed_work_sync(&hdev->power_off);
	cancel_work_sync(&hdev->power_on);
	cancel_work_sync(&hdev->error_reset);
	cancel_work_sync(&hdev->cmd_work);
	cancel_work_sync(&hdev->tx_work);
	cancel_work_sync(&hdev->rx_work);

	shutdown = hdev->shutdown;
	close = hdev->close;
	if(test_bit(HCI_RUNNING, &hdev->flags) && shutdown != NULL){
		ret = shutdown(hdev);
	}
	clear_bit(HCI_UP, &hdev->flags);
	if(test_and_clear_bit(HCI_RUNNING, &hdev->flags) && close != NULL){
		ret = close(hdev);
	}
	clear_bit(HCI_INIT, &hdev->flags);
	hci_devcd_shutdown(hdev);
	skb_queue_purge(&hdev->rx_q);
	skb_queue_purge(&hdev->cmd_q);
	skb_queue_purge(&hdev->raw_q);
	kfree_skb(hdev->sent_cmd);
	hdev->sent_cmd = NULL;
	kfree_skb(hdev->req_skb);
	hdev->req_skb = NULL;
	kfree_skb(hdev->req_rsp);
	hdev->req_rsp = NULL;

	if(hdev->req_workqueue != NULL){
		destroy_workqueue(hdev->req_workqueue);
		hdev->req_workqueue = NULL;
	}
	if(hdev->workqueue != NULL){
		destroy_workqueue(hdev->workqueue);
		hdev->workqueue = NULL;
	}
	if(director.hci_state_initialized == true){
		pthread_mutex_lock(&director.hci_state_lock);
		if(director.hci_dev == hdev){
			director.hci_dev = NULL;
		}
		pthread_cond_broadcast(&director.hci_state_cond);
		pthread_mutex_unlock(&director.hci_state_lock);
	}
}


/* from ./stubs/functions/hex2bin.c */
int hex2bin(u8 *dst, const char *src, size_t count){
	int ret = 0;
	int hi = 0;
	int lo = 0;

	while (count--) {
		hi = hex_to_bin(*src++);
		lo = hex_to_bin(*src++);

		if ((hi < 0) || (lo < 0)){
			ret = -EINVAL;
			return ret;
		}
		*dst++ = (hi << 4) | lo;
	}
	return ret;
}


/* from ./stubs/functions/hex_dump_to_buffer.c */
int hex_dump_to_buffer(const void *buf, size_t len, int rowsize, int groupsize, char *linebuf, size_t linebuflen, bool ascii){
	int ret = 0;
	const u8 *ptr = buf;
	int ngroups;
	u8 ch;
	int j, lx = 0;
	int ascii_column;

	#ifdef ENABLE_UNWIND_DEBUGGING
	#define _U                              0x01    /* upper */
	#define _L                              0x02    /* lower */
	#define _D                              0x04    /* digit */
	#define _C                              0x08    /* cntrl */
	#define _P                              0x10    /* punct */
	#define _S                              0x20    /* white space (space/lf/tab) */
	#define _X                              0x40    /* hex digit */
	#define _SP                             0x80    /* hard space (0x20) */
	#endif

	if (rowsize != 16 && rowsize != 32)
		rowsize = 16;

	if (len > rowsize)		/* limit to one line at a time */
		len = rowsize;
	if (!is_power_of_2(groupsize) || groupsize > 8)
		groupsize = 1;
	if ((len % groupsize) != 0)	/* no mixed size output */
		groupsize = 1;

	ngroups = len / groupsize;
	ascii_column = rowsize * 2 + rowsize / groupsize + 1;

	if (!linebuflen)
		goto overflow1;

	if (!len)
		goto nil;

	if (groupsize == 8) {
		const u64 *ptr8 = buf;

		for (j = 0; j < ngroups; j++) {
			ret = snprintf(linebuf + lx, linebuflen - lx,
				       "%s%16.16llx", j ? " " : "",
				       get_unaligned(ptr8 + j));
			if (ret >= linebuflen - lx)
				goto overflow1;
			lx += ret;
		}
	} else if (groupsize == 4) {
		const u32 *ptr4 = buf;

		for (j = 0; j < ngroups; j++) {
			ret = snprintf(linebuf + lx, linebuflen - lx,
				       "%s%8.8x", j ? " " : "",
				       get_unaligned(ptr4 + j));
			if (ret >= linebuflen - lx)
				goto overflow1;
			lx += ret;
		}
	} else if (groupsize == 2) {
		const u16 *ptr2 = buf;

		for (j = 0; j < ngroups; j++) {
			ret = snprintf(linebuf + lx, linebuflen - lx,
				       "%s%4.4x", j ? " " : "",
				       get_unaligned(ptr2 + j));
			if (ret >= linebuflen - lx)
				goto overflow1;
			lx += ret;
		}
	} else {
		for (j = 0; j < len; j++) {
			if (linebuflen < lx + 2)
				goto overflow2;
			ch = ptr[j];
			linebuf[lx++] = hex_asc_hi(ch);
			if (linebuflen < lx + 2)
				goto overflow2;
			linebuf[lx++] = hex_asc_lo(ch);
			if (linebuflen < lx + 2)
				goto overflow2;
			linebuf[lx++] = ' ';
		}
		if (j)
			lx--;
	}
	if (!ascii)
		goto nil;

	while (lx < ascii_column) {
		if (linebuflen < lx + 2)
			goto overflow2;
		linebuf[lx++] = ' ';
	}
	for (j = 0; j < len; j++) {
		if (linebuflen < lx + 2)
			goto overflow2;
		ch = ptr[j];
		linebuf[lx++] = (isascii(ch) && isprint(ch)) ? ch : '.';
	}
nil:
	linebuf[lx] = '\0';
	return lx;
overflow2:
	linebuf[lx++] = '\0';
overflow1:
	return ascii ? ascii_column + len : (groupsize * 2 + 1) * ngroups - 1;
}


/* from ./stubs/functions/hex_to_bin.c */
int hex_to_bin(char ch){
	int ret = 0;

	if ((ch >= '0') && (ch <= '9')){
		return ch - '0';
	}
	ch = tolower(ch);
	if ((ch >= 'a') && (ch <= 'f')){
		return ch - 'a' + 10;
	}

	ret = -EINVAL;
	return ret;
}


/* from ./stubs/functions/hweight_long.c */
unsigned long hweight_long(unsigned long w){
	return sizeof(w) == 4 ? __sw_hweight32(w) : __sw_hweight64((__u64)w);
}



/* from ./stubs/functions/ieee80211_alloc_hw_nm.c */
struct ieee80211_hw *ieee80211_alloc_hw_nm(size_t priv_data_len, struct ieee80211_ops *ieee80211_ops, const char *requested_name){
	bool emulate_chanctx = false;
	size_t hw_size = 0;
	size_t hw_alloc_size = 0;
	struct wiphy *wiphy = NULL;
	struct ieee80211_hw *hw = NULL;
	struct ieee80211_local *local = NULL;

	if(priv_data_len == 0 || ieee80211_ops == NULL){
		return NULL;
	}

	if (director.runtime_generated_structs == NULL) {
		return NULL;
	}

	/* The driver was compiled against the kernel's ieee80211_hw layout. Keep
	 * that ABI-sized object separate from our userspace-only local state. */
	hw_size = director.struct_sizes.ieee80211_hw;
	if (hw_size == 0 || hw_size > SIZE_MAX - 31){
		return NULL;
	}
	hw_alloc_size = ALIGN(hw_size, 32);
	if (priv_data_len > SIZE_MAX - hw_alloc_size){
		return NULL;
	}
	hw_alloc_size += priv_data_len;
	wiphy = wiphy_new_nm(NULL, /*&mac80211_config_ops,*/ 0, requested_name);

	if (wiphy == NULL){
		return NULL;
	}

	wiphy->flags |= WIPHY_FLAG_NETNS_OK |
			WIPHY_FLAG_4ADDR_AP |
			WIPHY_FLAG_4ADDR_STATION |
			WIPHY_FLAG_REPORTS_OBSS |
			WIPHY_FLAG_OFFCHAN_TX;

	if (emulate_chanctx || ieee80211_ops->remain_on_channel){
		wiphy->flags |= WIPHY_FLAG_HAS_REMAIN_ON_CHANNEL;
	}
	wiphy->bss_param_support = WIPHY_BSS_PARAM_CTS_PROT |
				   WIPHY_BSS_PARAM_SHORT_PREAMBLE |
				   WIPHY_BSS_PARAM_SHORT_SLOT_TIME |
				   WIPHY_BSS_PARAM_BASIC_RATES |
				   WIPHY_BSS_PARAM_AP_ISOLATE |
				   WIPHY_BSS_PARAM_HT_OPMODE |
				   WIPHY_BSS_PARAM_P2P_CTWINDOW |
				   WIPHY_BSS_PARAM_P2P_OPPPS;
	wiphy->features |= NL80211_FEATURE_SK_TX_STATUS |
			   NL80211_FEATURE_SAE |
			   NL80211_FEATURE_HT_IBSS |
			   NL80211_FEATURE_VIF_TXPOWER |
			   NL80211_FEATURE_MAC_ON_CREATE |
			   NL80211_FEATURE_USERSPACE_MPM |
			   NL80211_FEATURE_FULL_AP_CLIENT_STATE;
	wiphy_ext_feature_set(wiphy, NL80211_EXT_FEATURE_FILS_STA);
	wiphy_ext_feature_set(wiphy,
			      NL80211_EXT_FEATURE_CONTROL_PORT_OVER_NL80211);
	wiphy_ext_feature_set(wiphy,
			      NL80211_EXT_FEATURE_CONTROL_PORT_NO_PREAUTH);
	wiphy_ext_feature_set(wiphy,
			      NL80211_EXT_FEATURE_CONTROL_PORT_OVER_NL80211_TX_STATUS);
	wiphy_ext_feature_set(wiphy,
			      NL80211_EXT_FEATURE_SCAN_FREQ_KHZ);
	wiphy_ext_feature_set(wiphy,
			      NL80211_EXT_FEATURE_POWERED_ADDR_CHANGE);

	if (ieee80211_ops->hw_scan == NULL) {
		wiphy->features |= NL80211_FEATURE_LOW_PRIORITY_SCAN |
				   NL80211_FEATURE_AP_SCAN;
		/*
		 * if the driver behaves correctly using the probe request
		 * (template) from mac80211, then both of these should be
		 * supported even with hw scan - but let drivers opt in.
		 */
		wiphy_ext_feature_set(wiphy,
				      NL80211_EXT_FEATURE_SCAN_RANDOM_SN);
		wiphy_ext_feature_set(wiphy,
				      NL80211_EXT_FEATURE_SCAN_MIN_PREQ_CONTENT);
	}

	if (!ieee80211_ops->set_key) {
		wiphy->flags |= WIPHY_FLAG_IBSS_RSN;
		#ifndef NL80211_EXT_FEATURE_SPP_AMSDU_SUPPORT
		#define NL80211_EXT_FEATURE_SPP_AMSDU_SUPPORT 70
		#endif
		wiphy_ext_feature_set(wiphy, NL80211_EXT_FEATURE_SPP_AMSDU_SUPPORT);
	}

	wiphy_ext_feature_set(wiphy, NL80211_EXT_FEATURE_TXQS);
	wiphy_ext_feature_set(wiphy, NL80211_EXT_FEATURE_RRM);

	wiphy->bss_priv_size = sizeof(struct ieee80211_bss);

	director.ieee80211_local = (struct ieee80211_local *)calloc(1, sizeof(struct ieee80211_local));
	if(director.ieee80211_local == NULL){
		goto err_free;
	}
	local = director.ieee80211_local;
	local->wiphy = wiphy;
	hw = calloc(1, hw_alloc_size);
	if(hw == NULL){
		goto err_free;
	}
	local->ieee80211_hw = hw;

	if (sta_info_init(local)){
		goto err_free;
	}

	hw->wiphy = wiphy;
	hw->priv = (char *)hw + ALIGN(hw_size, 32); /* 'NETDEV_ALIGN' = 32 */

	local->ieee80211_ops = ieee80211_ops;
	local->emulate_chanctx = emulate_chanctx;

	/*
	 * We need a bit of data queued to build aggregates properly, so
	 * instruct the TCP stack to allow more than a single ms of data
	 * to be queued in the stack. The value is a bit-shift of 1
	 * second, so 7 is ~8ms of queued data. Only affects local TCP
	 * sockets.
	 * This is the default, anyhow - drivers may need to override it
	 * for local reasons (longer buffers, longer completion time, or
	 * similar).
	 */
	hw->tx_sk_pacing_shift = 7;
	/* set up some defaults */
	hw->queues = 1;
	hw->max_rates = 1;
	hw->max_report_rates = 0;
	hw->max_rx_aggregation_subframes = IEEE80211_MAX_AMPDU_BUF_HT;
	hw->max_tx_aggregation_subframes = IEEE80211_MAX_AMPDU_BUF_HT;
	hw->offchannel_tx_hw_queue = IEEE80211_INVAL_HW_QUEUE;
	hw->conf.long_frame_max_tx_count = wiphy->retry_long;
	hw->conf.short_frame_max_tx_count = wiphy->retry_short;
	hw->radiotap_mcs_details = IEEE80211_RADIOTAP_MCS_HAVE_MCS |
					 IEEE80211_RADIOTAP_MCS_HAVE_GI |
					 IEEE80211_RADIOTAP_MCS_HAVE_BW;
	hw->radiotap_vht_details = IEEE80211_RADIOTAP_VHT_KNOWN_GI |
					 IEEE80211_RADIOTAP_VHT_KNOWN_BANDWIDTH;
	hw->uapsd_queues = IEEE80211_DEFAULT_UAPSD_QUEUES;
	hw->uapsd_max_sp_len = IEEE80211_DEFAULT_MAX_SP_LEN;
	hw->max_mtu = IEEE80211_MAX_DATA_LEN;
	local->ext_capa[7] = WLAN_EXT_CAPA8_OPMODE_NOTIF;

	INIT_LIST_HEAD(&local->interfaces);
	INIT_LIST_HEAD(&local->mon_list);
	INIT_LIST_HEAD(&local->reg_requests_list);
	INIT_LIST_HEAD(&local->wiphy_work_list);

	pthread_mutex_init(&local->iflist_mtx, NULL);
	pthread_mutex_init(&local->wiphy_work_queue_mutex, NULL);
	local->airtime_flags = AIRTIME_USE_TX | AIRTIME_USE_RX;
	local->aql_threshold = IEEE80211_AQL_THRESHOLD;
	atomic_store(&local->aql_total_pending_airtime, 0);
	INIT_LIST_HEAD(&local->chanctx_list);

	for (int i = 0; i < IEEE80211_MAX_QUEUES; i++) {
		skb_queue_head_init(&local->pending[i]);
		atomic_store(&local->agg_queue_stop[i], 0);
	}

	skb_queue_head_init(&local->skb_queue);
	skb_queue_head_init(&local->skb_queue_unreliable);

	/* if everything went fine, attach 'ieee80211_ops' to the main controller! */
	director.ieee80211_ops = ieee80211_ops;

	return hw;

	err_free:
	if(director.ieee80211_local != NULL){
		free(director.ieee80211_local->ieee80211_hw);
		free(director.ieee80211_local);
		director.ieee80211_local = NULL;
	}
	wiphy_free(wiphy);
	return NULL;
}


/* from ./stubs/functions/ieee80211_beacon_cntdwn_is_complete.c */
bool ieee80211_beacon_cntdwn_is_complete(struct ieee80211_vif *ieee80211_vif, unsigned int link_id){
	int ret = 0;
	int beacon_data_len = 0;
	u8 *beacon_data = NULL;
	struct beacon_data *beacon = NULL;
	struct ieee80211_link_data *link = NULL;
	struct ieee80211_sub_if_data *sdata = NULL;

	if (!ieee80211_sdata_running(sdata)){
		return false;
	}
	if (link_id >= IEEE80211_MLD_MAX_NUM_LINKS){
		return ret;
	}
	link = rcu_dereference(sdata->link[link_id]);
	if (link == NULL){
		goto out;
	}
	if (ieee80211_vif->type == NL80211_IFTYPE_AP) {
		beacon = rcu_dereference(link->u.ap.beacon);
		if (!beacon || !beacon->tail){
			goto out;
		}
		beacon_data = beacon->tail;
		beacon_data_len = beacon->tail_len;
	}else{
		goto out;
	}
	if (!beacon->cntdwn_counter_offsets[0]){
		goto out;
	}
	if (beacon->cntdwn_counter_offsets[0] > beacon_data_len){
		goto out;
	}
	if (beacon_data[beacon->cntdwn_counter_offsets[0]] == 1){
		ret = true;
	}
	out:
	return ret;
}


/* from ./stubs/functions/ieee80211_beacon_get_tim.c */
struct sk_buff *ieee80211_beacon_get_tim(struct ieee80211_hw *hw, struct ieee80211_vif *ieee80211_vif, u16 *tim_offset, u16 *tim_length, unsigned int link_id){
	static const u8 rates[] = {0x82, 0x84, 0x8b, 0x96, 0x0c, 0x12, 0x18, 0x24};
	static const u8 ext_rates[] = {0x30, 0x48, 0x60, 0x6c};
	size_t fixed_len = offsetof(struct ieee80211_mgmt, u.beacon.variable);
	size_t ssid_len = director.ap_ssid_len;
	size_t ies_len = 2 + ssid_len + 2 + sizeof(rates) + 3 + 6 + 2 + sizeof(ext_rates);
	struct ieee80211_bss_conf *link_conf = NULL;
	struct ieee80211_mgmt *mgmt = NULL;
	struct sk_buff *skb = NULL;
	u8 *pos = NULL;
	u8 dtim_period = 1;

	if(director.peer_runtime != NULL && ieee80211_vif != NULL && ieee80211_vif == director.peer_runtime->vif && (director.peer_runtime->mesh_mode || director.peer_runtime->p2p_go)){
		return peer_beacon_get(hw, ieee80211_vif, tim_offset, tim_length);
	}
	(void)link_id;
	if(hw == NULL || ieee80211_vif == NULL || director.ap_ssid == NULL ||
	   ssid_len == 0 || ssid_len > IEEE80211_MAX_SSID_LEN ||
	   ieee80211_vif->type != NL80211_IFTYPE_AP){
		return NULL;
	}
	link_conf = &ieee80211_vif->bss_conf;
	if(link_conf->dtim_period != 0){
		dtim_period = link_conf->dtim_period;
	}
	skb = dev_alloc_skb(hw->extra_tx_headroom + fixed_len + ies_len +
			    hw->extra_beacon_tailroom);
	if(skb == NULL){
		return NULL;
	}
	skb_reserve(skb, hw->extra_tx_headroom);
	mgmt = skb_put_zero(skb, fixed_len);
	mgmt->frame_control = cpu_to_le16(IEEE80211_FTYPE_MGMT | IEEE80211_STYPE_BEACON);
	eth_broadcast_addr(mgmt->da);
	ether_addr_copy(mgmt->sa, ieee80211_vif->addr);
	ether_addr_copy(mgmt->bssid, ieee80211_vif->addr);
	mgmt->u.beacon.beacon_int = cpu_to_le16(link_conf->beacon_int != 0 ?
						 link_conf->beacon_int : 100);
	mgmt->u.beacon.capab_info = cpu_to_le16(WLAN_CAPABILITY_ESS |
						 WLAN_CAPABILITY_SHORT_PREAMBLE |
						 WLAN_CAPABILITY_SHORT_SLOT_TIME);

	pos = skb_put(skb, ies_len);
	*pos++ = WLAN_EID_SSID;
	*pos++ = ssid_len;
	memcpy(pos, director.ap_ssid, ssid_len);
	pos += ssid_len;
	*pos++ = WLAN_EID_SUPP_RATES;
	*pos++ = sizeof(rates);
	memcpy(pos, rates, sizeof(rates));
	pos += sizeof(rates);
	*pos++ = WLAN_EID_DS_PARAMS;
	*pos++ = 1;
	*pos++ = director.ap_channel != 0 ? director.ap_channel : 1;
	if(tim_offset != NULL){
		*tim_offset = pos - skb->data;
	}
	*pos++ = WLAN_EID_TIM;
	*pos++ = 4;
	*pos++ = 0;
	*pos++ = dtim_period;
	*pos++ = 0;
	*pos++ = 0;
	if(tim_length != NULL){
		*tim_length = 6;
	}
	*pos++ = WLAN_EID_EXT_SUPP_RATES;
	*pos++ = sizeof(ext_rates);
	memcpy(pos, ext_rates, sizeof(ext_rates));
	return skb;
}


/* from ./stubs/functions/ieee80211_beacon_loss.c */
void ieee80211_beacon_loss(struct ieee80211_vif *vif){
	struct ieee80211_local *local = NULL;

	local = director.ieee80211_local;
	if(vif == NULL || local == NULL || local->sdata == NULL){
		return;
	}
	wiphy_work_queue(&local->wiphy, &local->beacon_connection_loss_work);
}


/* from ./stubs/functions/ieee80211_calc_rx_airtime.c */
u32 ieee80211_calc_rx_airtime(struct ieee80211_hw *hw, struct ieee80211_rx_status *status, int len){
	int ret = 0;
	bool sp = false;
	bool cck = false;
	u32 duration = 0;
	u32 overhead = 0;
	struct wiphy *wiphy = NULL;
	struct ieee80211_rate *rate = NULL;
	struct ieee80211_local *local = NULL;
	struct ieee80211_supported_band *sband = NULL;

	local = director.ieee80211_local;
	wiphy = local->wiphy;
	if (status->encoding == RX_ENC_LEGACY) {
		rate = NULL;
		sp = status->enc_flags & RX_ENC_FLAG_SHORTPRE;
		cck = false;

		/* on 60GHz or sub-1GHz band, there are no legacy rates */
		if (status->band == NL80211_BAND_60GHZ || status->band == NL80211_BAND_S1GHZ){
			return ret;
		}
		sband = wiphy->bands[status->band];
		if (!sband || status->rate_idx >= sband->n_bitrates){
			return ret;
		}
		rate = &sband->bitrates[status->rate_idx];
		cck = rate->flags & IEEE80211_RATE_MANDATORY_B;

		ret = ieee80211_calc_legacy_rate_duration(rate->bitrate, sp, cck, len);
		return ret;
	}

	duration = ieee80211_get_rate_duration(hw, status, &overhead);
	if (duration == 0){
		return ret;
	}
	duration *= len;
	duration /= AVG_PKT_SIZE;
	duration /= 1024;
	return duration;
}


/* from ./stubs/functions/ieee80211_calc_tx_airtime.c */
u32 ieee80211_calc_tx_airtime(struct ieee80211_hw *hw, struct ieee80211_tx_info *info, int len){
	u32 duration = 0;
	u32 cur_duration = 0;
	struct ieee80211_tx_rate *rate = NULL;

	for (int i = 0; i < ARRAY_SIZE(info->status.rates); i++) {
		rate = &info->status.rates[i];

		cur_duration = ieee80211_calc_tx_airtime_rate(hw, rate, NULL, info->band, len);
		if (cur_duration == 0){
			break;
		}
		duration += cur_duration * rate->count;
	}
	return duration;
}


/* from ./stubs/functions/ieee80211_channel_to_freq_khz.c */
u32 ieee80211_channel_to_freq_khz(int chan, enum nl80211_band band){
	int ret = 0;

	/* see 802.11 17.3.8.3.2 and Annex J there are overlapping channel numbers in 5GHz and 2GHz bands */
	if (chan <= 0){
		return ret; /* not supported */
	}
	switch (band) {
	case NL80211_BAND_2GHZ:
	case NL80211_BAND_LC:
		if (chan == 14){
			return MHZ_TO_KHZ(2484);
		}else if (chan < 14){
			return MHZ_TO_KHZ(2407 + chan * 5);
		}
		break;
	case NL80211_BAND_5GHZ:
		if (chan >= 182 && chan <= 196){
			return MHZ_TO_KHZ(4000 + chan * 5);
		}else{
			return MHZ_TO_KHZ(5000 + chan * 5);
		}
		break;
	case NL80211_BAND_6GHZ:
		/* see 802.11ax D6.1 27.3.23.2 */
		if (chan == 2){
			return MHZ_TO_KHZ(5935);
		}
		if (chan <= 233){
			return MHZ_TO_KHZ(5950 + chan * 5);
		}
		break;
	case NL80211_BAND_60GHZ:
		if (chan < 7){
			return MHZ_TO_KHZ(56160 + chan * 2160);
		}
		break;
	case NL80211_BAND_S1GHZ:
		return 902000 + chan * 500;
	default:
		;
	}
	return ret; /* not supported */
}


/* from ./stubs/functions/ieee80211_connection_loss.c */
void ieee80211_connection_loss(struct ieee80211_vif *vif){
	struct ieee80211_sub_if_data *sdata = NULL;
	struct ieee80211_local *local = NULL;

	local = director.ieee80211_local;
	sdata = local->sdata;

	sdata->u.mgd.connection_loss = true;
	wiphy_work_queue(&local->wiphy, &local->beacon_connection_loss_work);
}


/* from ./stubs/functions/ieee80211_cqm_rssi_notify.c */
void ieee80211_cqm_rssi_notify(struct ieee80211_vif *vif, enum nl80211_cqm_rssi_threshold_event rssi_event, s32 rssi_level, int gfp){
	cfg80211_cqm_rssi_notify(NULL, rssi_event, rssi_level, gfp);
}


/* from ./stubs/functions/ieee80211_csa_finish.c */
void ieee80211_csa_finish(struct ieee80211_vif *vif, unsigned int link_id){
	struct ieee80211_local *local = NULL;
	struct ieee80211_link_data *iter = NULL;
	struct ieee80211_sub_if_data *sdata = NULL;
	struct ieee80211_bss_conf *link_conf = NULL;
	struct ieee80211_link_data *link_data = NULL;
	struct ieee80211_bss_conf *tx_bss_conf = NULL;

	local = director.ieee80211_local;
	sdata = local->sdata;
	if(sdata == NULL){
		goto end;
	}
	if (link_id >= IEEE80211_MLD_MAX_NUM_LINKS){
		return;
	}
	link_data = rcu_dereference(sdata->link[link_id]);
	if (!link_data) {
		return;
	}
	link_conf = link_data->conf;
	tx_bss_conf = rcu_dereference(link_conf->tx_bss_conf);
	if (tx_bss_conf == link_conf) {
		/* Trigger ieee80211_csa_finish() on the non-transmitting
		 * interfaces when channel switch is received on
		 * transmitting interface
		 */
		iter = NULL;
		for_each_sdata_link_rcu(local, iter) {
			link_conf = iter->conf;
			if (iter->sdata == sdata || rcu_access_pointer(link_conf->tx_bss_conf) != tx_bss_conf){
				continue;
			}
			wiphy_work_queue(local->wiphy, &iter->csa.finalize_work);
		}
	}

	wiphy_work_queue(local->wiphy, &link_data->csa.finalize_work);
	end:
}


/* from ./stubs/functions/ieee80211_disconnect.c */
void ieee80211_disconnect(struct ieee80211_vif *ieee80211_vif, bool reconnect){
	struct ieee80211_sub_if_data *sdata = NULL;
	struct ieee80211_local *local = NULL;

	local = director.ieee80211_local;
	sdata = local->sdata;
	if (ieee80211_vif->type != NL80211_IFTYPE_STATION){
		return;
	}

	sdata->u.mgd.driver_disconnect = true;
	sdata->u.mgd.reconnect = reconnect;
	/* invoke 'ieee80211_beacon_connection_loss_work' */
	wiphy_work_queue(local->wiphy, &local->beacon_connection_loss_work);
}


/* from ./stubs/functions/ieee80211_emulate_add_chanctx.c */
int ieee80211_emulate_add_chanctx(struct ieee80211_hw *hw, struct ieee80211_chanctx_conf *ctx){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/ieee80211_emulate_change_chanctx.c */
void ieee80211_emulate_change_chanctx(struct ieee80211_hw *hw, struct ieee80211_chanctx_conf *ctx, u32 changed){

}


/* from ./stubs/functions/ieee80211_emulate_remove_chanctx.c */
void ieee80211_emulate_remove_chanctx(struct ieee80211_hw *hw, struct ieee80211_chanctx_conf *ctx){

}


/* from ./stubs/functions/ieee80211_emulate_switch_vif_chanctx.c */
int ieee80211_emulate_switch_vif_chanctx(void *hw, void *vifs, int n_vifs, enum ieee80211_chanctx_switch_mode mode){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/ieee80211_find_sta.c */
struct ieee80211_sta *ieee80211_find_sta(struct ieee80211_vif *vif, const u8 *addr){
	struct sta_info *sta = NULL;
	struct connection_fsm *fsm = NULL;

	if (vif == NULL || addr == NULL){
		return NULL;
	}
	sta = sta_info_get_bss(NULL, (u8 *)addr);
	if (sta != NULL && sta->uploaded && sta->sta != NULL){
		return sta->sta;
	}
	fsm = connection_get();
	if (fsm != NULL && !fsm->stopping && fsm->sta != NULL && ether_addr_equal(addr, fsm->bssid)){
		return fsm->sta;
	}
	return NULL;
}


/* from ./stubs/functions/ieee80211_free_hw.c */
void ieee80211_free_hw(struct ieee80211_hw *hw){
	struct wiphy *wiphy = NULL;
	struct ieee80211_local *local = NULL;
	struct ieee80211_sub_if_data *sdata = NULL;

	local = director.ieee80211_local;
	if(local == NULL){
		goto end;
	}
	if (wifi_connection_stop(local)){
		goto end;
	}
	if(local->workqueue != NULL){
		destroy_workqueue(local->workqueue);
		local->workqueue = NULL;
	}
	wiphy = local->wiphy;
	if(wiphy == NULL){
		goto free_local;
	}

	sta_info_stop(local);
	connection_free_retired();
	peer_free_retired();
	while (!list_empty(&local->interfaces)) {
		sdata = list_first_entry(&local->interfaces, struct ieee80211_sub_if_data, list);
		list_del_rcu(&sdata->list);
		skb_queue_purge(&sdata->skb_queue);
		skb_queue_purge(&sdata->status_queue);
		kfree(sdata);
	}
	for (int i = 0; i < IEEE80211_MAX_QUEUES; i++) {
		skb_queue_purge(&local->pending[i]);
	}
	skb_queue_purge(&local->skb_queue);
	skb_queue_purge(&local->skb_queue_unreliable);
	kfree(local->int_scan_req);
	local->int_scan_req = NULL;
	kfree(local->monitor_chanreq);
	local->monitor_chanreq = NULL;
	kfree(local->dflt_chandef);
	local->dflt_chandef = NULL;
	kfree(local->ieee80211_vif);
	local->ieee80211_vif = NULL;
	kfree(local->ieee80211_ap_vif);
	local->ieee80211_ap_vif = NULL;
	kfree(local->ieee80211_mon_vif);
	local->ieee80211_mon_vif = NULL;

	for (enum nl80211_band band = 0; band < NUM_NL80211_BANDS; band++) {
		if (!(local->sband_allocated & BIT(band))){
			continue;
		}
		kfree(wiphy->bands[band]);
		wiphy->bands[band] = NULL;
	}
	wiphy_free(wiphy);
	local->wiphy = NULL;
	free_local:
	if(director.ieee80211_ops == local->ieee80211_ops){
		director.ieee80211_ops = NULL;
	}
	pthread_mutex_destroy(&local->iflist_mtx);
	pthread_mutex_destroy(&local->wiphy_work_queue_mutex);
	free(local->ieee80211_hw);
	local->ieee80211_hw = NULL;
	free(local);
	director.ieee80211_local = NULL;
	end:
}


/* from ./stubs/functions/ieee80211_free_txskb.c */
void ieee80211_free_txskb(struct ieee80211_hw *hw, struct sk_buff *skb){
	struct ieee80211_local *local = NULL;

	local = director.ieee80211_local;
	ieee80211_report_used_skb(local, skb, true, 0);
	dev_kfree_skb_any_reason(skb, SKB_DROP_REASON_NOT_SPECIFIED);
}


/* from ./stubs/functions/ieee80211_freq_khz_to_channel.c */
int ieee80211_freq_khz_to_channel(u32 freq){
	int ret = 0;

	/* TODO: just handle MHz for now */
	freq = KHZ_TO_MHZ(freq);

	/* see 802.11 17.3.8.3.2 and Annex J */
	if (freq == 2484){
		ret = 14;
		return ret;
	}else if (freq < 2484){
		ret = (freq - 2407) / 5;
		return ret;
	}else if (freq >= 4910 && freq <= 4980){
		ret = (freq - 4000) / 5;
		return ret;
	}else if (freq < 5925){
		ret = (freq - 5000) / 5;
		return ret;
	}else if (freq == 5935){
		ret = 2;
		return ret;
	}else if (freq <= 45000){ /* DMG band lower limit */
		/* see 802.11ax D6.1 27.3.22.2 */
		ret = (freq - 5950) / 5;
		return ret;
	}else if (freq >= 58320 && freq <= 70200){
		ret = (freq - 56160) / 2160;
		return ret;
	}else{
		return ret;
	}
}


/* from ./stubs/functions/ieee80211_get_channel_khz.c */
struct ieee80211_channel *ieee80211_get_channel_khz(struct wiphy *wiphy, u32 freq){
	enum nl80211_band band = 0;
	struct ieee80211_channel *chan = NULL;
	struct ieee80211_supported_band *sband = NULL;

	for (band = 0; band < NUM_NL80211_BANDS; band++) {
		sband = wiphy->bands[band];

		if (sband == NULL){
			continue;
		}
		for (int i = 0; i < sband->n_channels; i++) {
			chan = &sband->channels[i];

			if (ieee80211_channel_to_khz(chan) == freq){
				return chan;
			}
		}
	}
	return NULL;
}


/* from ./stubs/functions/ieee80211_get_hdrlen_from_skb.c */
unsigned int ieee80211_get_hdrlen_from_skb(const struct sk_buff *skb){
	int ret = 0;
	unsigned int hdrlen = 0;
	const struct ieee80211_hdr *hdr = NULL;

	hdr = (const struct ieee80211_hdr *)skb->data;

	if (unlikely(skb->len < 10)){
		return ret;
	}
	hdrlen = ieee80211_hdrlen(hdr->frame_control);
	if (unlikely(hdrlen > skb->len)){
		return ret;
	}
	return hdrlen;
}


/* from ./stubs/functions/ieee80211_get_key_rx_seq.c */
void ieee80211_get_key_rx_seq(struct ieee80211_key_conf *keyconf, int tid, struct ieee80211_key_seq *seq){
	const u8 *pn = NULL;
	struct ieee80211_key *key = NULL;

	key = container_of(keyconf, struct ieee80211_key, conf);
	switch (key->conf.cipher) {
	case WLAN_CIPHER_SUITE_TKIP:
		if (tid < 0 || tid >= IEEE80211_NUM_TIDS){
			return;
		}
		seq->tkip.iv32 = key->u.tkip.rx[tid].iv32;
		seq->tkip.iv16 = key->u.tkip.rx[tid].iv16;
		break;
	case WLAN_CIPHER_SUITE_CCMP:
	case WLAN_CIPHER_SUITE_CCMP_256:
		if (tid < -1 || tid >= IEEE80211_NUM_TIDS){
			return;
		}
		if (tid < 0){
			pn = key->u.ccmp.rx_pn[IEEE80211_NUM_TIDS];
		}else{
			pn = key->u.ccmp.rx_pn[tid];
		}
		memcpy(seq->ccmp.pn, pn, IEEE80211_CCMP_PN_LEN);
		break;
	case WLAN_CIPHER_SUITE_AES_CMAC:
	case WLAN_CIPHER_SUITE_BIP_CMAC_256:
		if(tid != 0){
			return;
		}
		pn = key->u.aes_cmac.rx_pn;
		memcpy(seq->aes_cmac.pn, pn, IEEE80211_CMAC_PN_LEN);
		break;
	case WLAN_CIPHER_SUITE_BIP_GMAC_128:
	case WLAN_CIPHER_SUITE_BIP_GMAC_256:
		if (tid != 0){
			return;
		}
		pn = key->u.aes_gmac.rx_pn;
		memcpy(seq->aes_gmac.pn, pn, IEEE80211_GMAC_PN_LEN);
		break;
	case WLAN_CIPHER_SUITE_GCMP:
	case WLAN_CIPHER_SUITE_GCMP_256:
		if (tid < -1 || tid >= IEEE80211_NUM_TIDS){
			return;
		}
		if (tid < 0){
			pn = key->u.gcmp.rx_pn[IEEE80211_NUM_TIDS];
		}else{
			pn = key->u.gcmp.rx_pn[tid];
		}
		memcpy(seq->gcmp.pn, pn, IEEE80211_GCMP_PN_LEN);
		break;
	}
}


/* from ./stubs/functions/ieee80211_gtk_rekey_add.c */
struct ieee80211_key_conf *ieee80211_gtk_rekey_add(struct ieee80211_vif *ieee80211_vif, u8 idx, u8 *key_data, u8 key_len, int link_id){
	int ret = 0;
	struct ieee80211_key *key = NULL;
	struct ieee80211_local *local = NULL;
	struct ieee80211_key *prev_key = NULL;
	struct ieee80211_sub_if_data *sdata = NULL;
	struct ieee80211_link_data *link_data = NULL;

	local = director.ieee80211_local;
	link_data = link_id < 0 ? &sdata->deflink : sdata_dereference(sdata->link[link_id], sdata);
	if (link_data == NULL){
		return ERR_PTR(-EINVAL);
	}
	if (local->wowlan == NULL){
		return ERR_PTR(-EINVAL);
	}
	if (ieee80211_vif->type != NL80211_IFTYPE_STATION){
		return ERR_PTR(-EINVAL);
	}
	if (idx >= NUM_DEFAULT_KEYS + NUM_DEFAULT_MGMT_KEYS + NUM_DEFAULT_BEACON_KEYS){
		return ERR_PTR(-EINVAL);
	}
	prev_key = wiphy_dereference(local->wiphy, link_data->gtk[idx]);
	if (prev_key == NULL) {
		if (idx < NUM_DEFAULT_KEYS) {
			for (int i = 0; i < NUM_DEFAULT_KEYS; i++) {
				if (i == idx){
					continue;
				}
				prev_key = wiphy_dereference(local->wiphy, link_data->gtk[i]);
				if (prev_key){
					break;
				}
			}
		}else{
			/* For IGTK we have 4 and 5 and for BIGTK - 6 and 7 */
			prev_key = wiphy_dereference(local->wiphy, link_data->gtk[idx ^ 1]);
		}
	}

	if(prev_key == NULL){
		return ERR_PTR(-EINVAL);
	}
	if (key_len < prev_key->conf.keylen){
		return ERR_PTR(-EINVAL);
	}
	key = ieee80211_key_alloc(prev_key->conf.cipher, idx, prev_key->conf.keylen, key_data, 0, NULL);
	if (key){
		return ERR_CAST(key);
	}
	if (sdata->u.mgd.mfp != IEEE80211_MFP_DISABLED){
		key->conf.flags |= IEEE80211_KEY_FLAG_RX_MGMT;
	}
	key->conf.link_id = link_data->link_id;
	// TODO
	//ret = ieee80211_key_link(key, link_data, NULL);
	if (ret){
		return ERR_PTR(ret);
	}
	return &key->conf;
}


/* from ./stubs/functions/ieee80211_gtk_rekey_notify.c */
void ieee80211_gtk_rekey_notify(struct ieee80211_vif *vif, const u8 *bssid, const u8 *replay_ctr, int gfp){
	cfg80211_gtk_rekey_notify(NULL, bssid, replay_ctr, gfp);
}


/* from ./stubs/functions/ieee80211_hdrlen.c */
unsigned int ieee80211_hdrlen(__le16 fc){
	unsigned int hdrlen = 24;

	if (ieee80211_is_ext(fc)) {
		hdrlen = 4;
		goto out;
	}
	if (ieee80211_is_data(fc)) {
		if (ieee80211_has_a4(fc)){
			hdrlen = 30;
		}
		if (ieee80211_is_data_qos(fc)) {
			hdrlen += IEEE80211_QOS_CTL_LEN;
			if (ieee80211_has_order(fc)){
				hdrlen += IEEE80211_HT_CTL_LEN;
			}
		}
		goto out;
	}

	if (ieee80211_is_mgmt(fc)) {
		if (ieee80211_has_order(fc)){
			hdrlen += IEEE80211_HT_CTL_LEN;
		}
		goto out;
	}

	if (ieee80211_is_ctl(fc)) {
		/*
		 * ACK and CTS are 10 bytes, all others 16. To see how
		 * to get this condition consider
		 *   subtype mask:   0b0000000011110000 (0x00F0)
		 *   ACK subtype:    0b0000000011010000 (0x00D0)
		 *   CTS subtype:    0b0000000011000000 (0x00C0)
		 *   bits that matter:         ^^^      (0x00E0)
		 *   value of those: 0b0000000011000000 (0x00C0)
		 */
		if ((fc & cpu_to_le16(0x00E0)) == cpu_to_le16(0x00C0)){
			hdrlen = 10;
		}else{
			hdrlen = 16;
		}
	}
	out:
	return hdrlen;
}


/* from ./stubs/functions/ieee80211_iter_keys_rcu.c */
void ieee80211_iter_keys_rcu(struct ieee80211_hw *hw, struct ieee80211_vif *vif, void (*iter)(struct ieee80211_hw *hw, struct ieee80211_vif *vif, struct ieee80211_sta *sta, struct ieee80211_key_conf *key, void *data), void *iter_data){
	struct ieee80211_local *local = NULL;
	struct ieee80211_sub_if_data *sdata = NULL;

	local = director.ieee80211_local;
	if (local == NULL || hw == NULL || iter == NULL){
		return;
	}

	if (vif != NULL) {
		sdata = connection_find_sdata(local, vif);
		if (sdata != NULL){
			_ieee80211_iter_keys_rcu(hw, sdata, iter, iter_data);
		}
	} else {
		list_for_each_entry_rcu(sdata, &local->interfaces, list)
			_ieee80211_iter_keys_rcu(hw, sdata, iter, iter_data);
	}
}


/* from ./stubs/functions/ieee80211_iterate_active_interfaces_atomic.c */
void ieee80211_iterate_active_interfaces_atomic(struct ieee80211_hw *hw, u32 iter_flags, void (*iterator)(void *data, u8 *mac, struct ieee80211_vif *vif), void *data){
	struct ieee80211_local *local = NULL;

	local = director.ieee80211_local;
	__iterate_interfaces(local, iter_flags | IEEE80211_IFACE_ITER_ACTIVE, iterator, data);
}


/* from ./stubs/functions/ieee80211_iterate_stations_atomic.c */
void ieee80211_iterate_stations_atomic(struct ieee80211_hw *hw, void (*iterator)(void *data, struct ieee80211_sta *sta), void *data){
	bool fsm_seen = false;
	void (*iter)(void *data, struct ieee80211_sta *sta) = iterator;
	struct sta_info *sta = NULL;
	struct connection_fsm *fsm = NULL;
	struct ieee80211_local *local = NULL;

	local = director.ieee80211_local;
	fsm = connection_get();
	if (local == NULL || iter == NULL || (uintptr_t)iter <= 4096){
		goto end;
	}
	list_for_each_entry(sta, &local->sta_list, list) {
		if (sta->sta != NULL){
			if (fsm != NULL && sta->sta == fsm->sta){
				fsm_seen = true;
			}
			iter(data, sta->sta);
		}
	}
	if (!fsm_seen && fsm != NULL && fsm->sta != NULL){
		iter(data, fsm->sta);
	}
	end:
}


/* from ./stubs/functions/ieee80211_iterate_stations_mtx.c */
void ieee80211_iterate_stations_mtx(struct ieee80211_hw *hw, void (*iterator)(void *data, struct ieee80211_sta *sta), void *data){
	ieee80211_iterate_stations_atomic(hw, iterator, data);
}


/* from ./stubs/functions/ieee80211_key_mic_failure.c */
void ieee80211_key_mic_failure(struct ieee80211_key_conf *keyconf){
	struct ieee80211_key *key = NULL;

	key = container_of(keyconf, struct ieee80211_key, conf);
	switch (key->conf.cipher) {
	case WLAN_CIPHER_SUITE_AES_CMAC:
	case WLAN_CIPHER_SUITE_BIP_CMAC_256:
		key->u.aes_cmac.icverrors++;
		break;
	case WLAN_CIPHER_SUITE_BIP_GMAC_128:
	case WLAN_CIPHER_SUITE_BIP_GMAC_256:
		key->u.aes_gmac.icverrors++;
		break;
	default:
		/* ignore the others for now, we don't keep counters now */
		break;
	}
}


/* from ./stubs/functions/ieee80211_key_replay.c */
void ieee80211_key_replay(struct ieee80211_key_conf *keyconf){
	struct ieee80211_key *key = NULL;

	key = container_of(keyconf, struct ieee80211_key, conf);
	switch (key->conf.cipher) {
	case WLAN_CIPHER_SUITE_CCMP:
	case WLAN_CIPHER_SUITE_CCMP_256:
		key->u.ccmp.replays++;
		break;
	case WLAN_CIPHER_SUITE_AES_CMAC:
	case WLAN_CIPHER_SUITE_BIP_CMAC_256:
		key->u.aes_cmac.replays++;
		break;
	case WLAN_CIPHER_SUITE_BIP_GMAC_128:
	case WLAN_CIPHER_SUITE_BIP_GMAC_256:
		key->u.aes_gmac.replays++;
		break;
	case WLAN_CIPHER_SUITE_GCMP:
	case WLAN_CIPHER_SUITE_GCMP_256:
		key->u.gcmp.replays++;
		break;
	}
}


/* from ./stubs/functions/ieee80211_mandatory_rates.c */
u32 ieee80211_mandatory_rates(struct ieee80211_supported_band *sband){
	u32 mandatory_rates = 0;
	enum ieee80211_rate_flags mandatory_flag = 0;
	struct ieee80211_rate *bitrates = NULL;

	if (!sband){
		return 1;
	}

	if (sband->band == NL80211_BAND_2GHZ){
		mandatory_flag = IEEE80211_RATE_MANDATORY_B;
	}else{
		mandatory_flag = IEEE80211_RATE_MANDATORY_A;
	}
	bitrates = sband->bitrates;
	for (int i = 0; i < sband->n_bitrates; i++){
		if (bitrates[i].flags & mandatory_flag){
			mandatory_rates |= BIT(i);
		}
	}
	return mandatory_rates;
}


/* from ./stubs/functions/ieee80211_nullfunc_get.c */
struct sk_buff *ieee80211_nullfunc_get(struct ieee80211_hw *hw, struct ieee80211_vif *ieee80211_vif, int link_id, bool qos_ok){
	bool qos = false;
	unsigned int extra_tx_headroom = 0;
	struct sk_buff *skb = NULL;
	struct sta_info *sta = NULL;
	struct ieee80211_vif_cfg *cfg = NULL;
	struct ieee80211_local *local = NULL;
	struct ieee80211_link_data *link = NULL;
	struct ieee80211_sub_if_data *sdata = NULL;
	struct ieee80211_hdr_3addr *nullfunc = NULL;
	struct ieee80211_bss_conf *link_conf = NULL;

	if (hw == NULL || ieee80211_vif == NULL){
		return NULL;
	}
	if (ieee80211_vif->type != NL80211_IFTYPE_STATION){
		return NULL;
	}

	local = director.ieee80211_local;
	if (local != NULL){
		extra_tx_headroom = hw->extra_tx_headroom;
		sdata = connection_find_sdata(local, ieee80211_vif);
		if (sdata == NULL){
			sdata = local->sdata;
		}
	}else{
		extra_tx_headroom = hw->extra_tx_headroom;
	}

	cfg = &ieee80211_vif->cfg;
	if (qos_ok && sdata != NULL) {
		sta = sta_info_get(sdata, cfg->ap_addr);
		qos = sta != NULL;
	}

	if (link_id >= 0) {
		if ((unsigned int)link_id >= ARRAY_SIZE(ieee80211_vif->link_conf)){
			return NULL;
		}
		if (sdata != NULL && (unsigned int)link_id < ARRAY_SIZE(sdata->link)){
			link = rcu_dereference(sdata->link[link_id]);
			if (link != NULL){
				link_conf = link->conf;
			}
		}
		if (link_conf == NULL){
			link_conf = rcu_dereference(ieee80211_vif->link_conf[link_id]);
		}
		if (link_conf == NULL){
			return NULL;
		}
	}

	skb = dev_alloc_skb(extra_tx_headroom + sizeof(*nullfunc) + 2);
	if (skb == NULL){
		return NULL;
	}

	skb_reserve(skb, extra_tx_headroom);

	nullfunc = skb_put_zero(skb, sizeof(*nullfunc));
	nullfunc->frame_control = cpu_to_le16(IEEE80211_FTYPE_DATA | IEEE80211_STYPE_NULLFUNC | IEEE80211_FCTL_TODS);
	if (qos) {
		__le16 qoshdr = cpu_to_le16(7);

		nullfunc->frame_control |= cpu_to_le16(IEEE80211_STYPE_QOS_NULLFUNC);
		skb->priority = 7;
		skb_set_queue_mapping(skb, IEEE80211_AC_VO);
		skb_put_data(skb, &qoshdr, sizeof(qoshdr));
	}

	if (link_conf != NULL) {
		memcpy(nullfunc->addr1, link_conf->bssid, ETH_ALEN);
		memcpy(nullfunc->addr2, link_conf->addr, ETH_ALEN);
		memcpy(nullfunc->addr3, link_conf->bssid, ETH_ALEN);
	}else{
		memcpy(nullfunc->addr1, cfg->ap_addr, ETH_ALEN);
		memcpy(nullfunc->addr2, ieee80211_vif->addr, ETH_ALEN);
		memcpy(nullfunc->addr3, cfg->ap_addr, ETH_ALEN);
	}
	return skb;
}


/* from ./stubs/functions/ieee80211_prepare_and_rx_handle.c */
bool ieee80211_prepare_and_rx_handle(struct ieee80211_rx_data *rx, struct sk_buff *skb, bool consume){
	struct sk_buff *rx_skb = NULL;

	if (rx == NULL || skb == NULL){
		return false;
	}
	rx->skb = skb;
	if (!ieee80211_accept_frame(rx)){
		return false;
	}
	if (consume == false) {
		rx->skb = skb_copy(skb, GFP_ATOMIC);
		if (rx->skb == NULL){
			return true;
		}
	}

	rx_skb = rx->skb;
	if (rx->list != NULL){
		list_add_tail(&rx_skb->list, rx->list);
	}else{
		netif_receive_skb(rx_skb);
	}
	return true;
}


/* from ./stubs/functions/ieee80211_probereq_get.c */
struct sk_buff *ieee80211_probereq_get(struct ieee80211_hw *hw, u8 *src_addr, u8 *ssid, size_t ssid_len, size_t tailroom){
	int ie_ssid_len = 0;
	u8 *pos = NULL;
	struct sk_buff *skb = NULL;
	struct ieee80211_local *local = NULL;
	struct ieee80211_hdr_3addr *hdr = NULL;

	local = director.ieee80211_local;
	ie_ssid_len = 2 + ssid_len;
	skb = dev_alloc_skb(hw->extra_tx_headroom + sizeof(*hdr) + ie_ssid_len + tailroom);
	if (skb == NULL){
		return NULL;
	}

	skb_reserve(skb, hw->extra_tx_headroom);

	hdr = skb_put_zero(skb, sizeof(*hdr));
	hdr->frame_control = cpu_to_le16(IEEE80211_FTYPE_MGMT | IEEE80211_STYPE_PROBE_REQ);
	eth_broadcast_addr(hdr->addr1);
	memcpy(hdr->addr2, src_addr, ETH_ALEN);
	eth_broadcast_addr(hdr->addr3);

	pos = skb_put(skb, ie_ssid_len);
	*pos++ = WLAN_EID_SSID;
	*pos++ = ssid_len;
	if (ssid_len){
		memcpy(pos, ssid, ssid_len);
	}
	pos += ssid_len;
	return skb;
}


/* from ./stubs/functions/ieee80211_pspoll_get.c */
struct sk_buff *ieee80211_pspoll_get(struct ieee80211_hw *hw, struct ieee80211_vif *ieee80211_vif){
	struct sk_buff *skb = NULL;
	struct ieee80211_local *local = NULL;
	struct ieee80211_vif_cfg *cfg = NULL;
	struct ieee80211_pspoll *pspoll = NULL;
	struct ieee80211_sub_if_data *sdata = NULL;

	local = director.ieee80211_local;
	sdata = local->sdata;
	if (ieee80211_vif->type != NL80211_IFTYPE_STATION){
		return NULL;
	}
	skb = dev_alloc_skb(hw->extra_tx_headroom + sizeof(*pspoll));
	if (skb == NULL){
		return NULL;
	}
	skb_reserve(skb, hw->extra_tx_headroom);
	cfg = &ieee80211_vif->cfg;
	pspoll = skb_put_zero(skb, sizeof(*pspoll));
	pspoll->frame_control = cpu_to_le16(IEEE80211_FTYPE_CTL | IEEE80211_STYPE_PSPOLL);
	pspoll->aid = cpu_to_le16(cfg->aid);

	/* aid in PS-Poll has its two MSBs each set to 1 */
	pspoll->aid |= cpu_to_le16(1 << 15 | 1 << 14);
	memcpy(pspoll->bssid, cfg->ap_addr, ETH_ALEN);
	memcpy(pspoll->ta, ieee80211_vif->addr, ETH_ALEN);
	return skb;
}


/* from ./stubs/functions/ieee80211_purge_tx_queue.c */
void ieee80211_purge_tx_queue(struct ieee80211_hw *hw, struct sk_buff_head *queue){
	struct sk_buff *skb = NULL;

	if(queue == NULL){
		return;
	}
	while((skb = skb_dequeue(queue)) != NULL){
		ieee80211_free_txskb(hw, skb);
	}
}


/* from ./stubs/functions/ieee80211_queue_work.c */
void ieee80211_queue_work(struct ieee80211_hw *hw, struct work_struct *work){
	struct ieee80211_local *local = NULL;

	local = director.ieee80211_local;
	if (!ieee80211_can_queue_work(local)){
		return;
	}
	queue_work(local->workqueue, work);
}


/* from ./stubs/functions/ieee80211_ready_on_channel.c */
void ieee80211_ready_on_channel(struct ieee80211_hw *hw){
	int ret = 0;
	struct ieee80211_local *local = NULL;

	ret = peer_ready_on_channel(hw, true);
	if(ret){
		return;
	}
	local = director.ieee80211_local;
	wiphy_work_queue(local->wiphy, &local->hw_roc_start);
}


/* from ./stubs/functions/ieee80211_register_hw.c */
int ieee80211_register_hw(struct ieee80211_hw *hw) {
	int ret = 0;
	int i = 0;
	int channels = 0;
	int max_bitrates = 0;
	bool ie_cap = false;
	bool supp_ht = false;
	bool supp_vht = false;
	bool supp_he = false;
	bool supp_eht = false;
	bool supp_s1g = false;
	bool local_cap = false;
	enum nl80211_band band;
	struct wiphy *wiphy = NULL;
	struct ieee80211_ops *ops = NULL;
	struct ieee80211_local *local = NULL;
	struct ieee80211_supported_band *sband = NULL;
	struct cfg80211_chan_def *dflt_chandef = NULL;
	struct cfg80211_scan_request *int_scan_req = NULL;
	const struct ieee80211_sband_iftype_data *iftd = NULL;

	local = director.ieee80211_local;
	if (local == NULL){
		ret = -EINVAL;
		return ret;
	}

	ops = local->ieee80211_ops;
	if (ops == NULL){
		ret = -EINVAL;
		return ret;
	}
	wiphy = local->wiphy;
	if (wiphy == NULL){
		ret = -EINVAL;
		return ret;
	}
	hw = local->ieee80211_hw;
	if (hw == NULL){
		ret = -EINVAL;
		return ret;
	}
	if (ieee80211_hw_check(hw, QUEUE_CONTROL) && (hw->offchannel_tx_hw_queue == IEEE80211_INVAL_HW_QUEUE || hw->offchannel_tx_hw_queue >= hw->queues)){
		ret = -EINVAL;
		return ret;
	}
	if ((wiphy->features & NL80211_FEATURE_TDLS_CHANNEL_SWITCH) && (!ops->tdls_channel_switch || !ops->tdls_cancel_channel_switch ||!ops->tdls_recv_channel_switch)){
		ret = -EOPNOTSUPP;
		return ret;
	}
	if (wiphy->interface_modes & BIT(NL80211_IFTYPE_NAN) && (!ops->start_nan || !ops->stop_nan)){
		ret = -EINVAL;
		return ret;
	}
	if (hw->netdev_features & ~MAC80211_SUPPORTED_FEATURES){
		ret = -EINVAL;
		return ret;
	}
	if (!hw->max_report_rates){
		hw->max_report_rates = hw->max_rates;
	}
	local->rx_chains = 1;
	for (band = 0; band < NUM_NL80211_BANDS; band++) {
		sband = wiphy->bands[band];
		if (sband == NULL){
			continue;
		}
		if (dflt_chandef == NULL){
			dflt_chandef = local->dflt_chandef;
		}
		if (dflt_chandef == NULL){
			if (director.struct_sizes.cfg80211_chan_def == 0){
				ret = -EINVAL;
				return ret;
			}
			dflt_chandef = calloc(1, director.struct_sizes.cfg80211_chan_def);
			if (dflt_chandef == NULL){
				ret = -ENOMEM;
				return ret;
			}
			local->dflt_chandef = dflt_chandef;
		}
		if (local->monitor_chanreq == NULL){
			local->monitor_chanreq = calloc(1, sizeof(*local->monitor_chanreq));
			if (local->monitor_chanreq == NULL){
				ret = -ENOMEM;
				return ret;
			}
		}
		if (dflt_chandef->chan == NULL) {
			for (i = 0; i < sband->n_channels; i++) {
				if (!(sband->channels[i].flags &
				      (IEEE80211_CHAN_DISABLED | IEEE80211_CHAN_S1G_NO_PRIMARY))){
					break;
				}
			}
			if (i == sband->n_channels){
				i = 0;
			}
			cfg80211_chandef_create(dflt_chandef, &sband->channels[i], NL80211_CHAN_NO_HT);
			local->monitor_chanreq->oper = dflt_chandef;
			if (local->emulate_chanctx) {
				ieee80211_local_set_hw_chandef(local, dflt_chandef);
			}
		}
		channels += sband->n_channels;
		if (sband->ht_cap.ht_supported && (sband->ht_cap.cap & IEEE80211_HT_CAP_DELAY_BA) && (wiphy->flags & WIPHY_FLAG_SUPPORTS_MLO)){
			ret = -EINVAL;
			return ret;
		}

		if (max_bitrates < sband->n_bitrates){
			max_bitrates = sband->n_bitrates;
		}
		supp_ht  = supp_ht  || sband->ht_cap.ht_supported;
		supp_vht = supp_vht || sband->vht_cap.vht_supported;
		supp_s1g = supp_s1g || sband->s1g_cap.s1g;
		for_each_sband_iftype_data(sband, i, iftd) {
			supp_he  = supp_he  || iftd->he_cap.has_he;
			supp_eht = supp_eht || iftd->eht_cap.has_eht;
		}
		if (hw->queues < IEEE80211_NUM_ACS && (supp_ht || supp_vht || supp_he)){
			ret = -EINVAL;
			return ret;
		}
		if (supp_eht && !supp_he){
			ret = -EINVAL;
			return ret;
		}
		if (!sband->ht_cap.ht_supported){
			continue;
		}
		local->rx_chains = max(ieee80211_mcs_to_chains(&sband->ht_cap.mcs), local->rx_chains);
		sband->ht_cap.cap |= WLAN_HT_CAP_SM_PS_DISABLED << IEEE80211_HT_CAP_SM_PS_SHIFT;
	}

	if (wiphy->interface_modes & BIT(NL80211_IFTYPE_AP) && !ieee80211_hw_check(hw, SW_CRYPTO_CONTROL)) {
		wiphy->interface_modes |= BIT(NL80211_IFTYPE_AP_VLAN);
		wiphy->software_iftypes |= BIT(NL80211_IFTYPE_AP_VLAN);
	}
	wiphy->interface_modes |= BIT(NL80211_IFTYPE_MONITOR);
	wiphy->software_iftypes |= BIT(NL80211_IFTYPE_MONITOR);

	if (director.struct_sizes.cfg80211_scan_request == 0){
		ret = -EINVAL;
		return ret;
	}
	int_scan_req = calloc(1, director.struct_sizes.cfg80211_scan_request + sizeof(struct ieee80211_channel *) * channels);
	local->int_scan_req = int_scan_req;
	if (local->int_scan_req == NULL){
		ret = -ENOMEM;
		return ret;
	}

	eth_broadcast_addr(int_scan_req->bssid);
	for (band = 0; band < NUM_NL80211_BANDS; band++) {
		if (!wiphy->bands[band]){
			continue;
		}
		int_scan_req->rates[band] = (u32)-1;
	}
	if (wiphy->interface_modes & BIT(NL80211_IFTYPE_MESH_POINT)){
		wiphy->flags |= WIPHY_FLAG_MESH_AUTH;
	}

	wiphy->flags |= WIPHY_FLAG_CONTROL_PORT_PROTOCOL;
	if (ieee80211_hw_check(hw, SIGNAL_DBM)) {
		wiphy->signal_type = CFG80211_SIGNAL_TYPE_MBM;
	} else if (ieee80211_hw_check(hw, SIGNAL_UNSPEC)) {
		wiphy->signal_type = CFG80211_SIGNAL_TYPE_UNSPEC;
		if (hw->max_signal <= 0) {
			ret = -EINVAL;
			goto fail_workqueue;
		}
	}
	if (!ops->set_key) {
		wiphy_ext_feature_set(wiphy, NL80211_EXT_FEATURE_CAN_REPLACE_PTK0);
		wiphy_ext_feature_set(wiphy, NL80211_EXT_FEATURE_EXT_KEY_ID);
	}

	if (wiphy->interface_modes & BIT(NL80211_IFTYPE_ADHOC)){
		wiphy_ext_feature_set(wiphy, NL80211_EXT_FEATURE_DEL_IBSS_STA);
	}

	local->scan_ies_len = 4 + max_bitrates + 3;
	if (supp_ht){
		local->scan_ies_len += 2 + sizeof(struct ieee80211_ht_cap);
	}
	if (supp_vht){
		local->scan_ies_len += 2 + sizeof(struct ieee80211_vht_cap);
	}
	if (supp_s1g){
		local->scan_ies_len += 2 + sizeof(struct ieee80211_s1g_cap);
	}
	if (supp_he) {
		local->scan_ies_len += 3 + sizeof(struct ieee80211_he_cap_elem) +
				       sizeof(struct ieee80211_he_mcs_nss_supp) +
				       IEEE80211_HE_PPE_THRES_MAX_LEN;
		if (supp_eht){
			local->scan_ies_len += 3 + sizeof(struct ieee80211_eht_cap_elem) +
					       sizeof(struct ieee80211_eht_mcs_nss_supp) +
					       IEEE80211_EHT_PPE_THRES_MAX_LEN;
		}
	}

	if (ops->hw_scan == NULL) {
		wiphy->max_scan_ssids = 4;
		wiphy->max_scan_ie_len = IEEE80211_MAX_DATA_LEN;
	}
	if (wiphy->max_scan_ie_len){
		wiphy->max_scan_ie_len -= local->scan_ies_len;
	}

	ret = ieee80211_init_cipher_suites(local);
	if (ret < 0){
		goto fail_workqueue;
	}
	if (!ops->remain_on_channel){
		wiphy->max_remain_on_channel_duration = 5000;
	}
	if (wiphy->flags & WIPHY_FLAG_SUPPORTS_TDLS){
		wiphy->flags |= WIPHY_FLAG_TDLS_EXTERNAL_SETUP;
	}
	if (ieee80211_hw_check(hw, CHANCTX_STA_CSA)){
		local->ext_capa[0] |= WLAN_EXT_CAPA1_EXT_CHANNEL_SWITCHING;
	}
	wiphy->max_num_csa_counters = IEEE80211_MAX_CNTDWN_COUNTERS_NUM;

	if (hw->queues > IEEE80211_MAX_QUEUES){
		hw->queues = IEEE80211_MAX_QUEUES;
	}
	local->workqueue = alloc_workqueue(wiphy_name(wiphy), WQ_UNBOUND | __WQ_ORDERED, 1);
	if (local->workqueue == NULL) {
		ret = -ENOMEM;
		goto fail_workqueue;
	}

	local->tx_headroom = max_t(unsigned int, wiphy->extra_tx_headroom, IEEE80211_TX_STATUS_HEADROOM);
	if (!hw->max_listen_interval){
		hw->max_listen_interval = 5;
	}
	hw->conf.listen_interval = hw->max_listen_interval;
	local->dynamic_ps_forced_timeout = -1;

	if (!hw->max_nan_de_entries){
		hw->max_nan_de_entries = IEEE80211_MAX_NAN_INSTANCE_ID;
	}
	if (!hw->weight_multiplier){
		hw->weight_multiplier = 1;
	}
	ieee80211_wep_init(local);
	hw->conf.flags = IEEE80211_CONF_IDLE;
	ieee80211_led_init(local);
	ret = ieee80211_txq_setup_flows(local);
	if (ret){
		goto fail_flows;
	}
	ret = ieee80211_init_rate_ctrl_alg(local, hw->rate_control_algorithm);
	if (ret < 0) {
		#ifdef ENABLE_DBG_PRINT
		printf("[!] wiphy: failed to initialize rate control algorithm\n");
		#endif
		goto fail_rate;
	}

	for (band = 0; band < NUM_NL80211_BANDS; band++) {
		local_cap = ieee80211_hw_check(hw, SUPPORTS_VHT_EXT_NSS_BW);
		sband = wiphy->bands[band];
		if (sband == NULL || !sband->vht_cap.vht_supported){
			continue;
		}
		ie_cap = !!(sband->vht_cap.vht_mcs.tx_highest & cpu_to_le16(IEEE80211_VHT_EXT_NSS_BW_CAPABLE));
		if (local_cap == ie_cap){
			continue;
		}
		sband = memdup(sband, sizeof(*sband));
		if (sband == NULL) {
			ret = -ENOMEM;
			goto fail_rate;
		}

		sband->vht_cap.vht_mcs.tx_highest ^= cpu_to_le16(IEEE80211_VHT_EXT_NSS_BW_CAPABLE);
		wiphy->bands[band] = sband;
		local->sband_allocated |= BIT(band);
	}
	ret = wiphy_register(wiphy);
	if (ret < 0){
		goto fail_wiphy_register;
	}
	debugfs_hw_add(local);
	rate_control_add_debugfs(local);
	ieee80211_check_wbrf_support(local);

	if (wiphy->interface_modes & BIT(NL80211_IFTYPE_STATION) && !ieee80211_hw_check(hw, NO_AUTO_VIF)) {
		struct vif_params params = {0};

		ret = ieee80211_if_add(local, "wlan%d", 1, NULL, NL80211_IFTYPE_STATION, &params);
		if (ret){
			#ifdef ENABLE_DBG_PRINT
			printf("[!] failed to add default virtual iface\n");
			#endif
		}
	}

	return ret;

	fail_wiphy_register:
	//wiphy_unregister(wiphy);
	rate_control_deinitialize(local);
	ieee80211_remove_interfaces(local);
	fail_rate:
	ieee80211_txq_teardown_flows(local);
	fail_flows:
	ieee80211_led_exit(local);
	destroy_workqueue(local->workqueue);
	local->workqueue = NULL;
	fail_workqueue:
	kfree(int_scan_req);
	local->int_scan_req = NULL;
	return ret;
}


/* from ./stubs/functions/ieee80211_remain_on_channel_expired.c */
void ieee80211_remain_on_channel_expired(struct ieee80211_hw *hw){
	int ret = 0;
	struct ieee80211_local *local = NULL;

	ret = peer_ready_on_channel(hw, false);
	if(ret){
		return;
	}
	local = director.ieee80211_local;
	/* invoke 'ieee80211_hw_roc_done' */
	wiphy_work_queue(local->wiphy, &local->hw_roc_done);
}


/* from ./stubs/functions/ieee80211_report_wowlan_wakeup.c */
void ieee80211_report_wowlan_wakeup(void *vif, struct cfg80211_wowlan_wakeup *wakeup, int gfp){
	cfg80211_report_wowlan_wakeup(NULL, wakeup, gfp);
}


/* from ./stubs/functions/ieee80211_restart_hw.c */
void ieee80211_restart_hw(struct ieee80211_hw *hw){
	struct ieee80211_local *local = NULL;

	local = director.ieee80211_local;
	/* use this reason, ieee80211_reconfig will unblock it */
	//ieee80211_stop_queues_by_reason(hw, IEEE80211_MAX_QUEUE_MAP, IEEE80211_QUEUE_STOP_REASON_SUSPEND, false);

	/*
	 * Stop all Rx during the reconfig. We don't want state changes
	 * or driver callbacks while this is in progress.
	 */
	local->in_reconfig = true;
	barrier();
	queue_work(&director.system_freezable_wq, &local->restart_work);
}


/* from ./stubs/functions/ieee80211_rx_8023.c */
void ieee80211_rx_8023(struct ieee80211_rx_data *rx, struct ieee80211_fast_rx *fast_rx, int orig_len){
	struct sk_buff *rx_skb = NULL;

	if (rx == NULL || rx->skb == NULL){
		goto end;
	}
	rx_skb = rx->skb;
	if (rx->list != NULL){
		list_add_tail(&rx_skb->list, rx->list);
	}else{
		netif_receive_skb(rx_skb);
	}
	end:
}


/* from ./stubs/functions/ieee80211_rx_data_set_link.c */
void ieee80211_rx_data_set_link(struct ieee80211_rx_data *rx, unsigned int link_id){
	struct ieee80211_link_data *link = NULL;
	struct ieee80211_vif *ieee80211_vif = NULL;

	if (rx == NULL || rx->sdata == NULL){
		return;
	}
	rx->link_id = link_id;
	if (link_id >= IEEE80211_MLD_MAX_NUM_LINKS){
		rx->link = NULL;
		return;
	}
	link = rx->sdata->link[link_id];
	if (link == NULL && link_id == 0){
		link = &rx->sdata->deflink;
		rx->sdata->link[0] = link;
	}
	rx->link = link;
	if (rx->link == NULL){
		return;
	}
	if (rx->link->sdata == NULL){
		rx->link->sdata = rx->sdata;
	}
	rx->link->link_id = link_id;
	ieee80211_vif = rx->sdata->vif;
	if (rx->link->conf == NULL && rx->sdata->vif != NULL){
		rx->link->conf = &ieee80211_vif->bss_conf;
	}
}


/* from ./stubs/functions/ieee80211_rx_data_set_sta.c */
bool ieee80211_rx_data_set_sta(struct ieee80211_rx_data *rx, struct sta_info *sta, int link_id){
	struct ieee80211_vif *ieee80211_vif = NULL;

	if (rx == NULL){
		return false;
	}

	rx->link_id = link_id;
	rx->sta = sta;
	if (sta != NULL) {
		if (sta->sdata.local != NULL){
			rx->local = sta->sdata.local;
		}
		if (rx->sdata == NULL){
			rx->sdata = &sta->sdata;
		}
		if (rx->sdata->vif == NULL && sta->vif != NULL){
			rx->sdata->vif = sta->vif;
		}
		rx->link_sta = NULL;
	}else{
		rx->link_sta = NULL;
	}

	if (rx->sdata == NULL){
		return false;
	}
	if (rx->local == NULL){
		rx->local = rx->sdata->local ? rx->sdata->local : director.ieee80211_local;
	}

	if (link_id >= 0) {
		ieee80211_rx_data_set_link(rx, link_id);
		return rx->link != NULL;
	}

	rx->link = &rx->sdata->deflink;
	if (rx->link->sdata == NULL){
		rx->link->sdata = rx->sdata;
	}
	rx->link->link_id = 0;
	ieee80211_vif = rx->sdata->vif;
	if (rx->link->conf == NULL && rx->sdata->vif != NULL){
		rx->link->conf = &ieee80211_vif->bss_conf;
	}
	if (rx->sdata->link[0] == NULL){
		rx->sdata->link[0] = rx->link;
	}

	return rx->link != NULL;
}


/* from ./stubs/functions/ieee80211_rx_for_interface.c */
bool ieee80211_rx_for_interface(struct ieee80211_rx_data *rx, struct sk_buff *skb, bool consume){
	int link_id = -1;
	struct sta_info *sta = NULL;
	struct ieee80211_hdr *hdr = NULL;
	struct link_sta_info *link_sta = NULL;
	struct ieee80211_rx_status *status = NULL;

	if (rx == NULL || skb == NULL || rx->sdata == NULL){
		return false;
	}

	status = IEEE80211_SKB_RXCB(skb);
	hdr = (struct ieee80211_hdr *)skb->data;

	/*
	 * Match mac80211's ordering: try the per-link station table first so
	 * MLO frames can recover the RX link, then fall back to the legacy STA
	 * table keyed by transmitter address.
	 */
	link_sta = link_sta_info_get_bss(rx->sdata, hdr->addr2);
	if (link_sta != NULL) {
		sta = link_sta->sta;
		link_id = link_sta->link_id;
	}else{
		sta = sta_info_get_bss(rx->sdata, hdr->addr2);
		if (status != NULL && status->link_valid){
			link_id = status->link_id;
		}
	}

	if (!ieee80211_rx_data_set_sta(rx, sta, link_id)){
		return false;
	}
	return ieee80211_prepare_and_rx_handle(rx, skb, consume);
}


/* from ./stubs/functions/ieee80211_rx_irqsafe.c */
void ieee80211_rx_irqsafe(struct ieee80211_hw *hw, struct sk_buff *skb){
	struct ieee80211_local *local = NULL;

	local = director.ieee80211_local;
	skb->pkt_type = IEEE80211_RX_MSG;
	skb_queue_tail(&local->skb_queue, skb);
	tasklet_schedule(&local->tasklet);
}


/* from ./stubs/functions/ieee80211_rx_list.c */
void ieee80211_rx_list(struct ieee80211_hw *hw, struct ieee80211_sta *pubsta, struct sk_buff *skb, struct list_head *list){
	struct wiphy *wiphy = NULL;
	struct ieee80211_hdr *hdr = NULL;
	struct ieee80211_rate *rate = NULL;
	struct ieee80211_local *local = NULL;
	struct ieee80211_rx_status *status = NULL;
	struct ieee80211_supported_band *sband = NULL;

	if (skb == NULL || IS_ERR(skb)){
		goto end;
	}
	if (skb->data == NULL || skb->len < IEEE80211_MIN_HDR_LEN){
		goto drop;
	}
	status = IEEE80211_SKB_RXCB(skb);
	if (!status || IS_ERR(status)){
		goto drop;
	}
	hdr = (struct ieee80211_hdr *)skb->data;
	rx_dump_skb(skb, status);

	local = director.ieee80211_local;
	if (local == NULL || local->wiphy == NULL){
		goto drop;
	}
	/* add an atomic gate for veryfing if the scan is still ongoing */
	if (atomic_load(&director.scan_in_progress) == true){
		scan_cache_observe_rx_status(local, skb);
	}
	peer_rx_observe(local, skb);
	if (connection_rx_observe(local, skb)){
		kfree_skb(skb);
		return;
	}
	if (status->band >= NUM_NL80211_BANDS){
		goto drop;
	}

	wiphy = local->wiphy;
	sband = wiphy->bands[status->band];
	if (sband == NULL){
		goto drop;
	}

	/*
	 * If we're suspending, it is possible although not too likely
	 * that we'd be receiving frames after having already partially
	 * quiesced the stack. We can't process such frames then since
	 * that might, for example, cause stations to be added or other
	 * driver callbacks be invoked.
	 */
	if (unlikely(local->quiescing || local->suspended)){
		goto drop;
	}

	/* We might be during a HW reconfig, prevent Rx for the same reason */
	if (unlikely(local->in_reconfig)){
		goto drop;
	}

	if (likely(!(status->flag & RX_FLAG_FAILED_PLCP_CRC) && !(status->flag & RX_FLAG_NO_PSDU && status->zero_length_psdu_type == IEEE80211_RADIOTAP_ZERO_LEN_PSDU_NOT_CAPTURED))) {
		/*
		 * Validate the rate, unless there was a PLCP error which may
		 * have an invalid rate or the PSDU was not capture and may be
		 * missing rate information.
		 */

		switch (status->encoding) {
		case RX_ENC_HT:
			/*
			 * rate_idx is MCS index, which can be [0-76]
			 * as documented on:
			 *
			 * https://wireless.wiki.kernel.org/en/developers/Documentation/ieee80211/802.11n
			 *
			 * Anything else would be some sort of driver or
			 * hardware error. The driver should catch hardware
			 * errors.
			 */
			if (status->rate_idx > 76){
				goto drop;
			}
			break;
		case RX_ENC_VHT:
			if (status->rate_idx > 11 || !status->nss || status->nss > 8){
				goto drop;
			}
			break;
		case RX_ENC_HE:
			if (status->rate_idx > 11 || !status->nss || status->nss > 8){
				goto drop;
			}
			break;
		case RX_ENC_EHT:
			if (status->rate_idx > 15 || !status->nss || status->nss > 8 || status->eht.gi > NL80211_RATE_INFO_EHT_GI_3_2){
				goto drop;
			}
			break;
		default:
			fallthrough;
		case RX_ENC_LEGACY:
			if (status->rate_idx >= sband->n_bitrates){
				goto drop;
			}
			rate = &sband->bitrates[status->rate_idx];
		}
	}

	if (status->link_id >= IEEE80211_LINK_UNSPECIFIED){
		goto drop;
	}
	status->rx_flags = 0;

	/*
	 * Frames with failed FCS/PLCP checksum are not returned,
	 * all other frames are returned without radiotap header
	 * if it was previously present.
	 * Also, frames with less than 16 bytes are dropped.
	 */
	if (!(status->flag & RX_FLAG_8023)){
		skb = ieee80211_rx_monitor(local, skb, rate);
	}
	if (skb) {
		if ((status->flag & RX_FLAG_8023) || ieee80211_is_data_present(hdr->frame_control)){
			ieee80211_tpt_led_trig_rx(local, skb->len);
		}
		if (status->flag & RX_FLAG_8023){
			__ieee80211_rx_handle_8023(hw, pubsta, skb, list);
		}else{
			__ieee80211_rx_handle_packet(hw, pubsta, skb, list);
		}
	}

	return;
	drop:
	kfree_skb(skb);
	end:
}


/* from ./stubs/functions/ieee80211_rx_napi.c */
void ieee80211_rx_napi(struct ieee80211_hw *hw, struct ieee80211_sta *pubsta, struct sk_buff *skb, struct napi_struct *napi){
	LIST_HEAD(list);

	/*
	 * key references and virtual interfaces are protected using RCU
	 * and this requires that we are in a read-side RCU section during
	 * receive processing
	 */
	ieee80211_rx_list(hw, pubsta, skb, &list);
	/* NAPI and non-NAPI delivery have identical userspace semantics. */
	netif_receive_skb_list(&list);
}


/* from ./stubs/functions/ieee80211_scan_completed.c */
void ieee80211_scan_completed(struct ieee80211_hw *hw, struct cfg80211_scan_info *info){
	if (director.ieee80211_local != NULL) {
		clear_bit(SCAN_HW_SCANNING, &director.ieee80211_local->scanning);
		set_bit(SCAN_COMPLETED, &director.ieee80211_local->scanning);
		if (info != NULL && info->aborted){
			set_bit(SCAN_ABORTED, &director.ieee80211_local->scanning);
		}else{
			clear_bit(SCAN_ABORTED, &director.ieee80211_local->scanning);
		}
		if (info != NULL){
			memcpy(&director.ieee80211_local->scan_info, info, sizeof(*info));
		}
	}
	scan_complete_defer();
}


/* from ./stubs/functions/ieee80211_send_bar.c */
void ieee80211_send_bar(struct ieee80211_vif *vif, u8 *ra, u16 tid, u16 ssn){
	u16 bar_control = 0;
	struct sk_buff *skb = NULL;
	struct ieee80211_bar *bar = NULL;
	struct ieee80211_local *local = NULL;

	local = director.ieee80211_local;
	skb = dev_alloc_skb(sizeof(*bar) + ieee80211_local_tx_headroom(local));
	if (skb == NULL){
		goto end;
	}
	skb_reserve(skb, ieee80211_local_tx_headroom(local));
	bar = skb_put_zero(skb, sizeof(*bar));
	bar->frame_control = cpu_to_le16(IEEE80211_FTYPE_CTL | IEEE80211_STYPE_BACK_REQ);
	memcpy(bar->ra, ra, ETH_ALEN);
	memcpy(bar->ta, vif->addr, ETH_ALEN);
	bar_control |= (u16)IEEE80211_BAR_CTRL_ACK_POLICY_NORMAL;
	bar_control |= (u16)IEEE80211_BAR_CTRL_CBMTID_COMPRESSED_BA;
	bar_control |= (u16)(tid << IEEE80211_BAR_CTRL_TID_INFO_SHIFT);
	bar->control = cpu_to_le16(bar_control);
	bar->start_seq_num = cpu_to_le16(ssn);

	IEEE80211_SKB_CB(skb)->flags |= IEEE80211_TX_INTFL_DONT_ENCRYPT | IEEE80211_TX_CTL_REQ_TX_STATUS;
	// TODO
	//ieee80211_tx_skb_tid(sdata, skb, tid, -1);
	end:
}


/* from ./stubs/functions/ieee80211_set_key_rx_seq.c */
void ieee80211_set_key_rx_seq(struct ieee80211_key_conf *keyconf, int tid, struct ieee80211_key_seq *seq){
	u8 *pn = NULL;
	struct ieee80211_key *key = NULL;

	key = container_of(keyconf, struct ieee80211_key, conf);

	switch (key->conf.cipher) {
	case WLAN_CIPHER_SUITE_TKIP:
		if (tid < 0 || tid >= IEEE80211_NUM_TIDS){
			return;
		}
		key->u.tkip.rx[tid].iv32 = seq->tkip.iv32;
		key->u.tkip.rx[tid].iv16 = seq->tkip.iv16;
		break;
	case WLAN_CIPHER_SUITE_CCMP:
	case WLAN_CIPHER_SUITE_CCMP_256:
		if (tid < -1 || tid >= IEEE80211_NUM_TIDS){
			return;
		}
		if (tid < 0){
			pn = key->u.ccmp.rx_pn[IEEE80211_NUM_TIDS];
		}else{
			pn = key->u.ccmp.rx_pn[tid];
		}
		memcpy(pn, seq->ccmp.pn, IEEE80211_CCMP_PN_LEN);
		break;
	case WLAN_CIPHER_SUITE_AES_CMAC:
	case WLAN_CIPHER_SUITE_BIP_CMAC_256:
		if (tid != 0){
			return;
		}
		pn = key->u.aes_cmac.rx_pn;
		memcpy(pn, seq->aes_cmac.pn, IEEE80211_CMAC_PN_LEN);
		break;
	case WLAN_CIPHER_SUITE_BIP_GMAC_128:
	case WLAN_CIPHER_SUITE_BIP_GMAC_256:
		if (tid != 0){
			return;
		}
		pn = key->u.aes_gmac.rx_pn;
		memcpy(pn, seq->aes_gmac.pn, IEEE80211_GMAC_PN_LEN);
		break;
	case WLAN_CIPHER_SUITE_GCMP:
	case WLAN_CIPHER_SUITE_GCMP_256:
		if (tid < -1 || tid >= IEEE80211_NUM_TIDS){
			return;
		}
		if (tid < 0){
			pn = key->u.gcmp.rx_pn[IEEE80211_NUM_TIDS];
		}else{
			pn = key->u.gcmp.rx_pn[tid];
		}
		memcpy(pn, seq->gcmp.pn, IEEE80211_GCMP_PN_LEN);
		break;
	default:
		break;
	}
}


/* from ./stubs/functions/ieee80211_sta_ps_transition.c */
int ieee80211_sta_ps_transition(struct ieee80211_sta *pubsta, bool start){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/ieee80211_sta_pspoll.c */
void ieee80211_sta_pspoll(struct ieee80211_sta *pubsta){

}


/* from ./stubs/functions/ieee80211_sta_recalc_aggregates.c */
void ieee80211_sta_recalc_aggregates(struct ieee80211_sta *sta){

}


/* from ./stubs/functions/ieee80211_stop_queues.c */
void ieee80211_stop_queues(struct ieee80211_hw *hw){
	ieee80211_stop_queues_by_reason(hw, IEEE80211_MAX_QUEUE_MAP, IEEE80211_QUEUE_STOP_REASON_DRIVER, false);
}



/* from ./stubs/functions/ieee80211_stop_tx_ba_cb_irqsafe.c */
void ieee80211_stop_tx_ba_cb_irqsafe(struct ieee80211_vif *vif, u8 *ra, u16 tid){
	struct sta_info *sta = NULL;
	struct tid_ampdu_tx *tid_tx = NULL;
	struct ieee80211_sub_if_data *sdata = NULL;
	struct ieee80211_local *local = NULL;

	local = director.ieee80211_local;
	sdata = local->sdata;

	#if 0
	tid_tx = ieee80211_lookup_tid_tx(sdata, ra, tid, &sta);
	if (tid_tx == NULL){
		goto end;
	}

	set_bit(HT_AGG_STATE_STOP_CB, &tid_tx->state);
	wiphy_work_queue(local->wiphy, &local->ampdu_mlme.work);
	#endif
	end:
}


/* from ./stubs/functions/ieee80211_tx_status_irqsafe.c */
void ieee80211_tx_status_irqsafe(struct ieee80211_hw *hw, struct sk_buff *skb){
	struct ieee80211_hdr *hdr = NULL;
	struct ieee80211_local *local = NULL;
	struct ieee80211_tx_info *info = NULL;

	local = director.ieee80211_local;
	if (skb == NULL || IS_ERR(skb)){
		goto end;
	}
	info = skb->cb;
	#ifdef ENABLE_DBG_PRINT
	if (skb->data != NULL && skb->len >= IEEE80211_MIN_HDR_LEN && info != NULL && (info->flags & IEEE80211_TX_INTFL_MLME_CONN_TX)){
		struct ieee80211_hdr *hdr = (struct ieee80211_hdr *)skb->data;
		const char *kind = ieee80211_is_auth(hdr->frame_control) ? "authentication" : ieee80211_is_assoc_req(hdr->frame_control) ? "association" : "management";

		printf("[*] %s TX status: %s\n", kind, (info->flags & IEEE80211_TX_STAT_ACK) ? "acknowledged" : "not acknowledged");
	}
	#endif
	if (local != NULL){
		ieee80211_report_used_skb(local, skb, false, 0);
	}
	dev_kfree_skb_any_reason(skb, SKB_DROP_REASON_NOT_SPECIFIED);

	end:
}


/* from ./stubs/functions/ieee80211_txq_get_depth.c */
void ieee80211_txq_get_depth(struct ieee80211_txq *txq, unsigned long *frame_cnt, unsigned long *byte_cnt){
	u32 frag_cnt = 0;
	u32 frag_bytes = 0;
	struct sk_buff *skb = NULL;
}


/* from ./stubs/functions/ieee80211_unregister_hw.c */
void ieee80211_unregister_hw(struct ieee80211_hw *hw){
	struct ieee80211_ops *ops = NULL;
	struct ieee80211_vif *vif = NULL;
	struct ieee80211_local *local = NULL;
	struct cfg80211_registered_device *rdev = NULL;
	void (*stop)(struct ieee80211_hw *hw, bool suspend) = NULL;
	void (*cancel_hw_scan)(struct ieee80211_hw *hw, struct ieee80211_vif *vif) = NULL;
	void (*remove_interface)(struct ieee80211_hw *hw, struct ieee80211_vif *vif) = NULL;

	local = director.ieee80211_local;
	if(local == NULL || hw != local->ieee80211_hw){
		goto end;
	}
	peer_runtime_stop();
	ops = local->ieee80211_ops;
	wifi_connection_stop(local);
	if(local->ieee80211_ap_vif != NULL){
		mac80211_ap_stop(local);
	}
	if(ops != NULL){
		if(atomic_exchange(&director.scan_in_progress, false)){
			cancel_hw_scan = ops->cancel_hw_scan;
			if(cancel_hw_scan != NULL && local->ieee80211_vif != NULL){
				cancel_hw_scan(hw, local->ieee80211_vif);
			}
		}
		for(int i = 0; i < 3; i++){
			if(!(director.mac80211_interfaces & BIT(i))){
				continue;
			}
			director.mac80211_interfaces &= ~BIT(i);
			vif = i == 0 ? local->ieee80211_vif : i == 1 ? local->ieee80211_ap_vif : local->ieee80211_mon_vif;
			remove_interface = ops->remove_interface;
			if(vif != NULL && remove_interface != NULL){
				remove_interface(hw, vif);
			}
		}
		if(director.mac80211_started){
			director.mac80211_started = false;
			stop = ops->stop;
			if(stop != NULL){
				stop(hw, false);
			}
		}
	}
	if(local->workqueue != NULL){
		destroy_workqueue(local->workqueue);
		local->workqueue = NULL;
	}
	rdev = director.rdev;
	if(rdev != NULL){
		cancel_work_sync(&rdev->wiphy_work);
	}
	end:
}


/* from ./stubs/functions/ieee80211_verify_alignment.c */
void ieee80211_verify_alignment(struct ieee80211_rx_data *rx){

}


/* from ./stubs/functions/ieee80211_wake_queues.c */
void ieee80211_wake_queues(struct ieee80211_hw *hw){
	ieee80211_wake_queues_by_reason(hw, IEEE80211_MAX_QUEUE_MAP, IEEE80211_QUEUE_STOP_REASON_DRIVER, false);
}


/* from ./stubs/functions/init_completion.c */
void init_completion(struct completion *x){
	atomic_store_explicit(&x->done, 0, memory_order_relaxed);
}


/* from ./stubs/functions/init_timer_key.c */
void init_timer_key(struct timer_list *timer, void (*func)(struct timer_list *), unsigned int flags, const char *name, void *key){
	timer->entry.pprev = NULL;
	timer->function = func;
	if ((flags & ~TIMER_INIT_FLAGS)){
		flags &= TIMER_INIT_FLAGS;
	}
}


/* from ./stubs/functions/init_wait_entry.c */
void init_wait_entry(struct wait_queue_entry *wq_entry, int flags){
	wq_entry->flags = flags;
	wq_entry->private = current;
	wq_entry->func = autoremove_wake_function;
	INIT_LIST_HEAD(&wq_entry->entry);
}


/* from ./stubs/functions/iounmap.c */
void iounmap(volatile void __iomem *addr){


}


/* from ./stubs/functions/irq_check_status_bit.c */
bool irq_check_status_bit(unsigned int irq, unsigned int bitmask){
	return false;
}


/* from ./stubs/functions/irq_force_affinity.c */
int irq_force_affinity(unsigned int irq, void *cpumask){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/irq_get_irqchip_state.c */
int irq_get_irqchip_state(unsigned int irq, int which, bool *state){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/irq_has_action.c */
bool irq_has_action(unsigned int irq){
	return false;
}


/* from ./stubs/functions/irq_percpu_is_enabled.c */
bool irq_percpu_is_enabled(unsigned int irq){
	return false;
}


/* from ./stubs/functions/irq_set_affinity.c */
int irq_set_affinity(unsigned int irq, void *cpumask){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/irq_set_affinity_notifier.c */
int irq_set_affinity_notifier(unsigned int irq, void *notify){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/irq_set_irqchip_state.c */
int irq_set_irqchip_state(unsigned int irq, int which, bool val){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/irq_set_vcpu_affinity.c */
int irq_set_vcpu_affinity(unsigned int irq, void *vcpu_info){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/is_acpi_device_node.c */
bool is_acpi_device_node(void *fwnode){
	return false;
}


/* from ./stubs/functions/iwe_stream_add_event.c */
char *iwe_stream_add_event(struct iw_request_info *info, char *stream, char *ends, void *iwe, int event_len){
	int lcp_len = 0;
	struct iw_event *iw_event = NULL;

	/* use this trick for 'struct iw_event' */
	struct iw_event {
		__u16            len;            /* Real length of this stuff */
		__u16            cmd;            /* Wireless IOCTL */
		union iwreq_data u;              /* IOCTL fixed payload */
	};

	iw_event = (struct iw_event *)iwe;
	lcp_len = IW_EV_LCP_LEN;
	/* Check if it's possible */
	if (likely((stream + event_len) < ends)) {
		iw_event->len = event_len;
		/* Beware of alignment issues on 64 bits */
		memcpy(stream, (char *) iw_event, IW_EV_LCP_PK_LEN);
		memcpy(stream + lcp_len, &iw_event->u, event_len - lcp_len);
		stream += event_len;
	}

	return stream;
}



/* from ./stubs/functions/iwe_stream_add_point.c */
char *iwe_stream_add_point(struct iw_request_info *info, char *stream, char *ends, void *iwe, char *extra){
	int lcp_len = 0;
	int point_len = 0;
	int event_len = 0;
	struct iw_event *iw_event = NULL;

	/* use this trick for 'struct iw_event' */
	struct iw_event {
		__u16            len;            /* Real length of this stuff */
		__u16            cmd;            /* Wireless IOCTL */
		union iwreq_data u;              /* IOCTL fixed payload */
	};

	iw_event = (struct iw_event *)iwe;
	lcp_len = IW_EV_LCP_LEN;
	point_len = IW_EV_POINT_LEN;
	event_len = IW_EV_POINT_LEN + iw_event->u.data.length;

	/* Check if it's possible */
	if (likely((stream + event_len) < ends)) {
		iw_event->len = event_len;
		memcpy(stream, (char *) iw_event, IW_EV_LCP_PK_LEN);
		memcpy(stream + lcp_len, ((char *) &iw_event->u) + IW_EV_POINT_OFF, IW_EV_POINT_PK_LEN - IW_EV_LCP_PK_LEN);
		if (iw_event->u.data.length && extra){
			memcpy(stream + point_len, extra, iw_event->u.data.length);
		}
		stream += event_len;
	}
	return stream;
}



/* from ./stubs/functions/iwe_stream_add_value.c */
char *iwe_stream_add_value(struct iw_request_info *info, char *event, char *value, char *ends, void *iwe, int event_len){
	int lcp_len = 0;
	struct iw_event *iw_event = NULL;

	/* use this trick for 'struct iw_event' */
	struct iw_event {
		__u16            len;            /* Real length of this stuff */
		__u16            cmd;            /* Wireless IOCTL */
		union iwreq_data u;              /* IOCTL fixed payload */
	};

	iw_event = (struct iw_event *)iwe;
	lcp_len = IW_EV_LCP_LEN;
	/* Don't duplicate LCP */
	event_len -= IW_EV_LCP_LEN;

	/* Check if it's possible */
	if (likely((value + event_len) < ends)) {
		/* Add new value */
		memcpy(value, &iw_event->u, event_len);
		value += event_len;
		/* Patch LCP */
		iw_event->len = value - event;
		memcpy(event, (char *) iw_event, lcp_len);
	}
	return value;
}


/* from ./stubs/functions/jiffies_to_msecs.c */
unsigned int jiffies_to_msecs(const unsigned long j){
#if HZ <= MSEC_PER_SEC && !(MSEC_PER_SEC % HZ)
	return (MSEC_PER_SEC / HZ) * j;
#elif HZ > MSEC_PER_SEC && !(HZ % MSEC_PER_SEC)
	return (j + (HZ / MSEC_PER_SEC) - 1)/(HZ / MSEC_PER_SEC);
#else
#if BITS_PER_LONG == 32
	return (HZ_TO_MSEC_MUL32 * j + (1ULL << HZ_TO_MSEC_SHR32) - 1) >> HZ_TO_MSEC_SHR32;
#else
	return DIV_ROUND_UP(j * HZ_TO_MSEC_NUM, HZ_TO_MSEC_DEN);
#endif
#endif
}


/* from ./stubs/functions/jiffies_to_usecs.c */
unsigned int jiffies_to_usecs(const unsigned long j){
	int ret = 0;

	#if !(USEC_PER_SEC % HZ)
	ret = (USEC_PER_SEC / HZ) * j;
	return ret;
	#else
	#if BITS_PER_LONG == 32
	ret = (HZ_TO_USEC_MUL32 * j) >> HZ_TO_USEC_SHR32;
	return ret;
	#else
	ret = (j * HZ_TO_USEC_NUM) / HZ_TO_USEC_DEN;
	return ret;
	#endif
	#endif
}


/* from ./stubs/functions/kern_path.c */
int kern_path(const char *name, unsigned int flags, void *path){
	int ret = 0;

	ret = -ENOENT;
	return ret;
}


/* from ./stubs/functions/kernel_read.c */
int kernel_read(struct file *file, void *buf, size_t count, loff_t *pos){
	int ret = 0;

	if(file == NULL || pos == NULL){
		ret = -EINVAL;
		return ret;
	}
	/* retrieve the 'fd' by using the fake 'f_flags' field */
	if(lseek(file->f_flags, *pos, SEEK_SET) < 0){
		ret = -EIO;
		return ret;
	}
	ret = read(file->f_flags, buf, count);
	if(ret > 0){
		*pos += ret;
	}
	return ret;
}


/* from ./stubs/functions/kernel_sigaction.c */
int kernel_sigaction(int sig, void *action){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/kernel_write.c */
int kernel_write(struct file *file, const void *buf, size_t count, u32 *pos){
	int ret = 0;

	if(file == NULL || file->f_flags <= 0){
		ret = -EINVAL;
		return ret;
	}
	/* retrieve the 'fd' by using the fake 'f_flags' field */
	lseek(file->f_flags, *pos, SEEK_SET);
	ret = write(file->f_flags, buf, count);
	return ret;
}


/* from ./stubs/functions/kfree.c */
void kfree(void *addr){
	if(addr != NULL){
		free(addr);
	}
}


/* from ./stubs/functions/kfree_const.c */
void kfree_const(const void *x){
	if(x != NULL){
		free(x);
	}
}


/* from ./stubs/functions/kfree_sensitive.c */
void kfree_sensitive(const void *p){
	if(p != NULL){
		kfree(p);
	}
}


/* from ./stubs/functions/kfree_skb_list_reason.c */
void kfree_skb_list_reason(void *list, int reason){
	struct sk_buff *skb = NULL;
	struct sk_buff *next = NULL;

	skb = (struct sk_buff *)list;
	while (skb != NULL){
		next = skb_list_next(skb);
		skb_list_next(skb) = NULL;
		skb_list_prev(skb) = NULL;
		kfree_skb_reason(skb, reason);
		skb = next;
	}
}


/* from ./stubs/functions/kfree_strarray.c */
void kfree_strarray(char **array, size_t n){
	if (array == NULL){
		return;
	}
	for (int i = 0; i < n; i++){
		kfree(array[i]);
	}
	kfree(array);
}


/* from ./stubs/functions/kill_pid.c */
int kill_pid(void *pid, int sig, int priv){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/kmalloc_reserve.c */
void *kmalloc_reserve(unsigned int *size, int flags, int node, bool *pfmemalloc){
	unsigned int capacity = 0;
	unsigned int overhead = 0;
	void *allocation = NULL;

	overhead = SKB_DATA_ALIGN(director.struct_sizes.skb_shared_info);
	if(size == NULL || *size > UINT32_MAX - (SMP_CACHE_BYTES - 1)){
		return NULL;
	}
	capacity = SKB_DATA_ALIGN(*size);
	if(capacity > UINT32_MAX - overhead){
		return NULL;
	}
	allocation = __kmalloc_cache_noprof(NULL, flags, capacity + overhead);
	if(allocation != NULL){
		*size = capacity + overhead;
		if(pfmemalloc != NULL){
			*pfmemalloc = false;
		}
	}
	return allocation;
}


/* from ./stubs/functions/kmemdup_noprof.c */
void *kmemdup_noprof(const void *src, size_t len, int gfp){
	void *p = NULL;

	p = malloc(len);
	if(p != NULL){
		memcpy(p, src, len);
	}
	return p;
}


/* from ./stubs/functions/kobject_get.c */
struct kobject *kobject_get(struct kobject *kobj){
	if (kobj) {
		kref_get(&kobj->kref);
	}
	return kobj;
}


/* from ./stubs/functions/kobject_put.c */
void kobject_put(struct kobject *kobj){
	if (kobj) {
		kref_put(&kobj->kref, kobject_release);
	}
}


/* from ./stubs/functions/kstrndup.c */
char *kstrndup(const char *s, size_t max, int gfp){
	int size = 0;
	unsigned char *buf = NULL;

	size = strnlen(s, max);
	buf = calloc(1, size + 1);
	if(buf == NULL){
		return NULL;
	}
	memcpy(buf, s, size);
	buf[size] = '\0';
	return buf;
}


/* from ./stubs/functions/kstrtobool.c */
int kstrtobool(const char *s, bool *res){
	int ret = 0;

	if (!s){
		ret = -EINVAL;
		return ret;
	}
	switch (s[0]) {
	case 'e':
	case 'E':
	case 'y':
	case 'Y':
	case 't':
	case 'T':
	case '1':
		*res = true;
		return 0;
	case 'd':
	case 'D':
	case 'n':
	case 'N':
	case 'f':
	case 'F':
	case '0':
		*res = false;
		return 0;
	case 'o':
	case 'O':
		switch (s[1]) {
		case 'n':
		case 'N':
			*res = true;
			return 0;
		case 'f':
		case 'F':
			*res = false;
			return 0;
		default:
			break;
		}
		break;
	default:
		break;
	}

	ret = -EINVAL;
	return ret;
}


/* from ./stubs/functions/kstrtobool_from_user.c */
int kstrtobool_from_user(const char __user *s, int count, bool *res){
	int ret = 0;

	ret = kstrtobool(s, res);
	return ret;
}


/* from ./stubs/functions/kstrtoint.c */
int kstrtoint(const char *s, unsigned int base, int *res){
	int ret = 0;

	*res = strtol(s, NULL, base);
	return ret;
}


/* from ./stubs/functions/kstrtou8.c */
int kstrtou8(const char *s, unsigned int base, u8 *res){
	int ret = 0;

	*res = strtoul_with_range(s, NULL, base, 256);
	return ret;
}


/* from ./stubs/functions/kstrtouint.c */
int kstrtouint(const char *s, unsigned int base, unsigned int *res){
	int ret = 0;

	*res = strtol(s, NULL, base);
	return ret;
}


/* from ./stubs/functions/kthread_complete_and_exit.c */
void kthread_complete_and_exit(void *completion, long code){
	if(tls_current != NULL){
		tls_current->exit_code = code;
	}
	pthread_exit((void *)(intptr_t)code);
}


/* from ./stubs/functions/kthread_create_on_node.c */
struct task_struct *kthread_create_on_node(int (*kthread_function)(void *data), void *data, int node, unsigned char *thread_name){
	int ret = 0;
	pthread_condattr_t current_cond_attr = {};
	struct __task_struct *current_thread = NULL;

	current_thread = (struct __task_struct *)calloc(1, sizeof(struct __task_struct));

	if (current_thread == NULL){
		return ERR_PTR(-ENOMEM);
	}
	pthread_mutex_init(&current_thread->lock, NULL);
	pthread_condattr_init(&current_cond_attr);
	pthread_condattr_setclock(&current_cond_attr, CLOCK_MONOTONIC);
	pthread_cond_init(&current_thread->cond, &current_cond_attr);
	pthread_condattr_destroy(&current_cond_attr);

	atomic_store(&current_thread->__state, TASK_RUNNING);
	atomic_store(&current_thread->started, false);
	atomic_store(&current_thread->should_stop, false);

	current_thread->threadfn = kthread_function;
	current_thread->data = data;

	if(thread_name != NULL){
		snprintf(current_thread->name, sizeof(current_thread->name), "%s", thread_name);
	}

	ret = pthread_create(&current_thread->tid, NULL, kthread_trampoline, current_thread);
	if(ret != 0){
		pthread_cond_destroy(&current_thread->cond);
		pthread_mutex_destroy(&current_thread->lock);
		memset(current_thread, 0, sizeof(struct __task_struct));
		free(current_thread);
        	return ERR_PTR(-EINVAL);
	}
	return (struct task_struct *)current_thread;
}


/* from ./stubs/functions/kthread_should_stop.c */
bool kthread_should_stop(void){
	bool ret = false;
	struct __task_struct *t = NULL;

	t = current;
	if (t == NULL){
		return ret;
	}
	ret = atomic_load(&t->should_stop);
	return ret;
}


/* from ./stubs/functions/kthread_stop.c */
int kthread_stop(struct __task_struct *kthread){
	int ret = 0;

	if (kthread == NULL){
		ret = -EINVAL;
		return ret;
	}
	atomic_store(&kthread->should_stop, true);
	wake_up_process(kthread);
	ret = pthread_join(kthread->tid, NULL);
	if(ret != 0){
		return -ret;
	}
	ret = kthread->exit_code;
	pthread_cond_destroy(&kthread->cond);
	pthread_mutex_destroy(&kthread->lock);
	free(kthread);
	return ret;
}


/* from ./stubs/functions/ktime_get.c */
int64_t ktime_get(void){
	return (int64_t)nsec_now_monotonic();
}


/* from ./stubs/functions/ktime_get_mono_fast_ns.c */
u64 ktime_get_mono_fast_ns(void){
	int ret = 0;
	struct timespec ts = {};

	ret = clock_gettime(CLOCK_MONOTONIC, &ts);
	if(ret != 0){
		return ret;
	}
	ret = (u64)ts.tv_sec * 1000000000ULL + (u64)ts.tv_nsec;
	return ret;
}


/* from ./stubs/functions/ktime_get_with_offset.c */
ktime_t ktime_get_with_offset(enum tk_offsets offs){
	return (ktime_t)nsec_now_monotonic();
}


/* from ./stubs/functions/kvfree.c */
void kvfree(const void *addr){
	kfree(addr);
}


/* from ./stubs/functions/kvfree_call_rcu.c */
void kvfree_call_rcu(struct rcu_head *head, void *ptr){
	if(ptr != NULL){
		free(ptr);
	}
}



/* from ./stubs/functions/kvmemdup.c */
void *kvmemdup(const void *src, size_t len, int gfp){
	void *p = NULL;

	p = calloc(1, len);
	if (p != NULL){
		memcpy(p, src, len);
	}
	return p;
}


/* from ./stubs/functions/l2cap_unregister_user.c */
void l2cap_unregister_user(struct l2cap_conn *conn, struct l2cap_user *user){

	if (list_empty(&user->list)){
		goto out_unlock;
	}
	list_del_init(&user->list);
	user->remove(conn, user);
	out_unlock:
}


/* from ./stubs/functions/link_sta_info_get_bss.c */
struct link_sta_info *link_sta_info_get_bss(struct ieee80211_sub_if_data *sdata, const u8 *addr){
	static const struct rhashtable_params link_sta_rht_params = {
		.nelem_hint = 3,
		.automatic_shrinking = true,
		.head_offset = offsetof(struct link_sta_info, link_hash_node),
		.key_offset = offsetof(struct link_sta_info, addr),
		.key_len = ETH_ALEN,
		.max_size = CONFIG_MAC80211_STA_HASH_MAX_SIZE,
	};
	struct ieee80211_local *local = director.ieee80211_local;
	struct rhlist_head *head = NULL;
	struct rhlist_head *tmp = NULL;
	struct link_sta_info *link_sta = NULL;
	struct link_sta_info *fallback = NULL;

	if (local == NULL || addr == NULL){
		return NULL;
	}

	head = rhltable_lookup(&local->link_sta_hash, (void *)addr, link_sta_rht_params);
	for (tmp = head; tmp != NULL; tmp = tmp->next) {
		link_sta = (struct link_sta_info *)((char *)tmp - offsetof(struct link_sta_info, link_hash_node));
		if (fallback == NULL){
			fallback = link_sta;
		}
		if (sdata == NULL){
			return link_sta;
		}
		if (link_sta->sta == NULL){
			continue;
		}
		if (&link_sta->sta->sdata == sdata || (link_sta->sta->sdata.bss != NULL && link_sta->sta->sdata.bss == sdata->bss)){
			return link_sta;
		}
	}
	return fallback;
}


/* from ./stubs/functions/mangle_path.c */
char *mangle_path(char *s, const char *p, const char *esc){
	while (s <= p) {
		char c = *p++;
		if (!c) {
			return s;
		} else if (!strchr(esc, c)) {
			*s++ = c;
		} else if (s + 4 > p) {
			break;
		} else {
			*s++ = '\\';
			*s++ = '0' + ((c & 0300) >> 6);
			*s++ = '0' + ((c & 070) >> 3);
			*s++ = '0' + (c & 07);
		}
	}
	return NULL;
}


/* from ./stubs/functions/match_string.c */
int match_string(const char * const *array, size_t n, const char *string){
	int ret = 0;
	int index = 0;
	const char *item = NULL;

	for (index = 0; index < n; index++) {
		item = array[index];
		if (!item){
			break;
		}
		if (!strcmp(item, string)){
			return index;
		}
	}
	ret = -EINVAL;
	return ret;
}


/* from ./stubs/functions/memchr.c */
void *memchr(const void *s, int c, size_t n){
	const unsigned char *p = s;
	while (n-- != 0) {
        	if ((unsigned char)c == *p++) {
			return (void *)(p - 1);
		}
	}
	return NULL;
}


/* from ./stubs/functions/memchr_inv.c */
void *memchr_inv(const void *start, int c, size_t bytes){
	u8 value = c;
	u64 value64;
	unsigned int words, prefix;

	if (bytes <= 16){
		return check_bytes8(start, value, bytes);
	}

	value64 = value;
	#if defined(ARCH_HAS_FAST_MULTIPLIER) && BITS_PER_LONG == 64
	value64 *= 0x0101010101010101;
	#elif defined(ARCH_HAS_FAST_MULTIPLIER)
	value64 *= 0x01010101;
	value64 |= value64 << 32;
	#else
	value64 |= value64 << 8;
	value64 |= value64 << 16;
	value64 |= value64 << 32;
	#endif

	prefix = (unsigned long)start % 8;
	if (prefix) {
		u8 *r;

		prefix = 8 - prefix;
		r = check_bytes8(start, value, prefix);
		if (r)
			return r;
		start += prefix;
		bytes -= prefix;
	}

	words = bytes / 8;

	while (words) {
		if (*(u64 *)start != value64){
			return check_bytes8(start, value, 8);
		}
		start += 8;
		words--;
	}

	return check_bytes8(start, value, bytes % 8);
}


/* from ./stubs/functions/memcmp.c */
int memcmp(const void *cs, const void *ct, size_t count){
	int res = 0;
	const unsigned char *su1 = cs;
	const unsigned char *su2 = ct;

	while (count-- > 0) {
		if ((res = (int)*su1++ - (int)*su2++) != 0){
			break;
		}
	}
	return res;
}


/* from ./stubs/functions/memcpy.c */
void *memcpy(void *dest, const void *src, size_t count){
	char *tmp = dest;
	const char *s = src;

	while (count--){
		*tmp++ = *s++;
	}
	return dest;
}


/* from ./stubs/functions/memcpy_and_pad.c */
void memcpy_and_pad(void *dest, size_t dest_len, const void *src, size_t count, int pad){
	if (dest_len > count) {
		memcpy(dest, src, count);
		memset(dest + count, pad,  dest_len - count);
	}else{
		memcpy(dest, src, dest_len);
	}
}


/* from ./stubs/functions/memmove.c */
void *memmove(void *dest, const void *src, size_t count){
	char *tmp = NULL;
	const char *s = NULL;

	if (dest <= src) {
		tmp = dest;
		s = src;
		while (count--){
			*tmp++ = *s++;
		}
	}else{
		tmp = dest;
		tmp += count;
		s = src;
		s += count;
		while (count--){
			*--tmp = *--s;
		}
	}
	return dest;
}


/* from ./stubs/functions/memory_read_from_buffer.c */
ssize_t memory_read_from_buffer(void *to, size_t count, loff_t *ppos, const void *from, size_t available){
	int ret = 0;
	loff_t pos = *ppos;

	if (pos < 0){
		ret = -EINVAL;
		return ret;
	}
	if (pos >= available){
		return ret;
	}
	if (count > available - pos){
		count = available - pos;
	}
	memcpy(to, from + pos, count);
	*ppos = pos + count;
	return count;
}


/* from ./stubs/functions/memscan.c */
void *memscan(void *addr, int c, size_t size){
	unsigned char *p = NULL;

	p = addr;
	while (size) {
		if (*p == (unsigned char)c){
			return (void *)p;
		}
		p++;
		size--;
	}
	return (void *)p;
}


/* from ./stubs/functions/memset.c */
void *memset (void *dest, register int val, register size_t len){
	register unsigned char *ptr = NULL;

	ptr = (unsigned char*)dest;
	while (len-- > 0){
		*ptr++ = val;
	}
	return dest;
}


/* from ./stubs/functions/memset16.c */
void *memset16(uint16_t *s, uint16_t v, size_t count){
	u16 *xs = NULL;

	xs = s;
	while (count--){
		*xs++ = v;
	}
	return s;
}


/* from ./stubs/functions/memset32.c */
void *memset32(uint32_t *s, uint32_t v, size_t count){
	u32 *xs = NULL;

	xs = s;
	while (count--){
		*xs++ = v;
	}
	return s;
}


/* from ./stubs/functions/memset64.c */
void *memset64(uint64_t *s, uint64_t v, size_t count){
	u64 *xs = NULL;

	xs = s;
	while (count--){
		*xs++ = v;
	}
	return s;
}


/* from ./stubs/functions/mod_delayed_work_on.c */
int mod_delayed_work_on(int cpu, struct workqueue_struct *wq, struct delayed_work *dwork, unsigned long delay){
	int ret = 0;
	long flags = 0;
	long desired = 0;
	long expected = 0;
	bool was_pending = 0;
	struct work_struct *work = NULL;

	if (wq == NULL || dwork == NULL){
		return ret;
	}

	work = &dwork->work;
	if (work->func == NULL || (uintptr_t)work->func <= 4096){
		return ret;
	}

	if(work_wq(work) == wq && wq_in_worker(wq) && (work_flags(work) & WORK_STRUCT_RUNNING)) {
		errno = EDEADLK;
		return ret;
	}

	pthread_mutex_lock(&wq->lock);

	flags = work_flags(work);
	was_pending = !!(flags & WORK_STRUCT_PENDING);

	if ((flags & WORK_STRUCT_PENDING) && work_is_linked(work)){
		list_del_init(&work->entry);
	}

	if (flags & WORK_STRUCT_RUNNING) {
		while (work_flags(work) & WORK_STRUCT_RUNNING){
			pthread_cond_wait(&wq->cond, &wq->lock);
		}
		flags = work_flags(work);
		was_pending = false;
	}

	if (!(flags & (WORK_STRUCT_PENDING | WORK_STRUCT_RUNNING))) {
		expected = 0;
		desired = work_encode(wq, WORK_STRUCT_PENDING | WORK_STRUCT_DELAYED);
		ret = atomic_compare_exchange_strong_explicit(&work->data, &expected, desired, memory_order_acq_rel, memory_order_relaxed);
		if(ret == 0) {
			pthread_mutex_unlock(&wq->lock);
			return ret;
		}
	}else{
		atomic_store_explicit(&work->data, work_encode(wq, WORK_STRUCT_PENDING | WORK_STRUCT_DELAYED), memory_order_relaxed);
	}

	dwork->expires = timespec_add_ms(wq_now(wq), delay);
	delayed_list_insert_sorted(wq, dwork);

	pthread_cond_signal(&wq->cond);
	pthread_mutex_unlock(&wq->lock);

	return was_pending;
}


/* from ./stubs/functions/mod_timer.c */
int mod_timer(struct timer_list *timer, unsigned long expires){
	int ret = 0;
	int was_pending = 0;
	struct hlist_node *next = NULL;
	struct hlist_node **pprev = NULL;

	pthread_mutex_lock(&director.timer_lock);
	if(director.timer_stopping || timer->function == NULL){
		pthread_mutex_unlock(&director.timer_lock);
		return ret;
	}
	pthread_once(&director.timer_once, timer_thread_init);

	if (timer->entry.pprev != NULL) {
		was_pending = 1;
		next  = timer->entry.next;
		pprev = timer->entry.pprev;
		*pprev = next;
                if (next != NULL){
			next->pprev = pprev;
		}
		timer->entry.next  = NULL;
		timer->entry.pprev = NULL;
	}

	timer->expires = expires;
	__enqueue_timer(timer);
	pthread_cond_signal(&director.timer_cond);
	pthread_mutex_unlock(&director.timer_lock);
	return was_pending;
}


/* from ./stubs/functions/msleep.c */
void msleep(unsigned int msecs){
	struct timespec req = {};
	struct timespec rem = {};

	req.tv_sec  = (time_t)(msecs / 1000U);
	req.tv_nsec = (long)((msecs % 1000U) * 1000000UL);

	while (nanosleep(&req, &rem) == -1 && errno == EINTR) {
		req = rem;
	}
}


/* from ./stubs/functions/mutex_init_generic.c */
void mutex_init_generic(struct mutex *lock){
	__mutex_init_generic(lock);
}


/* from ./stubs/functions/mutex_lock.c */
void mutex_lock(struct mutex *lock){

}


/* from ./stubs/functions/mutex_lock_interruptible.c */
int mutex_lock_interruptible(void *lock){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/mutex_unlock.c */
void mutex_unlock(struct mutex *lock){

}


/* from ./stubs/functions/napi_build_skb.c */
struct sk_buff *napi_build_skb(void *data, unsigned int frag_size){
	struct sk_buff *skb = NULL;

	skb = __napi_build_skb(data, frag_size);
	if (likely(skb) && frag_size) {
		skb->head_frag = 1;
	}
	return skb;
}


/* from ./stubs/functions/napi_complete_done.c */
bool napi_complete_done(void *napi, int work_done){
	return true;
}


/* from ./stubs/functions/napi_disable.c */
void napi_disable(struct napi_struct *n){

}


/* from ./stubs/functions/napi_enable.c */
void napi_enable(struct napi_struct *n){

}


/* from ./stubs/functions/napi_schedule_prep.c */
bool napi_schedule_prep(struct napi_struct *n){
	return false;
}


/* from ./stubs/functions/netdev_err.c */
void netdev_err(const struct net_device *dev, const char *format, ...){
	int ret = 0;

	va_list ap;
	va_start(ap, format);
	ret = vprintf(format, ap);
	va_end(ap);
	return ret;
}


/* from ./stubs/functions/netdev_set_default_ethtool_ops.c */
void netdev_set_default_ethtool_ops(void *dev, const void *ops){
	struct net_device *netdev = NULL;

	netdev = (struct net_device *)dev;
	if(netdev == NULL){
		return;
	}
	netdev->ethtool_ops = ops;
}


/* from ./stubs/functions/netdev_warn.c */
void netdev_warn(const struct net_device *dev, const char *format, ...){
	int ret = 0;

	va_list ap;
	va_start(ap, format);
	ret = vprintf(format, ap);
	va_end(ap);
	return ret;
}


/* from ./stubs/functions/netif_carrier_off.c */
void netif_carrier_off(void *dev){
	struct net_device *netdev = NULL;

	netdev = (struct net_device *)dev;
	if(netdev == NULL){
		return;
	}
	set_bit(__LINK_STATE_NOCARRIER, &netdev->state);
	call_netdevice_notifiers(NETDEV_CHANGE, netdev);
}


/* from ./stubs/functions/netif_carrier_on.c */
void netif_carrier_on(void *dev){
	struct net_device *netdev = NULL;

	netdev = (struct net_device *)dev;

	if(netdev == NULL){
		goto end;
	}
	clear_bit(__LINK_STATE_NOCARRIER, &netdev->state);
	call_netdevice_notifiers(NETDEV_CHANGE, netdev);
	end:
}


/* from ./stubs/functions/netif_device_detach.c */
void netif_device_detach(struct net_device *netdev){
	if (test_and_clear_bit(__LINK_STATE_PRESENT, &netdev->state) && netif_running(netdev)) {
		netif_tx_stop_all_queues(netdev);
	}
}


/* from ./stubs/functions/netif_napi_add_weight_locked.c */
void netif_napi_add_weight_locked(struct net_device *dev, void *napi, int (*poll)(void *, int), int weight){

}


/* from ./stubs/functions/netif_receive_skb.c */
int netif_receive_skb(struct sk_buff *skb){
	int ret = 0;

	ret = netif_receive_skb_internal(skb);
	return ret;
}


/* from ./stubs/functions/netif_receive_skb_list.c */
void netif_receive_skb_list(struct list_head *head){
	netif_receive_skb_list_internal(head);
}


/* from ./stubs/functions/netif_rx.c */
int netif_rx(struct sk_buff *skb){
	int ret = 0;

	consume_skb(skb);
	return ret;
}


/* from ./stubs/functions/netif_tx_stop_all_queues.c */
void netif_tx_stop_all_queues(struct net_device *netdev){
	struct netdev_queue *txq = NULL;

	for (int i = 0; i < netdev->num_tx_queues; i++) {
		txq = netdev_get_tx_queue(netdev, i);
		netif_tx_stop_queue(txq);
	}
}


/* from ./stubs/functions/netif_tx_wake_queue.c */
void netif_tx_wake_queue(void *txq){

}


/* from ./stubs/functions/netlink_kernel_release.c */
void netlink_kernel_release(void *sock){

}


/* from ./stubs/functions/netlink_unicast.c */
int netlink_unicast(void *ssk, void *skb, unsigned int portid, int nonblock){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/nl80211_chan_width_to_mhz.c */
int nl80211_chan_width_to_mhz(enum nl80211_chan_width chan_width){
	int mhz = 0;

	switch (chan_width) {
	case NL80211_CHAN_WIDTH_1:
		mhz = 1;
		break;
	case NL80211_CHAN_WIDTH_2:
		mhz = 2;
		break;
	case NL80211_CHAN_WIDTH_4:
		mhz = 4;
		break;
	case NL80211_CHAN_WIDTH_8:
		mhz = 8;
		break;
	case NL80211_CHAN_WIDTH_16:
		mhz = 16;
		break;
	case NL80211_CHAN_WIDTH_5:
		mhz = 5;
		break;
	case NL80211_CHAN_WIDTH_10:
		mhz = 10;
		break;
	case NL80211_CHAN_WIDTH_20:
	case NL80211_CHAN_WIDTH_20_NOHT:
		mhz = 20;
		break;
	case NL80211_CHAN_WIDTH_40:
		mhz = 40;
		break;
	case NL80211_CHAN_WIDTH_80P80:
	case NL80211_CHAN_WIDTH_80:
		mhz = 80;
		break;
	case NL80211_CHAN_WIDTH_160:
		mhz = 160;
		break;
	case NL80211_CHAN_WIDTH_320:
		mhz = 320;
		break;
	default:
		return -1;
	}
	return mhz;
}


/* from ./stubs/functions/nla_put.c */
int nla_put(void *skb, int attrtype, int attrlen, const void *data){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/nla_put_nohdr.c */
int nla_put_nohdr(void *skb, int attrlen, const void *data){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/ns_to_timespec64.c */
struct timespec64 ns_to_timespec64(const s64 nsec){
	struct timespec64 ts = {};

	ts.tv_sec = nsec / NSEC_PER_SEC;
	ts.tv_nsec = nsec % NSEC_PER_SEC;
	if(ts.tv_nsec < 0){
		ts.tv_sec--;
		ts.tv_nsec += NSEC_PER_SEC;
	}
	return ts;
}


/* from ./stubs/functions/out_of_line_wait_on_bit_timeout.c */
int out_of_line_wait_on_bit_timeout(unsigned long *word, int bit, wait_bit_action_f *action, unsigned int mode, unsigned long timeout){
	int ret = 0;
	u64 nsec = 0;
	struct timespec deadline = {};

	if(word == NULL || bit < 0){
		ret = -EINVAL;
		return ret;
	}
	clock_gettime(CLOCK_REALTIME, &deadline);
	nsec = deadline.tv_nsec + (u64)jiffies_to_msecs(timeout) * 1000000ULL;
	deadline.tv_sec += nsec / NSEC_PER_SEC;
	deadline.tv_nsec = nsec % NSEC_PER_SEC;
	pthread_mutex_lock(&director.bit_wait_lock);
	while(test_bit(bit, word)){
		if(timeout == 0){
			ret = -EAGAIN;
			break;
		}
		ret = pthread_cond_timedwait(&director.bit_wait_cond, &director.bit_wait_lock, &deadline);
		if(ret == ETIMEDOUT){
			ret = -EAGAIN;
			break;
		}
	}
	pthread_mutex_unlock(&director.bit_wait_lock);
	return ret;
}


/* from ./stubs/functions/param_free_charp.c */
void param_free_charp(void *arg){

}


/* from ./stubs/functions/param_get_bool.c */
int param_get_bool(char *buffer, const struct kernel_param *kp){
	int ret = 0;

	/* Y and N chosen as being relatively non-coder friendly */
	ret = sprintf(buffer, "%c\n", *(bool *)kp->arg ? 'Y' : 'N');
	return ret;
}


/* from ./stubs/functions/param_get_charp.c */
int param_get_charp(char *buffer, const struct kernel_param *kp){
	int ret = 0;

	ret = scnprintf(buffer, PAGE_SIZE, "%s\n", *((char **)kp->arg));
	return ret;
}


/* from ./stubs/functions/param_get_invbool.c */
int param_get_invbool(char *buffer, const struct kernel_param *kp){
	int ret = 0;

	ret = sprintf(buffer, "%c\n", (*(bool *)kp->arg) ? 'N' : 'Y');
	return ret;
}


/* from ./stubs/functions/param_set_bint.c */
int param_set_bint(const char *val, const struct kernel_param *kp){
	int ret = 0;
	bool v = false;
	/* Match bool exactly, by re-using it. */
	struct kernel_param boolkp = *kp;

	boolkp.arg = &v;

	ret = param_set_bool(val, &boolkp);
	if (ret == 0){
		*(int *)kp->arg = v;
	}
	return ret;
}


/* from ./stubs/functions/param_set_bool.c */
int param_set_bool(const char *val, const struct kernel_param *kp){
	int ret = 0;

	/* No equals means "set"... */
	if (!val){
		val = "1";
	}
	/* One of =[yYnN01] */
	ret = kstrtobool(val, kp->arg);
	return ret;
}


/* from ./stubs/functions/param_set_charp.c */
int param_set_charp(const char *val, const struct kernel_param *kp){
	int ret = 0;
	size_t len = 0;
	size_t maxlen = 1024;

	len = strnlen(val, maxlen + 1);
	if (len == maxlen + 1) {
		pr_err("%s: string parameter too long\n", kp->name);
		ret = -EINVAL;
		return ret;
	}

	/*
	 * This is a hack. We can't kmalloc() in early boot, and we
	 * don't need to; this mangled commandline is preserved.
	 */
	*(const char **)kp->arg = val;

	return ret;
}


/* from ./stubs/functions/param_set_invbool.c */
int param_set_invbool(const char *val, const struct kernel_param *kp){
	int ret = 0;
	bool boolval = false;
	struct kernel_param dummy = {};

	dummy.arg = &boolval;
	ret = param_set_bool(val, &dummy);
	if (ret == 0){
		*(bool *)kp->arg = !boolval;
	}
	return ret;
}


/* from ./stubs/functions/param_set_uint_minmax.c */
int param_set_uint_minmax(const char *val, const struct kernel_param *kp, unsigned int min, unsigned int max){
	int ret = 0;
	unsigned int num = 0;

	if (!val){
		ret = -EINVAL;
		return ret;
	}
	ret = kstrtouint(val, 0, &num);
	if (ret){
		return ret;
	}
	if (num < min || num > max){
		ret = -EINVAL;
		return ret;
	}
	*((unsigned int *)kp->arg) = num;
	return ret;
}


/* from ./stubs/functions/pci_alloc_irq_vectors.c */
int pci_alloc_irq_vectors(struct pci_dev *pci_dev, unsigned int min_vecs, unsigned int max_vecs, unsigned int flags){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = vfio_irq_select(min_vecs, max_vecs, flags);
	#endif
	return ret;
}


/* from ./stubs/functions/pci_ats_supported.c */
bool pci_ats_supported(struct pci_dev *pci_dev){
	#ifdef EXSUL_PCI_SUPPORT
	if (!pci_dev->ats_cap || pci_dev->untrusted){
		return false;
	}
	if (pci_dev->is_virtfn){
		return pci_ats_supported(pci_physfn(pci_dev));
	}
	#endif
	return true;
}


/* from ./stubs/functions/pci_bus_set_ops.c */
struct pci_ops *pci_bus_set_ops(struct pci_bus *bus, struct pci_ops *ops){
	struct pci_ops *old_ops = NULL;

	#ifdef EXSUL_PCI_SUPPORT
	old_ops = bus->ops;
	bus->ops = ops;
	return old_ops;
	#else
	return NULL;
	#endif
}


/* from ./stubs/functions/pci_cfg_access_unlock.c */
void pci_cfg_access_unlock(struct pci_dev *pci_dev){

}


/* from ./stubs/functions/pci_clear_and_set_config_dword.c */
void pci_clear_and_set_config_dword(const struct pci_dev *pci_dev, int pos, u32 clear, u32 set){
	u32 val = 0;

	#ifdef EXSUL_PCI_SUPPORT
	pci_read_config_dword(pci_dev, pos, &val);
	val &= ~clear;
	val |= set;
	pci_write_config_dword(pci_dev, pos, val);
	#endif
}


/* from ./stubs/functions/pci_clear_master.c */
void pci_clear_master(struct pci_dev *pci_dev){
	int ret = 0;
	u16 command = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pci_read_config_word(pci_dev, PCI_COMMAND, &command);
	if(ret == 0 && (command & PCI_COMMAND_MASTER)){
		command &= ~PCI_COMMAND_MASTER;
		pci_write_config_word(pci_dev, PCI_COMMAND, command);
	}
	#endif
}


/* from ./stubs/functions/pci_clear_mwi.c */
void pci_clear_mwi(struct pci_dev *pci_dev){
	#ifndef PCI_DISABLE_MWI
	u16 cmd = 0;

	#ifdef EXSUL_PCI_SUPPORT
	pci_read_config_word(pci_dev, PCI_COMMAND, &cmd);
	if (cmd & PCI_COMMAND_INVALIDATE) {
		cmd &= ~PCI_COMMAND_INVALIDATE;
		pci_write_config_word(pci_dev, PCI_COMMAND, cmd);
	}
	#endif
	#endif
}


/* from ./stubs/functions/pci_dev_driver.c */
struct pci_driver *pci_dev_driver(const struct pci_dev *pci_dev){
	#ifdef EXSUL_PCI_SUPPORT
	if (pci_dev->driver != NULL){
		return pci_dev->driver;
	}
	#endif
	return NULL;
}


/* from ./stubs/functions/pci_dev_get.c */
struct pci_dev *pci_dev_get(struct pci_dev *pci_dev){
	#ifdef EXSUL_PCI_SUPPORT
	if (pci_dev != NULL){
		get_device(&pci_dev->dev);
	}
	return pci_dev;
	#else
	return NULL;
	#endif
}


/* from ./stubs/functions/pci_dev_put.c */
void pci_dev_put(struct pci_dev *pci_dev){
	#ifdef EXSUL_PCI_SUPPORT
	if (pci_dev != NULL){
		put_device(&pci_dev->dev);
	}
	#endif
}


/* from ./stubs/functions/pci_disable_device.c */
void pci_disable_device(struct pci_dev *pci_dev){
	int ret = 0;
	u16 command = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pci_read_config_word(pci_dev, PCI_COMMAND, &command);
	if(ret == 0){
		command &= ~(PCI_COMMAND_IO | PCI_COMMAND_MEMORY | PCI_COMMAND_MASTER);
		pci_write_config_word(pci_dev, PCI_COMMAND, command);
	}
	#endif
}


/* from ./stubs/functions/pci_disable_link_state.c */
int pci_disable_link_state(struct pci_dev *pci_dev, int state){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/pci_disable_msi.c */
void pci_disable_msi(struct pci_dev *pci_dev){

}


/* from ./stubs/functions/pci_disable_pasid.c */
void pci_disable_pasid(struct pci_dev *pci_dev){
	int pasid = 0;
	u16 control = 0;

	#ifdef EXSUL_PCI_SUPPORT
	pasid = pci_dev->pasid_cap;
	/* VFs share the PF PASID configuration */
	if (pci_dev->is_virtfn == true){
		return;
	}
	if (pci_dev->pasid_enabled == false){
		return;
	}
	if (pasid == 0){
		return;
	}
	pci_write_config_word(pci_dev, pasid + PCI_PASID_CTRL, control);
	pci_dev->pasid_enabled = 0;
	#endif
}


/* from ./stubs/functions/pci_disable_pri.c */
void pci_disable_pri(struct pci_dev *pci_dev){
	int pri = 0;
	u16 control = 0;

	#ifdef EXSUL_PCI_SUPPORT
	pri = pci_dev->pri_cap;
	/* VFs share the PF PRI */
	if (pci_dev->is_virtfn == true){
		return;
	}
	if (pci_dev->pri_enabled == false){
		return;
	}
	if (pri == 0){
		return;
	}
	pci_read_config_word(pci_dev, pri + PCI_PRI_CTRL, &control);
	control &= ~PCI_PRI_CTRL_ENABLE;
	pci_write_config_word(pci_dev, pri + PCI_PRI_CTRL, control);

	pci_dev->pri_enabled = 0;
	#endif
}


/* from ./stubs/functions/pci_disable_rom.c */
void pci_disable_rom(struct pci_dev *pci_dev){
	u32 rom_addr = 0;
	struct resource *res = NULL;

	#ifdef EXSUL_PCI_SUPPORT
	res = &pci_dev->resource[PCI_ROM_RESOURCE];
	if (res->flags & IORESOURCE_ROM_SHADOW){
		return;
	}
	pci_read_config_dword(pci_dev, pci_dev->rom_base_reg, &rom_addr);
	rom_addr &= ~PCI_ROM_ADDRESS_ENABLE;
	pci_write_config_dword(pci_dev, pci_dev->rom_base_reg, rom_addr);
	#endif
}


/* from ./stubs/functions/pci_enable_ats.c */
int pci_enable_ats(struct pci_dev *pci_dev, int ps){
	int ret = 0;
	u16 ctrl = 0;
	struct pci_dev *pdev = NULL;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pci_ats_supported(pci_dev);
	if(ret == 0){
		ret = -EINVAL;
		return ret;
	}
	if (pci_dev->ats_enabled == true){
		ret = -EBUSY;
		return ret;
	}
	if (ps < PCI_ATS_MIN_STU){
		ret = -EINVAL;
		return ret;
	}

	/*
	 * Note that enabling ATS on a VF fails unless it's already enabled
	 * with the same STU on the PF.
	 */
	ctrl = PCI_ATS_CTRL_ENABLE;
	if (pci_dev->is_virtfn == true) {
		pdev = pci_physfn(pci_dev);
		if (pdev->ats_stu != ps){
			ret = -EINVAL;
			return ret;
		}
	}else{
		pci_dev->ats_stu = ps;
		ctrl |= PCI_ATS_CTRL_STU(pci_dev->ats_stu - PCI_ATS_MIN_STU);
	}
	pci_write_config_word(pci_dev, pci_dev->ats_cap + PCI_ATS_CTRL, ctrl);
	pci_dev->ats_enabled = 1;
	#endif
	return ret;
}


/* from ./stubs/functions/pci_enable_device.c */
int pci_enable_device(struct pci_dev *pci_dev){
	int ret = 0;
	u16 command = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pci_read_config_word(pci_dev, PCI_COMMAND, &command);
	if(ret){
		return ret;
	}
	command |= PCI_COMMAND_IO | PCI_COMMAND_MEMORY;
	ret = pci_write_config_word(pci_dev, PCI_COMMAND, command);
	#endif
	return ret;
}


/* from ./stubs/functions/pci_enable_msi.c */
void pci_enable_msi(struct pci_dev *pci_dev){

}


/* from ./stubs/functions/pci_enable_msix_range.c */
int pci_enable_msix_range(struct pci_dev *dev, struct msix_entry *entries, int minvec, int maxvec){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = __pci_enable_msix_range(dev, entries, minvec, maxvec, NULL, 0);
	#endif
	return ret;
}


/* from ./stubs/functions/pci_enable_pasid.c */
int pci_enable_pasid(struct pci_dev *pci_dev, int features){
	int ret = 0;
	int pasid = 0;
	u16 control = 0;
	u16 supported = 0;

	#ifdef EXSUL_PCI_SUPPORT
	pasid = pci_dev->pasid_cap;
	/*
	 * VFs must not implement the PASID Capability, but if a PF
	 * supports PASID, its VFs share the PF PASID configuration.
	 */
	if (pci_dev->is_virtfn == true) {
		if (pci_dev->pasid_enabled == true){
			return ret;
		}
		ret = -EINVAL;
		return ret;
	}

	if (pci_dev->pasid_enabled == true){
		ret = -EBUSY;
		return ret;
	}
	if (pci_dev->eetlp_prefix_max == false && pci_dev->pasid_no_tlp == false){
		ret = -EINVAL;
		return ret;
	}
	if (pasid == 0){
		ret = -EINVAL;
		return ret;
	}
	#if 0
	/* disable for now, it will be handled after the hci patch */
	ret = pci_acs_path_enabled(pci_dev, NULL, PCI_ACS_RR | PCI_ACS_UF);
	if(ret == 0){
		ret = -EINVAL;
		return ret;
	}
	#endif
	pci_read_config_word(pci_dev, pasid + PCI_PASID_CAP, &supported);
	supported &= PCI_PASID_CAP_EXEC | PCI_PASID_CAP_PRIV;

	/* User wants to enable anything unsupported? */
	if ((supported & features) != features){
		ret = -EINVAL;
		return ret;
	}
	control = PCI_PASID_CTRL_ENABLE | features;
	pci_dev->pasid_features = features;
	pci_write_config_word(pci_dev, pasid + PCI_PASID_CTRL, control);
	pci_dev->pasid_enabled = 1;
	#endif
	return ret;
}


/* from ./stubs/functions/pci_enable_rom.c */
int pci_enable_rom(struct pci_dev *pci_dev){
	int ret = 0;
	u32 rom_addr = 0;
	struct resource *res = NULL;
	#ifdef EXSUL_PCI_SUPPORT
	struct pci_bus_region region = {};

	res = &pci_dev->resource[PCI_ROM_RESOURCE];
	if (!res->flags){
		ret = -1;
		return ret;
	}
	/* Nothing to enable if we're using a shadow copy in RAM */
	if (res->flags & IORESOURCE_ROM_SHADOW){
		return ret;
	}
	/*
	 * Ideally pci_update_resource() would update the ROM BAR address,
	 * and we would only set the enable bit here.  But apparently some
	 * devices have buggy ROM BARs that read as zero when disabled.
	 */
	pcibios_resource_to_bus(pci_dev->bus, &region, res);
	pci_read_config_dword(pci_dev, pci_dev->rom_base_reg, &rom_addr);
	rom_addr &= ~PCI_ROM_ADDRESS_MASK;
	rom_addr |= region.start | PCI_ROM_ADDRESS_ENABLE;
	pci_write_config_dword(pci_dev, pci_dev->rom_base_reg, rom_addr);
	#endif
	return ret;
}


/* from ./stubs/functions/pci_find_bus.c */
struct pci_bus *pci_find_bus(int domain, int busnr){
	return NULL;
}


/* from ./stubs/functions/pci_find_ext_capability.c */
u16 pci_find_ext_capability(struct pci_dev *pci_dev, int cap){
	#ifdef EXSUL_PCI_SUPPORT
	return pci_find_next_ext_capability(pci_dev, 0, cap);
	#else
	return 0;
	#endif
}


/* from ./stubs/functions/pci_find_next_bus.c */
struct pci_bus *pci_find_next_bus(const struct pci_bus *from){
	return NULL;
}


/* from ./stubs/functions/pci_find_next_ext_capability.c */
u16 pci_find_next_ext_capability(struct pci_dev *pci_dev, u16 start, int cap){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	if (pci_dev->cfg_size <= PCI_CFG_SPACE_SIZE){
		return ret;
	}
	ret = PCI_FIND_NEXT_EXT_CAP(pci_bus_read_config, start, cap, NULL, pci_dev->bus, pci_dev->devfn);
	#endif
	return ret;
}


/* from ./stubs/functions/pci_find_next_ht_capability.c */
u8 pci_find_next_ht_capability(struct pci_dev *pci_dev, u8 pos, int ht_cap){
	#ifdef EXSUL_PCI_SUPPORT
	return __pci_find_next_ht_cap(pci_dev, pos + PCI_CAP_LIST_NEXT, ht_cap);
	#else
	return 0;
	#endif
}


/* from ./stubs/functions/pci_find_resource.c */
struct resource *pci_find_resource(struct pci_dev *pci_dev, struct resource *res){
	struct resource *r = NULL;

	#ifdef EXSUL_PCI_SUPPORT
	for (int i = 0; i < PCI_STD_NUM_BARS; i++) {
		r = &pci_dev->resource[i];

		if (r->start != NULL && resource_contains(r, res)){
			return r;
		}
	}
	#endif
	return NULL;
}


/* from ./stubs/functions/pci_free_irq_vectors.c */
void pci_free_irq_vectors(struct pci_dev *pci_dev){
	int ret = 0;
	#ifdef EXSUL_PCI_SUPPORT
	struct vfio_irq_set set = {};

	for(int i = 0; i < director.vfio->irq_count; i++){
		free_irq(i + 1, NULL);
	}

	set.argsz = sizeof(set);
	set.flags = VFIO_IRQ_SET_DATA_NONE | VFIO_IRQ_SET_ACTION_TRIGGER;
	set.index = director.vfio->irq_index;
	set.count = 0;
	ioctl(director.vfio->device_fd, VFIO_DEVICE_SET_IRQS, &set);
	director.vfio->irq_count = 0;
	#endif
}


/* from ./stubs/functions/pci_generic_config_read.c */
int pci_generic_config_read(struct pci_bus *pci_bus, unsigned int devfn, int where, int size, u32 *val){
	int ret = 0;
	void __iomem *addr = NULL;
	struct pci_ops *pci_ops = NULL;
	void __iomem *(LINUX_ABI *map_bus)(struct pci_bus *bus, unsigned int devfn, int where) = NULL;

	#ifdef EXSUL_PCI_SUPPORT
	pci_ops = pci_bus->ops;
	map_bus = pci_ops->map_bus;
	addr = map_bus(pci_bus, devfn, where);
	if (addr == NULL){
		ret = PCIBIOS_DEVICE_NOT_FOUND;
		return ret;
	}
	if (size == 1){
		*val = readb(addr);
	}else if (size == 2){
		*val = readw(addr);
	}else{
		*val = readl(addr);
	}
	ret = PCIBIOS_SUCCESSFUL;
	#endif
	return ret;
}


/* from ./stubs/functions/pci_generic_config_read32.c */
int pci_generic_config_read32(struct pci_bus *pci_bus, unsigned int devfn, int where, int size, u32 *val){
	int ret = 0;
	void __iomem *addr = NULL;
	struct pci_ops *pci_ops = NULL;
	void __iomem *(LINUX_ABI *map_bus)(struct pci_bus *bus, unsigned int devfn, int where) = NULL;

	#ifdef EXSUL_PCI_SUPPORT
	pci_ops = pci_bus->ops;
	map_bus = pci_ops->map_bus;
	addr = map_bus(pci_bus, devfn, where & ~0x3);
	if (addr == NULL){
		ret = PCIBIOS_DEVICE_NOT_FOUND;
		return ret;
	}
	*val = readl(addr);

	if (size <= 2){
		*val = (*val >> (8 * (where & 3))) & ((1 << (size * 8)) - 1);
	}
	ret = PCIBIOS_SUCCESSFUL;
	#endif
	return ret;
}


/* from ./stubs/functions/pci_generic_config_write.c */
int pci_generic_config_write(struct pci_bus *pci_bus, unsigned int devfn, int where, int size, u32 val){
	int ret = 0;
	void __iomem *addr = NULL;
	struct pci_ops *pci_ops = NULL;
	void __iomem *(LINUX_ABI *map_bus)(struct pci_bus *bus, unsigned int devfn, int where) = NULL;

	#ifdef EXSUL_PCI_SUPPORT
	pci_ops = pci_bus->ops;
	map_bus = pci_ops->map_bus;
	addr = map_bus(pci_bus, devfn, where);
	if (addr == NULL){
		ret = PCIBIOS_DEVICE_NOT_FOUND;
		return ret;
	}
	if (size == 1){
		writeb(val, addr);
	}else if (size == 2){
		writew(val, addr);
	}else{
		writel(val, addr);
	}
	ret = PCIBIOS_SUCCESSFUL;
	#endif
	return ret;
}


/* from ./stubs/functions/pci_generic_config_write32.c */
int pci_generic_config_write32(struct pci_bus *pci_bus, unsigned int devfn, int where, int size, u32 val){
	int ret = 0;
	u32 tmp = 0;
	u32 mask = 0;
	void __iomem *addr = NULL;
	struct pci_ops *pci_ops = NULL;
	void __iomem *(LINUX_ABI *map_bus)(struct pci_bus *bus, unsigned int devfn, int where) = NULL;

	#ifdef EXSUL_PCI_SUPPORT
	if(pci_bus == NULL){
		ret = -EINVAL;
		return ret;
	}
	pci_ops = pci_bus->ops;
	map_bus = pci_ops->map_bus;
	addr = map_bus(pci_bus, devfn, where & ~0x3);
	if (addr == NULL){
		ret = PCIBIOS_DEVICE_NOT_FOUND;
		return ret;
	}
	if (size == 4) {
		writel(val, addr);
		ret = PCIBIOS_SUCCESSFUL;
		return ret;
	}

	mask = ~(((1 << (size * 8)) - 1) << ((where & 0x3) * 8));
	tmp = readl(addr) & mask;
	tmp |= val << ((where & 0x3) * 8);
	writel(tmp, addr);

	ret = PCIBIOS_SUCCESSFUL;
	#endif
	return ret;
}


/* from ./stubs/functions/pci_get_device.c */
struct pci_dev *pci_get_device(unsigned int vendor, unsigned int device, struct pci_dev *from){
	#ifdef EXSUL_PCI_SUPPORT
	return pci_get_subsys(vendor, device, PCI_ANY_ID, PCI_ANY_ID, from);
	#else
	return NULL;
	#endif
}


/* from ./stubs/functions/pci_get_device_reverse.c */
struct pci_dev *pci_get_device_reverse(unsigned int vendor, unsigned int device, struct pci_dev *from){
	#ifdef EXSUL_PCI_SUPPORT
	return __pci_get_subsys(vendor, device, PCI_ANY_ID, PCI_ANY_ID, from, PCI_SEARCH_REVERSE);
	#else
	return NULL;
	#endif
}


/* from ./stubs/functions/pci_get_dsn.c */
u64 pci_get_dsn(struct pci_dev *pci_dev){
	int ret = 0;
	int pos = 0;
	u64 dsn = 0;
	u32 dword = 0;

	#ifdef EXSUL_PCI_SUPPORT
	pos = pci_find_ext_capability(pci_dev, PCI_EXT_CAP_ID_DSN);
	if (pos == 0){
		return ret;
	}
	/*
	 * The Device Serial Number is two dwords offset 4 bytes from the
	 * capability position. The specification says that the first dword is
	 * the lower half, and the second dword is the upper half.
	 */
	pos += 4;
	pci_read_config_dword(pci_dev, pos, &dword);
	dsn = (u64)dword;
	pci_read_config_dword(pci_dev, pos + 4, &dword);
	dsn |= ((u64)dword) << 32;
	ret = dsn;
	#endif
	return ret;
}


/* from ./stubs/functions/pci_get_subsys.c */
struct pci_dev *pci_get_subsys(unsigned int vendor, unsigned int device, unsigned int ss_vendor, unsigned int ss_device, struct pci_dev *from){
	#ifdef EXSUL_PCI_SUPPORT
	return __pci_get_subsys(vendor, device, ss_vendor, ss_device, from, PCI_SEARCH_FORWARD);
	#else
	return NULL;
	#endif
}


/* from ./stubs/functions/pci_intx.c */
void pci_intx(struct pci_dev *pci_dev, int enable){
	u16 new = 0;
	u16 pci_command = 0;

	#ifdef EXSUL_PCI_SUPPORT
	pci_read_config_word(pci_dev, PCI_COMMAND, &pci_command);
	if (enable == true){
		new = pci_command & ~PCI_COMMAND_INTX_DISABLE;
	}else{
		new = pci_command | PCI_COMMAND_INTX_DISABLE;
	}
	if (new == pci_command){
		return;
	}
	pci_write_config_word(pci_dev, PCI_COMMAND, new);
	#endif
}


/* from ./stubs/functions/pci_iomap.c */
void __iomem *pci_iomap(struct pci_dev *pci_dev, int bar, unsigned long maxlen){
	#ifdef EXSUL_PCI_SUPPORT
	return pci_iomap_range(pci_dev, bar, 0, maxlen);
	#else
	return NULL;
	#endif
}


/* from ./stubs/functions/pci_iomap_range.c */
void *pci_iomap_range(struct pci_dev *pci_dev, int bar, unsigned long offset, unsigned long maxlen){
	u64 length = 0;
	void *base = NULL;
	#ifdef EXSUL_PCI_SUPPORT
	struct vfio_region_info *region = NULL;

	if(bar < 0 || bar >= PCI_MAX_BARS){
		return NULL;
	}
	region = &director.vfio->regions[VFIO_PCI_BAR0_REGION_INDEX + bar];
	if(region->size == 0 || !(region->flags & VFIO_REGION_INFO_FLAG_MMAP) || offset >= region->size){
		return NULL;
	}
	length = region->size - offset;
	if(maxlen && maxlen < length){
		length = maxlen;
	}
	if(length == 0){
		return NULL;
	}
	base = director.vfio->bars[bar];
	if(base == NULL || base == MAP_FAILED){
		base = vfio_map_bar(bar);
		if(base == NULL || base == MAP_FAILED){
			return NULL;
		}
	}

	return (void __iomem *)((u8 *)base + offset);
	#else
	return NULL;
	#endif
}


/* from ./stubs/functions/pci_ioremap_bar.c */
void *pci_ioremap_bar(struct pci_dev *pci_dev, int bar){
	#ifdef EXSUL_PCI_SUPPORT
	return vfio_map_bar(bar);
	#else
	return NULL;
	#endif
}


/* from ./stubs/functions/pci_irq_vector.c */
int pci_irq_vector(struct pci_dev *pci_dev, unsigned int vector){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	if(vector >= director.vfio->irq_count){
		ret = -EINVAL;
		return ret;
	}
	ret = vector + 1;
	#endif
	return ret;
}


/* from ./stubs/functions/pci_lock_rescan_remove.c */
void pci_lock_rescan_remove(void){

}


/* from ./stubs/functions/pci_max_pasids.c */
int pci_max_pasids(struct pci_dev *pci_dev){
	int ret = 0;
	int pasid = 0;
	u16 supported = 0;

	#ifdef EXSUL_PCI_SUPPORT
	if (pci_dev->is_virtfn){
		pci_dev = pci_physfn(pci_dev);
	}
	pasid = pci_dev->pasid_cap;
	if (pasid == 0){
		ret = -EINVAL;
		return ret;
	}
	pci_read_config_word(pci_dev, pasid + PCI_PASID_CAP, &supported);

	ret = (1 << FIELD_GET(PCI_PASID_CAP_WIDTH, supported));
	#endif
	return ret;
}


/* from ./stubs/functions/pci_msix_can_alloc_dyn.c */
bool pci_msix_can_alloc_dyn(struct pci_dev *pci_dev){
	#ifdef EXSUL_PCI_SUPPORT
	if (pci_dev->msix_cap == 0){
		return false;
	}
	return pci_msi_domain_supports(pci_dev, MSI_FLAG_PCI_MSIX_ALLOC_DYN, DENY_LEGACY);
	#else
	return false;
	#endif
}


/* from ./stubs/functions/pci_pasid_features.c */
int pci_pasid_features(struct pci_dev *pci_dev){
	int ret = 0;
	int pasid = 0;
	u16 supported = 0;

	#ifdef EXSUL_PCI_SUPPORT
	if (pci_dev->is_virtfn == true){
		pci_dev = pci_physfn(pci_dev);
	}
	pasid = pci_dev->pasid_cap;
	if (pasid == 0){
		ret = -EINVAL;
		return ret;
	}
	pci_read_config_word(pci_dev, pasid + PCI_PASID_CAP, &supported);
	supported &= PCI_PASID_CAP_EXEC | PCI_PASID_CAP_PRIV;
	#endif
	ret = supported;
	return ret;
}


/* from ./stubs/functions/pci_pasid_status.c */
int pci_pasid_status(struct pci_dev *pci_dev){
	int ret = 0;
	int pasid = 0;
	u16 ctrl = 0;

	#ifdef EXSUL_PCI_SUPPORT
	if (pci_dev->is_virtfn == true){
		pci_dev = pci_physfn(pci_dev);
	}
	pasid = pci_dev->pasid_cap;
	if (pasid == 0){
		ret = -EINVAL;
		return ret;
	}
	pci_read_config_word(pci_dev, pasid + PCI_PASID_CTRL, &ctrl);
	ctrl &= PCI_PASID_CTRL_ENABLE | PCI_PASID_CTRL_EXEC | PCI_PASID_CTRL_PRIV;
	#endif
	return ctrl;
}


/* from ./stubs/functions/pci_pme_active.c */
void pci_pme_active(struct pci_dev *pci_dev, bool enable){

	#ifdef EXSUL_PCI_SUPPORT
	__pci_pme_active(pci_dev, enable);
	/*
	 * PCI (as opposed to PCIe) PME requires that the device have
	 * its PME# line hooked up correctly. Not all hardware vendors
	 * do this, so the PME never gets delivered and the device
	 * remains asleep. The easiest way around this is to
	 * periodically walk the list of suspended devices and check
	 * whether any have their PME flag set. The assumption is that
	 * we'll wake up often enough anyway that this won't be a huge
	 * hit, and the power savings from the devices will still be a
	 * win.
	 *
	 * Although PCIe uses in-band PME message instead of PME# line
	 * to report PME, PME does not work for some PCIe devices in
	 * reality.  For example, there are devices that set their PME
	 * status bits, but don't really bother to send a PME message;
	 * there are PCI Express Root Ports that don't bother to
	 * trigger interrupts when they receive PME messages from the
	 * devices below.  So PME poll is used for PCIe devices too.
	 */

	/* disable this part for now, need to work more on the global pci_pme variable */
	#if 0
	if (pci_dev->pme_poll == true) {
		struct pci_pme_device *pme_dev;
		if (enable == true) {
			pme_dev = calloc(1, sizeof(struct pci_pme_device));
			if (pme_dev == NULL) {
				return;
			}
			pme_dev->dev = pci_dev;
			list_add(&pme_dev->list, &pci_pme_list);
			if (list_is_singular(&pci_pme_list)){
				queue_delayed_work(system_freezable_wq,
						   &pci_pme_work,
						   msecs_to_jiffies(PME_TIMEOUT));
			}
		}else{
			list_for_each_entry(pme_dev, &pci_pme_list, list) {
				if (pme_dev->dev == pci_dev) {
					list_del(&pme_dev->list);
					kfree(pme_dev);
					break;
				}
			}
		}
	}
	#endif
	#endif
}


/* from ./stubs/functions/pci_pme_capable.c */
bool pci_pme_capable(struct pci_dev *pci_dev, int state){
	#ifdef EXSUL_PCI_SUPPORT
	if (!pci_dev->pm_cap){
		return false;
	}
	return !!(pci_dev->pme_support & (1 << state));
	#else
	return false;
	#endif
}


/* from ./stubs/functions/pci_prepare_ats.c */
int pci_prepare_ats(struct pci_dev *pci_dev, int ps){
	int ret = 0;
	u16 ctrl = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pci_ats_supported(pci_dev);
	if(ret == 0){
		ret = -EINVAL;
		return ret;
	}
	if (pci_dev->ats_enabled == true){
		ret = -EBUSY;
		return ret;
	}
	if (ps < PCI_ATS_MIN_STU){
		ret = -EINVAL;
		return ret;
	}
	if (pci_dev->is_virtfn == true) {
		if (pci_dev->ats_stu != ps){
			ret = -EINVAL;
			return ret;
		}
		return ret;
	}
	pci_dev->ats_stu = ps;
	ctrl = PCI_ATS_CTRL_STU(pci_dev->ats_stu - PCI_ATS_MIN_STU);
	pci_write_config_word(pci_dev, pci_dev->ats_cap + PCI_ATS_CTRL, ctrl);
	#endif
	return ret;
}


/* from ./stubs/functions/pci_read_config_byte.c */
int pci_read_config_byte(const struct pci_dev *pci_dev, int where, u8 *value){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pci_config_read(where, value, sizeof(*value));
	#endif
	return ret;
}


/* from ./stubs/functions/pci_read_config_dword.c */
int pci_read_config_dword(const struct pci_dev *pci_dev, int where, u32 *val){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pci_config_read(where, val, sizeof(*val));
	#endif
	return ret;
}


/* from ./stubs/functions/pci_read_config_word.c */
int pci_read_config_word(const struct pci_dev *pci_dev, int where, u16 *val){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pci_config_read(where, val, sizeof(*val));
	#endif
	return ret;
}


/* from ./stubs/functions/pci_rebar_bytes_to_size.c */
int pci_rebar_bytes_to_size(u64 bytes){
	int ret = 0;
	int rebar_minsize = 0;

	#ifdef EXSUL_PCI_SUPPORT
	rebar_minsize = ilog2(PCI_REBAR_MIN_SIZE);
	bytes = roundup_pow_of_two(bytes);
	ret = max(ilog2(bytes), rebar_minsize) - rebar_minsize;
	#endif
	return ret;
}


/* from ./stubs/functions/pci_rebar_get_max_size.c */
int pci_rebar_get_max_size(struct pci_dev *pci_dev, int bar){
	int ret = 0;
	u64 sizes = 0;

	#ifdef EXSUL_PCI_SUPPORT
	sizes = pci_rebar_get_possible_sizes(pci_dev, bar);
	if (sizes == 0){
		ret = -ENOENT;
		return ret;
	}
	ret = __fls(sizes);
	#endif
	return ret;
}


/* from ./stubs/functions/pci_rebar_get_possible_sizes.c */
u64 pci_rebar_get_possible_sizes(struct pci_dev *pci_dev, int bar){
	int ret = 0;
	int pos = 0;
	u32 cap = 0;

	#ifdef EXSUL_PCI_SUPPORT
	pos = pci_rebar_find_pos(pci_dev, bar);
	if (pos < 0){
		return ret;
	}
	pci_read_config_dword(pci_dev, pos + PCI_REBAR_CAP, &cap);
	cap = FIELD_GET(PCI_REBAR_CAP_SIZES, cap);
	#endif
	return cap;
}


/* from ./stubs/functions/pci_rebar_size_supported.c */
bool pci_rebar_size_supported(struct pci_dev *pci_dev, int bar, int size){
	u64 sizes = 0;

	#ifdef EXSUL_PCI_SUPPORT
	sizes = pci_rebar_get_possible_sizes(pci_dev, bar);
	if (size < 0 || size > ilog2(SZ_128T) - ilog2(PCI_REBAR_MIN_SIZE)){
		return false;
	}
	return BIT(size) & sizes;
	#else
	return false;
	#endif
}


/* from ./stubs/functions/pci_rebar_size_to_bytes.c */
resource_size_t pci_rebar_size_to_bytes(int size){
	#ifdef EXSUL_PCI_SUPPORT
	return 1ULL << (size + ilog2(PCI_REBAR_MIN_SIZE));
	#else
	return 0;
	#endif
}


/* from ./stubs/functions/pci_release_regions.c */
void pci_release_regions(struct pci_dev *pci_dev){

}


/* from ./stubs/functions/pci_remove_bus.c */
void pci_remove_bus(struct pci_bus *bus){
	struct pci_ops *pci_ops = NULL;
	void (*remove_bus)(struct pci_bus *bus) = NULL;

	list_del(&bus->node);
	pci_ops = bus->ops;
	if(pci_ops != NULL){
		remove_bus = pci_ops->remove_bus;
		if (remove_bus != NULL){
			remove_bus(bus);
		}
	}
}


/* from ./stubs/functions/pci_request_regions.c */
int pci_request_regions(struct pci_dev *pci_dev, const char *name){
	int ret = 0;

	/* this function won't be used in the practice because the regions are already in the PCIe context */
	return ret;
}


/* from ./stubs/functions/pci_set_cacheline_size.c */
int pci_set_cacheline_size(struct pci_dev *pci_dev){
	int ret = 0;
	u8 cacheline_size = 0;
	u8 pci_cache_line_size = 16;

	#ifdef EXSUL_PCI_SUPPORT
	/* Validate current setting: the PCI_CACHE_LINE_SIZE must be
	   equal to or multiple of the right value. */
	pci_read_config_byte(pci_dev, PCI_CACHE_LINE_SIZE, &cacheline_size);
	if (cacheline_size >= pci_cache_line_size && (cacheline_size % pci_cache_line_size) == 0){
		return ret;
	}
	/* Write the correct value. */
	pci_write_config_byte(pci_dev, PCI_CACHE_LINE_SIZE, pci_cache_line_size);
	/* Read it back. */
	pci_read_config_byte(pci_dev, PCI_CACHE_LINE_SIZE, &cacheline_size);
	if (cacheline_size == pci_cache_line_size){
		return ret;
	}
	#endif
	ret = -EINVAL;
	return ret;
}


/* from ./stubs/functions/pci_set_master.c */
void pci_set_master(struct pci_dev *pci_dev){
	int ret = 0;
	u16 command = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pci_read_config_word(pci_dev, PCI_COMMAND, &command);
	if(ret == 0 && !(command & PCI_COMMAND_MASTER)){
		command |= PCI_COMMAND_MASTER;
		pci_write_config_word(pci_dev, PCI_COMMAND, command);
	}
	#endif
}


/* from ./stubs/functions/pci_set_mwi.c */
int pci_set_mwi(struct pci_dev *pci_dev){
	int ret = 0;

	#ifndef EXSUL_PCI_SUPPORT
	return ret;
	#else
	u16 cmd = 0;

	ret = pci_set_cacheline_size(pci_dev);
	if (ret){
		return ret;
	}
	pci_read_config_word(pci_dev, PCI_COMMAND, &cmd);
	if (!(cmd & PCI_COMMAND_INVALIDATE)) {
		cmd |= PCI_COMMAND_INVALIDATE;
		pci_write_config_word(pci_dev, PCI_COMMAND, cmd);
	}
	return ret;
	#endif
}


/* from ./stubs/functions/pci_set_pcie_reset_state.c */
int pci_set_pcie_reset_state(struct pci_dev *pci_dev, int state){
	int ret = 0;

	/* 'pcibios_set_pcie_reset_state' isn't implemented in x86, arm64 ecc.. */
	ret = -EINVAL;
	return ret;
}


/* from ./stubs/functions/pci_try_set_mwi.c */
int pci_try_set_mwi(struct pci_dev *pci_dev){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	#ifdef PCI_DISABLE_MWI
	return ret;
	#else
	ret = pci_set_mwi(pci_dev);
	return ret;
	#endif
	#endif
}


/* from ./stubs/functions/pci_unlock_rescan_remove.c */
void pci_unlock_rescan_remove(void){

}


/* from ./stubs/functions/pci_unregister_driver.c */
void pci_unregister_driver(struct pci_driver *pci_driver){
	int ret = 0;
	struct device *device = NULL;
	struct pci_dev *pci_device = NULL;
	void (LINUX_ABI *remove)(struct pci_dev *) = NULL;

	#ifdef EXSUL_PCI_SUPPORT
	if(pci_driver == NULL || pci_driver != director.bound_pci_driver){
		goto end;
	}
	remove = pci_driver->remove;
	if(remove != NULL && director.pci_device != NULL){
		remove(director.pci_device);
	}

	if(director.pci_device != NULL){
		pci_device = director.pci_device;
		if(pci_device != NULL){
			device = &pci_device->dev;
			free(device->dma_mask);
		}
		free(director.pci_device);
	}
	director.pci_device = NULL;
	director.pci_device_id = NULL;
	director.bound_pci_driver = NULL;
	vfio_close();
	#endif
	end:
}


/* from ./stubs/functions/pci_write_config_byte.c */
int pci_write_config_byte(const struct pci_dev *pci_dev, int where, u8 val){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pci_config_write(where, &val, sizeof(val));
	#endif
	return ret;
}


/* from ./stubs/functions/pci_write_config_dword.c */
int pci_write_config_dword(const struct pci_dev *pci_dev, int where, u32 val){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/pci_write_config_word.c */
int pci_write_config_word(const struct pci_dev *pci_dev, int where, u16 val){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pci_config_write(where, &val, sizeof(val));
	#endif
	return ret;
}


/* from ./stubs/functions/pcibios_resource_to_bus.c */
void pcibios_resource_to_bus(struct pci_bus *bus, struct pci_bus_region *region, struct resource *res){

}


/* from ./stubs/functions/pcie_capability_clear_and_set_dword.c */
int pcie_capability_clear_and_set_dword(struct pci_dev *pci_dev, int pos, u32 clear, u32 set){
	int ret = 0;
	u32 val = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pcie_capability_read_dword(pci_dev, pos, &val);
	if (ret){
		return ret;
	}
	val &= ~clear;
	val |= set;
	ret = pcie_capability_write_dword(pci_dev, pos, val);
	#endif
	return ret;
}


/* from ./stubs/functions/pcie_capability_clear_and_set_word_locked.c */
int pcie_capability_clear_and_set_word_locked(struct pci_dev *pci_dev, int pos, u16 clear, u16 set){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	/* using spinlocks here isn't necessary */
	ret = pcie_capability_clear_and_set_word_unlocked(pci_dev, pos, clear, set);
	#endif
	return ret;
}


/* from ./stubs/functions/pcie_capability_clear_and_set_word_unlocked.c */
int pcie_capability_clear_and_set_word_unlocked(struct pci_dev *pci_dev, int pos, u16 clear, u16 set){
	int ret = 0;
	u16 val = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = pcie_capability_read_word(pci_dev, pos, &val);
	if (ret){
		return ret;
	}
	val &= ~clear;
	val |= set;
	ret = pcie_capability_write_word(pci_dev, pos, val);
	#endif
	return ret;
}


/* from ./stubs/functions/pcie_capability_read_dword.c */
int pcie_capability_read_dword(struct pci_dev *pci_dev, int pos, u32 *val){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	*val = 0;
	if (pos & 3){
		ret = PCIBIOS_BAD_REGISTER_NUMBER;
		return ret;
	}
	ret = pcie_capability_reg_implemented(pci_dev, pos);
	if(ret) {
		ret = pci_read_config_dword(pci_dev, pci_pcie_cap(pci_dev) + pos, val);
		/*
		 * Reset *val to 0 if pci_read_config_dword() fails; it may
		 * have been written as 0xFFFFFFFF (PCI_ERROR_RESPONSE) if
		 * the config read failed on PCI.
		 */
		if (ret){
			*val = 0;
		}
		return ret;
	}

	if (pci_is_pcie(pci_dev) && pcie_downstream_port(pci_dev) && pos == PCI_EXP_SLTSTA){
		*val = PCI_EXP_SLTSTA_PDS;
	}
	#endif
	return ret;
}


/* from ./stubs/functions/pcie_capability_read_word.c */
int pcie_capability_read_word(struct pci_dev *pci_dev, int pos, u16 *val){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	*val = 0;
	if (pos & 1){
		ret = PCIBIOS_BAD_REGISTER_NUMBER;
		return ret;
	}
	ret = pcie_capability_reg_implemented(pci_dev, pos);
	if(ret) {
		ret = pci_read_config_word(pci_dev, pci_pcie_cap(pci_dev) + pos, val);
		/*
		 * Reset *val to 0 if pci_read_config_word() fails; it may
		 * have been written as 0xFFFF (PCI_ERROR_RESPONSE) if the
		 * config read failed on PCI.
		 */
		if (ret){
			*val = 0;
		}
		return ret;
	}

	/*
	 * For Functions that do not implement the Slot Capabilities,
	 * Slot Status, and Slot Control registers, these spaces must
	 * be hardwired to 0b, with the exception of the Presence Detect
	 * State bit in the Slot Status register of Downstream Ports,
	 * which must be hardwired to 1b.  (PCIe Base Spec 3.0, sec 7.8)
	 */
	if (pci_is_pcie(pci_dev) && pcie_downstream_port(pci_dev) && pos == PCI_EXP_SLTSTA){
		*val = PCI_EXP_SLTSTA_PDS;
	}
	#endif
	return ret;
}


/* from ./stubs/functions/pcie_capability_write_dword.c */
int pcie_capability_write_dword(struct pci_dev *pci_dev, int pos, u32 val){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	if (pos & 3){
		ret = PCIBIOS_BAD_REGISTER_NUMBER;
		return ret;
	}
	ret = pcie_capability_reg_implemented(pci_dev, pos);
	if(ret == 0){
		return ret;
	}
	ret = pci_write_config_dword(pci_dev, pci_pcie_cap(pci_dev) + pos, val);
	#endif
	return ret;
}


/* from ./stubs/functions/pcie_capability_write_word.c */
int pcie_capability_write_word(struct pci_dev *pci_dev, int pos, u16 val){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	if (pos & 1){
		ret = PCIBIOS_BAD_REGISTER_NUMBER;
		return ret;
	}
	ret = pcie_capability_reg_implemented(pci_dev, pos);
	if(ret == 0){
		return ret;
	}
	ret = pci_write_config_word(pci_dev, pci_pcie_cap(pci_dev) + pos, val);
	#endif
	return ret;
}


/* from ./stubs/functions/pcim_pin_device.c */
void pcim_pin_device(struct pci_dev *pci_dev){
	#ifdef EXSUL_PCI_SUPPORT
	pci_dev->pinned = true;
	#endif
}


/* from ./stubs/functions/perf_trace_buf_alloc.c */
void *perf_trace_buf_alloc(int size, void **regs, int *rctxp){
	return NULL;
}


/* from ./stubs/functions/perf_trace_buf_update.c */
void perf_trace_buf_update(void *record, u16 type){

}


/* from ./stubs/functions/phy_check_valid.c */
bool phy_check_valid(int speed, int duplex, unsigned long *features){
	/* inline 'phy_caps_valid' here */
	int capa = 0;
	struct link_capabilities {
		int speed;
		unsigned int duplex;
		__ETHTOOL_DECLARE_LINK_MODE_MASK(linkmodes);
	}link_caps[__LINK_CAPA_MAX] = {
		{ SPEED_10, DUPLEX_HALF, {0} }, /* LINK_CAPA_10HD */
		{ SPEED_10, DUPLEX_FULL, {0} }, /* LINK_CAPA_10FD */
		{ SPEED_100, DUPLEX_HALF, {0} }, /* LINK_CAPA_100HD */
		{ SPEED_100, DUPLEX_FULL, {0} }, /* LINK_CAPA_100FD */
		{ SPEED_1000, DUPLEX_HALF, {0} }, /* LINK_CAPA_1000HD */
		{ SPEED_1000, DUPLEX_FULL, {0} }, /* LINK_CAPA_1000FD */
		{ SPEED_2500, DUPLEX_FULL, {0} }, /* LINK_CAPA_2500FD */
		{ SPEED_5000, DUPLEX_FULL, {0} }, /* LINK_CAPA_5000FD */
		{ SPEED_10000, DUPLEX_FULL, {0} }, /* LINK_CAPA_10000FD */
		{ SPEED_20000, DUPLEX_FULL, {0} }, /* LINK_CAPA_20000FD */
		{ SPEED_25000, DUPLEX_FULL, {0} }, /* LINK_CAPA_25000FD */
		{ SPEED_40000, DUPLEX_FULL, {0} }, /* LINK_CAPA_40000FD */
		{ SPEED_50000, DUPLEX_FULL, {0} }, /* LINK_CAPA_50000FD */
		{ SPEED_56000, DUPLEX_FULL, {0} }, /* LINK_CAPA_56000FD */
		{ SPEED_100000, DUPLEX_FULL, {0} }, /* LINK_CAPA_100000FD */
		{ SPEED_200000, DUPLEX_FULL, {0} }, /* LINK_CAPA_200000FD */
		{ SPEED_400000, DUPLEX_FULL, {0} }, /* LINK_CAPA_400000FD */
		{ SPEED_800000, DUPLEX_FULL, {0} }, /* LINK_CAPA_800000FD */
		{ SPEED_1600000, DUPLEX_FULL, {0} }, /* LINK_CAPA_1600000FD */
	};

	capa = speed_duplex_to_capa(speed, duplex);
	if (capa < 0){
		return false;
	}
	return linkmode_intersects(link_caps[capa].linkmodes, features);
}


/* from ./stubs/functions/prepare_to_wait_event.c */
long prepare_to_wait_event(struct wait_queue_head *wq_head, struct wait_queue_entry *wq_entry, int state){
	int ret = 0;
	struct __task_struct *task_struct = NULL;

	task_struct = current;
	if (task_struct == NULL){
		ret = -ENOMEM;
		return ret;
	}

	if ((state & TASK_INTERRUPTIBLE) && atomic_load(&task_struct->should_stop)){
		ret = -ERESTART;
		return ret;
	}

	waitqueue_lock(&wq_head->lock);
	if (!wq_entry_is_linked(wq_entry)){
		list_add_tail(&wq_entry->entry, &wq_head->head);
	}
	atomic_store(&task_struct->__state, state);
	waitqueue_unlock(&wq_head->lock);
	return ret;
}


/* from ./stubs/functions/print_hex_dump.c */
void print_hex_dump(const char *level, const char *prefix_str, int prefix_type, int rowsize, int groupsize, const void *buf, size_t len, bool ascii){
	int linelen = 0;
	int remaining = 0;
	const u8 *ptr = NULL;
	unsigned char linebuf[32 * 3 + 2 + 32 + 1];

	ptr = buf;
	remaining = len;
	if (rowsize != 16 && rowsize != 32){
		rowsize = 16;
	}
	for (int i = 0; i < len; i += rowsize) {
		linelen = min(remaining, rowsize);
		remaining -= rowsize;

		hex_dump_to_buffer(ptr + i, linelen, rowsize, groupsize, linebuf, sizeof(linebuf), ascii);

		switch (prefix_type) {
		case DUMP_PREFIX_ADDRESS:
			printf("%s%s%p: %s\n",
			       level, prefix_str, ptr + i, linebuf);
			break;
		case DUMP_PREFIX_OFFSET:
			printf("%s%s%.8x: %s\n", level, prefix_str, i, linebuf);
			break;
		default:
			printf("%s%s%s\n", level, prefix_str, linebuf);
			break;
		}
	}
}


/* from ./stubs/functions/printk.c */
int printk(const char *fmt, ...){
	int ret = 0;

	va_list ap;
	va_start(ap, fmt);
	ret = vprintf(fmt, ap);
	va_end(ap);
	return ret;
}


/* from ./stubs/functions/proc_create_data.c */
void *proc_create_data(const char *name, unsigned short mode, void *parent, const void *proc_ops, void *data){
	static unsigned char proc_entry;

	return &proc_entry;
}


/* from ./stubs/functions/proc_get_parent_data.c */
void *proc_get_parent_data(void *inode){
	return NULL;
}


/* from ./stubs/functions/proc_mkdir_data.c */
void *proc_mkdir_data(const char *name, unsigned short mode, void *parent, void *data){
	static unsigned char proc_dir;

	return &proc_dir;
}


/* from ./stubs/functions/pskb_expand_head.c */
int pskb_expand_head(struct sk_buff *skb, int nhead, int ntail, int gfp_mask){
	int ret = 0;
	long off = 0;
	unsigned int osize = 0;
	unsigned int size = 0;
	u8 *data = NULL;

	osize = skb_end_offset(skb);
	if(nhead < 0 || (int64_t)osize + nhead + ntail > UINT32_MAX || (int64_t)osize + nhead + ntail < skb_tail_pointer(skb) - skb->head + nhead){
		ret = -EINVAL;
		return ret;
	}
	size = osize + nhead + ntail;
	if(skb_shared(skb)){
		ret = -ENOMEM;
		return ret;
	}
	skb_zcopy_downgrade_managed(skb);
	data = kmalloc_reserve(&size, gfp_mask, NUMA_NO_NODE, NULL);
	if (!data){
		goto nodata;
	}
	size = SKB_WITH_OVERHEAD(size);

	/* Copy only real data... and, alas, header. This should be
	 * optimized for the cases when header is void.
	 */
	memcpy(data + nhead, skb->head, skb_tail_pointer(skb) - skb->head);
	memcpy((struct skb_shared_info *)(data + size), skb_shinfo(skb), offsetof(struct skb_shared_info, frags[skb_shinfo(skb)->nr_frags]));

	/*
	 * if shinfo is shared we must drop the old head gracefully, but if it
	 * is not we can just drop the old head and let the existing refcount
	 * be since all we did is relocate the values
	 */
	off = (data + nhead) - skb->head;
	if (skb_cloned(skb)) {
		if (skb_orphan_frags(skb, gfp_mask)){
			goto nofrags;
		}
		if (skb_zcopy(skb)){
			refcount_inc(&skb_uarg(skb)->refcnt);
		}
		for (int i = 0; i < skb_shinfo(skb)->nr_frags; i++){
			skb_frag_ref(skb, i);
		}

		if (skb_has_frag_list(skb)){
			skb_clone_fraglist(skb);
		}
		if(atomic_fetch_sub_explicit(&skb_shinfo(skb)->dataref, 1, memory_order_acq_rel) == 1){
			skb_free_head(skb);
		}
	} else {
		skb_free_head(skb);
	}

	skb->head     = data;
	skb->head_frag = 0;
	skb->data    += off;

	skb_set_end_offset(skb, size);
	#ifdef NET_SKBUFF_DATA_USES_OFFSET
	off           = nhead;
	#endif
	skb->tail	      += off;
	skb_headers_offset_update(skb, nhead);
	skb->cloned   = 0;
	skb->hdr_len  = 0;
	skb->nohdr    = 0;
	atomic_store(&skb_shinfo(skb)->dataref, 1);

	if (skb->sk == NULL || skb->destructor == sock_edemux){
		skb->truesize += size - osize;
	}
	return ret;
	nofrags:
	if(data != NULL){
		kfree(data);
	}
	nodata:
	ret = -ENOMEM;
	return ret;
}


/* from ./stubs/functions/pskb_put.c */
void *pskb_put(struct sk_buff *skb, struct sk_buff *tail, int len){
	if (tail != skb) {
		skb->data_len += len;
		skb->len += len;
	}
	return skb_put(tail, len);
}


/* from ./stubs/functions/put_device.c */
void put_device(struct device *dev){
	if (dev != NULL){
		kobject_put(&dev->kobj);
	}
}


/* from ./stubs/functions/put_netmem.c */
void put_netmem(netmem_ref netmem){

}


/* from ./stubs/functions/queue_delayed_work_on.c */
int queue_delayed_work_on(int cpu, struct workqueue_struct *wq, struct delayed_work *dwork, unsigned long delay){
	int ret = 0;
	long expected = 0;
	long desired = 0;

	if (wq == NULL || dwork == NULL || dwork->work.func == NULL || (uintptr_t)dwork->work.func <= 4096){
		return ret;
	}

	if(delay == 0){
		ret = queue_work_on(cpu, wq, &dwork->work);
		return ret;
	}

	expected = atomic_load_explicit(&dwork->work.data, memory_order_acquire);
	if (expected & (WORK_STRUCT_PENDING | WORK_STRUCT_RUNNING)) {
		return 0;
	}
	desired = work_encode(wq, WORK_STRUCT_PENDING | WORK_STRUCT_DELAYED);
	ret = atomic_compare_exchange_strong_explicit(&dwork->work.data, &expected, desired, memory_order_acq_rel, memory_order_relaxed);

	if(ret == 0){
		return ret;
	}

	pthread_mutex_lock(&wq->lock);

	if (wq->stop) {
		pthread_mutex_unlock(&wq->lock);
		atomic_store_explicit(&dwork->work.data, 0, memory_order_release);
		return ret;
	}
	dwork->expires = timespec_add_ms(wq_now(wq), delay);
	delayed_list_insert_sorted(wq, dwork);
	pthread_cond_signal(&wq->cond);
	pthread_mutex_unlock(&wq->lock);
	ret = true;
	return ret;
}


/* from ./stubs/functions/queue_work_on.c */
int queue_work_on(int cpu, struct workqueue_struct *wq, struct work_struct *work){
	long state;
	pthread_attr_t attr;

	if (wq == NULL || work == NULL || work->func == NULL || (uintptr_t)work->func <= 4096){
		if (wq == NULL){
			#ifdef ENABLE_DBG_PRINT
			printf("[%s] wq is null!\n", __FUNCTION__);
			#endif
		}
		return false;
	}

	pthread_mutex_lock(&wq->lock);
	state = atomic_load_explicit(&work->data, memory_order_acquire);
	if (state & WORK_STRUCT_PENDING){
		pthread_mutex_unlock(&wq->lock);
		return false;
	}
	if (wq->stop){
		pthread_mutex_unlock(&wq->lock);
		return false;
	}

	if (wq->thread == 0) {
		pthread_attr_init(&attr);
		pthread_attr_setstacksize(&attr, 4 * 1024 * 1024);
		pthread_create(&wq->thread, &attr, worker_thread, wq);
		pthread_attr_destroy(&attr);
	}

	atomic_store_explicit(&work->data, work_encode(wq, WORK_STRUCT_PENDING | (state & WORK_STRUCT_RUNNING)), memory_order_release);
	list_add_tail(&work->entry, &wq->work_list);
	pthread_cond_signal(&wq->cond);
	pthread_mutex_unlock(&wq->lock);

	return true;

}


/* from ./stubs/functions/rb_insert_color.c */
void rb_insert_color(struct rb_node *node, struct rb_root *root){
	__rb_insert(node, root, NULL);
}


/* from ./stubs/functions/refcount_warn_saturate.c */
void refcount_warn_saturate(void *r, int t){

}


/* from ./stubs/functions/register_chrdev_region.c */
int register_chrdev_region(u32 from, unsigned count, const char *name){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/register_inet6addr_notifier.c */
int register_inet6addr_notifier(void *nb){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/register_inetaddr_notifier.c */
int register_inetaddr_notifier(void *nb){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/register_netdev.c */
int register_netdev(void *dev){
	int ret = 0;

	ret = register_netdevice(dev);
	return ret;
}


/* from ./stubs/functions/register_netdevice.c */
int register_netdevice(struct net_device *dev){
	int ret = 0;
	struct net_device_ops *ops = NULL;
	int (*ndo_init)(struct net_device *dev) = NULL;

	if(dev == NULL){
		ret = -EINVAL;
		return ret;
	}

	director.net_device = dev;
	if(((char *)&dev->name)[0] == '\0'){
		dev_alloc_name(dev, "wlan%d");
	}else if(strchr((char *)&dev->name, '%') != NULL){
		dev_alloc_name(dev, (char *)&dev->name);
	}

	ops = dev->netdev_ops;
	if(ops != NULL){
		ndo_init = ops->ndo_init;
	}
	if(ndo_init != NULL){
		ret = ndo_init(dev);
		if(ret != 0){
			return ret;
		}
	}

	set_bit(__LINK_STATE_PRESENT, &dev->state);
	dev->reg_state = NETREG_REGISTERED;
	call_netdevice_notifiers(NETDEV_POST_INIT, dev);
	call_netdevice_notifiers(NETDEV_REGISTER, dev);
	return ret;
}


/* from ./stubs/functions/register_netdevice_notifier.c */
int register_netdevice_notifier(struct notifier_block *nb){
	int ret = 0;

	if(nb == NULL){
		ret = -EINVAL;
		return ret;
	}

	for(int i = 0; i < MAX_NETDEVICE_NOTIFIERS; i++){
		if(netdevice_notifiers[i] == nb){
			return ret;
		}
	}

	for(int i = 0; i < MAX_NETDEVICE_NOTIFIERS; i++){
		if(netdevice_notifiers[i] == NULL){
			netdevice_notifiers[i] = nb;
			return ret;
		}
	}

	ret = -ENOMEM;
	return ret;
}


/* from ./stubs/functions/register_pm_notifier.c */
int register_pm_notifier(struct notifier_block *nb){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/regulatory_hint.c */
int regulatory_hint(struct wiphy *wiphy, const char *alpha2){
	int ret = 0;
	struct regulatory_request *request = NULL;

	if (!alpha2 || !wiphy){
		ret = -EINVAL;
		return ret;
	}
	wiphy->regulatory_flags &= ~REGULATORY_CUSTOM_REG;
	request = __kmalloc_large_noprof(sizeof(struct regulatory_request), GFP_KERNEL);
	if (!request){
		ret = -ENOMEM;
		return ret;
	}
	/* request->wiphy_idx = get_wiphy_idx(wiphy); */

	request->alpha2[0] = alpha2[0];
	request->alpha2[1] = alpha2[1];
	request->initiator = NL80211_REGDOM_SET_BY_DRIVER;

	/* Allow calling CRDA again */
	director.ieee80211_local->reg_crda_timeouts = 0;

	/* inline here '' */
	request->alpha2[0] = toupper(request->alpha2[0]);
	request->alpha2[1] = toupper(request->alpha2[1]);

	pthread_mutex_lock(&director.ieee80211_local->regulatory_req_mutex);
	list_add_tail(&request->list, &director.ieee80211_local->reg_requests_list);
	pthread_mutex_unlock(&director.ieee80211_local->regulatory_req_mutex);

	return ret;
}


/* from ./stubs/functions/regulatory_set_wiphy_regd_sync.c */
int regulatory_set_wiphy_regd_sync(void *wiphy, const void *regd){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/release_firmware.c */
void release_firmware(const struct firmware *fw){

	if(fw != NULL){
		if(director.firmware_ptr == fw){
			director.firmware_ptr = NULL;
		}
		if(fw->data != NULL){
			free((void *)fw->data);
		}
		free((void *)fw);
	}
}


/* from ./stubs/functions/remove_proc_entry.c */
void remove_proc_entry(const char *name, void *parent){

}


/* from ./stubs/functions/request_any_context_irq.c */
int request_any_context_irq(unsigned int irq, void *handler, unsigned long flags, const char *name, void *dev_id){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/request_firmware.c */
int request_firmware(const struct firmware **firmware_p, const char *name, void *device){
	int ret = 0;
	int fd = 0;
	int nread = 0;
	int total = 0;
	struct stat st = {};
	struct firmware *fw = NULL;
	unsigned char *buf = NULL;
	unsigned char fw_path[FW_PATH_LEN];

        if (firmware_p == NULL || name == NULL){
		ret = -EINVAL;
		return ret;
	}
	*firmware_p = NULL;
	/* for now this is a temp fix, seems that the standard snprintf crash, so I had to reimplement it in my src/main.c */
	ret = snprintf(fw_path, sizeof(fw_path), "%s%s", DEFAULT_FW_PATH, name);
	if(ret < 0 || ret >= sizeof(fw_path)){
		#ifdef ENABLE_DBG_PRINT
		printf("[!] fw path name too long!\n");
		#endif
		ret = -ENAMETOOLONG;
		return ret;
	}
	fd = open(fw_path, O_RDONLY);
	if (fd < 0){
		ret = -errno;
		return ret;
	}
	if (fstat(fd, &st) < 0) {
		ret = -errno;
		close(fd);
		return ret;
	}

	if (st.st_size <= 0) {
		close(fd);
		ret = -EINVAL;
		return ret;
	}

	fw = calloc(1, sizeof(*fw));
	if (fw == NULL) {
		close(fd);
		ret = -ENOMEM;
		return ret;
	}

	buf = malloc((size_t)st.st_size);
	if (buf == NULL) {
		free(fw);
		close(fd);
		ret = -ENOMEM;
		return ret;
	}

	while (total < st.st_size) {
		nread = read(fd, buf + total, (size_t)st.st_size - total);
		if (nread < 0) {
			ret = -errno;
			free(buf);
			free(fw);
			close(fd);
			return ret;
		}
		if (nread == 0) {
			free(buf);
			free(fw);
			close(fd);
			ret = -EIO;
			return ret;
		}
		total += (size_t)nread;
	}

        close(fd);

	fw->size = (size_t)st.st_size;
	fw->data = buf;
	fw->priv = NULL;

	director.firmware_ptr = fw;
	director.firmware_ptr->data = fw->data;
	*firmware_p = fw;
	ret = 0;
	return ret;
}


/* from ./stubs/functions/request_firmware_direct.c */
int request_firmware_direct(const struct firmware **firmware, const char *name, void *device){
	int ret = 0;

	ret = request_firmware(firmware, name, device);
	return ret;
}


/* from ./stubs/functions/rfkill_pause_polling.c */
void rfkill_pause_polling(struct rfkill *rfkill){
	struct cfg80211_registered_device *rdev = NULL;

	rdev = director.rdev;
	if (rdev->rfkill_ops.poll == NULL){
		return;
	}

	director.rfkill->polling_paused = true;
	//cancel_delayed_work_sync(&rfkill->poll_work);
}


/* from ./stubs/functions/rhashtable_free_and_destroy.c */
void rhashtable_free_and_destroy(struct rhashtable *ht, void (*free_fn)(void *ptr, void *arg), void *arg){
	struct bucket_table *tbl = NULL;
	struct bucket_table *next_tbl = NULL;

	cancel_work_sync(&ht->run_work);
	mutex_lock(&ht->mutex);
	tbl = rht_dereference(ht->tbl, ht);

	restart:
	if (free_fn) {
		for (int i = 0; i < tbl->size; i++) {
			struct rhash_head *pos, *next;

			for (pos = rht_ptr_exclusive(rht_bucket(tbl, i)),
			     next = !rht_is_a_nulls(pos) ? rht_dereference(pos->next, ht) : NULL;
			     !rht_is_a_nulls(pos);
			     pos = next,
			     next = !rht_is_a_nulls(pos) ? rht_dereference(pos->next, ht) : NULL)
				rhashtable_free_one(ht, pos, free_fn, arg);
		}
	}

	next_tbl = rht_dereference(tbl->future_tbl, ht);
	bucket_table_free(tbl);
	if (next_tbl) {
		tbl = next_tbl;
		goto restart;
	}
	mutex_unlock(&ht->mutex);
}


/* from ./stubs/functions/rhashtable_init_noprof.c */
int rhashtable_init_noprof(struct rhashtable *ht, const struct rhashtable_params *params){
	int ret = 0;
	int size = 0;
	struct bucket_table *tbl = NULL;

	if ((!params->key_len && !params->obj_hashfn) || (params->obj_hashfn && !params->obj_cmpfn)){
		ret = -EINVAL;
		return ret;
	}

	memset(ht, 0, sizeof(*ht));
	pthread_mutex_init((pthread_mutex_t *)&ht->mutex, NULL);
	memcpy(&ht->p, params, sizeof(*params));

	if (params->min_size){
		ht->p.min_size = roundup_pow_of_two(params->min_size);
	}

	/* Cap total entries at 2^31 to avoid nelems overflow. */
	ht->max_elems = 1u << 31;

	if (params->max_size) {
		ht->p.max_size = rounddown_pow_of_two(params->max_size);
		if (ht->p.max_size < ht->max_elems / 2){
			ht->max_elems = ht->p.max_size * 2;
		}
	}

	ht->p.min_size = max_t(u16, ht->p.min_size, HASH_MIN_SIZE);
	size = rounded_hashtable_size(&ht->p);
	ht->key_len = ht->p.key_len;
	if (!params->hashfn) {
		ht->p.hashfn = jhash;

		if (!(ht->key_len & (sizeof(u32) - 1))) {
			ht->key_len /= sizeof(u32);
			ht->p.hashfn = rhashtable_jhash2;
		}
	}

	/*
	 * This is api initialization and thus we need to guarantee the
	 * initial rhashtable allocation. Upon failure, retry with the
	 * smallest possible size with __GFP_NOFAIL semantics.
	 */
	tbl = bucket_table_alloc(ht, size, GFP_KERNEL);
	if (unlikely(tbl == NULL)) {
		size = max_t(u16, ht->p.min_size, HASH_MIN_SIZE);
		tbl = bucket_table_alloc(ht, size, GFP_KERNEL);
	}

	ht->nelems = 0;

	RCU_INIT_POINTER(ht->tbl, tbl);

	return 0;
}


/* from ./stubs/functions/rhltable_init_noprof.c */
int rhltable_init_noprof(struct rhltable *hlt, const struct rhashtable_params *params){
	int ret = 0;

	ret = rhashtable_init_noprof(&hlt->ht, params);
	hlt->ht.rhlist = true;
	return ret;
}


/* from ./stubs/functions/rht_bucket_nested.c */
struct rhash_lock_head __rcu **rht_bucket_nested(struct bucket_table *tbl, unsigned int hash){
	static struct rhash_lock_head __rcu *rhnull = NULL;

	if (rhnull == NULL){
		INIT_RHT_NULLS_HEAD(rhnull);
	}
	return __rht_bucket_nested(tbl, hash) ?: &rhnull;
}


/* from ./stubs/functions/round_jiffies_relative.c */
unsigned long round_jiffies_relative(unsigned long j){
	return __round_jiffies_relative(j, 0);
}


/* from ./stubs/functions/rtnl_is_locked.c */
int rtnl_is_locked(void){
	int ret = 0;

	ret = 1;
	return ret;
}


/* from ./stubs/functions/rtnl_lock.c */
void rtnl_lock(void){
	pthread_mutex_lock(&director.rtnl_mutex);
}


/* from ./stubs/functions/rtnl_unlock.c */
void rtnl_unlock(void){
	pthread_mutex_unlock(&director.rtnl_mutex);
}


/* from ./stubs/functions/sched_set_fifo_low.c */
void sched_set_fifo_low(struct __task_struct *p){

}


/* from ./stubs/functions/schedule.c */
void schedule(void){
	struct __task_struct *current_task = NULL;
	current_task = current;

	if(current_task == NULL){
		goto out;
	}

	pthread_mutex_lock(&current_task->lock);

	while (atomic_load(&current_task->__state) != TASK_RUNNING && !atomic_load(&current_task->should_stop)) {
		pthread_cond_wait(&current_task->cond, &current_task->lock);
	}

	pthread_mutex_unlock(&current_task->lock);
	out:
}


/* from ./stubs/functions/schedule_timeout.c */
long schedule_timeout(long timeout){
	int ret = 0;
	int wait_ret = 0;
	u64 deadline_ns = 0;
	u64 now_ns = 0;
	u64 remaining_ns = 0;
	struct timespec deadline = {};
	struct __task_struct *task = NULL;

	if(timeout <= 0){
		return ret;
	}
	task = current;
	if(task == NULL){
		return ret;
	}
	now_ns = nsec_now_monotonic();
	deadline_ns = now_ns + ((u64)timeout * NSEC_PER_SEC + HZ - 1) / HZ;
	deadline.tv_sec = deadline_ns / NSEC_PER_SEC;
	deadline.tv_nsec = deadline_ns % NSEC_PER_SEC;

	pthread_mutex_lock(&task->lock);
	while(atomic_load(&task->__state) != TASK_RUNNING && !atomic_load(&task->should_stop)){
		wait_ret = pthread_cond_timedwait(&task->cond, &task->lock, &deadline);
		if(wait_ret == ETIMEDOUT){
			break;
		}
	}
	pthread_mutex_unlock(&task->lock);
	if(wait_ret == ETIMEDOUT){
		return ret;
	}
	now_ns = nsec_now_monotonic();
	if(now_ns >= deadline_ns){
		return ret;
	}
	remaining_ns = deadline_ns - now_ns;
	ret = (remaining_ns * HZ + NSEC_PER_SEC - 1) / NSEC_PER_SEC;
	if(ret == 0){
		ret = 1;
	}
	return ret;
}


/* from ./stubs/functions/schedule_work.c */
bool schedule_work(struct work_struct *work){
	return queue_work_on(-1, &director.system_wq, work);
}


/* from ./stubs/functions/scnprintf.c */
int scnprintf(char *buf, size_t size, const char *fmt, ...){
	int ret = 0;
	va_list args;

	va_start(args, fmt);
	ret = vscnprintf(buf, size, fmt, args);
	va_end(args);

	return ret;
}


/* from ./stubs/functions/sdio_claim_host.c */
void sdio_claim_host(void *func){

}


/* from ./stubs/functions/sdio_claim_irq.c */
int sdio_claim_irq(void *func, void *handler){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/sdio_disable_func.c */
int sdio_disable_func(void *func){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/sdio_enable_func.c */
int sdio_enable_func(void *func){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/sdio_readl.c */
u32 sdio_readl(void *func, unsigned int addr, int *err_ret){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/sdio_readsb.c */
int sdio_readsb(void *func, void *dst, unsigned int addr, int count){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/sdio_release_host.c */
void sdio_release_host(void *func){

}


/* from ./stubs/functions/sdio_release_irq.c */
int sdio_release_irq(void *func){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/sdio_set_block_size.c */
int sdio_set_block_size(void *func, unsigned blksz){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/sdio_writel.c */
void sdio_writel(void *func, u32 b, unsigned int addr, int *err_ret){

}


/* from ./stubs/functions/sdio_writesb.c */
int sdio_writesb(void *func, unsigned int addr, void *src, int count){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/send_sig.c */
int send_sig(int sig, struct task_struct *task_struct, int priv){
	int ret = 0;
	struct __task_struct *task = NULL;

	if(task_struct == NULL){
		ret = -EINVAL;
		return ret;
	}
	task = (struct __task_struct *)task_struct;
	if(sig == SIGTERM || sig == SIGKILL || sig == SIGINT){
		atomic_store(&task->should_stop, true);
		wake_up_process(task);
	}
	return ret;
}


/* from ./stubs/functions/seq_lseek.c */
long long seq_lseek(void *file, long long offset, int whence){
	return offset;
}


/* from ./stubs/functions/seq_open.c */
int seq_open(void *file, const struct seq_operations *op){
	int ret = 0;
	struct seq_file *p = NULL;

	if (p == NULL){
		ret = -ENOMEM;
		return ret;
	}

	return ret;
}


/* from ./stubs/functions/seq_open_private.c */
int seq_open_private(struct file *filp, const struct seq_operations *ops, int psize){
	int ret = 0;

	ret = __seq_open_private(filp, ops, psize) ? 0 : -ENOMEM;
	return ret;
}


/* from ./stubs/functions/seq_pad.c */
void seq_pad(struct seq_file *m, char c){
	int size = m->pad_until - m->count;

	if (size > 0) {
		if (size + m->count > m->size) {
			m->count = m->size;
			return;
		}
		memset(m->buf + m->count, ' ', size);
		m->count += size;
	}
	if (c){
		seq_putc(m, c);
	}
}


/* from ./stubs/functions/seq_printf.c */
void seq_printf(struct seq_file *m, const char *f, ...){
	va_list args;

	va_start(args, f);
	seq_vprintf(m, f, args);
	va_end(args);
}


/* from ./stubs/functions/seq_putc.c */
void seq_putc(struct seq_file *m, char c){
	if (m->count >= m->size){
		goto end;
	}
	m->buf[m->count++] = c;
	end:
}


/* from ./stubs/functions/seq_read.c */
ssize_t seq_read(void *file, char *buf, size_t size, long long *ppos){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/seq_release.c */
int seq_release(void *inode, void *file){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/seq_vprintf.c */
void seq_vprintf(struct seq_file *m, const char *f, va_list args){
	int len = 0;

	if (m->count < m->size) {
		len = vsnprintf(m->buf + m->count, m->size - m->count, f, args);
		if (m->count + len < m->size) {
			m->count += len;
			goto end;
		}
	}
	m->count = m->size;
	end:
}



/* from ./stubs/functions/seq_write.c */
int seq_write(struct seq_file *seq, const void *data, size_t len){
	int ret = 0;

	if (seq->count + len < seq->size) {
		memcpy(seq->buf + seq->count, data, len);
		seq->count += len;
		return ret;
	}
	seq->count = seq->size;
	ret = -EIO;
	return ret;
}


/* from ./stubs/functions/shash_no_setkey.c */
int shash_no_setkey(struct crypto_shash *tfm, const u8 *key, unsigned int keylen){
	int ret = 0;

	ret = -ENOSYS;
	return ret;
}


/* from ./stubs/functions/simple_read_from_buffer.c */
int simple_read_from_buffer(void __user *to, size_t count, loff_t *ppos, const void *from, size_t available){
	int ret = 0;
	loff_t pos = *ppos;

	if (pos < 0){
		ret = -EINVAL;
		return ret;
	}
	if (pos >= available || !count){
		return ret;
	}
	if (count > available - pos){
		count = available - pos;
	}
	ret = copy_to_user(to, from + pos, count);
	if (ret == count){
		ret = -EFAULT;
		return ret;
	}
	count -= ret;
	*ppos = pos + count;
	return count;
}


/* from ./stubs/functions/simple_strtoul.c */
unsigned long simple_strtoul(const char *cp, char **endp, unsigned int base){
	return strtoul(cp, endp, base);
}


/* from ./stubs/functions/simple_write_to_buffer.c */
int simple_write_to_buffer(void *to, size_t available, loff_t *ppos, const void __user *from, size_t count){
	int ret = 0;
	loff_t pos = *ppos;

	if (pos < 0){
		ret = -EINVAL;
		return ret;
	}
	if (pos >= available || !count){
		return ret;
	}
	if (count > available - pos){
		count = available - pos;
	}
	ret = copy_from_user(to + pos, from, count);
	if (ret == count){
		ret = -EFAULT;
		return ret;
	}
	count -= ret;
	*ppos = pos + count;
	return count;
}


/* from ./stubs/functions/single_open.c */
int single_open(void *file, int (*show)(void *, void *), void *data){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/single_open_size.c */
int single_open_size(void *file, int (*show)(void *, void *), void *data, size_t size){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/single_release.c */
int single_release(void *inode, void *file){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/sized_strscpy.c */
ssize_t sized_strscpy(char *dest, const char *src, size_t count){
	int ret = 0;
	size_t len = 0;

	if(count == 0){
		ret = -E2BIG;
		return ret;
	}
	len = strnlen(src, count);
	if(len == count){
		memcpy(dest, src, count - 1);
		dest[count - 1] = 0;
		ret = -E2BIG;
		return ret;
	}
	memcpy(dest, src, len + 1);
	return (ssize_t)len;
}


/* from ./stubs/functions/sk_free.c */
void sk_free(struct sock *sock){
	/*
	 * We subtract one from sk_wmem_alloc and can know if
	 * some packets are still in some tx queue.
	 * If not null, sock_wfree() will call __sk_free(sk) later
	 */
	if (refcount_dec_and_test(&sock->sk_wmem_alloc)){
		//__sk_free(sock);
		free(sock);
	}

}


/* from ./stubs/functions/sk_skb_reason_drop.c */
void sk_skb_reason_drop(struct sock *sk, struct sk_buff *skb, int reason){
	/* Must check the refcount before freeing. The inline __sk_skb_reason_drop
	 * in skb.h does this, but this exported stub was missing it, causing
	 * use-after-free when skb->users > 1. */
	if (!skb_unref(skb)){
		goto end;
	}
	__kfree_skb(skb);
	end:
}


/* from ./stubs/functions/skb_add_rx_frag_netmem.c */
void skb_add_rx_frag_netmem(struct sk_buff *skb, int i, netmem_ref netmem, int off, int size, unsigned int truesize){
	skb_fill_netmem_desc(skb, i, netmem, off, size);
	skb->len += size;
	skb->data_len += size;
	skb->truesize += truesize;
}


/* from ./stubs/functions/skb_append.c */
void skb_append(struct sk_buff *old, struct sk_buff *newsk, struct sk_buff_head *list){
	pthread_mutex_lock(&director.skb_queue_lock);
	__skb_queue_after(list, old, newsk);
	pthread_mutex_unlock(&director.skb_queue_lock);
}


/* from ./stubs/functions/skb_clone.c */
struct sk_buff *skb_clone(struct sk_buff *skb, int gfp_mask){
	struct sk_buff *n = NULL;

	if (skb_orphan_frags(skb, gfp_mask)){
		return NULL;
	}

	if (skb->fclone == SKB_FCLONE_ORIG) {
		n = __kmalloc_large_noprof(SK_BUFF_STRUCT_SIZE, gfp_mask);
		if (n == NULL){
			return NULL;
		}
		n->fclone = SKB_FCLONE_CLONE;
	} else {
		n = __kmalloc_large_noprof(SK_BUFF_STRUCT_SIZE, gfp_mask);
		if (n == NULL){
			return NULL;
		}
		n->fclone = SKB_FCLONE_UNAVAILABLE;
	}

	return __skb_clone(n, skb);
}


/* from ./stubs/functions/skb_clone_sk.c */
struct sk_buff *skb_clone_sk(struct sk_buff *skb){
	struct sk_buff *clone = NULL;

	clone = skb_clone(skb, GFP_ATOMIC);
	if(clone == NULL){
		return NULL;
	}
	clone->destructor = sock_efree;
	return clone;
}


/* from ./stubs/functions/skb_coalesce_rx_frag.c */
void skb_coalesce_rx_frag(struct sk_buff *skb, int i, int size, unsigned int truesize){
	skb_frag_t *frag = &skb_shinfo(skb)->frags[i];

	skb_frag_size_add(frag, size);
	skb->len += size;
	skb->data_len += size;
	skb->truesize += truesize;
}


/* from ./stubs/functions/skb_copy.c */
struct sk_buff *skb_copy(const struct sk_buff *skb, int gfp_mask){
	unsigned int tail_off = 0;
	unsigned int headroom = 0;
	unsigned int data_capacity = 0;
	struct sk_buff *copied_skb = NULL;

	if (skb == NULL){
		return NULL;
	}

	if (!skb_frags_readable(skb)){
		return NULL;
	}

	if (skb->data_len != 0 || skb_is_nonlinear(skb)){
		return NULL;
	}

	headroom      = skb_headroom(skb);
	data_capacity = skb_end_offset(skb);
	tail_off      = skb_tail_offset(skb);

	/* always ignore the last argument of '__alloc_skb' */
	copied_skb = __alloc_skb(data_capacity, gfp_mask, skb_alloc_rx_flag(skb), 0);
	if (copied_skb == NULL){
		return NULL;
	}
	memcpy(copied_skb->head, skb->head, tail_off);
	copied_skb->data = copied_skb->head + headroom;
	skb_set_tail_offset(copied_skb, tail_off);
	copied_skb->len      = skb->len;
	copied_skb->data_len = 0;
	skb_copy_header(copied_skb, skb);
	copied_skb->cloned = 0;
	copied_skb->nohdr = 0;

	return copied_skb;
}


/* from ./stubs/functions/skb_copy_bits.c */
int skb_copy_bits(const struct sk_buff *skb, int offset, void *to, int len){
	int ret = 0;
	int copy = 0;
	int headlen = 0;

	headlen = skb->len - skb->data_len;
	if (offset < 0 || len < 0 || offset + len > skb->len){
		ret = -EFAULT;
		return ret;
	}
	if (offset < headlen) {
		copy = headlen - offset;
		if (copy > len){
			copy = len;
		}
		memcpy(to, skb->data + offset, copy);
		len    -= copy;
		offset  = 0;
		to      = (char *)(to + copy);
	}else{
		offset -= headlen;
	}

	if (len){
		ret = -EFAULT;
		return ret;
	}
	return ret;
}


/* from ./stubs/functions/skb_copy_header.c */
void skb_copy_header(struct sk_buff *new, const struct sk_buff *old){
	__copy_skb_header(new, old);

	skb_shinfo(new)->gso_size = skb_shinfo(old)->gso_size;
	skb_shinfo(new)->gso_segs = skb_shinfo(old)->gso_segs;
	skb_shinfo(new)->gso_type = skb_shinfo(old)->gso_type;
}


/* from ./stubs/functions/skb_copy_ubufs.c */
int skb_copy_ubufs(struct sk_buff *skb, int gfp_mask){
	int ret = 0;
	unsigned int old_len = 0;
	unsigned int nr_frags = 0;
	unsigned int extra_tail = 0;
	unsigned int linearized_len = 0;
	unsigned char *dst = NULL;
	struct skb_shared_info *shinfo = NULL;

	if (skb == NULL){
		ret = -EINVAL;
		return ret;
	}

	if (skb_shared(skb) || skb_unclone(skb, gfp_mask)){
		ret = -EINVAL;
		return ret;
	}

	if (!skb_frags_readable(skb)){
		ret = -EFAULT;
		return ret;
	}

	shinfo = skb_shinfo(skb);
	nr_frags = shinfo->nr_frags;

	if (skb_has_frag_list(skb)){
		ret = -EOPNOTSUPP;
		return ret;
	}

	linearized_len = skb->data_len;
	if (nr_frags == 0 || linearized_len == 0){
		goto release;
	}

	extra_tail = 0;

	if (skb_tailroom(skb) < linearized_len){
		extra_tail = linearized_len - skb_tailroom(skb);
	}

	if (extra_tail) {
		ret = pskb_expand_head(skb, 0, extra_tail, gfp_mask);
		if (ret){
			return ret;
		}
	}

	shinfo = skb_shinfo(skb);
	dst = skb_tail_pointer(skb);
	old_len = skb->len;

	skb_put(skb, linearized_len);
	skb->len = old_len;
	skb->data_len = 0;

	memset(shinfo->frags, 0, sizeof(shinfo->frags));
	shinfo->nr_frags = 0;

	release:
	skb_zcopy_clear(skb, false);
	return ret;
}


/* from ./stubs/functions/skb_dequeue.c */
struct sk_buff *skb_dequeue(struct sk_buff_head *list){
	struct sk_buff *result = NULL;

	pthread_mutex_lock(&director.skb_queue_lock);
	result = __skb_dequeue(list);
	pthread_mutex_unlock(&director.skb_queue_lock);
	return result;
}


/* from ./stubs/functions/skb_dequeue_tail.c */
struct sk_buff *skb_dequeue_tail(struct sk_buff_head *list){
	struct sk_buff *result = NULL;

	pthread_mutex_lock(&director.skb_queue_lock);
	result = __skb_dequeue_tail(list);
	pthread_mutex_unlock(&director.skb_queue_lock);
	return result;
}


/* from ./stubs/functions/skb_frag_unref.c */
void skb_frag_unref(struct sk_buff *skb, int f){
	/* do nothing */
}


/* from ./stubs/functions/skb_headers_offset_update.c */
void skb_headers_offset_update(struct sk_buff *skb, int off){
	/* Only adjust this if it actually is csum_start rather than csum */
	if (skb->ip_summed == CHECKSUM_PARTIAL){
		skb->csum_start += off;
	}
	/* {transport,network,mac}_header and tail are relative to skb->head */
	skb->transport_header += off;
	skb->network_header   += off;
	if (skb_mac_header_was_set(skb)){
		skb->mac_header += off;
	}
	skb->inner_transport_header += off;
	skb->inner_network_header += off;
	skb->inner_mac_header += off;
}


/* from ./stubs/functions/skb_linearize.c */
int skb_linearize(struct sk_buff *skb){
	int ret = 0;
	if (skb->data_len == 0){
		return ret;
	}
	ret = __pskb_pull_tail(skb, skb->data_len) ? 0 : -ENOMEM;
	return ret;
}


/* from ./stubs/functions/skb_partial_csum_set.c */
bool skb_partial_csum_set(struct sk_buff *skb, u16 start, u16 off){
	u32 csum_end = 0;
	u32 csum_start = 0;

	csum_end = (u32)start + (u32)off + sizeof(__sum16);
	csum_start = (skb->data - skb->head) + (u32)start;

	if (unlikely(csum_start >= (u16)~0U || csum_end > (skb->len - skb->data_len))) {
		return false;
	}
	skb->ip_summed = CHECKSUM_PARTIAL;
	skb->csum_start = csum_start;
	skb->csum_offset = off;
	skb->transport_header = csum_start;
	return true;
}


/* from ./stubs/functions/skb_prepare_seq_read.c */
void skb_prepare_seq_read(struct sk_buff *skb, unsigned int from, unsigned int to, struct skb_seq_state *st){
	st->lower_offset = from;
	st->upper_offset = to;
	st->root_skb = st->cur_skb = skb;
	st->frag_idx = st->stepped_offset = 0;
	st->frag_data = NULL;
	st->frag_off = 0;
}


/* from ./stubs/functions/skb_pull.c */
void *skb_pull(struct sk_buff *skb, unsigned int len){
	return skb_pull_inline(skb, len);
}


/* from ./stubs/functions/skb_pull_data.c */
void *skb_pull_data(struct sk_buff *skb, size_t len){
	void *data = NULL;

	data = skb->data;
	if (skb->len < len){
		return NULL;
	}

	skb_pull(skb, len);
	return data;
}


/* from ./stubs/functions/skb_push.c */
void *skb_push(struct sk_buff *skb, unsigned int len){
	skb->data -= len;
	skb->len  += len;

	if (unlikely(skb->data < skb->head)){
		skb_under_panic(skb, len, __builtin_return_address(0));
	}

	return skb->data;
}


/* from ./stubs/functions/skb_put.c */
void *skb_put(struct sk_buff *skb, unsigned int len){
	void *tmp = NULL;

	tmp = skb_tail_pointer(skb);
	if(skb_is_nonlinear(skb)){

	}
	skb->tail += len;
	skb->len  += len;
	if (unlikely(skb->tail > skb->end)){
		skb_over_panic(skb, len, __builtin_return_address(0));
	}
	return tmp;
}


/* from ./stubs/functions/skb_queue_purge_reason.c */
void skb_queue_purge_reason(struct sk_buff_head *list, int reason){
	struct sk_buff_head tmp = {};

	if (skb_queue_empty_lockless(list)){
		return;
	}
	__skb_queue_head_init(&tmp);
	pthread_mutex_lock(&director.skb_queue_lock);
	skb_queue_splice_init(list, &tmp);
	pthread_mutex_unlock(&director.skb_queue_lock);
	__skb_queue_purge_reason(&tmp, reason);
}


/* from ./stubs/functions/skb_queue_tail.c */
void skb_queue_tail(struct sk_buff_head *list, struct sk_buff *newsk){
	pthread_mutex_lock(&director.skb_queue_lock);
	__skb_queue_tail(list, newsk);
	pthread_mutex_unlock(&director.skb_queue_lock);
}


/* from ./stubs/functions/skb_realloc_headroom.c */
struct sk_buff *skb_realloc_headroom(struct sk_buff *skb, unsigned int headroom){
	int delta = 0;
	struct sk_buff *skb2 = NULL;

	delta = headroom - skb_headroom(skb);

	if (delta <= 0){
		skb2 = pskb_copy(skb, GFP_ATOMIC);
	}else {
		skb2 = skb_clone(skb, GFP_ATOMIC);
		if (skb2 && pskb_expand_head(skb2, SKB_DATA_ALIGN(delta), 0, GFP_ATOMIC)) {
			kfree_skb(skb2);
			skb2 = NULL;
		}
	}
	return skb2;
}


/* from ./stubs/functions/skb_to_sgvec.c */
int skb_to_sgvec(struct sk_buff *skb, struct scatterlist *sg, int offset, int len){
	int ret = 0;
	int nsg = 0;

	nsg = __skb_to_sgvec(skb, sg, offset, len, 0);
	if (nsg <= 0){
		ret = nsg;
		return ret;
	}
	/* sg_mark_end(&sg[nsg - 1]); */
	ret = nsg;
	return ret;
}


/* from ./stubs/functions/skb_to_sgvec_nomark.c */
int skb_to_sgvec_nomark(struct sk_buff *skb, struct scatterlist *sg, int offset, int len){
	int ret = 0;

	ret = __skb_to_sgvec(skb, sg, offset, len, 0);
	return ret;
}


/* from ./stubs/functions/skb_trim.c */
void skb_trim(struct sk_buff *skb, unsigned int len){
	if (skb->len > len){
		__skb_trim(skb, len);
	}
}


/* from ./stubs/functions/skb_unlink.c */
void skb_unlink(struct sk_buff *skb, struct sk_buff_head *list){
	pthread_mutex_lock(&director.skb_queue_lock);
	__skb_unlink(skb, list);
	pthread_mutex_unlock(&director.skb_queue_lock);
}


/* from ./stubs/functions/skb_zerocopy_headlen.c */
unsigned int skb_zerocopy_headlen(const struct sk_buff *from){
	unsigned int hlen = 0;

	if (!from->head_frag || skb_headlen(from) < L1_CACHE_BYTES || skb_shinfo(from)->nr_frags >= MAX_SKB_FRAGS) {
		hlen = skb_headlen(from);
		if (hlen == 0){
			hlen = from->len;
		}
	}

	if (skb_has_frag_list(from)){
		hlen = from->len;
	}
	return hlen;
}


/* from ./stubs/functions/skip_spaces.c */
char *skip_spaces(const char *str){
	while (isspace(*str)){
		++str;
	}
	return (char *)str;
}


/* from ./stubs/functions/sock_edemux.c */
void sock_edemux(struct sk_buff *skb){
	sock_gen_put(skb->sk);
}


/* from ./stubs/functions/sock_efree.c */
void sock_efree(struct sk_buff *skb){

}


/* from ./stubs/functions/sock_gen_put.c */
void sock_gen_put(struct sock *sock){
	if(sock != NULL){
		if (!refcount_dec_and_test(&sock->sk_refcnt)){
			return;
		}
		sk_free(sock);
	}
}


/* from ./stubs/functions/sort.c */
void sort(void *base, size_t num, size_t size, cmp_func_t cmp_func, swap_func_t swap_func){
	qsort(base, num, size, cmp_func);
}


/* from ./stubs/functions/sort_nonatomic.c */
void sort_nonatomic(void *base, size_t num, size_t size, cmp_func_t cmp_func, swap_func_t swap_func){
	struct wrapper {
		cmp_func_t cmp;
		swap_func_t swap;
	} w = {
		.cmp  = cmp_func,
		.swap = swap_func,
	};

	return __sort_r(base, num, size, _CMP_WRAPPER, SWAP_WRAPPER, &w, true);
}


/* from ./stubs/functions/sort_r.c */
void sort_r(void *base, size_t num, size_t size, cmp_r_func_t cmp_func, swap_r_func_t swap_func, const void *priv){
	__sort_r(base, num, size, cmp_func, swap_func, priv, false);
}


/* from ./stubs/functions/sort_r_nonatomic.c */
void sort_r_nonatomic(void *base, size_t num, size_t size, cmp_r_func_t cmp_func, swap_r_func_t swap_func, const void *priv){
	__sort_r(base, num, size, cmp_func, swap_func, priv, true);
}


/* from ./stubs/functions/stpcpy.c */
char *stpcpy(char *dest, const char *src){
	while ((*dest++ = *src++) != '\0'){
		/* nothing */;
	}
	return --dest;
}


/* from ./stubs/functions/strcat.c */
char *strcat(char *dest, const char *src){
	char *tmp = dest;

	while (*dest){
		dest++;
	}
	while ((*dest++ = *src++) != '\0'){
		;
	}
	return tmp;
}


/* from ./stubs/functions/strchr.c */
char *strchr(const char *s, int c){
	for (; *s != (char)c; ++s){
		if (*s == '\0'){
			return NULL;
		}
	}
	return (char *)s;
}


/* from ./stubs/functions/strchrnul.c */
char *strchrnul(const char *s, int c){
	while (*s && *s != (char)c){
		s++;
	}
	return (char *)s;
}


/* from ./stubs/functions/strcmp.c */
int strcmp(const char *cs, const char *ct){
	unsigned char c1 = 0;
	unsigned char c2 = 0;

	while (1) {
		c1 = *cs++;
		c2 = *ct++;
		if (c1 != c2){
			return c1 < c2 ? -1 : 1;
		}
		if (!c1){
			break;
		}
	}
	return 0;
}


/* from ./stubs/functions/strcpy.c */
char *strcpy(char *dest, const char *src){
	char *tmp = NULL;

	tmp = dest;
	while ((*dest++ = *src++) != '\0'){
		/* nothing */;
	}
	return tmp;
}


/* from ./stubs/functions/strcspn.c */
size_t strcspn(const char *s, const char *reject){
	const char *p = NULL;

	for (p = s; *p != '\0'; ++p) {
		if (strchr(reject, *p)){
			break;
		}
	}
	return p - s;
}


/* from ./stubs/functions/strim.c */
char *strim(char *s){
	size_t size = 0;
	char *end = NULL;

	#ifdef ENABLE_UNWIND_DEBUGGING
        #define _U                              0x01    /* upper */
        #define _L                              0x02    /* lower */
        #define _D                              0x04    /* digit */
        #define _C                              0x08    /* cntrl */
        #define _P                              0x10    /* punct */
        #define _S                              0x20    /* white space (space/lf/tab) */
        #define _X                              0x40    /* hex digit */
        #define _SP                             0x80    /* hard space (0x20) */
        #endif

	size = strlen(s);
	if (!size){
		return s;
	}

	end = s + size - 1;
	while (end >= s && isspace(*end)){
		end--;
	}
	*(end + 1) = '\0';

	return skip_spaces(s);
}


/* from ./stubs/functions/strlcat.c */
size_t strlcat(char *dest, const char *src, size_t count){
	int res = 0;
	int len = 0;
	int dsize = 0;

	len = strlen(src);
	dsize = strlen(dest);
	res = dsize + len;
	dest += dsize;
	count -= dsize;
	if (len >= count){
		len = count-1;
	}
	memcpy(dest, src, len);
	dest[len] = 0;
	return res;
}


/* from ./stubs/functions/strlen.c */
size_t strlen(const char *s){
	const char *sc = s;

	while (*sc != '\0'){
		++sc;
	}
	return sc - s;
}


/* from ./stubs/functions/strncat.c */
char *strncat(char *dest, const char *src, size_t count){
	char *tmp = dest;

	if (count) {
		while (*dest){
			dest++;
		}
		while ((*dest++ = *src++) != 0) {
			if (--count == 0) {
				*dest = '\0';
				break;
			}
		}
	}
	return tmp;
}


/* from ./stubs/functions/strnchr.c */
char *strnchr(const char *s, size_t count, int c){
	while (count--) {
		if (*s == (char)c){
			return (char *)s;
		}
		if (*s++ == '\0'){
			break;
		}
	}
	return NULL;
}


/* from ./stubs/functions/strncmp.c */
int strncmp(const char *cs, const char *ct, size_t count){
	int ret = 0;
	unsigned char c1 = 0;
	unsigned char c2 = 0;

	while (count) {
		c1 = *cs++;
		c2 = *ct++;
		if (c1 != c2){
			return c1 < c2 ? -1 : 1;
		}
		if (!c1){
			break;
		}
		count--;
	}
	return ret;
}


/* from ./stubs/functions/strncpy.c */
char *strncpy(char *s1, const char *s2, size_t n){
	int size = 0;

	size = strnlen(s2, n);
	if (size != n){
		memset(s1 + size, '\0', n - size);
	}
	return memcpy(s1, s2, size);
}


/* from ./stubs/functions/strnlen.c */
size_t strnlen(const char *s, size_t count){
	const char *sc = NULL;

	for (sc = s; count-- && *sc != '\0'; ++sc){
		/* nothing */;
	}
	return sc - s;
}


/* from ./stubs/functions/strnstr.c */
char *strnstr(const char *s1, const char *s2, size_t len){
	size_t l2 = 0;

	l2 = strlen(s2);
	if (!l2){
		return (char *)s1;
	}
	while (len >= l2) {
		len--;
		if (!memcmp(s1, s2, l2)){
			return (char *)s1;
		}
		s1++;
	}
	return NULL;
}


/* from ./stubs/functions/strpbrk.c */
char *strpbrk(const char *cs, const char *ct){
	const char *sc = NULL;

	for (sc = cs; *sc != '\0'; ++sc) {
		if (strchr(ct, *sc)){
			return (char *)sc;
		}
	}
	return NULL;
}


/* from ./stubs/functions/strrchr.c */
char *strrchr(const char *s, int c){
	const char *last = NULL;
	do {
		if (*s == (char)c){
			last = s;
		}
	} while (*s++);
	return (char *)last;
}


/* from ./stubs/functions/strreplace.c */
char *strreplace(char *str, char old, char new){
	char *s = str;

	for (; *s; ++s){
		if (*s == old){
			*s = new;
		}
	}
	return str;
}


/* from ./stubs/functions/strsep.c */
char *strsep(char **s, const char *ct){
	char *end = NULL;
	char *sbegin = NULL;

	sbegin = *s;
	if (sbegin == NULL){
		return NULL;
	}
	end = strpbrk(sbegin, ct);
	if (end){
		*end++ = '\0';
	}
	*s = end;
	return sbegin;
}


/* from ./stubs/functions/strspn.c */
size_t strspn(const char *s, const char *accept){
	const char *p = NULL;

	for (p = s; *p != '\0'; ++p) {
		if (!strchr(accept, *p)){
			break;
		}
	}
	return p - s;
}


/* from ./stubs/functions/strstr.c */
char *strstr(const char *s1, const char *s2){
	size_t l1 = 0;
	size_t l2 = 0;

	l2 = strlen(s2);
	if (!l2){
		return (char *)s1;
	}
	l1 = strlen(s1);
	while (l1 >= l2) {
		l1--;
		if (!memcmp(s1, s2, l2)){
			return (char *)s1;
		}
		s1++;
	}
	return NULL;
}


/* from ./stubs/functions/synchronize_net.c */
void synchronize_net(void){

}


/* from ./stubs/functions/synchronize_rcu.c */
void synchronize_rcu(void){

}


/* from ./stubs/functions/sysfs_streq.c */
bool sysfs_streq(const char *s1, const char *s2){
	while (*s1 && *s1 == *s2) {
		s1++;
		s2++;
	}

	if (*s1 == *s2){
		return true;
	}
	if (!*s1 && *s2 == '\n' && !s2[1]){
		return true;
	}
	if (*s1 == '\n' && !s1[1] && !*s2){
		return true;
	}
	return false;
}


/* from ./stubs/functions/tasklet_init.c */
void tasklet_init(struct tasklet_struct *tasklet, void (*func)(unsigned long), unsigned long data){
	struct tasklet_runtime_state *state = NULL;

	if(func == NULL || tasklet == NULL){
		goto end;
	}
	tasklet->next = NULL;
	tasklet->state = 0;
	tasklet_count_set(tasklet, 0);

	state = tasklet_runtime_get(tasklet, true);
	if (state != NULL) {
		atomic_store_explicit(&state->queued, false, memory_order_release);
		atomic_store_explicit(&state->dispatch_refs, 0, memory_order_release);
		atomic_store_explicit(&state->priority, TASKLET_PRIO_NORMAL, memory_order_release);
	}

	tasklet->func = func;
	tasklet->use_callback = false;
	tasklet->data = data;
	end:
}


/* from ./stubs/functions/tasklet_kill.c */
void tasklet_kill(struct tasklet_struct *tasklet){
	struct tasklet_runtime_state *state = NULL;

	if (tasklet == NULL){
		goto end;
	}

	state = tasklet_runtime_get(tasklet, true);
	tasklet_set_state(tasklet, TASKLET_STATE_KILL);
	tasklet_sync_init();
	pthread_mutex_lock(&director.tasklet_lock);
	tasklet_head_remove(&director.tasklet_high_priority, tasklet);
	tasklet_head_remove(&director.tasklet_normal_priority, tasklet);
	if (state != NULL) {
		atomic_store_explicit(&state->queued, false, memory_order_release);
	}
	tasklet_clear_state(tasklet, TASKLET_STATE_SCHED);
	pthread_mutex_unlock(&director.tasklet_lock);

	if (state != NULL) {
		pthread_mutex_lock(&state->wait_lock);
		while (tasklet_test_state(tasklet, TASKLET_STATE_RUN) || atomic_load_explicit(&state->dispatch_refs, memory_order_acquire) != 0){
			pthread_cond_wait(&state->wait_cond, &state->wait_lock);
		}
		pthread_mutex_unlock(&state->wait_lock);
		tasklet_runtime_remove(tasklet);
	}
	end:
}


/* from ./stubs/functions/tasklet_setup.c */
void tasklet_setup(struct tasklet_struct *tasklet, void (*callback)(struct tasklet_struct *)){
	struct tasklet_runtime_state *state = NULL;

	if(callback == NULL || tasklet == NULL){
		goto end;
	}
	tasklet->next = NULL;
	tasklet->state = 0;
	tasklet_count_set(tasklet, 0);

	state = tasklet_runtime_get(tasklet, true);
	if (state != NULL) {
		atomic_store_explicit(&state->queued, false, memory_order_release);
		atomic_store_explicit(&state->dispatch_refs, 0, memory_order_release);
		atomic_store_explicit(&state->priority, TASKLET_PRIO_NORMAL, memory_order_release);
	}
	tasklet->callback = callback;
	tasklet->use_callback = true;
	tasklet->data = 0;
	end:
}


/* from ./stubs/functions/tasklet_unlock_spin_wait.c */
void tasklet_unlock_spin_wait(struct tasklet_struct *tasklet){
	while (test_bit(TASKLET_STATE_RUN, &(tasklet)->state)) {
		asm("nop");
	}
}


/* from ./stubs/functions/timer_del.c */
int timer_del(struct timer_list *timer){
        int was_pending = 0;
        struct hlist_node *next = NULL;
        struct hlist_node **pprev = NULL;

        pthread_mutex_lock(&director.timer_lock);

        if (timer->entry.pprev != NULL) {
                was_pending = 1;
                next  = timer->entry.next;
                pprev = timer->entry.pprev;
                *pprev = next;
                if (next != NULL){
                        next->pprev = pprev;
                }
                timer->entry.next  = NULL;
                timer->entry.pprev = NULL;
                pthread_cond_signal(&director.timer_cond);
        }

        pthread_mutex_unlock(&director.timer_lock);
        return was_pending;
}


/* from ./stubs/functions/timer_delete_sync.c */
int timer_delete_sync(struct timer_list *timer){
	int ret = 0;

	ret = __timer_delete_sync(timer, false);
	return ret;
}


/* from ./stubs/functions/timer_init_key.c */
void timer_init_key(struct timer_list *timer, void (*func)(struct timer_list *), unsigned int flags, const char *name, struct lock_class_key *key){
	/* inline 'do_init_timer' here */
	timer->entry.pprev = NULL;
	timer->function = func;
	if (flags & ~TIMER_INIT_FLAGS){
		flags &= TIMER_INIT_FLAGS;
	}
	timer->flags = flags;
}


/* from ./stubs/functions/timer_shutdown.c */
int timer_shutdown(struct timer_list *timer){
	int ret = 0;

	/* the issue with this function is that in time.h there is a different function with the same exact name ('timer_shutdown'),
	 * as a fix, I will include the relocation handling for this function directly in 'src/main.c'
	 */
	ret = __timer_delete(timer, true);
	return ret;
}


/* from ./stubs/functions/trace_event_buffer_commit.c */
void trace_event_buffer_commit(void *none){
	/* do not even implement this function */
}


/* from ./stubs/functions/trace_event_ignore_this_pid.c */
bool trace_event_ignore_this_pid(void *trace_file){
	return false;
}


/* from ./stubs/functions/trace_event_printf.c */
void trace_event_printf(void *iter, const char *fmt, ...){

}


/* from ./stubs/functions/trace_event_raw_init.c */
int trace_event_raw_init(void *call){
	int ret = 0;

	return ret;
}



/* from ./stubs/functions/trace_event_reg.c */
int trace_event_reg(void *call, int type, void *data){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/trace_handle_return.c */
int trace_handle_return(void *s){

}


/* from ./stubs/functions/trace_output_call.c */
int trace_output_call(void *iter, char *name, char *fmt, ...){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/trace_raw_output_prep.c */
int trace_raw_output_prep(void *iter, void *trace_event){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/tso_build_data.c */
void tso_build_data(const struct sk_buff *skb, struct tso_t *tso, int size){
	skb_frag_t *frag = NULL;
	tso->tcp_seq += size; /* not worth avoiding this operation for UDP */
	tso->size -= size;
	tso->data += size;

	if ((tso->size == 0) && (tso->next_frag_idx < skb_shinfo(skb)->nr_frags)) {
		frag = &skb_shinfo(skb)->frags[tso->next_frag_idx];

		/* Move to next segment */
		tso->size = skb_frag_size(frag);
		tso->data = skb_frag_address(frag);
		tso->next_frag_idx++;
	}
}


/* from ./stubs/functions/tso_build_hdr.c */
void tso_build_hdr(const struct sk_buff *skb, char *hdr, struct tso_t *tso, int size, bool is_last){
	int hdr_len = 0;
	int mac_hdr_len = 0;

	hdr_len = skb_transport_offset(skb) + tso->tlen;
	mac_hdr_len = skb_network_offset(skb);
	memcpy(hdr, skb->data, hdr_len);
	if (!tso->ipv6) {
		struct iphdr *iph = (void *)(hdr + mac_hdr_len);

		iph->id = htons(tso->ip_id);
		iph->tot_len = htons(size + hdr_len - mac_hdr_len);
		tso->ip_id++;
	} else {
		struct ipv6hdr *iph = (void *)(hdr + mac_hdr_len);

		iph->payload_len = htons(size + tso->tlen);
	}
	hdr += skb_transport_offset(skb);
	if (tso->tlen != sizeof(struct udphdr)) {
		struct tcphdr *tcph = (struct tcphdr *)hdr;

		put_unaligned_be32(tso->tcp_seq, &tcph->seq);

		if (!is_last) {
			/* Clear all special flags for not last packet */
			tcph->psh = 0;
			tcph->fin = 0;
			tcph->rst = 0;
		}
	} else {
		struct udphdr *uh = (struct udphdr *)hdr;

		uh->len = htons(sizeof(*uh) + size);
	}
}


/* from ./stubs/functions/tso_start.c */
int tso_start(struct sk_buff *skb, struct tso_t *tso){
	int tlen = 0;
	int hdr_len = 0;
	skb_frag_t *frag = NULL;
	struct iphdr *iphdr = NULL;
	struct tcphdr *tcphdr = NULL;

	tlen = skb_is_gso_tcp(skb) ? tcp_hdrlen(skb) : sizeof(struct udphdr);
	hdr_len = skb_transport_offset(skb) + tlen;
	tso->tlen = tlen;
	/* 'ip_hdr' is given by:'(struct iphdr *)skb_network_header(skb); which is 'skb->head + skb->network_header' */
	iphdr = (struct iphdr *)(skb->head + skb->network_header);
	tso->ip_id = ntohs(iphdr->id);
	/* 'tcp_hdr' is given by: '(struct tcphdr *)skb_transport_header(skb)' which is 'skb->head + skb->transport_header' */
	tcphdr = (struct tcphdr *)(skb->head + skb->transport_header);
	tso->tcp_seq = (tlen != sizeof(struct udphdr)) ? ntohl(tcphdr->seq) : 0;
	tso->next_frag_idx = 0;
	tso->ipv6 = vlan_get_protocol(skb) == htons(ETH_P_IPV6);

	/* Build first data */
	tso->size = skb_headlen(skb) - hdr_len;
	tso->data = skb->data + hdr_len;
	if ((tso->size == 0) && (tso->next_frag_idx < skb_shinfo(skb)->nr_frags)) {
		frag = &skb_shinfo(skb)->frags[tso->next_frag_idx];

		/* Move to next segment */
		tso->size = skb_frag_size(frag);
		tso->data = skb_frag_address(frag);
		tso->next_frag_idx++;
	}
	return hdr_len;
}


/* from ./stubs/functions/udp6_set_csum.c */
void udp6_set_csum(bool nocheck, struct sk_buff *skb, struct in6_addr *saddr, struct in6_addr *daddr, int len){
	struct udphdr *uh = NULL;

	uh = udp_hdr(skb);
	if (nocheck == true){
		uh->check = 0;
	}else if (skb_is_gso(skb)){
		uh->check = ~udp_v6_check(len, saddr, daddr, 0);
	}else if (skb->ip_summed == CHECKSUM_PARTIAL) {
		uh->check = 0;
		uh->check = udp_v6_check(len, saddr, daddr, lco_csum(skb));
		if (uh->check == 0){
			uh->check = CSUM_MANGLED_0;
		}
	}else{
		skb->ip_summed = CHECKSUM_PARTIAL;
		skb->csum_start = skb_transport_header(skb) - skb->head;
		skb->csum_offset = offsetof(struct udphdr, check);
		uh->check = ~udp_v6_check(len, saddr, daddr, 0);
	}
}


/* from ./stubs/functions/unregister_chrdev_region.c */
void unregister_chrdev_region(u32 from, unsigned count){

}


/* from ./stubs/functions/unregister_inet6addr_notifier.c */
int unregister_inet6addr_notifier(void *nb){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/unregister_inetaddr_notifier.c */
int unregister_inetaddr_notifier(void *nb){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/unregister_netdev.c */
void unregister_netdev(void *dev){
	struct net_device *netdev = NULL;
	struct net_device_ops *ops = NULL;
	void (*ndo_uninit)(struct net_device *dev) = NULL;

	netdev = dev;
	if(netdev == NULL){
		return;
	}
	call_netdevice_notifiers(NETDEV_GOING_DOWN, netdev);
	call_netdevice_notifiers(NETDEV_DOWN, netdev);
	netdev->reg_state = NETREG_UNREGISTERING;
	call_netdevice_notifiers(NETDEV_UNREGISTER, netdev);
	ops = netdev->netdev_ops;
	if(ops != NULL){
		ndo_uninit = ops->ndo_uninit;
	}
	if(ndo_uninit != NULL){
		ndo_uninit(netdev);
	}
	netdev->reg_state = NETREG_UNREGISTERED;
	if(director.net_device == dev){
		director.net_device = NULL;
	}
}


/* from ./stubs/functions/unregister_netdevice_notifier.c */
int unregister_netdevice_notifier(struct notifier_block *nb){
	int ret = 0;

	if(nb == NULL){
		ret = -EINVAL;
		return ret;
	}
	for(int i = 0; i < MAX_NETDEVICE_NOTIFIERS; i++){
		if(netdevice_notifiers[i] == nb){
			netdevice_notifiers[i] = NULL;
			return ret;
		}
	}
	return ret;
}


/* from ./stubs/functions/unregister_netdevice_queue.c */
void unregister_netdevice_queue(void *dev, void *head){
	unregister_netdev(dev);
}


/* from ./stubs/functions/unregister_pm_notifier.c */
int unregister_pm_notifier(struct notifier_block *nb){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/up.c */
void up(void *sem){

}


/* from ./stubs/functions/usb_alloc_coherent.c */
void *usb_alloc_coherent(void *dev, size_t size, int mem_flags, unsigned long *dma){
	void *buffer = NULL;

	buffer = calloc(1, size);
	if(dma != NULL){
		*dma = (unsigned long)(uintptr_t)buffer;
	}
	return buffer;
}


/* from ./stubs/functions/usb_alloc_urb.c */
struct urb *usb_alloc_urb(int iso_packets, int mem_flags){
	int urb_size = 0;
	struct urb *urb = NULL;

	urb_size = director.struct_sizes.urb;
	urb = calloc(1, urb_size + (sizeof(struct usb_iso_packet_descriptor) * iso_packets));
	if (urb == NULL){
		return NULL;
	}
	usb_init_urb(urb);
	return urb;
}


/* from ./stubs/functions/usb_altnum_to_altsetting.c */
struct usb_host_interface *usb_altnum_to_altsetting(struct usb_interface *intf, unsigned int altnum){
	for (int i = 0; i < intf->num_altsetting; i++) {
		if (intf->altsetting[i].desc.bAlternateSetting == altnum){
			return &intf->altsetting[i];
		}
	}
	return NULL;
}


/* from ./stubs/functions/usb_anchor_empty.c */
int usb_anchor_empty(struct usb_anchor *anchor){
	int ret = 0;

	ret = list_empty(&anchor->urb_list);
	return ret;
}


/* from ./stubs/functions/usb_anchor_suspend_wakeups.c */
void usb_anchor_suspend_wakeups(struct usb_anchor *anchor){
	if (anchor != NULL){
		#if 0
		__c11_atomic_fetch_add(&anchor->suspend_wakeups, 1, memory_order_release);
		#endif
	}
}


/* from ./stubs/functions/usb_anchor_urb.c */
void usb_anchor_urb(struct urb *urb, struct usb_anchor *anchor){
	if(urb == NULL || anchor == NULL){
		return;
	}
	pthread_mutex_lock(&director.urb_anchor_mutex);
	usb_get_urb(urb);
	list_add_tail(&urb->anchor_list, &anchor->urb_list);
	urb->anchor = anchor;

	if (unlikely(anchor->poisoned)){
		#ifdef __clang__
		__c11_atomic_fetch_add(&urb->reject, 1, memory_order_release);
		#else
		atomic_fetch_add_explicit(&urb->reject, 1, memory_order_release);
		#endif
	}
	pthread_mutex_unlock(&director.urb_anchor_mutex);
}


/* from ./stubs/functions/usb_autopm_get_interface.c */
int usb_autopm_get_interface(void *intf){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/usb_autopm_get_interface_async.c */
int usb_autopm_get_interface_async(struct usb_interface *intf){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/usb_autopm_put_interface.c */
void usb_autopm_put_interface(struct usb_interface *intf){

}


/* from ./stubs/functions/usb_autopm_put_interface_async.c */
void usb_autopm_put_interface_async(struct usb_interface *intf){

}


/* from ./stubs/functions/usb_block_urb.c */
void usb_block_urb(struct urb *urb){
	if (urb == NULL){
		return;
	}
	#ifdef __clang__
	__c11_atomic_fetch_add(&urb->reject, 1, memory_order_release);
	#else
	atomic_fetch_add_explicit(&urb->reject, 1, memory_order_release);
	#endif
}


/* from ./stubs/functions/usb_bulk_msg.c */
int usb_bulk_msg(struct usb_device *usb_dev, unsigned int pipe, void *data, int len, int *actual_length, int timeout){
	int ret = 0;
	u8 ep = 0;

	ep = convert_usb_pipe_to_ep(pipe);
	usb_lock();
	ret = libusb_bulk_transfer(
		director.usb_dev,
		ep,
		data,
		len,
		actual_length,
		timeout
	);
	#ifdef ENABLE_FUZZING
	if(ret == LIBUSB_SUCCESS && actual_length != NULL && *actual_length > 0 && usb_pipein(pipe)){
		fuzz_report_usb_rx(data, *actual_length);
	}
	#endif
	usb_unlock();

	return ret;
}


/* from ./stubs/functions/usb_check_bulk_endpoints.c */
bool usb_check_bulk_endpoints(struct usb_interface *intf, const u8 *ep_addrs){
	const struct usb_host_endpoint *ep = NULL;

	for (; *ep_addrs; ++ep_addrs) {
		ep = usb_find_endpoint(intf, *ep_addrs);
		if (ep == NULL || !usb_endpoint_xfer_bulk(&ep->desc)){
			return false;
		}
	}
	return true;
}


/* from ./stubs/functions/usb_check_int_endpoints.c */
bool usb_check_int_endpoints(struct usb_interface *intf, const u8 *ep_addrs){
	const struct usb_host_endpoint *ep = NULL;

	for (; *ep_addrs; ++ep_addrs) {
		ep = usb_find_endpoint(intf, *ep_addrs);
		if (ep == NULL || !usb_endpoint_xfer_int(&ep->desc)){
			return false;
		}
	}
	return true;
}


/* from ./stubs/functions/usb_control_msg.c */
int usb_control_msg(struct usb_device *dev, unsigned int pipe, __u8 request, __u8 requesttype, __u16 value, __u16 index, void *data, __u16 size, int timeout){
	int ret = 0;

	usb_lock();
	ret = libusb_control_transfer(
		director.usb_dev,
		requesttype,
		request,
		value,
		index,
		data,
		size,
		timeout
	);
	#ifdef ENABLE_FUZZING
	if(ret > 0 && usb_pipein(pipe)){
		/* if the pipe is 'IN', it means that the urb is coming from the fw */
		fuzz_report_usb_rx(data, ret);
	}
	#endif
	usb_unlock();

	return ret;
}


/* from ./stubs/functions/usb_control_msg_recv.c */
int usb_control_msg_recv(struct usb_device *dev, __u8 endpoint, __u8 request, __u8 requesttype, __u16 value, __u16 index, void *driver_data, __u16 size, int timeout, int memflags){
	int ret = 0;
	unsigned int pipe = 0;
	u8 *data = NULL;

	pipe = usb_rcvctrlpipe(dev, endpoint);
	if (size == 0|| driver_data == NULL){
		ret = -EINVAL;
		return ret;
	}
	data = calloc(1, size);
	if (data == NULL){
		ret = -ENOMEM;
		return ret;
	}
	ret = usb_control_msg(dev, pipe, request, requesttype, value, index, data, size, timeout);
	if (ret < 0){
		goto exit;
	}
	if (ret == size) {
		memcpy(driver_data, data, size);
		ret = 0;
	} else {
		ret = -EREMOTEIO;
	}
	exit:
	kfree(data);
	return ret;
}


/* from ./stubs/functions/usb_control_msg_send.c */
int usb_control_msg_send(struct usb_device *dev, __u8 endpoint, __u8 request, __u8 requesttype, __u16 value, __u16 index, const void *driver_data, __u16 size, int timeout, int memflags){
	int ret = 0;
	unsigned int pipe = 0;
	u8 *data = NULL;

	data = kmemdup_noprof(driver_data, size, memflags);
	usb_lock();
	ret = libusb_control_transfer(
		director.usb_dev,
		requesttype,
		request,
		value,
		index,
		data,
		size,
		timeout
	);
	#ifdef ENABLE_FUZZING
	if(ret > 0 && usb_pipein(pipe)){
		fuzz_report_usb_rx(data, ret);
	}
	#endif
	usb_unlock();
	kfree(data);
	return ret;
}


/* from ./stubs/functions/usb_deregister.c */
void usb_deregister(struct usb_driver *driver){
	void (LINUX_ABI *disconnect)(struct usb_interface *intf) = NULL;

	if(driver == NULL || director.bound_usb_driver != driver){
		return;
	}
	/* The driver owns its probe allocations; disconnect before USB shutdown. */
	director.bound_usb_driver = NULL;
	disconnect = driver->disconnect;
	if(disconnect != NULL && director.usb_interface != NULL){
		disconnect(director.usb_interface);
	}
}


/* from ./stubs/functions/usb_device_match_id.c */
const struct usb_device_id *usb_device_match_id(struct usb_device *udev, const struct usb_device_id *id){
	if (id == NULL){
		return NULL;
	}
	for(; !usb_id_terminator(id); id++){
		if (usb_match_device(udev, id)){
			return id;
		}
	}
	return NULL;
}


/* from ./stubs/functions/usb_disable_autosuspend.c */
void usb_disable_autosuspend(struct usb_device *udev){

}


/* from ./stubs/functions/usb_disable_lpm.c */
int usb_disable_lpm(struct usb_device *udev){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/usb_disable_ltm.c */
int usb_disable_ltm(struct usb_device *udev){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/usb_driver_claim_interface.c */
int usb_driver_claim_interface(struct usb_driver *driver, struct usb_interface *iface, void *data){
	int ret = 0;
	u8 number = 0;
	struct device *device = NULL;

	if(driver == NULL || iface == NULL || iface->cur_altsetting == NULL || director.usb_dev == NULL){
		ret = -ENODEV;
		return ret;
	}
	number = iface->cur_altsetting->desc.bInterfaceNumber;
	/* add this unnecessary interface number check */
	if(number >= USB_MAXINTERFACES){
		ret = -EINVAL;
		return ret;
	}
	if(!(director.usb_claimed_interfaces & BIT(number))){
		ret = libusb_claim_interface(director.usb_dev, number);
		if(ret < 0){
			return ret == LIBUSB_ERROR_BUSY ? -EBUSY : -ENODEV;
		}
		director.usb_claimed_interfaces |= BIT(number);
	}
	device = &iface->dev;
	device->driver = &driver->driver;
	usb_set_intfdata(iface, data);
	iface->condition = USB_INTERFACE_BOUND;
	return ret;
}


/* from ./stubs/functions/usb_driver_release_interface.c */
void usb_driver_release_interface(struct usb_driver *driver, struct usb_interface *iface){
	int ret = 0;
	u8 number = 0;
	struct device *device = NULL;

	if(driver == NULL || iface == NULL || iface->cur_altsetting == NULL){
		return;
	}
	number = iface->cur_altsetting->desc.bInterfaceNumber;
	if(director.usb_dev != NULL && number < USB_MAXINTERFACES && (director.usb_claimed_interfaces & BIT(number))){
		ret = libusb_release_interface(director.usb_dev, number);
		director.usb_claimed_interfaces &= ~BIT(number);
	}
	usb_set_intfdata(iface, NULL);
	device = &iface->dev;
	device->driver = NULL;
	iface->condition = USB_INTERFACE_UNBOUND;
}


/* from ./stubs/functions/usb_enable_autosuspend.c */
void usb_enable_autosuspend(struct usb_device *udev){

}


/* from ./stubs/functions/usb_enable_lpm.c */
void usb_enable_lpm(struct usb_device *udev){

}


/* from ./stubs/functions/usb_enable_ltm.c */
void usb_enable_ltm(struct usb_device *udev){

}


/* from ./stubs/functions/usb_find_alt_setting.c */
struct usb_host_interface *usb_find_alt_setting(struct usb_host_config *config, unsigned int iface_num, unsigned int alt_num){
	int ret = 0;
	struct usb_interface *intf = NULL;

	if (config == NULL){
		return NULL;
	}
	for (int i = 0; i < config->desc.bNumInterfaces; i++) {
		if (config->interface[i] != NULL && config->interface[i]->altsetting[0].desc.bInterfaceNumber == iface_num) {
			intf = config->interface[i];
			break;
		}
	}
	if (intf == NULL){
		return NULL;
	}
	for (int i = 0; i < intf->num_altsetting; i++){
		if (intf->altsetting[i].desc.bAlternateSetting == alt_num){
			return &intf->altsetting[i];
		}
	}
	#ifdef ENABLE_DBG_PRINT
	printf("[!] alt setting %u for intf %u not found!\n", alt_num, iface_num);
	#endif
	return NULL;
}


/* from ./stubs/functions/usb_find_common_endpoints.c */
int usb_find_common_endpoints(struct usb_host_interface *alt, struct usb_endpoint_descriptor **bulk_in,	struct usb_endpoint_descriptor **bulk_out, struct usb_endpoint_descriptor **int_in, struct usb_endpoint_descriptor **int_out){
	int ret = 0;
	struct usb_endpoint_descriptor *epd = NULL;

	if (bulk_in){
		*bulk_in = NULL;
	}
	if (bulk_out){
		*bulk_out = NULL;
	}
	if (int_in){
		*int_in = NULL;
	}
	if (int_out){
		*int_out = NULL;
	}
	for (int i = 0; i < alt->desc.bNumEndpoints; ++i) {
		epd = &alt->endpoint[i].desc;

		if (match_endpoint(epd, bulk_in, bulk_out, int_in, int_out)){
			return ret;
		}
	}
	ret = -EINVAL;
	return ret;
}


/* from ./stubs/functions/usb_free_coherent.c */
void usb_free_coherent(void *dev, size_t size, void *addr, unsigned long dma){
	free(addr);
}


/* from ./stubs/functions/usb_free_urb.c */
void usb_free_urb(struct urb *urb){
	if (urb != NULL){
		kref_put(&urb->kref, urb_destroy);
	}
}


/* from ./stubs/functions/usb_get_dev.c */
struct usb_device *usb_get_dev(struct usb_device *dev){
	if (dev != NULL){
		get_device(&dev->dev);
	}
	return dev;
}


/* from ./stubs/functions/usb_get_from_anchor.c */
struct urb *usb_get_from_anchor(struct usb_anchor *anchor){
	int ret = 0;
	struct urb *urb = NULL;

	if(anchor == NULL){
		return NULL;
	}
	pthread_mutex_lock(&director.urb_anchor_mutex);
	if(!list_empty(&anchor->urb_list)){
		urb = list_first_entry(&anchor->urb_list, struct urb, anchor_list);
		usb_get_urb(urb);
		urb->anchor = NULL;
		list_del_init(&urb->anchor_list);
		usb_put_urb(urb);
	}
	pthread_mutex_unlock(&director.urb_anchor_mutex);
	return urb;
}


/* from ./stubs/functions/usb_get_intf.c */
struct usb_interface *usb_get_intf(struct usb_interface *intf){
	if (intf != NULL){
		get_device(&intf->dev);
	}
	return intf;
}


/* from ./stubs/functions/usb_get_urb.c */
struct urb *usb_get_urb(struct urb *urb){
	if (urb != NULL){
		kref_get(&urb->kref);
	}
	return urb;
}


/* from ./stubs/functions/usb_ifnum_to_if.c */
struct usb_interface *usb_ifnum_to_if(const struct usb_device *udev, unsigned ifnum){
	struct usb_interface *intf = NULL;
	struct usb_host_config *config = NULL;

	if(udev == NULL){
		return NULL;
	}
	config = udev->actconfig;
	if (config == NULL){
		return NULL;
	}

	for (int i = 0; i < config->desc.bNumInterfaces; i++){
		intf = config->interface[i];
		if(intf != NULL && intf->altsetting != NULL && intf->altsetting[0].desc.bInterfaceNumber == ifnum){
			return intf;
		}
	}
	return NULL;
}


/* from ./stubs/functions/usb_init_urb.c */
void usb_init_urb(struct urb *urb){
	if (urb != NULL) {
		kref_init(&urb->kref);
		INIT_LIST_HEAD(&urb->urb_list);
		INIT_LIST_HEAD(&urb->anchor_list);
	}
}


/* from ./stubs/functions/usb_interrupt_msg.c */
int usb_interrupt_msg(struct usb_device *usb_dev, unsigned int pipe, void *data, int len, int *actual_length, int timeout){
	int ret = 0;
	u8 ep = 0;

	ep = convert_usb_pipe_to_ep(pipe);
	usb_lock();
        ret = libusb_interrupt_transfer(
                director.usb_dev,
		ep,
                data,
                len,
                actual_length,
                timeout
        );
	usb_unlock();

	return ret;
}


/* from ./stubs/functions/usb_kill_anchored_urbs.c */
void usb_kill_anchored_urbs(struct usb_anchor *anchor){
	int ret = 0;
	struct urb *urb = NULL;

	if(anchor == NULL){
		return;
	}
	while(true){
		pthread_mutex_lock(&director.urb_anchor_mutex);
		if(list_empty(&anchor->urb_list)){
			pthread_mutex_unlock(&director.urb_anchor_mutex);
			break;
		}
		urb = list_last_entry(&anchor->urb_list, struct urb, anchor_list);
		usb_get_urb(urb);
		pthread_mutex_unlock(&director.urb_anchor_mutex);
		usb_kill_urb(urb);
		usb_put_urb(urb);
	}
}


/* from ./stubs/functions/usb_kill_urb.c */
void usb_kill_urb(struct urb *urb){
	int ret = 0;
	struct libusb_transfer *transfer = NULL;

	if(urb == NULL){
		return;
	}
	atomic_fetch_add_explicit(&urb->reject, 1, memory_order_release);
	if(director.usb_completion_initialized == true){
		pthread_mutex_lock(&director.usb_completion_lock);
	}
	transfer = (struct libusb_transfer *)urb->hcpriv;
	if(transfer != NULL){
		ret = libusb_cancel_transfer(transfer);
	}
	if(director.usb_completion_initialized == true && !pthread_equal(pthread_self(), director.libusb_event_thread)){
		while(atomic_load_explicit(&urb->use_count, memory_order_acquire) != 0){
			pthread_cond_wait(&director.usb_completion_cond, &director.usb_completion_lock);
		}
	}
	if(director.usb_completion_initialized == true){
		pthread_mutex_unlock(&director.usb_completion_lock);
	}
	atomic_fetch_sub_explicit(&urb->reject, 1, memory_order_release);
}


/* from ./stubs/functions/usb_match_id.c */
const struct usb_device_id *usb_match_id(struct usb_interface *interface, const struct usb_device_id *id){
	int ret = 0;
	struct usb_device *udev = NULL;
	struct usb_interface_descriptor *desc = NULL;

	if(interface == NULL || id == NULL || interface->cur_altsetting == NULL){
		return NULL;
	}
	udev = interface_to_usbdev(interface);
	if(udev == NULL){
		return NULL;
	}
	desc = &interface->cur_altsetting->desc;
	while(!usb_id_terminator(id)){
		ret = __usb_match_id(&udev->descriptor, desc, id);
		if(ret){
			return id;
		}
		id++;
	}
	return NULL;
}


/* from ./stubs/functions/usb_pipe_type_check.c */
int usb_pipe_type_check(struct usb_device *dev, unsigned int pipe){
	int ret = 0;
	const struct usb_host_endpoint *ep = NULL;
	const int pipetypes[4] = {
		PIPE_CONTROL,
		PIPE_ISOCHRONOUS,
		PIPE_BULK,
		PIPE_INTERRUPT
	};

	ep = usb_pipe_endpoint(dev, pipe);
	if (ep == NULL){
		ret = -EINVAL;
		return ret;
	}
	if (usb_pipetype(pipe) != pipetypes[usb_endpoint_type(&ep->desc)]){
		ret = -EINVAL;
		return ret;
	}
	return ret;
}


/* from ./stubs/functions/usb_put_dev.c */
void usb_put_dev(struct usb_device *udev){
	if (udev != NULL){
		put_device(&udev->dev);
	}
}


/* from ./stubs/functions/usb_put_intf.c */
void usb_put_intf(struct usb_interface *intf){
	if (intf != NULL){
		put_device(&intf->dev);
	}
}


/* from ./stubs/functions/usb_queue_reset_device.c */
void usb_queue_reset_device(struct usb_interface *iface){
	if (schedule_work(&iface->reset_ws)){
		usb_get_intf(iface);
	}
}


/* from ./stubs/functions/usb_register_driver.c */
int usb_register_driver(struct usb_driver *new_driver, struct module *owner, const char *mod_name){
	int ret = 0;
	unsigned char *probe_name = NULL;
	struct usb_device_id *id  = NULL;
	struct usb_interface *intf = NULL;
	const struct usb_device_id *matched_id = NULL;

	if(new_driver == NULL){
		#ifdef ENABLE_DBG_PRINT
		printf("[!] \'usb_driver\' is invalid!\n");
		#endif
		ret = -EINVAL;
		return ret;
	}

	if(new_driver->probe == NULL){
		#ifdef ENABLE_DBG_PRINT
		printf("[!] %s: the \'probe\' callback is invalid!\n", new_driver->name);
		#endif
		ret = -EINVAL;
		return ret;
	}

	director.bound_usb_driver = new_driver;

	/*
	 * Steps for running the usb driver:
	 * 1) read the symbol '__mod_device_table__usb__' and get the usb pid/vid table
	 * 2) wait for the usb device to be plugged && detect the usb endpoints
	 * 3) call the ->probe() function from the main driver loaded in memory
	 */
	ret = parse_module_usb_table(&id);
	if(ret || id == NULL){
		printf("[!] failed to parse the usb vid/pid table, aborting...\n");
		ret = -EINVAL;
		return ret;
	}else{
		director.usb_device_id = id;
	}
	usb_interface:
	ret = detect_usb_device(id, &intf, &matched_id);
	if(ret || intf == NULL || matched_id == NULL){
		printf("[!] failed to detect the usb dongle! aborting...\n");
		ret = -EIO;
		return ret;
	}else{
		director.usb_interface = intf;
	}

	end:
	/* finally, invoke the probe callback */
	ret = invoke_usb_probe(new_driver, matched_id, intf);
	return ret;
}


/* from ./stubs/functions/usb_reset_device.c */
int usb_reset_device(struct usb_device *udev){
	int ret = 0;

	/* instead of using the normal kernel function, use libusb */
	if(director.usb_dev != NULL){
		ret = libusb_reset_device(director.usb_dev);
	}
	return ret;
}


/* from ./stubs/functions/usb_scuttle_anchored_urbs.c */
void usb_scuttle_anchored_urbs(struct usb_anchor *anchor){
	int ret = 0;
	struct urb *urb = NULL;

	if(anchor == NULL){
		return;
	}
	pthread_mutex_lock(&director.urb_anchor_mutex);
	while(!list_empty(&anchor->urb_list)){
		urb = list_last_entry(&anchor->urb_list, struct urb, anchor_list);
		urb->anchor = NULL;
		list_del_init(&urb->anchor_list);
		usb_put_urb(urb);
	}
	pthread_mutex_unlock(&director.urb_anchor_mutex);
}


/* from ./stubs/functions/usb_set_interface.c */
int usb_set_interface(struct usb_device *udev, int interface, int alternate){
	int ret = 0;
	struct usb_interface *intf = NULL;
	struct usb_host_interface *alt = NULL;

	if(udev == NULL || director.usb_dev == NULL){
		ret = -ENODEV;
		return ret;
	}
	intf = usb_ifnum_to_if(udev, interface);
	if(intf == NULL){
		ret = -EINVAL;
		return ret;
	}
	for(int i = 0; i < intf->num_altsetting; i++){
		if(intf->altsetting[i].desc.bAlternateSetting == alternate){
			alt = &intf->altsetting[i];
			break;
		}
	}
	if(alt == NULL){
		ret = -EINVAL;
		return ret;
	}
	ret = libusb_set_interface_alt_setting(director.usb_dev, interface, alternate);
	if(ret < 0){
		ret = -EIO;
		return ret;
	}
	usb_uncache_endpoints(udev, intf->cur_altsetting);
	intf->cur_altsetting = alt;
	usb_cache_endpoints(udev, alt);
	return ret;
}


/* from ./stubs/functions/usb_set_wireless_status.c */
int usb_set_wireless_status(struct usb_interface *iface, int status){
	int ret = 0;

	if (iface->wireless_status == status){
		ret = -EALREADY;
		return ret;
	}
	usb_get_intf(iface);
	iface->wireless_status = status;
	schedule_work(&iface->wireless_status_work);
	return ret;
}


/* from ./stubs/functions/usb_submit_urb.c */
int usb_submit_urb(struct urb *urb, int mem_flags){
	int ret = 0;
	int packets = 0;
	unsigned int ep = 0;
	unsigned int pipe = 0;
	unsigned int length = 0;
	unsigned char *control = NULL;
	struct usb_submit *submit = NULL;
	struct usb_ctrlrequest *setup = NULL;
	struct libusb_transfer *transfer = NULL;

	if(urb == NULL){
		#ifdef ENABLE_DBG_PRINT
		printf("[!] NULL urb detected!!\n");
		#endif
		ret = -EINVAL;
		return ret;
	}
	if(atomic_load_explicit(&urb->reject, memory_order_acquire) != 0){
		ret = -EPERM;
		return ret;
	}
	if(director.usb_dev == NULL || atomic_load_explicit(&director.usb_device_lost, memory_order_acquire)){
		ret = -ENODEV;
		return ret;
	}
	if(urb->hcpriv != NULL){
		ret = -EBUSY;
		return ret;
	}
	pipe = urb->pipe;
	ep = convert_usb_pipe_to_ep(pipe);
	submit = calloc(1, sizeof(*submit));
	if(submit == NULL){
		ret = -ENOMEM;
		return ret;
	}
	submit->urb = urb;
	submit->pooled_transfer = !usb_pipeisoc(pipe);
	packets = urb->number_of_packets;
	transfer = usb_pipeisoc(pipe) ? usb_transfer_get_isoc(packets) : usb_transfer_get();
	if(transfer == NULL){
		free(submit);
		ret = -ENOMEM;
		return ret;
	}
	transfer->flags = 0;
	if(usb_pipebulk(pipe)){
		libusb_fill_bulk_transfer(transfer, director.usb_dev, ep, urb->transfer_buffer, urb->transfer_buffer_length, libusb_urb_callback, submit, 0);
		if(!usb_pipein(pipe) && (urb->transfer_flags & URB_ZERO_PACKET)){
			transfer->flags |= LIBUSB_TRANSFER_ADD_ZERO_PACKET;
		}
	}else if(usb_pipeint(pipe)){
		libusb_fill_interrupt_transfer(transfer, director.usb_dev, ep, urb->transfer_buffer, urb->transfer_buffer_length, libusb_urb_callback, submit, 0);
	}else if(usb_pipecontrol(pipe)){
		setup = (struct usb_ctrlrequest *)urb->setup_packet;
		if(setup == NULL){
			#ifdef ENABLE_DBG_PRINT
			printf("[!] usb_submit_urb: control urb has no setup packet, pipe=0x%08x\n", pipe);
			#endif
			ret = -EINVAL;
			goto fail;
		}
		length = LIBUSB_CONTROL_SETUP_SIZE + urb->transfer_buffer_length;
		control = calloc(1, length);
		if(control == NULL){
			ret = -ENOMEM;
			goto fail;
		}
		libusb_fill_control_setup(control, setup->bRequestType, setup->bRequest, le16_to_cpu(setup->wValue), le16_to_cpu(setup->wIndex), urb->transfer_buffer_length);
		if(!usb_pipein(pipe) && urb->transfer_buffer != NULL){
			memcpy(control + LIBUSB_CONTROL_SETUP_SIZE, urb->transfer_buffer, urb->transfer_buffer_length);
		}
		submit->owned_buffer = control;
		submit->control = true;
		libusb_fill_control_transfer(transfer, director.usb_dev, control, libusb_urb_callback, submit, 0);
	}else if(usb_pipeisoc(pipe)){
		if(packets <= 0){
			#ifdef ENABLE_DBG_PRINT
			printf("[!] usb_submit_urb: isochronous urb has no packets, pipe=0x%08x\n", pipe);
			#endif
			ret = -EINVAL;
			goto fail;
		}
		submit->isoc = true;
		libusb_fill_iso_transfer(transfer, director.usb_dev, ep, urb->transfer_buffer, urb->transfer_buffer_length, packets, libusb_urb_callback, submit, 0);
		for(int i = 0; i < packets; i++){
			transfer->iso_packet_desc[i].length = urb->iso_frame_desc[i].length;
		}
	}else{
		#ifdef ENABLE_DBG_PRINT
		printf("[!] usb_submit_urb: invalid pipe=0x%08x!\n", pipe);
		#endif
		ret = -EINVAL;
		goto fail;
	}
	urb->status = -EINPROGRESS;
	urb->actual_length = 0;
	urb->hcpriv = transfer;
	usb_get_urb(urb);
	atomic_fetch_add_explicit(&urb->use_count, 1, memory_order_relaxed);
	usb_transfer_note_submit();
	ret = libusb_submit_transfer(transfer);
	if(ret == LIBUSB_SUCCESS){
		ret = 0;
		return ret;
	}
	/* tmp debugging code */
	#ifdef ENABLE_DBG_PRINT
	printf("[!] usb_submit_urb: libusb_submit_transfer failed: %s (%d), transfer=%p pipe=0x%08x\n", libusb_error_name(ret), ret, transfer, pipe);
	#endif
	usb_transfer_note_complete();
	urb->hcpriv = NULL;
	atomic_fetch_sub_explicit(&urb->use_count, 1, memory_order_relaxed);
	usb_free_urb(urb);
	if(ret == LIBUSB_ERROR_NO_DEVICE){
		atomic_store_explicit(&director.usb_device_lost, true, memory_order_release);
		ret = -ENODEV;
	}else{
		ret = -EIO;
	}
	fail:
	usb_release_submit(transfer, submit);
	return ret;
}


/* from ./stubs/functions/usb_unanchor_urb.c */
void usb_unanchor_urb(struct urb *urb){
	struct usb_anchor *anchor = NULL;

	if (urb == NULL){
		return;
	}

	anchor = urb->anchor;
	if (anchor == NULL){
		return;
	}
	pthread_mutex_lock(&director.urb_anchor_mutex);
	/*
	 * At this point, we could be competing with another thread which
	 * has the same intention. To protect the urb from being unanchored
	 * twice, only the winner of the race gets the job.
	 */
	if (likely(anchor == urb->anchor)){
		/* inline '__usb_unanchor_urb' here */
		urb->anchor = NULL;
		list_del(&urb->anchor_list);
		usb_put_urb(urb);
		#if 0
		if (usb_anchor_check_wakeup(anchor)){
			wake_up(&anchor->wait);
		}
		#endif
	}

	pthread_mutex_unlock(&director.urb_anchor_mutex);
}


/* from ./stubs/functions/usb_unlink_urb.c */
int usb_unlink_urb(struct urb *urb){
	int ret = 0;
	struct usb_device *udev = NULL;

	if (urb == NULL){
		ret = -EINVAL;
		return ret;
	}
	if (urb->dev == NULL){
		ret = -ENODEV;
		return ret;
	}
	if (urb->ep == NULL){
		ret = -EIDRM;
		return ret;
	}

	udev = urb->dev;
	/* inline here 'usb_hcd_unlink_urb' */
	if (atomic_load_explicit(&urb->use_count, memory_order_acquire) > 0) {
		ret = 0;
		usb_get_dev(udev);
	}
	if (ret == 0) {
		/* do not use 'unlink1', skip it
		 * retval = unlink1(hcd, urb, status);
		 */
		if (ret == 0){
			ret = -EINPROGRESS;
		}else if (ret != -EIDRM && ret != -EBUSY){
			#ifdef ENABLE_DBG_PRINT
			printf("[!] hcd_unlink_urb %p fail with return code: %d\n", urb, ret);
			#endif
		}
		usb_put_dev(udev);
	}
	return ret;
}


/* from ./stubs/functions/usb_unlocked_disable_lpm.c */
int usb_unlocked_disable_lpm(struct usb_device *udev){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/usb_unlocked_enable_lpm.c */
void usb_unlocked_enable_lpm(struct usb_device *udev){

}


/* from ./stubs/functions/usb_unpoison_urb.c */
void usb_unpoison_urb(struct urb *urb){
	if (urb == NULL){
		return;
	}
	atomic_fetch_sub_explicit(&urb->reject, 1, memory_order_relaxed);
}


/* from ./stubs/functions/usb_urb_ep_type_check.c */
int usb_urb_ep_type_check(const struct urb *urb){
	int ret = 0;

	ret = usb_pipe_type_check(urb->dev, urb->pipe);
	return ret;
}


/* from ./stubs/functions/usb_wait_anchor_empty_timeout.c */
int usb_wait_anchor_empty_timeout(struct usb_anchor *anchor, unsigned int timeout){
	int ret = 0;
	int empty = 0;
	struct timespec now = {};
	struct timespec deadline = {};
	struct timeval tv = {0, 500};

	if (anchor == NULL){
		ret = -EINVAL;
		return ret;
	}

	clock_gettime(CLOCK_MONOTONIC, &deadline);
	deadline.tv_sec  += (long)(timeout / 1000);
	deadline.tv_nsec += (long)(timeout % 1000) * 1000000L;
	if (deadline.tv_nsec >= 1000000000L){
		deadline.tv_sec++;
		deadline.tv_nsec -= 1000000000L;
	}

	while (1){
		pthread_mutex_lock(&director.urb_anchor_mutex);
		empty = list_empty(&anchor->urb_list);
		pthread_mutex_unlock(&director.urb_anchor_mutex);

		if (empty){
			ret = true;
			return ret;
		}

		clock_gettime(CLOCK_MONOTONIC, &now);
		if (now.tv_sec > deadline.tv_sec ||
		    (now.tv_sec == deadline.tv_sec && now.tv_nsec >= deadline.tv_nsec)){
			return ret;
		}

		libusb_handle_events_timeout(usb_libusb_context(), &tv);
	}
}


/* from ./stubs/functions/usleep_range_state.c */
void usleep_range_state(unsigned long min, unsigned long max, unsigned int state){
	usleep((min + max) / 2);
}


/* from ./stubs/functions/validate_usercopy_range.c */
void validate_usercopy_range(void){

}


/* from ./stubs/functions/vcalloc_noprof.c */
void *vcalloc_noprof(size_t n, size_t size){
	return calloc(n, size);
}


/* from ./stubs/functions/vfree.c */
void vfree(void *addr){
	if(addr != NULL){
		free(addr);
	}
}


/* from ./stubs/functions/vfs_llseek.c */
int vfs_llseek(struct file *file, u32 offset, int whence){
	int ret = 0;

	if(file == NULL){
		ret = -EINVAL;
		return ret;
	}
	if(file->f_flags <= 0){
		ret = -EIO;
		return ret;
	}
	ret = lseek(file->f_flags, offset, whence);
	return ret;
}


/* from ./stubs/functions/vmalloc_array_noprof.c */
void *vmalloc_array_noprof(size_t n, size_t size){
	return calloc(n, size);
}


/* from ./stubs/functions/vmalloc_noprof.c */
void *vmalloc_noprof(unsigned long size){
	return (void *)malloc(size);
}


/* from ./stubs/functions/vscnprintf.c */
int vscnprintf(char *buf, size_t size, const char *fmt, va_list args){
	int ret = 0;
	int i = 0;

	if (unlikely(!size)){
		return ret;
	}
	i = vsnprintf(buf, size, fmt, args);
	if (likely(i < size)){
		return i;
	}
	return size - 1;
}


/* from ./stubs/functions/vzalloc_noprof.c */
void *vzalloc_noprof(unsigned long size){
	return calloc(1, size);
}


/* from ./stubs/functions/wait_for_completion.c */
void wait_for_completion(struct completion *x){
	int ret = 0;
	int cur = 0;

	for (;;) {
		if (try_consume_completion(x)){
			return;
		}

		cur = atomic_load_explicit(&x->done, memory_order_acquire);
		if (cur == 0) {
			ret = futex_wait(&x->done, 0);
			if (ret < 0 && errno == EINTR) {
				continue;
			}
		}
	}
}


/* from ./stubs/functions/wait_for_completion_interruptible.c */
int wait_for_completion_interruptible(struct completion *x){
	int ret = 0;
	int cur = 0;
	struct __task_struct *task = NULL;
	struct timespec timeout = {
		.tv_sec = 0,
		.tv_nsec = 100000000,
	};

	if(x == NULL){
		ret = -EINVAL;
		return ret;
	}
	task = current;
	for(;;){
		if(try_consume_completion(x)){
			return ret;
		}
		if(task != NULL && atomic_load(&task->should_stop)){
			ret = -ERESTARTSYS;
			return ret;
		}
		cur = atomic_load_explicit(&x->done, memory_order_acquire);
		if(cur == 0){
			futex_wait_timeout(&x->done, 0, &timeout);
		}
	}
}


/* from ./stubs/functions/wait_for_completion_killable_timeout.c */
long wait_for_completion_killable_timeout(struct completion *x, unsigned long timeout){
	int ret = 0;
	struct __task_struct *task = NULL;

	if(x == NULL){
		ret = -EINVAL;
		return ret;
	}
	task = current;
	if(task != NULL && atomic_load(&task->should_stop)){
		ret = -ERESTARTSYS;
		return ret;
	}
	ret = wait_for_completion_timeout(x, timeout);
	return ret;
}


/* from ./stubs/functions/wait_for_completion_timeout.c */
unsigned long wait_for_completion_timeout(struct completion *x, unsigned long timeout){
	int ret = 0;
	int cur = 0;
	u64 start_ns = 0;
	u64 deadline_ns = 0;
	u64 now_ns = 0;
	u64 rem_ns = 0;
	u64 v = 0;
	u64 one_jiffy_in_ns = 0;
	struct timespec rel_timeout = {};

	if (x == NULL || timeout == 0) {
		return ret;
	}

	if (try_consume_completion(x)) {
		ret = timeout;
		return ret;
	}

	start_ns = nsec_now_monotonic();
	deadline_ns = start_ns + ((u64)timeout * NSEC_PER_SEC + HZ - 1) / HZ;

	for (;;) {
		if (try_consume_completion(x)) {
			now_ns = nsec_now_monotonic();
			if (now_ns >= deadline_ns) {
				ret = true;
				return ret;
			}

			rem_ns = deadline_ns - now_ns;
			one_jiffy_in_ns = (NSEC_PER_SEC + HZ - 1) / HZ;
			v = (rem_ns + one_jiffy_in_ns - 1) / one_jiffy_in_ns;
			if (v == 0) {
				ret = true;
			}
			if (v > ULONG_MAX) {
				ret = ULONG_MAX;
			}else{
				ret = v;
			}
			return ret;
		}

		now_ns = nsec_now_monotonic();
		if (now_ns >= deadline_ns) {
			return ret;
		}

		rem_ns = deadline_ns - now_ns;
		rel_timeout.tv_sec = (time_t)(rem_ns / NSEC_PER_SEC);
		rel_timeout.tv_nsec = (long)(rem_ns % NSEC_PER_SEC);

		cur = atomic_load_explicit(&x->done, memory_order_acquire);
		if (cur != 0) {
			continue;
		}

		ret = futex_wait_timeout(&x->done, 0, &rel_timeout);
		if (ret < 0) {
			if (errno == EINTR || errno == EAGAIN) {
				continue;
			}
			if (errno == ETIMEDOUT) {
				return 0;
			}
			return 0;
		}
	}
}


/* from ./stubs/functions/wake_up_bit.c */
void wake_up_bit(unsigned long *word, int bit){
	int ret = 0;

	if(word == NULL || bit < 0 || director.hci_state_initialized == false){
		return;
	}
	pthread_mutex_lock(&director.bit_wait_lock);
	pthread_cond_broadcast(&director.bit_wait_cond);
	pthread_mutex_unlock(&director.bit_wait_lock);
}


/* from ./stubs/functions/wake_up_process.c */
int wake_up_process(struct __task_struct *task_struct){
	int ret = 0;
	bool process_woke_up = false;

	if (task_struct == NULL){
		ret = -EINVAL;
		return ret;
	}
	pthread_mutex_lock(&task_struct->lock);
	if (atomic_load(&task_struct->started) == false) {
		atomic_store(&task_struct->started, true);
		process_woke_up = true;
	}
	if (atomic_load(&task_struct->__state) != TASK_RUNNING) {
		atomic_store(&task_struct->__state, TASK_RUNNING);
		process_woke_up = true;
	}
	pthread_cond_broadcast(&task_struct->cond);
	pthread_mutex_unlock(&task_struct->lock);
	return process_woke_up;
}


/* from ./stubs/functions/wakeup_source_register.c */
struct wakeup_source *wakeup_source_register(struct device *dev, const char *name){
	int ret = 0;
	struct wakeup_source *ws = NULL;

	/* inline here the function 'wakeup_source_create' */
	ws = (struct wakeup_source *)malloc(sizeof(struct wakeup_source));
	if(ws == NULL){
		return NULL;
	}
	memset(ws, 0, sizeof(struct wakeup_source));
	ws->name = strdup(name);

	if (ws != NULL) {
		/* inline also 'wakeup_source_add' */
		ws->active = false;
		list_add_rcu(&ws->entry, &director.wakeup_sources);
	}
	return ws;
}


/* from ./stubs/functions/wiphy_delayed_work_cancel.c */
void wiphy_delayed_work_cancel(struct wiphy *wiphy, struct wiphy_delayed_work *dwork){
	timer_delete_sync(&dwork->timer);
	wiphy_work_cancel(wiphy, &dwork->work);
}


/* from ./stubs/functions/wiphy_delayed_work_queue.c */
void wiphy_delayed_work_queue(struct wiphy *wiphy, struct wiphy_delayed_work *dwork, unsigned long delay){
	if (delay == 0) {
		timer_delete(&dwork->timer);
		wiphy_work_queue(wiphy, &dwork->work);
		goto end;
	}

	dwork->wiphy = wiphy;
	mod_timer(&dwork->timer, director.jiffies + delay);
	end:
}


/* from ./stubs/functions/wiphy_delayed_work_timer.c */
void wiphy_delayed_work_timer(struct timer_list *t){
	struct wiphy_delayed_work *dwork = timer_container_of(dwork, t, timer);

	wiphy_work_queue(dwork->wiphy, &dwork->work);
}


/* from ./stubs/functions/wiphy_free.c */
void wiphy_free(void *wiphy){
	void *allocation = NULL;
	struct cfg80211_registered_device *rdev = NULL;

	if(wiphy != NULL){
		allocation = ((void **)wiphy)[-1];
		rdev = allocation;
		cancel_work_sync(&rdev->wiphy_work);
		if((void *)director.rdev == allocation){
			director.rdev = NULL;
		}
		if(director.wiphy == wiphy){
			director.wiphy = NULL;
		}
		free(allocation);
	}
}


/* from ./stubs/functions/wiphy_locked_debugfs_read.c */
int wiphy_locked_debugfs_read(struct wiphy *wiphy, ...){
	int ret = 0;

	return ret;
}


/* from ./stubs/functions/wiphy_locked_debugfs_write.c */
int wiphy_locked_debugfs_write(struct wiphy *wiphy, struct file *file, char *buf, size_t bufsize, char __user *userbuf, size_t count, int (*handler)(struct wiphy *wiphy, struct file *file, char *buf, size_t count, void *data), void *data){

}


/* from ./stubs/functions/wiphy_new_nm.c */
struct wiphy *wiphy_new_nm(const struct cfg80211_ops *ops, int sizeof_priv, const char *requested_name){
	size_t alloc_size = 0;
	size_t wiphy_size = 0;
	void *allocation = NULL;
	struct device *dev = NULL;
	struct wiphy *wiphy = NULL;
	struct cfg80211_registered_device *rdev = NULL;

	wiphy_size = director.struct_sizes.wiphy;
	if(sizeof_priv < 0 || wiphy_size == 0){
		#ifdef ENABLE_DBG_PRINT
		printf("[!]  wiphy_size or sizeof_priv are wrong!\n");
		#endif
		return NULL;
	}

	/* save 'cfg80211_ops' */
	director.cfg80211_ops = ops;

	alloc_size = sizeof(struct cfg80211_registered_device) + sizeof(void *) + 31 + wiphy_size + sizeof_priv;
	allocation = calloc(1, alloc_size);
	if(allocation == NULL){
		#ifdef ENABLE_DBG_PRINT
		printf("[!] failed to allocate the new wiphy!\n");
		#endif
		return NULL;
	}
	rdev = allocation;
	director.rdev = rdev;
	wiphy = (struct wiphy *)ALIGN((uintptr_t)((char *)allocation +
					 sizeof(struct cfg80211_registered_device) +
					 sizeof(void *)), 32);
	((void **)wiphy)[-1] = allocation;
	rdev->ops = ops;
	rdev->wiphy_idx = 0;
	INIT_LIST_HEAD(&rdev->beacon_registrations);
	INIT_LIST_HEAD(&rdev->sched_scan_req_list);
	INIT_LIST_HEAD(&rdev->wiphy_work_list);
	rdev->wiphy = wiphy;
	rdev->wiphy_work.func = cfg80211_wiphy_worker;
	/*
	 * Initialize wiphy parameters to IEEE 802.11 MIB default values.
	 * Fragmentation and RTS threshold are disabled by default with the
	 * special -1 value.
	 */
	wiphy->retry_short = 7;
	wiphy->retry_long = 4;
	wiphy->frag_threshold = (u32)-1;
	wiphy->rts_threshold = (u32)-1;
	wiphy->coverage_class = 0;

	wiphy->max_num_csa_counters = 1;
	wiphy->max_sched_scan_plans = 1;
	wiphy->max_sched_scan_plan_interval = ~0U;

	dev = &wiphy->dev;
	if(requested_name != NULL){
		dev->init_name = requested_name;
	}else{
		dev->init_name = "phy0";
	}

	return wiphy;
}


/* from ./stubs/functions/wiphy_register.c */
int wiphy_register(struct wiphy *wiphy){
	int ret = 0;
	int i = 0;
	u16 ifmodes = 0;
	bool have_band = false;
	enum nl80211_band band = 0;
	struct ieee80211_local *local = NULL;
	struct regulatory_request *request = NULL;
	struct ieee80211_ops *ieee80211_ops = NULL;
	struct ieee80211_supported_band *sband = NULL;
	struct cfg80211_registered_device *rdev = NULL;
	void (*reg_notifier)(struct wiphy *wiphy, struct regulatory_request *request) = NULL;

	local = director.ieee80211_local;
	rdev = director.rdev;
	if(rdev == NULL){
		#ifdef ENABLE_DBG_PRINT
		printf("[!] ieee80211_rdev is null!\n");
		#endif
		ret = -EINVAL;
		return ret;
	}
	if(local != NULL){
		ieee80211_ops = local->ieee80211_ops;
	}
	if(local != NULL && ieee80211_ops == NULL){
		#ifdef ENABLE_DBG_PRINT
		printf("[!] ieee80211_ops is null!\n");
		#endif
		ret = -EINVAL;
		return ret;
	}

	ifmodes = wiphy->interface_modes;

	if (ieee80211_ops != NULL &&
	    (wiphy->interface_modes & BIT(NL80211_IFTYPE_NAN)) &&
	    (!ieee80211_ops->start_nan || !ieee80211_ops->stop_nan ||
	     !ieee80211_ops->add_nan_func || !ieee80211_ops->del_nan_func ||
	     !(wiphy->nan_supported_bands & BIT(NL80211_BAND_2GHZ)))){
		#ifdef ENABLE_DBG_PRINT
		printf("[!] missing callbacks in ieee80211_ops!\n");
		#endif
		ret = -EINVAL;
		return ret;
	}

	if (wiphy->interface_modes & BIT(NL80211_IFTYPE_WDS)){
		#ifdef ENABLE_DBG_PRINT
		printf("[!] wrong interface modes!\n");
		#endif
		ret = -EINVAL;
		return ret;
	}

	if (wiphy->pmsr_capa && wiphy->pmsr_capa->ftm.supported) {
		if (!wiphy->pmsr_capa->ftm.asap && !wiphy->pmsr_capa->ftm.non_asap){
			ret = -EINVAL;
			return ret;
		}

		if (!wiphy->pmsr_capa->ftm.preambles || !wiphy->pmsr_capa->ftm.bandwidths){
			ret = -EINVAL;
			return ret;
		}

		if (wiphy->pmsr_capa->ftm.preambles & ~(BIT(NL80211_PREAMBLE_LEGACY) | BIT(NL80211_PREAMBLE_HT) | BIT(NL80211_PREAMBLE_VHT) | BIT(NL80211_PREAMBLE_HE) | BIT(NL80211_PREAMBLE_DMG))){
			ret = -EINVAL;
			return ret;
		}

		if ((wiphy->pmsr_capa->ftm.trigger_based || wiphy->pmsr_capa->ftm.non_trigger_based) && !(wiphy->pmsr_capa->ftm.preambles & BIT(NL80211_PREAMBLE_HE))){
			ret = -EINVAL;
			return ret;
		}

		if (wiphy->ap_sme_capa && !(wiphy->flags & WIPHY_FLAG_HAVE_AP_SME)){
			ret = -EINVAL;
			return ret;
		}

		if (wiphy->addresses && !wiphy->n_addresses){
			ret = -EINVAL;
			return ret;
		}

		if (ieee80211_ops != NULL && wiphy->max_acl_mac_addrs &&
			    (!(wiphy->flags & WIPHY_FLAG_HAVE_AP_SME) || !ieee80211_ops->set_mac_acl)){
			ret = -EINVAL;
			return ret;
		}

		/* sanity check supported bands/channels */
		for (band = 0; band < NUM_NL80211_BANDS; band++) {
			const struct ieee80211_sband_iftype_data *iftd;
			u16 types = 0;
			bool have_he = false;

			sband = wiphy->bands[band];
			if (sband == NULL){
				continue;
			}
			sband->band = band;
			if (!sband->n_channels){
				ret = -EINVAL;
				return ret;
			}

			if ((band != NL80211_BAND_60GHZ && band != NL80211_BAND_S1GHZ) && !sband->n_bitrates){
				ret = -EINVAL;
				return ret;
			}

			if (band == NL80211_BAND_6GHZ && (sband->ht_cap.ht_supported || sband->vht_cap.vht_supported)){
				ret = -EINVAL;
				return ret;
			}

			if (sband->n_bitrates > 32){
				ret = -EINVAL;
				return ret;
			}

			for (i = 0; i < sband->n_channels; i++) {
				sband->channels[i].orig_flags = sband->channels[i].flags;
				sband->channels[i].orig_mag = INT_MAX;
				sband->channels[i].orig_mpwr = sband->channels[i].max_power;
				sband->channels[i].band = band;

				if (sband->channels[i].freq_offset >= 1000){
					ret = -EINVAL;
					return ret;
				}
			}

			for_each_sband_iftype_data(sband, i, iftd) {
				bool has_ap, has_non_ap;
				u32 ap_bits = BIT(NL80211_IFTYPE_AP) | BIT(NL80211_IFTYPE_P2P_GO);

				if (!iftd->types_mask){
					ret = -EINVAL;
					return ret;
				}
				if (types & iftd->types_mask){
					ret = -EINVAL;
					return ret;
				}
				/* at least one piece of information must be present */
				if (!iftd->he_cap.has_he){
					ret = -EINVAL;
					return ret;
				}
				types |= iftd->types_mask;

				if (i == 0){
					have_he = iftd->he_cap.has_he;
				}else{
					have_he = have_he && iftd->he_cap.has_he;
				}
				has_ap = iftd->types_mask & ap_bits;
				has_non_ap = iftd->types_mask & ~ap_bits;

				/*
				 * For EHT 20 MHz STA, the capabilities format differs
				 * but to simplify, don't check 20 MHz but rather check
				 * only if AP and non-AP were mentioned at the same time,
				 * reject if so.
				 */
				if (iftd->eht_cap.has_eht && has_ap && has_non_ap){
					ret = -EINVAL;
					return ret;
				}
			}

			if (!have_he && band == NL80211_BAND_6GHZ){
				ret = -EINVAL;
				return ret;
			}
			have_band = true;
		}
	}

	/* set up regulatory info */
	if (wiphy->reg_notifier != NULL) {
		request = NULL;
		if (local != NULL && !list_empty(&local->reg_requests_list)) {
			request = list_last_entry(&local->reg_requests_list, struct regulatory_request, list);
		}

		if (request == NULL) {
			request = __kmalloc_large_noprof(sizeof(struct regulatory_request), GFP_KERNEL);
			if (request == NULL) {
				#ifdef ENABLE_DBG_PRINT
				printf("[!] failed to allocate the regulatory_request!\n");
				#endif
				ret = -ENOMEM;
				return ret;
			}
			memset(request, 0, sizeof(*request));
			request->initiator   = NL80211_REGDOM_SET_BY_CORE;
			request->alpha2[0]   = '0';
			request->alpha2[1]   = '0';
			request->alpha2[2]   = '0';
		}

		reg_notifier = wiphy->reg_notifier;
		if(reg_notifier != NULL){
			reg_notifier(wiphy, request);
		}

		if (request != NULL){
			kfree(request);
		}
	}
	director.wiphy = wiphy;
	return ret;
}


/* from ./stubs/functions/wiphy_rfkill_set_hw_state_reason.c */
void wiphy_rfkill_set_hw_state_reason(struct wiphy *wiphy, bool blocked, enum rfkill_hard_block_reasons reason){
	/* unsure if working on this function too or not, need to reconsider the inner idea behind the rfkill in userspace and see if it can be simplified */
}



/* from ./stubs/functions/wiphy_rfkill_start_polling.c */
void wiphy_rfkill_start_polling(struct wiphy *wiphy){
	struct cfg80211_registered_device *rdev = NULL;
	void (*rfkill_poll_cb)(struct rfkill *rfkill, void *data) = NULL;

	fast_get_symbol("_rfkill_poll", &rfkill_poll_cb);

	if(rfkill_poll_cb == NULL){
		goto end;
	}

	rdev = director.rdev;
	rdev->rfkill_ops.poll = rfkill_poll_cb;
	director.rfkill->polling_paused = false;
	if (director.rfkill->suspended == true){
		goto end;
	}
	//rdev->rfkill_ops.poll();
	end:
}


/* from ./stubs/functions/wiphy_to_ieee80211_hw.c */
struct ieee80211_hw *wiphy_to_ieee80211_hw(struct wiphy *wiphy){
	if(wiphy == NULL || director.ieee80211_local == NULL){
		return NULL;
	}

	return director.ieee80211_local->ieee80211_hw;
}


/* from ./stubs/functions/wiphy_unregister.c */
void wiphy_unregister(void *wiphy){

}


/* from ./stubs/functions/wiphy_work_cancel.c */
void wiphy_work_cancel(struct wiphy *wiphy, struct wiphy_work *work){
	pthread_mutex_t *lock = NULL;

	lock = wiphy_work_queue_lock();
	if(lock == NULL || work == NULL){
		goto end;
	}
	pthread_mutex_lock(lock);
	if(work->entry.next == NULL || work->entry.prev == NULL){
		INIT_LIST_HEAD(&work->entry);
	}else if(!list_empty(&work->entry)){
		list_del_init(&work->entry);
	}
	pthread_mutex_unlock(lock);
	end:
}


/* from ./stubs/functions/wiphy_work_flush.c */
void wiphy_work_flush(struct wiphy *wiphy, struct wiphy_work *work){
	bool run = false;
	pthread_mutex_t *lock = wiphy_work_queue_lock();

	if(lock == NULL || director.rdev == NULL){
		goto end;
	}

	pthread_mutex_lock(lock);
	if(work != NULL && (work->entry.next == NULL || work->entry.prev == NULL)){
		INIT_LIST_HEAD(&work->entry);
	}
	run = (work == NULL) || !list_empty(&work->entry);
	pthread_mutex_unlock(lock);

	if(run){
		cfg80211_process_wiphy_works(director.rdev, work);
	}
	end:
}


/* from ./stubs/functions/wiphy_work_queue.c */
void wiphy_work_queue(struct wiphy *wiphy, struct wiphy_work *work){
	bool inserted = false;
	pthread_mutex_t *lock = wiphy_work_queue_lock();

	if(atomic_load(&director.finalizing) || lock == NULL || work == NULL || director.rdev == NULL || work->func == NULL || (uintptr_t)work->func <= 4096){
		goto end;
	}

	pthread_mutex_lock(lock);
	if(work->entry.next == NULL || work->entry.prev == NULL){
		INIT_LIST_HEAD(&work->entry);
	}
	if(list_empty(&work->entry)){
		list_add_tail(&work->entry, &director.rdev->wiphy_work_list);
		inserted = true;
	}
	pthread_mutex_unlock(lock);
	if(inserted){
		queue_work(&director.system_dfl_wq, &director.rdev->wiphy_work);
	}
	end:
}


/* from ./stubs/functions/yield.c */
void yield(void){
	sched_yield();
}


/* from ./stubs/variables/USER_PTR_MAX.c */
unsigned long USER_PTR_MAX;


/* from ./stubs/variables/__num_online_cpus.c */
int __num_online_cpus;


/* from ./stubs/variables/__num_possible_cpus.c */
unsigned int __num_possible_cpus;


/* from ./stubs/variables/__preempt_count.c */
int __preempt_count;


/* from ./stubs/variables/__ref_stack_chk_guard.c */
unsigned long __ref_stack_chk_guard;


/* from ./stubs/variables/__tracepoint_sched_set_state_tp.c */
unsigned char __tracepoint_sched_set_state_tp[128];


/* from ./stubs/variables/_random_kmalloc_seed.c */
unsigned long long _random_kmalloc_seed;


/* from ./stubs/variables/bcast_addr.c */
const u8 bcast_addr[ETH_ALEN] =
{ 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };


/* from ./stubs/variables/bridge_tunnel_header.c */
const unsigned char bridge_tunnel_header[] __aligned(2) =
{ 0xaa, 0xaa, 0x03, 0x00, 0x00, 0xf8 };


/* from ./stubs/variables/const_current_task.c */
void *const_current_task =
&const_current_task;


/* from ./stubs/variables/cpu_number.c */
int cpu_number;


/* from ./stubs/variables/efi.c */
unsigned char efi[256];


/* from ./stubs/variables/init_net.c */
unsigned char init_net[4096];


/* from ./stubs/variables/jiffies.c */
volatile unsigned long jiffies;


/* from ./stubs/variables/kmalloc_caches.c */
_kmalloc_cache_row_t kmalloc_caches[16];


/* from ./stubs/variables/page_offset_base.c */
unsigned long page_offset_base;


/* from ./stubs/variables/param_array_ops.c */
unsigned char param_array_ops[128];


/* from ./stubs/variables/param_ops_bool.c */
const struct kernel_param_ops param_ops_bool = {
	.flags = KERNEL_PARAM_OPS_FL_NOARG,
	.set = NULL,
	.get = NULL,
};


/* from ./stubs/variables/param_ops_charp.c */
struct kernel_param_ops param_ops_charp = {
	.set = param_set_charp,
	.get = param_get_charp,
	.free = param_free_charp,
};


/* from ./stubs/variables/param_ops_int.c */
const struct kernel_param_ops param_ops_int;


/* from ./stubs/variables/param_ops_uint.c */
const struct kernel_param_ops param_ops_uint;


/* from ./stubs/variables/param_ops_ullong.c */
const struct kernel_param_ops param_ops_ullong;


/* from ./stubs/variables/pcpu_hot.c */
const u64 pcpu_hot;


/* from ./stubs/variables/random_kmalloc_seed.c */
unsigned long long random_kmalloc_seed;


/* from ./stubs/variables/rfc1042_header.c */
const unsigned char rfc1042_header[] __aligned(2) =
{ 0xaa, 0xaa, 0x03, 0x00, 0x00, 0x00 };


/* from ./stubs/variables/system_dfl_wq.c */
struct workqueue_struct *system_dfl_wq;


/* from ./stubs/variables/system_freezable_wq.c */
struct workqueue_struct *system_freezable_wq;


/* from ./stubs/variables/system_percpu_wq.c */
struct workqueue_struct *system_percpu_wq;


/* from ./stubs/variables/system_wq.c */
struct workqueue_struct *system_wq;


/* from ./stubs/variables/vmemmap_base.c */
unsigned long vmemmap_base;

