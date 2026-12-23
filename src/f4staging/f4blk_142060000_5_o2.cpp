// src/f4staging/f4blk_142060000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1420655d0
namespace f4m_1420655d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m20; // +0x20
    uint8_t pad24[0x74];
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    unsigned char md0; // +0xd0
};

struct Object2
{
    Object4* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x160];
    void* m160; // +0x160
};

extern unsigned char DAT_142eafa40[];
void FUN_1420656f0(void*, void*, void*, void*);
void FUN_14207f6b0(void*, void*);
void FUN_1420ca3b0(Object3*, void*);
void FUN_14210ebf0(void*);

void* FUN_1420655d0(Object* apArg1, void* apArg2, Object2* apArg3, void* apArg4)
{
    FUN_1420656f0(apArg1, apArg2, apArg4, apArg4);
    apArg1->m0 = DAT_142eafa40;
    if (apArg3->m0 != 0)
    {
        FUN_14210ebf0(apArg3->m0);
    }
    apArg1->m98 = apArg3->m0;
    apArg1->ma0 = 0;
    apArg1->ma8 = 0;
    apArg1->mb0 = 0;
    apArg1->mb8 = 0;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0;
    Object3* sub = (Object3*)&apArg1->md0;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    apArg1->m20 |= 0x2000000;
    FUN_1420ca3b0(sub, apArg3->m0->m160);
    FUN_14207f6b0(apArg2, apArg1);
    return apArg1;
}
}   // namespace f4m_1420655d0

// @f4 0x142065690
namespace f4m_142065690 {
struct SceneNode;

struct SceneContext {
    uint64_t contextState[3];
    void* allocator;
    uint64_t graphState[2];
    void* nodeType;
};

struct SceneChildren {
    SceneNode** entries;
    size_t count;
    size_t capacity;

    void Reset()
    {
        entries = 0;
        count = 0;
        capacity = 0;
    }
};

struct SceneNode {
    const void* dispatch;
    void* allocator;
    uint64_t objectState[2];
    uint32_t references;
    SceneNode* parent;
    void* userData;
    void* nodeType;
    SceneChildren children;
};

extern const void* const DAT_142eafb00[];
void FUN_14207b140(SceneNode* parent, SceneNode* child);

SceneNode* FUN_142065690(SceneNode* node, const SceneContext* context, SceneNode* parent)
{
    node->allocator = context->allocator;
    node->references = 1;
    node->dispatch = DAT_142eafb00;
    node->parent = 0;
    void* type = context->nodeType;
    node->userData = 0;
    node->nodeType = type;
    node->children.Reset();
    if (parent)
        FUN_14207b140(parent, node);
    return node;
}
}   // namespace f4m_142065690

// @f4 0x1420656f0
namespace f4m_1420656f0 {
extern const unsigned char DAT_142eaf9f0[];   // VMFile vtable
extern "C" void FUN_1420cb580(void* arrayData, void* allocationTag, size_t newSize);
extern "C" void FUN_1421aca00(void* stringNode);

namespace Scaleform
{
namespace GFx
{
    // Ref-counted string node; the count is shared with the string manager.
    // src: PDB 1.10.155
    class ASStringNode
    {
    public:
        const char* data;       // 0x00
        void* manager;          // 0x08
        ASStringNode* next;     // 0x10
        uint32_t refCount;      // 0x18
        uint32_t hashFlags;     // 0x1C
        uint32_t size;          // 0x20

        void AddRef() { ++refCount; }
    };

    // src: PDB 1.10.155
    class ASStringManager
    {
    public:
        char pad0[0x40];
        ASStringNode EmptyStringNode;   // 0x40
    };

namespace AS3
{
    class ASRefCountCollector;
    class VMAppDomain;

    // Counted base of every AS3 heap object; the high count bits carry GC
    // state, so an increment keeps them. src: PDB 1.10.155
    class GASRefCountBase
    {
    public:
        const unsigned char* vftable;   // 0x00
        ASRefCountCollector* rcc;       // 0x08
        const GASRefCountBase* next;    // 0x10
        const GASRefCountBase* prev;    // 0x18
        uint32_t refCount;              // 0x20
        uint32_t pad24;                 // 0x24

        void AddRef() { refCount = (refCount + 1) & 0x8FBFFFFF; }

    protected:
        GASRefCountBase(ASRefCountCollector* collector)
            : rcc(collector), refCount(1) { vftable = DAT_142eaf9f0; }
    };

    // Owns one reference to a counted object. src: PDB 1.10.155
    template <class T>
    class SPtr
    {
    public:
        T* pObject;

