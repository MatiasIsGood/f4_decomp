// src/f4staging/f4blk_1403b0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1403baab0
namespace f4m_1403baab0 {
class TESObjectCELL;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// src: PC_PDB_2019 0x1403c4720; Locker::Lock receives the enclosing cell.
extern "C" void FUN_1403c4720(TESObjectCELL* cell);

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t context) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    virtual ~TESForm();
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDoor() const { return formType == kDoor; }

private:
    enum { kDoor = 0x20 };
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};
extern TESBoundObject* DAT_1459d6f48;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&refCount); }

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) {
        T* object = other.ptr;
        if (object) {
            object->IncRefCount();
        }
        ptr = object;
    }
    ~NiPointer() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct BSExtraData;
class BaseExtraList {
public:
    bool HasExtra(unsigned char type) const;

private:
    BSExtraData* head;
    BSExtraData** tail;
    unsigned char* presence;
};

class ExtraDataList {
public:
    bool HasExtra(unsigned char type) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraDataLock);
        return extraData.HasExtra(type);
    }

private:
    uint64_t refCount;
    BaseExtraList extraData;
    mutable BSReadWriteLock extraDataLock;
};

struct OBJ_REFR {
    float angle[4];
    float location[4];
    TESBoundObject* objectReference;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESBoundObject* GetObjectReference() const { return data.objectReference; }
    const ExtraDataList* GetExtraList() const { return extraList; }

private:
    uint8_t referenceComponents[0x90];
    OBJ_REFR data;
    void* inventoryList;
    void* loadedData;
    void* referenceRuntime;
    ExtraDataList* extraList;
};

struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, unsigned ChunkSize>
class BSTObjectArena {
public:
    template <class Item>
    unsigned Add(Item item);
};

template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

class TESObjectCELL : public TESForm {
public:
    void BuildTeleportDoorList(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& doors);

private:
    uint8_t precedingReferences[0x50];
    BSTArray<NiPointer<TESObjectREFR> > references;
    uint8_t precedingReferenceLock[0x38];
    BSSpinLock referenceLock;
};

// src: PC_PDB_2019 0x1403baab0
void TESObjectCELL::BuildTeleportDoorList(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& doors) {
    const uint32_t cellMemoryContext = 0x64;
    const unsigned char teleportExtraType = 0x2b;
    ScopedMemoryContext memoryContext(cellMemoryContext);
    FUN_1403c4720(this);
    for (int32_t index = references.GetSize() - 1; index >= 0; --index) {
        NiPointer<TESObjectREFR> reference = references[index];
        if (reference.get() && !reference->IsDeleted()) {
            TESBoundObject* base = reference->GetObjectReference();
            if (base->IsDoor() && base != DAT_1459d6f48 && reference->GetExtraList()->HasExtra(teleportExtraType)) {
                doors.Add(reference);
            }
        }
    }
    referenceLock.Unlock();
}
}   // namespace f4m_1403baab0
