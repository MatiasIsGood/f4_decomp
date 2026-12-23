// src/f4staging/f4blk_140540000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x14054f000
namespace f4m_14054f000 {
struct TargetObject
{
    uint8_t unk00[0x318];
    void* unk318;
};

extern "C" void* FUN_14054f000(TargetObject* self)
{
    void* ptr = self->unk318;

    if (ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)ptr + 0x48;
        return adjusted_ptr;
    }

    return nullptr;
}
}   // namespace f4m_14054f000

// @f4 0x14054f020
namespace f4m_14054f020 {
// Returns the object itself.
void* FUN_14054f020(void* self) { return self; }
}   // namespace f4m_14054f020

// @f4 0x14054f030
namespace f4m_14054f030 {
extern uint64_t DAT_145a544d0;

uint64_t FUN_14054f030()
{
    return DAT_145a544d0;
}
}   // namespace f4m_14054f030

// @f4 0x14054f040
namespace f4m_14054f040 {
uint64_t FUN_14054f040(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    return value2 + (static_cast<uint64_t>((value1 - 1)) * 4);
}
}   // namespace f4m_14054f040

// @f4 0x14054f050
namespace f4m_14054f050 {
extern uint64_t DAT_145c08f60;

uint64_t FUN_14054f050()
{
    return DAT_145c08f60;
}
}   // namespace f4m_14054f050

// @f4 0x14054f060
namespace f4m_14054f060 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* FUN_14054f060(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_14054f060

// @f4 0x14054f070
namespace f4m_14054f070 {
extern uint8_t DAT_146721bc5;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the byte global 0x146721bc5.
uint8_t FUN_14054f070()
{
    return DAT_146721bc5;
}
}   // namespace f4m_14054f070

// @f4 0x14054f080
namespace f4m_14054f080 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
};


void FUN_14054f080(Object* apArg1)
{
    apArg1->vf16();
}
}   // namespace f4m_14054f080

// @f4 0x14054f090
namespace f4m_14054f090 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054f090 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054f090(Owner_14054f090* p) { return p->value; }
}   // namespace f4m_14054f090

// @f4 0x14054f0a0
namespace f4m_14054f0a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_14054f0a0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14054f0a0

