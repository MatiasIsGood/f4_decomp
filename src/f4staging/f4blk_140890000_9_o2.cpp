// src/f4staging/f4blk_140890000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1408990c0
namespace f4m_1408990c0 {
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
void FUN_140890470(void* element, void* arg);

// Resolves the source's element and forwards it.
void FUN_1408990c0(void* unused, LookupSource* source, void* arg)
{
    FUN_140890470(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace f4m_1408990c0

// @f4 0x1408990e0
namespace f4m_1408990e0 {
// Does nothing (an empty override or callback).
void FUN_1408990e0()
{
}
}   // namespace f4m_1408990e0

// @f4 0x1408990f0
namespace f4m_1408990f0 {
uint64_t FUN_140d0a110(uint64_t, uint32_t);

uint64_t FUN_1408990f0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(static_cast<uint64_t>(value191) + value251 + 0x4);
    const uint32_t value381 = *reinterpret_cast<const uint32_t*>(arg3 + 0x10);
    if (!((value151 + 4) <= value381)) {
        FUN_140d0a110(arg3, (value151 + 4));
    }
    const uint32_t value541 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value541) + value571) = value281;
    *reinterpret_cast<uint32_t*>(arg3 + 0x14) = (value151 + 4);
    return value571;
}
}   // namespace f4m_1408990f0

// @f4 0x140899150
namespace f4m_140899150 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void FUN_140e8f060(void* part, void* argument);  // handles one part

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Hands each of the
// marked entry's three pointer-sized parts and the argument to 0x140e8f060.
void FUN_140899150(void* owner, EntryByteStack* stack, void* argument)
{
    char* entry = stack->data + stack->markOffset;
    FUN_140e8f060(entry, argument);
    FUN_140e8f060(entry + 8, argument);
    FUN_140e8f060(entry + 0x10, argument);
}
}   // namespace f4m_140899150

// @f4 0x1408991a0
namespace f4m_1408991a0 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_140e8f060(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_1408991a0(Context* context, Blob* blob, Arg* arg)
{
    FUN_140e8f060(blob->base + blob->offset, arg);
}
}   // namespace f4m_1408991a0

// @f4 0x1408991c0
namespace f4m_1408991c0 {
struct Object
{
    uint8_t* unknown000;
    uint8_t unknown008[0x118];
    uint32_t unknown120;
};

void FUN_140e8f060(uint8_t* address, uint8_t* buffer);

void FUN_1408991c0(uint8_t* object, Object* source, uint8_t* buffer)
{
    uint32_t index = source->unknown120;
    uint8_t* first = source->unknown000 + index;
    FUN_140e8f060(first, buffer);
    FUN_140e8f060(first + 8, buffer);
}
}   // namespace f4m_1408991c0

// @f4 0x140899200
namespace f4m_140899200 {
// Does nothing (an empty override or callback).
void FUN_140899200()
{
}
}   // namespace f4m_140899200

// @f4 0x140899210
namespace f4m_140899210 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_1408926b0(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_140899210(Context* context, Blob* blob, Arg* arg)
{
    FUN_1408926b0(blob->base + blob->offset, arg);
}
}   // namespace f4m_140899210

// @f4 0x140899230
namespace f4m_140899230 {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void FUN_140e8f060(void* part, void* argument);  // handles one part

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Hands each of the
// marked entry's three pointer-sized parts and the argument to 0x140e8f060.
void FUN_140899230(void* owner, EntryByteStack* stack, void* argument)
{
    char* entry = stack->data + stack->markOffset;
    FUN_140e8f060(entry, argument);
    FUN_140e8f060(entry + 8, argument);
    FUN_140e8f060(entry + 0x10, argument);
}
}   // namespace f4m_140899230

// @f4 0x140899280
namespace f4m_140899280 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void FUN_140e8f060(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void FUN_140899280(Context* context, Blob* blob, Arg* arg)
{
    FUN_140e8f060(blob->base + blob->offset, arg);
}
}   // namespace f4m_140899280

// @f4 0x1408992a0
namespace f4m_1408992a0 {
void FUN_140e8f060(void* apThis, void* apArg);

void FUN_1408992a0(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	FUN_140e8f060(pValue, apArg);
	FUN_140e8f060(pValue + 8, apArg);
}
}   // namespace f4m_1408992a0

