// src/f4staging/f4blk_141b80000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <windows.h>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x141b8e020
namespace f4m_141b8e020 {
extern "C" void* DAT_142e14168;
extern "C" void* DAT_142e134d8;
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b8e020 {
    void* vtable;
    uint8_t unk08[8];
    void* unk10;
};

struct RefCounted_141b8e020 {
    volatile long refCount;
    uint8_t unk04[0xc];
};

extern "C" void FUN_141b8e020(Cls_141b8e020* self)
{
    RefCounted_141b8e020* rbx = static_cast<RefCounted_141b8e020*>(self->unk10);
    self->vtable = &DAT_142e14168;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            FUN_141b41e60(reinterpret_cast<uint8_t*>(rbx) + 0x10);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
            self->vtable = &DAT_142e134d8;
            return;
        }
    }
    self->vtable = &DAT_142e134d8;
}
}   // namespace f4m_141b8e020

// @f4 0x141b8e0b0
namespace f4m_141b8e0b0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14016f830 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" RefCounted_14016f830** FUN_141b8e0b0(RefCounted_14016f830** self, RefCounted_14016f830** src)
{
    RefCounted_14016f830* incoming = *src;
    RefCounted_14016f830* current = *self;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *self = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                FUN_141b41e60(reinterpret_cast<uint8_t*>(current) + 0x10);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, current, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_141b8e0b0

// @f4 0x141b8e150
namespace f4m_141b8e150 {
void FUN_141b8e0b0(void*, void*);

bool FUN_141b8e150(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b8e0b0(*(void**)apArg1, apArg3);
    return true;
}
}   // namespace f4m_141b8e150

// @f4 0x141b8e170
namespace f4m_141b8e170 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*, int);

