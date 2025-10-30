#include "object.hpp"
#include "obj_ptr.hpp"


void obj_deleter::operator()(Object* p) const {
    delete p;
}
