// src/f4staging/f4blk_142740000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142749cb0
namespace f4m_142749cb0 {
// The engine's main heap.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

// The thread's current memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the thread's allocations under one memory context for its lifetime.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

namespace BSStorageDefs {
enum ErrorCode {
    kSuccess = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t auiOffset, int aiOrigin) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiNumBytes, char* apBytes) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const {
        T value;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<char*>(&value));
        if (eResult == BSStorageDefs::kSuccess) {
            arValue = value;
        }
        return eResult;
    }
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace BSScript {

class Object {
public:
    ~Object();

    void IncRef();
    uint32_t DecRef();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : ptr(arOther.ptr) {
        if (ptr) {
            ptr->IncRef();
        }
    }
    ~BSTSmartPointer() {
        T* pObject = ptr;
        if (pObject && pObject->DecRef() == 0) {
            delete pObject;
        }
    }

    T* get() const { return ptr; }

    T* ptr;
};

namespace ErrorLogger {
enum Severity {
    kInfo = 0,
    kWarning = 1,
    kError = 2,
    kFatal = 3
};
}

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : errorMessage(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

private:
    T errorMessage;
    BSFixedString cachedMessage;
};
}

class IVirtualMachine {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void VirtualFunction045();
    virtual void VirtualFunction046();
    virtual void VirtualFunction047();
    virtual void VirtualFunction048();
    virtual void VirtualFunction049();
    virtual void VirtualFunction050();
    virtual void VirtualFunction051();
    virtual void VirtualFunction052();
    virtual void VirtualFunction053();
    virtual void VirtualFunction054();
    virtual void VirtualFunction055();
    virtual void VirtualFunction056();
    virtual void VirtualFunction057();
    virtual void VirtualFunction058();
    virtual void VirtualFunction059();
    virtual void VirtualFunction060();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;

    uint32_t uiRefCount;
};

class IVMObjectBindInterface {
public:
    virtual void VirtualFunction000();
};

class IVMSaveLoadInterface {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual bool GetObjectBySaveHandle(uint64_t auiHandle, BSTSmartPointer<Object>& arObject) const;
};

namespace Internal {

// An object waiting to be unbound after the load.
struct QueuedUnbind {
    QueuedUnbind(const BSTSmartPointer<Object>& arObject, uint32_t auiData) : spObject(arObject), uiData(auiData) {}

    BSTSmartPointer<Object> spObject;
    uint32_t uiData;
};

// BSTArray<QueuedUnbind, BSTArrayHeapAllocator>.
class QueuedUnbindArray {
public:
    QueuedUnbind* Data() const { return static_cast<QueuedUnbind*>(allocator.data); }

    uint32_t Add(const QueuedUnbind& arItem) {
        HeapAllocatorFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t uiIndex = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(QueuedUnbind));
        functor.vtable = DAT_142c496c8;
        new (&Data()[uiIndex]) QueuedUnbind(arItem);
        return uiIndex;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface {
private:
    bool LoadQueuedUnbindArray(const BSStorage& akStorage, bool& arbDataValid);

    char aUnknown0020[0xbf78];
    QueuedUnbindArray kQueuedUnbinds;
};

// Reads the objects queued for unbinding from a save game.
// src: PC_PDB_2019 0x142749cb0
bool VirtualMachine::LoadQueuedUnbindArray(const BSStorage& akStorage, bool& arbDataValid) {
    MemoryContextScope kContext(0x16);
    uint32_t uiCount = 0;
    bool bResult = akStorage.Read(uiCount) == BSStorageDefs::kSuccess;
    uint64_t uiHandle = 0;
    uint32_t uiData = 0;
    BSTSmartPointer<Object> pobj;
    for (uint32_t i = 0; i < uiCount && bResult; ++i) {
        bResult = akStorage.Read(uiHandle) == BSStorageDefs::kSuccess && akStorage.Read(uiData) == BSStorageDefs::kSuccess;
        arbDataValid = GetObjectBySaveHandle(uiHandle, pobj) && arbDataValid;
        if (bResult && pobj.get()) {
            kQueuedUnbinds.Add(QueuedUnbind(pobj, uiData));
        }
    }
    if (!bResult) {
        PostCachedErrorToLogger(CachedErrorMessageImpl<const char*>("Failed to read queued unbind array from save game"), ErrorLogger::kError);
    }
    return bResult;
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace f4m_142749cb0
