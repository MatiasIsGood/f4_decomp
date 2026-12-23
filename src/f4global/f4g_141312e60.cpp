#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSTSingletonSDM.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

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

extern char DAT_142d8f6f8[];
namespace BSScript {
// The callback captures the object ID by reference and uses the event handler's message table.
class __declspec(novtable) CachedError : public ICachedErrorMessage {
public:
    const ErrorContext &Message;
    BSFixedString sCachedValue;
    static const ErrorContext &Bind(CachedError *error, const ErrorContext &message) {
        *reinterpret_cast<const void **>(error) = DAT_142d8f6f8;
        return message;
    }
    explicit CachedError(const ErrorContext &message) : Message(Bind(this, message)) {}
    virtual void GetErrorMsg(BSFixedString &) const;
};
}
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);   // BSCRC32::GenerateCRC
// The clear call passes a fixed-string entry callback by address and the kernel after the policy.
extern void FUN_14131a7d0(const BSFixedString &, const void *);
extern void FUN_141317470(void *, void (&)(const BSFixedString &, const void *), bool);

namespace GameScript {
namespace Internal {
class CustomEventRelay : public BSIntrusiveRefCounted {
public:
    struct Table {
        unsigned size() const { return capacity - freeCount; }
        bool empty() const { return size() == 0; }
        unsigned flags, capacity, freeCount, freeOffset;
        const void *sentinel;
        void *allocation;
        void *entries;
        ~Table() { FUN_141317470(this, FUN_14131a7d0, true); }
    };
    struct EventsHashMap {
        void *policy;
        Table kernel;
    } EventsMap;
    static bool Load(const BSStorage &aStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSScript::IVirtualMachine &arVM, bool &arbDataValid, BSTSmartPointer<CustomEventRelay, BSTSmartPointerIntrusiveRefCount> &arpNewRelay);
};
}
typedef Internal::CustomEventRelay Relay;
}

// The game's smart pointer to a relay reads its member again after the interlocked decrement.
template <>
class BSTSmartPointer<GameScript::Relay, BSTSmartPointerIntrusiveRefCount> {
public:
    GameScript::Relay *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    struct Borrowed {
        GameScript::Relay *ptr;
        explicit Borrowed(GameScript::Relay *object) : ptr(object) {}
        GameScript::Relay *operator->() const { return ptr; }
        operator GameScript::Relay *() const { return ptr; }
    };
    void Release(GameScript::Relay *relay) {
        if (relay) {
            if (!_InterlockedDecrement(reinterpret_cast<long *>(&relay->uiRefCount))) {
                GameScript::Relay *object = pPtr;
                object->~CustomEventRelay();
                MemoryManager::Instance().Deallocate(object, false);
            }
        }
    }
};

namespace GameScript {
typedef BSTSmartPointer<Relay> RelayPtr;

template <class Key, class Value> struct RelayEntry {
    Key key;
    Value value;
    RelayEntry *next;
};

struct RelayTable;
typedef RelayEntry<BSScript::ObjectPtr, RelayPtr> RelayEntryType;
struct NoOpPreviousValueFunctor {};
// The calls share the same kernel. SetAt takes entry storage and addresses of both smart pointers.
extern void FUN_14131b040(RelayTable *self, unsigned auiSize);   // BSTScatterTableBase::ReserveImpl
extern void FUN_14131a980(RelayTable *self);                      // BSTScatterTableBase::Rehash
extern bool FUN_141317ad0(RelayTable *self, RelayEntryType *apTable, unsigned auiHashValue, const BSScript::ObjectPtr &aKey, const RelayPtr &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);   // BSTScatterTableKernel::SetAt<NoOpPreviousValueFunctor>

// The scatter table of BSTHashMap<ObjectPtr, RelayPtr>.
struct RelayTable {
    typedef RelayEntryType Entry;
    unsigned traits, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;

    static unsigned Hash(const BSScript::ObjectPtr &key) {
        unsigned hash;
        FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key.pPtr), 0);
        return hash;
    }
    __forceinline void set(const BSScript::ObjectPtr &key, const RelayPtr &value) {
        unsigned hash = Hash(key);
        NoOpPreviousValueFunctor previous;
        while (!FUN_141317ad0(this, entries, hash, key, value, previous))
            FUN_14131a980(this);
    }
};

class CustomEventHandler : public BSTSingletonSDM<CustomEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~CustomEventHandler();
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    BSSpinLock CustomEventLock;
    struct {
        void *allocator;
        RelayTable kernel;
    } CustomEventRelays;
    bool LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid);
};

// src: PC_PDB_2019 0x141312e60
bool CustomEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid)
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLock(CustomEventLock);
    unsigned count = 0;
    bool bSuccess = !aStorage.ReadValue(count);
    FUN_14131b040(&CustomEventRelays.kernel, count);
    unsigned long long objectID = 0;
    BSScript::ObjectPtr spobject;
    for (unsigned i = 0; bSuccess && i < count; ++i) {
        bSuccess = !aStorage.ReadValue(objectID);
        if (bSuccess) {
            RelayPtr spnewRelay;
            bool relayValid = true;
            bSuccess = Internal::CustomEventRelay::Load(aStorage, aSaveLoadInterface, *pVM.pPtr, relayValid, spnewRelay);
            bool resolved = aSaveLoadInterface.methods->ResolveObject(&aSaveLoadInterface, objectID, spobject);
            RelayPtr::Borrowed relay(spnewRelay.pPtr);
            if (resolved) {
                if (bSuccess && relay && !relay->EventsMap.kernel.empty())
                    CustomEventRelays.kernel.set(spobject, spnewRelay);
                arDataValid = arDataValid && relayValid;
            } else {
                arDataValid = false;
                BSScript::ErrorContext message = { objectID };
                BSScript::IVirtualMachine *vm = pVM.pPtr;
                BSScript::CachedError error(message);
                vm->PostCachedErrorToLogger(error, BSScript::ErrorLogger::ERR_ERROR);
            }
            spnewRelay.Release(relay);
        }
    }
    return bSuccess;
}
}
