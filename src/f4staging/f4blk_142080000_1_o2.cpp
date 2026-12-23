// src/f4staging/f4blk_142080000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1420810c0
namespace f4m_1420810c0 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace GFx
{

class ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class Value
{
public:
    void Assign(ASString const& v);

private:
    enum Kind
    {
        kString = 0xa,
        kStringStatic = 0xc,
        kLastPrimitive = 9
    };

    union Extra
    {
        unsigned long* counter;
        uint64_t bits;
    };

    union VU
    {
        VU() {}
        explicit VU(ASStringNode* p) : node(p) {}
        ASStringNode* node;
        volatile uint64_t words[2];
    };

    volatile unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x1420810c0
void Value::Assign(ASString const& v)
{
    const uint64_t zero = 0;
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & 0x1fu);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* counter = Bonus.counter;
            if (--*counter == 0)
                DAT_146577eb0->Free(counter);
            Flags &= 0xfffffde0u;
            Bonus.bits = zero;
            value.words[0] = zero;
            value.words[1] = zero;
        }
        else
            FUN_1420c6890(this);
    }

    if (v.pNode == reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(v.pNode->pManager) + 0x68))
    {
        VU scratch;
        const uint64_t tail = scratch.words[1];
        Flags &= 0xffffffecu;
        Flags |= kStringStatic;
        value.words[0] = 0;
        value.words[1] = tail;
    }
    else
    {
        Flags &= 0xffffffeau;
        Flags |= kString;
        value = VU(v.pNode);
        ++value.node->RefCount;
    }
}
}
}
}
}   // namespace f4m_1420810c0

// @f4 0x142081180
namespace f4m_142081180 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace GFx
{

class ASStringManager;

struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class Value
{
public:
    void Assign(ASStringNode* v);

private:
    enum Kind
    {
        kString = 0xa,
        kStringStatic = 0xc,
        kLastPrimitive = 9
    };

    union Extra
    {
        unsigned long* counter;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(ASStringNode* p) : node(p) {}
        ASStringNode* node;
        uint64_t words[2];
    };

    volatile unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x142081180
void Value::Assign(ASStringNode* v)
{
    const uint64_t zero = 0;
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & 0x1fu);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* counter = Bonus.counter;
            if (--*counter == 0)
                DAT_146577eb0->Free(counter);
            Flags &= 0xfffffde0u;
            Bonus.bits = zero;
            value.words[0] = zero;
            value.words[1] = zero;
        }
        else
            FUN_1420c6890(this);
    }

    value = VU(v);

    if (v)
    {
        if (v == reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(v->pManager) + 0x68))
        {
            value = VU(nullptr);
            Flags &= 0xffffffecu;
            Flags |= kStringStatic;
        }
        else
        {
            Flags &= 0xffffffeau;
            Flags |= kString;
            ++v->RefCount;
        }
    }
    else
    {
        Flags &= 0xffffffecu;
        Flags |= kStringStatic;
    }
}
}
}
}
}   // namespace f4m_142081180

// @f4 0x142081240
namespace f4m_142081240 {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0) {
            DAT_146577eb0->Free(this);
        }
    }
};

struct RefCountBase {
    char pad00[0x20];
    unsigned int RefCount;

    void AddRef() {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNamespace = 10,
        kObject = 13
    };

    struct VU {
        RefCountBase* VObj;
        void* VPad;
    };

    unsigned int Flags;
    unsigned int pad04;
    WeakProxy* VWeak;
    VU value;

private:
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                VWeak->Release();
                VWeak = 0;
                value.VObj = 0;
                value.VPad = 0;
                Flags &= ~0x21Fu;
            } else {
                ReleaseInternal();
            }
        }
    }

    void AssignObject(RefCountBase* p);
};

void Value::AssignObject(RefCountBase* p) {
    Release();
    Flags = (Flags & ~0x1Fu) | kObject;
    VU u;
    u.VObj = p;
    value = u;
    if (p) {
        p->AddRef();
    }
}

}
}
}
}   // namespace f4m_142081240

// @f4 0x1420812d0
namespace f4m_1420812d0 {
// src: PC_PDB_2019 0x1420812d0
// Scaleform::GFx::AS3::Value::Assign(Object*) (Scaleform/GFx/AS3/AS3_All.cpp): releases the old value, then holds a
// counted reference to the object.

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace GFx { namespace AS3 {

// src: Scaleform SDK (GASRefCountBase: the collector's count and flags at +0x20)
class GASRefCountBase
{
public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFF;
    }

    char unk00[0x20];
    uint32_t RefCount;   // 20
};

// src: PC_PDB_2019 (AS3::Object, reduced)
class Object : public GASRefCountBase
{
};

class Value;
void FUN_1420c6890(Value* value) throw();  // ReleaseInternal

// src: Scaleform SDK (AS3 weak proxy: reference count first)
struct WeakProxy
{
    int32_t RefCount;
};

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, then the value storage)
class Value
{
public:
    enum KindType { kObject = 12 };

