// src/f4staging/f4blk_142060000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142064360
namespace f4m_142064360 {
// AS3::Traits vftable
extern const void* const DAT_142eaf570[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap;

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T, int SID>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    template <class T, int SID>
    class ArrayDH
    {
    public:
        ArrayDH(MemoryHeap* heap) : Data(0), Size(0), pHeap(heap) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
        MemoryHeap* pHeap;
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        C First;
        U Second;

        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };
    };

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        SPInt NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        HashSetBase() : pTable(0) {}
        HashSetBase& operator=(const HashSetBase& src)
        {
            Assign(this, src);
            return *this;
        }
        void Assign(void* pmemAddr, const HashSetBase& src);

        struct TableType;
        TableType* pTable;
    };

    template <class C, class U, class HashF, int SID>
    class HashUncachedLH
    {
    public:
        typedef HashNode<C, U, HashF> NodeType;
        typedef HashSetBase<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, AllocatorLH<C, SID>,
                            HashsetNodeEntry<NodeType, typename NodeType::NodeHashF> > ContainerType;

        HashUncachedLH& operator=(const HashUncachedLH& src)
        {
            mHash = src.mHash;
            return *this;
        }

        ContainerType mHash;
    };

    namespace GFx
    {
        struct ASStringNode;

        namespace AS3
        {
            class ASStringNodePtrHashFunc
            {
            };

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}

                SPInt Index;
            };

            enum BuiltinTraitsType
            {
                Traits_Unknown = 0
            };

            class Class;
            class VTable;

            template <class T>
            class AutoPtr
            {
            public:
                AutoPtr() : pObject(0), Owner(true) {}

                T* pObject;
                bool Owner;
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }

                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }

                T* pObject;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                void* GetGC() const { return GCpRCC; }
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                void* unk00[3];
                void* GCpRCC;
                void* unk20[2];
                MemoryHeap* MHeap;
            };

            // stand-ins without virtuals: the game's GC vftables have no symbol-map names,
            // so the ctors store them by hand.
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_Flags = 0x70400000,
                    Flag_Traits = 0x8000000
                };

                RefCountBaseGC(void* prcc) : RefCount(1) { pRCCRaw = (UPInt)prcc; }

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                const void* const* vfptr;
                UPInt pRCCRaw;
                void* pNext;
                void* pPrev;
                mutable unsigned RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            public:
                GASRefCountBase(void* prcc) : RefCountBaseGC<328>(prcc) {}
            };

            class Slots
            {
            public:
                struct Pair;

                Slots() : FirstOwnSlotNum(0), Parent(0) {}

                UPInt GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.Size; }
                void SetParent(const Slots& p)
                {
                    Parent = &p;
                    FirstOwnSlotNum = p.GetSlotInfoNum();
                    Set = p.Set;
                }

                UPInt FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                HashUncachedLH<Ptr<ASStringNode>, unsigned long, ASStringNodePtrHashFunc, 333> Set;
            };

            class Value;

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                enum
                {
                    kSystemFlag = 0x1,
                    kDynamicFlag = 0x2,
                    kFinalFlag = 0x40
                };

                Traits(VM& _vm, const Traits* pt, bool isDynamic, bool isFinal);

                bool IsSystem() const { return (Flags & kSystemFlag) != 0; }
                void SetFlag(__int64 mask, bool v) { Flags = (Flags & ~mask) | (-(__int64)v & mask); }

                AbsoluteIndex FirstOwnSlotInd;
                UPInt FixedValueSlotNumber;
                unsigned MemSize;
                __int64 Flags;
                BuiltinTraitsType TraitsType;
                VM* pVM;
                SPtr<Class> pConstructor;
                SPtr<const Traits> pParent;
                AutoPtr<VTable> pVTable;
                ArrayDH<Value, 2> InitScope;
            };

            // src: PC_PDB_2019 0x142064360
            Traits::Traits(VM& _vm, const Traits* pt, bool isDynamic, bool isFinal)
                : GASRefCountBase(_vm.GetGC()), FirstOwnSlotInd((vfptr = DAT_142eaf570, 0)), FixedValueSlotNumber(0), MemSize(0), Flags(0),
                  TraitsType(pt ? pt->TraitsType : Traits_Unknown), pVM(&_vm), pParent(pt), InitScope(_vm.GetMemoryHeap())
            {
                SetFlag(kSystemFlag, pt ? pt->IsSystem() : false);
                SetFlag(kDynamicFlag, isDynamic);
                SetFlag(kFinalFlag, isFinal);
                RefCount |= Flag_Traits;
                if (pParent)
                {
                    SetParent(*pParent);
                    FirstOwnSlotInd = AbsoluteIndex(GetSlotInfoNum());
                    FixedValueSlotNumber = pParent->FixedValueSlotNumber;
                }
            }
        }
    }
}
}   // namespace f4m_142064360

