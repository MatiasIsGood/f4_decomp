// src/f4staging/f4blk_142190000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421993a0
#pragma push_macro("SF_UNUSED")
namespace f4m_1421993a0 {
// src: PC_PDB_2019 0x1421993a0
// void Scaleform::GFx::AS3::Impl::SparseArray::MoveHashRight(unsigned __int64 first_ind, unsigned __int64 offset)
// (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp): moves every hashed value at an index of first_ind or above up by offset,
// walking from the highest index down.

#define SF_UNUSED(a) ((void)(a))

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, int SID>
struct AllocatorLH {
};

// src: Scaleform SDK (ArrayData)
template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    typedef T ValueType;

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    typedef T ValueType;

    void PushBack(const T& val);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

// src: Scaleform SDK (ArrayBase)
template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    UPInt GetSize() const { return Data.Size; }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    const ValueType& operator[](UPInt index) const { return Data.Data[index]; }

    ArrayData Data;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

// src: Scaleform SDK (ArrayLH)
template <class T, int SID, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > {
};

typedef unsigned char UByte;
typedef __int64 SPInt;

// src: Scaleform SDK (FixedSizeHash: sdbm hash of the key bytes)
template <class C>
class FixedSizeHash {
public:
    static inline UPInt SDF_HashFunction(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const UByte* data = (const UByte*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDF_HashFunction(p, size);
    }
};

// src: Scaleform SDK (HashNode)
template <class C, class U, class HashF>
struct HashNode {
    bool operator==(const C& key) const { return First == key; }

    struct NodeRef {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}

        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF {
    };

    struct NodeAltHashF {
        UPInt operator()(const C& data) const { return HashF()(data); }
    };

    C First;
    U Second;
};

// src: Scaleform SDK (HashsetCachedNodeEntry)
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    bool IsEmpty() const { return NextInChain == (UPInt)-2; }
    UPInt GetCachedHash(UPInt maskValue) const { SF_UNUSED(maskValue); return HashValue; }

    UPInt NextInChain;
    UPInt HashValue;
    C Value;
};

// src: Scaleform SDK (HashSetBase)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    template <class CRef>
    void Set(void* pmemAddr, const CRef& key);

    template <class K>
    void RemoveAlt(const K& key);

    template <class K>
    C* GetAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

private:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue)
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while (1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;

            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    template <class K>
    SPInt findIndexAlt(const K& key)
    {
        if (!pTable)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    TableType* pTable;
};

// src: Scaleform SDK (HashSetDH)
template <class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> {
public:
    typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> BaseType;

    template <class CRef>
    void Set(const CRef& key) { BaseType::Set(pHeap, key); }

    void* pHeap;
};

// src: Scaleform SDK (HashDH)
template <class C, class U, class HashF, int SID, class HashNode, class HashEntry>
class HashDH {
public:
    void Set(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }

    bool Get(const C& key, U* pvalue)
    {
        HashNode* p = mHash.GetAlt(key);
        if (p)
        {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }

    void Remove(const C& key) { mHash.RemoveAlt(key); }

    HashSetDH<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, SID, HashEntry> mHash;
};

namespace GFx {
namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void FUN_1420c6890(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    void Assign(const Value& other) throw();
    Value& operator=(const Value& other) throw()
    {
        Assign(other);
        return *this;
    }

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned int flags;     // 00
        struct
        {
            unsigned int kind : 5;
            unsigned int unknown : 4;
            unsigned int weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

namespace Impl {

class SparseArray {
public:
    typedef HashNode<UPInt, Value, FixedSizeHash<UPInt> > ValueHashNode;

    void MoveHashRight(UPInt first_ind, UPInt offset);

    UPInt Length;
    UPInt ValueHLowInd;
    UPInt ValueHHighInd;
    const Value DefaultValue;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ValueA;
    HashDH<UPInt, Value, FixedSizeHash<UPInt>, 2, ValueHashNode,
           HashsetCachedNodeEntry<ValueHashNode, ValueHashNode::NodeHashF> > ValueH;
};

void SparseArray::MoveHashRight(UPInt first_ind, UPInt offset)
{
    Value v;
    for (UPInt i = ValueHHighInd + 1; i > first_ind; )
    {
        UPInt ind = --i;
        if (ValueH.Get(ind, &v))
        {
            ValueH.Remove(ind);
            ind += offset;
            ValueH.Set(ind, v);
        }
    }
}

}
}
}
}
}   // namespace f4m_1421993a0
#pragma pop_macro("SF_UNUSED")
