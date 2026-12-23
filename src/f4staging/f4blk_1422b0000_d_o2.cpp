// src/f4staging/f4blk_1422b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422bd000
namespace f4m_1422bd000 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern Object* DAT_146577eb0;
extern unsigned char DAT_142ee55f8[];
void FUN_14206c290(void*);

void* FUN_1422bd000(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m58);
    apArg1->m40 = DAT_142ee55f8;
    FUN_14206c290(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422bd000

// @f4 0x1422bd060
namespace f4m_1422bd060 {
namespace Scaleform
{
template<class T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class CheckResult
{
public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

private:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM;

class ArrayBase
{
public:
    virtual ~ArrayBase();
    bool Fixed;

protected:
    VM& VMRef;
};

template<class T>
class VectorBase : public ArrayBase
{
public:
    CheckResult Resize(uint64_t length);

private:
    uint64_t valueArrayState[4];
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
    unsigned char objectState[0x38];
    VectorBase<Ptr<ASStringNode> > V;
};

// src: PC_PDB_2019 0x1422bd060
void Vector_String::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }

    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}
}
}
}
}
}
}   // namespace f4m_1422bd060

// @f4 0x1422bd0d0
namespace f4m_1422bd0d0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class CheckResult
{
public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

private:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM;

class ArrayBase
{
public:
    virtual ~ArrayBase();
    bool Fixed;

protected:
    VM& VMRef;
};

template<class T>
class VectorBase : public ArrayBase
{
public:
    CheckResult Resize(uint64_t length);

private:
    uint64_t valueArrayState[4];
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
    unsigned char objectState[0x38];
    VectorBase<double> V;
};

// src: PC_PDB_2019 0x1422bd0d0
void Vector_double::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }

    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}
}
}
}
}
}
}   // namespace f4m_1422bd0d0

// @f4 0x1422bd140
namespace f4m_1422bd140 {
namespace Scaleform
{
class MemoryHeap;
struct ArrayDefaultPolicy;

template<class T, int StatId>
struct AllocatorDH;

template<class T, class Allocator, class Policy>
struct ArrayDataDH
{
    void Resize(uint64_t size);

    T* Data;
    uint64_t Size;
    uint64_t Capacity;
    const MemoryHeap* pHeap;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class CheckResult
{
public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

private:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM
{
public:
    enum ErrorID
    {
        eVectorFixedError = 0x466
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID ID;
        ASString Message;
    };

    __declspec(nothrow) void ThrowSecurityError(const Error& error);
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    bool Fixed;

protected:
    VM& VMRef;

    __forceinline void CheckFixed()
    {
        if (Fixed)
        {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
    }
};

template<class T>
class VectorBase : public ArrayBase
{
public:
    __forceinline CheckResult Resize(uint64_t length)
    {
        CheckFixed();
        if (Fixed)
            return CheckResult(false);

        uint64_t oldSize = ValueA.Size;
        ValueA.Resize(length);
        while (oldSize < length)
        {
            ++oldSize;
            ValueA.Data[oldSize - 1] = T();
        }
        return CheckResult(true);
    }

private:
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
    unsigned char objectState[0x38];
    VectorBase<long> V;
};

// src: PC_PDB_2019 0x1422bd140
void Vector_int::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }

    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}
}
}
}
}
}
}   // namespace f4m_1422bd140

// @f4 0x1422bd220
namespace f4m_1422bd220 {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    bool Convert2Boolean() const;
    char pad[0x20];
};

template <class T>
class VectorBase
{
public:
    CheckResult Resize(unsigned __int64 newSize);
    void* pData;
    bool Fixed;
};

namespace Instances {
namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x38];
};
}
namespace fl_vec {

class Vector_object : public fl::Object
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    VectorBase<Value> V;    // 0x40
};

// src: PC_PDB_2019 0x1422bd220
void Vector_object::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length).Result)
            return;
        if (!V.Resize(length).Result)
            return;
    }
    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}

}}}}}
}   // namespace f4m_1422bd220

// @f4 0x1422bd290
namespace f4m_1422bd290 {
namespace Scaleform
{
class MemoryHeap;
struct ArrayDefaultPolicy;

template<class T, int StatId>
struct AllocatorDH;

template<class T, class Allocator, class Policy>
struct ArrayDataDH
{
    void Resize(uint64_t size);

