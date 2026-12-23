// src/f4staging/f4blk_1404e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <limits.h>

// @f4 0x1404ee030
namespace f4m_1404ee030 {
// Each element is tested against two values carried by the caller's context.
int FUN_1404ee0b0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_1404ee030(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_1404ee0b0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1404ee030

// @f4 0x1404ee0b0
namespace f4m_1404ee0b0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_1404ee0b0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_1404ee0b0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1404ee0b0

// @f4 0x1404ee200
namespace f4m_1404ee200 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

uint64_t FUN_1404ee200(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x204) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40c) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x418) = 0;
    FUN_142936d38((arg1 + 4), 0, 0x200);
    FUN_142936d38(arg1 + 0x20c, 0, 0x200);
    return arg1;
}
}   // namespace f4m_1404ee200

// @f4 0x1404ee250
namespace f4m_1404ee250 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

uint64_t FUN_1404ee250(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x200) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x208) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x204) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x210) = static_cast<uint64_t>(0);
    FUN_142936d38(arg1, 0, 0x200);
    return arg1;
}
}   // namespace f4m_1404ee250

// @f4 0x1404ee290
namespace f4m_1404ee290 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1404ee290(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1404ee290(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1404ee290

// @f4 0x1404ee350
namespace f4m_1404ee350 {
struct Localm118;
struct Object;
struct Arg1;

struct Localm118
{
	char pad00[0x110];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	char pad10[0x8];
	unsigned __int64 u18;
	unsigned char u20;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
};

void FUN_1424f3830(Arg1*, void*, unsigned int);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

unsigned int FUN_1404ee350(Object* apThis, Arg1* apArg1)
{
	Localm118 kLocalm118;
	FUN_1424f3830(apArg1, &kLocalm118, 0x104);
	unsigned int r1 = (unsigned int)_stricmp((const char*)&kLocalm118, (const char*)apThis->u18);
	unsigned char v0 = !(unsigned int)r1;
	apThis->u20 = v0;
	if (v0)
	{
	apThis->u8 = apArg1->u0;
	unsigned int v1 = apArg1->u4;
	apThis->uc = v1;
	return 0;
	}
	return 1;
}
}   // namespace f4m_1404ee350

// @f4 0x1404ee3d0
namespace f4m_1404ee3d0 {
struct Localm118;
struct Object;
struct Arg1;

struct Localm118
{
	char pad00[0x110];
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	unsigned char u20;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
};

void FUN_1424f38b0(Arg1*, void*, unsigned int);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

unsigned int FUN_1404ee3d0(Object* apThis, Arg1* apArg1)
{
	Localm118 kLocalm118;
	FUN_1424f38b0(apArg1, &kLocalm118, 0x104);
	unsigned int r1 = (unsigned int)_stricmp((const char*)&kLocalm118, (const char*)apThis->u18);
	unsigned char v0 = !(unsigned int)r1;
	apThis->u20 = v0;
	if (v0)
	{
	apThis->u10 = apArg1->u0;
	unsigned int v1 = apArg1->u4;
	apThis->u14 = v1;
	return 0;
	}
	return 1;
}
}   // namespace f4m_1404ee3d0

// @f4 0x1404ee450
namespace f4m_1404ee450 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_1404ee710(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1404ee450 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1404ee450* FUN_1404ee450(int flags);
};

Cls1404ee450* Cls1404ee450::FUN_1404ee450(int flags)
{
    FUN_1404ee710(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1404ee450

// @f4 0x1404ee4b0
namespace f4m_1404ee4b0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Enumeration helper that looks for a movement idle.
struct MovementIdleEnumHelper
{
    MovementIdleEnumHelper* FUN_1404ee4b0(uint32_t flags);
};

void FUN_1424f3950(MovementIdleEnumHelper* helper);

// Deleting destructor: runs the base destructor and frees the object when asked to.
MovementIdleEnumHelper* MovementIdleEnumHelper::FUN_1404ee4b0(uint32_t flags)
{
    FUN_1424f3950(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1404ee4b0

// @f4 0x1404ee510
namespace f4m_1404ee510 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140151b50(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404ee510(void* object, uint32_t flags)
{
    FUN_140151b50(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404ee510

// @f4 0x1404ee570
namespace f4m_1404ee570 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1424f3950(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404ee570(void* object, uint32_t flags)
{
    FUN_1424f3950(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404ee570

// @f4 0x1404ee5d0
namespace f4m_1404ee5d0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode1404ee5d0 {
    explicit ListNode1404ee5d0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode1404ee5d0* next;  // 08

    void FUN_1404ee5d0(void* const& value, ListNode1404ee5d0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode1404ee5d0::FUN_1404ee5d0(void* const& value, ListNode1404ee5d0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode1404ee5d0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode1404ee5d0), 0, false);
        node->next = memory ? new (memory) ListNode1404ee5d0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_1404ee5d0

// @f4 0x1404ee6f0
namespace f4m_1404ee6f0 {
class StandInClass {
public:
    bool FUN_1404ee6f0();
    void* ptr1;
    void* ptr2;
};

bool StandInClass::FUN_1404ee6f0()
{
    return ptr2 == nullptr && ptr1 == nullptr;
}
}   // namespace f4m_1404ee6f0

// @f4 0x1404ee710
namespace f4m_1404ee710 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int32_t* a_state);

struct ListNode_1404ee710
{
    void* item;      // 00
    ListNode_1404ee710* next;  // 08

    void FUN_1404ee710(void (*a_func)(ListNode_1404ee710*, void*), void* a_context);
};

void ListNode_1404ee710::FUN_1404ee710(void (*a_func)(ListNode_1404ee710*, void*), void* a_context)
{
    while (next) {
        ListNode_1404ee710* node = next;
        ListNode_1404ee710* following = node->next;
        node->next = 0;
        if (a_func) {
            a_func(next, a_context);
        } else if (ListNode_1404ee710* doomed = next) {
            doomed->FUN_1404ee710(0, 0);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace f4m_1404ee710

// @f4 0x1404ee7e0
namespace f4m_1404ee7e0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void FUN_1404ee710(ListNode* node, int arg1, int arg2);
void FUN_141b0f450(NodePool* pool, int* initState);
void FUN_141b0f2e0(NodePool* pool, void* memory, int flags);

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1404ee7e0(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            FUN_1404ee710(node, 0, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace f4m_1404ee7e0

// @f4 0x1404ee8d0
namespace f4m_1404ee8d0 {
class DispatchInterface1404ee8d0_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1404ee8d0_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_1404ee8d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1404ee8d0_16*>(arg2)->Invoke();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t callResult2 = static_cast<uint32_t>(_stricmp(reinterpret_cast<const char*>(value3), reinterpret_cast<const char*>(callResult1)));
    if (!(callResult2 != 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface1404ee8d0_30*>(arg2)->Invoke();
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(callResult3);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1404ee8d0

// @f4 0x1404ee9c0
namespace f4m_1404ee9c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1404ee9c0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1404ee9c0

// @f4 0x1404eea10
namespace f4m_1404eea10 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1404eea10(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404eea10

// @f4 0x1404eea80
namespace f4m_1404eea80 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1404eea80(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1404eea80

// @f4 0x1404eeae0
namespace f4m_1404eeae0 {
// FUN_1404eeae0: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1404eeae0;

class Checker_1404eeae0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1404eeae0* a_item);  // 20
};

struct Callback_1404eeae0 {
    bool*              result;   // 00
    Checker_1404eeae0* checker;  // 08

    uint32_t FUN_1404eeae0(void* a_key, Item_1404eeae0* a_item);
};

uint32_t Callback_1404eeae0::FUN_1404eeae0(void* a_key, Item_1404eeae0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1404eeae0

// @f4 0x1404eeb50
namespace f4m_1404eeb50 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1404eeb50(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1404eeb50

// @f4 0x1404eeb80
namespace f4m_1404eeb80 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1404eeb80(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1404eeb80

// @f4 0x1404eebb0
namespace f4m_1404eebb0 {
// Always false (a trivial override).
bool FUN_1404eebb0()
{
    return false;
}
}   // namespace f4m_1404eebb0

// @f4 0x1404eebc0
namespace f4m_1404eebc0 {
struct ScriptValue {
  float value;
};
struct Script;
struct TESObjectREFR;
struct ScriptLocals;
struct ScriptParameter;
extern bool FUN_1404e4170(float *value, const char *code, unsigned *offset,
                          TESObjectREFR *reference, TESObjectREFR *target,
                          Script *script, ScriptLocals *locals, bool parseOnly);
extern bool FUN_1404b5cf0(const char *format);
int FormatTextBuffer(char *output, size_t size, const char *format, ...);

bool FUN_1404eebc0(const ScriptParameter *, const char *code,
                   TESObjectREFR *reference, TESObjectREFR *target,
                   Script *script, ScriptLocals *locals, void *,
                   unsigned *offset, const char *format, char *output,
                   size_t size) {
  short count = *reinterpret_cast<const short *>(code + *offset);
  *offset += sizeof(short);
  ScriptValue values[10] = {{}};
  for (short i = 0; i < count; ++i) {
    values[i].value = 0;
    if (!FUN_1404e4170(&values[i].value, code, offset, reference, target,
                       script, locals, true))
      return false;
  }
  if (FUN_1404b5cf0(format))
    FormatTextBuffer(output, size, format, values[0].value, values[1].value,
                     values[2].value, values[3].value, values[4].value,
                     values[5].value, values[6].value, values[7].value,
                     values[8].value, values[9].value);
  else
    FormatTextBuffer(output, size, format);
  return true;
}
}   // namespace f4m_1404eebc0

// @f4 0x1404eedf0
namespace f4m_1404eedf0 {
template <class T> inline T smaller(T a, T b) { return b < a ? b : a; }

struct Heap;
extern Heap DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(Heap *, unsigned *);
extern void *FUN_141b0efd0(Heap *, size_t, unsigned, bool);
extern void FUN_141b0f2e0(Heap *, void *, bool);

inline Heap *getHeap() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return &DAT_1438cc980;
}
struct ScriptString {
  char *data;
  unsigned short length, capacity;
  void assign(const char *text) {
    size_t characters = strlen(text);
    size_t required = characters + 1;
    char *oldData = data;
    if (required > capacity) {
      size_t bytes = smaller<size_t>(required, size_t(-1) / sizeof(*data));
      data = static_cast<char *>(FUN_141b0efd0(getHeap(), bytes, 0, false));
      size_t allocated = data ? bytes : 0;
      capacity = static_cast<unsigned short>(
          allocated <= USHRT_MAX ? allocated : USHRT_MAX);
      required = smaller<size_t>(required, capacity);
    }
    if (required <= characters)
      characters = required - 1;
    if (data) {
      if (capacity >= 1) {
        size_t available = smaller<size_t>(characters, capacity);
        if (text + characters > data && data + available > text)
          memmove_s(data, available, text, characters);
        else
          memcpy_s(data, available, text, characters);
        data[characters] = 0;
        length = static_cast<unsigned short>(
            characters <= USHRT_MAX ? characters : USHRT_MAX);
      } else {
        length = 0;
      }
      if (oldData != data && oldData)
        FUN_141b0f2e0(getHeap(), oldData, false);
    }
  }
  void FUN_140044040(const char *text, size_t length);
};
struct ScriptParameter {
  const char *name;
  unsigned type, optional;
};
struct Script;
struct ScriptLocals;
struct Reference;
extern bool FUN_1404e37d0(const ScriptParameter *, const char *, unsigned *,
                          Reference *, Reference *, Script *, ScriptLocals *,
                          ...);
extern const char *DAT_14372e318;

bool FUN_1404eedf0(const ScriptParameter *, const char *code, Reference *source,
                   Reference *target, Script *script, ScriptLocals *locals,
                   double *, unsigned &offset, ScriptString *strings) {
  short count = *reinterpret_cast<const short *>(code + offset);
  offset += sizeof(count);
  for (short i = 0; i < count; ++i) {
    ScriptParameter parameter = {"String", 0, 0};
    char text[512];
    if (!FUN_1404e37d0(&parameter, code, &offset, source, target, script,
                       locals, text))
      return false;
    strings[i].assign(text);
  }
  if (count < 1)
    strings->FUN_140044040(DAT_14372e318, 0);
  return true;
}
}   // namespace f4m_1404eedf0
