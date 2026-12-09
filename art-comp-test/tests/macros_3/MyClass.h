#ifndef __MY_CLASS_H__
#define __MY_CLASS_H__

#include "Config.h"
#include "MyBaseClass.h"
#include "MyIntArray.h"
#include "MyString.h"

#if defined ( USE_AB3 ) && defined( USE_ABCOMM )
class [[rt::auto_descriptor]] MyClass : public MyBaseClass
{
public:
    MyString sAddresses;
    MyIntArray nPortIndexes;
     [[rt::type_descriptor("RTType_int")]] int32_t nStartBitPos;
     [[rt::type_descriptor("RTType_int")]] int32_t nDataBitLength;
    MyIntArray nPortPrio;
};
#endif

#endif