    T* Data;
    uint64_t Size;
    uint64_t Capacity;
    const MemoryHeap* pHeap;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class CheckResult
{
public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

private:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM
{
public:
    enum ErrorID
    {
        eVectorFixedError = 0x466
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID ID;
        ASString Message;
    };

    __declspec(nothrow) void ThrowSecurityError(const Error& error);
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    bool Fixed;

protected:
    VM& VMRef;

    __forceinline void CheckFixed()
    {
        if (Fixed)
        {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
    }
};

template<class T>
class VectorBase : public ArrayBase
{
public:
    __forceinline CheckResult Resize(uint64_t length)
    {
        CheckFixed();
        if (Fixed)
            return CheckResult(false);

        uint64_t oldSize = ValueA.Size;
        ValueA.Resize(length);
        while (oldSize < length)
        {
            ++oldSize;
            ValueA.Data[oldSize - 1] = T();
        }
        return CheckResult(true);
    }

private:
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
    unsigned char objectState[0x38];
    VectorBase<unsigned long> V;
};

// src: PC_PDB_2019 0x1422bd290
void Vector_uint::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }

    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}
}
}
}
}
}
}   // namespace f4m_1422bd290

// @f4 0x1422bd370
namespace f4m_1422bd370 {
// src: REASONED 0x1422bd370 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
template <typename T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>(result, argc, argv, *this);
}
}   // namespace f4m_1422bd370

// @f4 0x1422bd390
namespace f4m_1422bd390 {
// src: REASONED 0x1422bd390 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
template <typename T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<double> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(result, argc, argv, *this);
}
}   // namespace f4m_1422bd390

// @f4 0x1422bd3b0
namespace f4m_1422bd3b0 {
// src: REASONED 0x1422bd3b0 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
template <typename T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, argc, argv, *this);
}
}   // namespace f4m_1422bd3b0

