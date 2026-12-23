// src/f4staging/f4blk_141630000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14163d020
namespace f4m_14163d020 {
extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
void FUN_14161c520(void*, void*);
extern unsigned long DAT_145b02f18;
}

struct MonitorEntry {
    const char* name;
    uint32_t time;
    uint32_t pad;
};

struct MonitorStream {
    void* pad0;
    MonitorEntry* cur;
    void* pad10;
    MonitorEntry* end;
};

struct PhysicsStepListener {
    uint8_t pad0[0x10];
    uint32_t inlineCount;
    uint32_t pad14;
    void* inlineArr[30];
    void** extraArr;
    uint32_t extraCap;
    uint32_t pad114;
    uint32_t extraCount;
};

extern "C" void FUN_14163d020(PhysicsStepListener* self, int aiNumThreads, void* apTaskGraphOut) {
    (void)aiNumThreads; (void)apTaskGraphOut;
    MonitorStream* stream = (MonitorStream*)TlsGetValue(DAT_145b02f18);
    if (stream->cur < stream->end) {
        MonitorEntry* e = stream->cur;
        e->name = "TtGraphPhysicsStepListener-BeforeWholePhysicsUpdate";
        e->time = (uint32_t)__rdtsc();
        stream->cur = e + 1;
    }

    if (self->inlineCount != 0) {
        char buf[0x8000];
        void* aligned = (void*)(((uintptr_t)buf + 15) & ~(uintptr_t)15);
        for (uint32_t i = 0; i < self->inlineCount; ++i) {
            FUN_14161c520(self->inlineArr[i], aligned);
        }
        uint32_t extra = self->extraCount;
        for (uint32_t i = 0; i < extra; ++i) {
            FUN_14161c520(self->extraArr[i], aligned);
        }
    }

    if (stream->cur < stream->end) {
        MonitorEntry* e = stream->cur;
        e->name = "Et";
        e->time = (uint32_t)__rdtsc();
        stream->cur = e + 1;
    }
}
}   // namespace f4m_14163d020

// @f4 0x14163d140
namespace f4m_14163d140 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_14163d140();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_14163d140() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14163d140

// @f4 0x14163d1b0
namespace f4m_14163d1b0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300_14163d1b0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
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
}   // namespace f4m_14163d1b0

// @f4 0x14163d220
namespace f4m_14163d220 {
struct Page
{
    unsigned char data[0x1200];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1200 && page->next)
            where = page->next->data;
        return where;
    }

    Position* FUN_14163d220(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::FUN_14163d220(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_14163d220

// @f4 0x14163d290
namespace f4m_14163d290 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_14163d290();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_14163d290() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14163d290

// @f4 0x14163d300
namespace f4m_14163d300 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundaryB00(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0xb00) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xb00);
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
}   // namespace f4m_14163d300

// @f4 0x14163d370
namespace f4m_14163d370 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300_14163d370(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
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
}   // namespace f4m_14163d370

// @f4 0x14163d3e0
namespace f4m_14163d3e0 {
struct StreamChunk
{
    uint8_t payload[1024];
    uint8_t* nextPayload;
};

struct StreamIterator
{
    uint8_t* position;
    StreamChunk* chunk;

    StreamIterator(uint8_t* position, StreamChunk* chunk) : position(position), chunk(chunk) {}
    StreamIterator(const StreamIterator& other) : position(other.position), chunk(other.chunk) {}
};

struct ChunkStream
{
    size_t length;
    StreamChunk* firstChunk;
    StreamChunk* lastChunk;
    StreamChunk* writeChunk;
    size_t capacity;
    uint8_t* readPosition;
    uint8_t* writePosition;

    StreamIterator FUN_14163d3e0() const;
};

inline uint8_t* NextReadablePosition(uint8_t* position, StreamChunk* chunk)
{
    if (chunk && position >= chunk->payload + sizeof(chunk->payload))
    {
        uint8_t* next = chunk->nextPayload;
        if (next)
            position = next;
    }
    return position;
}

StreamIterator ChunkStream::FUN_14163d3e0() const
{
    uint8_t* end = writePosition;
    uint8_t* position = readPosition;
    return end == position
        ? StreamIterator(NextReadablePosition(position, writeChunk), 0)
        : StreamIterator(firstChunk ? end : 0, firstChunk);
}
}   // namespace f4m_14163d3e0

