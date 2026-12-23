// src/f4staging/f4blk_141330000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x141336910
namespace f4m_141336910 {
extern __declspec(thread) int DAT_146a8c9c0;

extern unsigned char DAT_14133e3c0[];

void FUN_1400244d0(__int64, int);
void FUN_14133ba10(void*, void*, uint8_t);
void FUN_1412e9f50(void*, uint8_t);

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0((__int64)lock, 0); }
    ~AutoLock() { if (lock) lock->Unlock(); }
};

struct MenuEventHandler {
    uint8_t pad0[0x28];
    BSSpinLock MenuOpenCloseLock;
    uint8_t pad30[0x30];
    BSSpinLock LooksMenuEventLock;
    uint8_t pad68[0x18];
    BSSpinLock TutorialEventLock;
    uint8_t pad88[0x30];

    void FUN_141336910();
};

void MenuEventHandler::FUN_141336910()
{
    ContextGuard guard(0x12);
    AutoLock lock1(&MenuOpenCloseLock);
    FUN_14133ba10((uint8_t*)this + 0x38, DAT_14133e3c0, 0);
    AutoLock lock2(&LooksMenuEventLock);
    FUN_1412e9f50((uint8_t*)this + 0x68, 1);
    AutoLock lock3(&TutorialEventLock);
    FUN_14133ba10((uint8_t*)this + 0x90, DAT_14133e3c0, 0);
}
}   // namespace f4m_141336910

// @f4 0x141336a40
namespace f4m_141336a40 {
// GameScript::MenuEventHandler::SaveGame: saves the menu open/close map and the tutorial map with GameScript::SaveMap
// (0x14133c370; key and value saver lambdas) and the Looks menu listener array (count, then the out-of-line listener
// lambda 0x1413389f0 per element), each under its own lock in the script memory context. No exception frame in the
// game: builds without /EHsc. BSStorage::SaveData takes its value by value; closures are named locals declared
// value saver, bResult, listener saver, key saver (the order fixes the entry store order).

enum MEM_CONTEXT { kScriptContext = 0x12 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
    MEM_CONTEXT previous;
public:
    AutoMemContext(MEM_CONTEXT value) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = value;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer();
    T* pObject;
};

template<class T> class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : pItem(p) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pItem != rhs.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T* pItem;
};

template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    bool empty() const { return size == 0; }
    iterator begin() const { return iterator(empty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() const { return iterator(empty() ? 0 : static_cast<T*>(this->data) + size); }
};

namespace BSContainer {
template <class Container, class Functor>
ForEachResult ForEach(Container& arContainer, Functor& arFunctor) {
    ForEachResult eResult = kContinue;
    for (typename Container::iterator it = arContainer.begin(), itEnd = arContainer.end(); it != itEnd; ++it) {
        eResult = arFunctor(*it);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
    char* pBuffer;
    unsigned __int64 uiSize;
    char* pCurrent;
};
}

// src: PC_PDB_2019 (class BSStorage, 0x20: BSIntrusiveRefCounted base at +8, upStreamBuffer +0x10, UseStreamBuffer +0x18)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes) = 0;

    template <class T>
    BSStorageDefs::ErrorCode SaveData(T aData) {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && pStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = pStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const char*>(&aData));
        }
        return eResult;
    }

    volatile unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
};

// BSTHashMap<K, V, BSTDefaultScatterTable>: 8-byte head, then the scatter table (capacity +0x0c, free +0x10,
// entries +0x28; entry = key, value, pNext)
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };
    static bool IsEndOrValid(const Entry* p, const Entry* e) { return p >= e || p->pNext != 0; }
    unsigned int size() const { return uiCapacity - uiFree; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const {
        const Entry* pCurrent = 0;
        const Entry* pEnd = 0;
        if (pEntries) {
            pCurrent = pEntries;
            pEnd = pEntries + uiCapacity;
            while (!IsEndOrValid(pCurrent, pEnd))
                ++pCurrent;
        }
        const Entry* pStop = pEntries ? pEntries + uiCapacity : 0;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (pCurrent != pStop && eResult == BSContainer::kContinue) {
            eResult = arFunctor(pCurrent->key, pCurrent->value);
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
        }
        return eResult;
    }

    unsigned __int64 uiHead;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    unsigned __int64 uiAllocPad;
    Entry* pEntries;
};

class BSFixedString { public: void* pData; };

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
class IVirtualMachine;
class Object {
public:
    void IncRef();
    void DecRef();
};
}

namespace GameScript {
namespace Internal {
class EventRegistrationObjectList;
}

class MenuEventHandler {
public:
    typedef BSTHashMap<BSFixedString, BSTSmartPointer<Internal::EventRegistrationObjectList> > RegistrationMap;
    bool SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const;
private:
    uint64_t pad00[4];
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock MenuOpenCloseLock;
    RegistrationMap MenuOpenCloseEvents;
    mutable BSSpinLock LooksMenuEventLock;
    BSTArray<BSTSmartPointer<BSScript::Object> > LooksMenuEventListeners;
    mutable BSSpinLock TutorialEventLock;
    RegistrationMap TutorialEventListeners;
};

// SaveMap's key-saver lambda (no captures) and value-saver lambda ([&arStorage])
struct KeySaver_141336a40 {
};
struct ValueSaver_141336a40 {
    BSStorage& rStorage;
};
// GameScript::SaveMap<BSFixedString, Internal::EventRegistrationObjectList, <lambda_8714...>, <lambda_68cc...> > (0x14133c370)
bool FUN_14133c370(const MenuEventHandler::RegistrationMap& arMap, const KeySaver_141336a40& arKeySaver, const ValueSaver_141336a40& arValueSaver, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage);

// the Looks menu listener lambda: [&bResult, &arStorage, &aSaveLoadInterface]; operator() out of line (0x1413389f0)
struct ListenerSaver_141336a40 {
    bool& rbResult;
    BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
    BSContainer::ForEachResult FUN_1413389f0(BSTSmartPointer<BSScript::Object> aspObject) const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object>& aspObject) const {
        return FUN_1413389f0(aspObject);
    }
};
}

