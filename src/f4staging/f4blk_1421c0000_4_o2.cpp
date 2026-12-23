// src/f4staging/f4blk_1421c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421c4030
namespace f4m_1421c4030 {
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

struct __declspec(novtable) TraitsSub_1421c4030 : public Traits {
    virtual ~TraitsSub_1421c4030();
};

TraitsSub_1421c4030::~TraitsSub_1421c4030() {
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
}   // namespace f4m_1421c4030

// @f4 0x1421c40a0
namespace f4m_1421c40a0 {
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

struct __declspec(novtable) TraitsSub_1421c40a0 : public Traits {
    virtual ~TraitsSub_1421c40a0();
};

TraitsSub_1421c40a0::~TraitsSub_1421c40a0() {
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
}   // namespace f4m_1421c40a0

// @f4 0x1421c4100
namespace f4m_1421c4100 {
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

struct __declspec(novtable) TraitsSub_1421c4100 : public Traits {
    virtual ~TraitsSub_1421c4100();
};

TraitsSub_1421c4100::~TraitsSub_1421c4100() {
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
}   // namespace f4m_1421c4100

// @f4 0x1421c4160
namespace f4m_1421c4160 {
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

struct __declspec(novtable) TraitsSub_1421c4160 : public Traits {
    virtual ~TraitsSub_1421c4160();
};

TraitsSub_1421c4160::~TraitsSub_1421c4160() {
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
}   // namespace f4m_1421c4160

// @f4 0x1421c41c0
namespace f4m_1421c41c0 {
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

struct __declspec(novtable) TraitsSub_1421c41c0 : public Traits {
    virtual ~TraitsSub_1421c41c0();
};

TraitsSub_1421c41c0::~TraitsSub_1421c41c0() {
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
}   // namespace f4m_1421c41c0

// @f4 0x1421c4220
namespace f4m_1421c4220 {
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

struct __declspec(novtable) TraitsSub_1421c4220 : public Traits {
    virtual ~TraitsSub_1421c4220();
};

TraitsSub_1421c4220::~TraitsSub_1421c4220() {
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
}   // namespace f4m_1421c4220

// @f4 0x1421c4280
namespace f4m_1421c4280 {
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

struct __declspec(novtable) TraitsSub_1421c4280 : public Traits {
    virtual ~TraitsSub_1421c4280();
};

TraitsSub_1421c4280::~TraitsSub_1421c4280() {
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
}   // namespace f4m_1421c4280

// @f4 0x1421c42e0
namespace f4m_1421c42e0 {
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

struct __declspec(novtable) TraitsSub_1421c42e0 : public Traits {
    virtual ~TraitsSub_1421c42e0();
};

TraitsSub_1421c42e0::~TraitsSub_1421c42e0() {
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
}   // namespace f4m_1421c42e0

// @f4 0x1421c4360
namespace f4m_1421c4360 {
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

struct __declspec(novtable) TraitsSub_1421c4360 : public Traits {
    virtual ~TraitsSub_1421c4360();
};

TraitsSub_1421c4360::~TraitsSub_1421c4360() {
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
}   // namespace f4m_1421c4360

// @f4 0x1421c43d0
namespace f4m_1421c43d0 {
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

struct __declspec(novtable) TraitsSub_1421c43d0 : public Traits {
    virtual ~TraitsSub_1421c43d0();
};

TraitsSub_1421c43d0::~TraitsSub_1421c43d0() {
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
}   // namespace f4m_1421c43d0

// @f4 0x1421c4430
namespace f4m_1421c4430 {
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

struct __declspec(novtable) TraitsSub_1421c4430 : public Traits {
    virtual ~TraitsSub_1421c4430();
};

TraitsSub_1421c4430::~TraitsSub_1421c4430() {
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
}   // namespace f4m_1421c4430

// @f4 0x1421c4490
namespace f4m_1421c4490 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

void FUN_14206bcd0(void*);
void FUN_1421c39b0(void*);

void FUN_1421c4490(Object* apArg1)
{
    FUN_1421c39b0(&apArg1->m50);
    FUN_14206bcd0(apArg1);
}
}   // namespace f4m_1421c4490

// @f4 0x1421c44c0
namespace f4m_1421c44c0 {
// Scaleform::GFx::AS3::Instances::fl_net::SharedObject::~SharedObject (PC_PDB_2019 0x1421c44c0): the body is empty;
// the compiler-generated part releases LocalPath and Name (Scaleform::String, last reference frees the buffer
// through the global heap) and DataObj (SPtr<Object>: a dead weak reference only drops its low bit), then runs
// EventDispatcher's destructor.
namespace Scaleform
{

// The heap interface; only Free (virtual slot 0x60) is called. Q14: throw() on every callee keeps the exception
// frame away that the compiler would otherwise add to the destructor.
class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void Free(void* ptr) throw();
};

extern MemoryHeap* DAT_146577eb0;

// Raw 4-byte atomic operations.
struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;