    // src: Scaleform SDK (Value::VU, the two-word value storage)
    union VU
    {
        VU() {}
        VU(Object* v) { VS._1.VObj = v; }

        struct
        {
            union { Object* VObj; void* VPtr; } _1;
            union { void* VPtr; } _2;
        } VS;
    };

    void Assign(Object* v);

    void Release() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    void ReleaseWeakRef() throw()
    {
        WeakProxy* p = Bonus;
        if (--p->RefCount == 0)
            DAT_146577eb0->Free(p);
        Bonus = 0;
        value.VS._1.VPtr = 0;
        value.VS._2.VPtr = 0;
        kind = 0;
        weakRef = 0;
    }

    void SetKind(KindType k) { kind = k; }
    bool IsWeakRef() const { return weakRef != 0; }

    union
    {
        uint32_t Flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };

    WeakProxy* Bonus;   // 08
    VU value;           // 10
};

void Value::Assign(Object* v)
{
    Release();
    SetKind(kObject);
    value = v;
    if (v)
        v->AddRef();
}

}}  // GFx::AS3

}  // Scaleform
}   // namespace f4m_1420812d0

// @f4 0x142081360
namespace f4m_142081360 {
struct DisplayObject;
struct VMAppDomain;

struct RefCountBaseGC
{
    uint8_t pad0[0x20];
    uint32_t RefCount;
};

struct AvmDisplayObj
{
    uint64_t base;
    volatile uintptr_t pAS3CollectiblePtr;
    DisplayObject* pAS3RawPtr;
    void* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    uint8_t Flags;

    void FUN_142081360(DisplayObject* pas3obj);
};

void FUN_1420c6790(void*);

void AvmDisplayObj::FUN_142081360(DisplayObject* pas3obj)
{
    pAS3RawPtr = pas3obj;
    uintptr_t oldPtr = pAS3CollectiblePtr;
    if (oldPtr != 0)
    {
        if ((oldPtr & 1) != 0)
        {
            pAS3CollectiblePtr = oldPtr - 1;
        }
        else
        {
            RefCountBaseGC* oldObj = (RefCountBaseGC*)oldPtr;
            uint32_t count = oldObj->RefCount;
            if ((count & 0x3fffff) != 0)
            {
                oldObj->RefCount = count - 1;
                FUN_1420c6790(oldObj);
            }
        }
        pAS3CollectiblePtr = (uintptr_t)0;
    }
}
}   // namespace f4m_142081360

// @f4 0x1420813c0
namespace f4m_1420813c0 {
struct RefTarget_1420813c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;   
};

struct RefHolder_1420813c0
{
    RefTarget_1420813c0* target;   
};

void FUN_1421aca00(RefTarget_1420813c0* target);

void FUN_1420813c0(RefHolder_1420813c0* holder, RefTarget_1420813c0* incoming)
{
    ++incoming->refCount;
    RefTarget_1420813c0* previous = holder->target;
    if (--previous->refCount == 0)
        FUN_1421aca00(previous);
    holder->target = incoming;
}
}   // namespace f4m_1420813c0

// @f4 0x142081400
namespace f4m_142081400 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct WeakProxy
{
    unsigned RefCount;
};

struct VObject
{
    char pad[0x18];
    unsigned RefCount;
    char gap[4];
    unsigned Size;
};

struct Extra
{
    WeakProxy* pWeakProxy;
};

class Value
{
public:
    void AssignUnsafe(const Value& other);
    unsigned long Flags;
    Extra Bonus;
    VObject* str;
    VObject* obj;
};

// src: PC_PDB_2019 0x142081400
void Value::AssignUnsafe(const Value& other)
{
    if (&other != this)
    {
        _mm_prefetch((const char*)&other, _MM_HINT_T1);
        *this = other;
        unsigned long flags = Flags;
        int type = flags & 0x1f;
        if (type > 9)
        {
            if ((unsigned char)(flags >> 9) & 1)
            {
                ++Bonus.pWeakProxy->RefCount;
                return;
            }
            if (type != 10)
            {
                if (type <= 10)
                    return;
                VObject* node;
                if (type > 15)
                {
                    if (type > 17)
                        return;
                    node = obj;
                }
                else
                    node = str;
                if (node)
                {
                    node->Size = (node->Size + 1) & 0x8fbfffff;
                    return;
                }
            }
            else
                ++str->RefCount;
        }
    }
}

}}}
}   // namespace f4m_142081400

// @f4 0x142081480
namespace f4m_142081480 {
namespace Scaleform { namespace GFx {

struct ASStringManager
{
    char pad[0x68];
    char emptyNode[1];      // 0x68
};

class ASStringNode
{
public:
    char pad[8];
    ASStringManager* pManager;  // 0x08
    char pad2[0x8];
    unsigned int RefCount;      // 0x18
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

class Value
{
public:
    enum { kKindMask = 0x1f, kString = 10, kStringEmpty = 12 };

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    void AssignUnsafe(const ASString& v);

