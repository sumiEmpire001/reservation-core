#include "reservation_core.hpp"
#include <cassert>
int main(){ reservation_core::Capacity c(2); assert(c.add(10,20,2)); assert(c.add(20,30,2)); assert(!c.add(19,21,1)); assert(!c.add(4,4,1)); assert(!c.add(1,2,0)); }