// @f4 0x1422bd3d0
namespace f4m_1422bd3d0 {
void FUN_1422ad140(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void FUN_1422bd3d0(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    FUN_1422ad140((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422bd3d0

// @f4 0x1422bd3f0
namespace f4m_1422bd3f0 {
// src: PC_PDB_2019 0x1422bd3f0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, argc, argv, *this);
}
}   // namespace f4m_1422bd3f0

// @f4 0x1422bd410
namespace f4m_1422bd410 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1422c1600(void*, void*, void*, void*);

void FUN_1422bd410(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = FUN_1422c1600(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd410

// @f4 0x1422bd440
namespace f4m_1422bd440 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1422c1600(void*, void*, void*, void*);

void FUN_1422bd440(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = FUN_1422c1600(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd440

// @f4 0x1422bd470
namespace f4m_1422bd470 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1422c1600(void*, void*, void*, void*);

void FUN_1422bd470(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = FUN_1422c1600(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd470

// @f4 0x1422bd4a0
namespace f4m_1422bd4a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1422c1600(void*, void*, void*, void*);

void FUN_1422bd4a0(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = FUN_1422c1600(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd4a0

// @f4 0x1422bd4d0
namespace f4m_1422bd4d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char FUN_1422c1600(void*, void*, void*, void*);

void FUN_1422bd4d0(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    apArg2->m0 = FUN_1422c1600(&apArg1->m40, apArg3, apArg4, apArg1);
}
}   // namespace f4m_1422bd4d0

// @f4 0x1422bd500
namespace f4m_1422bd500 {
void FUN_1422adac0(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void FUN_1422bd500(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    FUN_1422adac0((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422bd500

// @f4 0x1422bd520
namespace f4m_1422bd520 {
void FUN_1422adea0(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void FUN_1422bd520(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    FUN_1422adea0((char*)pThis + 0x40, pResult, argc, argv, pThis);
}
}   // namespace f4m_1422bd520

// @f4 0x1422bd540
namespace f4m_1422bd540 {
// src: REASONED 0x1422bd540 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

template <typename T>
class SPtr;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Filter(SPtr<U>& result, const Value& checker, const Value& thisObj, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3filter(SPtr<Vector_int>& result, const Value& checker, const Value& thisObj);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3filter(
    SPtr<Vector_int>& result, const Value& checker, const Value& thisObj)
{
    m_base.Filter<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, checker, thisObj, *this);
}
}   // namespace f4m_1422bd540

// @f4 0x1422bd560
namespace f4m_1422bd560 {
// src: REASONED 0x1422bd560 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

template <typename T>
class SPtr;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Filter(SPtr<U>& result, const Value& checker, const Value& thisObj, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    void AS3filter(SPtr<Vector_object>& result, const Value& checker, const Value& thisObj);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<Value> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3filter(
    SPtr<Vector_object>& result, const Value& checker, const Value& thisObj)
{
    m_base.Filter<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>(result, checker, thisObj, *this);
}
}   // namespace f4m_1422bd560

// @f4 0x1422bd580
namespace f4m_1422bd580 {
// src: PC_PDB_2019 0x1422bd580

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

template <typename T>
class SPtr;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Filter(SPtr<U>& result, const Value& checker, const Value& thisObj, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3filter(SPtr<Vector_uint>& result, const Value& checker, const Value& thisObj);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3filter(
    SPtr<Vector_uint>& result, const Value& checker, const Value& thisObj)
{
    m_base.Filter<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, checker, thisObj, *this);
}
}   // namespace f4m_1422bd580

// @f4 0x1422bd5a0
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd5a0 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void FUN_1422bd5a0(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd5a0
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd5c0
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd5c0 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void FUN_1422bd5c0(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd5c0
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd5e0
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd5e0 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void FUN_1422bd5e0(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd5e0
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd600
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd600 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void FUN_1422bd600(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd600
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd620
#pragma push_macro("F4_FOREACH_DECL")
namespace f4m_1422bd620 {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void FUN_1422bd620(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& callback, const Scaleform::GFx::AS3::Value& receiver)
{
    self->elements.ForEach(callback, receiver, *self);
}
}   // namespace f4m_1422bd620
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd640
namespace f4m_1422bd640 {
namespace Scaleform {
namespace GFx {
class ASString;
class ASStringNode;
namespace AS3 {
namespace Instances {
namespace fl_vec {
class Vector_String;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {
class Vector_String {
public:
    void AS3indexOf(long & result, Scaleform::GFx::ASString const & value, long from);
};
}
}
}
class ASStringNode {
public:
    void ReleaseNode();
};
}
}

// src: PC_PDB_2019 0x1422bd640
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3indexOf(long & result, Scaleform::GFx::ASString const & value, long from)
{
    uint8_t *self = (uint8_t *)this;
    long * a1 = (long *)&result;
    uint8_t * a2 = (uint8_t *)&value;
    uint8_t *v1;
    uint8_t *this_00;
    uint64_t v2;
    uint64_t *v3;

    this_00 = *(uint8_t **)a2;
    if (this_00 != (uint8_t *)0x0) {
        *(int *)(this_00 + 0x18) = *(int *)(this_00 + 0x18) + 1;
    }
    v2 = (uint64_t)(from < 0 ? from + *(int *)(self + 0x60) : from);
    if (v2 < *(uint32_t *)(self + 0x60)) {
        v3 = (uint64_t *)(*(int64_t *)(self + 0x58) + v2 * 8);
        do {
            if ((uint8_t *)*v3 == this_00) {
                *a1 = (long)v2;
                goto LAB_1422bd68c;
            }
            v2 = v2 + 1;
            v3 = v3 + 1;
        } while (v2 < *(uint32_t *)(self + 0x60));
    }
    *a1 = -1;
LAB_1422bd68c:
    if (this_00 != (uint8_t *)0x0) {
        v1 = this_00 + 0x18;
        *(int *)v1 = *(int *)v1 + -1;
        if (*(int *)v1 == 0) {
            ((Scaleform::GFx::ASStringNode *)(this_00))->ReleaseNode();
            return;
        }
    }
    return;
}
}   // namespace f4m_1422bd640

// @f4 0x1422bd6b0
namespace f4m_1422bd6b0 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_vec {

class Vector_double
{
public:
    void indexOf(SInt32& result, double value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    double* pData;
    uint64_t size;
};

// src: STRING "indexOf" (method of the ActionScript class __AS3__.vec.Vector_double)
void Vector_double::indexOf(SInt32& result, double value, SInt32 fromIndex)
{
    if (fromIndex < 0)
        fromIndex += static_cast<SInt32>(size);
    for (uint64_t i = fromIndex; i < static_cast<UInt32>(size); ++i)
    {
        if (pData[i] == value)
        {
            result = static_cast<SInt32>(i);
            return;
        }
    }
    result = -1;
}

}
}
}
}
}
}   // namespace f4m_1422bd6b0

// @f4 0x1422bd700
namespace f4m_1422bd700 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_vec {

class Vector_int
{
public:
    void indexOf(SInt32& result, SInt32 value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    SInt32* pData;
    uint64_t size;
};

// src: STRING "indexOf" (method of the ActionScript class __AS3__.vec.Vector_int)
void Vector_int::indexOf(SInt32& result, SInt32 value, SInt32 fromIndex)
{
    if (fromIndex < 0)
        fromIndex += static_cast<SInt32>(size);
    for (uint64_t i = fromIndex; i < static_cast<UInt32>(size); ++i)
    {
        if (pData[i] == value)
        {
            result = static_cast<SInt32>(i);
            return;
        }
    }
    result = -1;
}

}
}
}
}
}
}   // namespace f4m_1422bd700

// @f4 0x1422bd740
namespace f4m_1422bd740 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void FUN_1422c9d20(void*);

void FUN_1422bd740(Object* apArg1)
{
    FUN_1422c9d20(&apArg1->m40);
}
}   // namespace f4m_1422bd740

// @f4 0x1422bd750
namespace f4m_1422bd750 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_vec {

class Vector_uint
{
public:
    void indexOf(SInt32& result, UInt32 value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    UInt32* pData;
    uint64_t size;
};

// src: STRING "indexOf" (method of the ActionScript class __AS3__.vec.Vector_uint)
void Vector_uint::indexOf(SInt32& result, UInt32 value, SInt32 fromIndex)
{
    if (fromIndex < 0)
        fromIndex += static_cast<SInt32>(size);
    for (uint64_t i = fromIndex; i < static_cast<UInt32>(size); ++i)
    {
        if (pData[i] == value)
        {
            result = static_cast<SInt32>(i);
            return;
        }
    }
    result = -1;
}

}
}
}
}
}
}   // namespace f4m_1422bd750

// @f4 0x1422bd790
namespace f4m_1422bd790 {
struct RefCounted_1422b9bd0;

struct RefCounted_1422bd790
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;               
};

struct Holder_1422bd790
{
    RefCounted_1422bd790* ptr;
};
void FUN_1421aca00(RefCounted_1422b9bd0*);

RefCounted_1422bd790** FUN_1422cf250(void* self, RefCounted_1422bd790** out);

void FUN_1422bd790(void* self, Holder_1422bd790* holder)
{
    RefCounted_1422bd790* temp;
    RefCounted_1422bd790** result = FUN_1422cf250((char*)self + 0x40, &temp);
    RefCounted_1422bd790* incoming = *result;
    ++incoming->refCount;

    RefCounted_1422bd790* previous = holder->ptr;
    if (--previous->refCount == 0)
        FUN_1421aca00((RefCounted_1422b9bd0*)previous);

    RefCounted_1422bd790* old = temp;
    holder->ptr = incoming;
    if (--old->refCount == 0)
        FUN_1421aca00((RefCounted_1422b9bd0*)old);
}
}   // namespace f4m_1422bd790

// @f4 0x1422bd7e0
namespace f4m_1422bd7e0 {
struct RefCounted_1422b9bd0;
struct RefCounted_1422bd790;

struct RefCounted_1422bd7e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;               
};

struct Holder_1422bd7e0
{
    RefCounted_1422bd7e0* ptr;
};
void FUN_1421aca00(RefCounted_1422b9bd0*);
RefCounted_1422bd790** FUN_1422cf250(void*, RefCounted_1422bd790**);

void FUN_1422bd7e0(void* self, Holder_1422bd7e0* holder)
{
    RefCounted_1422bd7e0* temp;
    RefCounted_1422bd7e0** result = reinterpret_cast<RefCounted_1422bd7e0**>(FUN_1422cf250((char*)self + 0x40, reinterpret_cast<RefCounted_1422bd790**>(&temp)));
    RefCounted_1422bd7e0* incoming = *result;
    ++incoming->refCount;

    RefCounted_1422bd7e0* previous = holder->ptr;
    if (--previous->refCount == 0)
        FUN_1421aca00(reinterpret_cast<RefCounted_1422b9bd0*>(previous));

    RefCounted_1422bd7e0* old = temp;
    holder->ptr = incoming;
    if (--old->refCount == 0)
        FUN_1421aca00(reinterpret_cast<RefCounted_1422b9bd0*>(old));
}
}   // namespace f4m_1422bd7e0

// @f4 0x1422bd830
namespace f4m_1422bd830 {
struct RefCounted_1422b9bd0;
struct RefCounted_1422bd790;

struct RefCounted_1422bd830
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;               
};

struct Holder_1422bd830
{
    RefCounted_1422bd830* ptr;
};
void FUN_1421aca00(RefCounted_1422b9bd0*);
RefCounted_1422bd790** FUN_1422cf250(void*, RefCounted_1422bd790**);

void FUN_1422bd830(void* self, Holder_1422bd830* holder)
{
    RefCounted_1422bd830* temp;
    RefCounted_1422bd830** result = reinterpret_cast<RefCounted_1422bd830**>(FUN_1422cf250((char*)self + 0x40, reinterpret_cast<RefCounted_1422bd790**>(&temp)));
    RefCounted_1422bd830* incoming = *result;
    ++incoming->refCount;

    RefCounted_1422bd830* previous = holder->ptr;
    if (--previous->refCount == 0)
        FUN_1421aca00(reinterpret_cast<RefCounted_1422b9bd0*>(previous));

    RefCounted_1422bd830* old = temp;
    holder->ptr = incoming;
    if (--old->refCount == 0)
        FUN_1421aca00(reinterpret_cast<RefCounted_1422b9bd0*>(old));
}
}   // namespace f4m_1422bd830

// @f4 0x1422bd880
namespace f4m_1422bd880 {
struct RefCounted_1422b9bd0;
struct RefCounted_1422bd790;

struct RefCounted_1422bd880
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;               
};

struct Holder_1422bd880
{
    RefCounted_1422bd880* ptr;
};
void FUN_1421aca00(RefCounted_1422b9bd0*);
RefCounted_1422bd790** FUN_1422cf250(void*, RefCounted_1422bd790**);

void FUN_1422bd880(void* self, Holder_1422bd880* holder)
{
    RefCounted_1422bd880* temp;
    RefCounted_1422bd880** result = reinterpret_cast<RefCounted_1422bd880**>(FUN_1422cf250((char*)self + 0x40, reinterpret_cast<RefCounted_1422bd790**>(&temp)));
    RefCounted_1422bd880* incoming = *result;
    ++incoming->refCount;

    RefCounted_1422bd880* previous = holder->ptr;
    if (--previous->refCount == 0)
        FUN_1421aca00(reinterpret_cast<RefCounted_1422b9bd0*>(previous));

    RefCounted_1422bd880* old = temp;
    holder->ptr = incoming;
    if (--old->refCount == 0)
        FUN_1421aca00(reinterpret_cast<RefCounted_1422b9bd0*>(old));
}
}   // namespace f4m_1422bd880

// @f4 0x1422bd8d0
namespace f4m_1422bd8d0 {
struct ASStringNode_2bd8d0
{
    uint8_t pad00[0x18];
    int refCount;
};

struct ASString
{
    ASStringNode_2bd8d0* node;
};

struct ArrayBase
{
};

struct Vector_uint
{
    uint8_t pad00[0x40];
    ArrayBase V;

    void AS3join(ASString& result, const ASString& separator);
};

extern "C" ASString* FUN_1422cf250(const ArrayBase* self, ASString* result, const ASString& separator);
extern "C" void FUN_1421aca00(ASStringNode_2bd8d0* node);

// src: PC_PDB_2019 0x1422bd8d0
void Vector_uint::AS3join(ASString& result, const ASString& separator)
{
    ASString temporary;
    ASString* value = FUN_1422cf250(&V, &temporary, separator);
    ASStringNode_2bd8d0* node = value->node;
    ++node->refCount;

    ASStringNode_2bd8d0* previous = result.node;
    if (--previous->refCount == 0)
        FUN_1421aca00(previous);

    result.node = node;

    ASStringNode_2bd8d0* oldTemporary = temporary.node;
    if (--oldTemporary->refCount == 0)
        FUN_1421aca00(oldTemporary);
}
}   // namespace f4m_1422bd8d0

// @f4 0x1422bd920
namespace f4m_1422bd920 {
namespace Scaleform {
namespace GFx {
class ASString;
class ASStringNode;
namespace AS3 {
namespace Instances {
namespace fl_vec {
class Vector_String;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {
class Vector_String {
public:
    void AS3lastIndexOf(long & result, Scaleform::GFx::ASString const & value, long from);
};
}
}
}
class ASStringNode {
public:
    void ReleaseNode();
};
}
}

// src: PC_PDB_2019 0x1422bd920
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3lastIndexOf(long & result, Scaleform::GFx::ASString const & value, long from)
{
    uint8_t *self = (uint8_t *)this;
    long * a1 = (long *)&result;
    uint8_t * a2 = (uint8_t *)&value;
    uint8_t *v1;
    uint8_t *this_00;
    int64_t v2;
    uint64_t *v3;

    this_00 = *(uint8_t **)a2;
    if (this_00 != (uint8_t *)0x0) {
        *(int *)(this_00 + 0x18) = *(int *)(this_00 + 0x18) + 1;
    }
    if (from < 0) {
        from = from + *(int *)(self + 0x60);
    }
    v2 = (uint64_t)*(uint32_t *)(self + 0x60) - 1;
    if ((int64_t)from < (int64_t)((uint64_t)*(uint32_t *)(self + 0x60) - 1)) {
        v2 = (int64_t)from;
    }
    if (v2 >= 0) {
        v3 = (uint64_t *)(*(int64_t *)(self + 0x58) + v2 * 8);
        do {
            if ((uint8_t *)*v3 == this_00) {
                *a1 = (long)v2;
                goto LAB_1422bd974;
            }
            v2 = v2 + -1;
            v3 = v3 + -1;
        } while (v2 >= 0);
    }
    *a1 = -1;
LAB_1422bd974:
    if (this_00 != (uint8_t *)0x0) {
        v1 = this_00 + 0x18;
        *(int *)v1 = *(int *)v1 + -1;
        if (*(int *)v1 == 0) {
            ((Scaleform::GFx::ASStringNode *)(this_00))->ReleaseNode();
            return;
        }
    }
    return;
}
}   // namespace f4m_1422bd920

// @f4 0x1422bd9a0
namespace f4m_1422bd9a0 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    void LastIndexOf(SInt32& result, const T& value, SInt32 fromIndex) const
    {
        if (fromIndex < 0)
            fromIndex += static_cast<SInt32>(size);
        int64_t i = static_cast<int64_t>(static_cast<UInt32>(size)) - 1;
        if (fromIndex < i)
            i = fromIndex;
        for (; i >= 0; --i)
        {
            if (pData[i] == value)
            {
                result = static_cast<SInt32>(i);
                return;
            }
        }
        result = -1;
    }

    uint64_t unk00, unk08, unk10;
    T* pData;
    uint64_t size;
};

namespace Instances {
namespace fl_vec {

class Vector_double
{
public:
    void lastIndexOf(SInt32& result, double value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<double> elements;
};

// src: STRING "lastIndexOf" (method of the ActionScript class __AS3__.vec.Vector_double)
void Vector_double::lastIndexOf(SInt32& result, double value, SInt32 fromIndex)
{
    elements.LastIndexOf(result, value, fromIndex);
}

}
}
}
}
}
}   // namespace f4m_1422bd9a0

// @f4 0x1422bd9f0
namespace f4m_1422bd9f0 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    void LastIndexOf(SInt32& result, const T& value, SInt32 fromIndex) const
    {
        if (fromIndex < 0)
            fromIndex += static_cast<SInt32>(size);
        int64_t i = static_cast<int64_t>(static_cast<UInt32>(size)) - 1;
        if (fromIndex < i)
            i = fromIndex;
        for (; i >= 0; --i)
        {
            if (pData[i] == value)
            {
                result = static_cast<SInt32>(i);
                return;
            }
        }
        result = -1;
    }

    uint64_t unk00, unk08, unk10;
    T* pData;
    uint64_t size;
};

namespace Instances {
namespace fl_vec {

class Vector_int
{
public:
    void lastIndexOf(SInt32& result, SInt32 value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<SInt32> elements;
};

// src: STRING "lastIndexOf" (method of the ActionScript class __AS3__.vec.Vector_int)
void Vector_int::lastIndexOf(SInt32& result, SInt32 value, SInt32 fromIndex)
{
    elements.LastIndexOf(result, value, fromIndex);
}

}
}
}
}
}
}   // namespace f4m_1422bd9f0

