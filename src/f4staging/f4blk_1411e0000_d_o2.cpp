// src/f4staging/f4blk_1411e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x1411ed0b0
namespace f4m_1411ed0b0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411ed0b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411ed0b0

// @f4 0x1411ed130
namespace f4m_1411ed130 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411ed130(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411ed130

// @f4 0x1411ed1c0
namespace f4m_1411ed1c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1411ed1c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411ed1c0

// @f4 0x1411ed1e0
namespace f4m_1411ed1e0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1411ed1e0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1411ed1e0

// @f4 0x1411ed230
namespace f4m_1411ed230 {
extern "C" char *DAT_1438ccfd0;
extern "C" void FUN_1400041b0(void *table, void *form);

struct FormStub
{
    void *vtable;
    unsigned int unk08;
    volatile unsigned int flags;   // +0x0c: a volatile member of the type, not a volatile local
};

// src: reasoned name - tests a form's flag bits and, for two of them, records the form in the shared table
bool RecordFormInFlagRange(void *a1, FormStub **a2)
{
    FormStub *form = *a2;
    char *table = DAT_1438ccfd0;
    unsigned int bits = form->flags & 0x70000000;

    if (bits == 0x10000000 || bits == 0x20000000) {
        FUN_1400041b0(table + 0x100, form);
        (void)form->flags;
    }

    return true;
}
}   // namespace f4m_1411ed230

// @f4 0x1411ed280
namespace f4m_1411ed280 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411ed280(ManagedObject* const& object)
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
}   // namespace f4m_1411ed280

// @f4 0x1411ed3e0
namespace f4m_1411ed3e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411ed3e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411ed3e0

