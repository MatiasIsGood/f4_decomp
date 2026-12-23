// src/f4staging/f4blk_142240000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422450c0
namespace f4m_1422450c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void FUN_142087060(void*, void*, void*);

Object* FUN_1422450c0(Object* vm, Object5* a_result, void* argc, int argv, Object6* da, Object2* apArg6)
{
    StackObj58 tmp;
    vm->m8 = argc;
    vm->m0 = a_result;
    vm->m10 = 0;
    Object3* sub = (Object3*)&vm->m18;
    sub->m0 = apArg6->m0;
    if (argv != 0)
    {
        FUN_142087060(da, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&vm->m20;
    sub2->m0 = apArg6->m4;
    if (a_result->ma8 == 0 && (unsigned int)argv > 1)
    {
        FUN_142087060(&da->m20, &tmp, sub2);
    }
    return vm;
}
}   // namespace f4m_1422450c0

// @f4 0x142245150
namespace f4m_142245150 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" char DAT_142ed8680;
extern "C" void* FUN_142087060(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_142087920(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
};
}
}

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    FUN_142087060(&arValue, &check, &arOut);
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut);

template <>
__forceinline void UnboxValue<Instances::fl_display::DisplayObject*>(VM& arVM, const Value& arValue,
                                                                   Instances::fl_display::DisplayObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142ed8680, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::DisplayObject*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        FUN_142087920(&arValue, &check, &arOut);
    }
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading()
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    A0 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject*,
                          long>;
}
}
}

// src: PC_PDB_2019 0x142245150
}   // namespace f4m_142245150

// @f4 0x142245220
namespace f4m_142245220 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void* FUN_142088350(void*, void*, void*);

Object* FUN_142245220(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m18;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        FUN_142088350(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m20;
    sub2->m0 = apArg6->m4;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        FUN_142088350(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace f4m_142245220

// @f4 0x1422452b0
namespace f4m_1422452b0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142f0d050;
extern "C" char DAT_142f09060;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned long ulValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_geom
{
class Rectangle
{
};
}

namespace fl_filters
{
class BitmapFilter
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f09060, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_filters::BitmapFilter*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f0d050, &temp, &arValue);
    arOut = static_cast<Instances::fl_filters::BitmapFilter*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->m_leading.pObject = 0;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle*,
                          Instances::fl_filters::BitmapFilter*>;
}
}
}

// src: PC_PDB_2019 0x1422452b0
}   // namespace f4m_1422452b0

// @f4 0x1422453d0
namespace f4m_1422453d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void FUN_1420872e0(void*, void*, void*);