// @f4 0x14054f0b0
namespace f4m_14054f0b0 {
struct FUN_14054f0b0_Entry {
    uint64_t key;
    uint64_t next;
};

struct FUN_14054f0b0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Takes a free slot from the table by walking its free cursor backwards; returns null when none are free.
FUN_14054f0b0_Entry* FUN_14054f0b0(FUN_14054f0b0_Table* table, FUN_14054f0b0_Entry* entries)
{
    FUN_14054f0b0_Entry* result = 0;
    if (table->freeCount) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            FUN_14054f0b0_Entry* entry = &entries[table->freeCursor];
            if (entry->next == 0) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14054f0b0

// @f4 0x14054f100
namespace f4m_14054f100 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14054f100(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14054f100

// @f4 0x14054f110
namespace f4m_14054f110 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_14054f110(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14054f110

// @f4 0x14054f130
namespace f4m_14054f130 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_14054f130(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14054f130

// @f4 0x14054f150
namespace f4m_14054f150 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_14054f150(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14054f150

// @f4 0x14054f170
namespace f4m_14054f170 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_14054f170(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14054f170

// @f4 0x14054f190
namespace f4m_14054f190 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_14054f190(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_14054f190

// @f4 0x14054f1a0
namespace f4m_14054f1a0 {
extern void* DAT_145edb640;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145edb640.
void* FUN_14054f1a0()
{
    return &DAT_145edb640;
}
}   // namespace f4m_14054f1a0

// @f4 0x14054f1b0
namespace f4m_14054f1b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054f1b0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054f1b0(Owner_14054f1b0* p) { return p->value; }
}   // namespace f4m_14054f1b0

// @f4 0x14054f1c0
namespace f4m_14054f1c0 {
// FUN_14054f1c0: entry a_index of the pointer array at +0x20, or null when a_index is not below the count at +0x30.
// src: reasoned (name unknown)
struct Object_14054f1c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void**   data;  // 20
    uint32_t capacity;  // 28
    uint32_t unk2C;  // 2C
    uint32_t count;  // 30

    void* FUN_14054f1c0(uint32_t a_index);
};

void* Object_14054f1c0::FUN_14054f1c0(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_14054f1c0

// @f4 0x14054f1e0
namespace f4m_14054f1e0 {
extern void* DAT_146721a60;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x146721a60.
void* FUN_14054f1e0()
{
    return DAT_146721a60;
}
}   // namespace f4m_14054f1e0

// @f4 0x14054f1f0
namespace f4m_14054f1f0 {
extern uint8_t DAT_1459db488;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the byte global 0x1459db488.
uint8_t FUN_14054f1f0()
{
    return DAT_1459db488;
}
}   // namespace f4m_14054f1f0

// @f4 0x14054f200
namespace f4m_14054f200 {
struct Obj { char m_pad[1]; };
Obj* FUN_14054f200(Obj* self) { return (Obj*)((char*)self + 0x138); }
}   // namespace f4m_14054f200

// @f4 0x14054f210
namespace f4m_14054f210 {
extern uint32_t DAT_145adb4a8; // the default value

struct Object_14054f210
{
    Object_14054f210* FUN_14054f210();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object_14054f210* Object_14054f210::FUN_14054f210()
{
    value = DAT_145adb4a8;
    return this;
}
}   // namespace f4m_14054f210

// @f4 0x14054f220
namespace f4m_14054f220 {
// Reads a byte field from an object. // src: reasoned name

unsigned char FUN_14054f220(void* unused, void* self)
{
    return *(unsigned char*)((char*)self + 0x3d);
}
}   // namespace f4m_14054f220

// @f4 0x14054f230
namespace f4m_14054f230 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0xA8.
uint8_t FUN_14054f230(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0xA8);
}
}   // namespace f4m_14054f230

// @f4 0x14054f240
namespace f4m_14054f240 {
extern void* DAT_145a544c0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x145a544c0.
void* FUN_14054f240()
{
    return DAT_145a544c0;
}
}   // namespace f4m_14054f240

// @f4 0x14054f250
namespace f4m_14054f250 {
extern "C" uint64_t FUN_14054f250(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_14054f250

// @f4 0x14054f270
namespace f4m_14054f270 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14054f270(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14054f270

// @f4 0x14054f280
namespace f4m_14054f280 {
struct EventBinding
{
    uint64_t state[13];
};

struct EventRegistration
{
    uint64_t registrationState[7];
    EventBinding binding;
    bool registered;
};

struct EventSource;
struct EventHandler;
extern EventSource DAT_145c08f00;
extern EventHandler DAT_145c08ef8;

void FUN_1401ed8b0(EventBinding* binding, EventSource* source);
void FUN_141b9a670(EventBinding* binding, uint32_t eventCode, EventHandler* handler);

void FUN_14054f280(EventRegistration* registration, uint32_t event)
{
    if (!registration->registered)
        FUN_1401ed8b0(&registration->binding, &DAT_145c08f00);

    FUN_141b9a670(&registration->binding, (static_cast<uint32_t>(static_cast<uint8_t>(event)) << 16) | 0xff00,
                  &DAT_145c08ef8);
    registration->registered = true;
}
}   // namespace f4m_14054f280

// @f4 0x14054f3c0
namespace f4m_14054f3c0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14054f3c0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14054f3c0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14054f3c0::FUN_14054f3c0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14054f3c0

// @f4 0x14054f400
namespace f4m_14054f400 {
struct DispatchView14054f400 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView14054f400* view, uint32_t index, uint32_t width);

void FUN_14054f400(void* self, uint32_t index)
{
    DispatchView14054f400 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_14054f400

// @f4 0x14054f440
namespace f4m_14054f440 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14054f440 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14054f440(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14054f440::FUN_14054f440(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14054f440

// @f4 0x14054f480
namespace f4m_14054f480 {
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

    void FUN_14054f480(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14054f480(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 4);
}
}   // namespace f4m_14054f480

// @f4 0x14054f4c0
namespace f4m_14054f4c0 {
struct DispatchView14054f4c0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView14054f4c0* view, uint32_t index, uint32_t width);

void FUN_14054f4c0(void* self, uint32_t index)
{
    DispatchView14054f4c0 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_14054f4c0

// @f4 0x14054f500
namespace f4m_14054f500 {
struct DispatchView14054f500 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView14054f500* view, uint32_t index, uint32_t width);

void FUN_14054f500(void* self, uint32_t index)
{
    DispatchView14054f500 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_14054f500

// @f4 0x14054f5e0
namespace f4m_14054f5e0 {
class BSScrapArrayAllocator {
public:
    void* unk0;
    void* data;
    uint32_t capacity;
};

union VariableValue {
    void* ptr;
    uint32_t num;
};

struct Variable {
    VariableValue value;
    void* next;
};

class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

bool FUN_141b10d50(void*, void*, int, int);

bool FUN_14054f5e0(BSTArray* self, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    unsigned int maxSize = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    self->size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    bool result = FUN_141b10d50(&self->size, &functor, maxSize, 16);
    if (result && aiInitialSize != 0)
    {
        Variable* p = (Variable*)self->data;
        uint64_t count = aiInitialSize;
        do
        {
            if (p != nullptr)
            {
                p->value.ptr = nullptr;
                (&p->value.num)[0] = 0;
                p->next = nullptr;
            }
            p = (Variable*)((uint8_t*)p + 16);
        } while (--count != 0);
        self->size = aiInitialSize;
    }
    return result;
}
}   // namespace f4m_14054f5e0

// @f4 0x14054f690
namespace f4m_14054f690 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_14054a150(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_14054f690(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[0x6f8 / 8]);
    if (ptr != nullptr) {
        FUN_14054a150(ptr + 8);
        HeapFree(ptr);
        self[0x6f8 / 8] = nullptr;
        return;
    }
    self[0x6f8 / 8] = nullptr;
}
}   // namespace f4m_14054f690

// @f4 0x14054f720
namespace f4m_14054f720 {
// Does nothing (an empty override or callback).
void FUN_14054f720()
{
}
}   // namespace f4m_14054f720

// @f4 0x14054f730
namespace f4m_14054f730 {
// Does nothing (an empty override or callback).
void FUN_14054f730()
{
}
}   // namespace f4m_14054f730

// @f4 0x14054f740
namespace f4m_14054f740 {
struct Object_14054f740
{
    void FUN_14054f740();

    uint8_t unk00[0x58];
    uint32_t value; // 0x58
};

// Sets the field at 0x58 to 2.
void Object_14054f740::FUN_14054f740()
{
    value = 2;
}
}   // namespace f4m_14054f740

// @f4 0x14054f750
namespace f4m_14054f750 {
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char* dest, size_t destSize, const char* src);
extern "C" void* DAT_142c17fe0;

struct Cls_14054f750 {
    void* vtable;
    char buf[0x104];
};

extern "C" void FUN_14054f750(Cls_14054f750* self, const char* src, uint8_t flag)
{
    if (src != nullptr) {
        if (src != self->buf) {
            strcpy_s(self->buf, 0x104, src);
        }
    } else {
        self->buf[0] = 0;
    }
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(Cls_14054f750*, uint8_t);
    Fn fn = reinterpret_cast<Fn>(vt[5]);
    fn(self, flag);
}
}   // namespace f4m_14054f750

// @f4 0x14054f7d0
namespace f4m_14054f7d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool FUN_14054f7d0(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_14054f7d0

// @f4 0x14054f930
namespace f4m_14054f930 {
class IUIMessageData;

IUIMessageData* FUN_14054f930(IUIMessageData* self)
{
    return self;
}
}   // namespace f4m_14054f930

// @f4 0x14054f940
namespace f4m_14054f940 {
class IUIMessageData;

IUIMessageData* FUN_14054f940(IUIMessageData* self)
{
    return self;
}
}   // namespace f4m_14054f940

// @f4 0x14054f950
namespace f4m_14054f950 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0xF9C.
float FUN_14054f950(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0xF9C);
}
}   // namespace f4m_14054f950

// @f4 0x14054f960
namespace f4m_14054f960 {
class NiAVObject {
public:
    bool FUN_14054f960();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_14054f960()
{
    return flags == 0;
}
}   // namespace f4m_14054f960

// @f4 0x14054f970
namespace f4m_14054f970 {
struct CellCoord_14054f970 {
    uint32_t x;   
    uint32_t y;   
};

struct CellGrid_14054f970 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t gridX;      
    uint32_t gridY;      
    uint64_t unk48;
    void** cells;        
};

void* FUN_14054f970(CellGrid_14054f970* grid)
{
    uint32_t gy = grid->gridY;
    uint32_t gx = grid->gridX;

    uint64_t a = (gy >> 10) & 0x3ff;
    uint64_t b = (gx >> 8) & 0x3ff;
    uint64_t c = gy & 0x3ff;
    uint64_t d = (gy >> 20) & 0x1ff;
    uint64_t e = (gx >> 3) & 0x1f;

    uint64_t index = (a * 3 + b + c) * 3 + d + e;
    return &grid->cells[index];
}
}   // namespace f4m_14054f970

// @f4 0x14054f9d0
namespace f4m_14054f9d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint8_t unk4C;
};

unsigned int FUN_14054f9d0(UnkObject* self) {
    return self->unk4C;
}
}   // namespace f4m_14054f9d0

// @f4 0x14054f9e0
namespace f4m_14054f9e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

unsigned int FUN_14054f9e0(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_14054f9e0

// @f4 0x14054f9f0
namespace f4m_14054f9f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054f9f0 {
    uint8_t unknown0[16];
    int value;
};

// Reads the value through argument 1.
int FUN_14054f9f0(Owner_14054f9f0* p) { return p->value; }
}   // namespace f4m_14054f9f0

// @f4 0x14054fa00
namespace f4m_14054fa00 {
struct Obj { char m_pad[1]; };
Obj* FUN_14054fa00(Obj* self) { return (Obj*)((char*)self + 0x30c); }
}   // namespace f4m_14054fa00

// @f4 0x14054fa10
namespace f4m_14054fa10 {
extern uint8_t DAT_1436da580;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the byte global 0x1436da580.
uint8_t FUN_14054fa10()
{
    return DAT_1436da580;
}
}   // namespace f4m_14054fa10

// @f4 0x14054fa20
namespace f4m_14054fa20 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0xF8C.
float FUN_14054fa20(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0xF8C);
}
}   // namespace f4m_14054fa20

// @f4 0x14054fa30
namespace f4m_14054fa30 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0xF88.
float FUN_14054fa30(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0xF88);
}
}   // namespace f4m_14054fa30

// @f4 0x14054fa40
namespace f4m_14054fa40 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0xFA5.
uint8_t FUN_14054fa40(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0xFA5);
}
}   // namespace f4m_14054fa40

// @f4 0x14054fa50
namespace f4m_14054fa50 {
// FUN_14054fa50: reports whether the object's count field is non-zero.
// Target's real name is unknown (no provenance source), hence the placeholder (Q9).
struct FUN_14054fa50_Arg {
    char     _pad0[0x30];   // 0x00..0x2F: preceding fields, not read here
    uint32_t count;         // 0x30
};

bool FUN_14054fa50(FUN_14054fa50_Arg* obj) {
    return obj->count > 0;
}
}   // namespace f4m_14054fa50

// @f4 0x14054fa60
namespace f4m_14054fa60 {
struct Obj {
    char m_pad_0x0[0x318];
    void* m_value;
};

void* FUN_14054fa60(Obj* self) { return self->m_value; }
}   // namespace f4m_14054fa60

// @f4 0x14054fa70
namespace f4m_14054fa70 {
struct Obj {
    char m_pad[0x88];
    int m_value;
};

int FUN_14054fa70(Obj* self) { return self->m_value; }
}   // namespace f4m_14054fa70

// @f4 0x14054fa80
namespace f4m_14054fa80 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0xF98.
float FUN_14054fa80(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0xF98);
}
}   // namespace f4m_14054fa80

// @f4 0x14054fa90
namespace f4m_14054fa90 {
extern uint32_t DAT_14374ab74;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the 32-bit global 0x14374ab74.
uint32_t FUN_14054fa90()
{
    return DAT_14374ab74;
}
}   // namespace f4m_14054fa90

// @f4 0x14054faa0
namespace f4m_14054faa0 {
uint64_t FUN_14054faa0(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    return value2 + ((static_cast<uint64_t>((static_cast<uint32_t>((static_cast<uint64_t>(value1) >> 8)) & 0x3ff)) + (static_cast<uint64_t>((static_cast<uint32_t>((static_cast<uint64_t>(value1) >> 8)) & 0x3ff)) * 2) + static_cast<uint64_t>((static_cast<uint32_t>((static_cast<uint64_t>(value1) >> 3)) & 0x1f))) * 8);
}
}   // namespace f4m_14054faa0

// @f4 0x14054fad0
namespace f4m_14054fad0 {
extern void* DAT_1459da1f0;

bool FUN_14054fad0()
{
    return DAT_1459da1f0 != 0;
}
}   // namespace f4m_14054fad0

// @f4 0x14054fae0
namespace f4m_14054fae0 {
extern void* DAT_1459da200;

bool FUN_14054fae0()
{
    return DAT_1459da200 != 0;
}
}   // namespace f4m_14054fae0

// @f4 0x14054faf0
namespace f4m_14054faf0 {
extern void* DAT_1459da1f8;

bool FUN_14054faf0()
{
    return DAT_1459da1f8 != 0;
}
}   // namespace f4m_14054faf0

// @f4 0x14054fb00
namespace f4m_14054fb00 {
extern void* DAT_1459da1f0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da1f0.
void* FUN_14054fb00()
{
    return DAT_1459da1f0;
}
}   // namespace f4m_14054fb00

// @f4 0x14054fb10
namespace f4m_14054fb10 {
extern void* DAT_1459da200;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da200.
void* FUN_14054fb10()
{
    return DAT_1459da200;
}
}   // namespace f4m_14054fb10

// @f4 0x14054fb20
namespace f4m_14054fb20 {
extern void* DAT_1459da210;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da210.
void* FUN_14054fb20()
{
    return DAT_1459da210;
}
}   // namespace f4m_14054fb20

// @f4 0x14054fb30
namespace f4m_14054fb30 {
extern void* DAT_1459da220;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da220.
void* FUN_14054fb30()
{
    return DAT_1459da220;
}
}   // namespace f4m_14054fb30

// @f4 0x14054fb40
namespace f4m_14054fb40 {
extern void* DAT_1459da228;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da228.
void* FUN_14054fb40()
{
    return DAT_1459da228;
}
}   // namespace f4m_14054fb40

// @f4 0x14054fb50
namespace f4m_14054fb50 {
extern void* DAT_1459da1f8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da1f8.
void* FUN_14054fb50()
{
    return DAT_1459da1f8;
}
}   // namespace f4m_14054fb50

// @f4 0x14054fb60
namespace f4m_14054fb60 {
extern void* DAT_1459da218;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da218.
void* FUN_14054fb60()
{
    return DAT_1459da218;
}
}   // namespace f4m_14054fb60

// @f4 0x14054fb70
namespace f4m_14054fb70 {
extern void* DAT_1459da230;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da230.
void* FUN_14054fb70()
{
    return DAT_1459da230;
}
}   // namespace f4m_14054fb70

// @f4 0x14054fb80
namespace f4m_14054fb80 {
extern void* DAT_1459da208;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da208.
void* FUN_14054fb80()
{
    return DAT_1459da208;
}
}   // namespace f4m_14054fb80

// @f4 0x14054fb90
namespace f4m_14054fb90 {
extern void* DAT_1459da1f0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da1f0.
void* FUN_14054fb90()
{
    return DAT_1459da1f0;
}
}   // namespace f4m_14054fb90

// @f4 0x14054fba0
namespace f4m_14054fba0 {
extern void* DAT_1459da200;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da200.
void* FUN_14054fba0()
{
    return DAT_1459da200;
}
}   // namespace f4m_14054fba0

// @f4 0x14054fbb0
namespace f4m_14054fbb0 {
extern void* DAT_1459da210;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da210.
void* FUN_14054fbb0()
{
    return DAT_1459da210;
}
}   // namespace f4m_14054fbb0

// @f4 0x14054fbc0
namespace f4m_14054fbc0 {
extern void* DAT_1459da220;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da220.
void* FUN_14054fbc0()
{
    return DAT_1459da220;
}
}   // namespace f4m_14054fbc0

// @f4 0x14054fbd0
namespace f4m_14054fbd0 {
extern void* DAT_1459da228;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da228.
void* FUN_14054fbd0()
{
    return DAT_1459da228;
}
}   // namespace f4m_14054fbd0

// @f4 0x14054fbe0
namespace f4m_14054fbe0 {
extern void* DAT_1459da1f8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da1f8.
void* FUN_14054fbe0()
{
    return DAT_1459da1f8;
}
}   // namespace f4m_14054fbe0

// @f4 0x14054fbf0
namespace f4m_14054fbf0 {
extern void* DAT_1459da218;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da218.
void* FUN_14054fbf0()
{
    return DAT_1459da218;
}
}   // namespace f4m_14054fbf0

// @f4 0x14054fc00
namespace f4m_14054fc00 {
extern void* DAT_1459da230;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da230.
void* FUN_14054fc00()
{
    return DAT_1459da230;
}
}   // namespace f4m_14054fc00

// @f4 0x14054fc10
namespace f4m_14054fc10 {
extern void* DAT_1459da208;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x1459da208.
void* FUN_14054fc10()
{
    return DAT_1459da208;
}
}   // namespace f4m_14054fc10

// @f4 0x14054fc20
namespace f4m_14054fc20 {
extern void* DAT_1459da1f0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da1f0.
void* FUN_14054fc20()
{
    return &DAT_1459da1f0;
}
}   // namespace f4m_14054fc20

// @f4 0x14054fc30
namespace f4m_14054fc30 {
extern void* DAT_1459da200;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da200.
void* FUN_14054fc30()
{
    return &DAT_1459da200;
}
}   // namespace f4m_14054fc30

// @f4 0x14054fc40
namespace f4m_14054fc40 {
extern void* DAT_1459da210;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da210.
void* FUN_14054fc40()
{
    return &DAT_1459da210;
}
}   // namespace f4m_14054fc40

// @f4 0x14054fc50
namespace f4m_14054fc50 {
extern void* DAT_1459da220;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da220.
void* FUN_14054fc50()
{
    return &DAT_1459da220;
}
}   // namespace f4m_14054fc50

// @f4 0x14054fc60
namespace f4m_14054fc60 {
extern void* DAT_1459da228;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da228.
void* FUN_14054fc60()
{
    return &DAT_1459da228;
}
}   // namespace f4m_14054fc60

// @f4 0x14054fc70
namespace f4m_14054fc70 {
extern void* DAT_1459da1f8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da1f8.
void* FUN_14054fc70()
{
    return &DAT_1459da1f8;
}
}   // namespace f4m_14054fc70

// @f4 0x14054fc80
namespace f4m_14054fc80 {
extern void* DAT_1459da218;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da218.
void* FUN_14054fc80()
{
    return &DAT_1459da218;
}
}   // namespace f4m_14054fc80

// @f4 0x14054fc90
namespace f4m_14054fc90 {
extern void* DAT_1459da230;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da230.
void* FUN_14054fc90()
{
    return &DAT_1459da230;
}
}   // namespace f4m_14054fc90

// @f4 0x14054fca0
namespace f4m_14054fca0 {
extern void* DAT_1459da208;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459da208.
void* FUN_14054fca0()
{
    return &DAT_1459da208;
}
}   // namespace f4m_14054fca0

// @f4 0x14054fcb0
namespace f4m_14054fcb0 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool DwordAt30DiffersWithFFFFFFFF(const uint32_t* fields) {
    return fields[12] != 0xffffffff;
}
}   // namespace f4m_14054fcb0

// @f4 0x14054fcc0
namespace f4m_14054fcc0 {
void FUN_14124e7f0(void*, int);

void FUN_14054fcc0(void* apArg1)
{
    FUN_14124e7f0(apArg1, 3);
}
}   // namespace f4m_14054fcc0

// @f4 0x14054fcd0
namespace f4m_14054fcd0 {
// Returns the object itself.
void* FUN_14054fcd0(void* self) { return self; }
}   // namespace f4m_14054fcd0

// @f4 0x14054fce0
namespace f4m_14054fce0 {
// Returns the object itself.
void* FUN_14054fce0(void* self) { return self; }
}   // namespace f4m_14054fce0

// @f4 0x14054fcf0
namespace f4m_14054fcf0 {
// Returns the object itself.
void* FUN_14054fcf0(void* self) { return self; }
}   // namespace f4m_14054fcf0

// @f4 0x14054fd00
namespace f4m_14054fd00 {
// Returns the object itself.
void* FUN_14054fd00(void* self) { return self; }
}   // namespace f4m_14054fd00

// @f4 0x14054fd10
namespace f4m_14054fd10 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054fd10 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054fd10(Owner_14054fd10* p) { return p->value; }
}   // namespace f4m_14054fd10

