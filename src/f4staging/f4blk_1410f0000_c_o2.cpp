// src/f4staging/f4blk_1410f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x1410fc670
namespace f4m_1410fc670 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410fc670(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410fc670

// @f4 0x1410fc6f0
namespace f4m_1410fc6f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410fc6f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410fc6f0

// @f4 0x1410fc780
namespace f4m_1410fc780 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410fc780(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410fc780

// @f4 0x1410fc7a0
namespace f4m_1410fc7a0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410fc7a0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410fc7a0

// @f4 0x1410fc7f0
namespace f4m_1410fc7f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410fc7f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410fc7f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410fc7f0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1410fc7f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1410fc7f0(void* context, Entry1410fc7f0** item)
{
    EntryManager1410fc7f0* manager = DAT_1438ccfd0;
    Entry1410fc7f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410fc7f0

// @f4 0x1410fc840
namespace f4m_1410fc840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410fc840(ManagedObject* const& object)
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
}   // namespace f4m_1410fc840

// @f4 0x1410fc8e0
namespace f4m_1410fc8e0 {
struct Reference_140853bf0;

struct Object_1410fc8e0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410fc8e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1410fc8e0 handleRef;
};

struct PathSource_1410fc8e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1410fc8e0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1410fc8e0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1410fc8e0 {
    Params_1410fc8e0* params;
};

struct __declspec(align(16)) ReferenceHolder_1410fc8e0 {
    Reference_1410fc8e0* pointer;
};
void FUN_140023740(const uint32_t*,Reference_140853bf0**);
float FUN_1410b6b10(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_1410fc8e0(const PathSource_1410fc8e0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1410fc8e0(const Filter_1410fc8e0* self, Reference_1410fc8e0* reference)
{
    float distance = FUN_1410b6b10((Reference_140853bf0*)reference, PointsOrNull_1410fc8e0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410fc8e0
int FUN_1410fc8e0(Filter_1410fc8e0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1410fc8e0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_1410fc8e0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1410fc8e0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1410fc8e0

// @f4 0x1410fc9b0
namespace f4m_1410fc9b0 {
struct Reference_140853bf0;

struct Object_1410fc9b0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410fc9b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1410fc9b0 handleRef;
};

struct PathSource_1410fc9b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1410fc9b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1410fc9b0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1410fc9b0 {
    Params_1410fc9b0* params;
};

struct __declspec(align(16)) ReferenceHolder_1410fc9b0 {
    Reference_1410fc9b0* pointer;
};
void FUN_140023740(const uint32_t*,Reference_140853bf0**);
float FUN_1410b6b10(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_1410fc9b0(const PathSource_1410fc9b0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1410fc9b0(const Filter_1410fc9b0* self, Reference_1410fc9b0* reference)
{
    float distance = FUN_1410b6b10((Reference_140853bf0*)reference, PointsOrNull_1410fc9b0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410fc9b0
int FUN_1410fc9b0(Filter_1410fc9b0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1410fc9b0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_1410fc9b0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1410fc9b0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1410fc9b0

// @f4 0x1410fcaf0
namespace f4m_1410fcaf0 {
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
class CombatBehaviorContextCloseMovement {};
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
// src: PC_PDB_2019 0x1410fcaf0
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCloseMovement>()->*Expression.Function)();
}
}   // namespace f4m_1410fcaf0

// @f4 0x1410fcb50
namespace f4m_1410fcb50 {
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
class CombatBehaviorContextCloseMovement {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410fcb50
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCloseMovement>()->*Function)();
}
}   // namespace f4m_1410fcb50

// @f4 0x1410fcc50
namespace f4m_1410fcc50 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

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

struct Node_1410fcc50
{
    char pad00[8];
    StoredName_FUN_141b41fc0 name;      // 0x08
};

struct Context_1410fcc50;
struct Owner_1410fcc50;

Node_1410fcc50* FUN_1410fda20(Context_1410fcc50* context, bool flag) throw();
void FUN_1410cb9e0(Node_1410fcc50* node, Owner_1410fcc50* owner) throw();

// The registration entry for a named node; its constructor is FUN_1410c95a0.
class NodeEntry_FUN_1410c95a0
{
public:
    NodeEntry_FUN_1410c95a0(const char* name, Owner_1410fcc50* owner);

    void* data[2];
};

NodeEntry_FUN_1410c95a0 FUN_1410fcc50(const char* name, Context_1410fcc50* context, Owner_1410fcc50* owner)
{
    Node_1410fcc50* node = FUN_1410fda20(context, true);
    char label[0x104];
    FormatTextBuffer(label, sizeof(label), "ConditionalNode - %s", name);
    {
        BSFixedString_FUN_141b41e60 tmp;
        node->name = *FUN_141b41d40(&tmp, label);
    }
    FUN_1410cb9e0(node, owner);
    return NodeEntry_FUN_1410c95a0(name, owner);
}
}   // namespace f4m_1410fcc50

// @f4 0x1410fcd00
namespace f4m_1410fcd00 {
void FUN_1410fcd20(void* apThis);

void* FUN_1410fcd00(void* apThis)
{
	FUN_1410fcd20(apThis);
	return apThis;
}
}   // namespace f4m_1410fcd00

// @f4 0x1410fcd20
namespace f4m_1410fcd20 {
struct BehaviorNode;
struct InternedString
{
    const char* text;
};

struct CombatBehaviorContextCloseMovement {};
typedef bool (CombatBehaviorContextCloseMovement::*MovementPredicate)() const;

struct BehaviorVariable
{
    uint64_t type;
    InternedString name;
};

struct BehaviorValueNode
{
    const void* dispatch;
    InternedString name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    BehaviorVariable* variable;
    MovementPredicate predicate;
};

struct BehaviorBuilder;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const char DAT_142d69f18;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_1410cb900(BehaviorValueNode* node);
InternedString* FUN_141b41d40(InternedString* name, const char* text);
void FUN_141b41fc0(InternedString* destination, const InternedString* source);
void FUN_141b41e60(InternedString* name);
int FUN_1400431d0(char* buffer, size_t capacity, const char* format, ...);
void FUN_1410c95a0(BehaviorBuilder* builder, const char* name, BehaviorValueNode* node);

inline BehaviorValueNode* AllocateValueNode()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<BehaviorValueNode*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(BehaviorValueNode), 0, false));
}

inline BehaviorValueNode* ConstructValueNode(BehaviorValueNode* node,
                                            const MovementPredicate* predicate,
                                            BehaviorVariable* variable)
{
    FUN_1410cb900(node);
    node->variable = variable;
    node->dispatch = &DAT_142d69f18;
    node->predicate = *predicate;
    return node;
}

BehaviorBuilder* FUN_1410fcd20(BehaviorBuilder* builder, const char* name,
                              const MovementPredicate* predicate, BehaviorVariable* variable)
{
    BehaviorValueNode* storage = AllocateValueNode();
    BehaviorValueNode* node = storage ? ConstructValueNode(storage, predicate, variable) : 0;

    InternedString internedName;
    FUN_141b41fc0(&variable->name, FUN_141b41d40(&internedName, name));
    FUN_141b41e60(&internedName);

    char label[260];
    FUN_1400431d0(label, sizeof(label), "ValueNode - %s", name);
    FUN_1410c95a0(builder, label, node);
    return builder;
}
}   // namespace f4m_1410fcd20

// @f4 0x1410fce10
namespace f4m_1410fce10 {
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
Cursor* FUN_1410fce10(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1410fce10

// @f4 0x1410fce60
namespace f4m_1410fce60 {
struct Elem8_1410fce60 { uint64_t unk00_64; };

struct Iter_1410fce60 {
    void* arr;
    uint32_t off;
    Iter_1410fce60(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_1410fce60 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void FUN_14086c050(uint32_t newSize);
    Iter_1410fce60 FUN_1410fce60();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_1410fce60 Arr_1410fce60::FUN_1410fce60() {
    uint32_t newSize = sizeBytes + 8;
    FUN_14086c050(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_1410fce60 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_1410fce60* p = reinterpret_cast<Elem8_1410fce60*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_1410fce60

// @f4 0x1410fceb0
namespace f4m_1410fceb0 {
uint64_t FUN_140879730();
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_1410ff430(uint64_t);

uint64_t FUN_1410fceb0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_140879730();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (((((value2 + 3) & 0xfffffffcu) + 16) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 16) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    FUN_1410ff430((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9) + 0x8) = static_cast<uint64_t>(0);
    return arg2;
}
}   // namespace f4m_1410fceb0

// @f4 0x1410fcf20
namespace f4m_1410fcf20 {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void FUN_14086c050(uint32_t newSize);
    RangeStreamRef AppendEntry_1410fcf20();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry_1410fcf20()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    FUN_14086c050(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace f4m_1410fcf20
