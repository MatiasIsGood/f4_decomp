// src/f4staging/f4blk_142240000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142246130
namespace f4m_142246130 {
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
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    FUN_142087060(&arValue, &check, &arOut);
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

template <class Leading, class T1>
class UnboxArgV1
{
public:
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
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x28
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

    T4 a3;                                  // +0x30
};

template class UnboxArgV4<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, long>;
}
}
}

// src: PC_PDB_2019 0x142246130
}   // namespace f4m_142246130

// @f4 0x1422461b0
namespace f4m_1422461b0 {
struct Context_142245810;
struct Object_142245c40;
struct Variant_142245810;

struct Result_1422461b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Context_1422461b0 {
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

struct Frame_1422461b0 {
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
};

struct Source_1422461b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Variant_1422461b0 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};
void FUN_142245460(Object_142245c40*,void*,void*,uint32_t,void*,void*);
void FUN_1420852c0(Context_142245810*,const void*,Variant_142245810*,uint64_t*);
void FUN_1420c6b30(Variant_142245810*);
void FUN_1420c6890(Variant_142245810*);
extern char DAT_142f09120;

inline void Variant_1422461b0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30((Variant_142245810*)this);
        else
            FUN_1420c6890((Variant_142245810*)this);
    }
}

Result_1422461b0* FUN_1422461b0(Result_1422461b0* self, Context_1422461b0* context, void* arg3, uint32_t count, Frame_1422461b0* frame, Source_1422461b0* source)
{
    FUN_142245460((Object_142245c40*)self, (void*)context, arg3, count, (void*)frame, (void*)source);
    uint64_t* slot = (count > 2) ? &frame->unk40 : &source->unk10;
    self->unk28 = (uint64_t)slot;
    self->unk30 = source->unk30;
    if (context->flag == 0 && count > 3) {
        Variant_1422461b0 variant;
        variant.bits = 0;
        variant.value = 0;
        FUN_1420852c0((Context_142245810*)context, &DAT_142f09120, (Variant_142245810*)&variant, &frame->unk60);
        self->unk30 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_1422461b0

// @f4 0x142246290
namespace f4m_142246290 {
extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* FUN_142087060(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" bool FUN_142086f10(const void* apValue);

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

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x10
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

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = FUN_142086f10(&arValue);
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
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, long, unsigned long, unsigned long, unsigned long, bool>;
}
}
}

// src: PC_PDB_2019 0x142246290
}   // namespace f4m_142246290

// @f4 0x142246310
namespace f4m_142246310 {
extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* FUN_1420872e0(const void* apValue, void* apCheckResult, double* apdValue);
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
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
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
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    FUN_1420872e0(&arValue, &check, &arOut);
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

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, double, double, double, double, double>;
}
}
}

// src: PC_PDB_2019 0x142246310
}   // namespace f4m_142246310

// @f4 0x1422463a0
namespace f4m_1422463a0 {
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
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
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

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1422463a0
}   // namespace f4m_1422463a0

// @f4 0x142246430
namespace f4m_142246430 {
struct Context_142245810;
struct Variant_142245810;

struct Result_142246430 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Context_142246430 {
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

struct Source_142246430 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Frame_142246430 {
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
};

struct Variant_142246430 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_142246430* FUN_142245ed0(Result_142246430* self, Context_142246430* context, void* arg3, uint32_t count, Frame_142246430* frame, Source_142246430* source);
void FUN_1420852c0(Context_142245810*,const void*,Variant_142245810*,uint64_t*);
void FUN_1420c6b30(Variant_142245810*);
void FUN_1420c6890(Variant_142245810*);
extern char DAT_142f09120;

inline void Variant_142246430::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30((Variant_142245810*)this);
        else
            FUN_1420c6890((Variant_142245810*)this);
    }
}

