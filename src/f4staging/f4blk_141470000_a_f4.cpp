// src/f4staging/f4blk_141470000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x14147a4c0
namespace f4m_14147a4c0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope_14147a4c0 {
    explicit MemoryContextScope_14147a4c0(uint32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
    ~MemoryContextScope_14147a4c0() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSTArrayHeapAllocator;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
namespace GameScript { namespace Internal { class DistanceEventData; } }

namespace GameScript { class DistanceEventHandler; }

struct UpdateDistanceEvent {
    void* handles;
    GameScript::DistanceEventHandler* const* handler;
};

template <class T, class Allocator>
class BSTArray {
public:
    template <class F>
    void ConditionalRemove(const F& a_functor, bool a_keepOrder);

    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

class HandleSource_14147a4c0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void* GetHandles();   // +0x198
};

namespace GameScript {
class DistanceEventHandler {
public:
    void Update(unsigned int& aruiEventCount);

    uint64_t unk00;
    uint64_t unk08;
    HandleSource_14147a4c0* source;     // +0x10
    BSSpinLock lock;                    // +0x18
    BSTArray<BSTSmartPointer<GameScript::Internal::DistanceEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> events;   // +0x20
};
}

// src: PC_PDB_2019 0x14147a4c0
// Reports how many distance registrations there are and updates them (dropping the finished ones), under the lock.
void GameScript::DistanceEventHandler::Update(unsigned int& aruiEventCount)
{
    MemoryContextScope_14147a4c0 context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    aruiEventCount = events.size;
    if (aruiEventCount) {
        DistanceEventHandler* self = this;
        UpdateDistanceEvent update = { source->GetHandles(), &self };
        events.ConditionalRemove(update, true);
    }
}
}   // namespace f4m_14147a4c0

// @f4 0x14147a690
namespace f4m_14147a690 {
// GameScript::DistanceEventHandler::SaveGame (sibling of DistanceEventHandler::SaveGame 0x141330320): under the lock in the script memory context, saves the event count, then each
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
struct IHandleReaderWriter;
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
class DistanceEventData {
public:
    bool Save(BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter) const;
};
}

class DistanceEventHandler {
public:
    virtual ~DistanceEventHandler();
    bool SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock DistanceLock;
    BSTArray<BSTSmartPointer<Internal::DistanceEventData> > DistanceEventA;
    uint32_t uiNextDistanceEventToCheck;
};
}

// src: PC_PDB_2019 0x14147a690
bool GameScript::DistanceEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const {
    AutoMemContext kContext(kScriptContext);
    BSAutoLock<BSSpinLock> kLocker(DistanceLock);
    uint32_t uiCount = DistanceEventA.size;
    bool bResult = arStorage.SaveData(uiCount) == BSStorageDefs::kSuccess;
    if (bResult) {
        for (auto& spEvent : DistanceEventA) {
            bResult = spEvent->Save(arStorage, aSaveLoadInterface, aHandleReaderWriter);
            if (!bResult)
                break;
        }
    }
    return bResult;
}
}   // namespace f4m_14147a690

// @f4 0x14147aac0
namespace f4m_14147aac0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_14147aac0
{
    explicit ScopedMemoryContext_14147aac0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14147aac0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

namespace BSScript { class Object; }

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace GameScript
{
    class DistanceEventHandler
    {
    public:
        void RegisterForDistanceGreaterThanEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2, float afDistance);

    private:
        void RegisterForDistanceEventImpl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2, unsigned char aeType, float afDistance);

        void* vtable;                   // 0x00
        char pad08[0x10];
        BSSpinLock DistanceLock;        // 0x18
    };
}

// src: PC_PDB_2019 0x14147aac0
void GameScript::DistanceEventHandler::RegisterForDistanceGreaterThanEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 ahObj1, unsigned __int64 ahObj2, float afDistance)
{
    ScopedMemoryContext_14147aac0 memoryContext(0x12);
    BSAutoLock<BSSpinLock> guard(DistanceLock);
    RegisterForDistanceEventImpl(apObject, ahObj1, ahObj2, 1, afDistance);
}
}   // namespace f4m_14147aac0

