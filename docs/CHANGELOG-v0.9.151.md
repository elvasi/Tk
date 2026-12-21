# Tk v0.9.151 — macOS fs/exec syscall numbers

- Mac target patches fs/exec/chmod/access syscall numbers to
  macOS values (open 0x2000005, read 0x2000003, write 0x2000004,
  close 0x2000006, access 0x2000021, chmod 0x200000f,
  execve 0x200003b).
- Still unverified on real macOS; argv/env stack layout on
  LC_UNIXTHREAD entry may differ from Linux.
- Bootstrap byte-identical, suites pass.
