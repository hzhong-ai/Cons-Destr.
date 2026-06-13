#include <iostream>
#include "b.h"

void B::foo(){
  A::foo();
  std::cout << "B::foo()\n";
}
