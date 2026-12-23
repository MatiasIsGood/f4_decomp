// src/f4staging/f4blk_141330000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x141330130
namespace f4m_141330130 {
// src: PC_PDB_2019 0x141330130
// GameScript::LOSEventHandler::DropAllRunningData -- releases all running LOS events

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

struct LOSEventData {
    virtual void Release(int flags) = 0;
    volatile long refCount;
};

// BSTArray<BSTSmartPointer<LOSEventData>, BSTArrayHeapAllocator> view: allocator, then size.
struct LOSEventArray : BSTArrayHeapAllocator {
    unsigned int size;
};

namespace GameScript {

class LOSEventHandler {
    char pad00[0x10];
    void* pVM;
    BSSpinLock LOSLock;
    LOSEventArray LOSEventA;
    unsigned int uiNextLOSEventToCheck;
    char pad38[0x40 - 0x38];

public:
    void DropAllRunningData();
};

struct TLSGuard {
    unsigned int saved;
    TLSGuard() throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x12; }
    ~TLSGuard() throw() { DAT_146a8c9c0 = saved; }
};

struct ScopedLockGuard {
    BSSpinLock* pLock;
    explicit ScopedLockGuard(BSSpinLock* p) throw() : pLock(p) { pLock->Lock(); }
    ~ScopedLockGuard() throw() { if (pLock) pLock->Unlock(); }
};

void LOSEventHandler::DropAllRunningData()
{
    TLSGuard tls;
    ScopedLockGuard guard(&LOSLock);

    LOSEventArray* pArray = &LOSEventA;
    LOSEventData** pItem = (LOSEventData**)pArray->data;
    if (pItem) {
        unsigned int n = pArray->size;
        for (unsigned int i = 0; i < n; ++i) {
            LOSEventData* item = pItem[i];
            if (item) {
                if (_InterlockedDecrement(&item->refCount) == 0)
                    item->Release(1);
            }
        }
        pArray->Deallocate();
        pArray->size = 0;
    }
}

} // namespace GameScript
}   // namespace f4m_141330130

// @f4 0x141330230
namespace f4m_141330230 {
// GameScript::LOSEventHandler::PreSave: forwards PreSave to every LOS event under LOSLock in the script memory context.
// No exception frame in the game: builds without /EHsc. BSTArray begin()/end() are single-return ternaries with the
// empty test first (empty() ? 0 : data): the two-return if form swaps rbp/rsi.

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

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
};

template<class T> class BSTArrayConstIterator {
    const T* current;
public:
    explicit BSTArrayConstIterator(const T* p) : current(p) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
};

template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const_iterator begin() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + size);
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
class IVirtualMachine;
}

namespace GameScript {
namespace Internal {
class LOSEventData {
public:
    virtual ~LOSEventData();
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void PreSave(BSScript::IVMSaveLoadInterface&) const = 0;
};
}

class LOSEventHandler {
public:
    virtual ~LOSEventHandler();
    void PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock LOSLock;
    BSTArray<BSTSmartPointer<Internal::LOSEventData> > LOSEventA;
    uint32_t uiNextLOSEventToCheck;
};
}

// src: PC_PDB_2019 0x141330230
void GameScript::LOSEventHandler::PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const {
    AutoMemContext kContext(kScriptContext);
    BSAutoLock<BSSpinLock> kLocker(LOSLock);
    for (auto& spEvent : LOSEventA)
        spEvent->PreSave(arSaveLoadInterface);
}
}   // namespace f4m_141330230

// @f4 0x141330320
namespace f4m_141330320 {
// GameScript::LOSEventHandler::SaveGame: under LOSLock in the script memory context, saves the event count, then each
// event's SaveGame until one fails. No exception frame in the game: builds without /EHsc.
// BSTArray begin()/end() are single-return ternaries with the empty test first; BSStorage::SaveData keeps one
// eResult and copies the stream buffer pointer to a local before writing.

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

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
};

template<class T> class BSTArrayConstIterator {
    const T* current;
public:
    explicit BSTArrayConstIterator(const T* p) : current(p) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
};