        SPtr() : pObject(nullptr) {}
        SPtr(T* p) : pObject(p) { if (pObject != nullptr) pObject->AddRef(); }
        SPtr(const SPtr& other) : pObject(other.pObject)
        {
            if (pObject != nullptr)
                pObject->AddRef();
        }
        ~SPtr()
        {
            if (pObject != nullptr && (reinterpret_cast<size_t>(pObject) & 1) == 0 &&
                --pObject->refCount == 0)
                FUN_1421aca00(pObject);
        }
    };

    // src: PDB 1.10.155
    class VMAppDomain : public GASRefCountBase
    {
    public:
        VMAppDomain* ParentDomain;      // 0x28
    };

    // src: PDB 1.10.155
    struct GCGuard
    {
        ASRefCountCollector* GC;        // 0x00
    };

    // src: PDB 1.10.155
    class StringManager
    {
    public:
        char pad0[0x208];
        GFx::ASStringManager* pStringManager;   // 0x208
    };

    // src: PDB 1.10.155
    class VM
    {
    public:
        char pad0[0x10];
        StringManager& StringManagerRef;    // 0x10
        GCGuard GC;                         // 0x18
    };

    // src: PDB 1.10.155
    struct ArrayDefaultPolicy
    {
        size_t Capacity;

        ArrayDefaultPolicy() : Capacity(0) {}
    };

    // src: PDB 1.10.155
    template <class T>
    struct ArrayData
    {
        T* Data;                        // 0x00
        size_t Size;                    // 0x08
        ArrayDefaultPolicy Policy;      // 0x10

        ArrayData() : Data(nullptr), Size(0) {}
    };

    // src: PDB 1.10.155
    template <class T>
    struct ArrayLH
    {
        ArrayData<T> Data;

        void Add(const T& value)
        {
            FUN_1420cb580(&Data, this, Data.Size + 1);
            T* pSlot = &Data.Data[Data.Size - 1];
            if (pSlot != nullptr)
                new (pSlot) T(value);
        }
    };

    // src: PDB 1.10.155
    class AbcMultinameHash
    {
    public:
        void* pTable;       // 0x00

        AbcMultinameHash() : pTable(nullptr) {}
    };

    // src: PDB 1.10.155
    struct HashSetUncachedLH
    {
        void* pTable;       // 0x00

        HashSetUncachedLH() : pTable(nullptr) {}
    };

    // src: PDB 1.10.155
    class VMFile : public GASRefCountBase
    {
    public:
        VM* VMRef;                                  // 0x28
        SPtr<VMAppDomain> AppDomain;                // 0x30
        AbcMultinameHash IntNamespaces;             // 0x38
        ArrayLH<SPtr<ASStringNode> > IntNamespaceSets;  // 0x40
        ArrayLH<SPtr<ASStringNode> > IntStrings;        // 0x58
        AbcMultinameHash ActivationTraitsCache;     // 0x70
        ArrayLH<SPtr<ASStringNode> > LoadedClasses; // 0x78
        HashSetUncachedLH ASStringNodeSet;          // 0x90

        VMFile(VM& vm, VMAppDomain& appDomain);
    };

    VMFile::VMFile(VM& vm, VMAppDomain& appDomain)
        : GASRefCountBase(vm.GC.GC), VMRef(&vm), AppDomain(&appDomain)
    {
        SPtr<ASStringNode> emptyString(
            &vm.StringManagerRef.pStringManager->EmptyStringNode);
        IntStrings.Add(emptyString);
    }
}
}
}
}   // namespace f4m_1420656f0