Result_142246430* FUN_142246430(Result_142246430* self, Context_142246430* context, void* arg3, uint32_t count, Frame_142246430* frame, Source_142246430* source)
{
    FUN_142245ed0(self, context, arg3, count, frame, source);
    self->unk30 = source->unk20;
    if (context->flag == 0 && count > 4) {
        Variant_142246430 variant;
        variant.bits = 0;
        variant.value = 0;
        FUN_1420852c0((Context_142245810*)context, &DAT_142f09120, (Variant_142245810*)&variant, &frame->unk80);
        self->unk30 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_142246430

// @f4 0x142246500
namespace f4m_142246500 {
struct Context_142245810;
struct Variant_142245810;

struct Result_142246500 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Context_142246500 {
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

struct Source_142246500 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Frame_142246500 {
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
};

struct Variant_142246500 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_142246500* FUN_142246070(Result_142246500* self, Context_142246500* context, void* arg3, uint32_t count, Frame_142246500* frame, Source_142246500* source);
void FUN_1420852c0(Context_142245810*,const void*,Variant_142245810*,uint64_t*);
void FUN_1420c6b30(Variant_142245810*);
void FUN_1420c6890(Variant_142245810*);
extern char DAT_142f09060;

inline void Variant_142246500::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30((Variant_142245810*)this);
        else
            FUN_1420c6890((Variant_142245810*)this);
    }
}

Result_142246500* FUN_142246500(Result_142246500* self, Context_142246500* context, void* arg3, uint32_t count, Frame_142246500* frame, Source_142246500* source)
{
    FUN_142246070(self, context, arg3, count, frame, source);
    self->unk30 = source->unk20;
    if (context->flag == 0 && count > 4) {
        Variant_142246500 variant;
        variant.bits = 0;
        variant.value = 0;
        FUN_1420852c0((Context_142245810*)context, &DAT_142f09060, (Variant_142245810*)&variant, &frame->unk80);
        self->unk30 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_142246500

// @f4 0x1422465d0
namespace f4m_1422465d0 {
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
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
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

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leadingArgument;              // +0x10
    T1 a0;                                  // +0x18
    T2 a1;                                  // +0x20
    T3 a2;                                  // +0x28
    T4 a3;                                  // +0x30
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x38
};

template class UnboxArgV5<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, long, long>;
}
}
}

// src: PC_PDB_2019 0x1422465d0
}   // namespace f4m_1422465d0

// @f4 0x142246660
namespace f4m_142246660 {
// src: PC_PDB_2019 0x142246660

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class VM;

namespace Instances { namespace fl_geom { class Point; } }

// Result of a Value conversion.
class CheckResult
{
public:
    unsigned char Code;
};

class Value
{
public:
    unsigned long      Flags;   // 0x00
    unsigned long      Unused;  // 0x04
    unsigned long long Bonus;   // 0x08
    union VU
    {
        void*              Obj;
        long long          Int;
        double             Num;
        unsigned long long Words[2];
    } value;                    // 0x10

    CheckResult Convert2UInt32(unsigned long& result) const;
};

class VM
{
public:
    unsigned char Reserved[0xa8];
    bool HandleException;       // 0xa8
};

// Default-argument store: a const reference parameter is kept as the
// underlying object so a caller can bind the default directly to it.
template <class T>
struct DefArgStore { typedef T Type; };
template <class T>
struct DefArgStore<const T&> { typedef T Type; };

template <class T1>
struct DefArgs1
{
    T1 Arg1;
};

template <class T1, class T2>
struct DefArgs2 : public DefArgs1<T1>
{
    T2 Arg2;
};

template <class T1, class T2, class T3>
struct DefArgs3 : public DefArgs2<T1, T2>
{
    typename DefArgStore<T3>::Type Arg3;
};

template <class T1, class T2, class T3, class T4>
struct DefArgs4 : public DefArgs3<T1, T2, T3>
{
    T4 Arg4;
};

template <class T1, class T2, class T3, class T4, class T5>
struct DefArgs5 : public DefArgs4<T1, T2, T3, T4>
{
    T5 Arg5;
};

// Holds up to four unboxed arguments of one call.
template <class T1, class T2, class T3, class T4, class T5>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv,
               const DefArgs4<T2, T3, T4, T5>& da);

protected:
    VM*    pVM;      // 0x00
    Value* pResult;  // 0x08
    T1     Result;   // 0x10
    T2     Arg1;     // 0x18
    T3     Arg2;     // 0x20
    T4     Arg3;     // 0x28
    T5     Arg4;     // 0x30
};

// Unboxes the fifth argument of a call.
template <class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV5 : public UnboxArgV4<T1, T2, T3, T4, T5>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv,
               const DefArgs5<T2, T3, T4, T5, T6>& da);

    T6 Arg5;         // 0x38
};

