#include <iostream>
#include <unistd.h>
#include <sys/syscall.h>

void f0()
{
  for (int i = 0; i < 10; i++)
    syscall(108);
}
void f1()
{
  for (int i = 0; i < 10; i++)
    syscall(110);
}
void f2()
{
  for (int i = 0; i < 10; i++)
    syscall(111);
}

int main()
{
  sleep(3);
  f0();
  sleep(5);
  sleep(3);
  f1();
  sleep(5);
  sleep(3);
  f2();
  sleep(5);
}