// @f4 0x14054fd20
namespace f4m_14054fd20 {
// Returns the object itself.
void* FUN_14054fd20(void* self) { return self; }
}   // namespace f4m_14054fd20

// @f4 0x14054fd30
namespace f4m_14054fd30 {
// Returns the object itself.
void* FUN_14054fd30(void* self) { return self; }
}   // namespace f4m_14054fd30

// @f4 0x14054fd40
namespace f4m_14054fd40 {
// Returns the object itself.
void* FUN_14054fd40(void* self) { return self; }
}   // namespace f4m_14054fd40

// @f4 0x14054fd50
namespace f4m_14054fd50 {
// Returns the object itself.
void* FUN_14054fd50(void* self) { return self; }
}   // namespace f4m_14054fd50

// @f4 0x14054fd60
namespace f4m_14054fd60 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054fd60 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14054fd60(Owner_14054fd60* p) { return p->value; }
}   // namespace f4m_14054fd60

// @f4 0x14054fd70
namespace f4m_14054fd70 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054fd70 {
    uint8_t unknown0[40];
    int value;
};

// Reads the value through argument 1.
int FUN_14054fd70(Owner_14054fd70* p) { return p->value; }
}   // namespace f4m_14054fd70

// @f4 0x14054fd80
namespace f4m_14054fd80 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x100.
float FUN_14054fd80(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x100);
}
}   // namespace f4m_14054fd80

