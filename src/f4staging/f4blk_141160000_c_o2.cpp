// src/f4staging/f4blk_141160000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>

// @f4 0x14116c090
namespace f4m_14116c090 {
extern const char DAT_142d0bd58[];  // "CombatBehaviorTreeNodeObject"
extern unsigned char DAT_145ad9a78[];
extern unsigned DAT_145ad9a80;

extern void FUN_141b41d40(void* aString, const void* aSource);
extern void FUN_142936bcc(void (*aFunc)());
extern void FUN_142becb40();  // dynamic atexit destructor for type  // src: PDB 1.10.155

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>::GetClassType  // src: PDB 1.10.155
void* FUN_14116c090()
{
    unsigned guard = DAT_145ad9a80;
    if ((guard & 1) == 0) {
        DAT_145ad9a80 = guard | 1;
        FUN_141b41d40(DAT_145ad9a78, DAT_142d0bd58);
        FUN_142936bcc(FUN_142becb40);
    }
    return DAT_145ad9a78;
}
}   // namespace f4m_14116c090

// @f4 0x14116c0f0
namespace f4m_14116c0f0 {
extern int DAT_145ad9a90;
extern unsigned char DAT_145ad9a88[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becb50();

void* FUN_14116c0f0()
{
    if ((DAT_145ad9a90 & 1) == 0)
    {
        DAT_145ad9a90 = DAT_145ad9a90 | 1;
        FUN_141b41d40(DAT_145ad9a88, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becb50);
    }
    return DAT_145ad9a88;
}
}   // namespace f4m_14116c0f0

// @f4 0x14116c150
namespace f4m_14116c150 {
extern int DAT_145ad9a70;
extern unsigned char DAT_145ad9a68[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becb60();

void* FUN_14116c150()
{
    if ((DAT_145ad9a70 & 1) == 0)
    {
        DAT_145ad9a70 = DAT_145ad9a70 | 1;
        FUN_141b41d40(DAT_145ad9a68, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becb60);
    }
    return DAT_145ad9a68;
}
}   // namespace f4m_14116c150

// @f4 0x14116c1b0
namespace f4m_14116c1b0 {
extern uint32_t DAT_145ad9a64, DAT_145ad9a60;
extern const char DAT_142d715f8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMeleeDebugData; caches the registered type ID.
uint32_t FUN_14116c1b0() {
    if (!(DAT_145ad9a64 & 1)) {
        DAT_145ad9a64 |= 1;
        return DAT_145ad9a60 = FUN_14108a550(DAT_142d715f8);
    }
    return DAT_145ad9a60;
}
}   // namespace f4m_14116c1b0

// @f4 0x14116c270
namespace f4m_14116c270 {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* DAT_146a8c8f0;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress_14116c270()
{
    ScopedOffsetContext* context = DAT_146a8c8f0;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace f4m_14116c270

// @f4 0x14116c2c0
namespace f4m_14116c2c0 {
// Returns the fixed value 0x8; what the value means is not known yet.
int FUN_14116c2c0()
{
    return 0x8;
}
}   // namespace f4m_14116c2c0

// @f4 0x14116c2d0
namespace f4m_14116c2d0 {
uint32_t FUN_14108a550(const char* name);

// Lazily registered type id for CombatMeleeDebugData (bit 0 of the guard marks it initialized).
extern uint32_t DAT_145ad9a64;
extern uint32_t DAT_145ad9a60;

// Stand-in for CombatMeleeDebugData; only the virtual at slot 2 is defined here.
struct CombatMeleeDebugData14116c2d0
{
    uint32_t FUN_14116c2d0();
};

// src: reasoned name unknown; kept as the placeholder.
// Returns the combat object type id, registered by class name on first use.
uint32_t CombatMeleeDebugData14116c2d0::FUN_14116c2d0()
{
    if (!(DAT_145ad9a64 & 1)) {
        DAT_145ad9a64 |= 1;
        DAT_145ad9a60 = FUN_14108a550("CombatMeleeDebugData");
        return DAT_145ad9a60;
    }
    return DAT_145ad9a60;
}
}   // namespace f4m_14116c2d0

// @f4 0x14116c310
namespace f4m_14116c310 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145ad9a78;
extern uint32_t DAT_145ad9a80;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*cleanup)());
void FUN_142becb40();

const FixedString* FUN_14116c310()
{
    if ((DAT_145ad9a80 & 1) == 0)
    {
        DAT_145ad9a80 |= 1;
        FUN_141b41d40(&DAT_145ad9a78, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becb40);
    }
    return &DAT_145ad9a78;
}
}   // namespace f4m_14116c310

// @f4 0x14116c370
namespace f4m_14116c370 {
extern int DAT_145ad9a90;
extern unsigned char DAT_145ad9a88[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becb50();

void* FUN_14116c370()
{
    if ((DAT_145ad9a90 & 1) == 0)
    {
        DAT_145ad9a90 = DAT_145ad9a90 | 1;
        FUN_141b41d40(DAT_145ad9a88, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becb50);
    }
    return DAT_145ad9a88;
}
}   // namespace f4m_14116c370

// @f4 0x14116c3d0
namespace f4m_14116c3d0 {
extern int DAT_145ad9a70;
extern unsigned char DAT_145ad9a68[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142becb60();

void* FUN_14116c3d0()
{
    if ((DAT_145ad9a70 & 1) == 0)
    {
        DAT_145ad9a70 = DAT_145ad9a70 | 1;
        FUN_141b41d40(DAT_145ad9a68, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142becb60);
    }
    return DAT_145ad9a68;
}
}   // namespace f4m_14116c3d0

// @f4 0x14116c430
namespace f4m_14116c430 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_14116c430(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14116c430(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_14116c430

// @f4 0x14116c540
namespace f4m_14116c540 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14116a3c0(void* self);
extern "C" void FUN_141167660(void* self, void* param);

struct Buffer_14116c540 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_14116c540(Buffer_14116c540* self, Buffer_14116c540* other, void* param)
{
    uint32_t oldSize = other->size;
    uint32_t newSize = oldSize + 0x18;
    FUN_14086c050(other, newSize);
    uint32_t prevSize = other->size;
    other->size = newSize;
    uint8_t* p = other->data + prevSize;
    if (p != nullptr) {
        FUN_14116a3c0(p + 1);
        *(uint64_t*)(p + 8) = 0;
        *(uint32_t*)(p + 0x10) = 0xff7fffff;
        *(uint32_t*)(p + 0x14) = 0xff7fffff;
    }
    void* target = other->data + other->unk120;
    FUN_141167660(target, param);
}
}   // namespace f4m_14116c540

// @f4 0x14116c5c0
namespace f4m_14116c5c0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_14116a3c0(void* self);
extern "C" void FUN_141167660(void* self, void* param);

struct Buffer_14116c540 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void FUN_14116c5c0(Buffer_14116c540* self, Buffer_14116c540* other, void* param)
{
    uint32_t oldSize = other->size;
    uint32_t newSize = oldSize + 0x18;
    FUN_14086c050(other, newSize);
    uint32_t prevSize = other->size;
    other->size = newSize;
    uint8_t* p = other->data + prevSize;
    if (p != nullptr) {
        FUN_14116a3c0(p + 1);
        *(uint64_t*)(p + 8) = 0;
        *(uint32_t*)(p + 0x10) = 0xff7fffff;
        *(uint32_t*)(p + 0x14) = 0xff7fffff;
    }
    void* target = other->data + other->unk120;
    FUN_141167660(target, param);
}
}   // namespace f4m_14116c5c0

// @f4 0x14116c640
namespace f4m_14116c640 {
void FUN_14086c050(void*, int);

void FUN_14116c640(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_14116c640

// @f4 0x14116c670
namespace f4m_14116c670 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* FUN_1410f6ed0(void*);
uint32_t FUN_140d06dc0(void*);
void FUN_141b41ca0(void*);
void FUN_140d06d40(void*, void*);
bool FUN_140885ea0(void*, void*);
void FUN_141b41e60(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FUN_140885ea0(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void FUN_14116c670(void* arg2);
};

void Context140886780::FUN_14116c670(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)FUN_1410f6ed0(arg1);
    uint32_t num = FUN_140d06dc0(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        FUN_141b41ca0(&local);
        FUN_140d06d40(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = FUN_140d06dc0(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        FUN_141b41e60(&local);
    } while (--count != 0);
}
}   // namespace f4m_14116c670

// @f4 0x14116c780
namespace f4m_14116c780 {
void FUN_140e8f110(void*, void*, void*);

void FUN_14116c780(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140e8f110(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14116c780

// @f4 0x14116c790
namespace f4m_14116c790 {
// src: reasoned name. Two floats compared by their sum.
struct FloatPair {
    float first;   // 00
    float second;  // 04
};

// src: reasoned name (one instance of a min-by-sum template; the first parameter is unused). Keeps in the first
// pair whichever of the two has the smaller sum.
void FUN_14116c790(void* owner, FloatPair* pair, const FloatPair* other)
{
    const FloatPair* smaller = (pair->second + pair->first > other->second + other->first) ? other : pair;
    *pair = *smaller;
}
}   // namespace f4m_14116c790

// @f4 0x14116c7c0
namespace f4m_14116c7c0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_14116c7c0(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_14116c7c0

// @f4 0x14116c8d0
namespace f4m_14116c8d0 {
void FUN_14116c8d0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x10);
    base->size -= count;
}
}   // namespace f4m_14116c8d0

// @f4 0x14116c940
namespace f4m_14116c940 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1411661c0(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_14116c940(Context* context, Blob* blob, Arg* arg)
{
    FUN_1411661c0(blob->base + blob->offset, arg);
}
}   // namespace f4m_14116c940

// @f4 0x14116c960
namespace f4m_14116c960 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1411675c0(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_14116c960(Context* context, Blob* blob, Arg* arg)
{
    FUN_1411675c0(blob->base + blob->offset, arg);
}
}   // namespace f4m_14116c960

// @f4 0x14116c980
namespace f4m_14116c980 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1411675c0(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_14116c980(Context* context, Blob* blob, Arg* arg)
{
    FUN_1411675c0(blob->base + blob->offset, arg);
}
}   // namespace f4m_14116c980

// @f4 0x14116c9a0
namespace f4m_14116c9a0 {
// Does nothing (an empty override or callback).
void FUN_14116c9a0()
{
}
}   // namespace f4m_14116c9a0

// @f4 0x14116c9b0
namespace f4m_14116c9b0 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* FUN_1410f6ed0(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_14116c9b0(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_1410f6ed0(owner);
    FUN_140d09c70(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        FUN_140d09b30(stream, FUN_141b41fe0(&entry->field_08), 0);
        uint32_t mark = FUN_140d09c10(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        FUN_140d09d80(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_14116c9b0

// @f4 0x14116ca70
namespace f4m_14116ca70 {
void FUN_140e8f060(void*, void*, void*);

void FUN_14116ca70(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140e8f060(apArg3, apArg2, apArg3);
}
}   // namespace f4m_14116ca70

// @f4 0x14116ca80
namespace f4m_14116ca80 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
void FUN_14116ca80(UnknownRecord* record, int value)
{
    record->unk10 = value;
}
}   // namespace f4m_14116ca80

// @f4 0x14116ca90
namespace f4m_14116ca90 {
extern "C" {
bool __fastcall FUN_141b10ff0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11070(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_14116b960(void*, uint32_t, uint32_t);
void __fastcall FUN_14116bad0(void*, uint32_t, uint32_t);
void __fastcall FUN_141b41e60(void*);
}

struct ArrElem {
    uint8_t data[0x38];
    __forceinline ~ArrElem() {
        FUN_141b41e60(this);
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x14116ca90
    bool FUN_14116ca90(uint32_t newSize);
};

bool DynArray::FUN_14116ca90(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, newSize, sizeof(ArrElem));
        } else {
            ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            FUN_14116b960(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_14116bad0(this, newSize, size - newSize);
    } else {
        FUN_14116b960(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_14116ca90

// @f4 0x14116cb80
namespace f4m_14116cb80 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14116cb80 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141167020(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14116cb80 {
    void FUN_14116cb80(BehaviorThread14116cb80* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14116cb80::FUN_14116cb80(BehaviorThread14116cb80* thread)
{
    FUN_141167020(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14116cb80

// @f4 0x14116cb90
namespace f4m_14116cb90 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14116cb90 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141167020(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14116cb90 {
    void FUN_14116cb90(BehaviorThread14116cb90* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14116cb90::FUN_14116cb90(BehaviorThread14116cb90* thread)
{
    FUN_141167020(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14116cb90

// @f4 0x14116cba0
namespace f4m_14116cba0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14116cba0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1411679c0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14116cba0 {
    void FUN_14116cba0(BehaviorThread14116cba0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14116cba0::FUN_14116cba0(BehaviorThread14116cba0* thread)
{
    FUN_1411679c0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14116cba0

// @f4 0x14116cbb0
namespace f4m_14116cbb0 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_Melee_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_14116cbb0

// @f4 0x14116cbe0
namespace f4m_14116cbe0 {
// FUN_14116cbe0: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_14116cbe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_14116cbe0 {
    uint64_t unk00;  // 00

    bool FUN_14116cbe0(const Other_14116cbe0* a_other);
};

bool Object_14116cbe0::FUN_14116cbe0(const Other_14116cbe0* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_14116cbe0

// @f4 0x14116cbf0
namespace f4m_14116cbf0 {
class CombatBehaviorAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14116cbf0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttack>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14116cbf0

// @f4 0x14116cc00
namespace f4m_14116cc00 {
class CombatBehaviorRetargetAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14116cc00(CombatBehaviorTreeNodeObjectBase<CombatBehaviorRetargetAttack>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14116cc00

// @f4 0x14116cc10
namespace f4m_14116cc10 {
class CombatBehaviorSpecialAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_14116cc10(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpecialAttack>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_14116cc10

// @f4 0x14116cc20
namespace f4m_14116cc20 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_14116cc20 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* FUN_14116cc20(Source_14116cc20* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_14116cc20

// @f4 0x14116cc40
namespace f4m_14116cc40 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_14116cc40(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset << 4);
    }

    return dest;
}
}   // namespace f4m_14116cc40

// @f4 0x14116cc70
namespace f4m_14116cc70 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14116cc70(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14116cc70

// @f4 0x14116cc90
namespace f4m_14116cc90 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14116cc90(void **item);
};

bool HolderStub::FUN_14116cc90(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14116cc90

// @f4 0x14116ccd0
namespace f4m_14116ccd0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14116ccd0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14116ccd0

// @f4 0x14116cce0
namespace f4m_14116cce0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14116cce0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14116cce0

// @f4 0x14116cd30
namespace f4m_14116cd30 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14116cd30 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14116cd30 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14116cd30* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry14116cd30* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14116cd30(void* context, Entry14116cd30** item)
{
    EntryManager14116cd30* manager = DAT_1458cd0a0;
    Entry14116cd30* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14116cd30

// @f4 0x14116cd80
namespace f4m_14116cd80 {
// A per-thread engine block reached through the thread-local pointer at .tls + 0x8f0.
// src: reasoned name
struct ThreadBranch {
    char pad00[0x158];
    void* valueList;      // +0x158
};

// A list-like node holding the value handed to the target call.  src: reasoned name
struct ThreadLeaf {
    char pad00[0x68];
    void* value;          // +0x68
};

// The thread-local block pointer.  src: reasoned name
extern "C" __declspec(thread) ThreadBranch* DAT_146a8c8f0;

extern "C" void FUN_14089ed70(void* value);

// Forwards the value reached through the per-thread blocks.  src: reasoned name
void FUN_14116cd80()
{
    ThreadBranch* branch = DAT_146a8c8f0;
    FUN_14089ed70(*(void**)((char*)branch->valueList + 0x68));
}
}   // namespace f4m_14116cd80

// @f4 0x14116cdc0
namespace f4m_14116cdc0 {
class MemoryManager;
uint8_t * FUN_14116cdc0(uint8_t *self,float a1,bool a2);
class MemoryManager {
    friend uint8_t * FUN_14116cdc0(uint8_t *self,float a1,bool a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) int64_t DAT_146a8c8f0;
uint64_t FUN_140ff0e40(uint8_t *, uint8_t *, uint32_t, float, bool);

inline uint32_t decref_21(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v1 + 8))(v1);
    }
    return count;
}

inline uint8_t * acc_0x68_0(uint8_t *r) { return *(uint8_t * *)(r + 0x68); }

uint8_t * FUN_14116cdc0(uint8_t *self,float a1,bool a2)
{
    int64_t *v1;
    struct { uint8_t *v; } w_this_00;
    int64_t *v2;

    v2 = (int64_t *)0x0;
    *(uint64_t *)self = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    w_this_00.v = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x48, 0, false)));
    if (w_this_00.v != (uint8_t *)0x0) {
        v2 = (int64_t *) FUN_140ff0e40 (w_this_00.v,acc_0x68_0((uint8_t *)(*(int64_t *)(DAT_146a8c8f0 + 0x158))),2, a1,a2);
    }
    v1 = *(int64_t **)self;
    if (v1 != v2) {
        if (v2 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 1));
        }
        *(int64_t **)self = v2;
        if (v1 != (int64_t *)0x0) {
            v2 = v1 + 1;
            decref_21(v1, v2);
        }
    }
    return self;
}
}   // namespace f4m_14116cdc0

// @f4 0x14116cea0
namespace f4m_14116cea0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_14116cea0(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_14116cea0

// @f4 0x14116cec0
namespace f4m_14116cec0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void FUN_14108bbf0(unsigned __int64, unsigned __int64);

void FUN_14116cec0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108bbf0(auiArg1, apThis->u0);
}
}   // namespace f4m_14116cec0

// @f4 0x14116cee0
namespace f4m_14116cee0 {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release slot 1)
struct Res14116cee0 {
    virtual void slot0() {}
    virtual void slot1() {}
    volatile long ref;   // +0x08
};

struct Holder14116cee0 {
    Res14116cee0* ptr;       // +0x00
};

extern "C" Res14116cee0* FUN_14108b190(Res14116cee0*);

void FUN_14116cee0(Holder14116cee0* self, Res14116cee0* p)
{
    Res14116cee0* np = FUN_14108b190(p);
    Res14116cee0* old = self->ptr;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    self->ptr = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->slot1();
    }
}
}   // namespace f4m_14116cee0

// @f4 0x14116cf30
namespace f4m_14116cf30 {
class MemoryManager;
uint8_t * FUN_14116cf30(uint8_t *self,float a1,float a2,bool a3);
class MemoryManager {
    friend uint8_t * FUN_14116cf30(uint8_t *self,float a1,float a2,bool a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) int64_t DAT_146a8c8f0;
uint64_t FUN_140ff0e40(uint8_t *, uint8_t *, uint32_t, float, bool);
uint8_t FUN_1410c5060(uint8_t *, float);

inline uint32_t decref_22(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v1 + 8))(v1);
    }
    return count;
}

inline uint8_t * acc_0x68_0(uint8_t *r) { return *(uint8_t * *)(r + 0x68); }

uint8_t * FUN_14116cf30(uint8_t *self,float a1,float a2,bool a3)
{
    int64_t *v1;
    struct { uint8_t *v; } w_this_00;
    int64_t *v2;

    FUN_1410c5060((uint8_t *)self,a1);
    v2 = (int64_t *)0x0;
    *(uint64_t *)(self + 8) = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    w_this_00.v = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x48, 0, false)));
    if (w_this_00.v != (uint8_t *)0x0) {
        v2 = (int64_t *) FUN_140ff0e40 (w_this_00.v,acc_0x68_0((uint8_t *)(*(int64_t *)(DAT_146a8c8f0 + 0x158))),2, a2,a3);
    }
    v1 = *(int64_t **)(self + 8);
    if (v1 != v2) {
        if (v2 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 1));
        }
        *(int64_t **)(self + 8) = v2;
        if (v1 != (int64_t *)0x0) {
            v2 = v1 + 1;
            decref_22(v1, v2);
        }
    }
    return self;
}
}   // namespace f4m_14116cf30