    static T ExchangeAdd_NoSync(volatile T* p, T val)
    {
        return _InterlockedExchangeAdd(p, val);
    }
};

template<int Size> struct AtomicOpsRaw;

template<>
struct AtomicOpsRaw<4> : AtomicOpsRaw_4ByteImpl
{
};

// Typed atomic operations: the value goes to the raw type and back through a union, as in the SDK.
// Q14: that round trip keeps the two decrements' -1 in a saved register across the first Free call (rbx, saved and
// never read once `lock dec` replaces the exchange-add), which leaves rdi for `this`, as in the original.
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
    typedef volatile T* PT;

    union C2T_union
    {
        C c;
        T t;
    };

public:
    static C ExchangeAdd_NoSync(volatile C* p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
        return u.c;
    }
};

class Memory
{
public:
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        volatile int RefCount;
        char Data[1];

        void Release()
        {
            if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };

    enum HeapType
    {
        HT_Global = 0,
        HT_Local = 1,
        HT_Dynamic = 2,
        HT_Mask = 3
    };

    union DataDescUnion
    {
        DataDesc* pData;
        size_t HeapTypeBits;
    };

    ~String() { GetData()->Release(); }

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~static_cast<size_t>(HT_Mask));
        return u.pData;
    }

private:
    union
    {
        DataDesc* pData;
        size_t HeapTypeBits;
    };
};

namespace GFx
{
namespace AS3
{

template <int STAT>
class RefCountBaseGC
{
    void ReleaseInternal() const throw();

public:
    virtual void v0() {}
    void* pRCCRaw;
    void* pNext;
    void* pPrev;
    mutable unsigned int RefCount;

    void Release() const throw()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    // Q14: throw() keeps the exception frame away.
    ~SPtr() throw()
    {
        // A pointer with its low bit set is a weak reference to an object that is gone: drop the flag only.
        if (pObject)
        {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

private:
    T* pObject;
};

namespace Instances
{

namespace fl
{
class Object : public RefCountBaseGC<328>
{
};
}

namespace fl_events
{
class EventDispatcher
{
public:
    virtual ~EventDispatcher() throw();

private:
    uint8_t pad00[0x50];
};
}

namespace fl_net
{
// Q14: the original's destructor stores no virtual table pointer of its own; novtable suppresses that store while
// the destructor stays virtual (the decorated name keeps its `U`).
class __declspec(novtable) SharedObject : public fl_events::EventDispatcher
{
public:
    virtual ~SharedObject() throw();

private:
    SPtr<fl::Object> DataObj;
    String Name;
    String LocalPath;
};
}

} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421c44c0
Scaleform::GFx::AS3::Instances::fl_net::SharedObject::~SharedObject() throw()
{
}
}   // namespace f4m_1421c44c0

// @f4 0x1421c4560
namespace f4m_1421c4560 {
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

struct __declspec(novtable) TraitsSub_1421c4560 : public Traits {
    virtual ~TraitsSub_1421c4560();
};

TraitsSub_1421c4560::~TraitsSub_1421c4560() {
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
}   // namespace f4m_1421c4560

// @f4 0x1421c45e0
namespace f4m_1421c45e0 {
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

struct __declspec(novtable) TraitsSub_1421c45e0 : public Traits {
    virtual ~TraitsSub_1421c45e0();
};

TraitsSub_1421c45e0::~TraitsSub_1421c45e0() {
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
}   // namespace f4m_1421c45e0

// @f4 0x1421c4660
namespace f4m_1421c4660 {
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

struct __declspec(novtable) TraitsSub_1421c4660 : public Traits {
    virtual ~TraitsSub_1421c4660();
};

TraitsSub_1421c4660::~TraitsSub_1421c4660() {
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
}   // namespace f4m_1421c4660

// @f4 0x1421c46d0
namespace f4m_1421c46d0 {
struct FlagObject_1421c3580;
struct RefCounted_1421cb470;

struct RefCounted_1421c46d0
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Object_1421c46d0
{
    uint8_t unk00[0x60];
    uint32_t flags;
    uint8_t unk64[0x1c];
    RefCounted_1421c46d0* ref;
};
void FUN_1421aca00(RefCounted_1421cb470*);
void FUN_1420c6b30(FlagObject_1421c3580*);
void FUN_1420c6890(FlagObject_1421c3580*);
void FUN_142219160(Object_1421c46d0* object);

void FUN_1421c46d0(Object_1421c46d0* object)
{
    RefCounted_1421c46d0* ref = object->ref;
    if (--ref->refCount == 0)
        FUN_1421aca00((RefCounted_1421cb470*)ref);

    int32_t flags = object->flags;
    if ((flags & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)flags >> 9) & 1)
            FUN_1420c6b30((FlagObject_1421c3580*)&object->flags);
        else
            FUN_1420c6890((FlagObject_1421c3580*)&object->flags);
    }

