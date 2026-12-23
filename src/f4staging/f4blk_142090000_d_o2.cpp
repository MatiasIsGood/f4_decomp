// src/f4staging/f4blk_142090000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14209d0a0
namespace f4m_14209d0a0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            };

            typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** pchild);

            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // stand-in: Scaleform's cached-entry hash, only what iteration needs
            template <class V>
            class MultinameHashSet
            {
            public:
                struct Entry
                {
                    bool IsEmpty() const { return NextInChain == -2; }

                    SPInt NextInChain;
                    UPInt HashValue;
                    void* Key[2];
                    V Value;
                };

                struct TableType
                {
                    UPInt EntryCount;
                    UPInt SizeMask;
                    Entry Entries[1];
                };

                class ConstIterator
                {
                public:
                    ConstIterator() : pHash(0), Index(0) {}
                    ConstIterator(const MultinameHashSet* phash, SPInt index) : pHash(phash), Index(index) {}

                    bool IsEnd() const { return pHash == 0 || pHash->pTable == 0 || Index > (SPInt)pHash->pTable->SizeMask; }
                    const Entry& operator*() const { return pHash->E(Index); }
                    void operator++()
                    {
                        if (Index <= (SPInt)pHash->pTable->SizeMask)
                        {
                            Index++;
                            while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                                Index++;
                        }
                    }

                    const MultinameHashSet* pHash;
                    SPInt Index;
                };

                const Entry& E(UPInt index) const { return pTable->Entries[index]; }

                ConstIterator Begin() const
                {
                    if (pTable == 0)
                        return ConstIterator(0, 0);
                    UPInt i = 0;
                    while (i <= pTable->SizeMask && E(i).IsEmpty())
                        ++i;
                    return ConstIterator(this, i);
                }

                TableType* pTable;
            };

            template <class T, int SID>
            class AbcMultinameHash
            {
            public:
                void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;

                MultinameHashSet<T> Cont;
            };

            // src: PC_PDB_2019 0x14209d0a0
            template <>
            void AbcMultinameHash<SPtr<Instances::fl::Namespace>, 340>::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const
            {
                MultinameHashSet<SPtr<Instances::fl::Namespace> >::ConstIterator it;
                it = Cont.Begin();
                for (; !it.IsEnd(); ++it)
                {
                    const SPtr<Instances::fl::Namespace>& v = (*it).Value;
                    if (v.GetPtr())
                        (*op)(prcc, (const RefCountBaseGC<328>**)&v);
                }
            }
        }
    }
}
}   // namespace f4m_14209d0a0

// @f4 0x14209d190
namespace f4m_14209d190 {
// src: PC_PDB_2019 0x14209d190
namespace Scaleform {

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };

template <class T, int SID, class P = ArrayDefaultPolicy> class ArrayDH
{
public:
    T* Data;
    unsigned __int64 Size;
    P Policy;
    void* pHeap;
    unsigned __int64 GetSize() const { return Size; }
    const T& operator[](unsigned __int64 i) const { return Data[i]; }
};

template <class T, int SID, class P = ArrayDefaultPolicy> class ArrayLH
{
public:
    T* Data;
    unsigned __int64 Size;
    P Policy;
    unsigned __int64 GetSize() const { return Size; }
    const T& operator[](unsigned __int64 i) const { return Data[i]; }
};

namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC;
template <int Stat> class RefCountCollector;

class Value
{
public:
    enum KindType { kString = 10, kNamespace = 11, kObject = 12, kClass = 13, kFunction = 14, kThunk = 15, kThunkFunction = 16, kVTableInd = 17 };
    typedef void (*GcOp)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

    unsigned int Flags;
    void* Bonus;
    struct VStruct
    {
        RefCountBaseGC<328>* _1;
        RefCountBaseGC<328>* _2;
    } VS;

    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    bool IsGarbageCollectable() const { return GetKind() > kString; }
    const RefCountBaseGC<328>** GetObjectPtr() const
    {
        return (GetKind() - kNamespace <= (unsigned)(kThunk - kNamespace)) ? (const RefCountBaseGC<328>**)&VS._1 : 0;
    }
    void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const
    {
        if (IsGarbageCollectable() && !IsWeakRef())
        {
            int kind = GetKind();
            if (kind >= kNamespace)
            {
                if (kind > kThunk)
                {
                    if (kind <= kVTableInd && VS._2)
                        op(prcc, (const RefCountBaseGC<328>**)&VS._2);
                }
                else if (VS._1)
                {
                    op(prcc, GetObjectPtr());
                }
            }
        }
    }
};

void ForEachChild_GC(RefCountCollector<328>* prcc, const ArrayDH<Value, 2, ArrayDefaultPolicy>& v, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**))
{
    for (unsigned __int64 i = 0; i < v.GetSize(); ++i)
        v[i].ForEachChild_GC(prcc, op);
}

}}}
}   // namespace f4m_14209d190

// @f4 0x14209d240
namespace f4m_14209d240 {
// src: PC_PDB_2019 0x14209d240
namespace Scaleform {

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };

template <class T, int SID, class P = ArrayDefaultPolicy> class ArrayDH
{
public:
    T* Data;
    unsigned __int64 Size;
    P Policy;
    void* pHeap;
    unsigned __int64 GetSize() const { return Size; }
    const T& operator[](unsigned __int64 i) const { return Data[i]; }
};

template <class T, int SID, class P = ArrayDefaultPolicy> class ArrayLH
{
public:
    T* Data;
    unsigned __int64 Size;
    P Policy;
    unsigned __int64 GetSize() const { return Size; }
    const T& operator[](unsigned __int64 i) const { return Data[i]; }
};

namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC;
template <int Stat> class RefCountCollector;

class Value
{
public:
    enum KindType { kString = 10, kNamespace = 11, kObject = 12, kClass = 13, kFunction = 14, kThunk = 15, kThunkFunction = 16, kVTableInd = 17 };
    typedef void (*GcOp)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