// @f4 0x142065830
namespace f4m_142065830 {
// src: PC_PDB_2019 0x142065830 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, the array policy: the capacity member, the copy constructor that starts empty)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    private:
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template, ConstructArray)
    template <class T>
    class ConstructorMov
    {
    public:
        static void ConstructArray(void* p, unsigned __int64 count, const T* src);
    };

    // src: PDB 1.10.155 (struct template, base)
    template <class T, int Id>
    struct AllocatorLH : ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy, ResizeNoConstruct)
    template <class T, class AllocType, class PolicyType>
    struct ArrayDataBase
    {
        ArrayDataBase(const PolicyType& p) : Data(0), Size(0), Policy(p) {}

        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    // src: PDB 1.10.155 (struct template, base, the copy constructor, Append)
    template <class T, class AllocType, class PolicyType>
    struct ArrayData : ArrayDataBase<T, AllocType, PolicyType>
    {
        typedef ArrayDataBase<T, AllocType, PolicyType> BaseType;
        typedef ArrayData<T, AllocType, PolicyType> SelfType;

        ArrayData(const SelfType& a) : BaseType(a.Policy) { Append(a.Data, a.Size); }

        void Append(const T other[], unsigned __int64 count)
        {
            if (count)
            {
                unsigned __int64 oldSize = this->Size;

                BaseType::ResizeNoConstruct(this, this->Size + count);
                AllocType::ConstructArray(this->Data + oldSize, count, other);
            }
        }
    };

    // src: PDB 1.10.155 (class template, member Data, the copy constructor)
    template <class ArrayDataType>
    class ArrayBase
    {
    public:
        typedef ArrayBase<ArrayDataType> SelfType;

        ArrayBase(const SelfType& a) : Data(a.Data) {}

        ArrayDataType Data;
    };

    // src: PDB 1.10.155 (class template, base, the copy constructor)
    template <class T, int Id, class PolicyType>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, PolicyType> >
    {
    public:
        typedef ArrayBase<ArrayData<T, AllocatorLH<T, Id>, PolicyType> > BaseType;
        typedef ArrayLH<T, Id, PolicyType> SelfType;

        ArrayLH(const SelfType& a) : BaseType(a) {}
    };

    namespace GFx
    {
        namespace AS3
        {
            class Traits;

            // src: PDB 1.10.155 (class, 32 bytes; the members are one gap)
            class Value
            {
            public:
                unsigned char unknown000[0x20];
            };

            // src: PDB 1.10.155 (class, members pTraits and VTMethods, the constructor from traits and a parent table)
            class VTable
            {
            public:
                VTable(Traits& tr, const VTable& parent);

            private:
                Traits* pTraits;
                ArrayLH<Value, 331, ArrayDefaultPolicy> VTMethods;
            };

            // src: PC_PDB_2019 0x142065830 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            VTable::VTable(Traits& tr, const VTable& parent)
                : pTraits(&tr)
                , VTMethods(parent.VTMethods)
            {
            }
        }
    }
}
}   // namespace f4m_142065830

// @f4 0x142065b30
namespace f4m_142065b30 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// Refcounted payloads reached through a Value.
struct Extra {                 // weak-ref Extra, refcount at +0x00
    unsigned int RefCount;
};
struct ASString {              // string, refcount at +0x18
    char pad[0x18];
    unsigned int RefCount;
};
struct GASObject {             // object/namespace, refcount at +0x20
    char pad[0x20];
    unsigned int RefCount;
};

enum StrongRefType { StrongRef };

class Value {
public:
    struct VU {
        uint64_t v[2];
    };

    // Flags occupies 8 bytes at +0x00; copied as a qword, read as 32-bit kind.
    uint64_t Flags;            // +0x00
    Extra* Bonus;              // +0x08
    VU value;                  // +0x10

    bool IsWeakRef(unsigned int flags) const {
        return (flags >> 9) & 1;
    }

    // src: PC_PDB_2019 0x142065b30
    Value(const Value& other, StrongRefType);

    bool MakeStrongRef();
};

static inline void addRefObject(void* p) {
    GASObject* o = (GASObject*)p;
    unsigned int r = o->RefCount + 1;
    o->RefCount = r & 0x8fbfffff;
}