template <class T1, class T2, class T3, class T4, class T5, class T6>
UnboxArgV5<T1, T2, T3, T4, T5, T6>::UnboxArgV5(
    VM& vm, Value& result, unsigned int argc, const Value* argv,
    const DefArgs5<T2, T3, T4, T5, T6>& da)
    : UnboxArgV4<T1, T2, T3, T4, T5>(vm, result, argc, argv, da),
      Arg5(da.Arg5)
{
    if (!vm.HandleException && argc > 4)
        argv[4].Convert2UInt32(Arg5);
}

typedef Instances::fl_geom::Point* PointPtr;

template class UnboxArgV5<bool, PointPtr, unsigned long, const Value&, PointPtr,
                          unsigned long>;

}}}
}   // namespace f4m_142246660

// @f4 0x1422466f0
namespace f4m_1422466f0 {
extern "C" void* FUN_1420872e0(const void* apValue, void* apCheckResult, double* apdValue);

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
        double dValue;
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

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T, class U, class V, class W, class X, class Y>
struct DefArgs6 : DefArgs5<T, U, V, W, X>
{
    Y _5;                                   // +0x20
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    FUN_1420872e0(&arValue, &check, &arOut);
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);

    T5 a4;                                  // +0x30
};

template <class Leading, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<Leading, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
        : UnboxArgV5<Leading, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
    {
        if (!vm.HandleException && argc > 5)
            UnboxValue<T6>(argv[5], a5);
    }

    T6 a5;                                  // +0x38
};

template class UnboxArgV6<const Value, double, double, double, double, double, double>;
}
}
}

// src: PC_PDB_2019 0x1422466f0
}   // namespace f4m_1422466f0

// @f4 0x142246780
namespace f4m_142246780 {
struct Context_142246430;
struct Frame_142246430;
struct Result_142246430;
struct Source_142246430;

struct Result_142246780 {
    uint8_t unk00[0x38];
    uint8_t flag;                
};

struct Arg1_142246780 {
    uint8_t unk00[0xa8];
    uint8_t flag;                
};

struct Arg4_142246780 {
    uint8_t unk00[0xa0];
    uint8_t unkA0;               
};

struct Arg5_142246780 {
    uint8_t unk00[0x28];
    uint8_t flag;                
};
Result_142246430* FUN_142246430(Result_142246430*, Context_142246430*, void*, uint32_t, Frame_142246430*, Source_142246430*);
bool FUN_142086f10(void* object);

Result_142246780* FUN_142246780(Result_142246780* result, Arg1_142246780* arg1, void* arg2, uint32_t arg3, Arg4_142246780* arg4, Arg5_142246780* arg5)
{
    FUN_142246430(reinterpret_cast<Result_142246430*>(result), reinterpret_cast<Context_142246430*>(arg1), arg2, arg3, reinterpret_cast<Frame_142246430*>(arg4), reinterpret_cast<Source_142246430*>(arg5));
    result->flag = arg5->flag;
    if (arg1->flag == 0 && arg3 > 5)
        result->flag = FUN_142086f10(&arg4->unkA0);
    return result;
}
}   // namespace f4m_142246780

// @f4 0x142246800
namespace f4m_142246800 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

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

namespace Instances {
namespace fl { class Object; }
namespace fl_geom { class Matrix; class ColorTransform; class Rectangle; }
}

template <class T0, class T1, class T2, class T3, class T4> struct DefArgs5
{
    T0 _0;
    T1 _1;
    T2 _2;
    T3 _3;
    T4 _4;
};

template <class T0, class T1, class T2, class T3, class T4, class T5> struct DefArgs6 : public DefArgs5<T0, T1, T2, T3, T4>
{
    T5 _5;
};

template <class T0, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);
    char pad[0x38];
};

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<T0, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da);
    T6 a5;
};

// src: PC_PDB_2019 0x142246800
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
UnboxArgV6<T0, T1, T2, T3, T4, T5, T6>::UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
    : UnboxArgV5<T0, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
{
    if (!vm.HandleException && argc > 5)
        a5 = argv[5].Convert2Boolean();
}

