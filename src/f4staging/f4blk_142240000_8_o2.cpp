// src/f4staging/f4blk_142240000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142248000
namespace f4m_142248000 {
extern uint8_t DAT_142edf040[];
extern uint8_t DAT_142edf108[];
extern uint8_t DAT_142edf110[];
extern uint8_t DAT_142edf118[];
extern void FUN_14205f840(void);

uint64_t * FUN_142248000(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edf040);
  argument1[10] = reinterpret_cast<uint64_t>(DAT_142edf108);
  argument1[0xb] = reinterpret_cast<uint64_t>(DAT_142edf110);
  argument1[0xc] = reinterpret_cast<uint64_t>(DAT_142edf118);
  argument1[0xd] = (uint64_t)"medium";
  return argument1;
}
}   // namespace f4m_142248000

// @f4 0x142248050
namespace f4m_142248050 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142edf130[];
void FUN_142166e80(void*);

void* FUN_142248050(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142edf130;
    return apArg1;
}
}   // namespace f4m_142248050

// @f4 0x142248080
namespace f4m_142248080 {
extern uint8_t DAT_142edf190[];
extern void FUN_14205f840(void);

uint64_t * FUN_142248080(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142edf190);
  argument1[10] = (uint64_t)"exactFit";
  argument1[0xb] = (uint64_t)"noBorder";
  argument1[0xc] = (uint64_t)"noScale";
  argument1[0xd] = (uint64_t)"showAll";
  return argument1;
}
}   // namespace f4m_142248080

// @f4 0x142248100
namespace f4m_142248100 {
class Allocator_142248100
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_142248100* DAT_146577eb0;
inline Allocator_142248100& GetAllocator_142248100() { return *DAT_146577eb0; }

void FUN_14210ecb0(void* object) throw();

struct ArrayBase_142248100
{
    void** Data;
    uint64_t Size;
    uint64_t Policy;
    uint64_t Pad;

    ~ArrayBase_142248100() throw();
};

// src: PC_PDB_2019 0x142248100
ArrayBase_142248100::~ArrayBase_142248100() throw()
{
    void** p = Data + Size - 1;
    for (uint64_t i = Size; i > 0; i--)
    {
        if (*p)
            FUN_14210ecb0(*p);
        p--;
    }
    GetAllocator_142248100().Free(Data);
}
}   // namespace f4m_142248100

// @f4 0x142248170
namespace f4m_142248170 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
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

extern Object3* DAT_146577eb0;
void FUN_14210ecb0(void*);

void FUN_142248170(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            FUN_14210ecb0(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_142248170

// @f4 0x1422481f0
namespace f4m_1422481f0 {
namespace Scaleform {
    class MemoryHeap {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void Free(void* ptr);
    };
}
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    struct Extra { void* p; };
    struct VU { void* pPtr; void* pExtra; };

    void ReleaseInternal_FUN_1420c6890() throw();
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return (int)(Flags & 0x1f); }

    ~Value()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal_FUN_1420c6890();
        }
    }

private:
    void ReleaseWeakRef() throw();
public:
    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances { namespace fl_display {
class MovieClip
{
public:
    class FrameScript
    {
    public:
        struct Descr
        {
            Value v;
            void* extra;
        };
    };
};
}}

}}}

struct Descr_1422481f0
{
    Scaleform::GFx::AS3::Value v;
    void* extra;
};

struct ArrayData_1422481f0
{
    Descr_1422481f0* data;
    uint64_t size;

    ~ArrayData_1422481f0() throw();
};

// src: PC_PDB_2019 0x1422481f0
ArrayData_1422481f0::~ArrayData_1422481f0() throw()
{
    uint64_t n = size;
    Descr_1422481f0* p = data + n - 1;
    for (; n != 0; --n, --p)
        p->v.~Value();
    if (data)
        DAT_146577eb0->Free(data);
}
}   // namespace f4m_1422481f0

// @f4 0x142248270
namespace f4m_142248270 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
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

extern Object3* DAT_146577eb0;
void FUN_14210ecb0(void*);

