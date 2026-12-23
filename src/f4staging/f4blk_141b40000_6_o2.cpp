// src/f4staging/f4blk_141b40000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x141b46080
namespace f4m_141b46080 {
extern "C" void* FUN_141b466f0(void* self);

struct FUN_141b46080_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};

extern "C" uint32_t FUN_141b46080(FUN_141b46080_Struct* self, uint64_t value, uint64_t extra)
{
    void* slot = FUN_141b466f0(self);
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = value;
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(slot) + 8) = extra;
    }
    return self->unk38 - 1;
}
}   // namespace f4m_141b46080

// @f4 0x141b460c0
namespace f4m_141b460c0 {
// A two-pointer entry returned by the lookup below.
struct PairEntry
{
    void* first;
    void* second;
};

// The container: an entry count sits at 0x38.
class EntryTable
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    int count;
};

void* FUN_141b466f0(EntryTable* self, void* first, void* second);

// src: reasoned name (reserves an entry and stores the pair in it, then reports
// how many entries are left).
int FUN_141b460c0(EntryTable* self, void* first, void* second)
{
    PairEntry* entry = (PairEntry*)FUN_141b466f0(self, first, second);
    if (entry)
    {
        entry->first = first;
        entry->second = second;
    }
    return self->count - 1;
}
}   // namespace f4m_141b460c0

