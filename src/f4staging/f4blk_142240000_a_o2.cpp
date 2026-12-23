// src/f4staging/f4blk_142240000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14224a140
namespace f4m_14224a140 {
namespace Scaleform { namespace GFx { namespace AS3 {
struct VM { char unk00[0xa8]; bool bHandleException; };
struct VUnion { int VInt; int u4; long long u8; };
struct Value
{
    unsigned int Flags;
    unsigned int unk04;
    unsigned long long unk08;
    VUnion value;
};
struct UnboxArgV0long
{
    VM* vm;
    Value* pResult;
    int Result;
    void FUN_14224a140();
};
void UnboxArgV0long::FUN_14224a140()
{
    if (!vm->bHandleException)
    {
        Value* p = pResult;
        int r = Result;
        p->Flags = (p->Flags & ~0x1du) | 2;
        VUnion u;
        u.VInt = r;
        p->value = u;
    }
}
}}}
}   // namespace f4m_14224a140

// @f4 0x14224a180
namespace f4m_14224a180 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class VM
            {
            public:
                bool IsException() const { return HandleException; }

                uint8_t unk00[0xa8];
                bool HandleException;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUInt = 3,
                    kKindMask = 0x1F
                };

                union V1U
                {
                    uint32_t VUInt;
                    int32_t VInt;
                    double VNumber;
                    void* VObj;
                };

                union VU
                {
                    V1U _1;
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                    VU() {}
                    VU(uint32_t v) { _1.VUInt = v; }
                };

                void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
                void SetUInt32(uint32_t v)
                {
                    SetKind(kUInt);
                    value = VU(v);
                }

                uint32_t Flags;
                void* Bonus;
                VU value;
            };

            inline void ToValue(uint32_t v, Value& result) { result.SetUInt32(v); }

            template <class R>
            class UnboxArgV0
            {
            public:
                ~UnboxArgV0()
                {
                    if (!vm.IsException())
                        ToValue(r, result);
                }

                VM& vm;
                Value& result;
                R r;
            };

            template <class R, class A0>
            class UnboxArgV1 : public UnboxArgV0<R>
            {
            public:
                A0 a0;
            };

            template <class R, class A0, class A1>
            class UnboxArgV2 : public UnboxArgV1<R, A0>
            {
            public:
                ~UnboxArgV2();

                A1 a1;
            };

            // src: PC_PDB_2019 0x14224a180
            template <>
            UnboxArgV2<unsigned long, long, long>::~UnboxArgV2()
            {
            }
        }
    }
}
}   // namespace f4m_14224a180

// @f4 0x14224a1f0
namespace f4m_14224a1f0 {
// src: PC_PDB_2019 0x14224a1f0 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
// Destructor: unless the VM is in exception state, store the converted boolean into the result Value.
namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(bool v) { VBool = v; }
    union { bool VBool; unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetBool(bool b)
    {
        Flags = (Flags & ~0x1eu) | 1;
        value = ValueUnion(b);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct UnboxArgV1Bool {
    VM *vm;
    Value *result;
    bool r;
};
} } }
using namespace Scaleform::GFx::AS3;

void FUN_14224a1f0(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace f4m_14224a1f0

// @f4 0x14224a230
namespace f4m_14224a230 {
// src: PC_PDB_2019 0x14224a230
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void FUN_14224a230(Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long>* p)
{
    p->~UnboxArgV2();
}
}   // namespace f4m_14224a230

// @f4 0x14224a2f0
namespace f4m_14224a2f0 {
// src: PC_PDB_2019 0x14224a2f0
// Scaleform AS3 UnboxArgV3<long, Scaleform::GFx::AS3::Instances::fl_display::BitmapData*, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*, Scaleform::GFx::AS3::Instances::fl_geom::Point*>'s destructor: unless the VM is handling an exception, stores the returned long into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class BitmapData;
}
}

namespace Instances
{
namespace fl_geom
{
class Point;
}
}

namespace Instances
{
namespace fl_geom
{
class Rectangle;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV0<R>
{
    ~UnboxArgV3();

    A0 a0;
    A1 a1;
    A2 a2;
};

template <>
UnboxArgV3<long, Scaleform::GFx::AS3::Instances::fl_display::BitmapData*, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*, Scaleform::GFx::AS3::Instances::fl_geom::Point*>::~UnboxArgV3()
{
}
}
}
}
}   // namespace f4m_14224a2f0

