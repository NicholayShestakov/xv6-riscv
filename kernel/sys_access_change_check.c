#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "defs.h"

int
access_change_check(pagetable_t pagetable, uint64 psz, uint64 bufva, uint64 len,
                    int byte_mask)
{
  uint64 n, va0, pa0;

  while (len > 0) {
    va0 = PGROUNDDOWN(bufva);

    pa0 = walkaddr(pagetable, va0);
    if (pa0 == 0) {
      if ((pa0 = vmfault(pagetable, psz, va0, 0)) == 0) {
        printk("ac_check error: vmfault error\n");
        return -1;
      }
    }

    n = PGSIZE - (bufva - va0);
    if (n > len)
      n = len;
    pte_t *pte = walk(pagetable, va0, 0);
    if (*pte & byte_mask)
      return 1;

    len -= n;
    bufva = va0 + PGSIZE;
  }
  return 0;
}

uint64
sys_access_change_check(void)
{
  int len, byte_mask;
  uint64 buf;
  argint(0, &len);
  argaddr(1, &buf);
  argint(2, &byte_mask);

  if (byte_mask & ~(PTE_A | PTE_D)) {
    printk("ac_check error: incorrect byte mask\n");
    return -1;
  }

  struct proc *p = myproc();
  if (p == 0) {
    printk("ac_check error: not a process\n");
    return -1;
  }
  pagetable_t pagetable = p->pagetable;
  uint64 psz = p->sz;
  if (buf < 0 || buf + len > psz) {
    printk("ac_check error: buffer is beyond process space\n");
    return -1;
  }

  return access_change_check(pagetable, psz, buf, len, byte_mask);
}