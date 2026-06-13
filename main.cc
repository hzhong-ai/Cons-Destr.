#include "a.h"
void test(A *a){
  a->foo();
}
int main(){
  A a;
  test(&a);
}
