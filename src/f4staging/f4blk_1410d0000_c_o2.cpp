// src/f4staging/f4blk_1410d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1410dc000
namespace f4m_1410dc000 {
void FUN_1410dc180(void* apThis);

void* FUN_1410dc000(void* apThis)
{
	FUN_1410dc180(apThis);
	return apThis;
}
}   // namespace f4m_1410dc000

// @f4 0x1410dc020
namespace f4m_1410dc020 {
void FUN_1410dc270(void* apThis);

void* FUN_1410dc020(void* apThis)
{
	FUN_1410dc270(apThis);
	return apThis;
}
}   // namespace f4m_1410dc020

// @f4 0x1410dc040
namespace f4m_1410dc040 {
void FUN_1410dc360(void* apThis);

void* FUN_1410dc040(void* apThis)
{
	FUN_1410dc360(apThis);
	return apThis;
}
}   // namespace f4m_1410dc040

// @f4 0x1410dc060
namespace f4m_1410dc060 {
struct BehaviorTreeValueBinding;
struct CombatInventoryItem;

void FUN_1410dc450(BehaviorTreeValueBinding* binding, const char* name,
                   const uint32_t* itemCategory, CombatInventoryItem* item);

BehaviorTreeValueBinding* FUN_1410dc060(BehaviorTreeValueBinding* binding, const char* name,
                                       const uint32_t* itemCategory, CombatInventoryItem* item)
{
    FUN_1410dc450(binding, name, itemCategory, item);
    return binding;
}
}   // namespace f4m_1410dc060

// @f4 0x1410dc180
namespace f4m_1410dc180 {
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
extern char DAT_142d67ce8;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_1410dc180(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d67ce8;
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
}   // namespace f4m_1410dc180

// @f4 0x1410dc270
namespace f4m_1410dc270 {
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
extern char DAT_142d67c28;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_1410dc270(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d67c28;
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
}   // namespace f4m_1410dc270

// @f4 0x1410dc450
namespace f4m_1410dc450 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_142d0bf80[];     // "ValueNode - %s"

// A temporary BSFixedString: constructed by FUN_141b41d40 (BSFixedString(const char*), which returns the string),
// destroyed by FUN_141b41e60.
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

BSFixedString_FUN_141b41e60* FUN_141b41d40(BSFixedString_FUN_141b41e60* self, const char* string) throw();

// A stored BSFixedString; its assignment is FUN_141b41fc0.
class StoredName_FUN_141b41fc0
{
public:
    StoredName_FUN_141b41fc0& operator=(const BSFixedString_FUN_141b41e60& other) throw();

    const char* data;
};

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

struct CombatInventoryItem
{
    enum TYPE
    {
    };
};

struct ValueContext_1410dc450
{
    void* pad00;
    StoredName_FUN_141b41fc0 name;      // 0x08
};

// src: RTTI (vtable ??_7?$CombatBehaviorTreeValueNodeT@IW4TYPE@CombatInventoryItem@@@@6B@)
template <class T, class Value>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeValueNodeT(ValueContext_1410dc450* context, const Value& value) throw() : context(context), value(value) {}
    virtual ~CombatBehaviorTreeValueNodeT();

    ValueContext_1410dc450* context;    // 0x28
    Value value;                        // 0x30
};

// The registration entry for a named node; its constructor is FUN_1410c95a0.
class NodeEntry_FUN_1410c95a0
{
public:
    NodeEntry_FUN_1410c95a0(const char* name, CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900* node);

    void* data[2];
};

// Creates a value node for the inventory item type, names the context, and returns its "ValueNode - <name>" entry.
NodeEntry_FUN_1410c95a0 FUN_1410dc450(const char* name, const CombatInventoryItem::TYPE* value, ValueContext_1410dc450* context)
{
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900* node =
        new CombatBehaviorTreeValueNodeT<uint32_t, CombatInventoryItem::TYPE>(context, *value);
    {
        BSFixedString_FUN_141b41e60 temporary;
        context->name = *FUN_141b41d40(&temporary, name);
    }
    char label[0x104];
    FormatTextBuffer(label, sizeof(label), DAT_142d0bf80, name);
    return NodeEntry_FUN_1410c95a0(label, node);
}
}   // namespace f4m_1410dc450

