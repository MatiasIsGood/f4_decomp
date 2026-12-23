// src/f4staging/f4blk_1409b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include "TESForm.h"
#include <type_traits>

// @f4 0x1409b9000
namespace f4m_1409b9000 {
// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Puts a null
// pointer in the slot when there is one (placement new).
void FUN_1409b9000(void* owner, void** slot)
{
    new (slot) void*(0);
}
}   // namespace f4m_1409b9000

// @f4 0x1409b9010
namespace f4m_1409b9010 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_1409b9010(DeletableObject* object) const;
};

void ObjectDeleter::FUN_1409b9010(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409b9010

// @f4 0x1409b9030
namespace f4m_1409b9030 {
// Does nothing (an empty override or callback).
void FUN_1409b9030()
{
}
}   // namespace f4m_1409b9030

// @f4 0x1409b9040
namespace f4m_1409b9040 {
// Does nothing (an empty override or callback).
void FUN_1409b9040()
{
}
}   // namespace f4m_1409b9040

// @f4 0x1409b9050
namespace f4m_1409b9050 {
// Does nothing (an empty override or callback).
void FUN_1409b9050()
{
}
}   // namespace f4m_1409b9050

// @f4 0x1409b9060
namespace f4m_1409b9060 {
extern uint32_t DAT_145a5d104;
extern const char DAT_142d0fe08[];
extern uint32_t DAT_145a5d100;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1409b9060()
{
    if ((DAT_145a5d104 & 1) == 0) {
        DAT_145a5d104 |= 1;
        DAT_145a5d100 = FUN_14108a550(DAT_142d0fe08);
    }
    return DAT_145a5d100;
}
}   // namespace f4m_1409b9060

// @f4 0x1409b90b0
namespace f4m_1409b90b0 {
// src: reasoned — constant 8
int FUN_1409b90b0()
{
    return 8;
}
}   // namespace f4m_1409b90b0

// @f4 0x1409b90c0
namespace f4m_1409b90c0 {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned FUN_1409b90c0(Obj* self) { return (self->m_value >> 14) & 1; }
}   // namespace f4m_1409b90c0

// @f4 0x1409b90d0
namespace f4m_1409b90d0 {
// addr: 0x1409b90d0
// src: PC_PDB_2019 0x1409b90d0
// src: public symbol name BSTArray<BSTTuple<BSPointerHandle<Actor>,float>, BSScrapArrayAllocator>::Insert

class BSScrapArrayAllocator;

// BSTArrayBase::InsertUninitialized
bool FUN_141b10e10(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct ActorHandle_1409b90d0
{
    ActorHandle_1409b90d0(const ActorHandle_1409b90d0& rhs) { handle = rhs.handle; }
    uint32_t handle;
};

struct HandleFloat_1409b90d0
{
    ActorHandle_1409b90d0 first;
    float second;
};

// inline forwarder for the uninitialized-slot insert
inline bool InsertUninit_1409b90d0(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, void* d, uint32_t c, uint32_t i, uint32_t sz)
{
    return FUN_141b10e10(self, f, d, c, i, sz);
}

struct HandleFloatScrapArray_1409b90d0
{
    bool FUN_1409b90d0(uint32_t aiIndex, const HandleFloat_1409b90d0& aValue);

    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

bool HandleFloatScrapArray_1409b90d0::FUN_1409b90d0(uint32_t aiIndex, const HandleFloat_1409b90d0& aValue)
{
    bool inserted = InsertUninit_1409b90d0(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(this)), data, capacity, aiIndex, sizeof(HandleFloat_1409b90d0));
    if (inserted)
        new (&static_cast<HandleFloat_1409b90d0*>(data)[aiIndex]) HandleFloat_1409b90d0(aValue);
    return inserted;
}
}   // namespace f4m_1409b90d0

// @f4 0x1409b9150
namespace f4m_1409b9150 {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x8-byte items, passing the current block and capacity with a scrap-allocator functor.
void FUN_1409b9150(ScrapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10e10(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x8);
}
}   // namespace f4m_1409b9150

// @f4 0x1409b9190
namespace f4m_1409b9190 {
void* FUN_14108b310(void* object);  // what the object gives

// src: reasoned name (the first parameter is the unused owner). Stores what the object gives in the result.
void FUN_1409b9190(void* owner, void* object, void** result)
{
    *result = FUN_14108b310(object);
}
}   // namespace f4m_1409b9190

// @f4 0x1409b91b0
namespace f4m_1409b91b0 {
void FUN_1409b91c0(void* first, void* second);  // the call

// src: reasoned name. Calls 0x1409b91c0 with what both handles hold (the owner is unused).
void FUN_1409b91b0(void* owner, void* const* first, void* const* second)
{
    FUN_1409b91c0(*first, *second);
}
}   // namespace f4m_1409b91b0

// @f4 0x1409b91c0
namespace f4m_1409b91c0 {
// src: reasoned name (variadic callback stub that always fails)
bool AlwaysFalseVariadic_1409b91c0(...)
{
    return false;
}
}   // namespace f4m_1409b91c0

// @f4 0x1409b91e0
namespace f4m_1409b91e0 {
// src: reasoned name. An object with a uint32_t field at +0x8.
struct FieldHolder_u32_8 {
    char unk00[0x8];
    uint32_t field;  // 8
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t FUN_1409b91e0(const FieldHolder_u32_8* holder)
{
    return holder->field;
}
}   // namespace f4m_1409b91e0

// @f4 0x1409b91f0
namespace f4m_1409b91f0 {
// src: reasoned name. An object with a void* field at +0x60.
struct FieldHolder_ptr_60 {
    char unk00[0x60];
    void* field;  // 60
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1409b91f0(const FieldHolder_ptr_60* holder)
{
    return holder->field;
}
}   // namespace f4m_1409b91f0

// @f4 0x1409b9200
namespace f4m_1409b9200 {
// src: reasoned name. An object with a uint8_t field at +0x2d.
struct FieldHolder_u8_2d {
    char unk00[0x2d];
    uint8_t field;  // 2d
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t FUN_1409b9200(const FieldHolder_u8_2d* holder)
{
    return holder->field;
}
}   // namespace f4m_1409b9200

// @f4 0x1409b9210
namespace f4m_1409b9210 {
bool FUN_1409b9210(unsigned* flags, uint32_t mask)
{
    return (flags[12] & mask) != 0;
}
}   // namespace f4m_1409b9210

// @f4 0x1409b9220
namespace f4m_1409b9220 {
// FUN_1409b9220: returns the 32-bit handle at +0x20 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1409b9220 {
    Handle_1409b9220(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1409b9220 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t handle;  // 20

    Handle_1409b9220 FUN_1409b9220();
};

Handle_1409b9220 Object_1409b9220::FUN_1409b9220()
{
    return Handle_1409b9220(handle);
}
}   // namespace f4m_1409b9220

// @f4 0x1409b9230
namespace f4m_1409b9230 {
// src: reasoned name. An owner with an embedded member at +0x40.
struct MemberOwner40 {
    char unk00[0x40];
    char member[1];  // 40
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1409b9230(MemberOwner40* owner)
{
    return owner->member;
}
}   // namespace f4m_1409b9230

// @f4 0x1409b9240
namespace f4m_1409b9240 {
// FUN_1409b9240: returns the 32-bit handle at +0x1C by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1409b9240 {
    Handle_1409b9240(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1409b9240 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t unk18;  // 18
    uint32_t handle;  // 1C

    Handle_1409b9240 FUN_1409b9240();
};

Handle_1409b9240 Object_1409b9240::FUN_1409b9240()
{
    return Handle_1409b9240(handle);
}
}   // namespace f4m_1409b9240

// @f4 0x1409b9250
namespace f4m_1409b9250 {
// Returns the object itself so callers can use the instance as the result.
struct PlacedObject;

PlacedObject* FUN_1409b9250(PlacedObject* object)
{
    return object;
}
}   // namespace f4m_1409b9250

// @f4 0x1409b9260
namespace f4m_1409b9260 {
// src: reasoned name. An object with a uint32_t field at +0x2c.
struct FieldHolder_u32_2c {
    char unk00[0x2c];
    uint32_t field;  // 2c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t FUN_1409b9260(const FieldHolder_u32_2c* holder)
{
    return holder->field;
}
}   // namespace f4m_1409b9260

// @f4 0x1409b9270
namespace f4m_1409b9270 {
// src: reasoned name. The fields this function touches.
struct Record_1409b9270 {
    char unk0[0x1c];
    uint32_t first;  // 1c
    uint32_t second;  // 20
};

// src: reasoned name. Whether the two counts differ.
bool FUN_1409b9270(const Record_1409b9270* record)
{
    return record->first != record->second;
}
}   // namespace f4m_1409b9270

// @f4 0x1409b9280
namespace f4m_1409b9280 {
void FUN_14108bd10(void* first, void* second);  // the call

// src: reasoned name. Calls 0x14108bd10 with the first argument and what the handle holds (the owner is unused).
void FUN_1409b9280(void* owner, void* first, void* const* second)
{
    FUN_14108bd10(first, *second);
}
}   // namespace f4m_1409b9280

// @f4 0x1409b9290
namespace f4m_1409b9290 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1409b9290(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1409b9290(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 4);
}
}   // namespace f4m_1409b9290

// @f4 0x1409b92f0
namespace f4m_1409b92f0 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void FUN_141b11260(Record16* first, Record16* second, Record16* result, uint64_t size);

void FUN_1409b92f0(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    FUN_141b11260(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_1409b92f0

// @f4 0x1409b9330
namespace f4m_1409b9330 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_1409b9330(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 16);
}
}   // namespace f4m_1409b9330

// @f4 0x1409b94a0
namespace f4m_1409b94a0 {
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
bool FUN_1409b94a0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409b94a0

// @f4 0x1409b94f0
namespace f4m_1409b94f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409b94f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409b94f0

// @f4 0x1409b9580
namespace f4m_1409b9580 {
struct Node_1409b9580
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1409b9580* a_node, Node_1409b9580* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1409b9580
{
    Node_1409b9580* node;
};

uint32_t FUN_1409b9580(NodeRef_1409b9580* a_this, Node_1409b9580* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1409b9580

// @f4 0x1409b95f0
namespace f4m_1409b95f0 {
struct Node_1409b95f0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1409b95f0* a_node, Node_1409b95f0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1409b95f0
{
    Node_1409b95f0* node;
};

uint32_t FUN_1409b95f0(NodeRef_1409b95f0* a_this, Node_1409b95f0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1409b95f0

// @f4 0x1409b9660
namespace f4m_1409b9660 {
struct ConditionOperand
{
    uint16_t value;
    uint8_t kind;
    uint8_t flags;
};

struct ConditionContext
{
    const ConditionOperand* operand;
};

typedef bool (*CompareOperands)(const ConditionOperand*, const ConditionOperand*);
extern const CompareOperands* const* DAT_145a5cf50;

uint32_t FUN_1409b9660(const ConditionContext* context, const ConditionOperand* condition)
{
    if (condition->flags & 0x80)
    {
        const ConditionOperand* operand = context->operand;
        const bool result = DAT_145a5cf50[condition->kind][operand->kind](condition, operand);
        const bool expected = (condition->flags & 1) != 0;
        if (result != expected)
            return 0;
    }
    return 1;
}
}   // namespace f4m_1409b9660

// @f4 0x1409b9720
namespace f4m_1409b9720 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142d10128[];
extern uint32_t DAT_145c08e70;
void FUN_140d89690(uint64_t, uint64_t);

uint64_t * FUN_1409b9720(uint64_t *argument1,uint64_t argument2)

{
  *argument1 = (uint64_t)DAT_142c4cc38;
  *(uint32_t *)(argument1 + 1) = 0;
  _InterlockedIncrement((long *)(&DAT_145c08e70));
  argument1[2] = 0;
  *argument1 = (uint64_t)DAT_142d10128;
  FUN_140d89690((uint64_t)(argument2),(uint64_t)(argument1 + 3));
  *(uint32_t *)(argument1 + 6) = 0xff7fffff;
  *(uint32_t *)((int64_t)argument1 + 0x34) = 0xff7fffff;
  argument1[4] = 0;
  *(uint32_t *)(argument1 + 7) = 0xff7fffff;
  *(uint32_t *)((int64_t)argument1 + 0x3c) = 0xff7fffff;
  argument1[5] = 0;
  *(uint32_t *)(argument1 + 8) = 0;
  return argument1;
}
}   // namespace f4m_1409b9720

// @f4 0x1409b9d50
namespace f4m_1409b9d50 {
struct RefCounted
{
    void** vtable; // +0x0
    long refCount; // +0x8
};

typedef void (*release_t)(RefCounted*);

extern "C" __declspec(noalias) void* FUN_140023740(void*, void*);

struct SmartPtr
{
    void* ptr; // +0x0
    void* extra; // +0x8
};

void FUN_1409b9d50(void* __restrict ctrl, void* formal)
{
    uint64_t spactorValue;
    {
        uint32_t handle;
        SmartPtr spactor;
        handle = *(uint32_t*)((uint8_t*)ctrl + 0x18);
        spactor.ptr = 0;
        FUN_140023740(&handle, &spactor);
        spactorValue = (uint64_t)spactor.ptr;
    }
    if (spactorValue != 0)
    {
        if (-3.402823466e+38f >= *(float*)((uint8_t*)ctrl + 0x34))
        {
            *(uint32_t*)((uint8_t*)ctrl + 0x3c) = 0xbf800000;
        }
        RefCounted* ref = (RefCounted*)((uint8_t*)spactorValue + 0x20);
        long oldCount = _InterlockedExchangeAdd(&ref->refCount, -1);
        if (((oldCount - 1) & 0x3ff) == 0)
        {
            void** vt = (void**)ref->vtable;
            return ((release_t)vt[1])(ref);
        }
    }
}
}   // namespace f4m_1409b9d50

// @f4 0x1409b9eb0
namespace f4m_1409b9eb0 {
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMin;
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMax;
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMin;
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMax;
extern SettingT<GameSettingCollection> fCombatPathingTunnelRestrictedSearchCost;
extern SettingT<GameSettingCollection> fCombatPathingTunnelExitSearchCost;
extern SettingT<GameSettingCollection> fCombatPathingTunnelSearchCurvedPathDistanceMin;

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

class BSPathingRequest {
public:
    enum {
        kNoGoalLocation = 2
    };

    // Squared distance from the start to the goal, or the largest float when there is no goal location.
    float GetDistanceSquared() const
    {
        if ((ucGoalFlags & static_cast<unsigned int>(kNoGoalLocation)) > 0) {
            return FLT_MAX;
        }
        float fDeltaX = StartLocation.x - GoalLocation.x;
        float fDeltaY = StartLocation.y - GoalLocation.y;
        float fDeltaZ = StartLocation.z - GoalLocation.z;
        return fDeltaY * fDeltaY + fDeltaX * fDeltaX + fDeltaZ * fDeltaZ;
    }

    uint64_t unk00[2];
    NiPoint3 StartLocation;
    uint32_t unk1C;
    uint64_t unk20[7];
    NiPoint3 GoalLocation;
    uint32_t unk64;
    uint64_t unk68[3];
    uint16_t usFlags;
    uint8_t ucGoalFlags;
    uint8_t unk83;
    uint32_t unk84;
    uint64_t unk88[23];
};

template <class T>
class CombatFlagsT {
public:
    T Flags;
};

class CombatPathingRequest : public BSPathingRequest {
public:
    enum {
        kCurvedPath = 0x10000,
        kSearchTypeShift = 30,
        kSearchTypeMask = 3
    };


    uint32_t hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    void* spSearchArea;
    void* spUpdatingPath;
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

// src: PC_PDB_2019 0x1409b9eb0
float CombatTunnelPathController::CalculateTunnelCost(const CombatPathingRequest& arRequest)
{
    float fDistanceSquared = arRequest.GetDistanceSquared();

    int iFlags = arRequest.Flags.Flags;
    float fCost = FLT_MAX;
    if (!(static_cast<uint8_t>(static_cast<unsigned int>(iFlags) >> 16) & 1) || fDistanceSquared >= fCombatPathingTunnelSearchCurvedPathDistanceMin.uValue.f * fCombatPathingTunnelSearchCurvedPathDistanceMin.uValue.f) {
        int iSearchType = (iFlags >> CombatPathingRequest::kSearchTypeShift) & CombatPathingRequest::kSearchTypeMask;
        if (iSearchType == 1) {
            fCost = MapRangeClamped(fDistanceSquared,
                                    fCombatPathingTunnelSearchCostDistanceMin.uValue.f *
                                        fCombatPathingTunnelSearchCostDistanceMin.uValue.f,
                                    fCombatPathingTunnelSearchCostDistanceMax.uValue.f *
                                        fCombatPathingTunnelSearchCostDistanceMax.uValue.f,
                                    fCombatPathingTunnelSearchCostMax.uValue.f,
                                    fCombatPathingTunnelSearchCostMin.uValue.f);
        } else if (iSearchType == 2) {
            fCost = fCombatPathingTunnelRestrictedSearchCost.uValue.f;
        } else {
            fCost = fCombatPathingTunnelExitSearchCost.uValue.f;
        }
    }
    return fCost;
}
}   // namespace f4m_1409b9eb0

// @f4 0x1409b9f90
namespace f4m_1409b9f90 {
class BGSLoadGameBuffer;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingCell;
class BSPathingDoor;
class CombatPath;
class Actor;
class TESFile;

// src: modding community
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef()
    {
        const long referenceAndHandle = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((referenceAndHandle & 0x3FF) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

// src: modding community
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI
class Actor : public TESObjectREFR
{
};

// src: modding community
template <class T>
class NiPointer
{
public:
    // src: reasoned tag for adopting a reference acquired by the handle lookup
    enum AdoptReference { kAdoptReference };

    NiPointer(T* object, AdoptReference) : ptr(object) {}
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRef();
    }

    operator T*() const { return ptr; }

private:
    T* ptr;
};

// src: modding community
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
    uint32_t handle;
};

// src: modding community
template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

class BGSSaveGameBuffer;
extern "C" bool FUN_140023740(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& handle, Actor*& actor);
extern "C" void FUN_140d09aa0(BGSSaveGameBuffer* buffer, const TESForm* form, unsigned int flags);

// src: PC_PDB_2019 0x140e8f060
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* buffer) const;

private:
    // src: reasoned names for the timing state
    float startTime;
    float duration;
};

// src: PC_PDB_2019 0x1408ab100
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* buffer) const;

private:
    T flags;
};

// src: modding community
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
    T* ptr;
};

// src: RTTI
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();

    bool Write(const BSTSmartPointer<BSPathingSolution>& solution)
    {
        return DoWritePathingSolution(solution);
    }

protected:
    // src: reasoned names for the stream's serialization operations
    virtual bool DoWriteBytes(const void*, unsigned int);
    virtual bool DoWriteBool(bool);
    virtual bool DoWriteByte(uint8_t);
    virtual bool DoWriteShort(uint16_t);
    virtual bool DoWriteInt(uint32_t);
    virtual bool DoWriteFloat(float);
    virtual bool DoWriteString(const char*);
    virtual bool DoWriteNumericID(uint32_t);
    virtual bool DoWriteForm(const TESForm*);
    virtual bool DoWriteCell(const BSTSmartPointer<BSPathingCell>&);
    virtual bool DoWriteDoor(const BSTSmartPointer<BSPathingDoor>&);
    virtual bool DoWritePathingRequest(const BSTSmartPointer<BSPathingRequest>&);
    virtual bool DoWritePathingSolution(const BSTSmartPointer<BSPathingSolution>&);
};

// src: PC_PDB_2019 0x140f3fe10
class PathingStreamSaveGame : public BSPathingStreamWrite
{
private:
    // src: reasoned name for the destination passed to the constructor
    BGSSaveGameBuffer* saveGameBuffer;
};

extern "C" void FUN_140f3fe10(PathingStreamSaveGame* stream, BGSSaveGameBuffer* buffer);
extern "C" void FUN_140f3fe30(PathingStreamSaveGame* stream);

// src: PC_PDB_2019 0x14108bbf0
class CombatObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static void Save(SaveBuffer* buffer, Object* object);
};

// src: RTTI
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: RTTI
class CombatTargetSelector : public CombatObject
{
};

// src: PC_PDB_2019 0x1411de7e0
class CombatPathController
{
public:
    virtual ~CombatPathController();
    virtual void Init(CombatPath* path);
    virtual void Start(CombatPath* path);
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* buffer);

private:
    // src: reasoned names for the controller's reference count and controlled path
    uint32_t refCount;
    CombatPath* path;
};

// src: PC_PDB_2019 0x1409b9f90
class CombatTunnelPathController : public CombatPathController
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSTSmartPointer<BSPathingSolution> spPath;
    NiPointer<CombatTargetSelector> spTargetSelector;
    AITimer TunnelTimer;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1409b9f90
void CombatTunnelPathController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatPathController::SaveGame(apSaveGameBuffer);

    {
        // src: reasoned names for the mutable handle copy and resolved actor
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle = hActor;
        Actor* actor = 0;
        FUN_140023740(handle, actor);
        const NiPointer<Actor> resolvedActor(actor, NiPointer<Actor>::kAdoptReference);
        FUN_140d09aa0(apSaveGameBuffer, resolvedActor, 0);
    }

    TunnelTimer.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    Flags.SaveGame(apSaveGameBuffer);

    // src: reasoned name for the owned pathing stream
    std::aligned_storage<sizeof(PathingStreamSaveGame), __alignof(PathingStreamSaveGame)>::type streamStorage;
    PathingStreamSaveGame& stream = reinterpret_cast<PathingStreamSaveGame&>(streamStorage);
    FUN_140f3fe10(&stream, apSaveGameBuffer);
    stream.Write(spPath);
    CombatObject::Save(apSaveGameBuffer, spTargetSelector);
    FUN_140f3fe30(&stream);
}
}   // namespace f4m_1409b9f90
