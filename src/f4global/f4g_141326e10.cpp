#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSTSingletonSDM.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include <new>

extern __declspec(thread) unsigned DAT_146a8c9c0;   // thread memory context

struct MemoryContextScope {
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = current; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const = 0;
    virtual size_t GetPosition() const = 0;
    virtual int Seek(size_t, int) const = 0;
    virtual int Read(size_t, void *) const = 0;
    template <class T> int ReadValue(T &value) const {
        // Stream reads use eight-byte alignment for both counts and object IDs.
        typedef __declspec(align(8)) T StorageValue;
        StorageValue saved;
        int error = Read(sizeof(T), &saved);
        if (!error)
            value = saved;
        return error;
    }
};

namespace BSScript {
class Object {
public:
    unsigned DecRef();
    ~Object();
    static void operator delete(void *object) {
        MemoryManager::Instance().Deallocate(object, false);
    }
};
}

template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        T *object = pPtr;
        if (object && !object->DecRef())
            delete object;
    }
};

namespace BSScript {
typedef BSTSmartPointer<Object> ObjectPtr;

class IVMSaveLoadInterface {
public:
    struct Methods {
        void *preceding[11];
        bool (*ResolveObject)(const IVMSaveLoadInterface *, unsigned long long, ObjectPtr &);
    } *methods;
};

struct ErrorContext {
    const unsigned long long &objectID;
};
}

extern char DAT_142d901a0[];
namespace BSScript {
// The callback captures the object ID by reference and uses the event handler's message table.
class __declspec(novtable) CachedError : public ICachedErrorMessage {
public:
    const ErrorContext &Message;
    BSFixedString sCachedValue;
    static const ErrorContext &Bind(CachedError *error, const ErrorContext &message) {
        *reinterpret_cast<const void **>(error) = DAT_142d901a0;
        return message;
    }
    explicit CachedError(const ErrorContext &message) : Message(Bind(this, message)) {}
    virtual void GetErrorMsg(BSFixedString &) const;
};
}
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);   // BSCRC32::GenerateCRC
extern unsigned DAT_1436d13e4;
extern void FUN_1400ab2d0(void *self);
class GameVM;
struct HolotapeChatterEvent;
struct HolotapePlayEvent;
struct TESContainerChangedEvent;
struct TESEquipEvent;

namespace GameScript {
class HandlePolicy;
namespace Internal {
struct FormIdSet {
    unsigned state, capacity, freeCount, lastFree;
    void *sentinel, *allocator, *entries;
    void Init() {
        capacity = 0;
        freeCount = 0;
        lastFree = 0;
        sentinel = &DAT_1436d13e4;
        entries = 0;
    }
    ~FormIdSet() { FUN_1400ab2d0(this); }
    unsigned size() const { return capacity - freeCount; }
    bool empty() const { return size() == 0; }
};

class InventoryFilter : public BSIntrusiveRefCounted {
public:
    struct FormIdFilters {
        void *context;
        FormIdSet set;
    } Filters;
    InventoryFilter() {
        uiRefCount = 0;
        Filters.set.Init();
    }
    bool Load(const BSStorage &aStorage, unsigned short ausLoadVersion);
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
}
typedef Internal::InventoryFilter Filter;
}

template <>
class BSTSmartPointer<GameScript::Filter, BSTSmartPointerIntrusiveRefCount> {
public:
    GameScript::Filter *pPtr;
    explicit BSTSmartPointer(GameScript::Filter *filter) : pPtr(filter) {
        if (filter)
            _InterlockedIncrement(reinterpret_cast<long *>(&filter->uiRefCount));
    }
    void Release(GameScript::Filter *filter) {
        if (filter && !_InterlockedDecrement(reinterpret_cast<long *>(&filter->uiRefCount)))
            delete filter;
    }
};

namespace GameScript {
typedef BSTSmartPointer<Filter> FilterPtr;

template <class Key, class Value> struct FilterEntry {
    Key key;
    Value value;
    FilterEntry *next;
};

struct FilterTable;
typedef FilterEntry<BSScript::ObjectPtr, FilterPtr> FilterEntryType;
struct NoOpPreviousValueFunctor {};
// The calls share the same kernel. SetAt takes entry storage and addresses of both smart pointers.
extern void FUN_14132ecc0(FilterTable *self, unsigned auiSize);   // BSTScatterTableBase::ReserveImpl
extern void FUN_14132ea90(FilterTable *self);                      // BSTScatterTableBase::Rehash
extern bool FUN_14132c610(FilterTable *self, FilterEntryType *apTable, unsigned auiHashValue, const BSScript::ObjectPtr &aKey, const FilterPtr &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);   // BSTScatterTableKernel::SetAt<NoOpPreviousValueFunctor>

// The scatter table of BSTHashMap<ObjectPtr, FilterPtr>.
struct FilterTable {
    typedef FilterEntryType Entry;
    unsigned traits, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;

    static unsigned Hash(const BSScript::ObjectPtr &key) {
        unsigned hash;
        FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key.pPtr), 0);
        return hash;
    }
    __forceinline void set(const BSScript::ObjectPtr &key, const FilterPtr &value) {
        unsigned hash = Hash(key);
        NoOpPreviousValueFunctor previous;
        while (!FUN_14132c610(this, entries, hash, key, value, previous))
            FUN_14132ea90(this);
    }
};

class InventoryEventHandler :
    public BSTEventSink<HolotapeChatterEvent>, public BSTEventSink<HolotapePlayEvent>,
    public BSTEventSink<TESContainerChangedEvent>, public BSTEventSink<TESEquipEvent>,
    public BSTSingletonSDM<InventoryEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    GameVM &rGameVM;
    HandlePolicy &rHandlePolicy;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    BSSpinLock InventoryFilterLock;
    struct {
        void *allocator;
        FilterTable kernel;
    } InventoryFilters;
    bool LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, unsigned short aLoadVersion, bool &arDataValid);
};

// src: PC_PDB_2019 0x141326e10
bool InventoryEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, unsigned short aLoadVersion, bool &arDataValid)
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLock(InventoryFilterLock);
    unsigned uiCount = 0;
    bool bResult = !aStorage.ReadValue(uiCount);
    FUN_14132ecc0(&InventoryFilters.kernel, uiCount);
    unsigned long long objectID = 0;
    BSScript::ObjectPtr spobject;
    for (unsigned i = 0; bResult && i < uiCount; ++i) {
        bResult = !aStorage.ReadValue(objectID);
        if (bResult) {
            Filter *filter = new Filter;
            FilterPtr spnewFilter(filter);
            bResult = filter->Load(aStorage, aLoadVersion);
            if (bResult && !filter->Filters.set.empty()) {
                if (aSaveLoadInterface.methods->ResolveObject(&aSaveLoadInterface, objectID, spobject)) {
                    InventoryFilters.kernel.set(spobject, spnewFilter);
                } else {
                    arDataValid = false;
                    BSScript::ErrorContext message = { objectID };
                    BSScript::IVirtualMachine *vm = pVM.pPtr;
                    BSScript::CachedError error(message);
                    vm->PostCachedErrorToLogger(error, BSScript::ErrorLogger::ERR_ERROR);
                }
            }
            spnewFilter.Release(filter);
        }
    }
    return bResult;
}
}