    unsigned int Flags;
    void* Bonus;
    struct VStruct
    {
        RefCountBaseGC<328>* _1;
        RefCountBaseGC<328>* _2;
    } VS;

    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    bool IsGarbageCollectable() const { return GetKind() > kString; }
    const RefCountBaseGC<328>** GetObjectPtr() const
    {
        return (GetKind() - kNamespace <= (unsigned)(kThunk - kNamespace)) ? (const RefCountBaseGC<328>**)&VS._1 : 0;
    }
    void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const
    {
        if (IsGarbageCollectable() && !IsWeakRef())
        {
            int kind = GetKind();
            if (kind >= kNamespace)
            {
                if (kind > kThunk)
                {
                    if (kind <= kVTableInd && VS._2)
                        op(prcc, (const RefCountBaseGC<328>**)&VS._2);
                }
                else if (VS._1)
                {
                    op(prcc, GetObjectPtr());
                }
            }
        }
    }
};

void ForEachChild_GC(RefCountCollector<328>* prcc, const ArrayLH<Value, 2, ArrayDefaultPolicy>& v, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**))
{
    for (unsigned __int64 i = 0; i < v.GetSize(); ++i)
        v[i].ForEachChild_GC(prcc, op);
}

}}}
}   // namespace f4m_14209d240

// @f4 0x14209d2f0
namespace f4m_14209d2f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N> class RefCountBaseGC;
template <int N> class RefCountCollector;

typedef void (*GCOp)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

class Value
{
public:
    enum KindType { kNamespace = 10, kClass0 = 11, kEnd0 = 15, kEnd1 = 17 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    union VU
    {
        bool BValue;
        double NValue;
        const RefCountBaseGC<328>* VObj[2];
    };

    uint32_t Flags;
    void* Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14209d2f0
void ForEachChild_GC(RefCountCollector<328>* prcc, const Value& v, GCOp op)
{
    if (v.IsRefCounted() && !v.IsWeakRef())
    {
        switch (v.GetKind())
        {
        case 11: case 12: case 13: case 14: case 15:
            if (v.value.VObj[0])
            {
                const RefCountBaseGC<328>** p = 0;
                if ((unsigned)(v.GetKind() - 11) <= 4)
                    p = (const RefCountBaseGC<328>**)&v.value.VObj[0];
                op(prcc, p);
            }
            break;
        case 16: case 17:
            if (v.value.VObj[1])
                op(prcc, (const RefCountBaseGC<328>**)&v.value.VObj[1]);
            break;
        default:
            break;
        }
    }
}

}}}
}   // namespace f4m_14209d2f0

// @f4 0x14209d350
namespace f4m_14209d350 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <uint32_t N> class RefCountBaseGC;
template <uint32_t N> class RefCountCollector;

typedef void (*RefCountCollectorOp)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

inline void ForEachChild_GC_Helper(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** ptr, RefCountCollectorOp op)
{
    if (*ptr)
        op(prcc, ptr);
}

struct Value
{
    uint32_t Flags;
    uint32_t Pad04;
    uint64_t Bonus;
    const RefCountBaseGC<328>* Obj1;
    const RefCountBaseGC<328>* Obj2;

    int32_t GetKind() const { return static_cast<int32_t>(Flags & 0x1F); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void ForEachChild_GC(RefCountCollector<328>* prcc, RefCountCollectorOp op) const
    {
        int32_t kind = GetKind();
        if (kind > 0xA && !IsWeakRef())
        {
            if (kind >= 0xB)
            {
                if (kind > 0xF)
                {
                    if (kind <= 0x11)
                    {
                        if (Obj2)
                            op(prcc, const_cast<const RefCountBaseGC<328>**>(&Obj2));
                    }
                }
                else
                {
                    if (Obj1)
                    {
                        const RefCountBaseGC<328>** p = (static_cast<uint32_t>(kind - 0xB) <= 4)
                            ? const_cast<const RefCountBaseGC<328>**>(&Obj1)
                            : 0;
                        op(prcc, p);
                    }
                }
            }
        }
    }
};

struct Multiname
{
    uint32_t Kind;
    uint32_t Pad04;
    const RefCountBaseGC<328>* Obj;
    Value Name;

    void ForEachChild_GC(RefCountCollector<328>* prcc, RefCountCollectorOp op) const
    {
        if (Obj)
            op(prcc, const_cast<const RefCountBaseGC<328>**>(&Obj));
        Name.ForEachChild_GC(prcc, op);
    }
};

struct MultinameArray
{
    Multiname* Data;
    uint64_t Size;
    uint64_t Capacity;
};

class Traits
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, RefCountCollectorOp op) const;
};