// @f4 0x1422bda40
namespace f4m_1422bda40 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void FUN_1422caad0(void*);

void FUN_1422bda40(Object* apArg1)
{
    FUN_1422caad0(&apArg1->m40);
}
}   // namespace f4m_1422bda40

// @f4 0x1422bda50
namespace f4m_1422bda50 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    void LastIndexOf(SInt32& result, const T& value, SInt32 fromIndex) const
    {
        if (fromIndex < 0)
            fromIndex += static_cast<SInt32>(size);
        int64_t i = static_cast<int64_t>(static_cast<UInt32>(size)) - 1;
        if (fromIndex < i)
            i = fromIndex;
        for (; i >= 0; --i)
        {
            if (pData[i] == value)
            {
                result = static_cast<SInt32>(i);
                return;
            }
        }
        result = -1;
    }

    uint64_t unk00, unk08, unk10;
    T* pData;
    uint64_t size;
};

namespace Instances {
namespace fl_vec {

class Vector_uint
{
public:
    void lastIndexOf(SInt32& result, UInt32 value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<UInt32> elements;
};

// src: STRING "lastIndexOf" (method of the ActionScript class __AS3__.vec.Vector_uint)
void Vector_uint::lastIndexOf(SInt32& result, UInt32 value, SInt32 fromIndex)
{
    elements.LastIndexOf(result, value, fromIndex);
}

}
}
}
}
}
}   // namespace f4m_1422bda50

