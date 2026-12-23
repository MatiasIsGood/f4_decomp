// src/f4staging/f4blk_141b80000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141b8c040
namespace f4m_141b8c040 {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_CacheEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b8c040

// @f4 0x141b8c070
namespace f4m_141b8c070 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b8c070(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_141b8c070

// @f4 0x141b8c170
namespace f4m_141b8c170 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_141b8c170
{
    NiRefObject** data;  // 00
};

void FUN_141b8c170(RefObjectPtrArray_141b8c170* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_141b8c170

// @f4 0x141b8c1c0
namespace f4m_141b8c1c0 {
extern "C" void FUN_141b8c970(void* self);
extern "C" void FUN_141b15b20(void* self);
extern "C" void* DAT_142c172a8;

struct Cls_141b8c1c0 {
    uint8_t unk00[0x60];
    void* handle;
    uint8_t* unk68;
};

extern "C" void FUN_141b8c1c0(Cls_141b8c1c0* self)
{
    FUN_141b8c970(self);
    if (self->unk68 != nullptr) {
        self->unk68[0x38] = 1;
    }
    reinterpret_cast<void(__stdcall*)(void*, uint32_t)>(DAT_142c172a8)(self->handle, 0xFFFFFFFFU);
    FUN_141b15b20(self);
}
}   // namespace f4m_141b8c1c0

// @f4 0x141b8c220
namespace f4m_141b8c220 {
namespace BSResource
{

// src: RTTI. The leading fields of the resource locations are inferred.
class Location
{
public:
    virtual ~Location();

protected:
    Location* nextLocation;
};

// src: RTTI.
class LooseFileLocation : public Location
{
public:
    bool GetLocationFreeSpace(uint64_t& uiout) const; // src: PC_PDB_2019 0x141b8f500

private:
    const char* rootPath;   // src: reasoned name for the filesystem root
    const char* pathPrefix; // src: reasoned name for the location prefix
};

// src: RTTI.
class CacheDrive : public Location
{
public:
    void FlushCache(); // src: PC_PDB_2019 0x141b8f5f0

    // src: PC_PDB_2019 0x141b8c220
    struct ValidateContext
    {
        uint64_t uiPartitionFreeSpace[2];
        LooseFileLocation* pPartitionsA[2];
        CacheDrive& rCacheDrive;
        uint64_t uiTotalSize;
        uint64_t uiInitialTargetPriority;
        bool bFullyCached;
        unsigned int uiNumPartitions;

    private:
        void InitPartitionInfo();
    };

private:
    class Impl; // src: RTTI.
    class Task; // src: RTTI.
    Impl* cacheImpl; // src: reasoned name for the cache implementation
    Task* activeTask; // src: reasoned name for the current cache task
    LooseFileLocation* partitions; // src: reasoned name for the contiguous partition locations
    unsigned int partitionCount; // src: reasoned name for the number of partition locations
};

// src: PC_PDB_2019 0x141b8c220
void CacheDrive::ValidateContext::InitPartitionInfo()
{
    rCacheDrive.FlushCache();

    const unsigned int capacity = sizeof(pPartitionsA) / sizeof(pPartitionsA[0]);
    CacheDrive& drive = rCacheDrive;
    unsigned int count = drive.partitionCount;
    count = count > capacity ? capacity : count;

    if (count != 0)
    {
        LooseFileLocation* partition = drive.partitions;
        LooseFileLocation** destination = pPartitionsA;
        unsigned int remaining = count;
        do
        {
            *destination = partition;
            ++partition;
            ++destination;
        } while (--remaining != 0);
    }

    uiNumPartitions = count;

    LooseFileLocation* const* partitions = pPartitionsA;
    uint64_t* freeSpace = uiPartitionFreeSpace;
    int index = 0;
    while (count-- != 0)
    {
        uint64_t uiout = 0;
        partitions[index]->GetLocationFreeSpace(uiout);
        *freeSpace++ = uiout;
        ++index;
    }
}

} // namespace BSResource
}   // namespace f4m_141b8c220

// @f4 0x141b8c2c0
namespace f4m_141b8c2c0 {
struct BSTSmartPointerBSResource_CacheDrive_OpBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSResource_CacheDrive_OpBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerBSResource_CacheDrive_OpBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141b8c2c0

// @f4 0x141b8c2f0
namespace f4m_141b8c2f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b8c2f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141b8c2f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141b8c2f0;
class Unknown141b8c2f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141b8c2f0 {
public:
    virtual ~UnknownSink141b8c2f0();
    virtual int ProcessEvent(const UnknownEvent141b8c2f0* event, Unknown141b8c2f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141b8c2f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141b8c2f0*> sinks;
    BSTArray<UnknownSink141b8c2f0*> pendingRegisters;
    BSTArray<UnknownSink141b8c2f0*> pendingUnregisters;
    int8_t notifying;

    void FUN_141b8c2f0(const UnknownEvent141b8c2f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141b8c2f0::FUN_141b8c2f0(const UnknownEvent141b8c2f0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141b8c2f0

// @f4 0x141b8c650
namespace f4m_141b8c650 {
// src: PC_PDB_2019 0x141b8c650

// Win32 entry points the engine calls directly.
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);

// The engine's thread base class. Pause only reads the owning thread's id at +0x40.
class BSThread
{
public:
    virtual unsigned int ThreadProc();
    virtual ~BSThread();

    void* pThread;                     // 0x08
    char threadState[0x30];            // 0x10
    unsigned int uiThreadId;           // 0x40
    unsigned int uiThreadState;        // 0x44
    void* pThreadParam;                // 0x48
};

// The engine's intrusive reference count, a base of Impl at +0x50.
class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;  // 0x00
};

namespace BSResource
{
    class CacheDrive
    {
    public:
        class Impl;
    };

    // A semaphore the thread waits on to leave.
    class BSSemaphore
    {
    public:
        void* hSemaphore;              // 0x00
    };

    // The event that announces a pause.
    class CachePauseEvent
    {
    public:
        void* hEvent;                  // 0x00
    };

    // The mutex a blocking pause waits on.
    class PauseBlockMutex
    {
    public:
        void Wait() { WaitForSingleObject(hMutex, 0xFFFFFFFF); }

        void* hMutex;                  // 0x00
    };

    class CacheDrive::Impl : public BSThread, public BSIntrusiveRefCounted
    {
    public:
        void Pause(bool abBlocking);

        BSResource::CacheDrive& rOwner;        // 0x58
        BSSemaphore ExitSema;                  // 0x60
        void* spTask;                          // 0x68  BSTSmartPointer<CacheDrive::Task, ...>
        volatile unsigned int uiState;         // 0x70
        unsigned int uiInitialTargetPriority;  // 0x74
        unsigned int uiCurrentPriority;        // 0x78
        CachePauseEvent PauseEvent;            // 0x80
        PauseBlockMutex BlockingMutex;         // 0x88
        volatile long uiPauseFlags;            // 0x90
        bool bBlocked;                         // 0x94
    };

    void CacheDrive::Impl::Pause(bool abBlocking)
    {
        if (GetCurrentThreadId() == uiThreadId)
            return;

        // Request a pause: set the pause bit in the flag word.
        for (;;)
        {
            const long oldFlags = uiPauseFlags;
            if (_InterlockedCompareExchange(&uiPauseFlags, oldFlags | 1, oldFlags) == oldFlags)
                break;
        }

        if (abBlocking && !bBlocked)
        {
            bBlocked = true;
            BlockingMutex.Wait();
        }
    }
}
}   // namespace f4m_141b8c650

// @f4 0x141b8c740
namespace f4m_141b8c740 {
class File {
public:
    virtual void s0() {}
    virtual void s1() {}
    virtual void s2() {}
    virtual void s3() {}
    virtual void s4() {}
    virtual void s5() {}
    virtual int32_t ReadAt(void* buffer, uint64_t size, uint64_t position) { return 0; }
    virtual void s7() {}
    virtual void s8() {}
    virtual void s9() {}
    virtual void s10() {}
    virtual int32_t Finish(uint64_t* read, bool wait) { return 0; }
    uint32_t unk08;
    uint32_t flags;
};
struct Stream {
    int32_t FUN_141b8c740(void* buffer, uint64_t size, uint64_t* read);
    File* file;
    uint64_t unk08;
    uint64_t position;
};

// src: PC_PDB_2019 0x141b8c740
int32_t Stream::FUN_141b8c740(void* buffer, uint64_t size, uint64_t* read) {
    int32_t result;
    if (file->flags & 1) {
        result = 8;
    } else {
        result = file->ReadAt(buffer, size, position);
    }
    *read = 0;
    if (result == 0) {
        int32_t fin = file->Finish(read, true);
        if (fin == 0) {
            position += *read;
        } else {
            *read = 0;
        }
        result = fin;
    }
    return result;
}
}   // namespace f4m_141b8c740

// @f4 0x141b8c810
namespace f4m_141b8c810 {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void FUN_141b8c810(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_141b8c810

// @f4 0x141b8c900
namespace f4m_141b8c900 {
namespace BSResource {
namespace CacheDrive {
class Op;
}
}

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141b8c900
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_141b8c900

// @f4 0x141b8c970
namespace f4m_141b8c970 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void* handle);

struct Cls_141b8c970 {
    uint8_t unk00[0x40];
    uint32_t unk40;
    uint8_t unk44[0x3c];
    void* unk80;
    void* unk88;
    volatile long unk90;
    uint8_t unk94;
};

extern "C" void FUN_141b8c970(Cls_141b8c970* self)
{
    if (GetCurrentThreadId() == self->unk40) {
        return;
    }
    long eax;
    long ecx;
    do {
        eax = self->unk90;
        ecx = eax & 0xfffffffeL;
    } while (_InterlockedCompareExchange(&self->unk90, ecx, eax) != eax);
    SetEvent(self->unk80);
    if (self->unk94 != 0) {
        ReleaseMutex(self->unk88);
        self->unk94 = 0;
    }
}
}   // namespace f4m_141b8c970

// @f4 0x141b8ca80
namespace f4m_141b8ca80 {
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void* mutex);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct AtomicFlags
{
    volatile long value;

    void SetBits(long bits)
    {
        long oldValue;
        do
        {
            oldValue = value;
        } while (_InterlockedCompareExchange(&value, oldValue | bits, oldValue) != oldValue);
    }

    void ClearBits(long bits)
    {
        long oldValue;
        do
        {
            oldValue = value;
        } while (_InterlockedCompareExchange(&value, oldValue & ~bits, oldValue) != oldValue);
    }
};

struct SharedWaitState
{
    uint8_t unk00[0x38];
    void* wakeEvent;
    void* mutex;
    AtomicFlags* flags;

    void FUN_141b8ca80();
};

void SharedWaitState::FUN_141b8ca80()
{
    if (flags->value & 1)
    {
        flags->SetBits(2);
        ReleaseMutex(mutex);
        do
        {
            WaitForSingleObject(wakeEvent, 0xFFFFFFFF);
        } while (flags->value & 1);
        WaitForSingleObject(mutex, 0xFFFFFFFF);
        flags->ClearBits(2);
    }
}
}   // namespace f4m_141b8ca80

// @f4 0x141b8cb10
namespace f4m_141b8cb10 {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, unsigned __int64 dwSize, unsigned long dwFreeType);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);

extern int DAT_145c08c80;
extern int DAT_145c08c84;

class ScrapHeap {
public:
    static void SetMaxMemory(unsigned int auiMaxMemory);
};

class BSEventFlag {
public:
    ~BSEventFlag() {
        --DAT_145c08c80;
        CloseHandle(hEvent);
    }
    void* hEvent;
};

class BSSemaphore {
public:
    ~BSSemaphore() {
        --DAT_145c08c84;
        CloseHandle(hSemaphore);
    }
    void Signal() { ReleaseSemaphore(hSemaphore, 1, 0); }
    void* hSemaphore;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T& arObject) {
        if (_InterlockedDecrement(&arObject.uiRefCount) == 0)
            arObject.DeleteThis(1);
    }
};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            pObject->DeleteThis(1);
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

class BSThread {
public:
    virtual ~BSThread();
    virtual unsigned int ThreadProc();
    char pad08[0x48];
};

class BSIntrusiveRefCounted {
public:
    volatile unsigned int uiRefCount;
};

namespace BSResource {

class Location {
public:
    virtual ~Location();
};

void RegisterLocation(Location* apLocation, unsigned int auiPriority);

template <class F> void TraverseNameTextList(const char* apNameTextList, const F& arFunctor);

class CachePauseEvent {
public:
    void* pEvent;
};
class PauseBlockMutex {
public:
    void* pMutex;
};

class CacheDrive;

struct CleanFilesFunctor {
    CleanFilesFunctor(CacheDrive& arDrive) : rDrive(arDrive) {}
    CacheDrive& rDrive;
};

class CacheDrive : public Location {
public:
    struct ValidateContext;
    class Impl;

    class Task {
    public:
        virtual void DeleteThis(unsigned int auiFlags);
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Finish();

        void AccumulateTotals(unsigned __int64& arRunningTotal);
        bool ValidateFiles(ValidateContext& arCtx);
        bool ValidateSpace(ValidateContext& arCtx);
        void Complete() {
            if (!bFinished) {
                Finish();
                bFinished = true;
            }
        }

        volatile long uiRefCount;
        char pad0C[0x28 - 0x0c];
        const char* pNameTextList;
        char pad30[0x39 - 0x30];
        bool bFinished;
    };

    struct ValidateContext {
        ValidateContext(CacheDrive& arDrive, unsigned int auiTargetPriority)
            : rDrive(arDrive), uiTotalSize(0), uiTargetPriority(auiTargetPriority), bRegister(false), uiFiles(0) {}
        char PartitionInfo[0x20];
        CacheDrive& rDrive;
        unsigned __int64 uiTotalSize;
        unsigned __int64 uiTargetPriority;
        bool bRegister;
        unsigned int uiFiles;
    private:
        void InitPartitionInfo();
        friend class Impl;
    };

    class CacheContext {
    public:
        CacheContext(CacheDrive& arDrive, volatile unsigned int& aruiPauseFlags, const BSTSmartPointer<Task, BSTSmartPointerIntrusiveRefCount>& arspTask, unsigned int auiInitialTargetPriority, unsigned int& aruiCurrentPriority);
        ~CacheContext() {
            if (pBuffer)
                VirtualFree(pBuffer, 0, 0x8000);
        }
        char pad00[0x10];
        void* pBuffer;
        char pad18[0x08];
        BSTSmartPointer<Task, BSTSmartPointerIntrusiveRefCount> spTask;
        char pad28[0x10];
        BSEventFlag WorkEvent;
        BSSemaphore WorkSema;
    };

    class Impl : public BSThread, public BSIntrusiveRefCounted {
    public:
        virtual unsigned int ThreadProc();

        CacheDrive& rOwner;
        BSSemaphore ExitSema;
        BSTSmartPointer<Task, BSTSmartPointerIntrusiveRefCount> spTask;
        volatile unsigned int uiState;
        unsigned int uiInitialTargetPriority;
        unsigned int uiCurrentPriority;
        CachePauseEvent PauseEvent;
        PauseBlockMutex BlockingMutex;
        volatile unsigned int uiPauseFlags;
        bool bBlocked;
    };

private:
    bool GetShouldValidate(unsigned __int64);
    friend class Impl;
};

}

extern void FUN_141b8f6c0(BSResource::CacheDrive* self, unsigned __int64 auiTotal);

namespace BSResource {

// src: PC_PDB_2019 0x141b8cb10
unsigned int CacheDrive::Impl::ThreadProc()
{
    ScrapHeap::SetMaxMemory(0x200000);
    if (spTask) {
        ValidateContext ctx(rOwner, uiInitialTargetPriority);
        spTask->AccumulateTotals(ctx.uiTotalSize);
        CacheDrive& rdrive = ctx.rDrive;
        if (rdrive.GetShouldValidate(ctx.uiTotalSize)) {
            if (spTask->pNameTextList)
                TraverseNameTextList(spTask->pNameTextList, CleanFilesFunctor(rdrive));
            bool bvalid = spTask->ValidateFiles(ctx);
            if (bvalid) {
                ctx.InitPartitionInfo();
                bvalid = spTask->ValidateSpace(ctx);
            }
            FUN_141b8f6c0(&ctx.rDrive, ctx.uiTotalSize);
            if (bvalid || ctx.bRegister) {
                if (bvalid) {
                    CacheContext ctx2(rOwner, uiPauseFlags, spTask, uiInitialTargetPriority, uiCurrentPriority);
                }
                RegisterLocation(&rOwner, 0);
            }
        }
        spTask->Complete();
    }
    uiState = 4;
    ExitSema.Signal();
    return 0;
}

}
}   // namespace f4m_141b8cb10

// @f4 0x141b8ccf0
namespace f4m_141b8ccf0 {
// Detaches this node from the given owner: forwards the node's handle to the owner's helper when it has one, and when
// the owner accepts the removal, clears the node's state and unlinks it.

struct NodeHelper
{
	void FUN_141b8af10(const uint64_t& a_handle);
};

struct NodeOwner;

struct Node
{
	void FUN_141b8c220();
	void FUN_141b8ccf0(NodeOwner** a_owner);

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	uint64_t unk10;   // 10
	uint64_t unk18;   // 18
	uint64_t handle;  // 20
};

struct NodeOwner
{
	bool FUN_141b88d20(Node* a_node);
	void FUN_141b890e0(Node* a_node);

	uint64_t unk00;        // 00
	uint64_t unk08;        // 08
	uint64_t unk10;        // 10
	uint64_t unk18;        // 18
	uint64_t unk20;        // 20
	NodeHelper* helper;    // 28
};

void Node::FUN_141b8ccf0(NodeOwner** a_owner)
{
	NodeHelper* helper = (*a_owner)->helper;
	if (helper) {
		uint64_t copy = handle;
		helper->FUN_141b8af10(copy);
	}
	if ((*a_owner)->FUN_141b88d20(this)) {
		FUN_141b8c220();
		(*a_owner)->FUN_141b890e0(this);
	}
}
}   // namespace f4m_141b8ccf0

// @f4 0x141b8cd50
namespace f4m_141b8cd50 {
class StreamSource
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual int Read(uint64_t* size);
};

struct StreamCursor
{
    StreamSource* source;
    uint64_t unk08;
    uint64_t position;

    int Read(uint64_t* size);
};

// src: reasoned name (advances the cursor by the amount read, or reports zero on failure)
int StreamCursor::Read(uint64_t* size)
{
    int result = source->Read(size);
    if (result == 0)
        position += *size;
    else
        *size = 0;
    return result;
}
}   // namespace f4m_141b8cd50

// @f4 0x141b8ce70
namespace f4m_141b8ce70 {
uint32_t FUN_141b8ce70()
{
    return 8;
}
}   // namespace f4m_141b8ce70

// @f4 0x141b8ce80
namespace f4m_141b8ce80 {
// src: REASONED clears the output field and returns the constant result.
uint32_t ClearQwordOutputAt0AndReturn8_141b8ce80(const void*, const void*, const void*, uint64_t* output) {
    output[0] = 0;
    return 0x8;
}
}   // namespace f4m_141b8ce80

// @f4 0x141b8cea0
namespace f4m_141b8cea0 {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};



unsigned int FUN_141b8cea0(void*, void*, Arg2* apArg2)
{
	apArg2->u0 = 0;
	return 8;
}
}   // namespace f4m_141b8cea0

// @f4 0x141b8cec0
namespace f4m_141b8cec0 {
// Does nothing (an empty override or callback).
void FUN_141b8cec0()
{
}
}   // namespace f4m_141b8cec0

// @f4 0x141b8ced0
namespace f4m_141b8ced0 {
extern unsigned char DAT_142e140f8[];
extern unsigned char DAT_143848750[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__int64 FUN_141b0efd0(__int64, __int64, int, int);
void FUN_141b0f450(__int64, __int64, int);
__int64 FUN_141b10910(__int64);
void FUN_141b41d40(__int64, __int64);

struct VolPointer
{
    void* volatile value; // +0x0
};

__int64 FUN_141b8ced0(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1030;
    __int64 v1035;
    unsigned int v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1052;
    __int64 v1061;
    __int64 v1062;
    __int64 v1079;
    v1004 = (__int64)((__int64)DAT_142e140f8);
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a0));
    *(unsigned char*)((char*)((__int64)(a0)) + 8) = (unsigned char)((unsigned char)0);
    v1007 = (unsigned int)((int)1);
    v1008 = (unsigned int)((int)31);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1004);
    L141b8cf00:;
    v1009 = (unsigned int)(v1008);
    v1008 = (unsigned int)(v1008 - (unsigned int)1);
    if (v1009 != (unsigned int)0) {
        v1007 = (unsigned int)(v1007 + v1007);
        if (v1007 < (unsigned int)16) goto L141b8cf00;
    }
    v1010 = (__int64)((__int64)DAT_143848750);
    *(int*)((char*)((__int64)(a0)) + 28) = (int)(v1007);
    *(int*)((char*)((__int64)(a0)) + 32) = (int)(v1007);
    *(__int64*)((char*)((__int64)(a0)) + 40) = (__int64)(v1010);
    *(int*)((char*)((__int64)(a0)) + 36) = (int)(v1007);
    if ((int)(*(int*)DAT_1438cce00) != (int)2) {
        v1011 = (__int64)((__int64)DAT_1438cce00);
        v1012 = (__int64)((__int64)DAT_1438cc980);
        FUN_141b0f450((__int64)(v1012), (__int64)(v1011), (int)((int)(v1008)));
    }
    v1026 = (unsigned int)(v1007);
    v1027 = (__int64)((__int64)DAT_1438cc980);
    v1028 = (unsigned int)((unsigned int)0);
    v1029 = (__int64)(v1026 << (unsigned char)5);
    v1030 = (unsigned int)((unsigned int)0);
    v1035 = (__int64)FUN_141b0efd0((__int64)(v1027), (__int64)(v1029), (int)((int)(v1030)), (int)((int)(v1028)));
    *(__int64*)((char*)(v1006) + 56) = (__int64)(v1035);
    if (v1035 != (__int64)0) {
        v1044 = (unsigned int)(*(int*)((char*)(v1006) + 28));
        if (v1044 != (unsigned int)0) {
            v1045 = (__int64)(v1035 + (__int64)24);
            v1046 = (unsigned int)((unsigned int)0);
            do {
                *(__int64*)((char*)(v1045)) = (__int64)(v1046);
                v1045 = (__int64)(v1045 + (__int64)32);
                v1044 = (unsigned int)(v1044 - (unsigned int)1);
            } while (v1044 != (unsigned int)0);
        }
    }
    v1047 = (__int64)(v1006 + (__int64)64);
    v1052 = (__int64)FUN_141b10910((__int64)(v1047));
    v1061 = (__int64)(v1006 + (__int64)72);
    v1062 = (__int64)(v1005);
    ((VolPointer*)v1052)->value;
    FUN_141b41d40((__int64)(v1061), (__int64)(v1062));
    v1079 = (__int64)(v1006);
    return (__int64)(v1079);
}
}   // namespace f4m_141b8ced0

// @f4 0x141b8cfb0
namespace f4m_141b8cfb0 {
extern "C" void* DAT_142e140f8;
extern "C" void* DAT_142c5bb68;
extern "C" void* DAT_142c5bb78;
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b8d730(void* self, void* fn, bool flag);
extern "C" void FUN_141b8e8e0(void);

struct Location_141b8cfb0 {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09[0x0f];
    uint8_t unk18[0x30];
};

extern "C" void FUN_141b8cfb0(Location_141b8cfb0* self)
{
    self->vtable = &DAT_142e140f8;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x48);
    FUN_141b8d730(reinterpret_cast<uint8_t*>(self) + 0x18, reinterpret_cast<void*>(&FUN_141b8e8e0), true);
    bool flag = self->unk08 != 0;
    self->vtable = &DAT_142c5bb68;
    if (flag) {
        reinterpret_cast<void(*)(void*)>(DAT_142c5bb78)(self);
    }
}
}   // namespace f4m_141b8cfb0