// src: PC_PDB_2019 0x141336a40
bool GameScript::MenuEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const {
    AutoMemContext kContext(kScriptContext);
    ValueSaver_141336a40 kValueSaver = { arStorage };
    bool bResult = true;
    ListenerSaver_141336a40 kListenerSaver = { bResult, arStorage, aSaveLoadInterface };
    KeySaver_141336a40 kKeySaver;
    {
        BSAutoLock<BSSpinLock> kLocker(MenuOpenCloseLock);
        bResult = FUN_14133c370(MenuOpenCloseEvents, kKeySaver, kValueSaver, aSaveLoadInterface, aHandleReaderWriter, arStorage);
    }
    {
        BSAutoLock<BSSpinLock> kLocker(LooksMenuEventLock);
        bResult = bResult && arStorage.SaveData(LooksMenuEventListeners.size) == BSStorageDefs::kSuccess;
        if (bResult)
            BSContainer::ForEach(LooksMenuEventListeners, kListenerSaver);
    }
    {
        BSAutoLock<BSSpinLock> kLocker(TutorialEventLock);
        bResult = FUN_14133c370(TutorialEventListeners, kKeySaver, kValueSaver, aSaveLoadInterface, aHandleReaderWriter, arStorage);
    }
    return bResult;
}
}   // namespace f4m_141336a40

// @f4 0x141336ca0
namespace f4m_141336ca0 {
// Loads the three registration lists of a script event owner from a save, each under its own lock; older saves
// keep fewer lists.

class Unknown141336ca0Object;

int FUN_1426ed210(Unknown141336ca0Object* object);
void FUN_1426ebfa0(Unknown141336ca0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Holds a reference to an Unknown141336ca0Object.
class Unknown141336ca0Ref {
public:
    ~Unknown141336ca0Ref()
    {
        Unknown141336ca0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown141336ca0Object* object;
};

// A BSTArray of references.
struct Unknown141336ca0RefArray
{
    Unknown141336ca0RefArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Unknown141336ca0RefArray()
    {
        Clear();
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    void Clear()
    {
        if (allocator.data) {
            DestroyItems();
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void DestroyItems()
    {
        uint32_t count = base.size;
        Unknown141336ca0Ref* items = static_cast<Unknown141336ca0Ref*>(allocator.data);
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~Unknown141336ca0Ref();
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_1412e9f50(Unknown141336ca0RefArray* array, bool release);

class Unknown141336ca0HandleSource;
class Unknown141336ca0Argument;
class Unknown141336ca0Storage;
class Unknown141336ca0Extra;

// The stream the table loaders read the registration keys from.
struct Unknown141336ca0KeyReader
{
    Unknown141336ca0Storage* storage;
};

// A hash table of registrations.
struct Unknown141336ca0Table
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk18;
    uint64_t unk20;
    void* entries;
};

bool FUN_14133bb40(Unknown141336ca0Table* table, Unknown141336ca0KeyReader* reader, Unknown141336ca0HandleSource* handles,
                   Unknown141336ca0Argument* argument, Unknown141336ca0Storage* storage, Unknown141336ca0Extra* extra);
bool FUN_141338b00(Unknown141336ca0HandleSource* handles, Unknown141336ca0Storage* storage, Unknown141336ca0RefArray* array,
                   Unknown141336ca0Extra* extra);

// Holds a spin lock for its lifetime.
struct Unknown141336ca0Locker
{
    Unknown141336ca0Locker(BSSpinLock* target) : lock(target) { lock->Lock(); }
    ~Unknown141336ca0Locker()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// Files the thread's allocations under another memory context while it lives.
struct Unknown141336ca0ContextScope
{
    Unknown141336ca0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown141336ca0ContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class Unknown141336ca0Owner
{
public:
    bool FUN_141336ca0(Unknown141336ca0HandleSource* handles, Unknown141336ca0Argument* argument, Unknown141336ca0Storage* storage,
                       uint16_t version, Unknown141336ca0Extra* extra);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSSpinLock firstLock;
    Unknown141336ca0Table firstTable;
    BSSpinLock listLock;
    Unknown141336ca0RefArray list;
    BSSpinLock secondLock;
    Unknown141336ca0Table secondTable;
};

bool Unknown141336ca0Owner::FUN_141336ca0(Unknown141336ca0HandleSource* handles, Unknown141336ca0Argument* argument, Unknown141336ca0Storage* storage,
                                          uint16_t version, Unknown141336ca0Extra* extra)
{
    Unknown141336ca0ContextScope context(18);
    Unknown141336ca0KeyReader reader = { storage };
    bool success;
    {
        Unknown141336ca0Locker lock(&firstLock);
        success = FUN_14133bb40(&firstTable, &reader, handles, argument, storage, extra);
    }
    Unknown141336ca0Locker lock(&listLock);
    FUN_1412e9f50(&list, true);
    if (version >= 6) {
        success = success && FUN_141338b00(handles, storage, &list, extra);
    }
    if (version >= 8) {
        if (version >= 10) {
            Unknown141336ca0Locker secondTableLock(&secondLock);
            success = FUN_14133bb40(&secondTable, &reader, handles, argument, storage, extra);
        } else {
            Unknown141336ca0RefArray discarded;
            success = success && FUN_141338b00(handles, storage, &discarded, extra);
        }
    }
    return success;
}
}   // namespace f4m_141336ca0
