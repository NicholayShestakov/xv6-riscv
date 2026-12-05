#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "kernel/riscv.h"
#include "user/user.h"

#define pages_num 3 // in fact, malloc allocates at least 16
// sys_remove_A_D
int global_int = 42;
char global_char = '!';

uint64
ptr_to_page(void *ptr)
{
  return ((uint64)ptr) & ~0xFFFULL;
}

void
pagetest()
{
  printf(
    "\nINITIAL PAGETABLE------------------------------------------------\n\n");
  print_pagetable();
  printf("global_int = %d\n", global_int);
  printf("global_int = %d\n", global_char);
  printf(
    "\nREAD GLOBAL VARIABLES--------------------------------------------\n\n");
  print_pagetable();
  global_int = 3;
  global_char = '?';
  printf(
    "\nMODIFEID GLOBAL VARIABLES-----------------------------------------\n\n");
  print_pagetable();
  int stack_int = 888;
  float stack_float = 3.14159;
  printf(
    "\nADDED STACK VARIABLES--------------------------------------------\n\n");
  print_pagetable();
  stack_int = stack_int * 8;
  stack_float = 2.71828 + stack_float * 2.5;
  printf(
    "\nMODIFIED AND READ STACK VARIABLES--------------------------------\n\n");
  print_pagetable();
  int stack_arr[128];
  printf(
    "\nADDED STACK ARRAY------------------------------------------------\n\n");
  print_pagetable();
  for (int i = 0; i < 128; i++) {
    stack_arr[i] = i;
  }
  printf("stack_arr[0] = %d\n", stack_arr[0]);
  printf(
    "\nMODIFIED AND READ STACK ARRAY------------------------------------\n\n");
  print_pagetable();
  int *heap_arr = (int *)malloc(pages_num * 1024 * sizeof(int));
  printf(
    "\nALLOCATED HEAP ARRAY---------------------------------------------\n\n");
  print_pagetable();
  for (int i = 0; i < pages_num * 1024; i++) {
    if (heap_arr[i] == pages_num * 1024) {
      printf("Read all values\n");
    }
  }
  printf(
    "\nREAD HEAP ARRAY--------------------------------------------------\n\n");
  print_pagetable();
  if (access_change_check(ptr_to_page(heap_arr), sizeof(heap_arr), PTE_A)) {
    printf("Heap is acessed\n");
  } else {
    printf("Heap is not acessed\n");
  }
  if (access_change_check(ptr_to_page(heap_arr), sizeof(heap_arr), PTE_D)) {
    printf("Heap is dirty\n");
  } else {
    printf("Heap is not dirty\n");
  }
  for (int i = 0; i < pages_num * 1024; i++) {
    heap_arr[i] = i;
  }
  printf(
    "\nCHANGED HEAP ARRAY-----------------------------------------------\n\n");
  print_pagetable();
  if (access_change_check(ptr_to_page(heap_arr), sizeof(heap_arr), PTE_A)) {
    printf("Heap is acessed\n");
  } else {
    printf("Heap is not acessed\n");
  }
  if (access_change_check(ptr_to_page(heap_arr), sizeof(heap_arr), PTE_D)) {
    printf("Heap is dirty\n");
  } else {
    printf("Heap is not dirty\n");
  }
  free(heap_arr);
  printf(
    "\nFREED HEAP ARRAY-------------------------------------------------\n\n");
  print_pagetable();
}

int
main(int argc, char *argv[])
{
  pagetest();
  exit(0);
}