void FUN_142248270(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            FUN_14210ecb0(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_142248270

// @f4 0x1422482d0
namespace f4m_1422482d0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" long _InterlockedDecrement(long* value);

struct ScaleformString
{
    uint64_t data;
};

struct StringData
{
    uint8_t unknown000[8];
    long refCount;
};

struct ArrayDataBase
{
    ScaleformString* elements;
    uint64_t count;
};

struct MemoryManager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryManager* DAT_146577eb0;

void FUN_1422482d0(ArrayDataBase* object)
{
    uint64_t count = object->count;
    ScaleformString* last = object->elements + (count - 1);
    for (uint64_t remaining = count; remaining != 0; --remaining)
    {
        StringData* data = (StringData*)(last->data & 0xfffffffffffffffcull);
        if (_InterlockedDecrement(&data->refCount) == 0)
            DAT_146577eb0->unknown060(data);
        --last;
    }
    if (object->elements != NULL)
        DAT_146577eb0->unknown060(object->elements);
}
}   // namespace f4m_1422482d0

// @f4 0x142248350
namespace f4m_142248350 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {

class DisplayObjectBase : public RefCountNTSImpl {
};

}  // namespace GFx

template <class T>
class Ptr {
public:
    T* pObject;
};

template <class T, int N>
struct AllocatorDH;

struct ArrayDefaultPolicy;

template <class T, class Allocator, class Policy>
class ArrayDataDH {
public:
    // src: PC_PDB_2019 0x142248350
    ~ArrayDataDH() {
        size_t count = Size;
        T* element = Data + (count - 1);
        while (count != 0) {
            if (element->pObject) {
                element->pObject->Release();
            }
            --element;
            --count;
        }
        void* heap = DAT_146577eb0;
        void** vtable = *reinterpret_cast<void***>(heap);
        reinterpret_cast<void (*)(void*, void*)>(vtable[12])(heap, Data);
    }

    T* Data;
    size_t Size;
};

}  // namespace Scaleform

extern void* DAT_146577eb0;

template class Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,
                                      Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>, 2>,
                                      Scaleform::ArrayDefaultPolicy>;
}   // namespace f4m_142248350

// @f4 0x142248530
namespace f4m_142248530 {
struct RefCounted_142248530
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Holder_142248530
{
    uint64_t unk00;
    uint64_t unk08;
    void* field10;
    void* field18;
    void* field20;
};

void FUN_14210ec90(void* p);
void FUN_14210ecb0(void* p);
void FUN_14210ead0(Holder_142248530* self);
void FUN_1420c6790(void*);

void FUN_142248530(Holder_142248530* self)
{
    if (self->field20 != 0)
        FUN_14210ec90(self->field20);

    void* field18 = self->field18;
    if (field18 != 0)
    {
        if (((uintptr_t)field18 & 1) != 0)
        {
            self->field18 = (void*)((uintptr_t)field18 - 1);
        }
        else
        {
            RefCounted_142248530* ref = (RefCounted_142248530*)field18;
            uint32_t count = ref->refCount;
            if ((count & 0x3fffff) != 0)
            {
                ref->refCount = count - 1;
                FUN_1420c6790((void*)ref);
            }
        }
    }

    if (self->field10 != 0)
        FUN_14210ecb0(self->field10);

    FUN_14210ead0(self);
}
}   // namespace f4m_142248530

// @f4 0x1422488d0
namespace f4m_1422488d0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_1422488d0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_1422488d0

// @f4 0x142248970
namespace f4m_142248970 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_142248970(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_142248970

// @f4 0x142248a10
namespace f4m_142248a10 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_142248a10(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_142248a10

// @f4 0x142248b50
namespace f4m_142248b50 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_142248b50(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_142248b50

// @f4 0x142248bf0
namespace f4m_142248bf0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_142248bf0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_142248bf0

// @f4 0x142248c90
namespace f4m_142248c90 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_142248c90(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_142248c90

// @f4 0x142248d30
namespace f4m_142248d30 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_142248d30(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_142248d30

// @f4 0x142248dd0
namespace f4m_142248dd0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_142248dd0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_142248dd0

// @f4 0x142248e70
namespace f4m_142248e70 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_142248e70(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_142248e70

// @f4 0x142248f10
namespace f4m_142248f10 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_142248f10(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_142248f10
