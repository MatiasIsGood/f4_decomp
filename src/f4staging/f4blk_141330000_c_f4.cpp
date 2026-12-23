// src/f4staging/f4blk_141330000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14133c7c0
namespace f4m_14133c7c0 {
// src: PC_PDB_2019 (BSFixedString: the pooled string entry)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    static const BSFixedString& QEmptyString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

// The engine's shared empty string. Its function-local static is mapped under BSShaderDataEmptyPath, and the kept copy
// of BSFixedString::QEmptyString (0x140158810) uses that same static, so QEmptyString returns it.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}
inline const BSFixedString& BSFixedString::QEmptyString() { return BSShaderDataEmptyPath(); }

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pPtr;
        if (pOld != arRhs.pPtr)
        {
            pPtr = arRhs.pPtr;
            if (pPtr)
                _InterlockedIncrement(&pPtr->uiRefCount);
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks)
struct BSTScatterTableDefaultKVStorage
{
};
struct BSTSetKeyValuePolicy
{
};
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

struct lambda_d8beac9d3c655f78b182d2a53c786ef5;

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    ~BSTScatterTableBase() { KillTable(FUN_1413033a0, true); }

    unsigned int QSize() const { return uiCapacity - uiFree; }
    void FUN_14133a700(lambda_d8beac9d3c655f78b182d2a53c786ef5& arFunctor);     // ConditionalRemoveImpl<lambda> (no map name)

private:
    static void FUN_1413033a0(const Key& akKey, const Value& akValue);     // destroys one entry (no map name)
    template <class F>
    void KillTable(F& afnDestroy, bool abFree);

public:

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
    void* pAllocatorPad;        // 0x18
    Entry* pEntries;            // 0x20
};

namespace BSScript
{
class Object;
}
typedef BSTSmartPointer<BSScript::Object> ObjectPtr;


namespace GameScript
{
namespace Internal
{
// src: PC_PDB_2019 (GameScript::Internal::EventRegistrationObjectList: reference count, then a set of objects)
class EventRegistrationObjectList
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPtr>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> >, 8> > ObjectSet;

    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void RemoveAllRegistrations(const ObjectPtr& arObject);
    bool IsEmpty() const { return kObjects.QSize() == 0; }

    long uiRefCount;        // 0x00
    char cPad04[0xc];
    ObjectSet kObjects;     // 0x10
};
}
}

typedef BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList> ListPtr;

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
};

// The closure of the lambda that strips one object from every menu's list (body out of line, no map name).
struct lambda_d8beac9d3c655f78b182d2a53c786ef5
{
    const ObjectPtr& apObject;
};

// src: PC_PDB_2019 (BSTHashMapBase<Traits>: 8 bytes, then the scatter table)
template <class Traits>
class BSTHashMapBase
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
    typedef typename Table::Entry Entry;

    bool GetAt(const Key& akKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        Entry* pFound = 0;
        if (kTable.pEntries)
        {
            Entry* pEntry = &kTable.pEntries[uiHash & (kTable.uiCapacity - 1)];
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
                } while (pEntry && pEntry != kTable.pSentinel);
            }
        }
        const bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }
    bool Remove(const Key& akKey);
    // Removes the entries the functor marks.
    template <class F>
    void ConditionalRemove(F& aFunctor) { kTable.FUN_14133a700(aFunctor); }

    void* pPad00;
    Table kTable;   // 0x08
};

// src: PC_PDB_2019 (BSTHashMap<K, V, Table>)
template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
// src: PC_PDB_2019 0x14133c7c0
template <class List>
void UnregisterForAllEvents(const ObjectPtr& apObject, const BSFixedString& arMenuName, BSTHashMap<BSFixedString, BSTSmartPointer<List>, BSTDefaultScatterTable>& arMap)
{
    if (arMenuName != BSFixedString::QEmptyString())
    {
        BSTSmartPointer<List> spList;
        if (arMap.GetAt(arMenuName, spList))
        {
            bool bremove = !spList;
            if (!bremove)
            {
                spList->RemoveAllRegistrations(apObject);
                bremove = spList->IsEmpty();
            }
            if (bremove)
                arMap.Remove(arMenuName);
        }
    }
    else
    {
        lambda_d8beac9d3c655f78b182d2a53c786ef5 kFunctor = { apObject };
        arMap.ConditionalRemove(kFunctor);
    }
}

template void UnregisterForAllEvents<Internal::EventRegistrationObjectList>(const ObjectPtr&, const BSFixedString&,
    BSTHashMap<BSFixedString, ListPtr, BSTDefaultScatterTable>&);
}
}   // namespace f4m_14133c7c0
