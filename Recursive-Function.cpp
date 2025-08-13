#include <iostream>
#include <unistd.h>
#include <sys/syscall.h>
#include <stdlib.h>
int syscallList[] = {110, 108, 100, 96, 228, 24, 98, 5, 79, 8, 111};

void f0()
{
  for (int i = 0; i < 5; i++)
  {
    syscall(syscallList[1]);
    syscall(syscallList[2]);
    syscall(syscallList[3]);
    syscall(syscallList[4]);
    syscall(syscallList[5]);
  }
}

void f1()
{
  for (int i = 0; i < 5; i++)
  {
    syscall(syscallList[4]);
    syscall(syscallList[1]);
    syscall(syscallList[3]);
    syscall(syscallList[2]);
    syscall(syscallList[5]);
  }
}

void recursiveFunction(int n)
{
  if (n < 0)
  {
    return;
  }
  else if (n % 2 == 0)
  {
    sleep(3);
    f0();
    sleep(5);
  }
  else
  {
    sleep(3);
    f1();
    sleep(5);
  }
  sleep(3);
  recursiveFunction(n - 1);
  sleep(5);
  sleep(3);
  recursiveFunction(n - 2);
  sleep(5);

}

int main()
{

  srand(time(NULL));
  sleep(3);
  recursiveFunction(4);
  sleep(5);
  return 0;
}