// @f4 0x1420644b0
namespace f4m_1420644b0 {
struct Object;
struct Object2;

struct Object
{
    int8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x10];
    void* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x10];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    int m68; // +0x68
    uint8_t pad6c[0x4];
    void* m70; // +0x70
    int m78; // +0x78
    uint8_t pad7c[0x4];
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
};

extern unsigned char DAT_142eaf570[];
extern unsigned char DAT_142eaf5d0[];

Object2* FUN_1420644b0(Object2* apArg1, Object* apArg2)
{
    void* value = apArg2->m18;
    apArg1->m20 = 1;
    apArg1->m8 = value;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m38)[0] = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m0 = DAT_142eaf570;
    (&apArg1->m58)[0] = 0;
    (&apArg1->m70)[0] = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = apArg2;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 1;
    void* value2 = apArg2->m30;
    apArg1->ma8 = 0;
    apArg1->mb0 = 0;
    apArg1->mb8 = 0;
    (&apArg1->mc0)[0] = value2;
    apArg1->m20 |= 0x8000000;
    apArg1->m0 = DAT_142eaf5d0;
    (&apArg1->mc8)[0] = 0;
    (*(__int64*)&apArg1->m70) |= 0x20;
    return apArg1;
}
}   // namespace f4m_1420644b0

// @f4 0x142064560
namespace f4m_142064560 {
struct VM_vol
{
    uint8_t pad0[0xf0];
    volatile __int64 mf0;
};

struct ClassTraits
{
    void* volatile m0;
    uint8_t pad0[0x68];
    int64_t m70;
    uint8_t pad78[0x10];
    void* m88;
    void* m90;
    uint8_t pad98[0x30];
    void* volatile mc8;