template class UnboxArgV6<const Value, Instances::fl::Object*, Instances::fl_geom::Matrix*, Instances::fl_geom::ColorTransform*, const ASString&, Instances::fl_geom::Rectangle*, bool>;

}}}
}   // namespace f4m_142246800

// @f4 0x142246880
namespace f4m_142246880 {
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
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T, class U, class V, class W, class X, class Y>
struct DefArgs6 : DefArgs5<T, U, V, W, X>
{
    Y _5;                                   // +0x20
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

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leadingArgument;              // +0x10
    T1 a0;                                  // +0x18
    T2 a1;                                  // +0x20
    T3 a2;                                  // +0x28
    T4 a3;                                  // +0x30
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);

    T5 a4;                                  // +0x38
};

template <class Leading, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<Leading, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
        : UnboxArgV5<Leading, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
    {
        if (!vm.HandleException && argc > 5)
            UnboxValue<T6>(argv[5], a5);
    }

    T6 a5;                                  // +0x40
};

template class UnboxArgV6<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, long, long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142246880
}   // namespace f4m_142246880

// @f4 0x142246950
namespace f4m_142246950 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb3f0[];
void FUN_142216d90(void*);

void* FUN_142246950(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142edb3f0;
    apArg1->m78 = 0x15;
    return apArg1;
}
}   // namespace f4m_142246950

// @f4 0x142246980
namespace f4m_142246980 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb370[];
void FUN_142216df0(void*);

void* FUN_142246980(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142edb370;
    apArg1->m78 = 0x15;
    return apArg1;
}
}   // namespace f4m_142246980

// @f4 0x1422469b0
namespace f4m_1422469b0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142246ed0(ConstructedObject* object);

extern const char DAT_142edb2c0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1422469b0(ConstructedObject* object)
{
    FUN_142246ed0(object);
    object->vtable = &DAT_142edb2c0;
    return object;
}
}   // namespace f4m_1422469b0

// @f4 0x1422469e0
namespace f4m_1422469e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edafe0[];
void FUN_142166e80(void*);

void* FUN_1422469e0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edafe0;
    return apArg1;
}
}   // namespace f4m_1422469e0

// @f4 0x142246a10
namespace f4m_142246a10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
};

extern unsigned char DAT_142edb040[];
void FUN_14205f840(void*);

void* FUN_142246a10(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142edb040;
    apArg1->m50 = 2;
    apArg1->m54 = 3;
    return apArg1;
}
}   // namespace f4m_142246a10

// @f4 0x142246a40
namespace f4m_142246a40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb700[];
void FUN_142216d90(void*);

void* FUN_142246a40(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142edb700;
    apArg1->m78 = 0x16;
    return apArg1;
}
}   // namespace f4m_142246a40

// @f4 0x142246a70
namespace f4m_142246a70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb680[];
void FUN_142216df0(void*);

void* FUN_142246a70(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142edb680;
    apArg1->m78 = 0x16;
    return apArg1;
}
}   // namespace f4m_142246a70

// @f4 0x142246aa0
namespace f4m_142246aa0 {
extern uint8_t DAT_142edb5d0[];
extern void FUN_142246ed0(void);

uint64_t * FUN_142246aa0(uint64_t *argument1)
{
  FUN_142246ed0();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edb5d0);
  argument1[0xe] = 0;
  *(uint32_t *)(argument1 + 0xf) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x7c) = 1;
  return argument1;
}
}   // namespace f4m_142246aa0

// @f4 0x142246ad0
namespace f4m_142246ad0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edb570[];
void FUN_142166e80(void*);

void* FUN_142246ad0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edb570;
    return apArg1;
}
}   // namespace f4m_142246ad0

// @f4 0x142246b00
namespace f4m_142246b00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edb4f0[];
void FUN_142166ee0(void*);

void* FUN_142246b00(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142edb4f0;
    return apArg1;
}
}   // namespace f4m_142246b00

// @f4 0x142246b30
namespace f4m_142246b30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    unsigned char m60; // +0x60
    uint8_t pad61[0x3];
    int m64; // +0x64
};

extern unsigned char DAT_142edb450[];
void FUN_142166f40(void*);

void* FUN_142246b30(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m0 = DAT_142edb450;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = 1;
    apArg1->m64 = 0;
    return apArg1;
}
}   // namespace f4m_142246b30