// @f4 0x14224a340
namespace f4m_14224a340 {
// src: PC_PDB_2019 0x14224a340 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
// Destructor: unless the VM is in exception state, store the converted boolean into the result Value.
namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(bool v) { VBool = v; }
    union { bool VBool; unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetBool(bool b)
    {
        Flags = (Flags & ~0x1eu) | 1;
        value = ValueUnion(b);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct UnboxArgV1Bool {
    VM *vm;
    Value *result;
    bool r;
};
} } }
using namespace Scaleform::GFx::AS3;

void FUN_14224a340(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace f4m_14224a340

// @f4 0x14224a380
namespace f4m_14224a380 {
// src: PC_PDB_2019 0x14224a380
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void FUN_14224a380(Scaleform::GFx::AS3::UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long,Scaleform::GFx::AS3::Value const &>* p)
{
    p->~UnboxArgV3();
}
}   // namespace f4m_14224a380

// @f4 0x14224a430
namespace f4m_14224a430 {
// src: PC_PDB_2019 0x14224a430
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void FUN_14224a430(Scaleform::GFx::AS3::UnboxArgV4<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData*,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*,Scaleform::GFx::AS3::Instances::fl_geom::Point*,long>* p)
{
    p->~UnboxArgV4();
}
}   // namespace f4m_14224a430

// @f4 0x14224a470
namespace f4m_14224a470 {
// src: PC_PDB_2019 0x14224a470
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void FUN_14224a470(Scaleform::GFx::AS3::UnboxArgV4<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point*>* p)
{
    p->~UnboxArgV4();
}
}   // namespace f4m_14224a470

// @f4 0x14224a500
namespace f4m_14224a500 {
// src: PC_PDB_2019 0x14224a500
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void FUN_14224a500(Scaleform::GFx::AS3::UnboxArgV5<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData*,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*,Scaleform::GFx::AS3::Instances::fl_geom::Point*,long,long>* p)
{
    p->~UnboxArgV5();
}
}   // namespace f4m_14224a500

// @f4 0x14224a540
namespace f4m_14224a540 {
// src: PC_PDB_2019 0x14224a540
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void FUN_14224a540(Scaleform::GFx::AS3::UnboxArgV5<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long>* p)
{
    p->~UnboxArgV5();
}
}   // namespace f4m_14224a540

// @f4 0x14224a5b0
namespace f4m_14224a5b0 {
// src: PC_PDB_2019 0x14224a5b0
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void FUN_14224a5b0(Scaleform::GFx::AS3::UnboxArgV6<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData*,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*,Scaleform::GFx::AS3::Instances::fl_geom::Point*,long,long,unsigned long>* p)
{
    p->~UnboxArgV6();
}
}   // namespace f4m_14224a5b0

// @f4 0x14224a610
namespace f4m_14224a610 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224a610 : public Traits {
    virtual ~TraitsSub_14224a610();
};

TraitsSub_14224a610::~TraitsSub_14224a610() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224a610

// @f4 0x14224a690
namespace f4m_14224a690 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224a690 : public Traits {
    virtual ~TraitsSub_14224a690();
};

TraitsSub_14224a690::~TraitsSub_14224a690() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224a690

// @f4 0x14224a770
namespace f4m_14224a770 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x70];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_1420c6790(void*);
void FUN_14224aa70(void*);

void FUN_14224a770(Object* apArg1)
{
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
            FUN_14224aa70(apArg1);
            return;
        }
        if ((apArg1->m70->m20 & 0x3fffff) != 0)
        {
            void* value = apArg1->m70;
            apArg1->m70->m20 = apArg1->m70->m20 - 1;
            FUN_1420c6790(value);
        }
    }
    FUN_14224aa70(apArg1);
}
}   // namespace f4m_14224a770

// @f4 0x14224a7c0
namespace f4m_14224a7c0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224a7c0 : public Traits {
    virtual ~TraitsSub_14224a7c0();
};

TraitsSub_14224a7c0::~TraitsSub_14224a7c0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224a7c0

