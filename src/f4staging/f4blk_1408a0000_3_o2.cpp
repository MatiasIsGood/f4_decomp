// src/f4staging/f4blk_1408a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1408a3010
namespace f4m_1408a3010 {
struct Node_1408a3010
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1408a3010* a_node, Node_1408a3010* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1408a3010
{
    Node_1408a3010* node;
};

uint32_t FUN_1408a3010(NodeRef_1408a3010* a_this, Node_1408a3010* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1408a3010

// @f4 0x1408a3080
namespace f4m_1408a3080 {
struct Node_1408a3080
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1408a3080* a_node, Node_1408a3080* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1408a3080
{
    Node_1408a3080* node;
};

uint32_t FUN_1408a3080(NodeRef_1408a3080* a_this, Node_1408a3080* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1408a3080

// @f4 0x1408a30f0
namespace f4m_1408a30f0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle_145a5cf50(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        DAT_145a5cf50[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t FUN_1408a30f0(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1408a30f0

// @f4 0x1408a3160
namespace f4m_1408a3160 {
class VisitedItem;

void FUN_140011500(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1408a3160(VisitedItem* const& item)
{
    FUN_140011500(item);
    return 1;
}
}   // namespace f4m_1408a3160

// @f4 0x1408a3190
namespace f4m_1408a3190 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t FUN_1408a3190(VisitedItem* const& item)
{
    FUN_1400115b0(item);
    return 1;
}
}   // namespace f4m_1408a3190

// @f4 0x1408a3270
namespace f4m_1408a3270 {
class CombatTargetSelector
{
public:
    virtual ~CombatTargetSelector();

    uint64_t unk08, unk10;
    uint32_t unk18;
    unsigned int priority;   // 0x1c
};

// src: reasoned name (sorts the array of CombatTargetSelector pointers in CombatController::UpdateTarget)
// Puts the selector with the highest priority first.
int CompareTargetSelectors(const CombatTargetSelector* left, const CombatTargetSelector* right)
{
    if (left->priority < right->priority)
        return 1;
    return left->priority > right->priority ? -1 : 0;
}
}   // namespace f4m_1408a3270

// @f4 0x1408a33b0
namespace f4m_1408a33b0 {
// src: reasoned name. The object visited (virtual slot 5) unless its flag bit 1 is set.
class VisitedUnlessBit1 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Call();  // 05 (reasoned name)

    char unk08[0x24];  // 08
    uint32_t flags;    // 2C
};

// src: reasoned name (one instance of a functor template; the first parameter is the unused functor). Calls the
// object's virtual slot 5 unless flag bit 1 is set; asks to continue.
uint32_t FUN_1408a33b0(void* functor, VisitedUnlessBit1* object)
{
    if ((uint8_t)~(object->flags >> 1) & 1) {
        object->Call();
    }
    return 1;
}
}   // namespace f4m_1408a33b0

// @f4 0x1408a33e0
namespace f4m_1408a33e0 {
// src: reasoned name. An object with a flags word at +0x2c; virtual slot 5 starts it.
class FlaggedStarter {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Start();  // 05 (reasoned name)

    char unk08[0x24];
    uint32_t flags;  // 2C
};

// Whether flag bit 1 (already started) is clear.
inline bool NeedsStart(FlaggedStarter* object)
{
    return !((object->flags >> 1) & 1);
}

// src: reasoned name. Starts the object unless flag bit 1 says it already has; returns 1.
uint32_t FUN_1408a33e0(FlaggedStarter* object)
{
    if (NeedsStart(object)) {
        object->Start();
    }
    return 1;
}
}   // namespace f4m_1408a33e0

// @f4 0x1408a3430
namespace f4m_1408a3430 {
// src: reasoned name. An object with a key at +0x18 and a kind (vtable slot 2).
class KeyedKindObject {
public:
    virtual void V00();
    virtual void V01();
    virtual uint32_t GetKind();  // 10

    char unk08[0x10];
    void* key;  // 18
};

// src: reasoned name. A matcher functor holding the wanted kind (zero for any).
struct KindMatcher {
    const uint32_t* wanted;  // 00
};

// src: reasoned name (one instance of a matcher template). Whether the object has the key and the wanted kind.
bool FUN_1408a3430(KindMatcher* matcher, KeyedKindObject* const* object, void* key)
{
    KeyedKindObject* candidate = *object;
    if (candidate->key == key && (*matcher->wanted == 0 || candidate->GetKind() == *matcher->wanted)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1408a3430

// @f4 0x1408a34d0
namespace f4m_1408a34d0 {
// src: reasoned name. The part asked (virtual slot 5).
class AskedPart {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool Test(void* argument, float threshold);  // 05 (reasoned name)
};

// src: reasoned name. The object holding the part at +0xf8.
struct PartOwnerF8 {
    char unk00[0xf8];
    AskedPart* part;  // F8
};

// src: reasoned name. A functor holding the owner.
struct PartTestFunctor {
    PartOwnerF8* owner;  // 00
};

// src: reasoned name (one instance of a functor template). 1 when the owner's part passes the test with a zero
// threshold, else 0.
uint32_t FUN_1408a34d0(PartTestFunctor* functor, void* argument)
{
    return functor->owner->part->Test(argument, 0.0f) ? 1 : 0;
}
}   // namespace f4m_1408a34d0

// @f4 0x1408a3510
namespace f4m_1408a3510 {
class VisitedItem;

void FUN_1411ede10(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_1408a3510(VisitedItem* const* const& holder)
{
    FUN_1411ede10(*holder);
    return 1;
}
}   // namespace f4m_1408a3510

// @f4 0x1408a3540
namespace f4m_1408a3540 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    float m0;
    float m4;
    float m8;
    float mc;
    unsigned char m10;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    void* m0;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    uint8_t padc[0xc];
    float m18;
    float m1c;
    int m20;
};

extern float DAT_1437243b0;
void FUN_1411edb70(void*, void*);

int FUN_1408a3540(Object2* apArg1, Object* apArg2)
{
    StackObj20 tmp;
    if ((apArg2->m10 & 1) != 0)
    {
        float value = apArg2->m0;
        float value2 = apArg2->m4;
        Object3* value3 = apArg1->m0;
        tmp.m20 = 5;
        tmp.m0 = value;
        float value4 = apArg2->m8;
        tmp.m4 = value2;
        float value5 = apArg2->mc;
        tmp.m8 = value4;
        float value6 = DAT_1437243b0;
        tmp.m18 = value5;
        tmp.m1c = value6;
        FUN_1411edb70(value3->m0, &tmp);
    }
    return 1;
}
}   // namespace f4m_1408a3540

// @f4 0x1408a35c0
namespace f4m_1408a35c0 {
struct FixedString
{
    const void* stringPoolEntry;
};
struct TextSink;

struct TextDestination
{
    TextSink* sink;
};

struct Visitor
{
    TextDestination* destination;
};

struct NamedEntry
{
    uint64_t entryState;
    FixedString name;
};

struct EntryReference
{
    const NamedEntry* entry;
};

const char* FUN_141b41fe0(const FixedString* text);
void FUN_140d09b30(TextSink* sink, const char* text, bool formatted);

uint32_t FUN_1408a35c0(Visitor* visitor, const FixedString* label, const EntryReference* reference)
{
    const char* text = FUN_141b41fe0(label);
    FUN_140d09b30(visitor->destination->sink, text, false);

    const char* name = FUN_141b41fe0(&reference->entry->name);
    FUN_140d09b30(visitor->destination->sink, name, false);
    return 1;
}
}   // namespace f4m_1408a35c0

// @f4 0x1408a3630
namespace f4m_1408a3630 {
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

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408a3630(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408a3630

// @f4 0x1408a36b0
namespace f4m_1408a36b0 {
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

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408a36b0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408a36b0

// @f4 0x1408a3730
namespace f4m_1408a3730 {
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
bool FUN_1408a3730(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408a3730

// @f4 0x1408a37c0
namespace f4m_1408a37c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1408a37c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1408a37c0

// @f4 0x1408a37e0
namespace f4m_1408a37e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1408a37e0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1408a37e0

// @f4 0x1408a3830
namespace f4m_1408a3830 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408a3830 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408a3830 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408a3830* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1408a3830* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1408a3830(void* context, Entry1408a3830** item)
{
    EntryManager1408a3830* manager = DAT_1438ccfd0;
    Entry1408a3830* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408a3830

// @f4 0x1408a3880
namespace f4m_1408a3880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408a3880(ManagedObject* const& object)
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
}   // namespace f4m_1408a3880

// @f4 0x1408a3900
namespace f4m_1408a3900 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408a3900(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1408a3900

// @f4 0x1408a3950
namespace f4m_1408a3950 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1408a3950(ManagedObject* const& object)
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
}   // namespace f4m_1408a3950

// @f4 0x1408a3a10
namespace f4m_1408a3a10 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1408a3a10(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_1408a3a10

// @f4 0x1408a3a50
namespace f4m_1408a3a50 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_1408a3a50(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_1408a3a50

// @f4 0x1408a3ae0
namespace f4m_1408a3ae0 {
struct Result {
    uint64_t unknown000;
};

struct Value {
    int unknown000;
};

struct Object {
    Value* unknown000;
    uint64_t unknown008;
};

extern "C" int FUN_1408a4a00(void* context, Result* result);

int FUN_1408a3ae0(Object* object, void* source, void* context)
{
    Result result;
    result.unknown000 = object->unknown008;
    object->unknown000->unknown000 = FUN_1408a4a00(context, &result);
    return object->unknown000->unknown000;
}
}   // namespace f4m_1408a3ae0

// @f4 0x1408a3b30
namespace f4m_1408a3b30 {
extern float DAT_1437243b0;

struct Msg_1408a3b30
{
	float pos[3];
	float pad0;
	char pad1[8];
	float w;
	float extra;
	int type;
};

struct Input_1408a3b30
{
	float x, y, z, w;
	uint8_t flags;
};

struct Target_1408a3b30
{
	Target_1408a3b30* inner;
};

struct Holder_1408a3b30
{
	Target_1408a3b30* a;
};

struct Owner_1408a3b30
{
	Holder_1408a3b30* h;
};

void FUN_1411edb70(Target_1408a3b30* t, Msg_1408a3b30* m);

int FUN_1408a3b30(Owner_1408a3b30* self, Input_1408a3b30* in)
{
	if (in->flags & 1) {
		Msg_1408a3b30 m;
		m.type = 5;
		Target_1408a3b30* t = self->h->a;
		m.pos[0] = in->x;
		m.pos[1] = in->y;
		m.pos[2] = in->z;
		m.w = in->w;
		m.extra = DAT_1437243b0;
		FUN_1411edb70(t->inner, &m);
	}
	return 1;
}
}   // namespace f4m_1408a3b30

// @f4 0x1408a3bc0
namespace f4m_1408a3bc0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1408a3bc0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1408a3bc0

// @f4 0x1408a3c70
namespace f4m_1408a3c70 {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_60 {
    char bytes[0xa0];

    BlockA0_60* FUN_1408a3c70(const void* source);
};

// Copies 0x60 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_60* BlockA0_60::FUN_1408a3c70(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x60);
    return this;
}
}   // namespace f4m_1408a3c70

// @f4 0x1408a3ca0
namespace f4m_1408a3ca0 {
// src: reasoned name. A 0xa0-byte record whose first 0x14 bytes are copied from a smaller source.
struct BlockA0_14 {
    char bytes[0xa0];

    BlockA0_14* FUN_1408a3ca0(const void* source);
};

// Copies 0x14 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_14* BlockA0_14::FUN_1408a3ca0(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x14);
    return this;
}
}   // namespace f4m_1408a3ca0

// @f4 0x1408a3ce0
namespace f4m_1408a3ce0 {
// A reference-counted object: the count at +8.
struct RefCounted
{
	void* m_vtable00;
	volatile long m_refCount;
};

// A counted pointer: taking the object adds a reference.
struct CountedPtr
{
	CountedPtr(RefCounted* a_object) : m_object(a_object)
	{
		if (m_object)
			_InterlockedIncrement(&m_object->m_refCount);
	}

	RefCounted* m_object;
};

// A BSTArray of counted pointers.
struct CountedPtrArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	uint32_t FUN_1408a3ce0(RefCounted* a_object);
};

// Appends a counted pointer to the object; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t CountedPtrArray::FUN_1408a3ce0(RefCounted* a_object)
{
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(CountedPtr));
	if (index != 0xFFFFFFFF)
		new (static_cast<CountedPtr*>(allocator.data) + index) CountedPtr(a_object);
	return index;
}
}   // namespace f4m_1408a3ce0

// @f4 0x1408a3d50
namespace f4m_1408a3d50 {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int FUN_1408a3d50(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace f4m_1408a3d50

// @f4 0x1408a3dc0
namespace f4m_1408a3dc0 {
class CombatTargetSelector;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef CombatTargetSelector* ItemPtr;
typedef int (*ItemOrder)(const CombatTargetSelector*, const CombatTargetSelector*);

// src: PC_PDB_2019 0x1408a3dc0
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_1408a3dc0

// @f4 0x1408a3eb0
namespace f4m_1408a3eb0 {
class SortCompare10;

// src: reasoned name. A sorted array whose 32-bit count is at +0x10.
struct SortedArray10 {
    char unk00[0x10];
    uint32_t count;  // 10
};

uint32_t FUN_1408a3dc0(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high);  // partitions

// src: reasoned name (one instance of a quicksort template). Sorts [low, high]: partitions, sorts the lower part
// recursively and continues with the upper part in place.
void FUN_1408a3eb0(SortedArray10* array, SortCompare10* compare, uint32_t low, uint32_t high)
{
    while (low < high) {
        uint32_t pivot = FUN_1408a3dc0(array, compare, low, high);
        if (pivot > 0) {
            FUN_1408a3eb0(array, compare, low, pivot - 1);
        }
        if (pivot >= array->count - 1) {
            break;
        }
        low = pivot + 1;
    }
}
}   // namespace f4m_1408a3eb0

// @f4 0x1408a3f40
namespace f4m_1408a3f40 {
extern "C" {
    float FUN_1410b7100(void* param1, void* param2);
}

struct TargetObject {
    float unk_field_0;
    uint32_t unk_field_1;
};

TargetObject* FUN_1408a3f40(TargetObject* self, void* param_rdx, void* param_r8) {
    float result_xmm0 = FUN_1410b7100(param_rdx, param_r8);
    self->unk_field_1 = 0;
    self->unk_field_0 = result_xmm0;
    return self;
}
}   // namespace f4m_1408a3f40

// @f4 0x1408a3fb0
namespace f4m_1408a3fb0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry1408a3fb0
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry1408a3fb0* next;
};

struct ScatterTable1408a3fb0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1408a3fb0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove_1408a3fb0(ScatterTable1408a3fb0* table, ScatterTableEntry1408a3fb0* entries, uint32_t hash, const BSFixedString* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1408a3fb0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1408a3fb0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1408a3fb0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1408a3fb0