// @f4 0x14163d450
namespace f4m_14163d450 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary500(const uintptr_t* fields, uint64_t* result) {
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
}   // namespace f4m_14163d450

// @f4 0x14163d4c0
namespace f4m_14163d4c0 {
struct _Page_14163d4c0 {
    uint64_t items[0x280];
    _Page_14163d4c0* next;
};

struct _Iter_14163d4c0 {
    uint64_t* cur;
    _Page_14163d4c0* page;
    _Iter_14163d4c0(uint64_t* c, _Page_14163d4c0* p) : cur(c), page(p) {}
};

struct _ChunkQ_14163d4c0 {
    uint64_t alloc;
    _Page_14163d4c0* head;
    _Page_14163d4c0** tailNext;
    _Page_14163d4c0* tail;
    _Page_14163d4c0* freeList;
    uint64_t* tailEnd;
    uint64_t* headPtr;

    uint64_t* EndPtr() const {
        uint64_t* e = tailEnd;
        if (tail && e >= tail->items + 0x280 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _Iter_14163d4c0 Begin_14163d4c0() const;
};

// Returns the start iterator of a chunked pointer queue, stepping across full pages.
// src: reasoned name
_Iter_14163d4c0 _ChunkQ_14163d4c0::Begin_14163d4c0() const {
    return (headPtr == tailEnd)
        ? _Iter_14163d4c0(EndPtr(), NULL)
        : _Iter_14163d4c0(head ? headPtr : NULL, head);
}
}   // namespace f4m_14163d4c0

// @f4 0x14163d530
namespace f4m_14163d530 {
struct Page_14163d530
{
    uint8_t unk000[0xE00];
    void**  overflow; // 0xE00
};

struct Position_14163d530
{
    Position_14163d530(void** item, void* owner) : item(item), owner(owner) {}

    void** item;  // 0x00
    void*  owner; // 0x08
};

struct Container_14163d530
{
    Position_14163d530 FUN_14163d530();
    void** Start()
    {
        void** item = first;
        if (page && item >= reinterpret_cast<void**>(&page->overflow) && page->overflow)
        {
            item = page->overflow;
        }
        return item;
    }

    uint64_t        unk00;
    void*           owner;  // 0x08
    uint64_t        unk10;
    Page_14163d530* page;   // 0x18
    uint64_t        unk20;
    void**          first;  // 0x28
    void**          last;   // 0x30
};

// Returns the position after the last item; for an empty container that is the start of the storage in use.
Position_14163d530 Container_14163d530::FUN_14163d530()
{
    return last == first ? Position_14163d530(Start(), NULL) : Position_14163d530(owner ? last : NULL, owner);
}
}   // namespace f4m_14163d530

// @f4 0x14163d5a0
namespace f4m_14163d5a0 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_14163d5a0();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_14163d5a0() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14163d5a0

// @f4 0x14163d610
namespace f4m_14163d610 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair FUN_14163d610();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::FUN_14163d610() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14163d610

// @f4 0x14163d680
namespace f4m_14163d680 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_14163d680(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_14163d680

// @f4 0x14163d6f0
namespace f4m_14163d6f0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary900(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x900) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x900);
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
}   // namespace f4m_14163d6f0

// @f4 0x14163d760
namespace f4m_14163d760 {
struct Entry;
struct EntryPage
{
    unsigned char payload[0x300];
    Entry* next;
};

struct EntryIterator
{
    Entry* entry;
    const void* owner;

    EntryIterator(Entry* current, const void* container)
        : entry(current), owner(container)
    {}
};

struct EntryRange
{
    void* pagePool;
    const void* owner;
    EntryPage* firstPage;
    EntryPage* lastPage;
    Entry* firstEntry;
    Entry* boundary;
    Entry* current;
};

inline Entry* NormalizeBoundary(Entry* entry, const EntryPage* page)
{
    if (page && entry >= static_cast<const void*>(&page->next))
    {
        Entry* continuation = page->next;
        if (continuation)
            entry = continuation;
    }
    return entry;
}

struct EntryCursor
{
    EntryRange range;

