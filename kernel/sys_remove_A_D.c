#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "defs.h"

int
remove_flags(uint64 virtual_buffer_adress, pagetable_t pagetable,
             int buffer_length, int bit_mask)
{
  uint64 n, va0, pa0;

  while (buffer_length > 0) {
    va0 = PGROUNDDOWN(virtual_buffer_adress);
    pa0 = walkaddr(pagetable, va0);
    if (pa0 == 0) {
      printk("There is no physical page mapped with current virtual\n");
      return -1;
    }

    n = PGSIZE - (virtual_buffer_adress - va0);
    if (n > buffer_length) {
      n = buffer_length;
    }

    pte_t *pte = walk(pagetable, va0, 0);
    *pte &= ~bit_mask;

    buffer_length -= n;
    virtual_buffer_adress = va0 + PGSIZE;
  }
  return 0;
}

uint64
sys_remove_A_D()
{
  struct proc *current_proccess = myproc();
  pagetable_t current_pagetable = current_proccess->pagetable;
  uint64 addr; // указатель на буфер
  int length;  // длина буфера
  int bit_mask;

  // указатель  00000010 - должен быть  только A , 00000001 - должен быть только D , 00000011 - должен быть Оба

  argaddr(0, &addr);
  argint(1, &length);
  argint(2, &bit_mask);

  if (length == 0) {
    printk("Length of buffer must not be zero\n");
    return -1;
  }

  if (!((0 <= addr) && (addr + length <= current_proccess->sz))) {
    printk("Buffer addres is not in current proc virtual space\n");
    return -1;
  }

  if (bit_mask != PTE_D && bit_mask != PTE_A && bit_mask != (PTE_A | PTE_D)) {
    printk("BitMask is not valid\n");
    return -1;
  }

  if (remove_flags(addr, current_pagetable, length, bit_mask) == -1) {
    printk("something went wrong in removing flags function\n");
    return -1;
  }
  return 0;
}
