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
print_ptr_info(void *ptr, int size)
{
  int a_info = access_change_check(ptr_to_page(ptr), size, PTE_A);
  int d_info = access_change_check(ptr_to_page(ptr), size, PTE_D);
  if (a_info == 1) {
    printf("page is acessed\n");
  } else if (a_info == 0) {
    printf("page is not acessed\n");
  } else {
    printf("error\n");
  }
  if (d_info == 1) {
    printf("page is dirty\n");
  } else if (d_info == 0) {
    printf("page is not dirty\n");
  } else {
    printf("error\n");
  }
}

#define PRINT_INFO(buf) print_ptr_info((buf), (int)sizeof(buf))

void
pagetest()
{
  printf(
    "\nINITIAL PAGETABLE------------------------------------------------\n\n");
  print_pagetable();
  PRINT_INFO(&global_int);
  printf("global_int = %d\n", global_int);
  printf("global_int = %d\n", global_char);
  printf(
    "\nREAD GLOBAL VARIABLES--------------------------------------------\n\n");
  print_pagetable();
  PRINT_INFO(&global_int);
  global_int = 3;
  global_char = '?';
  printf(
    "\nMODIFEID GLOBAL VARIABLES-----------------------------------------\n\n");
  print_pagetable();
  PRINT_INFO(&global_int);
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
  print_ptr_info(heap_arr, pages_num * 1024 * sizeof(int));
  for (int i = 0; i < pages_num * 1024; i++) {
    if (heap_arr[i] == pages_num * 1024) {
      printf("Read all values\n");
    }
  }
  printf(
    "\nREAD HEAP ARRAY--------------------------------------------------\n\n");
  print_pagetable();
  print_ptr_info(heap_arr, pages_num * 1024 * sizeof(int));
  for (int i = 0; i < pages_num * 1024; i++) {
    heap_arr[i] = i;
  }
  printf(
    "\nCHANGED HEAP ARRAY-----------------------------------------------\n\n");
  print_pagetable();
  print_ptr_info(heap_arr, pages_num * 1024 * sizeof(int));
  free(heap_arr);
  printf(
    "\nFREED HEAP ARRAY-------------------------------------------------\n\n");
  print_pagetable();

  remove_A_D(ptr_to_page(heap_arr), pages_num * 1024 * sizeof(int),
             PTE_A + PTE_D);
  printf(
    "\nREMOVED HEAP FLAGS-----------------------------------------------\n\n");
  print_pagetable();
}

int
main(int argc, char *argv[])
{
  pagetest();
  exit(0);
}
