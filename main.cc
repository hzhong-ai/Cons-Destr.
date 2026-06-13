#include "a.h"
#include "b.h"

void test(A *a){
  a->foo();
}
int main(){
  B b;
  test(&b);
}