template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const_iterator begin() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + size);
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
class IHandleReaderWriter;
class IVirtualMachine;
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
    BSStorageDefs::ErrorCode SaveData(const T& aData) {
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

namespace GameScript {
namespace Internal {
class LOSEventData {
public:
    virtual ~LOSEventData();
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void PreSave(BSScript::IVMSaveLoadInterface&) const = 0;
    virtual bool SaveGame(BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter) const = 0;
};
}

class LOSEventHandler {
public:
    virtual ~LOSEventHandler();
    bool SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock LOSLock;
    BSTArray<BSTSmartPointer<Internal::LOSEventData> > LOSEventA;
    uint32_t uiNextLOSEventToCheck;
};
}

// src: PC_PDB_2019 0x141330320
bool GameScript::LOSEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const {
    AutoMemContext kContext(kScriptContext);
    BSAutoLock<BSSpinLock> kLocker(LOSLock);
    uint32_t uiCount = LOSEventA.size;
    bool bResult = arStorage.SaveData(uiCount) == BSStorageDefs::kSuccess;
    if (bResult) {
        for (auto& spEvent : LOSEventA) {
            bResult = spEvent->SaveGame(arStorage, aSaveLoadInterface, aHandleReaderWriter);
            if (!bResult)
                break;
        }
    }
    return bResult;
}
}   // namespace f4m_141330320

// @f4 0x141330690
namespace f4m_141330690 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_141330690
{
    explicit ScopedMemoryContext_141330690(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141330690() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace GameScript {

class LOSEventHandler
{
public:
    void RegisterForDetectGainLOSEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 aViewer, unsigned __int64 aTarget);

private:
    void RegisterForDetectLOSEventsImpl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 aViewer, unsigned __int64 aTarget, unsigned char abLoseLOS);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock LOSLock;             // 0x18
};

// src: PC_PDB_2019 0x141330690
void LOSEventHandler::RegisterForDetectGainLOSEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 aViewer, unsigned __int64 aTarget)
{
    ScopedMemoryContext_141330690 scope(0x12);
    BSAutoLock<BSSpinLock> guard(LOSLock);
    RegisterForDetectLOSEventsImpl(apObject, aViewer, aTarget, 0);
}

}
}   // namespace f4m_141330690

// @f4 0x141330750
namespace f4m_141330750 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_141330750 {
    explicit MemoryContextScope_141330750(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_141330750() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_141330750;

namespace GameScript {
class LOSEventHandler {
public:
    void RegisterForDetectLostLOSEvent(const ObjectPtr_141330750& apObject, uint64_t aViewer, uint64_t aTarget);

private:
    void RegisterForDetectLOSEventsImpl(const ObjectPtr_141330750& apObject, uint64_t a_viewer, uint64_t a_target, uint8_t a_kind);

public:
    uint8_t unk00[0x18];
    BSSpinLock lock;          // +0x18
};
}

// src: PC_PDB_2019 0x141330750
// Registers the object for "lost line of sight" events (kind 1), under the lock, with the memory context set to 0x12.
void GameScript::LOSEventHandler::RegisterForDetectLostLOSEvent(const ObjectPtr_141330750& apObject, uint64_t aViewer, uint64_t aTarget)
{
    MemoryContextScope_141330750 context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    RegisterForDetectLOSEventsImpl(apObject, aViewer, aTarget, 1);
}
}   // namespace f4m_141330750

// @f4 0x1413308f0
namespace f4m_1413308f0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_1413308f0
{
    explicit ScopedMemoryContext_1413308f0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1413308f0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_1413308f0
{
    explicit BSAutoLock_1413308f0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_1413308f0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Handler_1413308f0
{
    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18

    void FUN_1413308f0(void* a, void* b, void* c, void* d, void* e);
};

void FUN_1413311d0(Handler_1413308f0* self, void* a, void* b, void* c, void* d, void* e, bool flag);

void Handler_1413308f0::FUN_1413308f0(void* a, void* b, void* c, void* d, void* e)
{
    ScopedMemoryContext_1413308f0 memoryContext(0x12);
    BSAutoLock_1413308f0 guard(&lock);
    FUN_1413311d0(this, a, b, c, d, e, true);
}
}   // namespace f4m_1413308f0

// @f4 0x141330a90
namespace f4m_141330a90 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_141330a90 {
    explicit MemoryContextScope_141330a90(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_141330a90() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct Set_141330a90 {
    void FUN_141333c80(void* const& a_match, bool a_flag);   // ConditionalRemove<lambda>
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };

namespace GameScript {
class LOSEventHandler {
public:
    void UnregisterForAllLOSEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject);

    uint8_t unk00[0x18];
    BSSpinLock lock;          // +0x18
    Set_141330a90 entries;    // +0x20
};
}

// src: PC_PDB_2019 0x141330a90
// Removes every line-of-sight registration of the object, under the lock, with the memory context set to 0x12.
void GameScript::LOSEventHandler::UnregisterForAllLOSEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject)
{
    MemoryContextScope_141330a90 context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    void* key = const_cast<void*>(static_cast<const void*>(&apObject));
    entries.FUN_141333c80(key, true);
}
}   // namespace f4m_141330a90

// @f4 0x141330c50
namespace f4m_141330c50 {
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

template <class T>
struct PtrArray_141330c50 {
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = data;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return BSTArrayIterator<T>(last);
    }

    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct Registration_141330c50 {
    uint8_t unk00[0x18];
    uint64_t first;     // +0x18
    uint64_t second;    // +0x20
};

namespace GameScript {
class LOSEventHandler {
public:
    void HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle);


