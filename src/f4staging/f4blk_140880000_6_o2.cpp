// src/f4staging/f4blk_140880000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140886010
namespace f4m_140886010 {
extern int DAT_145a5c898;
extern unsigned char DAT_145a5c890[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5200();

void* FUN_140886010()
{
    if ((DAT_145a5c898 & 1) == 0)
    {
        DAT_145a5c898 = DAT_145a5c898 | 1;
        FUN_141b41d40(DAT_145a5c890, "CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(FUN_142bc5200);
    }
    return DAT_145a5c890;
}
}   // namespace f4m_140886010

// @f4 0x140886070
namespace f4m_140886070 {
extern int DAT_145a5c8a8;
extern unsigned char DAT_145a5c8a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5210();

void* FUN_140886070()
{
    if ((DAT_145a5c8a8 & 1) == 0)
    {
        DAT_145a5c8a8 = DAT_145a5c8a8 | 1;
        FUN_141b41d40(DAT_145a5c8a0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5210);
    }
    return DAT_145a5c8a0;
}
}   // namespace f4m_140886070

// @f4 0x1408860d0
namespace f4m_1408860d0 {
extern int DAT_145a5c8b8;
extern unsigned char DAT_145a5c8b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5220();

void* FUN_1408860d0()
{
    if ((DAT_145a5c8b8 & 1) == 0)
    {
        DAT_145a5c8b8 = DAT_145a5c8b8 | 1;
        FUN_141b41d40(DAT_145a5c8b0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5220);
    }
    return DAT_145a5c8b0;
}
}   // namespace f4m_1408860d0

// @f4 0x140886130
namespace f4m_140886130 {
extern int DAT_145a5c888;
extern unsigned char DAT_145a5c880[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5230();

void* FUN_140886130()
{
    if ((DAT_145a5c888 & 1) == 0)
    {
        DAT_145a5c888 = DAT_145a5c888 | 1;
        FUN_141b41d40(DAT_145a5c880, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5230);
    }
    return DAT_145a5c880;
}
}   // namespace f4m_140886130

// @f4 0x140886190
namespace f4m_140886190 {
extern uint32_t DAT_145a5c874;
extern const char DAT_142d0c748[];
extern uint32_t DAT_145a5c870;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140886190()
{
    if ((DAT_145a5c874 & 1) == 0) {
        DAT_145a5c874 |= 1;
        DAT_145a5c870 = FUN_14108a550(DAT_142d0c748);
    }
    return DAT_145a5c870;
}
}   // namespace f4m_140886190

// @f4 0x140886270
namespace f4m_140886270 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* FUN_140886270()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(DAT_146a8c8f0);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_140886270

// @f4 0x1408862c0
namespace f4m_1408862c0 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_140886900();

int FUN_1408862c0()
{
    Object* obj = FUN_140886900();
    return obj->field;
}
}   // namespace f4m_1408862c0

// @f4 0x1408862e0
namespace f4m_1408862e0 {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* FUN_140886900(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t FUN_1408862e0(SizedSource* source)
{
    return (FUN_140886900(source)->size + 3) & ~3u;
}
}   // namespace f4m_1408862e0

// @f4 0x140886300
namespace f4m_140886300 {
extern int DAT_145a5c8f0;
extern unsigned char DAT_145a5c8e8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc51f0();

void* FUN_140886300()
{
    if ((DAT_145a5c8f0 & 1) == 0)
    {
        DAT_145a5c8f0 = DAT_145a5c8f0 | 1;
        FUN_141b41d40(DAT_145a5c8e8, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc51f0);
    }
    return DAT_145a5c8e8;
}
}   // namespace f4m_140886300

// @f4 0x140886360
namespace f4m_140886360 {
extern int DAT_145a5c898;
extern unsigned char DAT_145a5c890[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5200();

void* FUN_140886360()
{
    if ((DAT_145a5c898 & 1) == 0)
    {
        DAT_145a5c898 = DAT_145a5c898 | 1;
        FUN_141b41d40(DAT_145a5c890, "CombatBehaviorTreeNodeEvaluateFunction");
        FUN_142936bcc(FUN_142bc5200);
    }
    return DAT_145a5c890;
}
}   // namespace f4m_140886360

// @f4 0x1408863c0
namespace f4m_1408863c0 {
extern int DAT_145a5c8a8;
extern unsigned char DAT_145a5c8a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5210();

void* FUN_1408863c0()
{
    if ((DAT_145a5c8a8 & 1) == 0)
    {
        DAT_145a5c8a8 = DAT_145a5c8a8 | 1;
        FUN_141b41d40(DAT_145a5c8a0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5210);
    }
    return DAT_145a5c8a0;
}
}   // namespace f4m_1408863c0

// @f4 0x140886420
namespace f4m_140886420 {
extern int DAT_145a5c8b8;
extern unsigned char DAT_145a5c8b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5220();

void* FUN_140886420()
{
    if ((DAT_145a5c8b8 & 1) == 0)
    {
        DAT_145a5c8b8 = DAT_145a5c8b8 | 1;
        FUN_141b41d40(DAT_145a5c8b0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5220);
    }
    return DAT_145a5c8b0;
}
}   // namespace f4m_140886420

// @f4 0x140886480
namespace f4m_140886480 {
extern int DAT_145a5c888;
extern unsigned char DAT_145a5c880[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5230();

void* FUN_140886480()
{
    if ((DAT_145a5c888 & 1) == 0)
    {
        DAT_145a5c888 = DAT_145a5c888 | 1;
        FUN_141b41d40(DAT_145a5c880, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc5230);
    }
    return DAT_145a5c880;
}
}   // namespace f4m_140886480

// @f4 0x1408865f0
namespace f4m_1408865f0 {
extern "C" void FUN_14086c050(void* self, uint32_t size);
extern "C" void FUN_1410c62f0(void* ptr);
extern "C" void FUN_1410c6740(void* ptr, void* src);

struct Target_1408865f0 {
    uint8_t* base;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void FUN_1408865f0(Target_1408865f0* self, Target_1408865f0* other, void* src)
{
    uint32_t newSize = other->size + 0x18;
    FUN_14086c050(other, newSize);
    uint32_t oldSize = other->size;
    other->size = newSize;
    void* dst = other->base + oldSize;
    if (dst != nullptr) {
        FUN_1410c62f0(dst);
    }
    void* dst2 = other->base + other->offset120;
    FUN_1410c6740(dst2, src);
}
}   // namespace f4m_1408865f0

// @f4 0x140886700
namespace f4m_140886700 {
void FUN_14086c050(void* object, int value);
void FUN_140884480(uint8_t* field);
void FUN_1408ab020(void* destination, void* source);

struct Element
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002[2];
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void FUN_140886700(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 8;
    FUN_14086c050(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        FUN_140884480(&element->unknown001);
        element->unknown004 = 3;
    }
    FUN_1408ab020(object->base + object->unknown120 + 4, source);
}
}   // namespace f4m_140886700

// @f4 0x140886780
namespace f4m_140886780 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* FUN_140886900(void*);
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
    void FUN_140886780(void* arg2);
};

void Context140886780::FUN_140886780(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)FUN_140886900(arg1);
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
}   // namespace f4m_140886780

// @f4 0x140886900
namespace f4m_140886900 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142bc5180();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_140886900 {
    SingletonArray_140886900() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145a5c8bc;
extern uint32_t DAT_145a5c8e0;
extern SingletonArray_140886900 DAT_145a5c8c0;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_140886900* GetSingletonArray_140886900()
{
    long state = DAT_145a5c8bc;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145a5c8bc, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145a5c8bc;
            } while (state == 1);
        }
    }
    if (!(DAT_145a5c8e0 & 1)) {
        DAT_145a5c8e0 |= 1;
        DAT_145a5c8c0.SingletonArray_140886900::SingletonArray_140886900();
        FUN_142936bcc(FUN_142bc5180);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145a5c8bc = 2;
    }
    return &DAT_145a5c8c0;
}
}   // namespace f4m_140886900

// @f4 0x140886a40
namespace f4m_140886a40 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void FUN_140886af0(void* entry, void* argument);  // works on the entry
void FUN_14108bd10(void* argument, void* value);  // the follow-up

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Works on the marked
// entry with the argument, then passes the argument and the entry's first word to 0x14108bd10.
void FUN_140886a40(void* owner, EntryByteStack* stack, void* argument)
{
    void** entry = reinterpret_cast<void**>(stack->data + stack->markOffset);
    FUN_140886af0(entry, argument);
    FUN_14108bd10(argument, *entry);
}
}   // namespace f4m_140886a40