namespace InstanceTraits {

class Traits : public AS3::Traits
{
public:
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
    uint64_t f58;
    uint64_t f60;
    uint64_t f68;
    uint64_t f70;
    uint64_t f78;
    uint64_t f80;
    uint64_t f88;
    uint64_t f90;
    uint64_t f98;
    uint64_t fA0;
    uint64_t fA8;
    uint64_t fB0;
    uint64_t fB8;
    uint64_t fC0;
    const RefCountBaseGC<328>* Ns;
};

class CTraits : public Traits
{
public:
    const void* CI;
    MultinameArray ImplementsInterfaces;

    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, RefCountCollectorOp op) const;
};

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14209d350
void Scaleform::GFx::AS3::InstanceTraits::CTraits::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*op)(Scaleform::GFx::AS3::RefCountCollector<328>*, Scaleform::GFx::AS3::RefCountBaseGC<328> const**)) const
{
    AS3::Traits::ForEachChild_GC(prcc, op);

    if (Ns)
        op(prcc, const_cast<const RefCountBaseGC<328>**>(&Ns));

    uint64_t size = ImplementsInterfaces.Size;
    for (uint64_t i = 0; i < size; ++i)
    {
        ImplementsInterfaces.Data[i].ForEachChild_GC(prcc, op);
    }
}
}   // namespace f4m_14209d350

// @f4 0x14209d430
namespace f4m_14209d430 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void FUN_14209d590(void);

void FUN_14209d430(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  FUN_14209d590();
  if (*(int64_t *)(argument1 + 0x40) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x40));
  }
  if (*(int64_t *)(argument1 + 0x48) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x48));
  }
  return;
}
}   // namespace f4m_14209d430

// @f4 0x14209d480
namespace f4m_14209d480 {
// Empty stub: returns immediately without touching any state.
void FUN_14209d480() {
}
}   // namespace f4m_14209d480

// @f4 0x14209d490
namespace f4m_14209d490 {
struct Value_14209d490 {
    uint32_t unk00;
    uint8_t unk04[0xc];
    void* unk10;
    void* unk18;
};

struct Multiname_14209d490 {
    uint32_t unk00;
    uint8_t unk04[4];
    void* unk08;
    Value_14209d490 unk10;
};

// src: PC_PDB_2019 0x14209d490
void FUN_14209d490(Multiname_14209d490* multiname, void* prcc, void (*op)(void*, void**))
{
    if (multiname->unk08)
        op(prcc, &multiname->unk08);

    int kind = (int)multiname->unk10.unk00;
    int low = kind & 0x1f;
    uint32_t flagWord = (uint32_t)kind;

    if (low <= 0xa || (((uint8_t)(flagWord >> 9)) & 1) != 0)
        return;
    if (low < 0xb)
        return;

    void** child;
    if (low > 0xf) {
        if (low > 0x11)
            return;
        child = &multiname->unk10.unk18;
        if (!*child)
            return;
    } else {
        void** candidate = &multiname->unk10.unk10;
        if (!*candidate)
            return;
        child = 0;
        uint32_t index = (uint32_t)(low - 0xb);
        if (index <= 4)
            child = candidate;
    }

    op(prcc, child);
}
}   // namespace f4m_14209d490

// @f4 0x14209d520
namespace f4m_14209d520 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void FUN_14209d520(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  uint64_t value1;
  uint64_t value2;

  value1 = *(uint64_t *)(argument1 + 0x30);
  value2 = 0;
  if (value1 != 0) {
    do {
      if (*(int64_t *)(*(int64_t *)(argument1 + 0x28) + value2 * 8) != 0) {
        (*argument3)((uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x28) + value2 * 8));
      }
      value2 = value2 + 1;
    } while (value2 < value1);
  }
  return;
}
}   // namespace f4m_14209d520

// @f4 0x14209d590
namespace f4m_14209d590 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// Reduced form of the Scaleform SDK hash set (Kernel/SF_Hash.h):
// only the const iteration this function uses.
template<class C>
struct HashsetCachedNodeEntry
{
    bool IsEmpty() const { return NextInChain == -2; }

    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
};

template<class C, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
        // Entry array follows.
    };

    const Entry& E(UPInt index) const
    {
        return reinterpret_cast<const Entry*>(pTable + 1)[index];
    }

    struct ConstIterator
    {
        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const HashSetBase* h, SPInt i) : pHash(h), Index(i) {}

        const C& operator*() const { return pHash->E(Index).Value; }
        const C* operator->() const { return &pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool IsEnd() const
        {
            return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask);
        }

        const HashSetBase* pHash;
        SPInt              Index;
    };

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);
        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }

    TableType* pTable;
};

template<class K, class V>
struct HashNode
{
    K First;
    V Second;
};

namespace GFx {
namespace AS3 {

template<int Stat> class RefCountBaseGC;
template<int Stat> class RefCountCollector;
class Traits;
class Object;
class ASStringNode;

typedef void (*GcOp)(RefCountCollector<328>*, const RefCountBaseGC<328>**);

class GASRefCountBase
{
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;

    UPInt uiUnknown08;   // meaning unknown (ref-count base data)
    UPInt uiUnknown10;   // meaning unknown
    UPInt uiUnknown18;   // meaning unknown
    UPInt uiUnknown20;   // meaning unknown
};

template<class T>
class SPtr
{
public:
    T* pObject;
};

// Reduced AS3 value: a 5-bit kind plus flags, then the value payload.
class Value
{
public:
    // Kind numbers 11..17 hold collectable pointers; names past kObject are guesses.
    enum KindType
    {
        kNamespace = 10,
        kObject = 11,
        kClass = 12,
        kFunction = 13,
        kThunkFunction = 14,
        kVTableIndFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    enum { kWeakRef = 9 };   // flag bit: the value holds a weak reference

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsWeakRef() const { return ((Flags >> kWeakRef) & 1) != 0; }
    bool IsGarbageCollectable() const { return GetKind() > kNamespace && !IsWeakRef(); }
    bool IsObject() const { return GetKind() >= kObject && GetKind() <= kVTableIndFunction; }