// @f4 0x1422bdaa0
namespace f4m_1422bdaa0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};
}
}
}

// The vector method the thunk forwards to (no name in the shared symbol map).
void FUN_1422b06e0(void* pVectorBase, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv, void* pVector);

// src: PC_PDB_2019 0x1422bdaa0
void FUN_1422bdaa0(void* pVector, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv)
{
    FUN_1422b06e0((char*)pVector + 0x40, result, argc, argv, pVector);
}
}   // namespace f4m_1422bdaa0

// @f4 0x1422bdac0
namespace f4m_1422bdac0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

template <class T>
class VectorBase {
public:
    template <class U>
    void Map(SPtr<U>& result, const Value& mapper, const Value& thisObj, U* pThis);
};

namespace Instances {

namespace fl {

class Object {
public:
    unsigned char m_objectState[0x40];
};

} // namespace fl

namespace fl_vec {

class Vector_double : public Instances::fl::Object {
public:
    void AS3map(SPtr<Vector_double>& result, const Value& mapper, const Value& thisObj);

    VectorBase<double> V;   // +0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bdac0
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3map(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>& result,
    const Scaleform::GFx::AS3::Value& mapper, const Scaleform::GFx::AS3::Value& thisObj)
{
    V.Map<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(result, mapper, thisObj, this);
}
}   // namespace f4m_1422bdac0

// @f4 0x1422bdae0
namespace f4m_1422bdae0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

template <class T>
class VectorBase {
public:
    template <class U>
    void Map(SPtr<U>& result, const Value& mapper, const Value& thisObj, U* pThis);
};

namespace Instances {

namespace fl {

class Object {
public:
    unsigned char m_objectState[0x40];
};

} // namespace fl

namespace fl_vec {

class Vector_int : public Instances::fl::Object {
public:
    void AS3map(SPtr<Vector_int>& result, const Value& mapper, const Value& thisObj);