// @f4 0x140886a80
namespace f4m_140886a80 {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void FUN_1410c66a0(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_140886a80(void* unused, LookupSource* source, void* arg)
{
    FUN_1410c66a0(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_140886a80

// @f4 0x140886aa0
namespace f4m_140886aa0 {
void FUN_14108bd10(void* apA, void* apB);

void FUN_140886aa0(void* apUnused, char* apThis, void* apArg)
{
	FUN_14108bd10(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_140886aa0

// @f4 0x140886ac0
namespace f4m_140886ac0 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void FUN_1408ab100(void* entry, void* argument);  // works on the entry with the argument

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Passes the 4 bytes
// after the marked entry's start and the argument to 0x1408ab100.
void FUN_140886ac0(void* owner, EntryByteStack* stack, void* argument)
{
    FUN_1408ab100(stack->data + (static_cast<uint64_t>(stack->markOffset) + 4), argument);
}
}   // namespace f4m_140886ac0

// @f4 0x140886ae0
namespace f4m_140886ae0 {
struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

void FUN_1408ab100(void*);

void FUN_140886ae0(Object* apArg1)
{
    FUN_1408ab100(&apArg1->m4);
}
}   // namespace f4m_140886ae0

// @f4 0x140886af0
namespace f4m_140886af0 {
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

EntryList* FUN_140886900(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_140886af0(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_140886900(owner);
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
}   // namespace f4m_140886af0

// @f4 0x140886c00
namespace f4m_140886c00 {
// Does nothing (an empty override or callback).
void FUN_140886c00()
{
}
}   // namespace f4m_140886c00

// @f4 0x140886c10
namespace f4m_140886c10 {
// Does nothing (an empty override or callback).
void FUN_140886c10()
{
}
}   // namespace f4m_140886c10

// @f4 0x140886c20
namespace f4m_140886c20 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x140886c20
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update_140886c20

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* g_146a8c8f0;

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// The context the expression evaluates: an empty base is enough, the code only calls a stored member function on it.
class CombatBehaviorContextFlee {
public:
    bool IsFleeing() const;
};

// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};

class CombatBehaviorThread {
public:
    void Ascend();

    uint8_t unk00[0x138];
    const CombatBehaviorTreeNode* pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;  // 0x140
    uint32_t eStatus;                             // 0x148
};

class CombatBehaviorTreeNode {
public:
    uint8_t unk00[0x20];
};

template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update_140886c20(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update_140886c20(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(g_146a8c8f0);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace f4m_140886c20

// @f4 0x140886cb0
namespace f4m_140886cb0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140886cb0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410c64b0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140886cb0 {
    void FUN_140886cb0(BehaviorThread140886cb0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140886cb0::FUN_140886cb0(BehaviorThread140886cb0* thread)
{
    FUN_1410c64b0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140886cb0

// @f4 0x140886cc0
namespace f4m_140886cc0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140886cc0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140882790(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140886cc0 {
    void FUN_140886cc0(BehaviorThread140886cc0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140886cc0::FUN_140886cc0(BehaviorThread140886cc0* thread)
{
    FUN_140882790(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140886cc0

// @f4 0x140886cd0
namespace f4m_140886cd0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140886cd0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140886ce0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140886cd0 {
    void FUN_140886cd0(BehaviorThread140886cd0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140886cd0::FUN_140886cd0(BehaviorThread140886cd0* thread)
{
    FUN_140886ce0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140886cd0

// @f4 0x140886ce0
namespace f4m_140886ce0 {
class CombatMovementRequestEvent;
class CombatBehaviorWaitForMovementRequest;

class CombatBehaviorThread {
public:
    uint8_t unk00[0x148];
    int iStatus;
    uint32_t unk14c;
    uint32_t uiFlags;
    bool GetAscendingUpdate() const;
    void Ascend();
    void Descend(unsigned int);
    void SetFailed(bool);
    bool IsSucceeded() const { return iStatus == 1; }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

template <class T>
class CombatFlagsT {
public:
    T flags;
    bool Get0() const { return (flags & 1) != 0; }
    bool Get1() const { return ((flags >> 1) & 1) != 0; }
};

class CombatBehaviorBranch {
public:
    uint32_t unk00;
};

template <class E>
class CombatBehaviorWaitForEvent;

template <class T, class E>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch {
public:
    CombatFlagsT<unsigned int> Flags;
    void Update();
};

// src: PC_PDB_2019 0x140886ce0
template <class T, class E>
void CombatBehaviorWaitForEventBase<T, E>::Update()
{
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    if (pThread->GetAscendingUpdate()) {
        const bool bSucc = DAT_146a8c8f0->IsSucceeded(); if ((bSucc && Flags.Get1()) || (!bSucc && Flags.Get0())) {
            DAT_146a8c8f0->SetFailed(false);
            Flags.flags |= 4;
            pThread->uiFlags |= 1;
        } else {
            DAT_146a8c8f0->Ascend();
        }
    } else {
        DAT_146a8c8f0->Descend(0);
    }
}

template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::Update();
}   // namespace f4m_140886ce0

// @f4 0x140886d90
namespace f4m_140886d90 {
// Does nothing (an empty override or callback).
void FUN_140886d90()
{
}
}   // namespace f4m_140886d90

// @f4 0x140886da0
namespace f4m_140886da0 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_MovementRequest_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_140886da0

// @f4 0x140886dd0
namespace f4m_140886dd0 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_140886dd0(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_140886dd0(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_140886dd0

// @f4 0x140886de0
namespace f4m_140886de0 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_140886de0(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_140886de0(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_140886de0

// @f4 0x140886df0
namespace f4m_140886df0 {
extern void FUN_1410bf210(void* value);

void FUN_140886df0(void*, void* value)
{
    FUN_1410bf210(value);
}
}   // namespace f4m_140886df0

// @f4 0x140886e00
namespace f4m_140886e00 {
extern void FUN_1410bf220(void* value);

void FUN_140886e00(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_140886e00

// @f4 0x140886e10
namespace f4m_140886e10 {
extern void FUN_1410bf210(void* value);

void FUN_140886e10(void*, void* value)
{
    FUN_1410bf210(value);
}
}   // namespace f4m_140886e10

// @f4 0x140886e20
namespace f4m_140886e20 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140886e20(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140886e20

// @f4 0x140886e40
namespace f4m_140886e40 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140886e40(void **item);
};

bool HolderStub::FUN_140886e40(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140886e40

// @f4 0x140886e80
namespace f4m_140886e80 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_140886e80(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_140886e80(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140886e80

// @f4 0x140886e90
namespace f4m_140886e90 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140886e90(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140886e90

// @f4 0x140886ee0
namespace f4m_140886ee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140886ee0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140886ee0

// @f4 0x140886f30
namespace f4m_140886f30 {
struct Object;

struct Member1_Object
{
	char data[0x7];
};

struct Member10_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x1];
	Member1_Object k1;
	unsigned __int64 u8;
	Member10_Object k10;
	unsigned int u20;
	char pad24[0x4];
	unsigned int u28;
};

void FUN_14088b260();
void FUN_14088ade0(void*);
void FUN_1402f7b50(void*, unsigned int, unsigned int);

Object* FUN_140886f30(Object* apThis)
{
	FUN_14088b260();
	FUN_14088ade0(&apThis->k1);
	apThis->u8 = 0;
	FUN_1402f7b50(&apThis->k10, 0, 0);
	apThis->u20 = 0xffffffff;
	apThis->u28 = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_140886f30