    EntryIterator FUN_14163d760() const;
};

EntryIterator EntryCursor::FUN_14163d760() const
{
    Entry* current = range.current;
    Entry* boundary = range.boundary;
    return current == boundary
        ? EntryIterator(NormalizeBoundary(boundary, range.lastPage), 0)
        : EntryIterator(range.owner ? current : 0, range.owner);
}
}   // namespace f4m_14163d760

// @f4 0x14163d7d0
namespace f4m_14163d7d0 {
struct ChunkOwner;

// A 0x200-byte chunk followed by the link to the next chunk.
struct Chunk
{
    uint8_t bytes[0x200];
    uint8_t* next;  // 0x200
};

// Position in a chunked buffer: the byte pointer and the owner it walks.
struct ChunkPosition
{
    uint8_t* pointer;
    ChunkOwner* owner;  // 0x08

    ChunkPosition(uint8_t* p, ChunkOwner* o) : pointer(p), owner(o) {}
};

// Reader over a chunked buffer.
struct ChunkReader
{
    void* vtable;
    ChunkOwner* owner;  // 0x08
    uint8_t pad10[8];
    Chunk* chunk;       // 0x18
    uint8_t pad20[8];
    uint8_t* cursor;    // 0x28
    uint8_t* end;       // 0x30

    // The cursor, moved on to the next chunk when it sits at the end of a full one.
    uint8_t* ReadPointer() const
    {
        uint8_t* pointer = cursor;
        if (chunk && pointer >= reinterpret_cast<uint8_t*>(&chunk->next) && chunk->next)
            pointer = chunk->next;
        return pointer;
    }

    ChunkPosition FUN_14163d7d0() const;
};

// Current read position: at the end of a full chunk it moves on to the next chunk.
ChunkPosition ChunkReader::FUN_14163d7d0() const
{
    return end == cursor ? ChunkPosition(ReadPointer(), 0) : ChunkPosition(owner ? end : 0, owner);
}
}   // namespace f4m_14163d7d0

// @f4 0x14163d880
namespace f4m_14163d880 {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSMovementDataChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14163d880

// @f4 0x14163d8b0
namespace f4m_14163d8b0 {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSSubGraphActivationUpdatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14163d8b0

// @f4 0x14163d8e0
namespace f4m_14163d8e0 {
struct BSTEventSinkBSTransformDeltaEvent;  // BSTEventSink<BSTransformDeltaEvent>

// BSTArray<BSTEventSink<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTransformDeltaEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14163d8e0

// @f4 0x14163d910
namespace f4m_14163d910 {
struct BShkNonTransformController;  // BShkNonTransformController

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BShkNonTransformControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14163d910

// @f4 0x14163d940
namespace f4m_14163d940 {
// FUN_14163d940: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14163d940 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

struct SmallArray_14163d940 {
    void FUN_14163d940(bool a_freeMemory);

