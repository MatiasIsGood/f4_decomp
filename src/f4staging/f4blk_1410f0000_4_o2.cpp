// src/f4staging/f4blk_1410f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <float.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1410f4190
namespace f4m_1410f4190 {
// The object whose field is tested.  src: reasoned name
struct Object {
    uint8_t m_pad00[0x08];
    void* m_pField08;   // +0x08
};

// The holder of the object pointer.  src: reasoned name
struct Self {
    Object* m_pObject;   // +0x00
};

// The comparison scale.  src: data in the executable
extern "C" float DAT_145ad8f08;

// Reports whether the point is within the scaled limit.  src: traced callee
extern "C" bool FUN_140dab700(void* pObject, void* pPoint, float fLimit);

// Tells whether the point is closer than the limit.  src: reasoned name
int FUN_1410f4190(Self* self, void* pPoint)
{
    Object* pObject = *(Object**)self;
    void* pField = pObject->m_pField08;
    return !FUN_140dab700(pField, (char*)pPoint + 0x18, DAT_145ad8f08);
}
}   // namespace f4m_1410f4190

// @f4 0x1410f41d0
namespace f4m_1410f41d0 {
struct Manager1410f41d0 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager1410f41d0* DAT_1438ccfd8;
// Register (id, object) in the manager's handle table.
void FUN_140006840(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor1410f41d0 {
    uint32_t id;

    bool FUN_1410f41d0(void* const* object);
};

bool Visitor1410f41d0::FUN_1410f41d0(void* const* object)
{
    if (*object != NULL)
    {
        FUN_140006840(DAT_1438ccfd8->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_1410f41d0

// @f4 0x1410f4250
namespace f4m_1410f4250 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410f4250(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410f4250

// @f4 0x1410f42e0
namespace f4m_1410f42e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410f42e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410f42e0

// @f4 0x1410f4300
namespace f4m_1410f4300 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410f4300(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410f4300

// @f4 0x1410f4350
namespace f4m_1410f4350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410f4350(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410f4350

// @f4 0x1410f43a0
namespace f4m_1410f43a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410f43a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410f43a0

// @f4 0x1410f4400
namespace f4m_1410f4400 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextBlock {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc { public: FunctionType Function; };
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410f4400
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextBlock>()->*Expression.Function)();
}
}   // namespace f4m_1410f4400

// @f4 0x1410f4460
namespace f4m_1410f4460 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextBlock {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410f4460
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextBlock>()->*Function)();
}
}   // namespace f4m_1410f4460

// @f4 0x1410f44c0
namespace f4m_1410f44c0 {
extern "C" void* FUN_1410c9860(void* self);
extern "C" void* FUN_1410c97a0(void* self);

extern "C" void FUN_1410f44c0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* a = FUN_1410c9860(p + 9);
    void* b = FUN_1410c97a0(p + 8);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(*reinterpret_cast<void**>(self));
    fn(b, a);
}
}   // namespace f4m_1410f44c0

// @f4 0x1410f4500
namespace f4m_1410f4500 {
extern "C" void* FUN_1410c9860(void* self);
extern "C" void* FUN_1410c97a0(void* self);

extern "C" void FUN_1410f4500(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* a = FUN_1410c9860(p + 9);
    void* b = FUN_1410c97a0(p + 8);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(*reinterpret_cast<void**>(self));
    fn(b, a);
}
}   // namespace f4m_1410f4500

// @f4 0x1410f4540
namespace f4m_1410f4540 {
extern "C" void* FUN_1410c9860(void* self);
extern "C" void* FUN_1410c97a0(void* self);

struct FUN_1410f4540_Struct {
    void* unk00;
    void* unk08;
    uint8_t unk10[0x11];
};

extern "C" void FUN_1410f4540(FUN_1410f4540_Struct* self)
{
    void* a = FUN_1410c9860(reinterpret_cast<uint8_t*>(self) + 0x11);
    void* b = FUN_1410c97a0(reinterpret_cast<uint8_t*>(self) + 0x10);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(self->unk08);
    fn(b, a);
    typedef void (*Fn0)();
    Fn0 tail = reinterpret_cast<Fn0>(self->unk00);
    tail();
}
}   // namespace f4m_1410f4540

// @f4 0x1410f4580
namespace f4m_1410f4580 {
extern "C" void* FUN_1410c9860(void* self);
extern "C" void* FUN_1410c97a0(void* self);

struct FUN_1410f4540_Struct {
    void* unk00;
    void* unk08;
    uint8_t unk10[0x11];
};

extern "C" void FUN_1410f4580(FUN_1410f4540_Struct* self)
{
    void* a = FUN_1410c9860(reinterpret_cast<uint8_t*>(self) + 0x11);
    void* b = FUN_1410c97a0(reinterpret_cast<uint8_t*>(self) + 0x10);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(self->unk08);
    fn(b, a);
    typedef void (*Fn0)();
    Fn0 tail = reinterpret_cast<Fn0>(self->unk00);
    tail();
}
}   // namespace f4m_1410f4580

// @f4 0x1410f46d0
namespace f4m_1410f46d0 {
void FUN_1410f46f0(void* apThis);

void* FUN_1410f46d0(void* apThis)
{
	FUN_1410f46f0(apThis);
	return apThis;
}
}   // namespace f4m_1410f46d0

// @f4 0x1410f46f0
namespace f4m_1410f46f0 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d69858;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_1410f46f0(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d69858;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    FUN_141b41fc0(&owner->field_08, FUN_141b41d40(&string, name));
    FUN_141b41e60(&string);
    char buffer[0x104];
    FUN_1400431d0(buffer, 0x104, "ValueNode - %s", name);
    FUN_1410c95a0(result, buffer, node);
    return result;
}
}   // namespace f4m_1410f46f0

// @f4 0x1410f47e0
namespace f4m_1410f47e0 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* FUN_1410f47e0(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410f47e0

// @f4 0x1410f4830
namespace f4m_1410f4830 {
// An append-only byte buffer.
struct Buffer {
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t size;      // 0x0C
};

// A position inside a buffer: the buffer and a byte offset.
struct Cursor {
    Buffer* buffer;   // 0x00
    uint32_t offset;  // 0x08
};

void FUN_14086c050(Buffer* buffer, uint32_t newSize);

Cursor* FUN_1410f4830(Buffer* __restrict buffer, Cursor* __restrict result)
{
    uint32_t newSize = buffer->size + 24;

    FUN_14086c050(buffer, newSize);

    uint32_t offset = buffer->size;
    result->buffer = buffer;
    result->offset = offset;
    buffer->size = newSize;

    float* values = (float*)(buffer->data + offset);
    if (values) {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
        values[4] = -3.402823466e+38f;
        values[5] = -3.402823466e+38f;
    }

    return result;
}
}   // namespace f4m_1410f4830

// @f4 0x1410f48b0
namespace f4m_1410f48b0 {
// FUN_1410f48b0: appends a new 16-byte record to a byte buffer: makes room for it (FUN_14086c050), builds it in place
// (four floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX), unknown08(-FLT_MAX), unknown0c(-FLT_MAX) {}

    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle FUN_1410f48b0();
    void FUN_14086c050(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::FUN_1410f48b0()
{
    uint32_t newSize = size + sizeof(Record);
    FUN_14086c050(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace f4m_1410f48b0

// @f4 0x1410f4920
namespace f4m_1410f4920 {
// Appends a 16-byte slot initialized to four -FLT_MAX values and returns a handle (buffer, offset) to it.

struct SlotBuffer;

struct LowestFloats
{
	LowestFloats() : a(-3.402823466e+38f), b(-3.402823466e+38f), c(-3.402823466e+38f), d(-3.402823466e+38f) {}

	float a;  // 00
	float b;  // 04
	float c;  // 08
	float d;  // 0C
};

struct SlotHandle
{
	SlotBuffer* buffer;  // 00
	uint32_t offset;     // 08
};

struct SlotBuffer
{
	void FUN_14086c050(uint32_t a_size) throw();
	SlotHandle FUN_1410f4920();

	char* data;      // 00
	uint32_t unk08;  // 08
	uint32_t size;   // 0C
};

SlotHandle SlotBuffer::FUN_1410f4920()
{
	uint32_t newSize = size + 16;
	FUN_14086c050(newSize);
	uint32_t offset = size;
	SlotHandle handle;
	handle.buffer = this;
	handle.offset = offset;
	size = newSize;
	new (data + offset) LowestFloats();
	return handle;
}
}   // namespace f4m_1410f4920

// @f4 0x1410f4a00
namespace f4m_1410f4a00 {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern int _tls_index;
extern __declspec(thread) ThreadData* DAT_146a8c8f0;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret FUN_1410f4a00(Callback* cb, uint32_t* arg);
};

Info* FUN_1410f6ed0(Buffer* b) throw();
void FUN_14086c050(Buffer* b, uint32_t size) throw();
void FUN_1411649e0(void* p, void* val, uint32_t type) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::FUN_1410f4a00(Callback* cb, uint32_t* arg)
{
    Info* info = FUN_1410f6ed0(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x70) + this->used;
    FUN_14086c050(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = DAT_146a8c8f0;
        Table* table = td->table;
        uint64_t idx64 = td->index;
        uint32_t idx = (uint32_t)idx64;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        FUN_1411649e0(ptr, *res, *arg);
    }
    return r;
}
}   // namespace f4m_1410f4a00

// @f4 0x1410f4ad0
namespace f4m_1410f4ad0 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* FUN_1410f4ad0(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410f4ad0

// @f4 0x1410f4b20
namespace f4m_1410f4b20 {
struct Actor;
struct BehaviorNode;
struct StringEntry;
struct MemoryManager;

typedef bool (*ThresholdPredicate)(float value);
typedef float (*ActorComparison)(Actor* attacker, Actor* target);

struct ActorOperands
{
    uint64_t selectionState;
};

struct PredicateExpression
{
    ThresholdPredicate predicate;
    ActorComparison comparison;
    ActorOperands operands;
};

struct ConditionalNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    PredicateExpression expression;
    bool inverted;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const char DAT_142d698b8;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_1410cb900(ConditionalNode* node);

ConditionalNode* FUN_1410f4b20(const PredicateExpression& expression, bool inverted)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    ConditionalNode* node = static_cast<ConditionalNode*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(ConditionalNode), 0, false));
    if (node)
    {
        FUN_1410cb900(node);
        node->dispatch = &DAT_142d698b8;
        node->expression = expression;
        node->inverted = inverted;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410f4b20

// @f4 0x1410f4bc0
namespace f4m_1410f4bc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142d69438[];
void FUN_1410cb900(void*);
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, size_t, int, bool);

void* FUN_1410f4bc0(void* apArg1, void* apArg2, int apArg3)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* rbx = FUN_141b0efd0(DAT_1438cc980, 0x38, 0, false);
    if (rbx)
    {
        FUN_1410cb900(rbx);
        *(void**)rbx = (void*)DAT_142d69438;
        *(void**)((char*)rbx + 0x28) = *(void**)apArg1;
        *(int*)((char*)rbx + 0x30) = *(int*)apArg2;
        return rbx;
    }
    return rbx;
}
}   // namespace f4m_1410f4bc0

// @f4 0x1410f4c50
namespace f4m_1410f4c50 {
struct Pair {
    void* first;
    uint64_t second;
};

// FUN_1410f4c50: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* FUN_1410f4c50(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}
}   // namespace f4m_1410f4c50

// @f4 0x1410f4ca0
namespace f4m_1410f4ca0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBash;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBash>::Create();
}   // namespace f4m_1410f4ca0

// @f4 0x1410f4d10
namespace f4m_1410f4d10 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBlock;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::Create();
}   // namespace f4m_1410f4d10

// @f4 0x1410f4d80
namespace f4m_1410f4d80 {
struct MemoryManager;

struct BlockAttackNode {
    const void* dispatch;
    void* configuration;
    BlockAttackNode* parent;
    const char* name;
    uint32_t flags;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d694f8[];

extern void FUN_141b0f450(MemoryManager* manager, int32_t* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern BlockAttackNode* FUN_1410cb900(BlockAttackNode* node);

BlockAttackNode* FUN_1410f4d80() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    BlockAttackNode* node = static_cast<BlockAttackNode*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(BlockAttackNode), 0, false));
    if (node) {
        FUN_1410cb900(node);
        node->dispatch = DAT_142d694f8;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410f4d80

// @f4 0x1410f4df0
namespace f4m_1410f4df0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBlockThreat;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::Create();
}   // namespace f4m_1410f4df0

// @f4 0x1410f4e60
namespace f4m_1410f4e60 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorParry;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorParry>::Create();
}   // namespace f4m_1410f4e60

// @f4 0x1410f4f10
namespace f4m_1410f4f10 {
// src: reasoned (an entry header; its name length at 0x18)
struct EntryInfo_1410f4f10
{
    uint8_t  unk00[0x18];
    uint32_t nameLength; // 0x18
};

void FUN_141164d70(void* entry); // destroys an entry in place

// src: reasoned (a stack of variable-size entries)
struct EntryStack_1410f4f10
{
    void                 FUN_1410f4f10();
    EntryInfo_1410f4f10* FUN_1410f6ed0();

    uint8_t* base; // 0x00
    uint32_t unk08;
    uint32_t top;  // 0x0C, offset of the end of the last entry
};

// Pops the top entry: destroys it and moves the top back by its padded size.
void EntryStack_1410f4f10::FUN_1410f4f10()
{
    uint32_t size = ((FUN_1410f6ed0()->nameLength + 3) & ~3u) + 0x70;
    FUN_141164d70(base + (top - size));
    top -= (size + 3) & ~3u;
}
}   // namespace f4m_1410f4f10

// @f4 0x1410f4f60
namespace f4m_1410f4f60 {
extern float DAT_145ad8f08;

struct Element
{
    uint8_t unk00[0x18];
    float position[3];
};

struct Tester
{
    bool FUN_140dab700(const float* position, float radius);
};

struct TestContext
{
    void* unk00;
    Tester* tester;

    Tester* GetTester() const { return tester; }
};

struct TestVisitor
{
    TestContext* context;
    int operator()(Element* element) const
    {
        return !context->GetTester()->FUN_140dab700(element->position, DAT_145ad8f08);
    }
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Element** begin() { return size == 0 ? 0 : static_cast<Element**>(data); }
    Element** end() { return size == 0 ? 0 : static_cast<Element**>(data) + size; }

    int FUN_1410f4f60(const TestVisitor& visitor);
};

int ElementArray::FUN_1410f4f60(const TestVisitor& visitor)
{
    int result = 1;
    for (Element* element : *this)
    {
        result = visitor(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410f4f60