// @f4 0x14054fd90
namespace f4m_14054fd90 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x104.
float FUN_14054fd90(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x104);
}
}   // namespace f4m_14054fd90

// @f4 0x14054fda0
namespace f4m_14054fda0 {
// src: reasoned — uses a cached length unless the word contains the scan
// sentinel.
uint64_t GetCachedTextLength256(const void *buffer) {
  const uint8_t *data = static_cast<const uint8_t *>(buffer);
  uint16_t length = *reinterpret_cast<const uint16_t *>(data + 0x208);
  if (length == 0xFFFF) {
    return static_cast<uint32_t>(
        strlen(*reinterpret_cast<const char *const *>(data + 0x200)));
  }
  return length;
}
}   // namespace f4m_14054fda0

// @f4 0x14054fdd0
namespace f4m_14054fdd0 {
// src: reasoned — uses a cached length unless the word contains the scan
// sentinel.
uint64_t GetCachedTextLength512(const void *buffer) {
  const uint8_t *data = static_cast<const uint8_t *>(buffer);
  uint16_t length = *reinterpret_cast<const uint16_t *>(data + 0x408);
  if (length == 0xFFFF) {
    return static_cast<uint32_t>(
        strlen(*reinterpret_cast<const char *const *>(data + 0x400)));
  }
  return length;
}
}   // namespace f4m_14054fdd0