    VectorBase<long> V;   // +0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bdae0
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3map(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>& result,
    const Scaleform::GFx::AS3::Value& mapper, const Scaleform::GFx::AS3::Value& thisObj)
{
    V.Map<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, mapper, thisObj, this);
}
}   // namespace f4m_1422bdae0

// @f4 0x1422bdb00
namespace f4m_1422bdb00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

template <class T>
class VectorBase {
public:
    template <class U>
    void Map(SPtr<U>& result, const Value& mapper, const Value& thisObj, U* pThis);
};

namespace Instances {

namespace fl {

class Object {
public:
    unsigned char m_objectState[0x40];
};

} // namespace fl

namespace fl_vec {

class Vector_object : public Instances::fl::Object {
public:
    void AS3map(SPtr<Vector_object>& result, const Value& mapper, const Value& thisObj);

    VectorBase<Value> V;   // +0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bdb00
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3map(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>& result,
    const Scaleform::GFx::AS3::Value& mapper, const Scaleform::GFx::AS3::Value& thisObj)
{
    V.Map<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>(result, mapper, thisObj, this);
}
}   // namespace f4m_1422bdb00

// @f4 0x1422bdb20
namespace f4m_1422bdb20 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template <class T> class SPtr { public: T* pObject; };
template <class T>
class VectorBase {
public:
    template <class V>
    void Map(SPtr<V>& result, const Value& func, const Value& thisObj, V* currObj);
    uint64_t data[7];
};
namespace Instances { namespace fl_vec {
class Vector_uint {
public:
    void AS3map(SPtr<Vector_uint>& result, const Value& callback, const Value& thisObject);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    VectorBase<unsigned long> V;   // 40
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422bdb20
void Instances::fl_vec::Vector_uint::AS3map(SPtr<Vector_uint>& result, const Value& callback, const Value& thisObject) {
    V.Map(result, callback, thisObject, this);
}
}   // namespace f4m_1422bdb20

// @f4 0x1422bdb40
namespace f4m_1422bdb40 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void FUN_1422b2070(void*);

void FUN_1422bdb40(Object* apArg1)
{
    FUN_1422b2070(&apArg1->m40);
}
}   // namespace f4m_1422bdb40

// @f4 0x1422bdb50
namespace f4m_1422bdb50 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void FUN_1422b1fe0(void*);

void FUN_1422bdb50(Object* apArg1)
{
    FUN_1422b1fe0(&apArg1->m40);
}
}   // namespace f4m_1422bdb50

// @f4 0x1422bdb60
namespace f4m_1422bdb60 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void FUN_1422b1ec0(void*);

void FUN_1422bdb60(Object* apArg1)
{
    FUN_1422b1ec0(&apArg1->m40);
}
}   // namespace f4m_1422bdb60

// @f4 0x1422bdb70
namespace f4m_1422bdb70 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void FUN_1422b21b0(void*);

void FUN_1422bdb70(Object* apArg1)
{
    FUN_1422b21b0(&apArg1->m40);
}
}   // namespace f4m_1422bdb70

// @f4 0x1422bdb80
namespace f4m_1422bdb80 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void FUN_1422b1f50(void*);

void FUN_1422bdb80(Object* apArg1)
{
    FUN_1422b1f50(&apArg1->m40);
}
}   // namespace f4m_1422bdb80

// @f4 0x1422bdd40
namespace f4m_1422bdd40 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ClassTraits
{
class Traits;
}

struct TraitsLink2
{
    unsigned char m_pad_0000[0xd0];         // +0x00
    ClassTraits::Traits* m_pTraits;         // +0xd0
};

struct TraitsLink1
{
    unsigned char m_pad_0000[0x28];         // +0x00
    TraitsLink2* m_pLink;                   // +0x28
};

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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

template <class T>
class VectorBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
    unsigned __int64 m_uiSize;              // +0x20
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    void AS3push(Value& result, unsigned int argc, const Value* const argv);