Value::Value(const Value& other, StrongRefType)
{
    Bonus = 0;                                      // Extra zero-init
    _mm_prefetch((const char*)&other, _MM_HINT_T1);  // prefetch source
    Flags = other.Flags;
    Bonus = other.Bonus;
    value = other.value;

    unsigned int flags = (unsigned int)other.Flags;
    int kind = flags & 0x1f;

    if (kind > 9) {
        if (IsWeakRef(flags)) {
            ++other.Bonus->RefCount;
        } else {
            switch (kind) {
            case 10:
                ++((ASString*)other.value.v[0])->RefCount;
                break;
            case 11: case 12: case 13: case 14: case 15:
                if (other.value.v[0])
                    addRefObject((void*)other.value.v[0]);
                break;
            case 16: case 17:
                if (other.value.v[1])
                    addRefObject((void*)other.value.v[1]);
                break;
            }
        }
    }

    if (IsWeakRef((unsigned int)Flags))
        MakeStrongRef();
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142065b30

// @f4 0x142065bd0
namespace f4m_142065bd0 {
// src: PC_PDB_2019 0x142065bd0

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ASStringData
{
    uint64_t field0;                  // 0x00
    uint64_t data;                    // 0x08
    uint8_t pad10[0x8];               // 0x10
    volatile uint32_t refCount;       // 0x18
};

struct ASString5bd
{
    ASStringData* pData;
};

struct Value5bd
{
    volatile uint32_t Flags;   // 0x00
    uint8_t pad04[4];
    volatile uint64_t Bonus;   // 0x08
    volatile uint64_t value0;  // 0x10
    volatile uint64_t value1;  // 0x18

    Value5bd(const ASString5bd& v);
};

struct Uninitialized5bd
{
    uint64_t a;
    volatile uint64_t x;
    Uninitialized5bd() {}
};

Value5bd::Value5bd(const ASString5bd& v)
{
    Uninitialized5bd u;
    Flags = 10;
    Bonus = 0;
    uint64_t p = (uint64_t)v.pData;
    value0 = p;
    ASStringData* d = v.pData;
    uint64_t end = d->data + 0x68;
    if ((uint64_t)d == end)
    {
        uint64_t saved = u.x;
        Flags &= 0xffffffec;
        Flags |= 0xc;
        value0 = 0;
        value1 = saved;
    }
    else
    {
        ASStringData* o = (ASStringData*)value0;
        ++o->refCount;
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142065bd0

// @f4 0x142065cd0
namespace f4m_142065cd0 {
struct Value
{
    uint32_t Flags;                 // 0x00
    uint8_t pad[4];
    uint64_t volatile f8;           // 0x08
    uint64_t volatile p10;          // 0x10
    uint64_t volatile p18;          // 0x18
};
struct ASStringNode
{
    uint8_t pad[8];
    void* pManager;                 // 0x08
    uint8_t pad2[8];
    uint32_t RefCount;              // 0x18
};
union VU { uint64_t volatile q[2]; uint32_t d[4]; };

// src: PC_PDB_2019 0x142065cd0
Value* FUN_142065cd0(Value* self, ASStringNode* v)
{
    VU vu;
    self->Flags = 0xa;
    self->f8 = 0;
    self->p10 = (uint64_t)v;
    if (v)
    {
        if ((uint64_t)v == (uint64_t)v->pManager + 0x68)
        {
            uint64_t x = vu.q[1];
            self->p10 = 0;
            self->p18 = x;
        }
        else
        {
            ++v->RefCount;
            return self;
        }
    }
    self->Flags &= 0xffffffec;
    self->Flags |= 0xc;
    return self;
}
}   // namespace f4m_142065cd0

// @f4 0x142065d20
namespace f4m_142065d20 {
uint64_t FUN_142065d20(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 13;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    if (arg2 == 0) {
        return arg1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg2 + 0x20) = ((value4 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace f4m_142065d20

// @f4 0x142065d50
namespace f4m_142065d50 {
uint64_t FUN_142065d50(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1) = 12;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    if (arg2 == 0) {
        return arg1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg2 + 0x20) = ((value4 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace f4m_142065d50

// @f4 0x142065d80
namespace f4m_142065d80 {
uint64_t FUN_142065d80(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint32_t*>(arg1) = 16;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    if (arg2 == 0) {
        return arg1;
    }
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg2 + 0x20) = ((value5 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace f4m_142065d80

// @f4 0x142065db0
namespace f4m_142065db0 {
struct Target142065db0_142065db0
{
    uint32_t flags;      
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint32_t unk20;
};

struct Source142065db0_142065db0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;      
};

Target142065db0_142065db0* FUN_142065db0(Target142065db0_142065db0* target, Source142065db0_142065db0* source, uint32_t value, uint8_t enable)
{
    target->flags = 0x11;
    target->unk08 = 0;
    target->unk18 = source;
    target->unk10 = value;

    if (source != 0)
    {
        uint32_t flags = source->flags;
        flags = (flags + 1) & 0x8fbfffff;
        source->flags = flags;
    }

    target->flags &= 0xfffff7ff;
    target->flags |= (uint32_t)(-(int)enable) & 0x800;

    return target;
}
}   // namespace f4m_142065db0

// @f4 0x142065df0
namespace f4m_142065df0 {
struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};


Object* FUN_142065df0(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_142065df0

// @f4 0x142065e00
namespace f4m_142065e00 {
struct Result
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint64_t unknown008;
    uint8_t unknown010;
};

struct DelayedWrite
{
    Result* target;
    uint8_t value;

    DelayedWrite(Result* target, uint8_t value) : target(target), value(value) {}
    ~DelayedWrite() { target->unknown010 = value; }
};

Result* FUN_142065e00(Result* object, uint8_t value)
{
    object->unknown000 = 1;
    object->unknown008 = 0;
    DelayedWrite delayed(object, value);
    return object;
}
}   // namespace f4m_142065e00

// @f4 0x142065e20
namespace f4m_142065e20 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};



Object* FUN_142065e20(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u0 = 0;
	apThis->u8 = 7;
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace f4m_142065e20

// @f4 0x142065e40
namespace f4m_142065e40 {
uint64_t FUN_1420801d0(uint64_t, uint32_t);

uint64_t FUN_142065e40(uint64_t arg1)
{
    *reinterpret_cast<uint16_t*>(arg1) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = FUN_1420801d0(arg1, 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult1;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = static_cast<uint64_t>(0);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(value9 + 0x18) = static_cast<uint64_t>(0);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (value11 + 0x20);
    return arg1;
}
}   // namespace f4m_142065e40

// @f4 0x142065ea0
namespace f4m_142065ea0 {
extern "C" void* FUN_1420b9510(void* self, uint32_t size);
extern "C" void FUN_1420c97b0(void* self, uint32_t flag);

struct Cls_142065ea0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" Cls_142065ea0* FUN_142065ea0(Cls_142065ea0* self)
{
    self->unk00 = reinterpret_cast<void*>(static_cast<uintptr_t>(0xffffffffffffffe0ULL));
    self->unk08 = nullptr;
    self->unk10 = nullptr;
    self->unk18 = nullptr;
    void* rax = FUN_1420b9510(self, 0x40);
    self->unk10 = rax;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x18) = nullptr;
    void* rax2 = self->unk10;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax2) + 0x20) = nullptr;
    void* rax3 = self->unk10;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax3) + 0x10) = nullptr;
    void* rax4 = self->unk10;
    rax4 = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rax4) + 0x28);
    self->unk08 = rax4;
    rax4 = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rax4) - 0x20);
    self->unk00 = rax4;
    FUN_1420c97b0(self, 1);
    return self;
}
}   // namespace f4m_142065ea0

// @f4 0x142065f20
namespace f4m_142065f20 {
extern "C" void FUN_14205ef80(void* self, void* param_rdx, void* param_r8);
extern "C" void FUN_1420d17d0(void* self, void* param_rdx);

extern "C" void* DAT_142eaef60;
extern "C" void* DAT_142eaf7b0;
extern "C" void* DAT_142eaf8b0;

struct FUN_14205e860_Sub {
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
};

struct FUN_14205e860_Obj {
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
};

struct FUN_14205e860_Arg {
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
};

extern "C" void* FUN_142065f20(FUN_14205e860_Obj* self, FUN_14205e860_Arg* arg)
{
    FUN_14205ef80(self, arg, &DAT_142eaef60);
    self->unk00 = (uint64_t)&DAT_142eaf7b0;
    FUN_14205e860_Sub* sub = *(FUN_14205e860_Sub**)((uint8_t*)arg->unk1d8 + 0xc8);
    if (sub->unk88 == 0) {
        void** vtable = *(void***)sub;
        typedef void (*FUN_VTBL)(void*);
        ((FUN_VTBL)vtable[0x50 / 8])(sub);
    }
    FUN_1420d17d0((uint8_t*)self + 0x88, (void*)sub->unk88);
    self->unk00 = (uint64_t)&DAT_142eaf8b0;
    return self;
}
}   // namespace f4m_142065f20

// @f4 0x142065fb0
namespace f4m_142065fb0 {
// src: PC_PDB_2019 0x142065fb0
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eb0e00[];
void FUN_14211d2f0(uint64_t dst, const char* src, uint64_t n);

struct ASStringNode
{
    const char* pData;            // 0x00
    uint8_t pad[0x10];            // 0x08..0x17
    volatile uint32_t RefCount;   // 0x18
    uint32_t HashFlags;           // 0x1c
    uint32_t Size;                // 0x20
};

struct WideStringStorage
{
    uint64_t vptr;        // 0
    volatile uint32_t refCount;  // 8
    uint32_t pad0c;       // 0xc
    ASStringNode* pNode;  // 0x10
    uint8_t data[8];      // 0x18
    WideStringStorage(ASStringNode* pnode);
};

WideStringStorage::WideStringStorage(ASStringNode* pnode)
{
    this->pNode = pnode;
    this->vptr = (uint64_t)DAT_142d274a0;
    this->refCount = 1;
    this->vptr = (uint64_t)DAT_142eb0e00;
    ++pnode->RefCount;
    ASStringNode* n = this->pNode;
    FUN_14211d2f0((uint64_t)&this->data, (const char*)n->pData, n->Size);
}
}   // namespace f4m_142065fb0