    // Address of the object pointer as a collector reference (null if not an object kind).
    const RefCountBaseGC<328>** GetObjectGCRef() const
    {
        return IsObject() ? (const RefCountBaseGC<328>**)&VS1 : 0;
    }

    unsigned int Flags;
    void*        Bonus;    // weak proxy
    Object*      VS1;      // value.VS._1
    Object*      VS2;      // value.VS._2
};

// Free AS3 helpers; the game also keeps out-of-line copies of both
// under these names. Here they are inlined into the caller.
inline void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& v, GcOp op)
{
    switch (v.GetKind())
    {
    case Value::kObject:
    case Value::kClass:
    case Value::kFunction:
    case Value::kThunkFunction:
    case Value::kVTableIndFunction:
        if (v.VS1)
            (*op)(prcc, v.GetObjectGCRef());
        break;
    case Value::kThunkClosure:
    case Value::kVTableIndClosure:
        if (v.VS2)
            (*op)(prcc, (const RefCountBaseGC<328>**)&v.VS2);
        break;
    default:
        break;
    }
}

inline void ForEachChild_GC(RefCountCollector<328>* prcc, const Value& v, GcOp op)
{
    if (v.IsGarbageCollectable())
        ForEachChild_GC_Internal(prcc, v, op);
}

class Traits
{
public:
    void ForEachChild_GC_Slot(RefCountCollector<328>* prcc, const Object& obj, GcOp op) const;
};

class Object : public GASRefCountBase
{
public:
    struct UserDataHolder;

    struct DynAttrsKey
    {
        unsigned int  Flags;
        ASStringNode* pName;
    };

    typedef HashNode<DynAttrsKey, Value> DynAttrsNode;
    typedef HashSetBase<DynAttrsNode, HashsetCachedNodeEntry<DynAttrsNode> > DynAttrsType;

    virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                                 void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

    SPtr<Traits>  pTraits;
    DynAttrsType  DynAttrs;
    UserDataHolder* pUserDataHolder;
};

// src: PC_PDB_2019 0x14209d590
void Object::ForEachChild_GC(RefCountCollector<328>* prcc,
                             void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const
{
    DynAttrsType::ConstIterator it;
    for (it = DynAttrs.Begin(); !it.IsEnd(); ++it)
        AS3::ForEachChild_GC(prcc, it->Second, op);

    if (pTraits.pObject)
        pTraits.pObject->ForEachChild_GC_Slot(prcc, *this, op);

    if (pTraits.pObject)
        (*op)(prcc, (const RefCountBaseGC<328>**)&pTraits.pObject);
}

}
}
}
}   // namespace f4m_14209d590

// @f4 0x14209d710
namespace f4m_14209d710 {
typedef uint64_t vfunc_t(...);

void FUN_14209d710(uint8_t *self,uint8_t *a1, vfunc_t *a2)
{
    int64_t v1;
    uint8_t **v2;
    int64_t v3;
    int64_t v4;

    v3 = *(int64_t *)(self + 0x10);
    if (v3 != 0) {
        v4 = 0;
        do {
            v1 = *(int64_t *)(self + 8);
            v2 = (uint8_t **)(v1 + 0x28 + v4);
            if (*v2 != (uint8_t *)0x0) {
                (*(vfunc_t *)(a2))(a1,v2);
            }
            v2 = (uint8_t **)(v1 + 0x18 + v4);
            if (*v2 != (uint8_t *)0x0) {
                (*(vfunc_t *)(a2))(a1,v2);
            }
            v2 = (uint8_t **)(v1 + 0x20 + v4);
            if (*v2 != (uint8_t *)0x0) {
                (*(vfunc_t *)(a2))(a1,v2);
            }
            v4 = v4 + 0x38;
            v3 = v3 + -1;
        } while (v3 != 0);
    }
    return;
}
}   // namespace f4m_14209d710

// @f4 0x14209d7a0
namespace f4m_14209d7a0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            };

            class Value;

            typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** pchild);

            void ForEachChild_GC(RefCountCollector<328>* prcc, const Value& v, GcOp op);

            // stand-in: only the fixed values are reached here
            class Object
            {
            public:
                const Value& GetFixedValue(UInt32 ind) const;

                char unk00[0xb0];
                Value* FixedValues;
            };

            class Value
            {
            public:
                unsigned Flags;
                void* Bonus;
                void* VPtr[2];
            };

            inline const Value& Object::GetFixedValue(UInt32 ind) const { return FixedValues[ind]; }

            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown,
                    BT_Value,
                    BT_ValueArray,
                    BT_ObjectAS,
                    BT_ObjectCpp
                };

                BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
                SInt32 GetValueInd() const { return ValueInd; }

                void ForEachChild_GC(RefCountCollector<328>* prcc, const Object& obj, GcOp op) const;

                unsigned Attrs : 10;
                int BindType : 5;
                int ValueInd : 17;
            };

            // src: PC_PDB_2019 0x14209d7a0
            void SlotInfo::ForEachChild_GC(RefCountCollector<328>* prcc, const Object& obj, GcOp op) const
            {
                switch (GetBindingType())
                {
                case BT_ObjectCpp:
                    {
                        const RefCountBaseGC<328>** pchild = (const RefCountBaseGC<328>**)((const char*)&obj + GetValueInd());
                        if (*pchild)
                            (*op)(prcc, pchild);
                    }
                    break;
                case BT_ObjectAS:
                    {
                        UPInt* pslot = (UPInt*)((const char*)&obj + GetValueInd());
                        if (*pslot)
                        {
                            const int tags = (int)*pslot & 6;
                            const RefCountBaseGC<328>* pchild = (const RefCountBaseGC<328>*)(*pslot & ~(UPInt)6);
                            (*op)(prcc, &pchild);
                            *pslot = (UPInt)pchild | tags;
                        }
                    }
                    break;
                case BT_ValueArray:
                    AS3::ForEachChild_GC(prcc, *(const Value*)((const char*)&obj + GetValueInd()), op);
                    break;
                case BT_Value:
                    AS3::ForEachChild_GC(prcc, obj.GetFixedValue((UInt32)GetValueInd()), op);
                    break;
                default:
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_14209d7a0

// @f4 0x14209d870
namespace f4m_14209d870 {
typedef void (*Callback2V)(uint64_t, uint64_t);

void FUN_14209d870(int64_t argument1,uint64_t argument2,Callback2V argument3)
{
  if (*(int64_t *)(argument1 + 0x18) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x18));
  }
  if (*(int64_t *)(argument1 + 8) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 8));
  }
  if (*(int64_t *)(argument1 + 0x10) != 0) {
    (*argument3)((uint64_t)(argument2), (uint64_t)(argument1 + 0x10));
  }
  return;
}
}   // namespace f4m_14209d870