    SmallArrayAllocator_14163d940 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_14163d940::FUN_14163d940(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_14163d940

// @f4 0x14163d980
namespace f4m_14163d980 {
struct BSBoneLODSetting;  // BSBoneLODSetting

// BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>
struct BSBoneLODSettingArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSBoneLODSettingArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14163d980

// @f4 0x14163d9b0
namespace f4m_14163d9b0 {
struct BShkbAnimationGraph_DeferredMove;  // BShkbAnimationGraph::DeferredMove

// BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
struct BShkbAnimationGraph_DeferredMoveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BShkbAnimationGraph_DeferredMoveArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14163d9b0

// @f4 0x14163d9e0
namespace f4m_14163d9e0 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

struct Elem_14163d9e0
{
    uint64_t pad00;
    BSFixedString_FUN_141b41e60 name;
    uint64_t pad10;
};

struct SmallArray_14163d9e0
{
    uint32_t flags;
    uint32_t pad04;
    Elem_14163d9e0* storage;
    char pad10[0x20 - 0x10];
    uint32_t size;

    void FUN_141b11be0() throw();
    void FUN_14163d9e0(bool freeMemory) throw();
};

void SmallArray_14163d9e0::FUN_14163d9e0(bool freeMemory) throw()
{
    uint32_t local = flags >> 31;
    Elem_14163d9e0* first = local ? (Elem_14163d9e0*)&storage : storage;
    if (first)
    {
        uint32_t count = size;
        Elem_14163d9e0* it = local ? (Elem_14163d9e0*)&storage : storage;
        for (uint32_t i = 0; i < count; ++i)
            it[i].name.~BSFixedString_FUN_141b41e60();
        if (freeMemory)
            FUN_141b11be0();
        size = 0;
    }
}
}   // namespace f4m_14163d9e0

// @f4 0x14163da70
namespace f4m_14163da70 {
void FUN_141b41e60(uint64_t);
void FUN_141b114b0(uint64_t);

void FUN_14163da70(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = *(int64_t *)(argument1 + 8) + 0x28;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        FUN_141b41e60((uint64_t)(value1 + -0x10));
        FUN_141b41e60((uint64_t)(value1 + -0x20));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b114b0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_14163da70

// @f4 0x14163db00
namespace f4m_14163db00 {
void FUN_141b41e60(uint64_t);
void FUN_141b114b0(uint64_t);

void FUN_14163db00(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 0x18;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b114b0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_14163db00

// @f4 0x14163db80
namespace f4m_14163db80 {
struct ScrapHeap;

struct FixedString
{
    const char* text;
};

struct NamedEntry
{
    FixedString name;
    void* value;
};

struct NamedEntryArray;
void FUN_141b41e60(FixedString* string);
void FUN_141b114b0(NamedEntryArray* array);

struct NamedEntryArray
{
    ScrapHeap* heap;
    NamedEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void FUN_14163db80(bool releaseStorage);
};

void NamedEntryArray::FUN_14163db80(bool releaseStorage)
{
    NamedEntry* entry = entries;
    if (entry)
    {
        const uint32_t entryCount = count;
        if (entryCount)
        {
            size_t remaining = entryCount;
            do
            {
                FUN_141b41e60(&entry->name);
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
            FUN_141b114b0(this);
        count = 0;
    }
}
}   // namespace f4m_14163db80

// @f4 0x14163dbf0
namespace f4m_14163dbf0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14163dbf0(bool enable);
};

void NiCamera::FUN_14163dbf0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14163dbf0

// @f4 0x14163dc20
namespace f4m_14163dc20 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_14163dc20(RefCountedArray* array, bool freeMemory)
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
}   // namespace f4m_14163dc20

// @f4 0x14163dca0
namespace f4m_14163dca0 {
// hkRefPtr base: Havok ref-counted pointer wrapper  // src: PDB 1.10.155
struct hkRefPtrBase
{
    void* pPtr;                             // 0x00
    union
    {
        long m_memSizeAndRefCount;  // 0x08
        struct
        {
            unsigned short m_referenceCount; // 0x08
            unsigned short m_memSize;        // 0x0a
        };
    };
};

// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    SmallArrayBuffer Buffer;
};

// BSTSmallArrayHeapAllocator<8>  // src: PDB 1.10.155
struct BSTSmallArrayHeapAllocator_8
{
    SmallArrayCore Core;
};

// BSTArray<hkRefPtr<hkbEventPayload>,BSTSmallArrayHeapAllocator<8>>  // src: PDB 1.10.155
struct BSTArray_hkRefPtr_hkbEventPayload : BSTSmallArrayHeapAllocator_8, BSTArrayBase
{
};

// BSTSmallArrayHeapAllocatorCore::Deallocate  // src: PDB 1.10.155
extern "C" void FUN_141b11be0(void* self);

// BSTArray<hkRefPtr<hkbEventPayload>,BSTSmallArrayHeapAllocator<8> >::Clear  // src: PDB 1.10.155
void FUN_14163dca0(BSTArray_hkRefPtr_hkbEventPayload* this_, bool abFreeMemory)
{
    SmallArrayBuffer* p_Buffer = &this_->Core.Buffer;
    unsigned int uiUsingInternalBuffer = this_->Core.uiUsingInternalBuffer;
    void* pExternal = &this_->Core.Buffer;
    if (this_->Core.uiUsingInternalBuffer == 0)
        pExternal = p_Buffer->pExternal;
    if (pExternal != nullptr)
    {
        unsigned int iSize = this_->size;
        if (uiUsingInternalBuffer == 0)
            p_Buffer = (SmallArrayBuffer*)p_Buffer->pExternal;
        if (iSize != 0)
        {
            __int64 i = iSize;
            do
            {
                hkRefPtrBase* pRef = (hkRefPtrBase*)p_Buffer->pExternal;
                if (pRef != nullptr && pRef->m_memSize != 0)
                {
                    long previous;
                    long updated;
                    do
                    {
                        previous = pRef->m_memSizeAndRefCount;
                        updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
                    } while (_InterlockedCompareExchange(&pRef->m_memSizeAndRefCount, updated, previous) != previous);
                    if ((unsigned short)updated == 0)
                        ((void(__fastcall**)(hkRefPtrBase*))pRef->pPtr)[3](pRef);
                }
                p_Buffer->pExternal = nullptr;
                ++p_Buffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            FUN_141b11be0(this_);
        this_->size = 0;
    }
}
}   // namespace f4m_14163dca0

// @f4 0x14163dd70
namespace f4m_14163dd70 {
struct RefBase_14163dd70 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_14163dd70 {
    RefBase_14163dd70* obj;
};
struct Elem16_14163dd70 {
    RefBase_14163dd70* obj;
    uint64_t unk08;
};

struct ScrapArr_14163dd70 {
    Elem16_14163dd70* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_14163dd70(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_14163dd70::FUN_14163dd70(bool freeMem) {
    Elem16_14163dd70* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_14163dd70

// @f4 0x14163ddf0
namespace f4m_14163ddf0 {
struct QueueBlock {
    void* items[32];
    QueueBlock* next;
};

struct BlockQueue {
    void* allocator;
    QueueBlock* head;
    QueueBlock** tail;
    QueueBlock* writeBlock;
    QueueBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;

    void FUN_141b138c0(QueueBlock* block);

    void RecycleBlock(QueueBlock*& block, bool freeMemory)
    {
        if (freeMemory) {
            FUN_141b138c0(block);
        } else {
            block->next = freeBlocks;
            freeBlocks = block;
        }
    }

    void PopHeadBlock(bool freeMemory)
    {
        QueueBlock* next = head->next;
        if (head == writeBlock) {
            writeCursor = 0;
            readCursor = 0;
            tail = &head;
            writeBlock = 0;
        } else {
            readCursor = reinterpret_cast<void**>(next);
        }
        RecycleBlock(head, freeMemory);
        head = next;
    }

    void PopFront(bool freeMemory)
    {
        QueueBlock* block = head;
        ++readCursor;
        if (readCursor >= block->items + 32)
            PopHeadBlock(freeMemory);
        --count;
    }

    void FUN_14163ddf0(bool freeMemory);
};

// Empties the queue: pops every queued item, releases the remaining blocks, resets the cursors and, when asked,
// returns the spare blocks to the allocator.
void BlockQueue::FUN_14163ddf0(bool freeMemory)
{
    while (count)
        PopFront(freeMemory);
    while (head)
        PopHeadBlock(freeMemory);
    writeBlock = 0;
    writeCursor = 0;
    readCursor = 0;
    tail = &head;
    if (freeMemory) {
        while (freeBlocks) {
            QueueBlock* next = freeBlocks->next;
            FUN_141b138c0(freeBlocks);
            freeBlocks = next;
        }
    }
}
}   // namespace f4m_14163ddf0

// @f4 0x14163df40
namespace f4m_14163df40 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_14163df40 {
    uint64_t a;
    uint64_t b;
    ~Item_14163df40() {
        FUN_141b41e60(this);
    }
};

struct Page_14163df40 {
    Item_14163df40 items[32];
    Page_14163df40* next;
};

struct ChunkQueue_14163df40 {
    uint64_t unk00;
    Page_14163df40* head;
    Page_14163df40** tailNext;
    Page_14163df40* tail;
    Page_14163df40* freeList;
    Item_14163df40* headPtr;
    Item_14163df40* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163df40* cur, Page_14163df40* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string entries and optionally releases active and free-list pages.
// src: reasoned name
void ChunkQueue_14163df40::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163df40();
        Page_14163df40* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_14163df40* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163df40
