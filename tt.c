#include <stdio.h>
#include <stdlib.h>



// void f(int n) {
//   if (n <= 0) return;
//   printf("%d\n", n);
//   f(n - 1);
//   f(n - 1);
// }

// void f(int n) {
//   if (n == 0) {
//     printf("x\n");
//     return;
//   }
//   f(n - 1);
//   f(n - 1);
// }


// void f(int a, int b) {
//   if (a > b) return;
//   printf("%d\n", a);
//   f(a + 1, b);
//   f(a + 1, b);
// }
void f(int n) {
  if (n <= 0) return;
  f(n/2);
  printf("%d\n", n);
  f(n/2);
}
int main(){
    f(7);
    return -1;
}