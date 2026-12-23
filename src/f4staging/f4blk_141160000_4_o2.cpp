// src/f4staging/f4blk_141160000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <new>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141164010
namespace f4m_141164010 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int FUN_141164010(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_141164010

// @f4 0x141164020
namespace f4m_141164020 {
void FUN_141164230();

void FUN_141164020(void)
{
    FUN_141164230();
    return;
}
}   // namespace f4m_141164020

// @f4 0x141164100
namespace f4m_141164100 {
struct CombatController;

// The state of the concentration-spell behavior on a thread's stack.  src: RTTI (name of the owning node's object)
struct CombatBehaviorCastConcentrationSpell {
    CombatBehaviorCastConcentrationSpell() : unk00(-FLT_MAX), unk04(-FLT_MAX), unk08(false) {}

    void FUN_140e8f110(CombatController* controller);

    float unk00;
    float unk04;
    bool unk08;
};

void FUN_140d06e20(CombatController* controller, bool* flag, uint32_t unknown1, uint32_t unknown2);

// A behavior thread: a byte stack of behavior objects and the offset of the current one.
struct CombatBehaviorThread {
    void FUN_14086c050(uint32_t size);

    // Makes room for one more object on the stack and returns where it goes.
    template <class Type>
    Type* Push()
    {
        uint32_t newSize = size + sizeof(Type);
        FUN_14086c050(newSize);
        uint32_t offset = size;
        size = newSize;
        return reinterpret_cast<Type*>(buffer + offset);
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t current;
};

struct CombatBehaviorTreeNodeObject {
    void FUN_141164100(CombatBehaviorThread* thread, CombatController* controller);
};

// Enters the node: builds the behavior object on the thread's stack, then starts the current object and reports
// its flag to the controller.
void CombatBehaviorTreeNodeObject::FUN_141164100(CombatBehaviorThread* thread, CombatController* controller)
{
    new (thread->Push<CombatBehaviorCastConcentrationSpell>()) CombatBehaviorCastConcentrationSpell;

    CombatBehaviorCastConcentrationSpell* object =
        reinterpret_cast<CombatBehaviorCastConcentrationSpell*>(thread->buffer + thread->current);
    object->FUN_140e8f110(controller);
    FUN_140d06e20(controller, &object->unk08, 1, 1);
}
}   // namespace f4m_141164100

// @f4 0x141164180
namespace f4m_141164180 {
struct ScriptStack;
void FUN_14086c050(ScriptStack* stack, uint32_t size);

struct StackBounds {
    __forceinline StackBounds() : minimum(-3.402823466e+38f), maximum(-3.402823466e+38f), valid(false) {}

    float minimum;
    float maximum;
    bool valid;
};

struct ScriptStack {
    uint8_t* base;
    uint32_t unk08;
    uint32_t top;
    uint8_t unk10[0x110];
    uint32_t frameOffset;
};

struct StackFrame;
struct ScriptArgs;
void FUN_140e8f110(StackFrame* frame, ScriptArgs* args);
void FUN_140d06e20(ScriptArgs* args, void* data, uint32_t a, uint32_t b);

struct BoundsPusher {
    void FUN_141164180(ScriptStack* stack, ScriptArgs* args);
};

// Pushes empty bounds and binds the arguments to the current frame.
void BoundsPusher::FUN_141164180(ScriptStack* stack, ScriptArgs* args) {
    uint32_t newTop = stack->top + sizeof(StackBounds);
    FUN_14086c050(stack, newTop);
    uint32_t offset = stack->top;
    stack->top = newTop;
    new (stack->base + offset) StackBounds();
    StackFrame* frame = reinterpret_cast<StackFrame*>(stack->base + stack->frameOffset);
    FUN_140e8f110(frame, args);
    FUN_140d06e20(args, reinterpret_cast<uint8_t*>(frame) + 8, 1, 1);
}
}   // namespace f4m_141164180

// @f4 0x141164200
namespace f4m_141164200 {
void FUN_14086c050(void*, int);

void FUN_141164200(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_141164200

// @f4 0x141164230
namespace f4m_141164230 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* FUN_141164350(void*);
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
    void FUN_141164230(void* arg2);
};

void Context140886780::FUN_141164230(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)FUN_141164350(arg1);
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
}   // namespace f4m_141164230

// @f4 0x141164350
namespace f4m_141164350 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142bec9c0();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray_141164350 {
    SingletonArray_141164350() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long DAT_145ad9960;
extern uint32_t DAT_145ad9988;
extern SingletonArray_141164350 DAT_145ad9968;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray_141164350* GetSingletonArray_141164350()
{
    long state = DAT_145ad9960;
    if (state != 2) {
        state = _InterlockedCompareExchange(&DAT_145ad9960, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = DAT_145ad9960;
            } while (state == 1);
        }
    }
    if (!(DAT_145ad9988 & 1)) {
        DAT_145ad9988 |= 1;
        DAT_145ad9968.SingletonArray_141164350::SingletonArray_141164350();
        FUN_142936bcc(FUN_142bec9c0);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145ad9960 = 2;
    }
    return &DAT_145ad9968;
}
}   // namespace f4m_141164350

// @f4 0x141164460
namespace f4m_141164460 {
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
void FUN_14115f890(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_141164460(void* unused, LookupSource* source, void* arg)
{
    FUN_14115f890(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_141164460

// @f4 0x141164480
namespace f4m_141164480 {
struct ByteBuffer;
void FUN_140d0a110(ByteBuffer* buffer, uint32_t size);

struct ByteBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct SavedField {
    uint64_t unk00;
    uint8_t value;
};

void FUN_140e8f060(SavedField* field, ByteBuffer* buffer);

struct SavedRecord {
    uint8_t* base;
    uint8_t unk008[0x118];
    uint32_t fieldOffset;
};

// Writes the record's field header, then its one-byte value.
void FUN_141164480(void* unused, SavedRecord* record, ByteBuffer* buffer) {
    SavedField* field = reinterpret_cast<SavedField*>(record->base + record->fieldOffset);
    FUN_140e8f060(field, buffer);
    uint8_t value = field->value;
    uint32_t newSize = buffer->size + 1;
    if (newSize > buffer->capacity) {
        FUN_140d0a110(buffer, newSize);
    }
    buffer->data[buffer->size] = value;
    buffer->size = newSize;
}
}   // namespace f4m_141164480

// @f4 0x1411644e0
namespace f4m_1411644e0 {
uint64_t FUN_140e8f060(uint64_t, uint64_t);
uint64_t FUN_140d0a110(uint64_t, uint32_t);

uint64_t FUN_1411644e0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_140e8f060((static_cast<uint64_t>(value151) + value241), arg3);
    const uint8_t value381 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(value151) + value241) + 0x8);
    const uint32_t value421 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    const uint32_t value471 = *reinterpret_cast<const uint32_t*>(arg3 + 0x10);
    if (!((value421 + 1) <= value471)) {
        FUN_140d0a110(arg3, (value421 + 1));
    }
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    const uint64_t value651 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>(value621) + value651) = static_cast<uint8_t>(static_cast<uint32_t>(value381));
    *reinterpret_cast<uint32_t*>(arg3 + 0x14) = (value421 + 1);
    return value651;
}
}   // namespace f4m_1411644e0

// @f4 0x141164540
namespace f4m_141164540 {
// Does nothing (an empty override or callback).
void FUN_141164540()
{
}
}   // namespace f4m_141164540

// @f4 0x141164550
namespace f4m_141164550 {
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

EntryList* FUN_141164350(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_141164550(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_141164350(owner);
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
}   // namespace f4m_141164550

// @f4 0x141164620
namespace f4m_141164620 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141164620 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14115fee0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141164620 {
    void FUN_141164620(BehaviorThread141164620* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141164620::FUN_141164620(BehaviorThread141164620* thread)
{
    FUN_14115fee0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141164620

// @f4 0x141164630
namespace f4m_141164630 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141164630 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14115fb80(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141164630 {
    void FUN_141164630(BehaviorThread141164630* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141164630::FUN_141164630(BehaviorThread141164630* thread)
{
    FUN_14115fb80(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141164630

// @f4 0x141164640
namespace f4m_141164640 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141164640 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141160280(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141164640 {
    void FUN_141164640(BehaviorThread141164640* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141164640::FUN_141164640(BehaviorThread141164640* thread)
{
    FUN_141160280(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141164640

// @f4 0x141164650
namespace f4m_141164650 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_Magic_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_141164650

// @f4 0x141164680
namespace f4m_141164680 {
// FUN_141164680: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_141164680 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_141164680 {
    uint64_t unk00;  // 00

    bool FUN_141164680(const Other_141164680* a_other);
};

bool Object_141164680::FUN_141164680(const Other_141164680* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_141164680

// @f4 0x141164690
namespace f4m_141164690 {
// FUN_141164690: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other_141164690 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object_141164690 {
    uint64_t unk00;  // 00

    bool FUN_141164690(const Other_141164690* a_other);
};

bool Object_141164690::FUN_141164690(const Other_141164690* a_other)
{
    return a_other->value == 1;
}
}   // namespace f4m_141164690

// @f4 0x1411646a0
namespace f4m_1411646a0 {
class CombatBehaviorCastConcentrationSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411646a0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastConcentrationSpell>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411646a0

// @f4 0x1411646b0
namespace f4m_1411646b0 {
class CombatBehaviorCastImmediateSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411646b0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411646b0

// @f4 0x1411646c0
namespace f4m_1411646c0 {
class CombatBehaviorPrepareDualCast;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf210(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool FUN_1411646c0(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPrepareDualCast>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf210(thread);
}
}   // namespace f4m_1411646c0

// @f4 0x1411646d0
namespace f4m_1411646d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1411646d0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1411646d0

// @f4 0x1411646f0
namespace f4m_1411646f0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1411646f0(void **item);
};

bool HolderStub::FUN_1411646f0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1411646f0

// @f4 0x141164730
namespace f4m_141164730 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141164730(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141164730

// @f4 0x141164740
namespace f4m_141164740 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141164740(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141164740

// @f4 0x141164790
namespace f4m_141164790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141164790(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141164790

// @f4 0x141164950
namespace f4m_141164950 {
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern "C" void FUN_141b10d00(BSTArrayBase*);
class ArrayAllocatorConstructor:public BSTArrayHeapAllocator {public:ArrayAllocatorConstructor(){FUN_141b10fd0(this);}};
class ArrayBaseConstructor:public BSTArrayBase {public:ArrayBaseConstructor(){FUN_141b10d00(this);}};
template<class T> class BSTArray:public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
class CombatBehaviorContextBase;
template<class T,class B> class CombatBehaviorStaticBlackboardBase;
template<class B> class CombatStaticBlackboard {public:CombatStaticBlackboard();};
template<class T,class B> class CombatBehaviorStaticBlackboard:public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T,B> > {};
template<class T> class CombatBehaviorContext:public CombatBehaviorStaticBlackboard<T,CombatBehaviorContextBase> {};
struct SubgraphIdentifier;
extern "C" void FUN_1414a5bd0(SubgraphIdentifier*);
struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
    SubgraphIdentifier(){FUN_1414a5bd0(this);}
};
class TESForm;
class TBO_InstanceData;
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy> class BSTSmartPointer {T* ptr;};
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount> spInstanceData;
    BGSObjectInstance(TESForm* object=0,TBO_InstanceData* data=0);
};
class BGSEquipIndex {public:unsigned int uiIndex;BGSEquipIndex():uiIndex(~0u) {}};
template<class T> class NiPointer {T* ptr;public:NiPointer():ptr(0) {}};
class CombatAttackData;
class CombatMeleeAimController;
class CombatBehaviorContextMelee:public CombatBehaviorContext<CombatBehaviorContextMelee> {
public:
    BSTArray<CombatAttackData> AttackDataArray;
    BSTArray<CombatAttackData> ChargeAttackDataArray;
    enum ATTACK_TYPE {DEFAULT_ATTACK=0};
    ATTACK_TYPE eType;
    float fReach,fMinAttackDistance,fMaxAttackDistance,fSpeedMult;
    SubgraphIdentifier CurrentEquipmentSet;
    BGSObjectInstance Item;
    BGSEquipIndex EquipIndex;
    NiPointer<CombatMeleeAimController> spAimController;
    CombatBehaviorContextMelee();
};
// src: PC_PDB_2019 0x141164950
CombatBehaviorContextMelee::CombatBehaviorContextMelee()
    :eType(DEFAULT_ATTACK),fReach(-1.0f),fMinAttackDistance(-FLT_MAX),fMaxAttackDistance(-FLT_MAX),fSpeedMult(1.0f) {}
}   // namespace f4m_141164950
