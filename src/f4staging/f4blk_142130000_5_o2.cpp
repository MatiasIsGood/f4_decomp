// src/f4staging/f4blk_142130000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x142135030
namespace f4m_142135030 {
struct Object;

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

extern Object* DAT_146577eb0;
void FUN_14210eae0(void*, int);

void* FUN_142135030(void* apArg1, int apArg2)
{
    FUN_14210eae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142135030

// @f4 0x142135070
namespace f4m_142135070 {
struct Object;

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

extern Object* DAT_146577eb0;
void FUN_1423198b0(void*, int);

void* FUN_142135070(void* apArg1, int apArg2)
{
    FUN_1423198b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142135070

// @f4 0x1421350b0
namespace f4m_1421350b0 {
void FUN_140003110(void *object);

extern void *DAT_142eba370;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1421350b0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eba370;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1421350b0

// @f4 0x1421350e0
namespace f4m_1421350e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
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

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eba320[];
void FUN_14210ead0(void*);

void* FUN_1421350e0(Object* apArg1, int apArg2)
{
    void* value = apArg1->m10;
    apArg1->m0 = DAT_142eba320;
    DAT_146577eb0->vf12(value);
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421350e0

// @f4 0x142135140
namespace f4m_142135140 {
// src: reasoned
struct Heap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
struct DataDesc { uint64_t a; int32_t RefCount; };
extern Heap* DAT_146577eb0;
struct String {
    uint64_t HeapTypeBits;
};
String* FUN_142135140(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        DAT_146577eb0->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace f4m_142135140

// @f4 0x142135190
namespace f4m_142135190 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eba370[];
void FUN_140003110(Object*, unsigned char);

void* FUN_142135190(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eba370;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142135190

// @f4 0x1421351c0
namespace f4m_1421351c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eba370[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421351c0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eba370;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421351c0

// @f4 0x1421351f0
namespace f4m_1421351f0 {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unk08();
        virtual void unk10();
        virtual void unk18();
        virtual void unk20();
        virtual void unk28();
        virtual void unk30();
        virtual void unk38();
        virtual void unk40();
        virtual void unk48();
        virtual void unk50();
        virtual void unk58();
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef unsigned int T;
        typedef volatile long* InterlockTPtr;

        static T ExchangeAdd_NoSync(volatile T* p, T val) { return (T)_InterlockedExchangeAdd((InterlockTPtr)p, (long)val); }
    };

    template <class C>
    class AtomicOps
    {
        typedef AtomicOpsRaw_4ByteImpl Ops;
        typedef Ops::T T;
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
}

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };
}

namespace Scaleform
{
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        int RefCount;  // 08
    };

    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        static void checkInvalidDelete(RefCountNTSImpl*) {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        void operator delete(void* p)
        {
            Base::checkInvalidDelete((Base*)p);
            Memory::Free(p);
        }
    };

    template <class C, int Stat>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
    {
    };

    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;              // 00
            volatile int RefCount;    // 08
            char Data[1];             // 0C

            void Release()
            {
                if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }
        };

        ~String() { GetData()->Release(); }

        typedef union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(size_t)3);
            return u.pData;
        }

        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    namespace GFx
    {
        struct ResourceFileInfo : public RefCountBaseNTS<ResourceFileInfo, 2>
        {
            unsigned int Format;    // 10
            unsigned char Pad14[0xc];
            String FileName;        // 20
        };

        struct ImageFileInfo : public ResourceFileInfo
        {
            void* FUN_1421351f0(unsigned int flags);

            unsigned short TargetWidth;   // 28
            unsigned short TargetHeight;  // 2A
            unsigned int Use;             // 2C
            String ExportName;            // 30
        };

        // Q14: the compiler-generated scalar deleting destructor, written by hand.
        // src: PC_PDB_2019 0x1421351f0
        void* ImageFileInfo::FUN_1421351f0(unsigned int flags)
        {
            ExportName.~String();
            FileName.~String();
            this->RefCountNTSImplCore::~RefCountNTSImplCore();
            if (flags & 1)
                operator delete(this);
            return this;
        }
    }
}
}   // namespace f4m_1421351f0

// @f4 0x142135270
namespace f4m_142135270 {
void FUN_140003110(void*);
void FUN_142314820(void*, int);

void* FUN_142135270(void* apArg1, int apArg2)
{
    FUN_142314820(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142135270

// @f4 0x1421352a0
namespace f4m_1421352a0 {
void FUN_140003110(void*);
void FUN_142314820(void*, int);

void* FUN_1421352a0(void* apArg1, int apArg2)
{
    FUN_142314820(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421352a0

// @f4 0x1421352d0
namespace f4m_1421352d0 {
void FUN_140003110(void*);
void FUN_142314830(void*, int);

void* FUN_1421352d0(void* apArg1, int apArg2)
{
    FUN_142314830(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421352d0

// @f4 0x142135300
namespace f4m_142135300 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eba370[];
void FUN_140003110(Object*, unsigned char);

void* FUN_142135300(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eba370;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142135300

// @f4 0x142135330
namespace f4m_142135330 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eba370[];
void FUN_140003110(Object*, unsigned char);

void* FUN_142135330(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eba370;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142135330

// @f4 0x142135360
namespace f4m_142135360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eba370[];
void FUN_140003110(Object*, unsigned char);

void* FUN_142135360(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142eba370;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_142135360

// @f4 0x142135390
namespace f4m_142135390 {
struct Object;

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

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142135390(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142135390

// @f4 0x1421353d0
namespace f4m_1421353d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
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

extern Object2* DAT_146577eb0;
void FUN_14210eae0(void*);
void FUN_142128e20(void*, int);

void* FUN_1421353d0(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        FUN_142128e20(apArg1->m18, apArg2);
    }
    FUN_14210eae0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421353d0

// @f4 0x142135420
namespace f4m_142135420 {
namespace Scaleform {

class SysAllocBase_142135420 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 0x60
};

}

extern Scaleform::SysAllocBase_142135420* DAT_146577eb0;

namespace Scaleform {

struct StringNode_142135420 {
    char pad00[8];
    volatile long RefCount;     // 0x08
};

class String {
public:
    ~String() throw()
    {
        StringNode_142135420* node = (StringNode_142135420*)(pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&node->RefCount) == 0)
            DAT_146577eb0->Free(node);
    }
    uintptr_t pData;
};

namespace GFx {
struct ImportData {
    struct Symbol {
        void* FUN_142135420(unsigned int flags);

        String SymbolName;
        int CharacterId;
        unsigned int BindIndex;
    };
};

// src: PC_PDB_2019 0x142135420
void* ImportData::Symbol::FUN_142135420(unsigned int flags)
{
    this->Symbol::~Symbol();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
}}
}   // namespace f4m_142135420

// @f4 0x142135470
namespace f4m_142135470 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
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

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eba320[];
void FUN_14210ead0(void*);

void* FUN_142135470(Object* apArg1, int apArg2)
{
    void* value = apArg1->m10;
    apArg1->m0 = DAT_142eba320;
    DAT_146577eb0->vf12(value);
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142135470

// @f4 0x1421354d0
namespace f4m_1421354d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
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
void FUN_14210ead0(void*);

void* FUN_1421354d0(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf2(apArg2);
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421354d0

// @f4 0x142135520
namespace f4m_142135520 {
struct Object;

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

extern Object* DAT_146577eb0;
void FUN_142134ac0(void*, int);

void* FUN_142135520(void* apArg1, int apArg2)
{
    FUN_142134ac0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142135520

// @f4 0x142135560
namespace f4m_142135560 {
struct Target_142135560
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

struct Out_142135560
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

void FUN_1421f6470(void* arg0, uint32_t* value, void* arg2);

void FUN_142135560(Target_142135560* target, uint32_t* source, Out_142135560* out)
{
    uint32_t value = *source;
    void* field = target->unk38;
    out->unk18 = value;
    uint32_t local = value;
    FUN_1421f6470(field, &local, out);
}
}   // namespace f4m_142135560

// @f4 0x142135590
namespace f4m_142135590 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void FUN_1421f6470(void*, void*, Object2*);

void FUN_142135590(void* apArg1, Object* apArg2, Object2* apArg3)
{
    int tmp;
    apArg3->m18 = apArg2->m0;
    tmp = apArg2->m0;
    FUN_1421f6470(apArg1, &tmp, apArg3);
}
}   // namespace f4m_142135590

// @f4 0x1421355b0
namespace f4m_1421355b0 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
namespace GFx {
class ExecuteTag;
typedef ArrayData<ExecuteTag*, AllocatorGH<ExecuteTag*, 2>, ArrayConstPolicy<32, 16, false> > ExecuteTagArray;
class LoadProcess {
public:
    enum { TagArray_Normal, TagArray_Init, TagArray_Count };
    void AddExecuteTag(ExecuteTag* ptag);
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
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    int CurrentTagArray;                         // 3b8
    uint32_t unk3bc;
    uint64_t unk3c0;
    ExecuteTagArray TagArrays[TagArray_Count];   // 3c8
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421355b0
void LoadProcess::AddExecuteTag(ExecuteTag* ptag) {
    TagArrays[CurrentTagArray].PushBack(ptag);
}
}   // namespace f4m_1421355b0

// @f4 0x142135700
namespace f4m_142135700 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
namespace GFx {
class ExecuteTag;
class ResourceId { public: unsigned Id; };
class LoadProcess {
public:
    void AddInitAction(ResourceId spriteId, ExecuteTag* ptag);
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
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    ArrayData<ExecuteTag*, AllocatorGH<ExecuteTag*, 2>, ArrayConstPolicy<32, 16, false> > InitActionTags;   // 3f8
};
}}

// src: PC_PDB_2019 0x142135700
void Scaleform::GFx::LoadProcess::AddInitAction(ResourceId spriteId, ExecuteTag* ptag) {
    (void)spriteId;
    InitActionTags.PushBack(ptag);
}
}   // namespace f4m_142135700

// @f4 0x142135780
namespace f4m_142135780 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

void FUN_1421f63a0(void*, void*, void*);

void* FUN_142135780(Object2* apArg1, void* apArg2, Object* apArg3)
{
    int tmp;
    void* value = apArg1->m38;
    tmp = apArg3->m0;
    FUN_1421f63a0(value, apArg2, &tmp);
    return apArg2;
}
}   // namespace f4m_142135780

// @f4 0x1421357b0
namespace f4m_1421357b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x378];
    int m3b8; // +0x3b8
};

struct Object2
{
    int m0; // +0x0
};

void FUN_1421f6470(void*, void*);

void FUN_1421357b0(Object* apArg1, Object2* apArg2)
{
    int tmp;
    if (apArg1->m3b8 == 0)
    {
        void* value = apArg1->m38;
        tmp = apArg2->m0;
        FUN_1421f6470(value, &tmp);
    }
}
}   // namespace f4m_1421357b0

// @f4 0x1421357f0
namespace f4m_1421357f0 {
struct Object_142138f80;

struct Element_1421357f0
{
    void* object;                
    uint32_t third;              
    uint32_t fourth;             
};

struct Object_1421357f0
{
    Element_1421357f0* elements; 
    uint64_t count;              
};

struct Local_1421357f0
{
    void* object;                
    uint32_t third;              
    uint32_t fourth;             
};

struct RefCounted_1421357f0
{
    void* unk00;                 
    long refCount;               
};

struct Deleter_1421357f0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(RefCounted_1421357f0* object) = 0;
};

extern Object_142138f80* DAT_146577eb0;

void FUN_142122ec0(Local_1421357f0* local);
void FUN_142123970(Local_1421357f0* local, void* value);
void FUN_142136ed0(Object_1421357f0* array, Object_1421357f0* other, uint64_t newCount);
struct DataPair_142135a30;
void FUN_142122aa0(DataPair_142135a30* destination);

static inline void ReleaseRef_1421357f0(void* tagged)
{
    RefCounted_1421357f0* object = (RefCounted_1421357f0*)((uintptr_t)tagged & ~(uintptr_t)3);
    if (_InterlockedDecrement(&object->refCount) == 0)
        (*reinterpret_cast<Deleter_1421357f0**>(&DAT_146577eb0))->unk60(object);
}

void FUN_1421357f0(Object_1421357f0* array, void* value, uint32_t third, uint32_t fourth)
{
    Local_1421357f0 local;
    FUN_142122ec0(&local);
    FUN_142123970(&local, value);
    uint64_t newCount = array->count + 1;
    local.third = third;
    local.fourth = fourth;
    FUN_142136ed0(array, array, newCount);

    Element_1421357f0* element = array->elements + array->count - 1;
    if (element != 0)
    {
        reinterpret_cast<void (*)(Element_1421357f0*, const Local_1421357f0*)>(&FUN_142122aa0)(element, &local);
        element->third = local.third;
        element->fourth = local.fourth;
    }

    ReleaseRef_1421357f0(local.object);
}
}   // namespace f4m_1421357f0

// @f4 0x1421358b0
namespace f4m_1421358b0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421358b0() {
}
}   // namespace f4m_1421358b0

// @f4 0x142135990
namespace f4m_142135990 {
// Empty stub: returns immediately without touching any state.
void FUN_142135990() {
}
}   // namespace f4m_142135990

// @f4 0x1421359a0
namespace f4m_1421359a0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421359a0() {
}
}   // namespace f4m_1421359a0

// @f4 0x1421359b0
namespace f4m_1421359b0 {
struct RefCounted_1421359b0
{
    uint64_t unk00;          
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;          
    uint32_t unk1c;
    void* unk20;             
};

void FUN_142128e20(void* ptr);

void FUN_1421359b0(RefCounted_1421359b0* object)
{
    if (object->unk18 == 0)
    {
        void* ptr = object->unk20;
        if (ptr != 0)
            FUN_142128e20(ptr);
    }
    object->unk00 = 0xfffffffffffffffe;
}
}   // namespace f4m_1421359b0

// @f4 0x142135a00
namespace f4m_142135a00 {
extern void FUN_1421247a0(uint64_t, uint64_t, uint64_t);

void FUN_142135a00(int64_t argument1,int64_t argument2)
{
  if (argument1 != 0) {
    FUN_1421247a0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument2 + 8)));
    *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(argument2 + 0x10);
  }
  return;
}
}   // namespace f4m_142135a00

// @f4 0x142135a30
namespace f4m_142135a30 {
struct DataPair_142135a30
{
    uint64_t unk00;
    uint32_t first;
    uint32_t second;
};

void FUN_142122aa0(DataPair_142135a30* destination);

void FUN_142135a30(DataPair_142135a30* destination, DataPair_142135a30* source)
{
    if (destination == 0)
        return;
    FUN_142122aa0(destination);
    destination->first = source->first;
    destination->second = source->second;
}
}   // namespace f4m_142135a30

// @f4 0x142135b90
namespace f4m_142135b90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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
    virtual void vf12(Object2*);
};


extern Object3* DAT_146577eb0;

void FUN_142135b90(void* apArg1, unsigned __int64 apArg2)
{
    Object* cur = (Object*)((uint8_t*)apArg1 + ((apArg2 - 1) * 3) * 8);
    unsigned __int64 cur2 = apArg2;
    while ((cur2) != 0)
    {
        Object2* sub = (Object2*)(((unsigned __int64)cur->m0) & 0xfffffffffffffffc);
        if (_InterlockedDecrement((long*)&sub->m8) == 0)
        {
            DAT_146577eb0->vf12(sub);
        }
        cur = (Object*)((uint8_t*)cur - 0x18);
        cur2 = cur2 - 1;
    }
}
}   // namespace f4m_142135b90

// @f4 0x142135be0
namespace f4m_142135be0 {
// src: PC_PDB_2019 0x142135be0
// Scaleform ConstructorMov<GFx::ImportData::Symbol>::DestructArray: destroys count imported symbols (releasing their
// names), last first.

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                DAT_146577eb0->Free(this);
        }

        unsigned __int64 Size;
        volatile long RefCount;
    };

    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(unsigned __int64)3); }

    unsigned __int64 pData;
};

namespace GFx
{
class ImportData
{
public:
    struct Symbol
    {
        String SymbolName;
        int CharacterId;
        unsigned BindIndex;
    };
};
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<GFx::ImportData::Symbol>::DestructArray(GFx::ImportData::Symbol* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~Symbol();
}
}
}   // namespace f4m_142135be0

// @f4 0x142135c30
namespace f4m_142135c30 {
namespace Scaleform {
namespace Render { struct TextureGlyph { virtual ~TextureGlyph(); uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; }; }
template <class T>
struct ConstructorMov {
    static void DestructArray(T* p, size_t count);
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x142135c30
template <>
void ConstructorMov<Render::TextureGlyph>::DestructArray(Render::TextureGlyph* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p)
        p->~TextureGlyph();
}
}   // namespace f4m_142135c30

// @f4 0x142135ca0
namespace f4m_142135ca0 {
// Empty stub: returns immediately without touching any state.
void FUN_142135ca0() {
}
}   // namespace f4m_142135ca0

// @f4 0x142135cb0
namespace f4m_142135cb0 {
void FUN_142315df0(void*, void*, unsigned char);

void FUN_142135cb0(void* apArg1, void* apArg2)
{
    FUN_142315df0(apArg1, apArg2, 6);
}
}   // namespace f4m_142135cb0

// @f4 0x142135cc0
namespace f4m_142135cc0 {
void FUN_142315df0(void*, void*, unsigned char);

void FUN_142135cc0(void* apArg1, void* apArg2)
{
    FUN_142315df0(apArg1, apArg2, 3);
}
}   // namespace f4m_142135cc0

// @f4 0x142135cd0
namespace f4m_142135cd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void FUN_142135cd0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_142135cd0

// @f4 0x142135ce0
namespace f4m_142135ce0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

void FUN_1421f8bf0(void*, void*, void*);

void FUN_142135ce0(Object2* apArg1, void* apArg2, Object* apArg3)
{
    int tmp;
    void* value = apArg1->m38;
    tmp = apArg3->m0;
    FUN_1421f8bf0(value, apArg2, &tmp);
}
}   // namespace f4m_142135ce0

// @f4 0x142135d20
namespace f4m_142135d20 {
struct RefCounted_142135d20
{
    uint64_t unk00;          
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;          
    uint32_t unk1c;
    void* unk20;             
};

void FUN_142128e20(void* ptr);

void FUN_142135d20(RefCounted_142135d20* object)
{
    if (object->unk18 == 0)
    {
        void* ptr = object->unk20;
        if (ptr != 0)
            FUN_142128e20(ptr);
    }
    object->unk00 = 0xfffffffffffffffe;
}
}   // namespace f4m_142135d20

// @f4 0x142135d60
namespace f4m_142135d60 {
namespace Scaleform {
class RefCountNTSImpl;
namespace GFx {
class Resource;
}
}
int * FUN_142135d60(int *a1,uint8_t *a2,uint32_t *a3,char *a4,char *a5, uint16_t a6,uint16_t a7,uint16_t a8);
namespace Scaleform {
namespace GFx {
class Resource {
public:
    void AddRef();
    void Release();
};
}
class RefCountNTSImpl {
public:
    void Release() const;
};
}

extern uint8_t DAT_142eba300;
extern int64_t * DAT_146577eb0;

uint8_t FUN_142122ec0(uint8_t *);
void FUN_142123970(uint8_t *, char *);
uint8_t FUN_142127050(uint8_t *);

uint8_t * FUN_142201f60(uint8_t *, uint8_t *, uint8_t, uint8_t *);
uint8_t * FUN_142202d70(uint8_t *, uint8_t *);

int * FUN_142135d60(int *a1,uint8_t *a2,uint32_t *a3,char *a4,char *a5, uint16_t a6,uint16_t a7,uint16_t a8)
{
    uint8_t *self;
    int *v1;
    uint8_t *v2;
    uint8_t *v3;
    uint32_t home_8;
    struct { int f0 [2]; uint8_t *f1; } m_s48;
    struct { int64_t *f0; uint64_t f1; } m_s38;

    *a1 = 0;
    a1[2] = 0;
    a1[3] = 0;
    self = (uint8_t *)(*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(*DAT_146577eb0 + 0x50))(DAT_146577eb0,0x38,0);
    if (self != (uint8_t *)0x0) {
        FUN_142127050(self);
        *(uint8_t ***)self = (uint8_t **)(&DAT_142eba300);
        FUN_142122ec0((uint8_t *)(self + 0x30));
        *(uint32_t *)(self + 0x28) = 0;
        *(uint32_t *)(self + 0x2c) = 1;
        FUN_142123970((uint8_t *)(self + 0x20),a4);
        FUN_142123970((uint8_t *)(self + 0x30),a5);
        v1 = (int *)(*(int64_t *)(a2 + 0x38) + 0x80);
        if (*(int *)(*(int64_t *)(a2 + 0x38) + 0x80) == 0) {
            v1 = (int *)0x0;
        }
        *(int **)(self + 0x18) = v1;
        *(uint32_t *)(self + 0x10) = (uint32_t)a6;
        *(uint16_t *)(self + 0x28) = a7;
        *(uint16_t *)(self + 0x2a) = a8;
        if ((*a3 & 0xfff0000) == 0x60000) {
            *(uint32_t *)(self + 0x2c) = 3;
        }
        home_8 = *a3;
        v2 = FUN_142202d70((uint8_t *)&m_s38.f0,(uint8_t *)self);
        v3 = FUN_142201f60(a2,(uint8_t *)(m_s48.f0),(uint8_t)(&home_8),v2);
        if ((*(int *)v3 == 0) && (*(uint8_t **)(v3 + 8) != (uint8_t *)0x0)) {
            ((Scaleform::GFx::Resource *)(*(uint8_t **)(v3 + 8)))->AddRef();
        }
        if ((*a1 == 0) && (*(uint8_t **)(a1 + 2) != (uint8_t *)0x0)) {
            ((Scaleform::GFx::Resource *)(*(uint8_t **)(a1 + 2)))->Release();
        }
        *a1 = *(int *)v3;
        *(uint64_t *)(a1 + 2) = *(uint64_t *)(v3 + 8);
        if ((m_s48.f0[0] == 0) && (m_s48.f1 != (uint8_t *)0x0)) {
            ((Scaleform::GFx::Resource *)(m_s48.f1))->Release();
        }
        if (m_s38.f0 != (int64_t *)0x0) {
            (*(void (**)(int64_t *, uint64_t))(*m_s38.f0 + 0x10))(m_s38.f0,m_s38.f1);
        }
        ((Scaleform::RefCountNTSImpl *)((uint8_t *)self))->Release();
    }
    return a1;
}
}   // namespace f4m_142135d60

// @f4 0x142135f00
namespace f4m_142135f00 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


Object2* FUN_142135f00(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m30;
    apArg2->m4 = apArg1->m34;
    apArg2->m8 = apArg1->m38;
    apArg2->mc = apArg1->m3c;
    return apArg2;
}
}   // namespace f4m_142135f00