    ClassTraits* FUN_142064560(__int64 a1, __int64 a2);
};

extern char DAT_142eaf5d0[];
extern unsigned char DAT_143866608[];
void FUN_142064360(ClassTraits*, __int64, __int64, unsigned char, unsigned char);
void FUN_1420797a0(ClassTraits*, __int64, __int64);
void FUN_14207e100(ClassTraits*, __int64);
void FUN_1420c51b0(ClassTraits*);
__int64 FUN_1420ccf50(__int64, __int64, __int64);
void FUN_1420d17d0(void*, __int64);

static inline __int64 GetParent(__int64 a1)
{
    __int64 v1008 = ((VM_vol*)a1)->mf0;
    __int64 v1009 = *(__int64*)((char*)(a1) + 264);
    __int64 v1010 = v1008 - 1;
    __int64 v1012 = (unsigned int)((unsigned int)v1010 & 63u);
    __int64 v1013 = (__int64)((unsigned __int64)v1010 >> 6);
    __int64 v1014 = v1012 * 136;
    __int64 v1015 = *(__int64*)((char*)v1009 + v1013 * 8);
    __int64 v1016 = *(__int64*)((char*)v1015 + v1014 + 40);
    return *(__int64*)((char*)v1016 + 48);
}

ClassTraits* ClassTraits::FUN_142064560(__int64 a1, __int64 a2)
{
    __int64 v1005;
    __int64 v1006;
    ClassTraits* v1007;
    __int64 v1017;
    __int64 v1024;
    __int64 v1051;
    __int64 v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1068;
    void* v1069;
    __int64 v1097;
    unsigned char v1098;
    unsigned int v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1102;
    __int64 v1103;
    unsigned int v1118;
    __int64 v1119;
    unsigned char v1120;
    unsigned int v1121;
    __int64 v1122;
    __int64 v1125;
    __int64 v1126;
    __int64 v1127;
    unsigned int v1141;
    __int64 t18;
    __int64 t19;
    __int64 t24;
    v1005 = a2;
    v1006 = a1;
    v1007 = this;
    v1017 = (*(__int64*)((char*)(a1) + 240) != 0 && *(unsigned char*)DAT_143866608 != 0)
        ? GetParent(a1)
        : *(__int64*)((char*)(a1) + 416);
    v1024 = FUN_1420ccf50(v1006, v1005, v1017);
    FUN_142064360(v1007, v1006, v1024, 1, 0);
    v1007->m0 = (void*)&DAT_142eaf5d0;
    v1007->mc8 = 0;
    v1051 = *(__int64*)((char*)(v1006) + 464);
    v1052 = *(__int64*)((char*)(v1051) + 200);
    if (*(__int64*)((char*)(v1052) + 136) == 0) {
        v1053 = *(__int64*)((char*)(v1052));
        v1054 = v1052;
        ((void (*)(__int64))(*(__int64*)((char*)(v1053) + 80)))(v1054);
    }
    v1068 = *(__int64*)((char*)(v1052) + 136);
    v1069 = &v1007->m88;
    FUN_1420d17d0(v1069, v1068);
    v1007->m70 |= 32;
    if (v1007->m90 == 0) {
        FUN_1420c51b0(v1007);
    }
    v1097 = *(__int64*)((char*)(v1005));
    v1098 = 0;
    v1099 = *(unsigned short*)((char*)(v1097) + 8);
    if ((int)(v1099) > 0) {
        do {
            v1100 = (unsigned int)(v1098);
            t18 = v1100 << 1;
            v1101 = v1100 + t18;
            v1102 = *(__int64*)((char*)(v1005) + 24);
            t19 = v1101 << 3;
            v1103 = v1102 + t19;
            FUN_14207e100(v1007, v1103);
            v1098 = (unsigned char)(v1098 + 1);
            v1118 = (unsigned int)(v1098);
        } while ((int)(v1118) < (int)(v1099));
    }
    v1119 = *(__int64*)((char*)(v1005));
    v1120 = 0;
    v1121 = *(unsigned short*)((char*)(v1119) + 6);
    if ((int)(v1121) > 0) {
        do {
            v1122 = (unsigned int)(v1120);
            t24 = v1122 << 1;
            v1125 = v1122 + t24;
            v1126 = v1125 << 4;
            v1127 = v1126 + *(__int64*)((char*)(v1005) + 16);
            FUN_1420797a0(v1007, v1005, v1127);
            v1120 = (unsigned char)(v1120 + 1);
            v1141 = (unsigned int)(v1120);
        } while ((int)(v1141) < (int)(v1121));
    }
    return v1007;
}
}   // namespace f4m_142064560

// @f4 0x1420646d0
namespace f4m_1420646d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    __int64 m70; // +0x70
    uint8_t pad78[0x10];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    void* m90; // +0x90
    uint8_t pad98[0x30];
    void* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x1d0];
    Object3* m1d0; // +0x1d0
};

struct Object3
{
    uint8_t pad0[0xc8];
    Object4* mc8; // +0xc8
};

struct Object4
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
    virtual void* vf10();
    uint8_t pad8[0x80];
    void* m88; // +0x88
};

extern unsigned char DAT_142eaf5d0[];
void* FUN_142064360(void*, void*, void*, unsigned char, unsigned char);
void* FUN_1420c51b0(void*);
void* FUN_1420d17d0(void*, void*);

