# Hello 2

Another hello world kernel module! But this time we've changed the return value to a non-zero number to see what happens.

```c
static int __init hello_init(void) {
	printk("Hello world - module init!\n");
	return 1337;	
}
```

In Unix-land, a non-zero return value indicates an error has occurred. What does an error in the kernel look like?

## What I learned

A non-zero return code kinda causes the kernel to panic (lol) and dump the contents of the CPU registers.

```shell
user@chimera:~/kernel-dev/hello-2$ sudo dmesg -c
[ 1716.397281] Hello world - module init!
[ 1716.397287] do_init_module: 'hello_2'->init suspiciously returned 1337, it should follow 0/-E convention
               do_init_module: loading module anyway...
[ 1716.397291] CPU: 0 PID: 3304 Comm: insmod Tainted: G           OE      6.8.0-87-generic #88-Ubuntu
[ 1716.397294] Hardware name: VMware, Inc. VMware Virtual Platform/440BX Desktop Reference Platform, BIOS 6.00 11/12/2020
[ 1716.397295] Call Trace:
[ 1716.397297]  <TASK>
[ 1716.397300]  dump_stack_lvl+0x76/0xa0
[ 1716.397306]  dump_stack+0x10/0x20
[ 1716.397309]  do_init_module+0xc5/0x290
[ 1716.397314]  load_module+0xba1/0xcf0
[ 1716.397318]  ? security_kernel_post_read_file+0x75/0x90
[ 1716.397323]  init_module_from_file+0x96/0x100
[ 1716.397324]  ? init_module_from_file+0x96/0x100
[ 1716.397327]  idempotent_init_module+0x11c/0x310
[ 1716.397330]  __x64_sys_finit_module+0x64/0xd0
[ 1716.397332]  x64_sys_call+0x2019/0x25a0
[ 1716.397335]  do_syscall_64+0x7f/0x180
[ 1716.397339]  ? filemap_get_pages+0xa9/0x3b0
[ 1716.397345]  ? current_time+0x3c/0xf0
[ 1716.397348]  ? atime_needs_update+0xa8/0x130
[ 1716.397351]  ? touch_atime+0x1f/0x120
[ 1716.397353]  ? filemap_read+0x3fd/0x470
[ 1716.397356]  ? ext4_llseek+0xc3/0x130
[ 1716.397360]  ? ksys_lseek+0x7d/0xd0
[ 1716.397365]  ? arch_exit_to_user_mode_prepare.isra.0+0x1a/0xe0
[ 1716.397367]  ? syscall_exit_to_user_mode+0x43/0x1e0
[ 1716.397371]  ? do_syscall_64+0x8c/0x180
[ 1716.397374]  ? vfs_read+0x2c7/0x390
[ 1716.397376]  ? vfs_read+0x2c7/0x390
[ 1716.397379]  ? ksys_read+0x73/0x100
[ 1716.397381]  ? arch_exit_to_user_mode_prepare.isra.0+0x1a/0xe0
[ 1716.397383]  ? syscall_exit_to_user_mode+0x43/0x1e0
[ 1716.397386]  ? do_syscall_64+0x8c/0x180
[ 1716.397389]  ? irqentry_exit+0x43/0x50
[ 1716.397391]  ? clear_bhb_loop+0x15/0x70
[ 1716.397395]  ? clear_bhb_loop+0x15/0x70
[ 1716.397397]  ? clear_bhb_loop+0x15/0x70
[ 1716.397400]  entry_SYSCALL_64_after_hwframe+0x78/0x80
[ 1716.397402] RIP: 0033:0x7eca7c32728d
[ 1716.397412] Code: ff c3 66 2e 0f 1f 84 00 00 00 00 00 90 f3 0f 1e fa 48 89 f8 48 89 f7 48 89 d6 48 89 ca 4d 89 c2 4d 89 c8 4c 8b 4c 24 08 0f 05 <48> 3d 01 f0 ff ff 73 01 c3 48 8b 0d 5b bb 0d 00 f7 d8 64 89
 01 48
[ 1716.397414] RSP: 002b:00007ffe3b7a1878 EFLAGS: 00000246 ORIG_RAX: 0000000000000139
[ 1716.397417] RAX: ffffffffffffffda RBX: 000064c35f881740 RCX: 00007eca7c32728d
[ 1716.397419] RDX: 0000000000000000 RSI: 000064c33dc4fe52 RDI: 0000000000000003
[ 1716.397420] RBP: 00007ffe3b7a1930 R08: 0000000000000040 R09: 000064c33dc500b0
[ 1716.397421] R10: 00007eca7c403b20 R11: 0000000000000246 R12: 000064c33dc4fe52
[ 1716.397422] R13: 0000000000000000 R14: 000064c35f881700 R15: 0000000000000000
[ 1716.397425]  </TASK>

```

The log states that the module suspiciously returned 1337, which does not follow the convention of returning 0 or -E