// @f4 0x14209d8d0
namespace f4m_14209d8d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class RefCountBaseGC328;
typedef const RefCountBaseGC328 RefObj;
class RefCountCollector328;

typedef void (*GCOp)(RefCountCollector328*, RefObj**);

struct SlotValue
{
    void ForEachChild_GC(RefCountCollector328* prcc, GCOp op) const
    {
        if (pObject)
            op(prcc, (RefObj**)&pObject);
    }
    RefCountBaseGC328* pObject;
};

struct SlotInfo
{
    void ForEachChild_GC(RefCountCollector328* prcc, GCOp op) const
    {
        value.ForEachChild_GC(prcc, op);
        name.ForEachChild_GC(prcc, op);
        type.ForEachChild_GC(prcc, op);
    }
    char pad00[0x18];
    SlotValue name;     // 0x18
    SlotValue type;     // 0x20
    SlotValue value;    // 0x28
    char pad30[8];
};

class Slots
{
public:
    void ForEachChild_GC(RefCountCollector328* prcc, GCOp op) const;

    uint64_t FirstOwnSlotNum;       // 0x00
    const Slots* Parent;            // 0x08
    SlotInfo* VArrayData;           // 0x10
    uint64_t VArraySize;            // 0x18
};

// src: PC_PDB_2019 0x14209d8d0
void Slots::ForEachChild_GC(RefCountCollector328* prcc, GCOp op) const
{
    uint64_t n = VArraySize;
    for (uint64_t i = 0; i < n; ++i)
        VArrayData[i].ForEachChild_GC(prcc, op);
}

}}}
}   // namespace f4m_14209d8d0

// @f4 0x14209d960
namespace f4m_14209d960 {
// src: PC_PDB_2019 0x14209d960 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, members Data, Size and Policy; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        class ASString;
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class Traits;

            // src: PDB 1.10.155 (class templates, the collector and the base with the operation type)
            template <int Id>
            class RefCountCollector;

            template <int Id>
            class RefCountBaseGC
            {
            public:
                typedef void (*GcOp)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**);
            };
            class Value;
            class VM;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructors, operator<, operator++, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}
                explicit AbsoluteIndex(class SlotIndex ind, const Traits& t);
                explicit AbsoluteIndex(class GlobalSlotIndex ind);

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(const AbsoluteIndex& other) { return Index < other.Index; }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                AbsoluteIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, Get, operator=, operator++)
            class SlotIndex
            {
            public:
                explicit SlotIndex(unsigned long ind) : Index(ind) {}
                SlotIndex& operator=(const SlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
                GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                GlobalSlotIndex& operator++()
                {
                    ++Index;
                    return *this;
                }
                unsigned long Get() const { return Index; }

            protected:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, IsDontEnum, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                bool IsDontEnum() const { return DontEnum != 0; }
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;
                void ForEachChild_GC(RefCountCollector<328>* prcc, const Object& owner, RefCountBaseGC<328>::GcOp op) const;

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // GetSlotInfoNum, FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const;

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class template, base members RefCount; the gap holds the state word)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, members FirstOwnSlotInd and the rest as gaps)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                AbsoluteIndex GetFirstOwnSlotIndex() const { return FirstOwnSlotInd; }

                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                void ForEachChild_GC(RefCountCollector<328>* prcc, const Object& owner, RefCountBaseGC<328>::GcOp op) const;

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const;


                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const;


                GlobalSlotIndex GetNextPropertyIndex(GlobalSlotIndex ind);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x68];
            };

            inline AbsoluteIndex::AbsoluteIndex(SlotIndex ind, const Traits& t)
                : Index(static_cast<__int64>(ind.Get()) - 1 + t.GetFirstOwnSlotIndex().Get())
            {
            }

            inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
                : Index(static_cast<__int64>(ind.Get()) - 1)
            {
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetSlotValueUnsafe); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                CheckResult GetSlotValueUnsafe(SlotIndex ind, Value& value);


                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PC_PDB_2019 0x14209d960 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            void Traits::ForEachChild_GC(RefCountCollector<328>* prcc, const Object& obj, RefCountBaseGC<328>::GcOp op) const
            {
                AbsoluteIndex slotCount(GetSlotInfoNum());

                for (AbsoluteIndex slot(0); slot < slotCount; ++slot)
                    GetSlotInfo(slot).ForEachChild_GC(prcc, obj, op);
            }

        }
    }
}
}   // namespace f4m_14209d960