Object* FUN_1422453d0(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m18;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        FUN_1420872e0(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m20;
    sub2->m0 = apArg6->m8;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        FUN_1420872e0(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace f4m_1422453d0

// @f4 0x142245460
namespace f4m_142245460 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142f09120;
extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned long ulValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    FUN_142088350(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_geom
{
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f09120, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading(0)
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<bool, Instances::fl_geom::Point*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245460
}   // namespace f4m_142245460

// @f4 0x142245530
namespace f4m_142245530 {
extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* FUN_142087060(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    FUN_142087060(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    FUN_142088350(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue<T3>(argv[2], a2);
    }

    T3 a2;                                  // +0x20
};

template class UnboxArgV3<const Value, long, long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245530
}   // namespace f4m_142245530

// @f4 0x1422455b0
namespace f4m_1422455b0 {
extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* FUN_142087060(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    FUN_142087060(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    FUN_142088350(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue<T3>(argv[2], a2);
    }

    T3 a2;                                  // +0x20
};

template class UnboxArgV3<const Value, long, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1422455b0
}   // namespace f4m_1422455b0

// @f4 0x142245630
namespace f4m_142245630 {
struct Context_142245810;
struct Variant_142245810;

struct Result_142245630 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Context_142245630 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint8_t flag;   
};

struct Source_142245630 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Frame_142245630 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct Variant_142245630 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_142245630* FUN_142243f20(Result_142245630* self, Context_142245630* context, void* arg3, uint32_t count, Frame_142245630* frame, Source_142245630* source);
void FUN_1420852c0(Context_142245810*,const void*,Variant_142245810*,uint64_t*);
void FUN_1420c6b30(Variant_142245810*);
void FUN_1420c6890(Variant_142245810*);
extern char DAT_142f09060;

inline void Variant_142245630::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30((Variant_142245810*)this);
        else
            FUN_1420c6890((Variant_142245810*)this);
    }
}

Result_142245630* FUN_142245630(Result_142245630* self, Context_142245630* context, void* arg3, uint32_t count, Frame_142245630* frame, Source_142245630* source)
{
    FUN_142243f20(self, context, arg3, count, frame, source);
    self->unk20 = source->unk08;
    if (context->flag == 0 && count > 2) {
        Variant_142245630 variant;
        variant.bits = 0;
        variant.value = 0;
        FUN_1420852c0((Context_142245810*)context, &DAT_142f09060, (Variant_142245810*)&variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_142245630

// @f4 0x142245700
namespace f4m_142245700 {
namespace Scaleform { namespace GFx { namespace AS3 {

// The outcome of a conversion: false when it raised an AS3 exception.
class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}

    bool Result;
};

class Value {
public:
    CheckResult Convert2Number(double& result) const;

    uint8_t unk00[0x20];
};

class VM {
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;   // 0xa8
};

// Default values of the arguments of a thunked call.
template <typename T1, typename T2>
struct DefArgs2 {
    T1 d0;
    T2 d1;
};

template <typename T1, typename T2, typename T3>
struct DefArgs3 : DefArgs2<T1, T2> {
    T3 d2;
};

template <typename R, typename T1, typename T2>
class UnboxArgV2 {
public:
    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T1, T2>& da);

    uint8_t unk00[0x20];
};

// Reads the third argument of a thunked call, or keeps its default when it is missing.
template <typename R, typename T1, typename T2, typename T3>
class UnboxArgV3 : public UnboxArgV2<R, T1, T2> {
public:
    typedef UnboxArgV2<R, T1, T2> TBase;

    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : TBase(vm, result, argc, argv, da)
        , a2(da.d2)
    {
        if (!vm.IsException() && argc > 2)
            argv[2].Convert2Number(a2);
    }

    T3 a2;
};

// src: PC_PDB_2019 0x142245700
template UnboxArgV3<const Value, double, double, double>::UnboxArgV3(VM&, Value&, unsigned, const Value*, const DefArgs3<double, double, double>&);

} } }
}   // namespace f4m_142245700

// @f4 0x142245790
namespace f4m_142245790 {
struct Result_142245790 {
    uint8_t unk00[0x20];
    uint8_t flag;               
};

struct Arg2_142245790 {
    uint8_t unk00[0xa8];
    uint8_t unkA8;              
};

struct Arg6_142245790 {
    uint8_t unk00[0x10];
    uint8_t flag;               
};

struct Arg5_142245790 {
    uint8_t unk00[0x40];
    uint8_t unk40;              
};

void FUN_1422440c0(void* self, void* arg2, void* arg3, uint32_t arg4, void* arg5, void* arg6);
bool FUN_142086f10(void* arg);

Result_142245790* FUN_142245790(Result_142245790* self, Arg2_142245790* arg2, void* arg3, uint32_t arg4, Arg5_142245790* arg5, Arg6_142245790* arg6)
{
    FUN_1422440c0(self, arg2, arg3, arg4, arg5, arg6);
    self->flag = arg6->flag;
    if (arg2->unkA8 == 0 && arg4 > 2)
        self->flag = FUN_142086f10(&arg5->unk40);
    return self;
}
}   // namespace f4m_142245790

// @f4 0x142245810
namespace f4m_142245810 {
// src: reasoned name
struct Result_142245810 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct Context_142245810 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint8_t flag;   // 0xa8
};

// src: reasoned name
struct Source_142245810 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: reasoned name
struct Frame_142245810 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: reasoned name
struct Variant_142245810 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_142245810* FUN_1422441e0(Result_142245810* self, Context_142245810* context, void* arg3, uint32_t count, Frame_142245810* frame, Source_142245810* source);
void FUN_1420852c0(Context_142245810* context, const void* name, Variant_142245810* out, uint64_t* slot);
void FUN_1420c6b30(Variant_142245810* variant);
void FUN_1420c6890(Variant_142245810* variant);
extern char DAT_142f09120;

inline void Variant_142245810::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
}

Result_142245810* FUN_142245810(Result_142245810* self, Context_142245810* context, void* arg3, uint32_t count, Frame_142245810* frame, Source_142245810* source)
{
    FUN_1422441e0(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant_142245810 variant;
        variant.bits = 0;
        variant.value = 0;
        FUN_1420852c0(context, &DAT_142f09120, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_142245810

// @f4 0x1422458e0
namespace f4m_1422458e0 {
// src: reasoned name
struct Result_1422458e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct Context_1422458e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint8_t flag;   // 0xa8
};

// src: reasoned name
struct Source_1422458e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: reasoned name
struct Frame_1422458e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: reasoned name
struct Variant_1422458e0 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_1422458e0* FUN_142244730(Result_1422458e0* self, Context_1422458e0* context, void* arg3, uint32_t count, Frame_1422458e0* frame, Source_1422458e0* source);
void FUN_1420852c0(Context_1422458e0* context, const void* name, Variant_1422458e0* out, uint64_t* slot);
void FUN_1420c6b30(Variant_1422458e0* variant);
void FUN_1420c6890(Variant_1422458e0* variant);
extern char DAT_142f0a070;

inline void Variant_1422458e0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
}

Result_1422458e0* FUN_1422458e0(Result_1422458e0* self, Context_1422458e0* context, void* arg3, uint32_t count, Frame_1422458e0* frame, Source_1422458e0* source)
{
    FUN_142244730(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant_1422458e0 variant;
        variant.bits = 0;
        variant.value = 0;
        FUN_1420852c0(context, &DAT_142f0a070, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_1422458e0

// @f4 0x1422459b0
namespace f4m_1422459b0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* FUN_142087920(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
};
class Vector_double
{
};
}
}

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        FUN_142087920(&arValue, &check, &arOut);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    typename StoredArg<T1>::Type a0;        // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    typename StoredArg<T2>::Type a1;        // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    typedef typename StoredArg<T3>::Type A2;

    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    A2 a2;                                  // +0x20
};

template class UnboxArgV3<const Value, Instances::fl_vec::Vector_int*, Instances::fl_vec::Vector_double*,
                          const ASString&>;
}
}
}

// src: PC_PDB_2019 0x1422459b0
}   // namespace f4m_1422459b0

// @f4 0x142245b40
namespace f4m_142245b40 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    bool Convert2Boolean() const;
};