// @f4 0x1408992e0
namespace f4m_1408992e0 {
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

EntryList* FUN_140898ec0(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_1408992e0(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_140898ec0(owner);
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
}   // namespace f4m_1408992e0

// @f4 0x140899400
namespace f4m_140899400 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

void FUN_1410c7fd0(ThreadState* state, bool flag);  // the first step
void FUN_1410c7cb0(ThreadState* state);  // the step outside mode 1
void FUN_14086ed10(void* object);  // the follow-up in mode 1

// src: reasoned name (one instance of a template). In mode 1 runs the first step (false) and hands the object to
// 0x14086ed10; otherwise runs the second step on the state.
void FUN_140899400(void* object)
{
    ThreadState* state = DAT_146a8c8f0;
    if (reinterpret_cast<ThreadStateMode*>(state)->mode != 1) {
        FUN_1410c7cb0(state);
    } else {
        FUN_1410c7fd0(state, false);
        FUN_14086ed10(object);
    }
}
}   // namespace f4m_140899400

// @f4 0x140899450
namespace f4m_140899450 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_140899450()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_140899450

// @f4 0x140899480
namespace f4m_140899480 {
// FUN_140899480: looks at the record at a byte buffer's current offset: when the thread's current context is in state
// 1 it runs FUN_1410c7fd0 on the context and hands the record to FUN_14086ed10, otherwise it runs FUN_1410c7cb0 on
// the context. The context is a thread-local placeholder global; the buffer, the context and the caller are private
// stand-ins in own words.

struct ThreadContext
{
    uint8_t unknown000[0x148];
    int32_t state;
};

extern __declspec(thread) ThreadContext* DAT_146a8c8f0;

struct RecordBuffer
{
    uint8_t* data;
    uint8_t unknown008[0x118];
    uint32_t offset;
};

void FUN_1410c7fd0(ThreadContext* context, bool flag);
void FUN_1410c7cb0(ThreadContext* context);
void FUN_14086ed10(void* record);

struct RecordVisitor
{
    void FUN_140899480(RecordBuffer* buffer);
};

void RecordVisitor::FUN_140899480(RecordBuffer* buffer)
{
    void* record = buffer->data + buffer->offset;
    ThreadContext* context = DAT_146a8c8f0;
    if (context->state != 1)
    {
        FUN_1410c7cb0(context);
    }
    else
    {
        FUN_1410c7fd0(context, false);
        FUN_14086ed10(record);
    }
}
}   // namespace f4m_140899480

// @f4 0x1408994e0
namespace f4m_1408994e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1408994e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140890760(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1408994e0 {
    void FUN_1408994e0(BehaviorThread1408994e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1408994e0::FUN_1408994e0(BehaviorThread1408994e0* thread)
{
    FUN_140890760(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1408994e0

// @f4 0x1408994f0
namespace f4m_1408994f0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1408994f0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140890da0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1408994f0 {
    void FUN_1408994f0(BehaviorThread1408994f0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1408994f0::FUN_1408994f0(BehaviorThread1408994f0* thread)
{
    FUN_140890da0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1408994f0

// @f4 0x140899500
namespace f4m_140899500 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140899500 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140891360(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140899500 {
    void FUN_140899500(BehaviorThread140899500* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140899500::FUN_140899500(BehaviorThread140899500* thread)
{
    FUN_140891360(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140899500

// @f4 0x140899510
namespace f4m_140899510 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140899510 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140891790(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140899510 {
    void FUN_140899510(BehaviorThread140899510* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140899510::FUN_140899510(BehaviorThread140899510* thread)
{
    FUN_140891790(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140899510

// @f4 0x140899520
namespace f4m_140899520 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140899520 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140892070(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140899520 {
    void FUN_140899520(BehaviorThread140899520* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140899520::FUN_140899520(BehaviorThread140899520* thread)
{
    FUN_140892070(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140899520

// @f4 0x140899530
namespace f4m_140899530 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_140890760(unsigned __int64, Ptr*);
void FUN_140899530(int, Ptr* p) { FUN_140890760(p->m_off + p->m_base, p); }
}   // namespace f4m_140899530

// @f4 0x140899540
namespace f4m_140899540 {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void FUN_140890da0(unsigned __int64, Ptr*);
void FUN_140899540(int, Ptr* p) { FUN_140890da0(p->m_off + p->m_base, p); }
}   // namespace f4m_140899540

// @f4 0x140899550
namespace f4m_140899550 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread140899550 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_140891360(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode140899550 {
    void FUN_140899550(BehaviorThread140899550* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode140899550::FUN_140899550(BehaviorThread140899550* thread)
{
    FUN_140891360(thread->stack + thread->frameOffset);
}
}   // namespace f4m_140899550

// @f4 0x140899560
namespace f4m_140899560 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

void FUN_14088e990(void* argument);  // the call made with the state installed

// src: reasoned name (one instance of a template; the first parameter is unused). Installs the given state object
// for this thread, calls 0x14088e990 with the argument and puts the previous state back.
void FUN_140899560(void* owner, ThreadState* state, void* argument)
{
    ThreadState* saved = DAT_146a8c8f0;
    DAT_146a8c8f0 = state;
    FUN_14088e990(argument);
    DAT_146a8c8f0 = saved;
}
}   // namespace f4m_140899560

// @f4 0x1408995b0
namespace f4m_1408995b0 {
bool FUN_1410bf200(void* apThis);
bool FUN_1410c3ff0(void* apThis);

bool FUN_1408995b0(void* apThis)
{
	bool bA = FUN_1410bf200(apThis);
	if (!FUN_1410c3ff0(apThis))
		bA = false;
	return bA;
}
}   // namespace f4m_1408995b0

// @f4 0x1408995f0
namespace f4m_1408995f0 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_1408995f0(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_1408995f0(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_1408995f0

// @f4 0x140899600
namespace f4m_140899600 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_140899600(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_140899600(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_140899600

// @f4 0x140899610
namespace f4m_140899610 {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool FUN_140899610(const StateRecord* record) const;
};

bool StateIsOneFilter::FUN_140899610(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace f4m_140899610

// @f4 0x140899620
namespace f4m_140899620 {
// FUN_140899620: a filter's test of an object: true when both FUN_1410bf200 and FUN_1410c3ff0 accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool FUN_1410bf200(TestedObject* object);
bool FUN_1410c3ff0(TestedObject* object);

struct ObjectFilter
{
    bool FUN_140899620(TestedObject* object);
};

bool ObjectFilter::FUN_140899620(TestedObject* object)
{
    bool accepted = FUN_1410bf200(object);
    if (!FUN_1410c3ff0(object))
        accepted = false;
    return accepted;
}
}   // namespace f4m_140899620

// @f4 0x140899660
namespace f4m_140899660 {
extern void FUN_1410bf200(void* value);

void FUN_140899660(void*, void* value)
{
    FUN_1410bf200(value);
}
}   // namespace f4m_140899660

// @f4 0x140899670
namespace f4m_140899670 {
extern void FUN_1410bf220(void* value);

void FUN_140899670(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_140899670

// @f4 0x140899680
namespace f4m_140899680 {
extern void FUN_1410bf220(void* value);

void FUN_140899680(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_140899680

// @f4 0x140899690
namespace f4m_140899690 {
extern void FUN_1410bf220(void* value);

void FUN_140899690(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_140899690

// @f4 0x1408996a0
namespace f4m_1408996a0 {
extern void FUN_1410bf220(void* value);

void FUN_1408996a0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408996a0

// @f4 0x1408996b0
namespace f4m_1408996b0 {
extern void FUN_1410bf220(void* value);

void FUN_1408996b0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408996b0

// @f4 0x1408996c0
namespace f4m_1408996c0 {
extern void FUN_1410bf220(void* value);

void FUN_1408996c0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408996c0

// @f4 0x1408996d0
namespace f4m_1408996d0 {
extern void FUN_1410bf220(void* value);

void FUN_1408996d0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408996d0

// @f4 0x1408996e0
namespace f4m_1408996e0 {
extern void FUN_1410bf220(void* value);

void FUN_1408996e0(void*, void* value)
{
    FUN_1410bf220(value);
}
}   // namespace f4m_1408996e0

// @f4 0x1408996f0
namespace f4m_1408996f0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1408996f0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1408996f0

// @f4 0x140899710
namespace f4m_140899710 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140899710(void **item);
};

bool HolderStub::FUN_140899710(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140899710

// @f4 0x140899750
namespace f4m_140899750 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_140899750(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_140899750(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140899750

// @f4 0x140899760
namespace f4m_140899760 {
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
bool FUN_140899760(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140899760

// @f4 0x1408997b0
namespace f4m_1408997b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408997b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408997b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408997b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1408997b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1408997b0(void* context, Entry1408997b0** item)
{
    EntryManager1408997b0* manager = DAT_1458cd0a0;
    Entry1408997b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408997b0

// @f4 0x140899800
namespace f4m_140899800 {
struct Object;

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	unsigned int u18;
	unsigned int u1c;
};

void FUN_14089b270();
void FUN_1402f7b50(void*, unsigned int, unsigned int);

Object* FUN_140899800(Object* apThis)
{
	FUN_14089b270();
	apThis->u0 = 0;
	FUN_1402f7b50(&apThis->k8, 0, 0);
	apThis->u18 = 0xffffffff;
	apThis->u1c = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_140899800

// @f4 0x140899cc0
namespace f4m_140899cc0 {
// addr: 0x140899cc0
// src: reasoned from PC_PDB_2019 0x140899cc0 (CombatBehaviorContextThrow::CheckShouldThrow)

class Actor;

class CombatState140899cc0 {
public:
    float FUN_14108e920(Actor* target) const;
};

struct AITimeStamp140899cc0 {
    float fTime;
};

struct CombatController140899cc0 {
    char pad0[0x48];
    CombatState140899cc0* pState;
};

struct CombatBehaviorThread140899cc0 {
    char pad0[0x68];
    CombatController140899cc0* pController;
};

struct CombatBehaviorTls140899cc0 {
    char pad0[0x158];
    CombatBehaviorThread140899cc0* pThread;
};

extern __declspec(thread) CombatBehaviorTls140899cc0* DAT_146a8c8f0;
extern "C" float DAT_14371e4a0;
extern "C" float DAT_14371e488;
extern "C" float DAT_145ac7a08;

static inline float GetElapsed140899cc0(AITimeStamp140899cc0 stamp) {
    return DAT_145ac7a08 - stamp.fTime;
}

struct CombatBehaviorContextThrow140899cc0 {
    void* spAimController;
    char Weapon[0x10];
    unsigned int EquipIndex;
    AITimeStamp140899cc0 fLastThrowTimeStamp;

    bool FUN_140899cc0();
};

bool CombatBehaviorContextThrow140899cc0::FUN_140899cc0() {
    CombatState140899cc0* pState = DAT_146a8c8f0->pThread->pController->pState;
    float delay;
    if (pState->FUN_14108e920(0) > 0.0f) {
        delay = DAT_14371e4a0;
    } else {
        delay = DAT_14371e488;
    }
    return GetElapsed140899cc0(fLastThrowTimeStamp) >= delay;
}
}   // namespace f4m_140899cc0

// @f4 0x140899f20
namespace f4m_140899f20 {
struct Object;

struct Member8_Object
{
	char data[0x10];
};

struct Member18_Object
{
	char data[0x4];
};

struct Member1c_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
	Member18_Object k18;
	Member1c_Object k1c;
};

void FUN_14089c3e0();
void FUN_14108bbf0(unsigned __int64, unsigned __int64);
void FUN_1402f80c0(void*, unsigned __int64);
void FUN_1402abb20(void*, unsigned __int64);
void FUN_140e8f180(void*, unsigned __int64);

void FUN_140899f20(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14089c3e0();
	FUN_14108bbf0(auiArg1, apThis->u0);
	FUN_1402f80c0(&apThis->k8, auiArg1);
	FUN_1402abb20(&apThis->k18, auiArg1);
	FUN_140e8f180(&apThis->k1c, auiArg1);
}
}   // namespace f4m_140899f20

// @f4 0x140899f80
namespace f4m_140899f80 {
// src: PC_PDB_2019 0x140899f80 (CombatBehaviorContextThrow::LoadGame, Game/AI/Combat/CombatBehaviorRangedThrow.cpp)

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class BGSLoadFormBuffer
{
public:
    operator BGSLoadGameBuffer*() { return (BGSLoadGameBuffer*)this; }
};

void LoadFourByteField(unsigned int& field, BGSLoadGameBuffer* buffer);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class CombatObject : public NiRefObject
{
};

class CombatObjectSaveLoadManager;

template <class Base, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static Base* Load(LoadBuffer* buffer);
};

class CombatProjectileAimController : public CombatObject
{
};

class BGSObjectInstance
{
public:
    void LoadGame(BGSLoadFormBuffer* buffer);

    void* pObject;          // 00
    void* spInstanceData;   // 08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class TESObjectWEAP;

class BGSEquipIndex
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer) { LoadFourByteField(uiIndex, buffer); }

    unsigned int uiIndex;
};

class AITimeStamp
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);

    float fTime;
};

class CombatBehaviorContextBase
{
};

template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase : public Base
{
};

template <class T>
class CombatStaticBlackboard
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);
};

template <class Context>
class CombatBehaviorContext
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, CombatBehaviorContextBase> >
{
};

class CombatBehaviorContextThrow : public CombatBehaviorContext<CombatBehaviorContextThrow>
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatProjectileAimController> spAimController;  // 00
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                   // 08
    BGSEquipIndex EquipIndex;                                   // 18
    AITimeStamp fLastThrowTimeStamp;                            // 1c
};

void CombatBehaviorContextThrow::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextThrow>::LoadGame(*apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(*apLoadGameBuffer));
    Weapon.LoadGame(apLoadGameBuffer);
    EquipIndex.LoadGame(*apLoadGameBuffer);
    fLastThrowTimeStamp.LoadGame(*apLoadGameBuffer);
}
}   // namespace f4m_140899f80