// @f4 0x14054fe00
namespace f4m_14054fe00 {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt20A(const uint16_t* fields) {
    return fields[261];
}
}   // namespace f4m_14054fe00

// @f4 0x14054fe10
namespace f4m_14054fe10 {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt40A(const uint16_t* fields) {
    return fields[517];
}
}   // namespace f4m_14054fe10

// @f4 0x14054fe20
namespace f4m_14054fe20 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x248.
uint8_t FUN_14054fe20(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x248);
}
}   // namespace f4m_14054fe20

// @f4 0x14054fe30
namespace f4m_14054fe30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14054fe30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14054fe30

// @f4 0x14054fe40
namespace f4m_14054fe40 {
struct Obj { char m_pad[1]; };
Obj* FUN_14054fe40(Obj* self) { return (Obj*)((char*)self + 0x208); }
}   // namespace f4m_14054fe40

// @f4 0x14054fe50
namespace f4m_14054fe50 {
struct Object;

struct Object
{
	char pad00[0x40];
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	char pad4c[0x4];
	unsigned __int64 u50;
};



unsigned __int64 FUN_14054fe50(Object* apThis)
{

	return apThis->u50 + (((((((((unsigned __int64)((unsigned int)((unsigned __int64)apThis->u44 >> 0xa) & 0x3ff) * 3) + (unsigned __int64)((unsigned int)((unsigned __int64)apThis->u40 >> 8) & 0x3ff)) + (unsigned __int64)(apThis->u44 & 0x3ff)) * 3) + (unsigned __int64)(apThis->u48 & 0x7ff)) + (unsigned __int64)((unsigned int)((unsigned __int64)apThis->u44 >> 0x14) & 0x1ff)) + (unsigned __int64)((unsigned int)((unsigned __int64)apThis->u40 >> 3) & 0x1f)) * 8);
}
}   // namespace f4m_14054fe50