    unsigned long Flags;
    void* Bonus;
    VU value;
};

// src: PC_PDB_2019 0x142081480
void Value::AssignUnsafe(const ASString& v)
{
    if ((char*)v.pNode == v.pNode->pManager->emptyNode)
    {
        Flags = (Flags & ~kKindMask) | kStringEmpty;
        VU t;
        t.VObj[0] = 0;
        value = t;
    }
    else
    {
        Flags = (Flags & ~kKindMask) | kString;
        VU t;
        t.VObj[0] = v.pNode;
        value = t;
        ++((ASStringNode*)value.VObj[0])->RefCount;
    }
}

}}}
}   // namespace f4m_142081480

// @f4 0x1420814e0
namespace f4m_1420814e0 {
// src: Scaleform GFx 4.3.28 public source (GPL-3), Src/GFx/AS3/AS3_Value.h + AS3_Value.cpp (AssignUnsafe).
// Layouts from the PDB: Flags +0x00, Bonus +0x08, value +0x10 (16 bytes). ASStringNode's refcount is at +0x18, its manager at
// +0x08, and the manager's null-string node sits AT manager+0x68 (the game compares the node against that address).

struct ASStringManager;

struct ASStringNode {
    char pad_0x08[0x08];
    ASStringManager* pManager;      // +0x08
    char pad_0x10[0x08];            // +0x10
    unsigned int RefCount;          // +0x18

    bool IsNull() const;
    void AddRef() { ++RefCount; }
};

struct ASStringManager {
    char pad_0x68[0x68];            // the null-string node starts at +0x68
    ASStringNode NullNode;
};

inline bool ASStringNode::IsNull() const { return this == &pManager->NullNode; }

// The value union: assignment from a string node copies a 16-byte temporary (its upper half is not initialised by the
// constructor, which is why the game loads it from its own frame).
union VU {
    ASStringNode* VStr;
    long long raw[2];

    VU() {}
    VU(ASStringNode* p) { VStr = p; }
};

struct Value {
    unsigned int Flags;             // +0x00
    unsigned int pad_0x04;
    void* Bonus;                    // +0x08
    VU value;                       // +0x10

    void SetKind(unsigned int k) { Flags = (Flags & ~0x1Fu) | k; }
    void AssignUnsafe(ASStringNode* v);
};

void Value::AssignUnsafe(ASStringNode* v)
{
    value = v;
    if (v)
    {
        if (v->IsNull())
        {
            value = (ASStringNode*)0;
            SetKind(12);            // kObject
        }
        else
        {
            SetKind(10);            // kString
            v->AddRef();
        }
    }
    else
        SetKind(12);                // kObject
}
}   // namespace f4m_1420814e0

// @f4 0x142081530
namespace f4m_142081530 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct Class
{
    uint8_t unknown000[0x20];
    uint32_t refCount;
};

struct VU
{
    Class* pClass;
    uint64_t data;
};

struct Value
{
    uint32_t Flags;
    uint8_t unknown004[4];
    uint8_t Bonus[8];
    VU value;
};

}
}
}

void FUN_142081530(Scaleform::GFx::AS3::Value* object, Scaleform::GFx::AS3::Class* v)
{
    Scaleform::GFx::AS3::VU temp;
    temp.pClass = v;
    object->Flags &= 0xffffffed;
    object->Flags |= 0xd;
    object->value = temp;
    if (v != NULL)
    {
        v->refCount = (v->refCount + 1) & 0x8fbfffff;
    }
}
}   // namespace f4m_142081530

// @f4 0x142081560
namespace f4m_142081560 {
// src: PC_PDB_2019 0x142081560
namespace Scaleform { namespace GFx { namespace AS3 {

class GASRefCountBase
{
public:
    // Adds one reference, dropping the collector's mark bits.
    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
protected:
    void*    unk00;
    void*    unk08;
    void*    unk10;
    void*    unk18;
    unsigned RefCount;
    unsigned unk24;
};

class Object : public GASRefCountBase
{
public:
    void*    pTraits;
    void*    DynAttrs;
    void*    pUserDataHolder;
};

class Value
{
public:
    struct Extra
    {
        void* unk00;
    };

    struct VU
    {
        explicit VU(Object* p) : VPtr(p) {}
        void*   VPtr;
        void*   unk08;
    };

    void AssignUnsafe(Object* v);

    unsigned Flags;
    Extra    Bonus;
    VU       value;
};

// Stores an object instance into this value without any bookkeeping.
void Value::AssignUnsafe(Object* v)
{
    Flags = (Flags & 0xFFFFFFEC) | 0x0C;
    value = VU(v);
    if (v)
        v->AddRef();
}

}}}
}   // namespace f4m_142081560
