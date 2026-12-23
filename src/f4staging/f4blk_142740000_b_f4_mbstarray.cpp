// src/f4staging/f4blk_142740000_b_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14274b7a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14274b7a0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& aString);
    ~BSFixedString();

    bool operator==(const BSFixedString& aString) const { return pData == aString.pData; }

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, uint64_t auiData, unsigned int auiSeed);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
    static __forceinline void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = aRhs.pPtr;
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(BSTSmartPointer&& aRhs)
    {
        if (pPtr != aRhs.pPtr)
        {
            T* pOld = pPtr;
            pPtr = aRhs.pPtr;
            aRhs.pPtr = pOld;
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray();

    unsigned int Add(const T& aItem);
};

// Scatter table (hash map) templates, as the game's symbol names spell them.
template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <> struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<uint64_t>(akKey.pData), 0);
        return uiCRC;
    }
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& akKey,
               const typename Traits::value_type& akValue, F& afPrevious);

    const entry_type* GetAt(const entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& akKey) const
    {
        const entry_type* pFound = 0;
        if (apEntries)
        {
            const entry_type* pEntry = &apEntries[auiHash & (this->uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != this->pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& akKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apEntries, auiHash, akKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const typename Traits::key_type& akKey, typename Traits::value_type& arValue) const
    {
        return BSTScatterTableKernel<Traits>::GetAt(pTable, this->hash_policy_type::operator()(akKey), akKey, arValue);
    }

    bool SetAtImpl(const typename Traits::key_type& akKey, const typename Traits::value_type& akValue)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kPrevious;
        return SetAtImpl(akKey, akValue, kPrevious);
    }

    template <class F>
    bool SetAtImpl(const typename Traits::key_type& akKey, const typename Traits::value_type& akValue, F& kPrevious)
    {
        const unsigned int uiHash = this->hash_policy_type::operator()(akKey);
        while (!BSTScatterTableKernel<Traits>::SetAt(pTable, uiHash, akKey, akValue, kPrevious))
            Rehash();
        return true;
    }

private:
    void Rehash();

public:
    entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, template <class, class> class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef typename Table<K, V>::type table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    bool GetAt(const typename Traits::key_type& akKey, typename Traits::value_type& arValue) const
    {
        return this->GetAtImpl(akKey, arValue);
    }

    bool SetAt(const typename Traits::key_type& akKey, const typename Traits::value_type& akValue)
    {
        return this->SetAtImpl(akKey, akValue);
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table> >
{
};

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    long uiRefCount;
};

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long uiRefCount;
        BSFixedString sName;                                // name guessed
        BSTSmartPointer<ObjectTypeInfo> spParentTypeInfo;   // name guessed
    };

    namespace Internal
    {
        namespace
        {
            class ScriptNode : public BSIntrusiveRefCounted
            {
            public:
                ScriptNode(const BSFixedString& asName) : sName(asName) {}
                ~ScriptNode();

                static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
                static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

                BSFixedString sName;                                                                // name guessed
                BSTArray<BSTSmartPointer<ScriptNode>, BSTArrayHeapAllocator> kChildren;           // name guessed
            };

            class BuildChildReferenceFunctor
            {
            private:
                void AddToParentNode(const BSTSmartPointer<ScriptNode>& apNode,
                                     const BSTSmartPointer<ObjectTypeInfo>& apObjType);

                BSTHashMap<BSFixedString, BSTSmartPointer<ScriptNode>, BSTDefaultScatterTable>& rkNodeMap;   // name guessed
            };

            // src: PC_PDB_2019 0x14274b7a0
            void BuildChildReferenceFunctor::AddToParentNode(const BSTSmartPointer<ScriptNode>& apNode,
                                                             const BSTSmartPointer<ObjectTypeInfo>& apObjType)
            {
                BSTSmartPointer<ObjectTypeInfo> pparentType;
                pparentType = apObjType->spParentTypeInfo;
                if (pparentType)
                {
                    BSTSmartPointer<ScriptNode> pparentNode;
                    if (!rkNodeMap.GetAt(pparentType->sName, pparentNode) || !pparentNode)
                    {
                        pparentNode = BSTSmartPointer<ScriptNode>(new ScriptNode(pparentType->sName));
                        rkNodeMap.SetAt(pparentType->sName, pparentNode);
                        AddToParentNode(pparentNode, pparentType);
                    }
                    pparentNode->kChildren.Add(apNode);
                }
            }
        }
    }
}
}   // namespace f4m_14274b7a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