Object* FUN_141b8e170(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m10;
    apArg1->m18 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            FUN_141b41e60(&value->m10, apArg2);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b8e170

// @f4 0x141b8e220
namespace f4m_141b8e220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void* FUN_141b8e220(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 0x10);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b8e220

// @f4 0x141b8e280
namespace f4m_141b8e280 {
extern "C" {

extern const void* const DAT_142e140f8[];
extern const void* const DAT_142c5bb68[];
extern void DAT_141b8e8e0();
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern void (*DAT_142c5bb78)(void* object);

void FUN_141b41e60(void** field);
void FUN_141b8d730(void* subobject, void (*callback)(), bool flag);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, void* object, int mode);

}

struct Object_141b8e280
{
    const void* const* vtable;            
    uint8_t unk08;                        
    uint64_t unk10;                       
    void* unk18;                          
    uint64_t unk20;                       
    uint64_t unk28;                       
    uint64_t unk30;                       
    uint64_t unk38;                       
    uint64_t unk40;                       
    void* unk48;                          
};

Object_141b8e280* FUN_141b8e280(Object_141b8e280* object, uint32_t flags)
{
    object->vtable = DAT_142e140f8;
    FUN_141b41e60(&object->unk48);
    FUN_141b8d730(&object->unk18, DAT_141b8e8e0, true);
    object->vtable = DAT_142c5bb68;
    if (object->unk08)
        DAT_142c5bb78(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141b8e280

// @f4 0x141b8e320
namespace f4m_141b8e320 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSResource {
    class MemoryFileStream;
}

void FUN_141b8e020(BSResource::MemoryFileStream* object);  // BSResource::MemoryFileStream's destructor

// src: RTTI (slot 0 of BSResource::MemoryFileStream's vtable, .?AVMemoryFileStream@BSResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::MemoryFileStream* object, unsigned int flags)
{
    FUN_141b8e020(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b8e320

// @f4 0x141b8e390
namespace f4m_141b8e390 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141b8e390(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141b8e390

// @f4 0x141b8e410
namespace f4m_141b8e410 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141b8e410(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141b8e410

// @f4 0x141b8e540
namespace f4m_141b8e540 {
namespace BSResource {
    class MemoryFileStream;
}

// src: RTTI (slot 2 of BSResource::MemoryFileStream's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141b8e540(BSResource::MemoryFileStream* object)
{
}
}   // namespace f4m_141b8e540

// @f4 0x141b8e550
namespace f4m_141b8e550 {
template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileStream;
class AsyncStream;

// DoCreateAsync is unsupported for this stream or location.
ErrorCode FUN_141b8e550(const MemoryFileStream*, BSTSmartPointer<AsyncStream>&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b8e550

// @f4 0x141b8e560
namespace f4m_141b8e560 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileStream;
class Info;

// DoGetInfo is unsupported for this stream or location.
ErrorCode FUN_141b8e560(MemoryFileStream*, Info&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b8e560

// @f4 0x141b8e570
namespace f4m_141b8e570 {
void FUN_141b41ed0(void* target, void* source);

struct Inner_141b8e570 {
    char unk00[0x10];
    char part[8];  // 10
};

struct Object_141b8e570 {
    void* unk00;            // 00
    void* unk08;            // 08
    Inner_141b8e570* inner; // 10
};

// src: reasoned; FUN_141b41ed0 into the target from the inner +0x10 part; returns true (a visitor). Name unknown.
bool FUN_141b8e570(const Object_141b8e570* object, void* target)
{
    FUN_141b41ed0(target, object->inner->part);
    return true;
}
}   // namespace f4m_141b8e570

// @f4 0x141b8e590
namespace f4m_141b8e590 {
namespace BSResource
{
// src: RTTI
class MemoryFileStream
{
public:
    int32_t FUN_141b8e590();

    uint8_t unk00[0x18];
    void*   data; // 0x18
};
}

// Virtual slot 1: detaches the data. Always succeeds (0).
int32_t BSResource::MemoryFileStream::FUN_141b8e590()
{
    data = NULL;
    return 0;
}
}   // namespace f4m_141b8e590

// @f4 0x141b8e5a0
namespace f4m_141b8e5a0 {
struct Buffer
{
    uint8_t unknown000[0x8];
    size_t capacity;
    uint8_t unknown010[0x8];
    uint8_t unknown018[1];
};

struct Object
{
    uint8_t unknown000[0x10];
    Buffer* buffer;
    size_t position;
};

int FUN_141b8e5a0(Object* object, void* destination, size_t count, size_t* bytesRead)
{
    size_t position = object->position;
    size_t end = position + count;
    Buffer* buffer = object->buffer;
    if (end > buffer->capacity)
        end = buffer->capacity;
    size_t copied = end - position;
    if (copied != 0)
        memcpy_s(destination, copied, &buffer->unknown018[position], copied);
    object->position = end;
    *bytesRead = copied;
    return 0;
}
}   // namespace f4m_141b8e5a0

// @f4 0x141b8e610
namespace f4m_141b8e610 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_141b8e610_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" int FUN_141b8e610(FUN_141b8e610_Struct* self, void* dest, uint64_t offset, uint64_t count, uint64_t* out)
{
    uint64_t total = offset + count;
    uint8_t* base = reinterpret_cast<uint8_t*>(self->unk10);
    void* destPtr = dest;
    uint64_t limit = *reinterpret_cast<uint64_t*>(base + 8);
    if (total > limit) {
        total = limit;
    }
    uint64_t size = total - count;
    if (size != 0) {
        count += 0x18;
        memcpy_s(destPtr, size, base + count, size);
    }
    *out = size;
    return 0;
}
}   // namespace f4m_141b8e610

// @f4 0x141b8e660
namespace f4m_141b8e660 {
// src: RTTI (BSResource::MemoryFileStream). Virtual slot 9 (seek): moves the position relative to the start (0),
// the current position (1) or the end (2) of the memory block, clamped to [0, size]; reports the new position and
// succeeds (0).

namespace BSResource {

struct MemoryBlock141b8e660
{
    void* data;     // 00
    int64_t size;   // 08
};

// src: RTTI (BSResource::MemoryFileStream)
class MemoryFileStream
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
    virtual uint32_t DoSeek(int64_t offset, uint32_t origin, uint64_t* newPosition);   // slot 9

    char unk08[0x10 - 0x08];
    MemoryBlock141b8e660* block;   // 10
    int64_t position;              // 18
};

uint32_t MemoryFileStream::DoSeek(int64_t offset, uint32_t origin, uint64_t* newPosition)
{
    int64_t target = position;
    int64_t size = block->size;
    switch (origin) {
    case 0:
        target = offset;
        break;
    case 1:
        target += offset;
        break;
    case 2:
        target = size + offset;
        break;
    }
    if (target < 0)
        target = 0;
    else if (target >= size)
        target = size;
    position = target;
    *newPosition = target;
    return 0;
}

}   // BSResource
}   // namespace f4m_141b8e660

// @f4 0x141b8e6b0
namespace f4m_141b8e6b0 {
namespace BSResource {
enum class ErrorCode : uint32_t { kNotExist = 1, kUnsupported = 8 };
class MemoryFileStream;

// DoWrite is unsupported for this stream or location.
ErrorCode FUN_141b8e6b0(const MemoryFileStream*, const void*, uint64_t, uint64_t&)
{
    return ErrorCode::kUnsupported;
}
}
}   // namespace f4m_141b8e6b0

// @f4 0x141b8e6c0
namespace f4m_141b8e6c0 {
struct Obj20 {
    uint8_t unk00[0x20];
    void* ptr20;
};

struct Outer08 {
    uint8_t unk00[8];
    Obj20 sub08;
};

extern void FUN_141b10740(uint32_t* out, void* a2, uint32_t c, uint32_t zero);
extern uint8_t* FUN_141b8e730(Obj20* self, void* ptr20, uint32_t val, void* a2);
extern void FUN_141b8e0b0(void* a3, void* sub);

bool lookup_and_copy_08(Outer08* self, void* a2, void* a3) {
    Obj20* sub = &self->sub08;
    uint32_t local;
    FUN_141b10740(&local, a2, 0xc, 0);
    uint8_t* found = FUN_141b8e730(sub, sub->ptr20, local, a2);
    bool ok = (found != nullptr);
    if (ok) {
        FUN_141b8e0b0(a3, found + 0x10);
    }
    return ok;
}
}   // namespace f4m_141b8e6c0

// @f4 0x141b8e730
namespace f4m_141b8e730 {
// 12-byte key: a 64-bit id stored as two dwords, then a 32-bit part.
struct TripleKey {
    uint32_t low;
    uint32_t high;
    uint32_t extra;

    uint64_t GetID() const { return (static_cast<uint64_t>(high) << 32) | low; }
    bool operator==(const TripleKey& other) const { return (GetID() == other.GetID()) & (extra == other.extra); }
};

struct TripleEntry {
    TripleKey key;        // 0x00
    uint32_t unk0C;       // 0x0C
    void* value;          // 0x10
    TripleEntry* next;    // 0x18
};

struct TripleTable {
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t free;        // 0x08
    uint32_t unk0C;
    TripleEntry* sentinel; // 0x10
};

TripleEntry* FUN_141b8e730(TripleTable* table, TripleEntry* entries, uint32_t hash, const TripleKey* key)
{
    TripleEntry* result = 0;
    if (entries) {
        TripleEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_141b8e730

// @f4 0x141b8e7b0
namespace f4m_141b8e7b0 {
struct Obj20 {
    uint8_t unk00[0x20];
    void* ptr20;
};

extern void FUN_141b10740(uint32_t* out, void* a2, uint32_t c, uint32_t zero);
extern uint8_t* FUN_141b8e730(Obj20* self, void* ptr20, uint32_t val, void* a2);
extern void FUN_141b8e0b0(void* a3, void* sub);

bool lookup_and_copy(Obj20* self, void* a2, void* a3) {
    uint32_t local;
    FUN_141b10740(&local, a2, 0xc, 0);
    uint8_t* found = FUN_141b8e730(self, self->ptr20, local, a2);
    bool ok = (found != nullptr);
    if (ok) {
        FUN_141b8e0b0(a3, found + 0x10);
    }
    return ok;
}
}   // namespace f4m_141b8e7b0

// @f4 0x141b8e820
namespace f4m_141b8e820 {
// Scatter-table entry: 0x20 bytes, chain link at +0x18.
struct ScatterEntry141b8e820 {
    uint64_t key;
    uint64_t value;
    uint64_t unk10;
    ScatterEntry141b8e820* next;
};

// Scatter-table header: capacity, free count and the last free slot searched.
struct ScatterTable141b8e820 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;

    ScatterEntry141b8e820* FUN_141b8e820(ScatterEntry141b8e820* entries);
};

// Walks backwards from the last free slot to the next unused entry and takes it.
ScatterEntry141b8e820* ScatterTable141b8e820::FUN_141b8e820(ScatterEntry141b8e820* entries)
{
    ScatterEntry141b8e820* result = 0;
    if (free) {
        uint32_t mask = capacity - 1;
        do {
            lastFree = (lastFree - 1) & mask;
            ScatterEntry141b8e820* entry = &entries[lastFree];
            if (!entry->next)
                result = entry;
        } while (!result);
        --free;
    }
    return result;
}
}   // namespace f4m_141b8e820

// @f4 0x141b8e870
namespace f4m_141b8e870 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_141b8e870(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_141b8e870

// @f4 0x141b8e890
namespace f4m_141b8e890 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_141b8e890(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_141b8e890

// @f4 0x141b8e8b0
namespace f4m_141b8e8b0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_141b8e8b0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141b8e8b0

// @f4 0x141b8e8c0
namespace f4m_141b8e8c0 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void FUN_141b8e8c0(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_141b8e8c0

// @f4 0x141b8e8e0
namespace f4m_141b8e8e0 {
// Does nothing (an empty override or callback).
void FUN_141b8e8e0()
{
}
}   // namespace f4m_141b8e8e0

// @f4 0x141b8e8f0
namespace f4m_141b8e8f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_141b8e8f0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_141b8e8f0

// @f4 0x141b8e900
namespace f4m_141b8e900 {
// Returns its argument unchanged.
void* FUN_141b8e900(void* object)
{
    return object;
}
}   // namespace f4m_141b8e900

// @f4 0x141b8e910
namespace f4m_141b8e910 {
void* FUN_141b8e910(void* value)
{
    return value;
}
}   // namespace f4m_141b8e910

// @f4 0x141b8e920
namespace f4m_141b8e920 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_141b8e920(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_141b8e920

// @f4 0x141b8e930
namespace f4m_141b8e930 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_141b8e930(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141b8e930

// @f4 0x141b8e940
namespace f4m_141b8e940 {
extern char DAT_143848750;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b8e940() const;
};

const void* BGSProcedureRangeExecState::FUN_141b8e940() const
{
    return &DAT_143848750;
}
}   // namespace f4m_141b8e940

// @f4 0x141b8e950
namespace f4m_141b8e950 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_141b8e950(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_141b8e950

// @f4 0x141b8e960
namespace f4m_141b8e960 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_141b8e960(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_141b8e960

// @f4 0x141b8e970
namespace f4m_141b8e970 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10740(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_FUN_141b8e970
{
    unsigned int key[3];
    unsigned int padkey[1];
    void* value[1];
    Entry_FUN_141b8e970* next;
};

struct Table_FUN_141b8e970
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141b8e970* entries;
};

void FUN_141b8ec10(Table_FUN_141b8e970* table, Entry_FUN_141b8e970* entries, unsigned int hash, Entry_FUN_141b8e970* source);

void FUN_141b8e970(Table_FUN_141b8e970* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141b8e970* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141b8e970* entries = (Entry_FUN_141b8e970*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141b8e970), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141b8e970* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10740(&hash, e->key, sizeof(e->key), 0);
                FUN_141b8ec10(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141b8e970

// @f4 0x141b8ea90
namespace f4m_141b8ea90 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b8ea90 {
    volatile long refCount;
    uint8_t unk04[0xc];
    uint8_t unk10[0x10];
};

extern "C" void FUN_141b8ea90(Cls_141b8ea90* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        FUN_141b41e60(self->unk10);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_141b8ea90

// @f4 0x141b8eae0
namespace f4m_141b8eae0 {
namespace BSResource {

// src: PC_PDB_2019 (BSResource::ID)
class ID {
public:
    uint32_t m_uiFile;    // +0x00
    uint32_t m_uiExt;     // +0x04
    unsigned int uiDir;   // +0x08
};

}

// src: PC_PDB_2019 (BSTSmartPointer<...>)
class BSTSmartPointer {
public:
    void* pPtr;   // +0x00
};

// src: PC_PDB_2019 (BSTDefaultScatterTable)
class BSTDefaultScatterTable {
public:
    uint8_t m_pad000[0x20];
    void* m_pEntry;   // +0x20
};

// src: PC_PDB_2019 0x141b8eae0 (BSTHashMapBase<...>)
class BSTHashMapBase {
public:
    uint8_t m_pad000[8];
    BSTDefaultScatterTable m_table;   // +0x08

    bool RemoveAt(const BSResource::ID& arKey, BSTSmartPointer& arOut);
};

// BSCRC32::GenerateCRC(hash&, data, size, init).  src: traced callee 0x141b10740
extern "C" void FUN_141b10740(unsigned int& arHash, const void* apData,
                              unsigned int auiSize, unsigned int auiInit);

// BSTScatterTableKernel::ConditionalRemoveAt(entry, hash, key, functor).
// src: traced callee 0x141b8d570
extern "C" bool FUN_141b8d570(void* apTable, void* apEntry, unsigned int auiHash,
                              const void* apKey, void* apFunctor);

// src: PC_PDB_2019 (AlwaysMatchExtractValueFunctor)
struct AlwaysMatchExtractValueFunctor {
    BSTSmartPointer* pOut;   // +0x00

    AlwaysMatchExtractValueFunctor(BSTSmartPointer& arOut) : pOut(&arOut) {}
};

// Removes the entry for the id from the map and moves its value into arOut.
//
// The reference local to the scatter table is load-bearing: it makes cl form
// `lea rsi,[rcx+8]` once (the table at this+8) and address everything through
// rsi, instead of using `this` and adding 8 at the call.
bool BSTHashMapBase::RemoveAt(const BSResource::ID& arKey, BSTSmartPointer& arOut)
{
    BSTDefaultScatterTable& rTable = m_table;

    unsigned int uiHash;
    FUN_141b10740(uiHash, &arKey, 12, 0);

    AlwaysMatchExtractValueFunctor functor(arOut);
    return FUN_141b8d570(&rTable, rTable.m_pEntry, uiHash, &arKey, &functor);
}
}   // namespace f4m_141b8eae0

// @f4 0x141b8eb40
namespace f4m_141b8eb40 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141b8d570(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141b8eb40(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141b8d570(a, b, c, d, &value);
}
}   // namespace f4m_141b8eb40

// @f4 0x141b8eb70
namespace f4m_141b8eb70 {
struct TripleKey
{
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct TripleEntry;

void FUN_141b10740(uint32_t& crc, const void* data, uint32_t size, uint32_t seed);

struct TripleScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TripleEntry* sentinel;
    void* unk18;
    TripleEntry* entries;

    bool FUN_141b8d570(TripleEntry* table, uint32_t hash, const TripleKey& key, void* const& value);
    bool FUN_141b8eb70(const TripleKey& key, void* value);
};

bool TripleScatterTable::FUN_141b8eb70(const TripleKey& key, void* value)
{
    uint32_t crc;
    FUN_141b10740(crc, &key, sizeof(TripleKey), 0);
    void* item = value;
    return FUN_141b8d570(entries, crc, key, item);
}
}   // namespace f4m_141b8eb70

// @f4 0x141b8ec10
namespace f4m_141b8ec10 {
struct ScatterEntry_141b8ec10 {
    uint8_t key[12];
    uint8_t val[12];
    ScatterEntry_141b8ec10* next;
};

struct ScatterTable_141b8ec10;

extern void FUN_141b10740(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterTable_141b8ec10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141b8ec10* sentinel;

    __forceinline ScatterEntry_141b8ec10* GetNewEntry(ScatterEntry_141b8ec10* entries) {
        ScatterEntry_141b8ec10* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry_141b8ec10* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry_141b8ec10* entries, uint32_t hash, ScatterEntry_141b8ec10* srcEntry);
};

// src: PC_PDB_2019 0x141b8ec10
bool ScatterTable_141b8ec10::SetAt(ScatterEntry_141b8ec10* entries, uint32_t hash, ScatterEntry_141b8ec10* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_141b8ec10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_141b8ec10), srcEntry, sizeof(ScatterEntry_141b8ec10));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141b8ec10* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    FUN_141b10740(&existingHash, &entry->key, 12, 0);
            ScatterEntry_141b8ec10* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_141b8ec10), srcEntry, sizeof(ScatterEntry_141b8ec10));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_141b8ec10), entry, sizeof(ScatterEntry_141b8ec10));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_141b8ec10), srcEntry, sizeof(ScatterEntry_141b8ec10));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141b8ec10

// @f4 0x141b8edb0
namespace f4m_141b8edb0 {
// Object layout as used here: a pointer at +0x20 is passed on to the helper.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void FUN_141b10740(uint32_t* result, void* key, uint32_t size, void* extra);
extern void FUN_141b8e970(Owner* owner);
extern bool FUN_141b8d840(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// Retries the keyed lookup until it succeeds, resetting the owner between attempts.
bool FUN_141b8edb0(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    FUN_141b10740(&checksum, key, 12, 0);
    uint32_t value = checksum;
    uint8_t result;
    bool done = FUN_141b8d840(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        FUN_141b8e970(owner);
        done = FUN_141b8d840(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace f4m_141b8edb0

// @f4 0x141b8ee70
namespace f4m_141b8ee70 {
extern unsigned char DAT_145c08d60[];
extern void* DAT_145c08d50;
void* FUN_141b8f0b0(void*);

void FUN_141b8ee70()
{
    if (DAT_145c08d50 == 0)
    {
        DAT_145c08d50 = FUN_141b8f0b0(DAT_145c08d60);
    }
}
}   // namespace f4m_141b8ee70

// @f4 0x141b8eea0
namespace f4m_141b8eea0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* DAT_145c08d50;

extern "C" void FUN_141b8eea0()
{
    void* p = DAT_145c08d50;
    if (p != nullptr) {
        void* block = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (block != nullptr) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, true);
        }
        DAT_145c08d50 = nullptr;
    }
}
}   // namespace f4m_141b8eea0

// @f4 0x141b8ef10
namespace f4m_141b8ef10 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

namespace
{
    // src: reasoned names for the allocation header and its link and size.
    struct ReadBufferAllocation
    {
        ReadBufferAllocation* previous;
        size_t size;
    };

    // src: PC_PDB_2019 0x141b8f0b0 for BufferDesc, reasoned names for its fields.
    struct BufferDesc
    {
        void* backingAllocation;
        unsigned char* buffer;
        unsigned char* next;
        unsigned char* end;
        ReadBufferAllocation* lastAllocation;
        BSSpinLock lock;
    };
}

extern BufferDesc* DAT_145c08d50;

namespace BSResource
{
namespace ReadBuffer
{
    // src: PC_PDB_2019 0x141b8ef10
    void* AllocateAlign(unsigned __int64 aSize, unsigned __int64 aAlignment)
    {
        BufferDesc* desc = DAT_145c08d50;
        void* allocation = 0;

        do {
            if (desc->lock.owningThread != GetCurrentThreadId()) {
                const unsigned long threadId = GetCurrentThreadId();
                if (desc->lock.owningThread == threadId) {
                    _InterlockedIncrement(reinterpret_cast<volatile long*>(&desc->lock.lockCount)); // Q14: BSSpinLock.h:31
                } else {
                    const bool acquired =
                        _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&desc->lock.lockCount), 1, 0) == 0; // Q14: BSSpinLock.h:31
                    if (!acquired)
                        break;
                    desc->lock.owningThread = threadId;
                    _mm_mfence();
                }
            }

            unsigned int alignment = 16;
            if (static_cast<unsigned int>(aAlignment) < alignment)
                alignment = static_cast<unsigned int>(aAlignment);

            if (desc->buffer != allocation) {
                ReadBufferAllocation* header = reinterpret_cast<ReadBufferAllocation*>(desc->next);
                unsigned char* data = reinterpret_cast<unsigned char*>(header + 1);

                if (alignment) {
                    const unsigned int misalignment = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(data)) & (alignment - 1);
                    if (misalignment) {
                        data += alignment - misalignment;
                        header = reinterpret_cast<ReadBufferAllocation*>(data) - 1;
                    }
                }

                const unsigned int size = static_cast<unsigned int>(aSize);
                unsigned char* next = data + size;
                if (next < desc->end) {
                    header->size = size;
                    ReadBufferAllocation* previous = desc->lastAllocation;
                    allocation = data;
                    header->previous = previous;
                    desc->lastAllocation = header;
                    desc->next = next;
                }
            }

        } while (false);

        return allocation;
    }
}
}
}   // namespace f4m_141b8ef10

// @f4 0x141b8efe0
namespace f4m_141b8efe0 {
void FUN_141b8ef10(void*, int);

void FUN_141b8efe0(void* apArg1)
{
    FUN_141b8ef10(apArg1, 0x10);
}
}   // namespace f4m_141b8efe0

// @f4 0x141b8eff0
namespace f4m_141b8eff0 {
namespace BSResource {
namespace ReadBuffer {

struct BufferNode {
    BufferNode* next;       // src: reasoned name
    int32_t flags;
};

struct BufferDescriptors {
    void* pad0;
    BufferNode* endMarker;      // src: reasoned name
    BufferNode* scanCursor;     // src: reasoned name
    void* pad18;
    BufferNode* freeHead;       // src: reasoned name
    BSSpinLock lock;
};

void Deallocate(void* apPtr);

}
}

extern BSResource::ReadBuffer::BufferDescriptors* DAT_145c08d50;

// src: PC_PDB_2019 0x141b8eff0
void BSResource::ReadBuffer::Deallocate(void* apPtr)
{
    BufferDescriptors* inst = DAT_145c08d50;
    if (inst->endMarker) {
        uint64_t freeBit = 0x80000000u;
        uint64_t* header = reinterpret_cast<uint64_t*>(apPtr) - 1;
        *header |= freeBit;
        BufferNode* node = inst->freeHead;
        bool bDone = false;
        do {
            if (!node) {
                inst->scanCursor = inst->endMarker;
                bDone = true;
            } else if (!(node->flags & freeBit)) {
                bDone = true;
            } else {
                inst->scanCursor = node;
                node = node->next;
            }
        } while (!bDone);
        inst->freeHead = node;
    }
    if (inst->scanCursor == inst->endMarker)
        inst->lock.Unlock();
}
}   // namespace f4m_141b8eff0