void* FUN_1420646d0(Object* apArg1, Object2* apArg2, void* apArg3)
{
    FUN_142064360(apArg1, apArg2, apArg3, 1, 0);
    apArg1->m0 = DAT_142eaf5d0;
    (&apArg1->mc8)[0] = 0;
    Object4* value4 = apArg2->m1d0->mc8;
    if (apArg2->m1d0->mc8->m88 == 0)
    {
        void* value2 = apArg2->m1d0->mc8;
        apArg2->m1d0->mc8->vf10();
        value4 = (Object4*)value2;
    }
    FUN_1420d17d0(&apArg1->m88, value4->m88);
    apArg1->m70 |= 0x20;
    if (apArg1->m90 == 0)
    {
        FUN_1420c51b0(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1420646d0

// @f4 0x142064760
namespace f4m_142064760 {
// src: PC_PDB_2019 0x142064760

namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
};

namespace GFx {
namespace AS3 {

class VM {};
namespace Instances { namespace fl { class Namespace; } }

extern void* DAT_142eaf630[];

class Traits {
public:
    Traits(VM& vm, Traits const* pt, bool isDynamic, bool isFinal);
    void** Vfptr;
    unsigned char reserved[192];
};

namespace InstanceTraits {

class Traits : public Scaleform::GFx::AS3::Traits {
public:
    Traits(Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> ns,
           VM& vm,
           Traits const* pt,
           bool isDynamic,
           bool isFinal);
    Scaleform::GFx::AS3::Instances::fl::Namespace* Ns;
};

// src: PC_PDB_2019 0x142064760
Traits::Traits(Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> ns,
               VM& vm,
               Traits const* pt,
               bool isDynamic,
               bool isFinal)
    : Scaleform::GFx::AS3::Traits(vm, pt, isDynamic, isFinal), Ns(nullptr)
{
    Vfptr = DAT_142eaf630;
    Ns = ns.pV;
}

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142064760

// @f4 0x1420647b0
namespace f4m_1420647b0 {
// Vtable of the derived object.  src: reasoned name
extern "C" char DAT_142eb3fd0[];

// Builds the object from the source description.  src: reasoned name
void FUN_14205f840(void* self, void* source);

// Initialises the derived part from the source description.  src: reasoned name
void FUN_142086d60(void* source, void* self);

// Object built here.  src: reasoned name
struct Derived {
    void** vtable;      // +0
};

// Constructs the derived object.  src: reasoned name
Derived* FUN_1420647b0(Derived* self, void* source)
{
    FUN_14205f840(self, source);
    self->vtable = (void**)DAT_142eb3fd0;
    FUN_142086d60(source, self);
    return self;
}
}   // namespace f4m_1420647b0

// @f4 0x142064800
namespace f4m_142064800 {
// src: PC_PDB_2019 0x142064800  Scaleform::GFx::AS3::UserDefinedFunction::UserDefinedFunction
extern uint8_t DAT_142eb3790[];
void FUN_142166240(void* self, void* traits);  // FunctionBase::FunctionBase
void FUN_14210ebf0(void*);  // Scaleform::RefCountVImpl::AddRef
void FUN_14210ec90(void*);  // Scaleform::RefCountVImpl::Release

namespace Scaleform { namespace GFx {

class FunctionHandler {};

namespace AS3 { namespace InstanceTraits {
class Traits {};
}}

namespace AS3 {

class UserDefinedFunction
{
public:
    UserDefinedFunction(InstanceTraits::Traits& t, FunctionHandler* pcontext, void* puserData);

    void* vptr;                            // 0x00
    uint8_t pad[0x40];                     // 0x08 .. 0x47
    FunctionHandler* volatile pContext;    // 0x48
    void* pUserData;                       // 0x50
};

UserDefinedFunction::UserDefinedFunction(InstanceTraits::Traits& t, FunctionHandler* pcontext, void* puserData)
{
    FUN_142166240(this, &t);
    vptr = (void*)DAT_142eb3790;
    pContext = 0;
    if (pcontext)
        FUN_14210ebf0(pcontext);
    FunctionHandler* old = pContext;
    if (old)
        FUN_14210ec90(old);
    void** pu = &this->pUserData;
    pContext = pcontext;
    *pu = puserData;
}

}}}
}   // namespace f4m_142064800