// @f4 0x1411ed430
namespace f4m_1411ed430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411ed430(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411ed430

// @f4 0x1411ed4b0
namespace f4m_1411ed4b0 {
struct Target;
struct Source {
    uint8_t unk00[0x10];
    uint8_t data[8];
};

void FUN_14108be50(Source* source, Target* target);
void FUN_1408c9e60(Target* target, void* data);

// Applies source's data to target.
void FUN_1411ed4b0(Source* source, Target* target) {
    FUN_14108be50(source, target);
    FUN_1408c9e60(target, source ? source->data : 0);
}
}   // namespace f4m_1411ed4b0

// @f4 0x1411ed500
namespace f4m_1411ed500 {
// The base-class stub.  src: traced callee
extern "C" void FUN_14108b4c0(void* p);

// The path builder.  src: traced callee
extern "C" void FUN_1408c9ee0(void* a1, void* a2);

// The pathing search area.  src: RTTI (CombatPathingSearchArea)
struct CombatPathingSearchArea {
    uint8_t m_pad000[0x10];
    uint8_t m_field10[4];   // +0x10
};

// Builds the path from the search area.  src: reasoned name
void FUN_1411ed500(CombatPathingSearchArea* self, void* a2)
{
    FUN_14108b4c0(self);
    return FUN_1408c9ee0(a2, self ? (char*)self + 0x10 : (char*)0);
}
}   // namespace f4m_1411ed500

// @f4 0x1411ed550
namespace f4m_1411ed550 {
extern uint32_t DAT_145ada644, DAT_145ada640;
extern const char DAT_142d7a270[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathingSearchArea; caches the registered type ID.
uint32_t FUN_1411ed550() {
    if (!(DAT_145ada644 & 1)) {
        DAT_145ada644 |= 1;
        return DAT_145ada640 = FUN_14108a550(DAT_142d7a270);
    }
    return DAT_145ada640;
}
}   // namespace f4m_1411ed550

// @f4 0x1411ed5a0
namespace f4m_1411ed5a0 {
struct Node_1411ed5a0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411ed5a0* a_node, Node_1411ed5a0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1411ed5a0
{
    Node_1411ed5a0* node;
};

uint32_t FUN_1411ed5a0(NodeRef_1411ed5a0* a_this, Node_1411ed5a0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411ed5a0

// @f4 0x1411ed610
namespace f4m_1411ed610 {
struct Node_1411ed610
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1411ed610* a_node, Node_1411ed610* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1411ed610
{
    Node_1411ed610* node;
};

uint32_t FUN_1411ed610(NodeRef_1411ed610* a_this, Node_1411ed610* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1411ed610

// @f4 0x1411ed680
namespace f4m_1411ed680 {
struct Node_1411ed680
{
    char pad00[2];
    uint8_t kind;       // 0x02
    uint8_t flags;      // 0x03
};

typedef bool (*Handler_1411ed680)(Node_1411ed680* node, Node_1411ed680* other);

extern Handler_1411ed680** DAT_145a5cf50;

struct Holder_1411ed680
{
    Node_1411ed680* node;

    int FUN_1411ed680(Node_1411ed680* other);
};

int Holder_1411ed680::FUN_1411ed680(Node_1411ed680* other)
{
    if (other->flags & 0x80)
    {
        Node_1411ed680* mine = node;
        bool result = DAT_145a5cf50[other->kind][mine->kind](other, mine);
        if (result != (bool)(other->flags & 1))
            return false;
    }
    return true;
}
}   // namespace f4m_1411ed680

// @f4 0x1411ed6e0
namespace f4m_1411ed6e0 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	volatile unsigned __int64 u140;
	volatile unsigned int u148;
	volatile unsigned int u14c;
	volatile unsigned int u150;
	char pad154[0x4];
	volatile unsigned __int64 u158;
	volatile unsigned __int64 u160;
};
extern void* DAT_142d7a298[];
void FUN_1424c1f50(Object* apThis);

Object* FUN_1411ed6e0(Object* apThis)
{
	FUN_1424c1f50(apThis);
	apThis->pVtable = DAT_142d7a298;
	apThis->u140 = 0;
	apThis->u148 = 0;
	apThis->u14c = 0x7f7fffff;
	apThis->u150 = 0x7f7fffff;
	apThis->u158 = 0;
	apThis->u160 = 0;
	return apThis;
}
}   // namespace f4m_1411ed6e0

// @f4 0x1411ed740
namespace f4m_1411ed740 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x150];
    Object3* m158; // +0x158
    Object2* m160; // +0x160
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d7a298[];
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14249c4f0(void*);
void FUN_1424c2110(Object*);

void FUN_1411ed740(Object* apArg1)
{
    Object2* value = apArg1->m160;
    apArg1->m0 = DAT_142d7a298;
    if (value != 0)
    {
        long count0 = _InterlockedDecrement((long*)&value->m0);
        if (count0 == 0)
        {
            FUN_14249c4f0(value);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
        }
    }
    if (apArg1->m158 != 0)
    {
        Object3* value5 = apArg1->m158;
        if (_InterlockedDecrement((long*)&apArg1->m158->m8) == 0)
        {
            value5->vf1();
        }
    }
    FUN_1424c2110(apArg1);
}
}   // namespace f4m_1411ed740

// @f4 0x1411eda30
namespace f4m_1411eda30 {
class CombatPathingRequest;

bool FUN_1411eda30(const CombatPathingRequest*)
{
    return true;
}
}   // namespace f4m_1411eda30

// @f4 0x1411eda40
namespace f4m_1411eda40 {
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

bool FUN_1411eda40(const CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>*)
{
    return true;
}
}   // namespace f4m_1411eda40

// @f4 0x1411eda50
namespace f4m_1411eda50 {
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric;

bool FUN_1411eda50(const CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>*)
{
    return true;
}
}   // namespace f4m_1411eda50

// @f4 0x1411eda60
namespace f4m_1411eda60 {
struct Entry_1411eda60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct Owner_1411eda60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58[0x2a];
    uint8_t flags82;
    uint8_t flags83;
    uint8_t unk84;
};

struct Source_1411eda60 {
    uint8_t unk00[0x90];
    Entry_1411eda60* entries;
    uint8_t unk98[0x8];
    uint32_t count;
    uint8_t unkA4[0x4];
    uint32_t lastIndex;
};

void FUN_1424891f0(void* target, Entry_1411eda60* entry);

void FUN_1411eda60(Owner_1411eda60* owner, Source_1411eda60** source)
{
    if ((owner->flags82 & 2) <= 0)
    {
        return;
    }
    Source_1411eda60* src = *source;
    Entry_1411eda60* entry;
    if (src->count == 0)
    {
        entry = 0;
    }
    else
    {
        entry = &src->entries[src->count - 1];
    }
    uint8_t saved = owner->flags83;
    FUN_1424891f0(&owner->unk58, entry);
    owner->flags83 = saved;
}
}   // namespace f4m_1411eda60

// @f4 0x1411edad0
namespace f4m_1411edad0 {
class CombatPathingRequest;

void FUN_1411edad0(CombatPathingRequest*)
{
}
}   // namespace f4m_1411edad0

// @f4 0x1411edae0
namespace f4m_1411edae0 {
extern "C" void FUN_14249c4f0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1411edae0 {
    uint8_t unk00[0x144];
    uint32_t flags;
    uint8_t unk148[0x18];
    void* unk160;
};

struct RefCounted_1411edae0 {
    volatile long refCount;
};

extern "C" void FUN_1411edae0(Cls_1411edae0* self, void* other)
{
    self->flags |= 1U;
    if (other == nullptr || *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(other) + 0x48) != 5) {
        self->flags |= 2U;
    }
    void* rbx = self->unk160;
    if (rbx != nullptr) {
        self->unk160 = nullptr;
        RefCounted_1411edae0* rc = static_cast<RefCounted_1411edae0*>(rbx);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            FUN_14249c4f0(rbx);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        }
    }
}
}   // namespace f4m_1411edae0

