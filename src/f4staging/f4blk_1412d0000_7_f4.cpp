// src/f4staging/f4blk_1412d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1412d7140
namespace f4m_1412d7140 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_1412d7140 {
    explicit MemoryContextScope_1412d7140(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_1412d7140() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class PackageFragments {
    public:
        ~PackageFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> change;     // +0x18
    };

    void SetPackageEndFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreatePackageFragments(uint32_t auiPackageFormID,
                                       BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xd8];
    BSSpinLock dataLock;                                                        // +0xd8
};

// src: PC_PDB_2019 0x1412d7140
// Sets the script fragment run when a package ends: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the package's fragment set is found or made and its end fragment replaced.
void FragmentSystem::SetPackageEndFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d7140 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreatePackageFragments(auiPackageFormID, fragments);
    fragments->end = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d7140

// @f4 0x1412d72b0
namespace f4m_1412d72b0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& a_other);
    ~BSFixedString();
    const char* data;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }
    const BSTSmartPointer& operator=(T* a_ptr);
    T* operator->() const { return ptr; }

    T* ptr;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_1412d72b0 {
    explicit MemoryContextScope_1412d72b0(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_1412d72b0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace GameScript {

class FragmentSystem {
public:
    class Fragment {
    public:
        Fragment(const BSFixedString& a_objectName, const BSFixedString& a_functionName)
            : refCount(0), objectName(a_objectName), functionName(a_functionName) {}
        static void* operator new(size_t a_size) throw() { return MemoryManager::Instance().Allocate(a_size, 0, false); }
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSFixedString objectName;                                               // +0x08
        BSFixedString functionName;                                             // +0x10
    };

    class PackageFragments {
    public:
        ~PackageFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> change;     // +0x18
    };

    void SetPackageChangeFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreatePackageFragments(uint32_t auiPackageFormID,
                                       BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xd8];
    BSSpinLock dataLock;                                                        // +0xd8
};

// src: PC_PDB_2019 0x1412d72b0
// Sets the script fragment run when a package changes: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the package's fragment set is found or made and its change fragment replaced.
void FragmentSystem::SetPackageChangeFragment(uint32_t auiPackageFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d72b0 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<PackageFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreatePackageFragments(auiPackageFormID, fragments);
    fragments->change = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d72b0

// @f4 0x1412d7420
namespace f4m_1412d7420 {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void FUN_142b57d10();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(FUN_142b57d10);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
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
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetPackageBeginFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;
    class SceneFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class PackageFragments : public BSIntrusiveRefCounted
    {
    public:
        ~PackageFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
        BSTSmartPointer<Fragment> spFragment2;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments>, BSTDefaultScatterTable> kPackageFragments;
    mutable BSSpinLock kPackageFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d7420
bool GameScript::FragmentSystem::GetPackageBeginFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> fragments;
    bool found = kPackageFragments.GetAt(auiPackageFormID, fragments) && fragments && fragments->spFragment0;
    arsObjectName = found ? fragments->spFragment0->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment0->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d7420

// @f4 0x1412d7600
namespace f4m_1412d7600 {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void FUN_142b57d10();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(FUN_142b57d10);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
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
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetPackageEndFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;
    class SceneFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class PackageFragments : public BSIntrusiveRefCounted
    {
    public:
        ~PackageFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
        BSTSmartPointer<Fragment> spFragment2;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments>, BSTDefaultScatterTable> kPackageFragments;
    mutable BSSpinLock kPackageFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d7600
bool GameScript::FragmentSystem::GetPackageEndFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> fragments;
    bool found = kPackageFragments.GetAt(auiPackageFormID, fragments) && fragments && fragments->spFragment1;
    arsObjectName = found ? fragments->spFragment1->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment1->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d7600

// @f4 0x1412d77e0
namespace f4m_1412d77e0 {
namespace BSStringPool { struct Entry; }

class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
void FUN_142b57d10();

class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(FUN_142b57d10);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            pPtr = object;
            if (object)
                RefManager::Acquire(object);
            if (previous)
                RefManager::Release(previous);
        }
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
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
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    typedef typename Traits::table_type table_type;

    bool GetAt(const typename table_type::key_type& arKey, typename table_type::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
class FragmentSystem
{
public:
    bool GetPackageChangeFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;
    class BeginEndFragments;
    class SceneFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class PackageFragments : public BSIntrusiveRefCounted
    {
    public:
        ~PackageFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
        BSTSmartPointer<Fragment> spFragment2;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    mutable BSSpinLock kSceneFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<PackageFragments>, BSTDefaultScatterTable> kPackageFragments;
    mutable BSSpinLock kPackageFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d77e0
bool GameScript::FragmentSystem::GetPackageChangeFragment(unsigned int auiPackageFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kPackageFragmentSpinLock);
    BSTSmartPointer<PackageFragments> fragments;
    bool found = kPackageFragments.GetAt(auiPackageFormID, fragments) && fragments && fragments->spFragment2;
    arsObjectName = found ? fragments->spFragment2->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment2->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d77e0

// @f4 0x1412d79c0
namespace f4m_1412d79c0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        BSTSmartPointer temp(object);
        if (pPtr != temp.pPtr) {
            T* previous = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = previous;
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char DAT_14380b258[];

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412da370
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(DAT_14380b258)) { this->entries = 0; }
    ~BSTScatterTableBase() { KillTable(FUN_1412df4e0, true); }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        unsigned int hash = crc;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class PerkFragments;

    void SetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreatePerkFragments(unsigned int auiPerkFormID, BSTSmartPointer<PerkFragments>& aspFragments);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    BSTHashMap<unsigned int, BSTSmartPointer<PerkFragments>, BSTDefaultScatterTable> kPerkFragments;
    BSSpinLock kPerkFragmentSpinLock;
};
}

void FUN_1412df4e0(const unsigned int& key, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>& value);

class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::PerkFragments : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
};

// @f4-second-body 0x1412d8ed0
inline void GameScript::FragmentSystem::GetOrCreatePerkFragments(unsigned int auiPerkFormID, BSTSmartPointer<PerkFragments>& aspFragments)
{
    if (!kPerkFragments.GetAt(auiPerkFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new PerkFragments;
        kPerkFragments.SetAt(auiPerkFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d79c0
void GameScript::FragmentSystem::SetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kPerkFragmentSpinLock);
    BSTSmartPointer<PerkFragments> pfragments;
    GetOrCreatePerkFragments(auiPerkFormID, pfragments);
    pfragments->kFragments.SetAt(auiEntryID, BSTSmartPointer<Fragment>(new Fragment(asObjectName, asFunctionName)));
}
}   // namespace f4m_1412d79c0

// @f4 0x1412d7ec0
namespace f4m_1412d7ec0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            Manager::Acquire(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* object)
    {
        BSTSmartPointer temp(object);
        if (pPtr != temp.pPtr) {
            T* previous = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = previous;
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char DAT_14380b258[];

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1412da370
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(DAT_14380b258)) { this->entries = 0; }
    ~BSTScatterTableBase() { KillTable(FUN_1412df4e0, true); }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        unsigned int hash = crc;
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    template <class F>
    void KillTable(F& destroy, bool release);
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class TerminalFragments;

    void SetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreateTerminalFragments(unsigned int auiTerminalFormID, BSTSmartPointer<TerminalFragments>& aspFragments);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    BSTHashMap<unsigned int, BSTSmartPointer<TerminalFragments>, BSTDefaultScatterTable> kTerminalFragments;
    BSSpinLock kTerminalFragmentSpinLock;
};
}

void FUN_1412df4e0(const unsigned int& key, const BSTSmartPointer<GameScript::FragmentSystem::Fragment>& value);

class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::TerminalFragments : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
};

// @f4-second-body 0x1412d9080
inline void GameScript::FragmentSystem::GetOrCreateTerminalFragments(unsigned int auiTerminalFormID, BSTSmartPointer<TerminalFragments>& aspFragments)
{
    if (!kTerminalFragments.GetAt(auiTerminalFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new TerminalFragments;
        kTerminalFragments.SetAt(auiTerminalFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d7ec0
void GameScript::FragmentSystem::SetTerminalMenuItemFragment(unsigned int auiTerminalFormID, unsigned int auiMenuItemID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kTerminalFragmentSpinLock);
    BSTSmartPointer<TerminalFragments> pfragments;
    GetOrCreateTerminalFragments(auiTerminalFormID, pfragments);
    pfragments->kFragments.SetAt(auiMenuItemID, BSTSmartPointer<Fragment>(new Fragment(asObjectName, asFunctionName)));
}
}   // namespace f4m_1412d7ec0