    FUN_142219160(object);
}
}   // namespace f4m_1421c46d0

// @f4 0x1421c4730
namespace f4m_1421c4730 {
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

struct __declspec(novtable) TraitsSub_1421c4730 : public Traits {
    virtual ~TraitsSub_1421c4730();
};

TraitsSub_1421c4730::~TraitsSub_1421c4730() {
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
}   // namespace f4m_1421c4730

// @f4 0x1421c47a0
namespace f4m_1421c47a0 {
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

struct __declspec(novtable) TraitsSub_1421c47a0 : public Traits {
    virtual ~TraitsSub_1421c47a0();
};

TraitsSub_1421c47a0::~TraitsSub_1421c47a0() {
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
}   // namespace f4m_1421c47a0

// @f4 0x1421c4810
namespace f4m_1421c4810 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x40];
    Object5* m40;
    uint32_t m48;
    uint8_t pad4c[0x1c];
    Object4* m68;
    Object3* m70;
    Object2* m78;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

void FUN_14206c290(void*);
void FUN_1420c6790(void*);
void FUN_1420c6890(void*, unsigned int);
void FUN_1420c6b30(void*, unsigned int);
void FUN_1421aca00(void*);

void FUN_1421c4810(Object* apArg1)
{
    if (apArg1->m78 != 0)
    {
        if ((((unsigned __int64)apArg1->m78) & 1) != 0)
        {
            apArg1->m78 = (Object2*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((apArg1->m78->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m78;
                apArg1->m78->m20 = apArg1->m78->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    void* value4 = apArg1->m70;
    if (--apArg1->m70->m18 == 0)
    {
        FUN_1421aca00(value4);
    }
    void* value6 = apArg1->m68;
    if (--apArg1->m68->m18 == 0)
    {
        FUN_1421aca00(value6);
    }
    unsigned int value8 = apArg1->m48;
    if ((int)(value8 & 0x1f) > 9)
    {
        if (((value8 >> 9) & 1) != 0)
        {
            FUN_1420c6b30(&apArg1->m48, value8 >> 9);
        }
        else
        {
            FUN_1420c6890(&apArg1->m48, value8 >> 9);
        }
    }
    void* value11 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        FUN_1421aca00(value11);
    }
    FUN_14206c290(apArg1);
}
}   // namespace f4m_1421c4810

// @f4 0x1421c48a0
namespace f4m_1421c48a0 {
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

struct __declspec(novtable) TraitsSub_1421c48a0 : public Traits {
    virtual ~TraitsSub_1421c48a0();
};

TraitsSub_1421c48a0::~TraitsSub_1421c48a0() {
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
}   // namespace f4m_1421c48a0

// @f4 0x1421c4910
namespace f4m_1421c4910 {
// addr: 0x14216aae0
// src: FUN

struct ASStringNode_14216aae0
{
    char pad00[0x18];
    uint32_t refCount;
};

void FUN_1421aca00(ASStringNode_14216aae0* node);

struct Holder_14216aae0
{
    char pad00[0x40];
    ASStringNode_14216aae0* second;
    ASStringNode_14216aae0* first;
};

void FUN_14206c290(Holder_14216aae0* holder);

void FUN_1421c4910(Holder_14216aae0* holder)
{
    auto v1 = holder->first;
    if (--v1->refCount == 0)
    {
        FUN_1421aca00(v1);
    }
    auto v2 = holder->second;
    if (--v2->refCount == 0)
    {
        FUN_1421aca00(v2);
    }
    FUN_14206c290(holder);
}
}   // namespace f4m_1421c4910

// @f4 0x1421c4950
namespace f4m_1421c4950 {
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

struct __declspec(novtable) TraitsSub_1421c4950 : public Traits {
    virtual ~TraitsSub_1421c4950();
};

TraitsSub_1421c4950::~TraitsSub_1421c4950() {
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
}   // namespace f4m_1421c4950

// @f4 0x1421c49c0
namespace f4m_1421c49c0 {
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

struct __declspec(novtable) TraitsSub_1421c49c0 : public Traits {
    virtual ~TraitsSub_1421c49c0();
};

TraitsSub_1421c49c0::~TraitsSub_1421c49c0() {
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
}   // namespace f4m_1421c49c0

// @f4 0x1421c4a20
namespace f4m_1421c4a20 {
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

struct __declspec(novtable) TraitsSub_1421c4a20 : public Traits {
    virtual ~TraitsSub_1421c4a20();
};

TraitsSub_1421c4a20::~TraitsSub_1421c4a20() {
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
}   // namespace f4m_1421c4a20

// @f4 0x1421c4aa0
namespace f4m_1421c4aa0 {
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

struct __declspec(novtable) TraitsSub_1421c4aa0 : public Traits {
    virtual ~TraitsSub_1421c4aa0();
};

TraitsSub_1421c4aa0::~TraitsSub_1421c4aa0() {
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
}   // namespace f4m_1421c4aa0

// @f4 0x1421c4b20
namespace f4m_1421c4b20 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void FUN_1421aca00(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            FUN_1421aca00(this);
        }
    }
    uint8_t pad0[0x18];
    int RefCount;
};

class ASString
{
public:
    void AssignNode(ASStringNode* p)
    {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
    ASString& operator=(const ASString& src)
    {
        AssignNode(src.pNode);
        return *this;
    }
    ASStringNode* pNode;
};

struct ASStringHashFunctor;

namespace AS3 {
namespace Instances {
namespace fl_net {
class SharedObject
{
public:
    uint8_t pad0[0x20];
    unsigned int RefCount;
};
}
}

void FUN_1420c6790(void*);

template <class T>
class SPtr
{
public:
    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject != 0)
            {
                other.pObject->RefCount = (other.pObject->RefCount + 1) & 0x8fbfffff;
            }
            if (pObject != 0)
            {
                if ((((unsigned __int64)pObject) & 1) != 0)
                {
                    pObject = (T*)((uint8_t*)pObject - 1);
                }
                else
                {
                    if ((pObject->RefCount & 0x3fffff) != 0)
                    {
                        T* old = pObject;
                        pObject->RefCount = pObject->RefCount - 1;
                        FUN_1420c6790(old);
                    }
                }
            }
            pObject = other.pObject;
        }
        return *this;
    }
    T* pObject;
};
}
}

template <class C, class U, class HashF>
struct HashNode
{
    HashNode& operator=(const HashNode& __that);
    C First;
    U Second;
};

typedef HashNode<GFx::ASString, GFx::AS3::SPtr<GFx::AS3::Instances::fl_net::SharedObject>, GFx::ASStringHashFunctor> SharedObjectNode;

// src: PC_PDB_2019 0x1421c4b20
template <>
SharedObjectNode& SharedObjectNode::operator=(const SharedObjectNode& __that)
{
    First = __that.First;
    Second = __that.Second;
    return *this;
}
}
}   // namespace f4m_1421c4b20

// @f4 0x1421c4bb0
namespace f4m_1421c4bb0 {
struct AStringNode
{
    char pad0[0x18];
    unsigned int RefCount;
};

struct AString
{
    AStringNode* pNode;
};

struct SharedObject
{
    char pad0[0x20];
    unsigned int RefCount;
};

struct SharedObjectPtr
{
    SharedObject* pObject;
};

struct HashNode
{
    AString First;
    SharedObjectPtr Second;
};

struct NodeRef
{
    const AString* pFirst;
    const SharedObjectPtr* pSecond;
};

extern "C" void FUN_1421aca00(AStringNode* node);
extern "C" void FUN_1420c6790(SharedObject* object);

void FUN_1421c4bb0(HashNode* thisPtr, const NodeRef& src)
{
    AStringNode* pNode = src.pFirst->pNode;
    ++pNode->RefCount;

    AStringNode* oldNode = thisPtr->First.pNode;
    if (--oldNode->RefCount == 0)
        FUN_1421aca00(oldNode);
    thisPtr->First.pNode = pNode;

    const SharedObjectPtr* pSecond = src.pSecond;
    SharedObjectPtr* p_Second = &thisPtr->Second;
    if (pSecond != p_Second)
    {
        SharedObject* newObject = pSecond->pObject;
        if (newObject != nullptr)
            newObject->RefCount = (newObject->RefCount + 1) & 0x8FBFFFFFu;

        SharedObject* pObject = p_Second->pObject;
        if (pObject != nullptr)
        {
            if (((unsigned char)(size_t)pObject & 1) != 0)
            {
                p_Second->pObject = (SharedObject*)((char*)pObject - 1);
            }
            else
            {
                unsigned int RefCount = pObject->RefCount;
                if ((RefCount & 0x3FFFFFu) != 0)
                {
                    pObject->RefCount = RefCount - 1;
                    FUN_1420c6790(pObject);
                }
            }
        }
        p_Second->pObject = pSecond->pObject;
    }
}
}   // namespace f4m_1421c4bb0

// @f4 0x1421c4c40
namespace f4m_1421c4c40 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1421c4c40(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1421c4c40

// @f4 0x1421c4cb0
namespace f4m_1421c4cb0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1421c4cb0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1421c4cb0

// @f4 0x1421c4d20
namespace f4m_1421c4d20 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1421c4d20(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1421c4d20

// @f4 0x1421c4f90
namespace f4m_1421c4f90 {
// src: PC_PDB_2019 0x1421c4f90

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char pad_[0x18];
    long refCount_;
    void ReleaseNode();
};

class ASString {
    ASStringNode* node_;
public:
    ~ASString() {
        ASStringNode* node = node_;
        if (--node->refCount_ == 0)
            node->ReleaseNode();
    }
};

namespace AS3 {

template <unsigned int N>
class RefCountBaseGC {
    unsigned char pad_[0x20];
    unsigned long refCount_;
    void ReleaseInternal() const;
    template <class T> friend class SPtr;
};

namespace Instances {
namespace fl_net {
class SharedObject : public RefCountBaseGC<328> {};
}
}

template <class T>
class SPtr {
    T* ptr_;
public:
    ~SPtr() {
        T* p = ptr_;
        if (!p)
            return;
        if ((uintptr_t)p & 1) {
            ptr_ = (T*)((unsigned char*)p - 1);
            return;
        }
        if (p->refCount_ & 0x3fffff) {
            --p->refCount_;
            p->ReleaseInternal();
        }
    }
};

} // namespace AS3

struct ASStringHashFunctor {};

template <class K, class V, class H>
class HashNode {
    K First;
    V Second;
public:
    ~HashNode() {}
};

} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::HashNode<
    Scaleform::GFx::ASString,
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>,
    Scaleform::GFx::ASStringHashFunctor> Node;

extern "C" void* FUN_1421c4f90(Node* p, unsigned int flags) {
    p->~Node();
    if (flags & 1)
        operator delete(p);
    return p;
}
}   // namespace f4m_1421c4f90