// @f4 0x1411edb70
namespace f4m_1411edb70 {
extern "C" long _InterlockedIncrement(long volatile* value);

struct MemoryManager;
struct SoundDefArray;
struct SoundDefArrayBase;

extern "C" uint32_t DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;

extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t flags, uint32_t align);
extern "C" void* FUN_141b10fd0(void* array);
extern "C" void* FUN_141b10d00(void* array);
extern "C" void FUN_1406d84d0(SoundDefArray* object);
extern "C" void* FUN_140029720(SoundDefArray* array, void* item);

// The base of the reference-counted array; its zero-initializer is a shared helper.
struct SoundDefArrayBase {
    uint32_t size;           // +0x00
};

// The reference-counted array of automatic weapon sound definitions.  src: reasoned name
struct SoundDefArray {
    void* data;              // +0x00
    uint32_t capacity;       // +0x08
    uint32_t unk0c;          // +0x0c
    SoundDefArrayBase base;  // +0x10
    uint32_t unk14;          // +0x14
    long refCount;           // +0x18
    uint32_t unk1c;          // +0x1c
};

// The owner keeps the array behind a reference-counted slot.  src: reasoned name
struct Owner {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90;
    SoundDefArray* array;    // +0x98
};

void* FUN_1411edb70(Owner* owner, void* item)
{
    SoundDefArray* array = owner->array;
    if (!array) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(SoundDefArray), 0, 0);
        SoundDefArray* fresh;
        if (memory) {
            fresh = (SoundDefArray*)memory;
            FUN_141b10fd0(fresh);
            FUN_141b10d00(&fresh->base);
            fresh->refCount = 0;
            _InterlockedIncrement(&fresh->refCount);
        } else {
            fresh = 0;
        }
        array = fresh;

        SoundDefArray* previous = owner->array;
        if (previous != array) {
            if (array)
                _InterlockedIncrement(&array->refCount);
            owner->array = array;
            if (previous)
                FUN_1406d84d0(previous);
        }
        if (array)
            FUN_1406d84d0(array);
    }
    return FUN_140029720(array, item);
}
}   // namespace f4m_1411edb70