// @f4 0x142246b70
namespace f4m_142246b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edbba0[];
void FUN_142166e80(void*);

void* FUN_142246b70(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edbba0;
    return apArg1;
}
}   // namespace f4m_142246b70

// @f4 0x142246ba0
namespace f4m_142246ba0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
};

extern unsigned char DAT_142edbc00[];
void FUN_14205f840(void*);

void* FUN_142246ba0(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142edbc00;
    apArg1->m50 = 8;
    apArg1->m54 = 4;
    apArg1->m58 = 2;
    apArg1->m5c = 1;
    return apArg1;
}
}   // namespace f4m_142246ba0

// @f4 0x142246be0
namespace f4m_142246be0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edb960[];
void FUN_142166e80(void*);

void* FUN_142246be0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edb960;
    return apArg1;
}
}   // namespace f4m_142246be0

// @f4 0x142246c10
namespace f4m_142246c10 {
extern uint8_t DAT_142c9f3ac[];
extern uint8_t DAT_142edb9c0[];
extern void FUN_14205f840(void);

uint64_t * FUN_142246c10(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edb9c0);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142c9f3ac);
  argument1[0xb] = (uint64_t)"alpha";
  argument1[0xc] = (uint64_t)"darken";
  argument1[0xd] = (uint64_t)"difference";
  argument1[0xe] = (uint64_t)"erase";
  argument1[0xf] = (uint64_t)"hardlight";
  argument1[0x10] = (uint64_t)"invert";
  argument1[0x11] = (uint64_t)"layer";
  argument1[0x12] = (uint64_t)"lighten";
  argument1[0x13] = (uint64_t)"multiply";
  argument1[0x14] = (uint64_t)"normal";
  argument1[0x15] = (uint64_t)"overlay";
  argument1[0x16] = (uint64_t)"screen";
  argument1[0x17] = (uint64_t)"subtract";
  return argument1;
}
}   // namespace f4m_142246c10

// @f4 0x142246cf0
namespace f4m_142246cf0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edbd30[];
void FUN_142166e80(void*);

void* FUN_142246cf0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edbd30;
    return apArg1;
}
}   // namespace f4m_142246cf0

// @f4 0x142246d20
namespace f4m_142246d20 {
extern uint8_t DAT_142c9c200[];
extern uint8_t DAT_142edbd90[];
extern void FUN_14205f840(void);

uint64_t * FUN_142246d20(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edbd90);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142c9c200);
  argument1[0xb] = (uint64_t)"round";
  argument1[0xc] = (uint64_t)"square";
  return argument1;
}
}   // namespace f4m_142246d20

// @f4 0x142246d80
namespace f4m_142246d80 {
struct Source_142241fb0;

struct Variant_142246d80 {
    int32_t bits;      
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint32_t unk20;    
};
void FUN_14207db50(Source_142241fb0*);
void FUN_14207dae0(Source_142241fb0*);

Variant_142246d80* FUN_142246d80(Variant_142246d80* dest, Variant_142246d80* src)
{
    dest->bits = src->bits;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;
    dest->unk18 = src->unk18;

    int32_t bitsCopy = src->bits;
    if ((bitsCopy & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_14207db50((Source_142241fb0*)src);
        else
            FUN_14207dae0((Source_142241fb0*)src);
    }

    dest->unk20 = src->unk20;
    return dest;
}
}   // namespace f4m_142246d80

// @f4 0x142246df0
namespace f4m_142246df0 {
struct Source_142241fb0;

struct Source_142246df0 {
    uint32_t flags;      
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Result_142246df0 {
    uint32_t flags;      
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t value;      
};
void FUN_14207db50(Source_142241fb0*);
void FUN_14207dae0(Source_142241fb0*);

Result_142246df0* FUN_142246df0(Result_142246df0* result, uint32_t value, Source_142246df0* source)
{
    result->flags = source->flags;
    result->unk08 = source->unk08;
    result->unk10 = source->unk10;
    result->unk18 = source->unk18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            FUN_14207db50(reinterpret_cast<Source_142241fb0*>(source));
        else
            FUN_14207dae0(reinterpret_cast<Source_142241fb0*>(source));
    }