    uint8_t unk00[0x18];
    BSSpinLock lock;                                    // +0x18
    PtrArray_141330c50<Registration_141330c50*> registrations;   // +0x20
};
}

// src: PC_PDB_2019 0x141330c50
// Swaps every use of the old handle for the new one in the line-of-sight registrations, under the lock.
void GameScript::LOSEventHandler::HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle)
{
    BSAutoLock<BSSpinLock> guard(lock);
    for (Registration_141330c50* registration : registrations) {
        if (registration) {
            if (registration->first == aOldHandle) {
                registration->first = aNewHandle;
            }
            if (registration->second == aOldHandle) {
                registration->second = aNewHandle;
            }
        }
    }
}
}   // namespace f4m_141330c50

// @f4 0x141330d20
namespace f4m_141330d20 {
// BSScript::ICachedErrorMessage built by hand: the lambda functor vtables are data.
struct CachedErrorMessage {
  const void *vftable;
  const void *Functor;
  BSFixedString sCachedValue;
};

extern void FUN_14270a120(CachedErrorMessage *apThis); // ICachedErrorMessage ctor
extern void FUN_14270a140(CachedErrorMessage *apThis); // ICachedErrorMessage dtor
extern void FUN_141b41ca0(BSFixedString *apThis);      // BSFixedString ctor
extern void FUN_141b41e60(BSFixedString *apThis);      // BSFixedString dtor

// CachedErrorMessageImpl<const char*> vtable
extern const void *DAT_142d8dce0;
// CachedErrorMessageImpl<lambda> vtable (one registration)
extern const void *DAT_142d907d8;

struct IVirtualMachine {
  void **__vftable;
};

namespace GameScript {
namespace Internal {
struct LOSEventData;
}

struct LOSEventPtr {
  Internal::LOSEventData *pData;
};

struct LOSEventArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct const_iterator {
    const LOSEventPtr *current;
    const_iterator(const LOSEventPtr *p) : current(p) {}
    const LOSEventPtr &operator*() const { return *current; }
    const_iterator &operator++() { ++current; return *this; }
    bool operator!=(const const_iterator &other) const { return current != other.current; }
  };
  const_iterator begin() const { return !size ? 0 : static_cast<LOSEventPtr *>(data); }
  const_iterator end() const { return !size ? 0 : static_cast<LOSEventPtr *>(data) + size; }
};

class LOSEventHandler {
public:
  virtual ~LOSEventHandler();
  void *singleton;
  IVirtualMachine *pVM;
  mutable BSSpinLock LOSLock;
  LOSEventArray LOSEventA;
  unsigned int uiNextLOSEventToCheck;