// @f4 0x1411edc50
namespace f4m_1411edc50 {
class PathValueContext;

class PathValueSource {
public:
    virtual ~PathValueSource();
    virtual float GetValue() const;
};

extern const float DAT_142c48d60;

// src: reasoned name from forwarding the value query or returning the default.
float QueryPathValueOrDefault(const PathValueContext* context)
{
    PathValueSource* source = *reinterpret_cast<PathValueSource* const*>(
        reinterpret_cast<const unsigned char*>(context) + 0x100);
    if (source) {
        return source->GetValue();
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1411edc50

// @f4 0x1411edc80
namespace f4m_1411edc80 {
// src: PC_PDB_2019 0x1411edc80 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_14000d7d0(uint8_t*, uint8_t*);
uint8_t* FUN_1408b7150(uint8_t*);
void FUN_1424c22b0(uint8_t*, uint8_t*);

void FUN_1411edc80(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    int32_t r3;
    FUN_1424c22b0(self, a1);
    *(uint32_t*)(a1 + 0x140) = *(uint32_t*)(self + 0x140);
    *(uint32_t*)(a1 + 0x144) = *(uint32_t*)(self + 0x144);
    *(uint32_t*)(a1 + 0x14c) = *(uint32_t*)(self + 0x14c);
    FUN_14000d7d0((a1 + 0x160), (self + 0x160));
    t0 = *(uint64_t*)(self + 0x158);
    if ((t0 != (uint64_t)0)) {
        r1 = FUN_1408b7150((uint8_t*)t0);
        v0 = r1;
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t*)(a1 + 0x158);
    if ((t2 != (uint64_t)v0)) {
        if (((uint64_t)v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(v0 + 0x8));
            v1 = v0;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(a1 + 0x158) = (uint64_t)v1;
        if ((t2 != (uint64_t)0)) {
            r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((r3 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
    }
}
}   // namespace f4m_1411edc80

// @f4 0x1411edd20
namespace f4m_1411edd20 {
class CombatPathingRequestCovered;

int FUN_1411edd20(const CombatPathingRequestCovered*)
{
    return 0;
}
}   // namespace f4m_1411edd20

// @f4 0x1411edd30
namespace f4m_1411edd30 {
class CombatPathingRequest;

int FUN_1411edd30(const CombatPathingRequest*)
{
    return 0;
}
}   // namespace f4m_1411edd30

// @f4 0x1411edd40
namespace f4m_1411edd40 {
struct Object;

struct Object
{
    uint8_t pad0[0x160];
    unsigned char m160; // +0x160
};

void FUN_14000d7d0(void*);

void FUN_1411edd40(Object* apArg1)
{
    FUN_14000d7d0(&apArg1->m160);
}
}   // namespace f4m_1411edd40

// @f4 0x1411edd60
namespace f4m_1411edd60 {
// src: PC_PDB_2019 0x1411edd60

namespace {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct PathingBlockTable {
    uint32_t u00;
    uint32_t countA;
    uint32_t countB;
};

struct PathingBlockManager {
    uint8_t u00[0x20];
    PathingBlockTable table;
    uint8_t u2C[0x48 - 0x2C];
    BSSpinLock lock;
};

struct CheckArgs {
    const NiPoint3* location;
    const float* radius;
};

struct CheckFunctor {
    int* result;
    CheckArgs* args;
};
}  // namespace

extern "C" {
extern PathingBlockManager* DAT_145a5cd60;
void FUN_1411f10d0(PathingBlockTable*, CheckFunctor*);
}

class CombatPathingRequest {
public:
    bool CheckLocationBlocked(const NiPoint3& arLocation, float afRadius);
};

bool CombatPathingRequest::CheckLocationBlocked(const NiPoint3& arLocation, float afRadius) {
    PathingBlockManager* mgr = DAT_145a5cd60;
    CheckArgs args = {&arLocation, &afRadius};
    PathingBlockTable* table = &mgr->table;
    uint32_t countA = table->countA;
    int notBlocked = 1;
    if (countA != table->countB) {
        LockGuard guard(&mgr->lock);
        CheckFunctor fn = {&notBlocked, &args};
        FUN_1411f10d0(table, &fn);
    }
    return notBlocked == 0;
}
}   // namespace f4m_1411edd60

// @f4 0x1411ede10
namespace f4m_1411ede10 {
struct EntryCollection;

struct CollectionEntry
{
    std::aligned_storage<0x2b, 1>::type entryState;
    unsigned char mode : 2;
    unsigned char reservedFlag : 1;
    unsigned char optionEnabled : 1;
    uint32_t optionData;
    float parameter;
};

void FUN_1424c2b00(EntryCollection* collection, const CollectionEntry& entry,
                   bool useParameter, float parameter, bool optionEnabled);

void FUN_1411ede10(EntryCollection* collection, const CollectionEntry& entry)
{
    FUN_1424c2b00(collection, entry, entry.mode == 1, entry.parameter, entry.optionEnabled != 0);
}
}   // namespace f4m_1411ede10

// @f4 0x1411ede50
namespace f4m_1411ede50 {
struct Entry_1411ede50
{
    char pad00[0x2b];
    uint8_t flags;              // 0x2b
    char pad2c[4];
    float value;                // 0x30
    char pad34[4];
};

struct EntryArray_1411ede50
{
    Entry_1411ede50* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_1411ede50* begin() { return size == 0 ? 0 : data; }
    Entry_1411ede50* end() { return size == 0 ? 0 : data + size; }
};

void FUN_1424c2b00(void* self, Entry_1411ede50* entry, bool flag, float value, bool extra);

void FUN_1411ede50(void* self, EntryArray_1411ede50* array)
{
    Entry_1411ede50* it = array->begin();
    Entry_1411ede50* last = array->end();
    for (; it != last; ++it)
        FUN_1424c2b00(self, it, (it->flags & 3) == 1, it->value, (it->flags >> 3) & 1);
}
}   // namespace f4m_1411ede50

// @f4 0x1411edee0
namespace f4m_1411edee0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct Item {
    uint16_t type;
    uint16_t unk02;
    uint32_t unk04;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
};

struct ItemArray {
    uint32_t capacity;  // 00, top bit set: items stored inline
    uint32_t unk04;
    Item* heapItems;    // 08
    uint32_t IsInline() const { return capacity >> 31; }
    Item* Data() { return IsInline() ? (Item*)&heapItems : heapItems; }
};

struct Holder {
    virtual void Unk00();
    virtual void Destroy();
    uint32_t refCount;  // 08
    uint32_t unk0c;
    ItemArray array;    // 10
};

struct Owner {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    Holder* holder;     // 158
};

Holder* FUN_1408b3020(void* memory) throw();
void FUN_1408c4bb0(ItemArray* array, uint16_t type) throw();
uint32_t FUN_1408b4e70(ItemArray* array, void* key) throw();

void FUN_1411edee0(Owner* self, void* key, uint16_t type, bool reset)
{
    if (!self->holder) {
        Holder* created = (Holder*)HeapAllocate(0x160);
        if (created)
            created = FUN_1408b3020(created);
        Holder* old = self->holder;
        if (old != created) {
            if (created)
                _InterlockedIncrement((long*)&created->refCount);
            self->holder = created;
            if (old) {
                if (_InterlockedDecrement((long*)&old->refCount) == 0)
                    old->Destroy();
            }
        }
    } else if (reset) {
        FUN_1408c4bb0(&self->holder->array, type);
    }
    Holder* h = self->holder;
    uint32_t index = FUN_1408b4e70(&h->array, key);
    Item* items = h->array.Data();
    items[index].type = type;
}
}   // namespace f4m_1411edee0