// @f4 0x14209da80
namespace f4m_14209da80 {
void FUN_14209da00(void* object);

struct FunctionContext_14209da80 {
    char unk00[0xc8];        
    void* unkC8;             
};

void FUN_14209da80(FunctionContext_14209da80* object, void* callbackArg, void (*callback)(void*, void**))
{
    FUN_14209da00(object);
    void** slot = &object->unkC8;
    if (*slot != 0) {
        callback(callbackArg, slot);
    }
}
}   // namespace f4m_14209da80

// @f4 0x14209dac0
namespace f4m_14209dac0 {
void FUN_14209da00(void* object);

struct FunctionContext_14209dac0 {
    char unk00[0xc8];        
    void* unkC8;             
};

void FUN_14209dac0(FunctionContext_14209dac0* object, void* callbackArg, void (*callback)(void*, void**))
{
    FUN_14209da00(object);
    void** slot = &object->unkC8;
    if (*slot != 0) {
        callback(callbackArg, slot);
    }
}
}   // namespace f4m_14209dac0

// @f4 0x14209db00
namespace f4m_14209db00 {
// src: PC_PDB_2019 0x14209db00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, layouts, virtual slots, base classes,
// template arguments)
namespace Scaleform
{
    template <class Element> class FixedSizeHash;
    template <class Element, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members, IsEmpty): an entry that keeps its hash; -2 marks it unused
    template <class Element, class HashFunction>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Element Value;
    };

    // src: PDB 1.10.155 (members, IsEmpty): the same for a key and its value
    template <class KeyedNode, class HashFunction>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        KeyedNode Value;
    };

    // src: PDB 1.10.155 (members, NodeHashF, NodeAltHashF)
    template <class KeyType, class MappedType, class HashFunction>
    struct HashNode
    {
        struct NodeHashF;
        struct NodeAltHashF;

        KeyType First;
        MappedType Second;
    };

    // src: PDB 1.10.155 (member, TableType with its members, ConstIterator and Iterator with their members, Begin,
    // E): an open hash table; the entries follow the table header in memory
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSetBase
    {
    public:
        typedef HashSetBase SelfType;

        // a position in the table; past its end once the index passes the last bucket
        struct ConstIterator
        {
        public:
            ConstIterator(const SelfType* owner, __int64 position) : pHash(owner), Index(position) {}

            const Element& operator*() const { return pHash->E(Index).Value; }
            const Element* operator->() const { return &pHash->E(Index).Value; }

            // on to the next entry in use
            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return (pHash == 0) || (pHash->pTable == 0) || (Index > (__int64)pHash->pTable->SizeMask);
            }

        protected:
            const SelfType* pHash;
            __int64 Index;
        };

        struct Iterator : public ConstIterator
        {
            Iterator(const SelfType* owner, __int64 position) : ConstIterator(owner, position) {}
        };

        // the first entry in use
        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }

            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
            {
                first++;
            }
            return Iterator(this, first);
        }

        ConstIterator Begin() const { return const_cast<SelfType*>(this)->Begin(); }

    private:
        EntryType& E(unsigned __int64 position) { return *(((EntryType*)(pTable + 1)) + position); }
        const EntryType& E(unsigned __int64 position) const { return *(((const EntryType*)(pTable + 1)) + position); }

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, class HashFunction, class AltHashFunction, class Store, class EntryType>
    class HashSet : public HashSetBase<Element, HashFunction, AltHashFunction, Store, EntryType>
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Element, class HashFunction = FixedSizeHash<Element>, class AltHashFunction = HashFunction, int Id = 2,
              class EntryType = HashsetCachedEntry<Element, HashFunction> >
    class HashSetLH : public HashSet<Element, HashFunction, AltHashFunction, AllocatorLH<Element, Id>, EntryType>
    {
    };

    // src: PDB 1.10.155 (member, Begin)
    template <class KeyType, class MappedType, class HashFunction, class Store, class KeyedNode, class EntryType,
              class ContainerType = HashSet<KeyedNode, typename KeyedNode::NodeHashF, typename KeyedNode::NodeAltHashF,
                                            Store, EntryType> >
    class Hash
    {
    public:
        typedef typename ContainerType::ConstIterator ConstIterator;

        ConstIterator Begin() const { return mHash.Begin(); }

    private:
        ContainerType mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class KeyType, class MappedType, class HashFunction = FixedSizeHash<KeyType>, int Id = 2,
              class KeyedNode = HashNode<KeyType, MappedType, HashFunction>,
              class EntryType = HashsetCachedNodeEntry<KeyedNode, typename KeyedNode::NodeHashF> >
    class HashLH : public Hash<KeyType, MappedType, HashFunction, AllocatorLH<KeyType, Id>, KeyedNode, EntryType>
    {
    };

    struct ArrayDefaultPolicy;

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Element, int Id, class Growth>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const Element& operator[](unsigned __int64 slot) const { return Data[slot]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        uint8_t unknown010[0x8];
    };

    namespace GFx
    {
        namespace AS3
        {
            template <int Id> class RefCountCollector;
            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slot 0 with its name and the visitor type, slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** child);

                virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const = 0;
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, the conversion to a pointer, GetRawPtr)
            template <class T>
            class SPtr
            {
            public:
                operator T*() const { return pObject; }
                T** GetRawPtr() const { return const_cast<T**>(&pObject); }

            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (function name and parameters): visits the object a counted pointer holds, if any
            template <class Element, int Id>
            inline void ForEachChild_GC(RefCountCollector<Id>* prcc, const SPtr<Element>& pointer,
                                        typename RefCountBaseGC<Id>::GcOp op)
            {
                if (pointer)
                {
                    (*op)(prcc, const_cast<const RefCountBaseGC<Id>**>(
                                    reinterpret_cast<RefCountBaseGC<Id>**>(pointer.GetRawPtr())));
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    class GlobalObjectScript;
                }
            }

            namespace InstanceTraits
            {
                class Function;
            }

            // src: PDB 1.10.155 (base, ForEachChild_GC; size)
            class VMFile : public GASRefCountBase
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;

            private:
                uint8_t unknown028[0x70];
            };

            // src: PDB 1.10.155 (base, members, ForEachChild_GC)
            class VMAbcFile : public VMFile
            {
            private:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;

                uint8_t unknown098[0x8];
                HashSetLH<SPtr<GASRefCountBase> > AbsObjects;
                HashSetLH<SPtr<Instances::fl::GlobalObjectScript> > GlobalObjects;
                ArrayLH<SPtr<VMAbcFile>, 340, ArrayDefaultPolicy> Children;
                HashLH<unsigned long, SPtr<InstanceTraits::Function>, FixedSizeHash<unsigned long>, 340>
                    FunctionTraitsCache;
            };

            // The collector's walk over what this file holds: after the file's own references, every object of its
            // object table, its global objects, its child files and its cached function traits.
            void VMAbcFile::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const
            {
                VMFile::ForEachChild_GC(prcc, op);

                unsigned __int64 child = 0;
                unsigned __int64 childCount = 0;

                {
                    HashSetLH<SPtr<GASRefCountBase> >::ConstIterator it = AbsObjects.Begin();
                    for (; !it.IsEnd(); ++it)
                    {
                        AS3::ForEachChild_GC<GASRefCountBase, 328>(prcc, *it, op);
                    }
                }

                {
                    HashSetLH<SPtr<Instances::fl::GlobalObjectScript> >::ConstIterator it = GlobalObjects.Begin();
                    for (; !it.IsEnd(); ++it)
                    {
                        AS3::ForEachChild_GC<Instances::fl::GlobalObjectScript, 328>(prcc, *it, op);
                    }
                }

                {
                    childCount = Children.GetSize();
                    for (child = 0; child < childCount; ++child)
                    {
                        AS3::ForEachChild_GC<VMAbcFile, 328>(prcc, Children[child], op);
                    }
                }

                {
                    HashLH<unsigned long, SPtr<InstanceTraits::Function>, FixedSizeHash<unsigned long>,
                           340>::ConstIterator it = FunctionTraitsCache.Begin();
                    for (; !it.IsEnd(); ++it)
                    {
                        AS3::ForEachChild_GC<InstanceTraits::Function, 328>(prcc, it->Second, op);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14209db00

// @f4 0x14209ddb0
namespace f4m_14209ddb0 {
struct Handler_14209ddb0 {
    virtual void unk00(void* arg1, void* arg2);
};

struct HandlerList_14209ddb0 {
    uint8_t unk00[0x40];
    Handler_14209ddb0** handlers;
    uint64_t count;
};

void FUN_14209ddb0(HandlerList_14209ddb0* list, void* arg1, void* arg2)
{
    for (uint64_t i = 0; i < list->count; ++i) {
        list->handlers[i]->unk00(arg1, arg2);
    }
}
}   // namespace f4m_14209ddb0

// @f4 0x14209de20
namespace f4m_14209de20 {
// src: PC_PDB_2019 0x14209de20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Policy;
    };

    // src: PDB 1.10.155 (the cached-hash table: EntryCount, SizeMask, then entries of NextInChain, HashValue, Value;
    // ConstIterator, Begin, IsEnd, operator++, operator->)
    template <class Key, class Val>
    class HashLH
    {
    public:
        struct NodeType
        {
            Key First;
            Val Second;
        };

        struct EntryType
        {
            bool IsEmpty() const { return NextInChain == -2; }

            __int64 NextInChain;
            unsigned __int64 HashValue;
            NodeType Value;
        };

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
            EntryType Entries[1];
        };

        class ConstIterator
        {
        public:
            ConstIterator(const HashLH* hash, __int64 index) : pHash(hash), Index(index) {}

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 ||
                       Index > static_cast<__int64>(pHash->pTable->SizeMask);
            }

            void operator++()
            {
                if (Index <= static_cast<__int64>(pHash->pTable->SizeMask))
                {
                    Index++;
                    while (static_cast<unsigned __int64>(Index) <= pHash->pTable->SizeMask &&
                           pHash->pTable->Entries[Index].IsEmpty())
                        Index++;
                }
            }

            const NodeType* operator->() const { return &pHash->pTable->Entries[Index].Value; }

            const HashLH* pHash;
            __int64 Index;
        };

        // a writable iterator; the read-only Begin is taken from it
        class Iterator : public ConstIterator
        {
        public:
            Iterator(const HashLH* hash, __int64 index) : ConstIterator(hash, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
                return Iterator(0, 0);

            unsigned __int64 index = 0;
            while (index <= pTable->SizeMask && pTable->Entries[index].IsEmpty())
                index++;
            return Iterator(this, index);
        }

        ConstIterator Begin() const { return const_cast<HashLH*>(this)->Begin(); }

        TableType* pTable;
    };

    namespace GFx
    {
        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (GcOp, virtual slots 0-1, layout as a gap)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                typedef void (*GcOp)(RefCountCollector<Id>* prcc, const RefCountBaseGC<Id>** child);

                virtual void ForEachChild_GC(RefCountCollector<Id>* prcc, GcOp op) const;
                virtual ~RefCountBaseGC();

                uint8_t unknown008[0x20];
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, GetRawPtr, operator bool)
            template <class T>
            class SPtr
            {
            public:
                operator bool() const { return pObject != 0; }
                T** GetRawPtr() const { return const_cast<T**>(&pObject); }

                T* pObject;
            };

            // a set child is reported to the collector's operation
            template <class T, int Id>
            void ForEachChild_GC(RefCountCollector<Id>* prcc, const SPtr<T>& child,
                                 typename RefCountBaseGC<Id>::GcOp op)
            {
                if (child)
                    (*op)(prcc, const_cast<const RefCountBaseGC<Id>**>(
                                    reinterpret_cast<RefCountBaseGC<Id>**>(child.GetRawPtr())));
            }

            class VM;
            class VMAppDomain;
            class NamespaceSet;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Abc
            {
                // src: PDB 1.10.155 (size)
                struct MbiInd
                {
                    unsigned __int64 Ind;
                };
            }

            // src: PDB 1.10.155 (ForEachChild_GC; the multiname table as a gap)
            template <class Val, int Id>
            class AbcMultinameHash
            {
            public:
                void ForEachChild_GC(RefCountCollector<328>* prcc, RefCountBaseGC<328>::GcOp op) const;

                uint8_t unknown000[0x8];
            };

            // src: PDB 1.10.155 (members, virtual slot 0)
            class VMFile : public GASRefCountBase
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc, RefCountBaseGC<328>::GcOp op) const;

                VM& VMRef;
                SPtr<VMAppDomain> AppDomain;
                AbcMultinameHash<SPtr<Instances::fl::Namespace>, 340> IntNamespaces;
                ArrayLH<SPtr<NamespaceSet> > IntNamespaceSets;
                uint8_t unknown058[0x18];
                HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits> > ActivationTraitsCache;
                ArrayLH<SPtr<ClassTraits::Traits> > LoadedClasses;
                uint8_t unknown090[0x8];
            };

            // every held namespace, namespace set, cached activation traits, loaded class and the domain is
            // reported to the collector's operation
            void VMFile::ForEachChild_GC(RefCountCollector<328>* prcc, RefCountBaseGC<328>::GcOp op) const
            {
                IntNamespaces.ForEachChild_GC(prcc, op);

                {
                    unsigned __int64 count = IntNamespaceSets.GetSize();
                    for (unsigned __int64 i = 0; i < count; ++i)
                        AS3::ForEachChild_GC<NamespaceSet, 328>(prcc, IntNamespaceSets[i], op);
                }

                {
                    HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits> >::ConstIterator it =
                        ActivationTraitsCache.Begin();
                    for (; !it.IsEnd(); ++it)
                        AS3::ForEachChild_GC<InstanceTraits::Traits, 328>(prcc, it->Second, op);
                }

                {
                    unsigned __int64 count = LoadedClasses.GetSize();
                    for (unsigned __int64 i = 0; i < count; ++i)
                        AS3::ForEachChild_GC<ClassTraits::Traits, 328>(prcc, LoadedClasses[i], op);
                }

                AS3::ForEachChild_GC<VMAppDomain, 328>(prcc, AppDomain, op);
            }
        }
    }
}
}   // namespace f4m_14209de20

