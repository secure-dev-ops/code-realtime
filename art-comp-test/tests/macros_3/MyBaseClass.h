#ifndef __MY_BASE_CLASS_H__
#define __MY_BASE_CLASS_H__

#include "MyString.h"

class [[rt::auto_descriptor]] MyBaseClass {
public:
    MyString str;
};

#endif
