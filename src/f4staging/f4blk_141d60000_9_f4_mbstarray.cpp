// src/f4staging/f4blk_141d60000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x141d69fc0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141d69fc0 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the inner one of BSConnectPoint::SkinAttach::KillOldBones (inside the lambda it passes to its kill map).
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's members,
// layouts, virtual slots)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (member, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member, the constructor from an object, the destructor, the conversion, the comparison, Acquire,
// Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(Acquire(apObject)) {}
    ~NiPointer() { Release(m_pObject); }

    operator T*() const { return m_pObject; }
    bool operator==(const NiPointer& ptr) const { return m_pObject == ptr.m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (base); its virtual slots by their offset
class NiObject : public NiRefObject
{
public:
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
};

// src: PDB 1.10.155 (base; the size, 0x28)
class NiObjectNET : public NiObject
{
private:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (base; the size, 0x120); its virtual slots by their offset
class NiAVObject : public NiObjectNET
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();

private:
    uint8_t unknown028[0xF8];
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (members, the virtual destructor, GetSize, GetAt and its parameter)
template <class T, class Interface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (base, member, AttachChild in slot 58 and its parameters, the member template ForEachChild and its
// parameter); a private stand-in until include/ has it
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);

    template <class ChildFunctor>
    BSContainer::ForEachResult ForEachChild(const ChildFunctor& aFunctor) const;

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class ScrapHeap;

// src: PDB 1.10.155 (members, QAllocSize and QBuffer); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, Add and its parameter); Add with the
// body of the game's own copy of this instance (0x1404294d0)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
        if (index != 0xFFFFFFFF)
            new (static_cast<T*>(this->QBuffer()) + index) T(aValue);
        return index;
    }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (members)
class BSFlattenedBoneRef
{
public:
    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: PDB 1.10.155 (the hash policy instance, Hash and its parameter): an object pointer's hash is the CRC of the
// smart pointer's eight bytes read as one integer, through the key's address, as the game's own copy of this policy
// reads it (0x140175130)
template <class KeyType>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<NiPointer<NiAVObject> >
{
    unsigned int Hash(const NiPointer<NiAVObject>& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

// src: PDB 1.10.155 (the scatter table's types, bases, members, methods and their parameters, layouts); a private
// stand-in until include/ has it
template <class KeyType, class StoredType>
struct BSTScatterTableDefaultKVStorage
{
    const KeyType& QKey() const { return Key; }

    KeyType Key;
    StoredType Value;
};

template <class KeyType, class StoredType>
struct BSTScatterTableEntry : protected BSTScatterTableDefaultKVStorage<KeyType, StoredType>
{
    const KeyType& QKey() const { return BSTScatterTableDefaultKVStorage<KeyType, StoredType>::QKey(); }

    BSTScatterTableEntry* pNext;
};

template <class KeyType, class StoredType>
struct BSTScatterTableTraits
{
};

template <class KeyType, class StoredType>
class BSTScatterTableKernel : public BSTScatterTableTraits<KeyType, StoredType>,
                              public BSTScatterTableDefaultHashPolicy<KeyType>
{
public:
    typedef BSTScatterTableEntry<KeyType, StoredType> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const Entry* presult = 0;
        if (apTable)
        {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext)
            {
                do
                {
                    if (pentry->QKey() == aKey)
                    {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    bool QContainsKey(const Entry* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        return GetAt(apTable, auiHashValue, aKey) != 0;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class T, unsigned int ItemCount>
struct StaticAllocator
{
    char Buffer[sizeof(T) * ItemCount];
};

template <class KeyType, class StoredType, class AllocatorType>
class BSTScatterTableBase : protected BSTScatterTableKernel<KeyType, StoredType>, public AllocatorType
{
public:
    bool QContainsKeyImpl(const KeyType& aKey) const { return this->QContainsKey(pTable, this->Hash(aKey), aKey); }

    typename BSTScatterTableKernel<KeyType, StoredType>::Entry* pTable;
};

template <class KeyType, class StoredType, class AllocatorType>
class BSTScatterTable : public BSTScatterTableBase<KeyType, StoredType, AllocatorType>
{
};

template <class KeyType, class StoredType, unsigned int ItemCount>
struct BSTStaticHashMapBase
{
    struct Allocator;
    struct ScatterTableType;
};

// the nested types defined out of their class (the lint refuses the bare name Allocator inside it)
template <class KeyType, class StoredType, unsigned int ItemCount>
struct BSTStaticHashMapBase<KeyType, StoredType, ItemCount>::Allocator
    : StaticAllocator<BSTScatterTableEntry<KeyType, StoredType>, ItemCount>
{
};

template <class KeyType, class StoredType, unsigned int ItemCount>
struct BSTStaticHashMapBase<KeyType, StoredType, ItemCount>::ScatterTableType
    : BSTScatterTable<KeyType, StoredType, Allocator>
{
};

template <class KeyType, class StoredType, class TableType>
struct BSTHashMapTraits
{
};

template <class KeyType, class StoredType, class TableType>
class BSTHashMapBase : public BSTHashMapTraits<KeyType, StoredType, TableType>, private TableType
{
public:
    bool QContainsKey(const KeyType& aKey) const { return this->QContainsKeyImpl(aKey); }
};

template <class KeyType, class StoredType, class TableType>
class BSTHashMap : public BSTHashMapBase<KeyType, StoredType, TableType>
{
};

template <class KeyType, class StoredType, unsigned int ItemCount>
class BSTStaticHashMap
    : public BSTHashMap<KeyType, StoredType, typename BSTStaticHashMapBase<KeyType, StoredType, ItemCount>::ScatterTableType>
{
};

// src: PDB 1.10.155 (member); a private stand-in until include/ has it
namespace BSConnectPoint
{
class SkinAttach
{
public:
    BSTStaticHashMap<NiPointer<NiAVObject>, BSFlattenedBoneRef, 256> KillMap;
};
}

// src: PDB 1.10.155 (the closure's members in its order and kind, its constructor, its call operator with its
// parameter; the closure's name and the first member's name are ours): the inner lambda of KillOldBones' lambda, which
// moves each child that is not itself a bone to kill onto the destination node and records it as a physics bone
struct SurvivingChildMover
{
    SurvivingChildMover(BSConnectPoint::SkinAttach* const& skinAttach, NiNode*& pdestNode,
                        BSScrapArray<NiAVObject*>& physicsBoneA)
        : skinAttach(skinAttach), pdestNode(pdestNode), physicsBoneA(physicsBoneA)
    {
    }

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        if (apChild && !skinAttach->KillMap.QContainsKey(apChild))
        {
            pdestNode->AttachChild(apChild, true);
            physicsBoneA.Add(apChild);
        }
        return BSContainer::Continue;
    }

    BSConnectPoint::SkinAttach* const& skinAttach;
    NiNode*& pdestNode;
    BSScrapArray<NiAVObject*>& physicsBoneA;
};

// The instance is written as its explicit specialization; the body is the template's. Each child of the node is
// passed to the functor while it answers Continue, and its last answer is returned.
template <>
BSContainer::ForEachResult NiNode::ForEachChild<SurvivingChildMover>(const SurvivingChildMover& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (unsigned int i = 0; result == BSContainer::Continue && i < m_kChildren.GetSize(); ++i)
    {
        NiAVObject* child = m_kChildren.GetAt(i);
        if (child)
            result = aFunctor(child);
    }
    return result;
}
}   // namespace f4m_141d69fc0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
