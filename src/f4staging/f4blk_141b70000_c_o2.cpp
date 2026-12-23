// src/f4staging/f4blk_141b70000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <ctype.h>
#include <string.h>
#include <wctype.h>

// @f4 0x141b7c1f0
namespace f4m_141b7c1f0 {
extern "C" void FUN_141b75ac0(void* dst, void* src);

extern "C" bool FUN_141b7c1f0(void* self, void* src, uint32_t index, void* src2)
{
    uint64_t offset = static_cast<uint64_t>(index) * 0x28;
    void* dst = static_cast<uint8_t*>(self) + offset;
    FUN_141b75ac0(src2, dst);
    FUN_141b75ac0(dst, src);
    return true;
}
}   // namespace f4m_141b7c1f0

// @f4 0x141b7c250
namespace f4m_141b7c250 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_141b7b460(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141b7c250(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141b7b460(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141b7c250

// @f4 0x141b7c3f0
namespace f4m_141b7c3f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_141b7b4c0(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141b7c3f0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141b7b4c0(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141b7c3f0

// @f4 0x141b7c590
namespace f4m_141b7c590 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_141b7b520(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141b7c590(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141b7b520(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141b7c590

// @f4 0x141b7c730
namespace f4m_141b7c730 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_141b7b580(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141b7c730(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141b7b580(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141b7c730

// @f4 0x141b7c8d0
namespace f4m_141b7c8d0 {
// src: PC_PDB_2019 0x141b7c8d0
// BSResource::ErrorCode BSResource::Archive2::ReaderStream::StandardContext::UpdateInput(
//     const BSTSmartPointer<BSResource::Stream>& arspSource, unsigned __int64 aStartOffset, unsigned int& arPos,
//     unsigned int aMultiplexedFlag)  (BSResource/BSResourceArchive2.cpp)
// Refills the inflate input of an archive reader: when zlib has used up its input, either starts the next tagged read
// into the other buffer and hands zlib the buffer that finished (multiplexed), or reads the next block directly.

class BSEventFlag;
class BSFixedString;

struct internal_state;

// zlib's stream state.  src: zlib.h
struct z_stream_s {
    unsigned char* next_in;                                   // 00
    unsigned int avail_in;                                    // 08
    unsigned long total_in;                                   // 0c
    unsigned char* next_out;                                  // 10
    unsigned int avail_out;                                   // 18
    unsigned long total_out;                                  // 1c
    char* msg;                                                // 20
    internal_state* state;                                    // 28
    void* (*zalloc)(void* opaque, unsigned int items, unsigned int size);  // 30
    void (*zfree)(void* opaque, void* address);               // 38
    void* opaque;                                             // 40
    int data_type;                                            // 48
    unsigned long adler;                                      // 4c
    unsigned long reserved;                                   // 50
};

namespace BSResource {

    // src: PC_PDB_2019 (enum), values from the modding community
    enum ErrorCode {
        kNone = 0,
        kUnsupported = 8
    };

    // src: modding community (BSResource::StreamBase / Stream virtual table)
    class Stream {
    public:
        enum {
            kWritable = 1
        };

        virtual ~Stream();                                                                     // 00
        virtual ErrorCode DoOpen() = 0;                                                        // 01
        virtual void DoClose() = 0;                                                            // 02
        virtual unsigned __int64 DoGetKey() const;                                             // 03
        virtual ErrorCode DoGetInfo(void* arInfo);                                             // 04
        virtual void DoClone(void* arspOut) const = 0;                                         // 05
        virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64& arRead) const = 0;  // 06
        virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 aBytes, unsigned __int64 aPos,
                                   unsigned __int64& arRead) const;                            // 07
        virtual ErrorCode DoWrite(const void* apBuffer, unsigned __int64 aBytes,
                                  unsigned __int64& arWritten) const = 0;                      // 08
        virtual ErrorCode DoSeek(__int64 aOffset, int aMode, unsigned __int64& arPos) const = 0;  // 09
        virtual ErrorCode DoSetEndOfStream();                                                  // 0A
        virtual bool DoGetName(BSFixedString& arName) const;                                   // 0B
        virtual ErrorCode DoStartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64 aPos,
                                                       unsigned int aPriority, volatile unsigned int* apCompletionTag,
                                                       unsigned int& arCompletionTagWaitValue,
                                                       BSEventFlag* apEventFlag) const;        // 0C
        virtual ErrorCode DoWaitTags(volatile unsigned int* apCompletionTag, unsigned int aCompletionTagWaitValue,
                                     BSEventFlag* apEventFlag) const;                          // 0D

        ErrorCode ReadAt(void* apBuffer, unsigned __int64 aBytes, unsigned __int64 aPos, unsigned __int64& arRead) const
        {
            if (uiFlags & kWritable)
                return kUnsupported;
            return DoReadAt(apBuffer, aBytes, aPos, arRead);
        }

        ErrorCode StartTaggedPrioritizedRead(void* apBuffer, unsigned __int64 aBytes, unsigned __int64 aPos,
                                             unsigned int aPriority, volatile unsigned int* apCompletionTag,
                                             unsigned int& arCompletionTagWaitValue, BSEventFlag* apEventFlag) const
        {
            if (uiFlags & kWritable)
                return kUnsupported;
            return DoStartTaggedPrioritizedRead(apBuffer, aBytes, aPos, aPriority, apCompletionTag,
                                                arCompletionTagWaitValue, apEventFlag);
        }

        ErrorCode WaitTags(volatile unsigned int* apCompletionTag, unsigned int aCompletionTagWaitValue,
                           BSEventFlag* apEventFlag) const
        {
            return DoWaitTags(apCompletionTag, aCompletionTagWaitValue, apEventFlag);
        }

        unsigned int uiTotalSize;   // 08
        unsigned int uiFlags;       // 0C
    };

}

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019
template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;   // 00
};

namespace BSResource {
    namespace Archive2 {
        class ReaderStream {
        public:
            // src: PC_PDB_2019 (layout)
            struct StandardContext {
                ErrorCode UpdateInput(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspSource,
                                      unsigned __int64 aStartOffset, unsigned int& arPos,
                                      unsigned int aMultiplexedFlag);

                z_stream_s ZStream;                // 00
                void* pInputBufferA[2];            // 58
                char* pOutputBuffer;               // 68
                char* pCurrentOut;                 // 70
                BSEventFlag* pEventFlag;           // 78
                unsigned int Tags[2];              // 80
                unsigned int TagVals[2];           // 88
                const unsigned int InputSize;      // 90
                const unsigned int OutputSize;     // 94
                unsigned int OutputAvail;          // 98
                unsigned int RemainIn;             // 9c
                unsigned int RemainFetch;          // a0
                unsigned int WhichFetch;           // a4
                unsigned int WhichWait;            // a8
                unsigned int OffsetInDecompressed; // ac
            };
        };
    }
}

namespace BSResource {
namespace Archive2 {

ErrorCode ReaderStream::StandardContext::UpdateInput(
    const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspSource, unsigned __int64 aStartOffset,
    unsigned int& arPos, unsigned int aMultiplexedFlag)
{
    ErrorCode eResult = kNone;
    if (ZStream.avail_in == 0) {
        if (aMultiplexedFlag) {
            if (RemainFetch) {
                unsigned int uiFetch = RemainFetch < InputSize ? RemainFetch : InputSize;
                WhichFetch ^= 1;
                TagVals[WhichFetch] = 0;
                Tags[WhichFetch] = 0;
                eResult = arspSource->StartTaggedPrioritizedRead(pInputBufferA[WhichFetch], uiFetch, aStartOffset + arPos,
                                                                 0, &Tags[WhichFetch], TagVals[WhichFetch], pEventFlag);
                RemainFetch -= uiFetch;
                arPos += uiFetch;
            }
            if (RemainIn) {
                eResult = arspSource->WaitTags(&Tags[WhichWait], TagVals[WhichWait], pEventFlag);
                TagVals[WhichWait] = 0;
                Tags[WhichWait] = 0;
                unsigned int uiRemain = RemainIn;
                unsigned int uiIn = uiRemain < InputSize ? uiRemain : InputSize;
                RemainIn = uiRemain - uiIn;
                ZStream.avail_in = uiIn;
                ZStream.next_in = (unsigned char*)pInputBufferA[WhichWait];
                WhichWait ^= 1;
            }
        } else if (RemainFetch) {
            unsigned int uiFetch = RemainFetch < InputSize ? RemainFetch : InputSize;
            unsigned __int64 uiRead = 0;
            eResult = arspSource->ReadAt(pInputBufferA[0], uiFetch, aStartOffset + arPos, uiRead);
            if (eResult == kNone) {
                ZStream.avail_in = uiFetch;
                ZStream.next_in = (unsigned char*)pInputBufferA[0];
                RemainFetch -= uiFetch;
                arPos += uiFetch;
            }
        }
    }
    return eResult;
}

}
}
}   // namespace f4m_141b7c8d0

// @f4 0x141b7cb40
namespace f4m_141b7cb40 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary500_141b7cb40(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x500) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x500);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_141b7cb40

// @f4 0x141b7ccb0
namespace f4m_141b7ccb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void simpleFree(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b7ccb0

// @f4 0x141b7ccf0
namespace f4m_141b7ccf0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0efd0(void*, uint32_t, int, int);
void FUN_141b0f450(void*, void*);

void FUN_141b7ccf0(void*, uint32_t value2, uint32_t value3)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0efd0(DAT_1438cc980, value2 * value3, 0, 0);
}
}   // namespace f4m_141b7ccf0

// @f4 0x141b7cd40
namespace f4m_141b7cd40 {
inline bool IsPathSeparator(char character)
{
    return character == '/' || character == '\\';
}

const char* FUN_141b7cd40(char* buffer, uint32_t bufferSize,
                        const char* path, const char* prefix)
{
    const char* relative = 0;
    const char* cursor = path;
    const size_t prefixLength = strlen(prefix);

    if (tolower(path[0]) == towlower(prefix[0]))
    {
        if (_strnicmp(path, prefix, prefixLength) == 0)
            relative = path;
    }
    else
    {
        int character = *cursor;
        while (character)
        {
            ++cursor;
            if (relative)
                return relative;
            if ((character == '/' || character == '\\') && prefixLength
                && _strnicmp(cursor, prefix, prefixLength - 1) == 0
                && IsPathSeparator(cursor[prefixLength - 1]))
            {
                relative = cursor;
            }
            character = *cursor;
        }
    }

    if (relative)
        return relative;

    strcpy_s(buffer, bufferSize, prefix);
    strcat_s(buffer, bufferSize, path);
    return buffer;
}
}   // namespace f4m_141b7cd40

// @f4 0x141b7ce50
namespace f4m_141b7ce50 {
void* FUN_14125a350(void*);
void FUN_141b7dc30(void*, void*, void*);

void FUN_141b7ce50(void* object, void* object2)
{
    FUN_141b7dc30(object, object2, FUN_14125a350(object));
}
}   // namespace f4m_141b7ce50

// @f4 0x141b7ce90
namespace f4m_141b7ce90 {
struct Node
{
    uint8_t unknown000[0xc];
    long refCount;
};

struct Wrapper
{
    Node* node;
    void* value;
};

Wrapper* FUN_141b7ce90(Wrapper* result, void* value, Node** source)
{
    result->node = *source;
    Node* node = *source;
    if (node != NULL)
    {
        long count = node->refCount;
        long expected;
        long newRef;
        long previous;
        do
        {
            expected = count;
            newRef = expected + 0x1000;
            previous = _InterlockedCompareExchange(&node->refCount, newRef, expected);
            count = previous;
        } while (previous != expected);
        result->value = value;
        return result;
    }
    result->value = value;
    return result;
}
}   // namespace f4m_141b7ce90

// @f4 0x141b7cee0
namespace f4m_141b7cee0 {
struct Cls_141b7cee0 {
    void** vtable;
    uint8_t unk08[4];
    volatile long refCount;
};

extern "C" void FUN_141b7cee0(Cls_141b7cee0** self)
{
    Cls_141b7cee0* obj = *self;
    if (obj == nullptr) {
        return;
    }
    long eax = obj->refCount;
    long r8d;
    long edx;
    do {
        edx = eax;
        r8d = eax - 0x1000;
        eax = _InterlockedCompareExchange(&obj->refCount, r8d, edx);
    } while (eax != edx);
    if ((r8d & 0xFFFFF000) != 0) {
        return;
    }
    void** vtbl = obj->vtable;
    typedef void (*Fn)(Cls_141b7cee0*, int);
    Fn fn = reinterpret_cast<Fn>(vtbl[0]);
    fn(obj, 1);
}
}   // namespace f4m_141b7cee0