// @f4 0x14209df90
namespace f4m_14209df90 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            };

            typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** pchild);

            // stand-in: only the kind, the weak flag and the two object slots are reached here
            class Value
            {
            public:
                enum KindType
                {
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
                bool IsGarbageCollectable() const { return GetKind() > kString && !IsWeakRef(); }
                const RefCountBaseGC<328>** GetObjectRef() const
                {
                    const KindType k = GetKind();
                    return (k >= kNamespace && k <= kThunkFunction) ? (const RefCountBaseGC<328>**)&VObj1 : 0;
                }

                unsigned Flags;
                void* Bonus;
                const RefCountBaseGC<328>* VObj1;
                const RefCountBaseGC<328>* VObj2;
            };

            inline void ForEachValueChild_GC(RefCountCollector<328>* prcc, const Value& v, GcOp op)
            {
                if (v.IsGarbageCollectable())
                {
                    switch (v.GetKind())
                    {
                    case Value::kNamespace:
                    case Value::kObject:
                    case Value::kClass:
                    case Value::kFunction:
                    case Value::kThunkFunction:
                        if (v.VObj1)
                            (*op)(prcc, v.GetObjectRef());
                        break;
                    case Value::kThunkClosure:
                    case Value::kVTableIndClosure:
                        if (v.VObj2)
                            (*op)(prcc, (const RefCountBaseGC<328>**)&v.VObj2);
                        break;
                    default:
                        break;
                    }
                }
            }

            class VTable
            {
            public:
                void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;

                void* pTraits;
                Value* VTMethods;
                UPInt VTMethodsSize;
            };

            // src: PC_PDB_2019 0x14209df90
            void VTable::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const
            {
                const UPInt size = VTMethodsSize;
                for (UPInt i = 0; i < size; ++i)
                    ForEachValueChild_GC(prcc, VTMethods[i], op);
            }
        }
    }
}
}   // namespace f4m_14209df90