// @f4 0x142135f20
namespace f4m_142135f20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_142135f20(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_142135f20

// @f4 0x142135f30
namespace f4m_142135f30 {
struct Obj_142135f30
{
    __int64 f;
    __int64 FUN_142135f30();
};

__int64 Obj_142135f30::FUN_142135f30()
{
    return f;
}
}   // namespace f4m_142135f30

// @f4 0x142135f40
namespace f4m_142135f40 {
// FUN_142135f40: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_142135f40(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f40

// @f4 0x142135f50
namespace f4m_142135f50 {
// FUN_142135f50: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_142135f50(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f50

// @f4 0x142135f60
namespace f4m_142135f60 {
// FUN_142135f60: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_142135f60(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f60

// @f4 0x142135f70
namespace f4m_142135f70 {
// FUN_142135f70: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_142135f70(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f70

// @f4 0x142135f80
namespace f4m_142135f80 {
// FUN_142135f80: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_142135f80(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142135f80

// @f4 0x142135f90
namespace f4m_142135f90 {
struct Obj_142135f90
{
    char pad[64];
    void* f;
    void* FUN_142135f90();
};

void* Obj_142135f90::FUN_142135f90()
{
    return f;
}
}   // namespace f4m_142135f90

// @f4 0x142135fa0
namespace f4m_142135fa0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

struct ExporterInfo
{
    uint32_t unknown000;
};

struct ExporterHolder
{
    uint8_t unknown000[0x80];
    ExporterInfo exporterInfo;
};

class LoadProcess
{
public:
    uint8_t unknown000[0x38];
    ExporterHolder* exporterHolder;

    ExporterInfo const * FUN_142135fa0() const;
};

ExporterInfo const * LoadProcess::FUN_142135fa0() const
{
    ExporterInfo* info = &exporterHolder->exporterInfo;
    if (info->unknown000 == 0)
        return nullptr;
    return info;
}

}
}
}   // namespace f4m_142135fa0

// @f4 0x142135fc0
namespace f4m_142135fc0 {
struct Object
{
    uint8_t unknown000[0x80];
    uint32_t unknown080;
};

uint32_t* FUN_142135fc0(Object* object)
{
    if (object->unknown080 == 0)
        return nullptr;
    return &object->unknown080;
}
}   // namespace f4m_142135fc0

// @f4 0x142135fd0
namespace f4m_142135fd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
};


int FUN_142135fd0(Object* apArg1)
{
    return apArg1->m38->md0;
}
}   // namespace f4m_142135fd0

// @f4 0x142135fe0
namespace f4m_142135fe0 {
// GetFileAttributesA() const: FileAttributes (unsigned int) lives at byte
// offset 0xd0 of Scaleform::GFx::MovieDataDef::LoadTaskData (PC_PDB_2019).
unsigned int FUN_142135fe0(const unsigned char *data)
{
    return *reinterpret_cast<const unsigned int *>(data + 0xd0);
}
}   // namespace f4m_142135fe0

// @f4 0x142135ff0
namespace f4m_142135ff0 {
// src: PC_PDB_2019 0x142135ff0
namespace Scaleform {
namespace GFx {
class ConstShapeWithStyles {
public:
    virtual unsigned int GetFillStyleCount() const;
};
}
}

unsigned int Scaleform::GFx::ConstShapeWithStyles::GetFillStyleCount() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x28);
}
}   // namespace f4m_142135ff0