// @f4 0x14147ae90
namespace f4m_14147ae90 {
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
struct PtrArray_14147ae90 {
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

struct Registration_14147ae90 {
    uint8_t unk00[0x10];
    uint64_t first;     // +0x10
    uint64_t second;    // +0x18
};

namespace GameScript {
class DistanceEventHandler {
public:
    void HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle);


    uint8_t unk00[0x18];
    BSSpinLock lock;                                    // +0x18
    PtrArray_14147ae90<Registration_14147ae90*> registrations;   // +0x20
};
}

// src: PC_PDB_2019 0x14147ae90
// Swaps every use of the old handle for the new one in the distance registrations, under the lock.
void GameScript::DistanceEventHandler::HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle)
{
    BSAutoLock<BSSpinLock> guard(lock);
    for (Registration_14147ae90* registration : registrations) {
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
}   // namespace f4m_14147ae90

// @f4 0x14147af60
namespace f4m_14147af60 {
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
extern const void *DAT_142db5f58;

struct IVirtualMachine {
  void **__vftable;
};

namespace GameScript {
namespace Internal {
struct DistanceEventData;
}

struct DistanceEventPtr {
  Internal::DistanceEventData *pData;
};

struct DistanceEventArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct const_iterator {
    const DistanceEventPtr *current;
    const_iterator(const DistanceEventPtr *p) : current(p) {}
    const DistanceEventPtr &operator*() const { return *current; }
    const_iterator &operator++() { ++current; return *this; }
    bool operator!=(const const_iterator &other) const { return current != other.current; }
  };
  const_iterator begin() const { return !size ? 0 : static_cast<DistanceEventPtr *>(data); }
  const_iterator end() const { return !size ? 0 : static_cast<DistanceEventPtr *>(data) + size; }
};

class DistanceEventHandler {
public:
  virtual ~DistanceEventHandler();
  void *singleton;
  IVirtualMachine *pVM;
  mutable BSSpinLock DistanceLock;
  DistanceEventArray DistanceEventA;

  void DumpDistanceInfoToLog() const;
};

struct DumpClosure {
  const DistanceEventPtr *pEvent;
  void *pPolicy;
};

typedef void *(*GetPolicyFn)(IVirtualMachine *);
typedef void (*TraceFn)(IVirtualMachine *, const CachedErrorMessage *, int);

// src: PC_PDB_2019 0x14147af60
void DistanceEventHandler::DumpDistanceInfoToLog() const {
  void *pPolicy = ((GetPolicyFn)pVM->__vftable[51])(pVM);
  BSAutoLock<BSSpinLock> locker(DistanceLock);
  {
    IVirtualMachine *vm = pVM;
    CachedErrorMessage msg;
    FUN_14270a120(&msg);
    msg.vftable = &DAT_142d8dce0;
    msg.Functor = "Distance registrations:";
    FUN_141b41ca0(&msg.sCachedValue);
    ((TraceFn)vm->__vftable[61])(vm, &msg, 0);
    FUN_141b41e60(&msg.sCachedValue);
    FUN_14270a140(&msg);
  }
  for (DistanceEventArray::const_iterator it = DistanceEventA.begin(), end = DistanceEventA.end(); it != end; ++it) {
    if ((*it).pData) {
      IVirtualMachine *vm = pVM;
      DumpClosure closure;
      closure.pEvent = &*it;
      closure.pPolicy = pPolicy;
      CachedErrorMessage msg;
      FUN_14270a120(&msg);
      msg.vftable = &DAT_142db5f58;
      msg.Functor = &closure;
      FUN_141b41ca0(&msg.sCachedValue);
      ((TraceFn)vm->__vftable[61])(vm, &msg, 0);
      FUN_141b41e60(&msg.sCachedValue);
      FUN_14270a140(&msg);
    }
  }
}
} // namespace GameScript
}   // namespace f4m_14147af60