// @f4 0x14054fec0
namespace f4m_14054fec0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt10EBy1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[135]) & 0x1;
}
}   // namespace f4m_14054fec0

// @f4 0x14054fed0
namespace f4m_14054fed0 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0xFA6.
uint8_t FUN_14054fed0(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0xFA6);
}
}   // namespace f4m_14054fed0

// @f4 0x14054fee0
namespace f4m_14054fee0 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x227.
uint8_t FUN_14054fee0(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x227);
}
}   // namespace f4m_14054fee0

// @f4 0x14054fef0
namespace f4m_14054fef0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054fef0 {
    uint8_t unknown0[24];
    int value;
};

// Reads the value through argument 1.
int FUN_14054fef0(Owner_14054fef0* p) { return p->value; }
}   // namespace f4m_14054fef0

// @f4 0x14054ff00
namespace f4m_14054ff00 {
struct FUN_14054ff00_Struct {
    uint8_t unk00[0x40];
    uint32_t unk40;
    uint32_t unk44;
    uint8_t unk48[0x8];
    uint64_t* unk50;
};

extern "C" uint64_t* FUN_14054ff00(FUN_14054ff00_Struct* self)
{
    uint64_t r8 = self->unk40;
    uint64_t rdx = self->unk44;
    uint64_t rax = r8;
    rdx &= 0x3FF;
    r8 >>= 3;
    rax >>= 8;
    r8 &= 0x1F;
    rax &= 0x3FF;
    rdx += rax;
    uint64_t* p = self->unk50;
    rdx = rdx * 3 + r8;
    return p + rdx;
}
}   // namespace f4m_14054ff00