    unsigned char m_pad_0000[0x28];         // +0x00
    TraitsLink1* m_pTraitsLink;             // +0x28
    unsigned char m_pad_0030[0x10];         // +0x30
    VectorBase<Scaleform::GFx::AS3::Value> V; // +0x40
};
}
}
}
}
}

extern "C" void* FUN_1420a3bb0(void* apTraits);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1422cc3d0(void* apVector, unsigned int argc, const void* apValues, const void* apTraits);

// src: PC_PDB_2019 0x1422bdd40
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3push(
    Scaleform::GFx::AS3::Value& result, unsigned int argc, const Scaleform::GFx::AS3::Value* const argv)
{
    void* pConstructor = FUN_1420a3bb0(m_pTraitsLink);
    const Scaleform::GFx::AS3::ClassTraits::Traits* pTraits =
        reinterpret_cast<Scaleform::GFx::AS3::TraitsLink2*>(
            reinterpret_cast<Scaleform::GFx::AS3::TraitsLink1*>(pConstructor)->m_pLink)->m_pTraits;
    FUN_1422cc3d0(&V, argc, argv, pTraits);
    const unsigned __int64 uiSize = V.m_uiSize;
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&result);
        else
            FUN_1420c6890(&result);
    }
    result.Flags &= 0xffffffe3;
    result.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = static_cast<unsigned int>(uiSize);
    result.value = temp;
}
}   // namespace f4m_1422bdd40

