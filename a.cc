#include <iostream>
#include "a.h"

A::A(){
  std::cout << "A::A()\n";
}
A::~A(){
  std::cout << "A::~A()\n";
}
void A::foo(){
  std::cout << "A::foo()\n";
}