// @f4 0x14224a830
namespace f4m_14224a830 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    Object2* m48; // +0x48
    void* m50; // +0x50
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern unsigned char DAT_142edb450[];
void FUN_14206c290(void*);
void FUN_142128e20(void*);

void FUN_14224a830(Object* apArg1)
{
    apArg1->m0 = DAT_142edb450;
    if (apArg1->m50 != 0)
    {
        FUN_142128e20(apArg1->m50);
    }
    if (apArg1->m48 != 0)
    {
        apArg1->m48->vf2();
    }
    if (apArg1->m40 != 0)
    {
        FUN_142128e20(apArg1->m40);
    }
    FUN_14206c290(apArg1);
}
}   // namespace f4m_14224a830

// @f4 0x14224a880
namespace f4m_14224a880 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224a880 : public Traits {
    virtual ~TraitsSub_14224a880();
};

TraitsSub_14224a880::~TraitsSub_14224a880() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224a880

// @f4 0x14224a8f0
namespace f4m_14224a8f0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224a8f0 : public Traits {
    virtual ~TraitsSub_14224a8f0();
};

TraitsSub_14224a8f0::~TraitsSub_14224a8f0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224a8f0

// @f4 0x14224aa00
namespace f4m_14224aa00 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224aa00 : public Traits {
    virtual ~TraitsSub_14224aa00();
};

TraitsSub_14224aa00::~TraitsSub_14224aa00() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224aa00

// @f4 0x14224aa70
namespace f4m_14224aa70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    void* m28;
    uint8_t pad30[0x28];
    Object7* m58;
    Object2* m60;
    Object6* m68;
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
    uint8_t padc[0x61];
    unsigned char m6d;
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30;
    uint8_t pad38[0x48];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    Object5* m18;
};

struct Object5
{
    uint8_t pad0[0x94];
    unsigned char m94;
};

struct Object6
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char DAT_142edb130[];
extern "C" void FUN_1420c66d0(void*);
extern "C" void FUN_1420c6790(void*);
extern "C" void FUN_14210ec90(void*);
extern "C" void FUN_14210ecb0(void*);
extern "C" void FUN_142219160(void*);
extern "C" void FUN_14224f100(void*, void*);

void FUN_14224aa70(Object* apArg1)
{
    apArg1->m0 = DAT_142edb130;
    if (apArg1->m60 != 0)
    {
        FUN_1420c66d0((uint8_t*)apArg1->m60 + ((unsigned __int64)(unsigned int)apArg1->m60->m6d) * 4);
        Object3* sub = (Object3*)(((unsigned __int64)apArg1->m28) & 0xfffffffffffffffe);
        if ((sub->m80->m18->m94 & 4) != 0)
        {
            Object6* value6 = apArg1->m68;
            if (apArg1->m60 != 0)
            {
                ++apArg1->m60->m8;
            }
            if (value6->m10 != 0)
            {
                FUN_14210ecb0(value6->m10);
            }
            value6->m10 = apArg1->m60;
            Object3* sub2 = (Object3*)(((unsigned __int64)apArg1->m28) & 0xfffffffffffffffe);
            FUN_14224f100(sub2->m80->m18, apArg1->m68);
        }
    }
    if (apArg1->m68 != 0)
    {
        FUN_14210ec90(apArg1->m68);
    }
    if (apArg1->m60 != 0)
    {
        FUN_14210ecb0(apArg1->m60);
    }
    if (apArg1->m58 != 0)
    {
        if ((((unsigned __int64)apArg1->m58) & 1) != 0)
        {
            apArg1->m58 = (Object7*)((uint8_t*)apArg1->m58 - 1);
        }
        else
        {
            if ((apArg1->m58->m20 & 0x3fffff) != 0)
            {
                void* value11 = apArg1->m58;
                apArg1->m58->m20 = apArg1->m58->m20 - 1;
                FUN_1420c6790(value11);
            }
        }
    }
    return FUN_142219160(apArg1);
}
}   // namespace f4m_14224aa70

// @f4 0x14224ab70
namespace f4m_14224ab70 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224ab70 : public Traits {
    virtual ~TraitsSub_14224ab70();
};

TraitsSub_14224ab70::~TraitsSub_14224ab70() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224ab70

// @f4 0x14224abe0
namespace f4m_14224abe0 {
extern void* DAT_142edb760;

void FUN_14224aa70(void* object);
void FUN_1420c6790(void* object);

struct RefCounted_14224abe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;     
    uint32_t unk24;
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
};

