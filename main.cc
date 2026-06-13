#include "a.h"
#include "b.h"

void test(A *a){  //Esta función es polimórfica
  a->foo();       //El enlace dinámico determina que función foo se llamará
}
int main(){
  B b;
  test(&b);
}
