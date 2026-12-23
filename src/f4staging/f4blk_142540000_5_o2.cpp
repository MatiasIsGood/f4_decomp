// src/f4staging/f4blk_142540000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1425453b0
namespace f4m_1425453b0 {
struct Record_1425453b0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
};
bool FUN_1425453b0(const Record_1425453b0* record, unsigned int expected)
{
    return record->unk2c == expected;
}
}   // namespace f4m_1425453b0

// @f4 0x1425453c0
namespace f4m_1425453c0 {
struct MovementPoint {
    float x, y, z;
    MovementPoint(const MovementPoint &other) : x(other.x), y(other.y), z(other.z) {}
};

struct ObstacleKey {
    int index;
    unsigned detail;
    ObstacleKey(const ObstacleKey &other) : index(other.index), detail(other.detail) {}
};

struct MovementRecord {
    MovementPoint position;
    MovementPoint avoidanceDirection;
    MovementPoint direction;
    ObstacleKey obstacle;
    unsigned actorHandle;
    float parameter;
    float elapsed;
    float threshold;
    unsigned char flags;
};

struct MovementRecordStorage {
    void *allocator;
    MovementRecord *data;
};

// src: reasoned from the movement avoidance update and array insertion
void ConstructAllocatedMovementAvoidanceRecords(MovementRecordStorage *storage, unsigned first, unsigned count,
                                       const MovementRecord &value) {
    MovementRecord *next = storage->data + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) MovementRecord(value);
}
}   // namespace f4m_1425453c0

// @f4 0x1425456b0
namespace f4m_1425456b0 {
struct MovementPoint {
    float x, y, z;
    MovementPoint(const MovementPoint &other) : x(other.x), y(other.y), z(other.z) {}
};

struct ObstacleKey {
    int index;
    unsigned detail;
    ObstacleKey(const ObstacleKey &other) : index(other.index), detail(other.detail) {}
};

struct MovementRecord {
    MovementPoint position;
    MovementPoint avoidanceDirection;
    MovementPoint direction;
    ObstacleKey obstacle;
    unsigned actorHandle;
    float parameter;
    float elapsed;
    float threshold;
    unsigned char flags;
};

// src: reasoned from the movement avoidance update and array insertion
void ConstructMovementAvoidanceRecords(MovementRecord **storage, unsigned first, unsigned count,
                                       const MovementRecord &value) {
    MovementRecord *next = *storage + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) MovementRecord(value);
}
}   // namespace f4m_1425456b0

// @f4 0x142545c10
namespace f4m_142545c10 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t);

uint32_t FUN_142545c10(int64_t argument1,uint32_t *argument2,uint32_t argument3,uintptr_t argument4)

{
  uint32_t value1;
  char value2;
  uint32_t value3;
  
  value1 = *(uint32_t *)(argument1 + 0x18);
  value3 = 0xffffffff;
  while ((argument3 < value1 && (value3 == 0xffffffff))) {
    value2 = (char)(reinterpret_cast<StoredCallback1>(argument4)((uint64_t)((uint64_t)argument3 * 0x40 + *(int64_t *)(argument1 + 8)), (uint64_t)(*argument2)));
    if (value2 != '\0') {
      value3 = argument3;
    }
    argument3 = argument3 + 1;
  }
  return value3;
}
}   // namespace f4m_142545c10

// @f4 0x142545c90
namespace f4m_142545c90 {
class DispatchInterface142545c90_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_142546d00(uint64_t, uint32_t);
uint64_t FUN_142546aa0(uint64_t, uint64_t);

uint8_t FUN_142545c90(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface142545c90_1d*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value321 = outputValue1;
    FUN_142546d00(arg2, value321);
    const uint32_t value461 = outputValue1;
    uint32_t loopValue1 = 0;
    if (!(value461 <= 0)) {
        for (;;) {
            const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg2);
            FUN_142546aa0(((static_cast<uint64_t>(loopValue1) << 6) + value611), arg1);
            loopValue1 = (loopValue1 + 1);
            const uint32_t value711 = outputValue1;
            if (!(loopValue1 < value711)) {
                break;
            }
        }
    }
    return 1;
}
}   // namespace f4m_142545c90

// @f4 0x142545cf0
namespace f4m_142545cf0 {
// src: reasoned name

void FUN_14253a260(void*, void*);

bool FUN_142545cf0(char* rcx, char* rdx)
{
    FUN_14253a260(rdx, rcx);
    return 1;
}
}   // namespace f4m_142545cf0

// @f4 0x142545d10
namespace f4m_142545d10 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142545d10 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_142545d10(Source142545d10* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142545d10

// @f4 0x142545d30
namespace f4m_142545d30 {
struct Elem_142545d30
{
    char data[0x40];
};

struct Array_142545d30
{
    Elem_142545d30* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
};

class Stream_142545d30
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Reserve(uint32_t count);
};

void FUN_142546e40(Elem_142545d30* element, Stream_142545d30* stream);

bool FUN_142545d30(Stream_142545d30* stream, Array_142545d30* array)
{
    uint32_t count = array->size;
    stream->Reserve(count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_142546e40(&array->data[i], stream);
    return true;
}
}   // namespace f4m_142545d30

// @f4 0x142545d90
namespace f4m_142545d90 {
// src: reasoned name

void FUN_14253a220(void*, void*);

bool FUN_142545d90(char* rcx, char* rdx)
{
    FUN_14253a220(rdx, rcx);
    return 1;
}
}   // namespace f4m_142545d90

// @f4 0x142545db0
namespace f4m_142545db0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentActorAvoider;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementAgentActorAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementAgentActorAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_142545db0

// @f4 0x142545e00
namespace f4m_142545e00 {
struct FUN_142545e00_Registrar {
    void** vtable;
};

struct FUN_142545e00_Manager {
    uint8_t base[8];
    uint8_t factories[1];
};

FUN_142545e00_Manager* FUN_140282470();
void FUN_140282840(void* factories, const char* name, FUN_142545e00_Registrar** creator);

extern void* DAT_1430344b8[];

// Constructor: sets the vtable and registers this creator with the factory manager under the given name.
FUN_142545e00_Registrar* FUN_142545e00(FUN_142545e00_Registrar* self, const char* name)
{
    FUN_142545e00_Registrar* creator = self;
    self->vtable = DAT_1430344b8;
    FUN_140282840(FUN_140282470()->factories, name, &creator);
    return self;
}
}   // namespace f4m_142545e00

// @f4 0x142545e50
namespace f4m_142545e50 {
// Vtables stored into the object during construction.
extern void* DAT_1430344b8;
extern void* DAT_1430344f8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_142545e50(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430344b8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_1430344f8;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_142545e50

// @f4 0x142545ec0
namespace f4m_142545ec0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<AvoidActorInfo>: a BSTArray<AvoidActorInfo, BSScrapArrayAllocator>.
class AvoidActorInfoScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    AvoidActorInfoScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AvoidActorInfoScrapArray* AvoidActorInfoScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 64  /* sizeof(AvoidActorInfo) */);
    return this;
}
}   // namespace f4m_142545ec0

// @f4 0x142545f30
namespace f4m_142545f30 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<AvoidActorInfo, BSScrapArrayAllocator>
class AvoidActorInfoScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    AvoidActorInfoScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AvoidActorInfoScrapBSTArray* AvoidActorInfoScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 64  /* sizeof(AvoidActorInfo) */);
    return this;
}
}   // namespace f4m_142545f30

// @f4 0x142545fa0
namespace f4m_142545fa0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_142545fa0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_142545fa0