// @f4 0x141b46170
namespace f4m_141b46170 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_141b46170(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141b46170

// @f4 0x141b46220
namespace f4m_141b46220 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_141b46220(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_141b46220

// @f4 0x141b463a0
namespace f4m_141b463a0 {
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

    CursorPair FUN_141b463a0();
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

CursorPair CursorRange::FUN_141b463a0() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_141b463a0

// @f4 0x141b46410
namespace f4m_141b46410 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_141b46410(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_141b46410

// @f4 0x141b46560
namespace f4m_141b46560 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b138c0(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSTTuple<char*,unsigned___int64> (16 bytes, read from the page size).  src: reasoned
struct BSTTupleCharUInt64Item {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleCharUInt64Item, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSTTupleCharUInt64Item*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            FUN_141b138c0(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_141b46560

// @f4 0x141b46670
namespace f4m_141b46670 {
struct QueueBlock
{
    uint8_t payload[0x200];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BlockQueue
{
    QueueBlockPool* pool;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* recycled;
    QueueBlock* writeBlock;
    QueueBlock* readBlock;
};

void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);

void FUN_141b46670(BlockQueue* queue, bool releaseBlock)
{
    QueueBlock*& head = queue->head;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->tail)
    {
        queue->tailLink = &head;
        queue->writeBlock = 0;
        queue->readBlock = 0;
        queue->tail = 0;
    }
    else
    {
        queue->readBlock = next;
    }

    if (releaseBlock)
    {
        FUN_141b138c0(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->recycled;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->recycled = removed;
    }
}
}   // namespace f4m_141b46670

// @f4 0x141b466f0
namespace f4m_141b466f0 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_141b466f0(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_141b466f0

// @f4 0x141b468b0
namespace f4m_141b468b0 {
// A scratch allocation handed out by the memory manager.  // src: PDB 1.10.155
struct AutoScrapBuffer
{
	char* pPtr;
};

extern "C"
{
	void FUN_141b0ecc0(AutoScrapBuffer* buffer, size_t size, size_t alignment);
	void FUN_141b0ed40(AutoScrapBuffer* buffer);
	void FUN_141b46bc0(char* dst, const char* src, size_t count, unsigned int flags);
	int FUN_141b46cf0(const char* first, const char* second, unsigned int flags);
}

namespace WildCard
{
	bool MatchAny(const char* apString, const char* apPattern, unsigned int aFlags)  // src: PC_PDB_2019 0x141b468b0
	{
		bool matched = false;
		size_t patternLength = strlen(apPattern) + 1;
		AutoScrapBuffer buffer;
		FUN_141b0ecc0(&buffer, patternLength, 8);
		char* accumulated = buffer.pPtr;
		*accumulated = 0;
		unsigned int accumulatedLength = 0;

		while (apPattern != nullptr)
		{
			char ch = *apPattern;
			if (ch == 0 || matched)
				break;

			if (ch == '|')
			{
				size_t stringLength = strlen(apString) + 1;
				size_t bufferLength = strlen(accumulated) + 1;
				AutoScrapBuffer combined;
				FUN_141b0ecc0(&combined, stringLength + bufferLength, 8);
				char* first = combined.pPtr;
				char* second = first + stringLength;
				FUN_141b46bc0(first, apString, stringLength, aFlags);
				FUN_141b46bc0(second, accumulated, bufferLength, aFlags);
				matched = FUN_141b46cf0(first, second, aFlags) == 1;
				FUN_141b0ed40(&combined);
				*accumulated = 0;
				accumulatedLength = 0;
				++apPattern;
			}
			else
			{
				accumulated[accumulatedLength++] = ch;
				++apPattern;
				accumulated[accumulatedLength] = 0;
				if (*apPattern == 0)
				{
					size_t stringLength = strlen(apString) + 1;
					size_t bufferLength = strlen(accumulated) + 1;
					AutoScrapBuffer combined;
					FUN_141b0ecc0(&combined, stringLength + bufferLength, 8);
					char* first = combined.pPtr;
					char* second = first + stringLength;
					FUN_141b46bc0(first, apString, stringLength, aFlags);
					FUN_141b46bc0(second, accumulated, bufferLength, aFlags);
					matched = FUN_141b46cf0(first, second, aFlags) == 1;
					FUN_141b0ed40(&combined);
				}
			}
		}
		FUN_141b0ed40(&buffer);
		return matched;
	}
}
}   // namespace f4m_141b468b0

// @f4 0x141b46bc0
namespace f4m_141b46bc0 {
namespace WildCard { void MakeString(char * apDest, char const * apSrc, unsigned __int64 auiBufferLength, unsigned int aFlags); }

// src: PC_PDB_2019 0x141b46bc0
void WildCard::MakeString(char * apDest, char const * apSrc, unsigned __int64 auiBufferLength, unsigned int aFlags)
{
    char * a2 = (char *)apSrc;
    struct { char *v; } w_v1;
    char v2;
    char home_20;
    char s308 [256];
    char s208 [256];
    char s108 [256];

    if ((aFlags & 8) != 0) {
        v2 = *a2;
        while ((v2 != '\0' && (v2 == ' '))) {
            w_v1.v = a2 + 1;
            a2 = a2 + 1;
            v2 = *w_v1.v;
        }
    }
    if ((aFlags & 6) != 0) {
        _splitpath_s(a2,&home_20,3,s208,0x100,s108,0x100,s308,0x100);
        if ((aFlags & 2) == 0) {
            home_20 = '\0';
            s208[0] = '\0';
        }
        if ((aFlags & 4) == 0) {
            s308[0] = '\0';
        }
        _makepath_s(apDest,auiBufferLength,&home_20,s208,s108,s308);
    }
    else {
        strcpy_s(apDest,auiBufferLength,a2);
    }
    if ((aFlags & 1) == 0) {
        _strlwr_s(apDest,auiBufferLength);
    }
    return;
}
}   // namespace f4m_141b46bc0

// @f4 0x141b46cf0
namespace f4m_141b46cf0 {
enum PatternResult { NoMatch, Matched, Exhausted };

PatternResult FUN_141b46cf0(const char* text, const char* pattern, unsigned flags)
{
    char token = *pattern++;
    if (!token)
        return *text ? NoMatch : Matched;
    if (token == '?') {
        return text ? FUN_141b46cf0(text + 1, pattern, flags) : NoMatch;
    }
    if (token == '*') {
        if (!*pattern)
            return Matched;
        while (*text) {
            PatternResult result = FUN_141b46cf0(text, pattern, flags);
            if (result != NoMatch)
                return result;
            ++text;
        }
        return Exhausted;
    }
    if (token == '[') {
        const char current = *text;
        if (!current)
            return NoMatch;
        const bool negate = *pattern == '^';
        if (negate)
            ++pattern;
        const char* end = pattern;
        bool escaped = false;
        while (*end) {
            if (escaped)
                escaped = false;
            else if (*end == '\\')
                escaped = true;
            else if (*end == ']')
                break;
            ++end;
        }
        if (*end != ']')
            return NoMatch;

        char first = 0;
        escaped = *pattern == '-';
        while (pattern < end) {
            if ((flags & 0x10) && !escaped && *pattern == '\\') {
                escaped = true;
            } else if (!escaped && *pattern == '-') {
                first = pattern[-1];
            } else {
                if (pattern[1] != '-') {
                    if (!first)
                        first = *pattern;
                    for (; first <= *pattern; ++first) {
                        if (first == current) {
                            return !negate ? FUN_141b46cf0(text + 1, end + 1, flags) : NoMatch;
                        }
                    }
                }
                escaped = false;
                first = 0;
            }
            ++pattern;
        }
        return negate ? FUN_141b46cf0(text + 1, end + 1, flags) : NoMatch;
    }
    if ((flags & 0x10) && token == '\\') {
        token = *pattern++;
        if (!token)
            return NoMatch;
    }
    return token == *text ? FUN_141b46cf0(text + 1, pattern, flags) : NoMatch;
}
}   // namespace f4m_141b46cf0

// @f4 0x141b46f50
namespace f4m_141b46f50 {
struct Packed_141b46f50
{
    uint32_t flags;         // 0x00

    Packed_141b46f50* FUN_141b46f50(void* a, uint32_t b, uint32_t c, uint8_t hi, void* d, uint8_t lo);
};

uint32_t FUN_141b47670(Packed_141b46f50* self, void* a, uint32_t b, uint32_t c, void* d);

Packed_141b46f50* Packed_141b46f50::FUN_141b46f50(void* a, uint32_t b, uint32_t c, uint8_t hi, void* d, uint8_t lo)
{
    flags = ((hi << 1) | lo) << 30;
    uint32_t value = FUN_141b47670(this, a, b, c, d);
    flags = (flags & 0x80000000) | value;
    return this;
}
}   // namespace f4m_141b46f50

// @f4 0x141b46fa0
namespace f4m_141b46fa0 {
void FUN_141b47d60();

void FUN_141b46fa0(void)
{
    FUN_141b47d60();
    return;
}
}   // namespace f4m_141b46fa0

// @f4 0x141b46fb0
namespace f4m_141b46fb0 {
extern void* DAT_145be7d98;

void FUN_141b46fb0(void* rcx)
{
    DAT_145be7d98 = rcx;
}
}   // namespace f4m_141b46fb0

// @f4 0x141b46fc0
namespace f4m_141b46fc0 {
// The process-wide critical section.  src: reasoned name
extern "C" char DAT_145be7da0[];

// The installed dispatch handler, if any.  src: reasoned name
extern "C" bool (*DAT_145be7d98)(void* self, uint32_t first, uint32_t second);

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lock);

// Runs the installed handler under the process lock; the default is success.
// src: reasoned name
bool Dispatch(void* self, uint32_t first, uint32_t second)
{
    EnterCriticalSection(DAT_145be7da0);

    bool handled;
    if (DAT_145be7d98 != NULL)
        handled = DAT_145be7d98(self, first, second);
    else
        handled = true;

    LeaveCriticalSection(DAT_145be7da0);
    return handled;
}
}   // namespace f4m_141b46fc0