    result->value = value;
    return result;
}
}   // namespace f4m_142246df0

// @f4 0x142246e70
namespace f4m_142246e70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb260[];
void FUN_142216d90(void*);

void* FUN_142246e70(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142edb260;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace f4m_142246e70

// @f4 0x142246ea0
namespace f4m_142246ea0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edb1e0[];
void FUN_142216df0(void*);

void* FUN_142246ea0(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142edb1e0;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace f4m_142246ea0

// @f4 0x142246ed0
namespace f4m_142246ed0 {
extern const void* DAT_142edb130[];
extern const void* DAT_142edc630[];

namespace Scaleform {

struct AllocInfo {
    unsigned int StatId;
};

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info = 0);
};

class RefCountImplCore {
public:
    volatile int RefCount;

    RefCountImplCore() {
        RefCount = 1;
    }

    virtual ~RefCountImplCore();
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}

    Ptr<T>& operator=(T* p) {
        if (pObject)
            pObject->Base.Release();
        pObject = p;
        return *this;
    }
};

namespace GFx {

class DisplayObject;

namespace AS3 {

template <int Stat>
struct PtrReleaseProxy {
    RefCountVImpl Base;
    void* Data;
    size_t Size;
    size_t Capacity;

    PtrReleaseProxy() : Base() {
        *reinterpret_cast<const void**>(&Base) = DAT_142edc630;
        Data = 0;
        Size = 0;
        Capacity = 0;
    }

    void* operator new(size_t sz, const void* thisPtr);
    void operator delete(void*, const void*) {}
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
};

namespace InstanceTraits {
class Traits;
}

namespace Instances {

namespace fl_events {
class EventDispatcher {
public:
    const void* pVtable;
    uint64_t f08[10];

protected:
    EventDispatcher(InstanceTraits::Traits& t);
};
}

namespace fl_display {

class LoaderInfo;

class DisplayObjectBase : public fl_events::EventDispatcher {
protected:
    DisplayObjectBase(InstanceTraits::Traits& t) : fl_events::EventDispatcher(t) {
        pVtable = DAT_142edb130;
    }
};

class DisplayObject : public DisplayObjectBase {
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;

protected:
    DisplayObject(InstanceTraits::Traits& t);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

template <int Stat>
inline void* Scaleform::GFx::AS3::PtrReleaseProxy<Stat>::operator new(size_t sz, const void* thisPtr) {
    Scaleform::AllocInfo info;
    info.StatId = Stat;
    return DAT_146577eb0->AllocAutoHeap(thisPtr, sz, &info);
}

// src: PC_PDB_2019 0x142246ed0
Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::DisplayObject(
    Scaleform::GFx::AS3::InstanceTraits::Traits& t)
    : DisplayObjectBase(t)
    , pLoaderInfo()
    , pDispObj()
    , pReleaseProxy()
{
    pReleaseProxy = new (this) PtrReleaseProxy<328>();
}
}   // namespace f4m_142246ed0

// @f4 0x142246f80
namespace f4m_142246f80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edbf90[];
void FUN_142216d90(void*);

void* FUN_142246f80(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142edbf90;
    apArg1->m78 = 0x18;
    return apArg1;
}
}   // namespace f4m_142246f80

// @f4 0x142246fb0
namespace f4m_142246fb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142edbf10[];
void FUN_142216df0(void*);

void* FUN_142246fb0(Object* apArg1)
{
    FUN_142216df0(apArg1);
    apArg1->m0 = DAT_142edbf10;
    apArg1->m78 = 0x18;
    return apArg1;
}
}   // namespace f4m_142246fb0

// @f4 0x142246fe0
namespace f4m_142246fe0 {
// src: PC_PDB_2019 0x142246fe0
extern void* DAT_142edbe60;
void FUN_142246ed0(void* self, void* traits);

struct DisplayObjectContainer
{
    void* vtable;
    char between[0x68];
    unsigned __int64 field70;
};

DisplayObjectContainer* FUN_142246fe0(DisplayObjectContainer* self, void* traits)
{
    FUN_142246ed0(self, traits);
    void* vtable = &DAT_142edbe60;
    unsigned __int64* field = &self->field70;
    *field = 0;
    self->vtable = vtable;
    return self;
}
}   // namespace f4m_142246fe0