// @f4 0x1410dc540
namespace f4m_1410dc540 {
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
Cursor* FUN_1410dc540(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410dc540

// @f4 0x1410dc5e0
namespace f4m_1410dc5e0 {
uint64_t FUN_1410dfad0();
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_1410dd7c0(uint64_t);

uint64_t FUN_1410dc5e0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_1410dfad0();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (((((value2 + 3) & 0xfffffffcu) + 0x18) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 0x18) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    FUN_1410dd7c0((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9) + 0x8) = 0;
    return arg2;
}
}   // namespace f4m_1410dc5e0

// @f4 0x1410dc650
namespace f4m_1410dc650 {
struct SingletonArray_1410dc650 {
    unsigned char pad[0x18];
    uint32_t elementSize;
};

struct Buffer_1410dc650 {
    char* data;             // +0x00
    unsigned char pad[4];
    uint32_t used;          // +0x0c
};

struct BufferSlot_1410dc650 {
    Buffer_1410dc650* buffer;
    uint32_t offset;
};

struct Context_1410dc650;
extern __declspec(thread) Context_1410dc650* DAT_146a8c8f0;

SingletonArray_1410dc650* FUN_1410dfad0();
void FUN_14086c050(Buffer_1410dc650* buffer, uint32_t size);
void FUN_141105f50(void* element, uint32_t size);

BufferSlot_1410dc650* FUN_1410dc650(Buffer_1410dc650* buffer, BufferSlot_1410dc650* slot, uint32_t (**provider)(Context_1410dc650*))
{
    uint32_t size = ((FUN_1410dfad0()->elementSize + 3) & ~3u) + 0x18;
    size = (size & ~3u) + buffer->used;
    FUN_14086c050(buffer, size);
    uint32_t offset = buffer->used;
    buffer->used = size;
    slot->buffer = buffer;
    slot->offset = offset;
    char* element = buffer->data + offset;
    if (element) {
        Context_1410dc650* ctx = DAT_146a8c8f0;
        uint32_t n = (*provider)(ctx);
        FUN_141105f50(element, n);
    }
    return slot;
}
}   // namespace f4m_1410dc650

// @f4 0x1410dc6f0
namespace f4m_1410dc6f0 {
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
Cursor* FUN_1410dc6f0(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410dc6f0

// @f4 0x1410dc740
namespace f4m_1410dc740 {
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
Cursor* FUN_1410dc740(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410dc740

// @f4 0x1410dc790
namespace f4m_1410dc790 {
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
Cursor* FUN_1410dc790(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410dc790

// @f4 0x1410dc7e0
namespace f4m_1410dc7e0 {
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
Cursor* FUN_1410dc7e0(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410dc7e0

// @f4 0x1410dc830
namespace f4m_1410dc830 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_141b10fd0(uint64_t);
uint64_t FUN_141b10d00(uint64_t);

uint64_t FUN_1410dc830(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (value1 + 0x28));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x28);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    FUN_141b10fd0((static_cast<uint64_t>(value3) + value7));
    FUN_141b10d00((static_cast<uint64_t>(value3) + value7) + 0x10);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x20) = 2;
    return arg2;
}
}   // namespace f4m_1410dc830

// @f4 0x1410dc8a0
namespace f4m_1410dc8a0 {
struct Array_1410dc8a0
{
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct Element_1410dc8a0
{
    Array_1410dc8a0 firstArray;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;

    void Init(uint32_t value, uint32_t callbackResult);
};

struct U32_1410dc8a0 { uint32_t v; };

typedef uint32_t (*CallbackFunc_1410dc8a0)(void*);

struct Builder_1410dc8a0;

struct Result_1410dc8a0
{
    Builder_1410dc8a0* builder;
    uint32_t used;
    Result_1410dc8a0(Builder_1410dc8a0* b, uint32_t u) : builder(b), used(u) {}
};

struct Builder_1410dc8a0
{
    uint8_t* buffer;
    uint32_t unk08;
    uint32_t used;

    Result_1410dc8a0 FUN_1410dc8a0(CallbackFunc_1410dc8a0* callback, uint32_t* value);
};

extern "C" void FUN_14086c050(Builder_1410dc8a0* builder, uint32_t count);
extern "C" void* FUN_1410c0b70();
extern "C" void FUN_141b10fd0(void* array);
extern "C" void FUN_141b10d00(void* array);

inline void Element_1410dc8a0::Init(uint32_t value, uint32_t callbackResult)
{
    FUN_141b10fd0(&firstArray);
    FUN_141b10d00(&unk10);
    unk18 = value;
    unk20 = callbackResult;
}

Result_1410dc8a0 Builder_1410dc8a0::FUN_1410dc8a0(CallbackFunc_1410dc8a0* callback, uint32_t* value)
{
    uint32_t grown = used + 0x28;
    FUN_14086c050(this, grown);

    Result_1410dc8a0 result(this, used);
    used = grown;

    Element_1410dc8a0* element = (Element_1410dc8a0*)(buffer + result.used);
    if (element != 0)
    {
        U32_1410dc8a0 flags;
        flags.v = *value;
        uint32_t callbackResult = (*callback)(FUN_1410c0b70());
        element->Init(flags.v, callbackResult);
    }
    return result;
}
}   // namespace f4m_1410dc8a0

// @f4 0x1410dc940
namespace f4m_1410dc940 {
// Heap that node allocations come from, and its initialisation flag.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d67c88;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool clear);
void FUN_1410cb900(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* FUN_1410dc940(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d67c88;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410dc940

// @f4 0x1410dc9d0
namespace f4m_1410dc9d0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d676e8;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_1410dc9d0(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d676e8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410dc9d0

// @f4 0x1410dcab0
namespace f4m_1410dcab0 {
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

// src: RTTI
class ValueChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorChildSelector;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector> >::Create();
}   // namespace f4m_1410dcab0

// @f4 0x1410dcb20
namespace f4m_1410dcb20 {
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

class CombatBehaviorDynamicConditionalNode;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>::Create();
}   // namespace f4m_1410dcb20

// @f4 0x1410dcb90
namespace f4m_1410dcb90 {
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

class CombatBehaviorEquipObject;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>::Create();
}   // namespace f4m_1410dcb90

// @f4 0x1410dcc00
namespace f4m_1410dcc00 {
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

class CombatBehaviorEquipRangedWeapon;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>::Create();
}   // namespace f4m_1410dcc00

// @f4 0x1410dcc70
namespace f4m_1410dcc70 {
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

class CombatBehaviorEquipSpell;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>::Create();
}   // namespace f4m_1410dcc70

// @f4 0x1410dcce0
namespace f4m_1410dcce0 {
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

class CombatBehaviorPause;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPause>::Create();
}   // namespace f4m_1410dcce0

// @f4 0x1410dcd50
namespace f4m_1410dcd50 {
// Creates a combat behavior spawn-parallel tree node from the shared node pool.
// src: RTTI vftable of CombatBehaviorTreeNodeObject2 for CombatBehaviorSpawnParallel

extern "C" {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142d67628[];
void FUN_141b0f450(void* pool, int* state);
void* FUN_141b0efd0(void* pool, unsigned int size, unsigned int flags, unsigned int align);
void FUN_1410cb900(void* node);
}

struct CombatNode {
    void* vfptr;        // +0x00
    uint64_t unk08;     // +0x08
    uint64_t unk10;     // +0x10
    uint64_t unk18;     // +0x18
    uint64_t unk20;     // +0x20
    void* expression;   // +0x28
    uint32_t value;     // +0x30
};

CombatNode* FUN_1410dcd50(void* expression, void* value)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    CombatNode* node = (CombatNode*)FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, 0);
    if (node) {
        FUN_1410cb900(node);
        node->vfptr = &DAT_142d67628;
        node->expression = *(void**)expression;
        node->value = *(uint32_t*)value;
        return node;
    }
    return nullptr;
}
}   // namespace f4m_1410dcd50

// @f4 0x1410dcdf0
namespace f4m_1410dcdf0 {
extern "C" {
    void FUN_1410c4a30(void* param);
}

struct TargetObject {
    void* vtable;
    uint32_t unk_field_1;
    uint32_t unk_field_0x0c;
};

void FUN_1410dcdf0(TargetObject* self) {
    uint32_t val = self->unk_field_0x0c;
    val -= 0x10;
    
    void* base = self->vtable;
    void* param = (uint8_t*)base + val;
    
    FUN_1410c4a30(param);
    
    self->unk_field_0x0c -= 0x10;
}
}   // namespace f4m_1410dcdf0

// @f4 0x1410dce20
namespace f4m_1410dce20 {
struct Block_1410dce20;

struct Header_1410dce20
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

struct Arena_1410dce20
{
    uint8_t* base;
    uint32_t unk08;
    uint32_t used;
};

Header_1410dce20* FUN_1410dfad0(Arena_1410dce20* arena);
void FUN_1410ddc00(uint8_t* address);

void FUN_1410dce20(Arena_1410dce20* arena)
{
    Header_1410dce20* header = FUN_1410dfad0(arena);
    uint32_t aligned = (header->size + 3) & 0xfffffffc;
    uint32_t block = aligned + 0x18;
    FUN_1410ddc00(arena->base + (arena->used - block));
    arena->used -= (block + 3) & 0xfffffffc;
}
}   // namespace f4m_1410dce20

// @f4 0x1410dcea0
namespace f4m_1410dcea0 {
// A 0x28-byte record in the buffer.
struct Record_1410dcea0
{
    void FUN_1410c4150(); // destructor

    uint8_t unk00[0x28];
};

// A growable byte buffer of records.
struct Buffer_1410dcea0
{
    void FUN_1410dcea0();

    uint8_t* data;  // 0x00
    uint32_t unk08;
    uint32_t used;  // 0x0C
};

// Removes the last record.
void Buffer_1410dcea0::FUN_1410dcea0()
{
    uint32_t offset = used - 0x28;
    reinterpret_cast<Record_1410dcea0*>(data + offset)->FUN_1410c4150();
    used -= sizeof(Record_1410dcea0);
}
}   // namespace f4m_1410dcea0

// @f4 0x1410dced0
namespace f4m_1410dced0 {
class CombatBehaviorEquipContext {};
struct MemoryManager;
struct StringEntry;
struct BehaviorNode;

typedef bool (CombatBehaviorEquipContext::*EquipPredicate)();

struct EvaluateEquipNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    EquipPredicate predicate;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d67b08[];

void FUN_1410cb900(EvaluateEquipNode* node);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

EvaluateEquipNode* FUN_1410dced0(const EquipPredicate& predicate)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    EvaluateEquipNode* node = static_cast<EvaluateEquipNode*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(EvaluateEquipNode), 0, false));
    if (node)
    {
        FUN_1410cb900(node);
        node->dispatch = DAT_142d67b08;
        node->predicate = predicate;
        return node;
    }
    return 0;
}
}   // namespace f4m_1410dced0
