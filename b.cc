#include <iostream>
#include "b.h"

B::B(){
  std::cout << "B::B()\n";
}
B::~B(){
  std::cout << "B::~B()\n";
}
void B::foo(){
  std::cout << "B::foo()\n";
}
