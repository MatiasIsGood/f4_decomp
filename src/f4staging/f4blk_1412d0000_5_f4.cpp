// src/f4staging/f4blk_1412d0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1412d5280
namespace f4m_1412d5280 {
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

struct MemoryContextScope_1412d5280 {
    explicit MemoryContextScope_1412d5280(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_1412d5280() { DAT_146a8c9c0 = saved; }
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

    class BeginEndFragments {
    public:
        ~BeginEndFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
    };

    void SetTopicInfoBeginFragment(uint32_t auiTopicInfoFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreateTopicInfoFragments(uint32_t auiTopicInfoFormID,
                                       BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0x68];
    BSSpinLock dataLock;                                                        // +0x68
};

// src: PC_PDB_2019 0x1412d5280
// Sets the script fragment run when a topic info begins: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the topic info's fragment pair is found or made and its begin fragment replaced.
void FragmentSystem::SetTopicInfoBeginFragment(uint32_t auiTopicInfoFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d5280 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreateTopicInfoFragments(auiTopicInfoFormID, fragments);
    fragments->begin = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d5280

// @f4 0x1412d53f0
namespace f4m_1412d53f0 {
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

struct MemoryContextScope_1412d53f0 {
    explicit MemoryContextScope_1412d53f0(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_1412d53f0() { DAT_146a8c9c0 = saved; }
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

    class BeginEndFragments {
    public:
        ~BeginEndFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
    };

    void SetTopicInfoEndFragment(uint32_t auiTopicInfoFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreateTopicInfoFragments(uint32_t auiTopicInfoFormID,
                                       BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0x68];
    BSSpinLock dataLock;                                                        // +0x68
};

// src: PC_PDB_2019 0x1412d53f0
// Sets the script fragment run when a topic info ends: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the topic info's fragment set is found or made and its end fragment replaced.
void FragmentSystem::SetTopicInfoEndFragment(uint32_t auiTopicInfoFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d53f0 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreateTopicInfoFragments(auiTopicInfoFormID, fragments);
    fragments->end = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d53f0

// @f4 0x1412d5560
namespace f4m_1412d5560 {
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
    bool GetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class BeginEndFragments : public BSIntrusiveRefCounted
    {
    public:
        ~BeginEndFragments();

        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        BSTSmartPointer<Fragment> spFragment0;
        BSTSmartPointer<Fragment> spFragment1;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d5560
bool GameScript::FragmentSystem::GetTopicInfoBeginFragment(unsigned int auiTopicInfoFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kTopicInfoFragmentSpinLock);
    BSTSmartPointer<BeginEndFragments> fragments;
    bool found = kTopicInfoFragments.GetAt(auiTopicInfoFormID, fragments) && fragments && fragments->spFragment0;
    arsObjectName = found ? fragments->spFragment0->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spFragment0->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d5560

// @f4 0x1412d5730
namespace f4m_1412d5730 {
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
    bool GetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, BSFixedString& arsObjectName,
                                 BSFixedString& arsFunctionName) const;

    class QuestFragments;

    class Fragment : public BSIntrusiveRefCounted
    {
    public:
        const BSFixedString& QObjectName() const { return sObjectName; }
        const BSFixedString& QFunctionName() const { return sFunctionName; }
        BSFixedString sObjectName;
        BSFixedString sFunctionName;
    };

    class BeginEndFragments : public BSIntrusiveRefCounted
    {
    public:
        ~BeginEndFragments();
        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
        bool HasEnd() const { return spEndFragment.pPtr != 0; }
        const BSFixedString& EndObjectName() const { return spEndFragment->sObjectName; }
        const BSFixedString& EndFunctionName() const { return spEndFragment->sFunctionName; }
        BSTSmartPointer<Fragment> spBeginFragment;
        BSTSmartPointer<Fragment> spEndFragment;
    };

private:
    BSTHashMap<unsigned int, BSTSmartPointer<QuestFragments>, BSTDefaultScatterTable> kQuestFragments;
    BSSpinLock kQuestFragmentSpinLock;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kTopicInfoFragments;
    mutable BSSpinLock kTopicInfoFragmentSpinLock;
};
}

// src: PC_PDB_2019 0x1412d5730
bool GameScript::FragmentSystem::GetTopicInfoEndFragment(unsigned int auiTopicInfoFormID, BSFixedString& arsObjectName,
                                             BSFixedString& arsFunctionName) const
{
    BSAutoLock<BSSpinLock> lock(kTopicInfoFragmentSpinLock);
    BSTSmartPointer<BeginEndFragments> fragments;
    bool found = kTopicInfoFragments.GetAt(auiTopicInfoFormID, fragments) && fragments && fragments->spEndFragment;
    arsObjectName = found ? fragments->spEndFragment->sObjectName : BSFixedString::QEmptyString();
    arsFunctionName = found ? fragments->spEndFragment->sFunctionName : BSFixedString::QEmptyString();
    return found;
}
}   // namespace f4m_1412d5730

// @f4 0x1412d5900
namespace f4m_1412d5900 {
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

struct MemoryContextScope_1412d5900 {
    explicit MemoryContextScope_1412d5900(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_1412d5900() { DAT_146a8c9c0 = saved; }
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

    class SceneFragments {
    public:
        ~SceneFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
    };

    void SetSceneBeginFragment(uint32_t auiSceneFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreateSceneFragments(uint32_t auiSceneFormID,
                                       BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xa0];
    BSSpinLock dataLock;                                                        // +0xa0
};

// src: PC_PDB_2019 0x1412d5900
// Sets the script fragment run when a scene begins: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the scene's fragment set is found or made and its begin fragment replaced.
void FragmentSystem::SetSceneBeginFragment(uint32_t auiSceneFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d5900 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreateSceneFragments(auiSceneFormID, fragments);
    fragments->begin = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d5900

// @f4 0x1412d5a70
namespace f4m_1412d5a70 {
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

struct MemoryContextScope_1412d5a70 {
    explicit MemoryContextScope_1412d5a70(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_1412d5a70() { DAT_146a8c9c0 = saved; }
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

    class SceneFragments {
    public:
        ~SceneFragments();
        static void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

        volatile long refCount;                                                 // +0x00
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> begin;      // +0x08
        BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> end;        // +0x10
    };

    void SetSceneEndFragment(uint32_t auiSceneFormID, const BSFixedString& asObjectName,
                                   const BSFixedString& asFunctionName);

private:
    // Q14: noalias stands in for what the game's compiler saw (the body is in the same file: it fills the pointer and
    // keeps no address of it), so the pointer stays in a register across the later calls, as in the game.
    __declspec(noalias) void GetOrCreateSceneFragments(uint32_t auiSceneFormID,
                                       BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount>& arFragments);

    uint8_t unk00[0xa0];
    BSSpinLock dataLock;                                                        // +0xa0
};

// src: PC_PDB_2019 0x1412d5a70
// Sets the script fragment run when a scene ends: under the system's lock, with the thread's memory context set
// to 0x16 meanwhile, the scene's fragment set is found or made and its end fragment replaced.
void FragmentSystem::SetSceneEndFragment(uint32_t auiSceneFormID, const BSFixedString& asObjectName,
                                               const BSFixedString& asFunctionName)
{
    MemoryContextScope_1412d5a70 context(0x16);
    BSAutoLock<BSSpinLock> guard(dataLock);
    BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount> fragments;
    GetOrCreateSceneFragments(auiSceneFormID, fragments);
    fragments->end = new Fragment(asObjectName, asFunctionName);
}

}  // namespace GameScript
}   // namespace f4m_1412d5a70

// @f4 0x1412d5be0
namespace f4m_1412d5be0 {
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
extern char DAT_14380b260[];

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

    BSTScatterTableBase(void* marker) : BSTScatterTableKernel<Traits>(static_cast<typename Kernel::Entry*>(marker)) { this->entries = 0; }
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

    BSTHashMap(void* marker) : table(marker) {}

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class BeginEndFragments;
    class SceneFragments;

    void SetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments>& aspFragments);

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
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    BSSpinLock kSceneFragmentSpinLock;
};
}


class GameScript::FragmentSystem::Fragment : public BSIntrusiveRefCounted {
public:
    Fragment(const BSFixedString& asObjectName, const BSFixedString& asFunctionName) : sObjectName(asObjectName), sFunctionName(asFunctionName) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSFixedString sObjectName;
    BSFixedString sFunctionName;
};

class GameScript::FragmentSystem::SceneFragments : public BSIntrusiveRefCounted {
public:
    SceneFragments() : kFragments(DAT_14380b258), kPhaseFragments(DAT_14380b260) {}
    ~SceneFragments();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTSmartPointer<Fragment> spBeginFragment;
    BSTSmartPointer<Fragment> spEndFragment;
    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kPhaseFragments;
};

// @f4-second-body 0x1412d8b70
inline void GameScript::FragmentSystem::GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments>& aspFragments)
{
    if (!kSceneFragments.GetAt(auiSceneFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new SceneFragments;
        kSceneFragments.SetAt(auiSceneFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d5be0
void GameScript::FragmentSystem::SetSceneActionFragment(unsigned int auiSceneFormID, unsigned int auiActionID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pfragments;
    GetOrCreateSceneFragments(auiSceneFormID, pfragments);
    pfragments->kFragments.SetAt(auiActionID, BSTSmartPointer<Fragment>(new Fragment(asObjectName, asFunctionName)));
}
}   // namespace f4m_1412d5be0

// @f4 0x1412d5e40
namespace f4m_1412d5e40 {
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
    const BSTSmartPointer& operator=(const BSTSmartPointer& other)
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
    const BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (previous != object) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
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
extern char DAT_14380b260[];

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

// @f4-second-body 0x1412da000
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

    BSTScatterTableBase(void* marker) : BSTScatterTableKernel<Traits>(static_cast<typename Kernel::Entry*>(marker)) { this->entries = 0; }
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

    BSTHashMap(void* marker) : table(marker) {}

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace GameScript {
class FragmentSystem {
public:
    class Fragment;
    class BeginEndFragments;
    class SceneFragments;

    void SetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

private:
    void GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments>& aspFragments);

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
    BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments>, BSTDefaultScatterTable> kSceneFragments;
    BSSpinLock kSceneFragmentSpinLock;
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

class GameScript::FragmentSystem::BeginEndFragments : public BSIntrusiveRefCounted {
public:
    ~BeginEndFragments();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTSmartPointer<Fragment> spBeginFragment;
    BSTSmartPointer<Fragment> spEndFragment;
};

class GameScript::FragmentSystem::SceneFragments : public BSIntrusiveRefCounted {
public:
    SceneFragments() : kFragments(DAT_14380b258), kPhaseFragments(DAT_14380b260) {}
    ~SceneFragments();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BSTSmartPointer<Fragment> spBeginFragment;
    BSTSmartPointer<Fragment> spEndFragment;
    BSTHashMap<unsigned int, BSTSmartPointer<Fragment>, BSTDefaultScatterTable> kFragments;
    BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments>, BSTDefaultScatterTable> kPhaseFragments;
};

// @f4-second-body 0x1412d8b70
inline void GameScript::FragmentSystem::GetOrCreateSceneFragments(unsigned int auiSceneFormID, BSTSmartPointer<SceneFragments>& aspFragments)
{
    if (!kSceneFragments.GetAt(auiSceneFormID, aspFragments) || !aspFragments) {
        AutoMemContext context(0x16);
        aspFragments = new SceneFragments;
        kSceneFragments.SetAt(auiSceneFormID, aspFragments);
    }
}

// src: PC_PDB_2019 0x1412d5e40
void GameScript::FragmentSystem::SetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex, const BSFixedString& asObjectName, const BSFixedString& asFunctionName)
{
    AutoMemContext context(0x16);
    BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);
    BSTSmartPointer<SceneFragments> pfragments;
    GetOrCreateSceneFragments(auiSceneFormID, pfragments);
    BSTSmartPointer<BeginEndFragments> pbeginEndFragments;
    if (!pfragments->kPhaseFragments.GetAt(auiPhaseIndex, pbeginEndFragments) || !pbeginEndFragments) {
        pbeginEndFragments = new BeginEndFragments;
        pfragments->kPhaseFragments.SetAt(auiPhaseIndex, pbeginEndFragments);
    }
    pbeginEndFragments->spBeginFragment = new Fragment(asObjectName, asFunctionName);
}
}   // namespace f4m_1412d5e40