void FUN_14224abe0(RefCounted_14224abe0* object)
{
    *(void**)object = &DAT_142edb760;

    uint64_t handle = object->unk70;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk70 = handle - 1;
            FUN_14224aa70(object);
            return;
        }

        RefCounted_14224abe0* inner = (RefCounted_14224abe0*)handle;
        uint32_t count = inner->flags;
        if ((count & 0x3fffff) != 0)
        {
            inner->flags = count - 1;
            FUN_1420c6790(inner);
        }
    }

    FUN_14224aa70(object);
}
}   // namespace f4m_14224abe0

// @f4 0x14224ac40
namespace f4m_14224ac40 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224ac40 : public Traits {
    virtual ~TraitsSub_14224ac40();
};

TraitsSub_14224ac40::~TraitsSub_14224ac40() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224ac40

// @f4 0x14224acb0
namespace f4m_14224acb0 {
struct RefCounted_14224acb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;   
};

struct Owner_14224acb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    RefCounted_14224acb0* ref;  
};

void FUN_1421aca00(RefCounted_14224acb0* ref);
void FUN_14206c290(Owner_14224acb0* self);

void FUN_14224acb0(Owner_14224acb0* self)
{
    RefCounted_14224acb0* ref = self->ref;
    if (--ref->refCount == 0)
        FUN_1421aca00(ref);
    FUN_14206c290(self);
}
}   // namespace f4m_14224acb0

// @f4 0x14224acf0
namespace f4m_14224acf0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224acf0 : public Traits {
    virtual ~TraitsSub_14224acf0();
};

TraitsSub_14224acf0::~TraitsSub_14224acf0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224acf0

// @f4 0x14224ad60
namespace f4m_14224ad60 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224ad60 : public Traits {
    virtual ~TraitsSub_14224ad60();
};

TraitsSub_14224ad60::~TraitsSub_14224ad60() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224ad60

// @f4 0x14224add0
namespace f4m_14224add0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void FUN_14206c290(void*);
void FUN_14210ecb0(void*);

void FUN_14224add0(Object* apArg1)
{
    if (apArg1->m40 != 0)
    {
        FUN_14210ecb0(apArg1->m40);
    }
    FUN_14206c290(apArg1);
}
}   // namespace f4m_14224add0

// @f4 0x14224ae00
namespace f4m_14224ae00 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224ae00 : public Traits {
    virtual ~TraitsSub_14224ae00();
};

TraitsSub_14224ae00::~TraitsSub_14224ae00() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224ae00

// @f4 0x14224ae70
namespace f4m_14224ae70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x40];
    Object4* m40; // +0x40
    Object3* m48; // +0x48
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_14206c290(void*);
void FUN_1420c6790(void*);
void FUN_1421aca00(void*);

void FUN_14224ae70(Object* apArg1)
{
    void* value = apArg1->m50;
    if (--apArg1->m50->m18 == 0)
    {
        FUN_1421aca00(value);
    }
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object3*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value4 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                FUN_1420c6790(value4);
            }
        }
    }
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object4*)((uint8_t*)apArg1->m40 - 1);
            FUN_14206c290(apArg1);
            return;
        }
        if ((apArg1->m40->m20 & 0x3fffff) != 0)
        {
            void* value6 = apArg1->m40;
            apArg1->m40->m20 = apArg1->m40->m20 - 1;
            FUN_1420c6790(value6);
        }
    }
    FUN_14206c290(apArg1);
}
}   // namespace f4m_14224ae70

// @f4 0x14224af00
namespace f4m_14224af00 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224af00 : public Traits {
    virtual ~TraitsSub_14224af00();
};

TraitsSub_14224af00::~TraitsSub_14224af00() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224af00

// @f4 0x14224af70
namespace f4m_14224af70 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224af70 : public Traits {
    virtual ~TraitsSub_14224af70();
};

TraitsSub_14224af70::~TraitsSub_14224af70() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224af70

// @f4 0x14224afe0
namespace f4m_14224afe0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224afe0 : public Traits {
    virtual ~TraitsSub_14224afe0();
};

TraitsSub_14224afe0::~TraitsSub_14224afe0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224afe0
