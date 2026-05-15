#include "types.h"
#include "stat.h"
#include "user.h"

#define PGSIZE 4096

void
cowtest(void)
{
  int pid;
  char *p;

  printf(1, "cowtest starting\n");

  p = sbrk(PGSIZE);
  if(p == (char*)-1) {
    printf(1, "sbrk failed\n");
    exit();
  }
  *p = 'a';

  pid = fork();
  if(pid < 0) {
    printf(1, "fork failed\n");
    exit();
  }

  if(pid == 0) {
    // child
    if(*p != 'a') {
      printf(1, "child: expected 'a', got %c\n", *p);
      exit();
    }
    *p = 'b'; // should trigger COW
    if(*p != 'b') {
      printf(1, "child: expected 'b', got %c\n", *p);
      exit();
    }
    printf(1, "child: COW works\n");
    exit();
  } else {
    // parent
    wait();
    if(*p != 'a') {
      printf(1, "parent: expected 'a', got %c (corrupted by child!)\n", *p);
      exit();
    }
    printf(1, "parent: COW works\n");
  }

  printf(1, "cowtest done\n");
}

int
main(int argc, char *argv[])
{
  cowtest();
  exit();
}