  void DumpLOSInfoToLog() const;
};

struct DumpClosure {
  const LOSEventPtr *pEvent;
  const LOSEventHandler *pHandler;
};

typedef void (*TraceFn)(IVirtualMachine *, const CachedErrorMessage *, int);

// src: PC_PDB_2019 0x141330d20
void LOSEventHandler::DumpLOSInfoToLog() const {
  BSAutoLock<BSSpinLock> locker(LOSLock);
  {
    IVirtualMachine *vm = pVM;
    CachedErrorMessage msg;
    FUN_14270a120(&msg);
    msg.vftable = &DAT_142d8dce0;
    msg.Functor = "LOS registrations:";
    FUN_141b41ca0(&msg.sCachedValue);
    ((TraceFn)vm->__vftable[61])(vm, &msg, 0);
    FUN_141b41e60(&msg.sCachedValue);
    FUN_14270a140(&msg);
  }
  for (LOSEventArray::const_iterator it = LOSEventA.begin(), end = LOSEventA.end(); it != end; ++it) {
    if ((*it).pData) {
      IVirtualMachine *vm = pVM;
      DumpClosure closure;
      closure.pEvent = &*it;
      closure.pHandler = this;
      CachedErrorMessage msg;
      FUN_14270a120(&msg);
      msg.vftable = &DAT_142d907d8;
      msg.Functor = &closure;
      FUN_141b41ca0(&msg.sCachedValue);
      ((TraceFn)vm->__vftable[61])(vm, &msg, 0);
      FUN_141b41e60(&msg.sCachedValue);
      FUN_14270a140(&msg);
    }
  }
}
} // namespace GameScript
}   // namespace f4m_141330d20

// @f4 0x141330eb0
#pragma push_macro("VSLOT")
namespace f4m_141330eb0 {
// GameScript::LOSEventHandler::DumpEventInformationToLog: builds the indented line prefix ("%s\t"), logs the
// handler line through a cached error message (severity kInfo), then under LOSLock asks every LOS event to dump
// itself with that prefix, the VM's object handle policy and the logger.
// No exception frame in the game: builds without /EHsc. Types follow the matched PreSave 0x141330230 (BSTArray
// iterators as single-return ternaries, empty test first).
// Q14: CachedErrorMessageImpl<lambda_072ca50fef522dae621eda4732773008>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern DAT_142d907f0 as the vptr (user OK 2026-12-03).

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol;

// src: PC_PDB_2019 (BSStringT<char,64,FixedLengthMemoryManagementPol>: 64-byte buffer, pString +0x40, length/max +0x48)
template <class T, int SIZE, class Pol>
class BSStringT {
public:
    BSStringT() : pString(0), uiLength(0), uiMaxLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const T* c_str() const { return pString ? pString : ""; }

    T Buffer[SIZE];
    T* pString;
    unsigned short uiLength;
    unsigned short uiMaxLength;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    operator bool() const { return ptr != 0; }
};

template <class T>
class BSTArrayConstIterator {
    const T* current;
public:
    explicit BSTArrayConstIterator(const T* p) : current(p) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const_iterator begin() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + size);
    }
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class IObjectHandlePolicy;

class IVirtualMachine {
public:
#define VSLOT(n) virtual void VirtualSlot##n();
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50)
#undef VSLOT
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;   // +0x198
};
}

extern const void* const DAT_142d907f0[];   // vtable of CachedErrorMessageImpl<lambda_072ca50fef522dae621eda4732773008>

namespace GameScript {
namespace Internal {
class LOSEventData {
public:
    virtual ~LOSEventData();
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                                           BSScript::IObjectHandlePolicy& arPolicy, BSScript::ErrorLogger& arLogger) const = 0;   // +0x30
};
}

class LOSEventHandler {
public:
    virtual ~LOSEventHandler();
    void DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock LOSLock;
    BSTArray<BSTSmartPointer<Internal::LOSEventData> > LOSEventA;
    uint32_t uiNextLOSEventToCheck;
};

// the log lambda's closure: [apLinePrefix]
struct DumpEventInformationClosure_141330eb0 {
    const char* apLinePrefix;
    static const void* const* Vtable() { return DAT_142d907f0; }
};
}

// src: PC_PDB_2019 0x141330eb0
void GameScript::LOSEventHandler::DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const {
    BSStringT<char, 64, FixedLengthMemoryManagementPol> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);
    DumpEventInformationClosure_141330eb0 kFunctor = { apLinePrefix };
    arLogger.PostError(kFunctor, BSScript::ErrorLogger::kInfo);
    BSAutoLock<BSSpinLock> kLocker(LOSLock);
    for (auto& spEvent : LOSEventA) {
        if (spEvent)
            spEvent->DumpEventInformationToLog(indentedPrefix.c_str(), aObject, aScriptName, pVM->GetObjectHandlePolicy(), arLogger);
    }
}
}   // namespace f4m_141330eb0
#pragma pop_macro("VSLOT")