// @f4 0x14054ff40
namespace f4m_14054ff40 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0xC4.
uint8_t FUN_14054ff40(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0xC4);
}
}   // namespace f4m_14054ff40

// @f4 0x14054ff50
namespace f4m_14054ff50 {
struct ObjectWithPointer38 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *pointer38;
};

void *FUN_14054ff50(ObjectWithPointer38 *object) { return object->pointer38; }
}   // namespace f4m_14054ff50

// @f4 0x14054ff60
namespace f4m_14054ff60 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x216.
uint8_t FUN_14054ff60(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x216);
}
}   // namespace f4m_14054ff60

// @f4 0x14054ff70
namespace f4m_14054ff70 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x215.
uint8_t FUN_14054ff70(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x215);
}
}   // namespace f4m_14054ff70

// @f4 0x14054ff80
namespace f4m_14054ff80 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x214.
uint8_t FUN_14054ff80(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x214);
}
}   // namespace f4m_14054ff80

// @f4 0x14054ff90
namespace f4m_14054ff90 {
extern void* DAT_145adb408;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the pointer stored in global 0x145adb408.
void* FUN_14054ff90()
{
    return DAT_145adb408;
}
}   // namespace f4m_14054ff90

// @f4 0x14054ffa0
namespace f4m_14054ffa0 {
extern __declspec(thread) uint64_t DAT_146a8c878;

uint64_t FUN_14054ffa0()
{
    const uint64_t value241 = DAT_146a8c878;
    return value241;
}
}   // namespace f4m_14054ffa0

// @f4 0x14054ffc0
namespace f4m_14054ffc0 {
int FUN_14054ffc0(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *nested = *reinterpret_cast<void *const *>(bytes + 0x38);
  if (nested) {
    return *reinterpret_cast<const uint32_t *>(
        static_cast<const char *>(nested) + 0x10);
  }
  return 0;
}
}   // namespace f4m_14054ffc0

// @f4 0x14054ffd0
namespace f4m_14054ffd0 {
struct FUN_14054ffd0_Object {
    uint8_t base[0x354];
    uint32_t value;
};

// Returns the 32-bit field at offset 0x354.
uint32_t FUN_14054ffd0(FUN_14054ffd0_Object* object)
{
    return object->value;
}
}   // namespace f4m_14054ffd0

// @f4 0x14054ffe0
namespace f4m_14054ffe0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14054ffe0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int FUN_14054ffe0(Owner_14054ffe0* p) { return p->value; }
}   // namespace f4m_14054ffe0

// @f4 0x14054fff0
namespace f4m_14054fff0 {
extern void* DAT_1458d4e60;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458d4e60.
void* FUN_14054fff0()
{
    return &DAT_1458d4e60;
}
}   // namespace f4m_14054fff0