// @f4 0x1422bde70
namespace f4m_1422bde70 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void FUN_1422b3c00(void*, void*);
void FUN_1422cecb0(void*, void*);

void FUN_1422bde70(Object* apArg1, void* apArg2)
{
    FUN_1422b3c00(&apArg1->m58, apArg2);
    FUN_1422cecb0(apArg2, apArg1);
}
}   // namespace f4m_1422bde70

// @f4 0x1422bdea0
namespace f4m_1422bdea0 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl_vec {

template <class T>
inline void Swap(T& first, T& second)
{
    T temporary(first);
    first = second;
    second = temporary;
}

class Vector_double
{
public:
    void reverse(SPtr<fl_vec::Vector_double>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    double* pData;
    uint64_t size;
};

// src: STRING "reverse" (method of the ActionScript class __AS3__.vec.Vector_double)
void Vector_double::reverse(SPtr<fl_vec::Vector_double>& result)
{
    int64_t last = size - 1;
    for (int64_t first = 0; first < last; ++first, --last)
        Swap(pData[first], pData[last]);
    result.SetPtr(this);
}

}
}
}
}
}
}   // namespace f4m_1422bdea0

// @f4 0x1422bdf00
namespace f4m_1422bdf00 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl_vec {

template <class T>
inline void Swap(T& first, T& second)
{
    T temporary(first);
    first = second;
    second = temporary;
}

class Vector_int
{
public:
    void reverse(SPtr<fl_vec::Vector_int>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    SInt32* pData;
    uint64_t size;
};

// src: STRING "reverse" (method of the ActionScript class __AS3__.vec.Vector_int)
void Vector_int::reverse(SPtr<fl_vec::Vector_int>& result)
{
    int64_t last = size - 1;
    for (int64_t first = 0; first < last; ++first, --last)
        Swap(pData[first], pData[last]);
    result.SetPtr(this);
}

}
}
}
}
}
}   // namespace f4m_1422bdf00

// @f4 0x1422bdf50
namespace f4m_1422bdf50 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void FUN_142161320(void*, void*);
void FUN_1422ced30(void*, void*);

void FUN_1422bdf50(Object* apArg1, void* apArg2)
{
    FUN_142161320(&apArg1->m58, apArg2);
    FUN_1422ced30(apArg2, apArg1);
}
}   // namespace f4m_1422bdf50

// @f4 0x1422bdf80
namespace f4m_1422bdf80 {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl_vec {

template <class T>
inline void Swap(T& first, T& second)
{
    T temporary(first);
    first = second;
    second = temporary;
}

class Vector_uint
{
public:
    void reverse(SPtr<fl_vec::Vector_uint>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    UInt32* pData;
    uint64_t size;
};

// src: STRING "reverse" (method of the ActionScript class __AS3__.vec.Vector_uint)
void Vector_uint::reverse(SPtr<fl_vec::Vector_uint>& result)
{
    int64_t last = size - 1;
    for (int64_t first = 0; first < last; ++first, --last)
        Swap(pData[first], pData[last]);
    result.SetPtr(this);
}

}
}
}
}
}
}   // namespace f4m_1422bdf80

// @f4 0x1422bdfd0
namespace f4m_1422bdfd0 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void FUN_1422b3e40(void*);

void FUN_1422bdfd0(Object* apArg1)
{
    FUN_1422b3e40(&apArg1->m40);
}
}   // namespace f4m_1422bdfd0

// @f4 0x1422bdfe0
namespace f4m_1422bdfe0 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void FUN_1422b3dc0(void*);

void FUN_1422bdfe0(Object* apArg1)
{
    FUN_1422b3dc0(&apArg1->m40);
}
}   // namespace f4m_1422bdfe0

// @f4 0x1422bdff0
namespace f4m_1422bdff0 {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

void FUN_1422b3cc0(void*);

void FUN_1422bdff0(Object* apArg1)
{
    FUN_1422b3cc0(&apArg1->m40);
}
}   // namespace f4m_1422bdff0