template <class T> class SPtr;
namespace Instances { namespace fl_geom { class Rectangle; } }

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    char pad[0x28];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

// src: PC_PDB_2019 0x142245b40
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
}

template class UnboxArgV3<SPtr<Instances::fl_geom::Rectangle>, unsigned long, unsigned long, bool>;

}}}
}   // namespace f4m_142245b40

// @f4 0x142245bc0
namespace f4m_142245bc0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    bool Convert2Boolean() const;
};

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    char pad[0x28];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

// src: PC_PDB_2019 0x142245bc0
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
}

template class UnboxArgV3<bool, double, double, bool>;

}}}
}   // namespace f4m_142245bc0

// @f4 0x142245c40
namespace f4m_142245c40 {
struct Object_142245c40
{
    uint8_t unk00[0x28];
    void* unk28;                  
};

void FUN_142245460(Object_142245c40* self, void* arg1, void* arg2, uint32_t mode, void* arg4, void* arg5);

Object_142245c40* FUN_142245c40(Object_142245c40* self, void* arg1, void* arg2, uint32_t mode, void* arg4, void* arg5)
{
    FUN_142245460(self, arg1, arg2, mode, arg4, arg5);

    void* result;
    if (mode > 2)
        result = (uint8_t*)arg4 + 0x40;
    else
        result = (uint8_t*)arg5 + 0x10;

    self->unk28 = result;
    return self;
}
}   // namespace f4m_142245c40

// @f4 0x142245ca0
namespace f4m_142245ca0 {
extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* FUN_142087060(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x0c
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    FUN_142087060(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    FUN_142088350(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue<T4>(argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, long, unsigned long, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245ca0
}   // namespace f4m_142245ca0

// @f4 0x142245d20
namespace f4m_142245d20 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class CheckResult { public: bool b; };

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    CheckResult Convert2Number(double& v) const;
};

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2, class T3> struct DefArgs4 : public DefArgs3<T0, T1, T2>
{
    T3 _3;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    char pad[0x20];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

template <class T0, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<T0, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);
    T4 a3;
};

// src: PC_PDB_2019 0x142245d20
template <class T0, class T1, class T2, class T3, class T4>
UnboxArgV4<T0, T1, T2, T3, T4>::UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
    : UnboxArgV3<T0, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
{
    if (!vm.HandleException && argc > 3)
        argv[3].Convert2Number(a3);
}

template UnboxArgV4<const Value, double, double, double, double>::UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<double, double, double, double>& da);

}}}
}   // namespace f4m_142245d20

// @f4 0x142245db0
namespace f4m_142245db0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142ee1c10;
extern "C" char DAT_142f09060;
extern "C" bool FUN_142086f10(const void* apValue);
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = FUN_142086f10(&arValue);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Matrix
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::BitmapData*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142ee1c10, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::BitmapData*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Matrix*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f09060, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Matrix*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(vm, argv[2], a2);
    }

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*,
                          bool, bool>;
}
}
}

// src: PC_PDB_2019 0x142245db0
}   // namespace f4m_142245db0

// @f4 0x142245e50
namespace f4m_142245e50 {
extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    FUN_142088350(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue<T4>(argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245e50
}   // namespace f4m_142245e50

// @f4 0x142245ed0
namespace f4m_142245ed0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142ed9c30;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::BitmapData*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142ed9c30, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::BitmapData*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, Instances::fl_display::BitmapData*>;
}
}
}

// src: PC_PDB_2019 0x142245ed0
}   // namespace f4m_142245ed0

// @f4 0x142245fa0
namespace f4m_142245fa0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142f0d050;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}

namespace fl_filters
{
class BitmapFilter
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_filters::BitmapFilter*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142f0d050, &temp, &arValue);
    arOut = static_cast<Instances::fl_filters::BitmapFilter*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, Instances::fl_filters::BitmapFilter*>;
}
}
}

// src: PC_PDB_2019 0x142245fa0
}   // namespace f4m_142245fa0
