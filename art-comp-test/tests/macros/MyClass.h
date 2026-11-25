#ifndef __MY_CLASS_H__
#define __MY_CLASS_H__

#include "Config.h"

#if defined(XXX)

#ifndef LINUX
enum class [[rt::auto_descriptor]] EnumWin { WIN1 };
#endif

#ifdef QQQ
class [[rt::auto_descriptor]] MyClass1 {};
#elif defined(YYY)
class [[rt::auto_descriptor]] MyClass2 {
#ifdef ZZZ
public:
    // conditional compilation for field descriptors is not yet supported
    // So if ZZZ is not defined, generated field descriptor will give
    // compilation errors for RTOffsetOf( MyClass2, z ):
    // error: ‘class MyClass2’ has no member named ‘z’
    int z;
#endif
};
#else
class [[rt::auto_descriptor]] MyClass3 {
public:
    char str[32];
    int num;
    int* p;
};
#endif
class [[rt::auto_descriptor]] MyClass {};
#endif

#ifndef LINUX
enum [[rt::auto_descriptor]] MyEnum { RED };
#endif

#endif
