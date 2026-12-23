// src/f4staging/f4blk_142530000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x142534170
namespace f4m_142534170 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_142534350(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_142534170(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_142534350(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142534170

// @f4 0x142534280
namespace f4m_142534280 {
// BSTHashMapBase<BSTHashMapTraits<BSPathingRequest const *, BSTArray<unsigned int, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BSPathingRequest const *, BSTArray<unsigned int, BSTArrayHeapAllocator> *> > >::Remove  // src: PDB 1.10.155

struct PathingRequest
{
    void* pUnused;
};

struct PathingScatterTableKernel
{
    char m_pad0[0x20];
    void* pTable;
};

struct AlwaysMatchFunctor
{
};

struct PathingRequestHashMap
{
    char m_pad0[8];
    PathingScatterTableKernel ScatterTable;
};

void FUN_141b10830(unsigned int* apCRC, unsigned __int64 aData, unsigned int aSeed);
bool FUN_142532fe0(PathingScatterTableKernel* apKernel, void* apEntries, unsigned int aCRC,
                   const PathingRequest** apKey, const AlwaysMatchFunctor& aFunctor);

void FUN_142534280(PathingRequestHashMap* apThis, const PathingRequest** apKey)
{
    AlwaysMatchFunctor functor;
    unsigned int aiCRC;
    PathingScatterTableKernel* kernel = &apThis->ScatterTable;

    FUN_141b10830(&aiCRC, (unsigned __int64)*apKey, 0);
    FUN_142532fe0(kernel, kernel->pTable, aiCRC, apKey, functor);
}
}   // namespace f4m_142534280

// @f4 0x1425342d0
namespace f4m_1425342d0 {
uintptr_t FUN_142532fe0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1425342d0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_142532fe0(self, a, b, c, scratch);
}
}   // namespace f4m_1425342d0

// @f4 0x1425342f0
namespace f4m_1425342f0 {
struct HashMap_1425342f0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_142532fe0(HashMap_1425342f0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1425342f0(HashMap_1425342f0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_142532fe0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1425342f0

// @f4 0x142534350
namespace f4m_142534350 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_142533d20(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_142534350(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_142533d20(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_142534350

// @f4 0x1425344a0
namespace f4m_1425344a0 {
struct HashMap_1425344a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_142533300(HashMap_1425344a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_142534170(HashMap_1425344a0* map);

void FUN_1425344a0(HashMap_1425344a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142533300(map, map->entries, keyHash, key, value, &result))
        FUN_142534170(map);
}
}   // namespace f4m_1425344a0

// @f4 0x1425345b0
namespace f4m_1425345b0 {
class DispatchInterface1425345b0_18 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1425345b0_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1425345b0_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1425345b0_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1425345b0_50 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1425345b0_5e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1425345b0_76 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t FUN_1425345b0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1);
    reinterpret_cast<DispatchInterface1425345b0_18*>(arg2)->Invoke(value2);
    const float value5 = *reinterpret_cast<const float*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface1425345b0_26*>(arg2)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x4);
    reinterpret_cast<DispatchInterface1425345b0_34*>(arg2)->Invoke(value8);
    const float value11 = *reinterpret_cast<const float*>(arg1 + 0x8);
    reinterpret_cast<DispatchInterface1425345b0_42*>(arg2)->Invoke(value11);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0xc);
    reinterpret_cast<DispatchInterface1425345b0_50*>(arg2)->Invoke(value14);
    const float value17 = *reinterpret_cast<const float*>(arg1 + 0x14);
    reinterpret_cast<DispatchInterface1425345b0_5e*>(arg2)->Invoke(value17);
    const float value20 = *reinterpret_cast<const float*>(arg1 + 0x18);
    return reinterpret_cast<DispatchInterface1425345b0_76*>(arg2)->Invoke(value20);
}
}   // namespace f4m_1425345b0

// @f4 0x142534630
namespace f4m_142534630 {
class BSPathingStreamRead
{
public:
    virtual void unk00();
    virtual void Read(void* value);
    virtual void unk10();
    virtual void unk18();
    virtual void ReadType(uint32_t* value);
};

struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE : uint32_t
    {
        FACE_TARGET_TYPE_NONE = 0
    };

    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;

    void Read(BSPathingStreamRead& arStream);
};

// src: PC_PDB_2019 0x142534630
void BSPathingFaceTarget::Read(BSPathingStreamRead& arStream)
{
    uint32_t type;
    arStream.ReadType(&type);
    eType = static_cast<FACE_TARGET_TYPE>(type);
    NiPoint3* pPoint = &Point;
    arStream.Read(&fAngle);
    arStream.Read(&pPoint->x);
    arStream.Read(&pPoint->y);
    arStream.Read(&pPoint->z);
    arStream.Read(&fAngleToleranceCCW);
    arStream.Read(&fAngleToleranceCW);
}
}   // namespace f4m_142534630

// @f4 0x1425346c0
namespace f4m_1425346c0 {
struct Object_1425346c0
{
    bool FUN_1425346c0() const;

    uint32_t value; // 0x00
};

// Compares the field with zero.
bool Object_1425346c0::FUN_1425346c0() const
{
    return value != 0;
}
}   // namespace f4m_1425346c0

// @f4 0x1425346d0
namespace f4m_1425346d0 {
struct Source_1425346d0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(void* out) = 0;
    virtual void unk20(void* out, void* tag) = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual float unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0(void* out1, void* out2) = 0;
    virtual bool unkd8() = 0;
};

struct FloatData_1425346d0 {
    uint64_t unk00;   
    float value;     
};

struct OpaqueData_1425346d0 {
    uint64_t unk00;   
    uint64_t unk08;   
};

void FUN_142534790(void* result, void* out1, void* out2, void* out3, void* out4, void* tag, bool valid);

void FUN_1425346d0(void* result, Source_1425346d0* source, void* tag)
{
    FloatData_1425346d0 first;
    OpaqueData_1425346d0 second;
    OpaqueData_1425346d0 third;
    OpaqueData_1425346d0 fourth;

    source->unk20(&second, tag);
    source->unk18(&first);
    first.value += source->unk80();
    source->unkd0(&fourth, &third);
    bool valid = source->unkd8();

    FUN_142534790(result, &fourth, &third, &first, &second, tag, valid);
}
}   // namespace f4m_1425346d0

// @f4 0x142534ac0
namespace f4m_142534ac0 {
extern "C" void* DAT_143032ba8;
extern "C" void FUN_1425540c0(void* self);

struct RefObj_142534ac0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_142534ac0 {
    void* vtable;
    uint64_t unk08;
    RefObj_142534ac0* refObj;
};

extern "C" void FUN_142534ac0(Cls_142534ac0* self)
{
    self->vtable = &DAT_143032ba8;
    RefObj_142534ac0* p = self->refObj;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    FUN_1425540c0(self);
}
}   // namespace f4m_142534ac0

// @f4 0x142534b00
namespace f4m_142534b00 {
struct Cls_142534b00 {
    uint8_t unk00[0x10];
    void* unk10;
};

extern "C" void FUN_142534b00(Cls_142534b00* self, void* arg)
{
    void** vtbl = *reinterpret_cast<void***>(arg);
    bool flag = self->unk10 != nullptr;
    reinterpret_cast<void(*)(void*, uint8_t)>(vtbl[0x50 / 8])(arg, static_cast<uint8_t>(flag));
    if (flag) {
        void* p = self->unk10;
        if (p != nullptr) {
            void** pvtbl = *reinterpret_cast<void***>(p);
            int r = reinterpret_cast<int(*)(void*)>(pvtbl[1])(p);
            void** avtbl = *reinterpret_cast<void***>(arg);
            reinterpret_cast<void(*)(void*, int)>(avtbl[0x20 / 8])(arg, r);
            void* q = self->unk10;
            void** qvtbl = *reinterpret_cast<void***>(q);
            reinterpret_cast<void(*)(void*, void*)>(qvtbl[0x18 / 8])(q, arg);
        } else {
            void** avtbl = *reinterpret_cast<void***>(arg);
            reinterpret_cast<void(*)(void*, int)>(avtbl[0x20 / 8])(arg, 0);
        }
    }
}
}   // namespace f4m_142534b00

// @f4 0x142534b90
namespace f4m_142534b90 {
// The second argument's type is a stand-in whose virtual method at vtable slot 10
// (offset 0x50) reports a flag through its out parameter.
struct DoorMessage {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void queryFlag(bool* out) {}
};

struct DoorState {
    void* unk00;
    void* unk08;
    int unk10;
};

void FUN_14250f7f0(DoorMessage* msg, int* state);

void FUN_142534b90(DoorState* state, DoorMessage* msg) {
    bool flag;
    msg->queryFlag(&flag);
    if (flag) {
        FUN_14250f7f0(msg, &state->unk10);
    }
}
}   // namespace f4m_142534b90

// @f4 0x142534be0
namespace f4m_142534be0 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x28
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_142534be0(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_142534be0(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_142534be0

// @f4 0x142534c00
namespace f4m_142534c00 {
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct MovementMessageDoor : RC { virtual ~MovementMessageDoor(); W<void*> m10; MovementMessageDoor(); };
// src: RTTI
MovementMessageDoor::MovementMessageDoor() : m10(0) {}
}   // namespace f4m_142534c00

// @f4 0x142534c20
namespace f4m_142534c20 {
struct RefObj8 { void* vt; volatile long refCount; };
struct DoorPtr { RefObj8* p; DoorPtr(const DoorPtr& o) : p(o.p) { if (o.p) _InterlockedIncrement(&o.p->refCount); } };
class MovementMessage { public: MovementMessage() : refCount(0) {} virtual ~MovementMessage(); uint32_t refCount; };
class MovementMessageDoor : public MovementMessage { public: MovementMessageDoor(const DoorPtr& d); virtual ~MovementMessageDoor(); DoorPtr door; };
MovementMessageDoor::MovementMessageDoor(const DoorPtr& d) : door(d) {}
}   // namespace f4m_142534c20

// @f4 0x142534c50
namespace f4m_142534c50 {
// FUN_142534c50: MovementMessageApproachingDoor constructor: clears the message fields and
// installs the vtable.

class MovementMessageApproachingDoor
{
public:
    virtual ~MovementMessageApproachingDoor() {}

    MovementMessageApproachingDoor* FUN_142534c50();

    unsigned int type;
    void* door;
};

MovementMessageApproachingDoor* MovementMessageApproachingDoor::FUN_142534c50()
{
    type = 0;
    door = 0;
    this->MovementMessageApproachingDoor::~MovementMessageApproachingDoor();
    return this;
}
}   // namespace f4m_142534c50

// @f4 0x142534c70
namespace f4m_142534c70 {
extern uint8_t DAT_143032ba8[];
extern uint8_t DAT_143032be8[];

uint64_t * FUN_142534c70(uint64_t *argument1,int64_t *argument2)

{
  int *value1;
  
  *(uint32_t *)(argument1 + 1) = 0;
  *argument1 = (uint64_t)DAT_143032ba8;
  argument1[2] = *argument2;
  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    _InterlockedIncrement((long *)(value1));
  }
  *argument1 = (uint64_t)DAT_143032be8;
  return argument1;
}
}   // namespace f4m_142534c70

// @f4 0x142534cb0
namespace f4m_142534cb0 {
extern "C" void* DAT_143032ba8;
extern "C" void FUN_1425540c0(void* self);

struct RefObj_142534ac0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_142534ac0 {
    void* vtable;
    uint64_t unk08;
    RefObj_142534ac0* refObj;
};

extern "C" void FUN_142534cb0(Cls_142534ac0* self)
{
    self->vtable = &DAT_143032ba8;
    RefObj_142534ac0* p = self->refObj;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    FUN_1425540c0(self);
}
}   // namespace f4m_142534cb0

// @f4 0x142534cf0
namespace f4m_142534cf0 {
extern int DAT_146594a68;
void FUN_141b10470(void*, const char*, int, int);

int FUN_142534cf0()
{
    if (DAT_146594a68 == 0)
    {
        FUN_141b10470(&DAT_146594a68, "MovementMessageApproachingDoor", 0, 0);
    }
    return DAT_146594a68;
}
}   // namespace f4m_142534cf0

// @f4 0x142534d30
namespace f4m_142534d30 {
extern int DAT_146594a68;
void FUN_141b10470(void*, const char*, int, int);

int FUN_142534d30()
{
    if (DAT_146594a68 == 0)
    {
        FUN_141b10470(&DAT_146594a68, "MovementMessageApproachingDoor", 0, 0);
    }
    return DAT_146594a68;
}
}   // namespace f4m_142534d30

// @f4 0x142534da0
namespace f4m_142534da0 {
extern uint8_t DAT_143032ba8[];
extern uint8_t DAT_143032c28[];
extern uint8_t DAT_143032c68[];

uint64_t * FUN_142534da0(uint64_t *argument1,int64_t *argument2)

{
  int *value1;
  
  *(uint32_t *)(argument1 + 1) = 0;
  *argument1 = (uint64_t)DAT_143032ba8;
  argument1[2] = *argument2;
  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    _InterlockedIncrement((long *)(value1));
  }
  *argument1 = (uint64_t)DAT_143032c28;
  argument1[3] = (uint64_t)DAT_143032c68;
  return argument1;
}
}   // namespace f4m_142534da0

// @f4 0x142534df0
namespace f4m_142534df0 {
extern "C" void* DAT_143032c28;
extern "C" void* DAT_143032c68;
extern "C" void* DAT_143032ba8;
extern "C" void FUN_142503aa0(void* self);
extern "C" void FUN_1425540c0(void* self);

struct RefObj_142534df0 {
    void* vtable;
    volatile long refCount;
};

struct Cls_142534df0 {
    void* vtable;
    uint64_t unk08;
    RefObj_142534df0* refObj;
    void* vtable18;
};

extern "C" void FUN_142534df0(Cls_142534df0* self)
{
    self->vtable = &DAT_143032c28;
    self->vtable18 = &DAT_143032c68;
    FUN_142503aa0(reinterpret_cast<uint8_t*>(self) + 0x18);
    RefObj_142534df0* ref = self->refObj;
    self->vtable = &DAT_143032ba8;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(__fastcall*)(RefObj_142534df0*, int)>(vt[0])(ref, 1);
        }
    }
    FUN_1425540c0(self);
}
}   // namespace f4m_142534df0

// @f4 0x142534e50
namespace f4m_142534e50 {
extern int DAT_146594a6c;
void FUN_141b10470(void*, const char*, int, int);

int FUN_142534e50()
{
    if (DAT_146594a6c == 0)
    {
        FUN_141b10470(&DAT_146594a6c, "MovementMessageActivateDoor", 0, 0);
    }
    return DAT_146594a6c;
}
}   // namespace f4m_142534e50

// @f4 0x142534e90
namespace f4m_142534e90 {
extern int DAT_146594a6c;
void FUN_141b10470(void*, const char*, int, int);

int FUN_142534e90()
{
    if (DAT_146594a6c == 0)
    {
        FUN_141b10470(&DAT_146594a6c, "MovementMessageActivateDoor", 0, 0);
    }
    return DAT_146594a6c;
}
}   // namespace f4m_142534e90

// @f4 0x142534ed0
namespace f4m_142534ed0 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_142534ed0(Obj* self) { return self ? (Obj*)((char*)self + 0x18) : 0; }
}   // namespace f4m_142534ed0

// @f4 0x142534ef0
namespace f4m_142534ef0 {
// src: PC_PDB_2019 0x142534ef0

// The parameters the path follower hands to the door action each update: where
// it is, the path it walks and how far along that path it has come.
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;
extern const float DAT_142c48d60;

class NiPoint3A
{
public:
	float x;
	float y;
	float z;
	float pad;
};

class BSPathingSolution
{
public:
	bool FindPointOnPath(float afParameter, float afDistance, bool abFromStart,
	                     float& arfParameter, NiPoint3A& arPoint, float afTime) const;
};

class BSPathingRequest;

template <class T>
class BSTSmartPointer
{
public:
	operator T*() const
	{
		return m_pObject;
	}

	T* operator->() const
	{
		return m_pObject;
	}

	T* m_pObject;   // +0x0
};

struct PathFollowerStateUpdateData
{
	NiPoint3A CurrentLocation;                              // +0x00
	NiPoint3A CurrentEuler;                                 // +0x10
	BSTSmartPointer<BSPathingRequest> spRequest;            // +0x20
	BSTSmartPointer<BSPathingSolution> spPath;              // +0x28
	const void* rMovementState;                             // +0x30
	void* pRegisterInterface;                               // +0x38
	const NiPoint3A* rCurrentPointOnPath;                   // +0x40
	const float fCurrentParameter;                          // +0x48
	const float fDistanceToGoal;                            // +0x4c
	const float fTimeDelta;                                 // +0x50
};

// The moving thing the door watches: the speed it reports decides whether the
// action is worth running this frame.
class IMovementSpeedSource
{
public:
	virtual void Unk_00();
	virtual void Unk_08();
	virtual void Unk_10();
	virtual void Unk_18();
	virtual void Unk_20();
	virtual void Unk_28();
	virtual void Unk_30();
	virtual void Unk_38();
	virtual void Unk_40();
	virtual void Unk_48();
	virtual void Unk_50();
	virtual void Unk_58();
	virtual void Unk_60();
	virtual void Unk_68();
	virtual float GetSpeed();
};

// The door the message was sent for: the message part first, the path follower
// action it answers through 0x18 bytes in.
class MovementMessageDoor
{
public:
	virtual void Unk_00();

	void* m_pUnk08;                         // +0x08
	IMovementSpeedSource* m_pMover;         // +0x10
};

class IPathFollowerAction
{
public:
	virtual bool Init(const PathFollowerStateUpdateData& arUpdateData, float afNodeParameter,
	                  float& arfOutPrepareParameter);
	virtual bool Prepare(const PathFollowerStateUpdateData& arUpdateData, float afNodeParameter,
	                     float& arfOutPrepareParameter);
};

class MovementMessageActivateDoor : public MovementMessageDoor, public IPathFollowerAction
{
public:
	virtual bool Init(const PathFollowerStateUpdateData& arUpdateData, float afNodeParameter,
	                  float& arfOutPrepareParameter);
};

bool MovementMessageActivateDoor::Init(const PathFollowerStateUpdateData& arUpdateData,
                                       float afNodeParameter, float& arfOutPrepareParameter)
{
	float fSpeed = 0.0f;
	if (m_pMover)
		fSpeed = m_pMover->GetSpeed();

	bool bMoving = fSpeed > 0.0f;
	if (bMoving)
	{
		NiPoint3A kPoint;
		kPoint.x = DAT_145c08da0;
		kPoint.y = DAT_145c08da4;
		kPoint.z = DAT_145c08da8;
		arUpdateData.spPath->FindPointOnPath(afNodeParameter, fSpeed, false,
		                                     arfOutPrepareParameter, kPoint, DAT_142c48d60);
		if (arUpdateData.fCurrentParameter > arfOutPrepareParameter)
			arfOutPrepareParameter = arUpdateData.fCurrentParameter;
	}
	return bMoving;
}
}   // namespace f4m_142534ef0

// @f4 0x142534fd0
namespace f4m_142534fd0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint8_t DAT_1465946a0;

extern "C" void FUN_141b0f450(uint64_t* heap, int* state);
extern "C" void* FUN_141b0efd0(uint64_t* heap, uint64_t size, uint32_t alignment, bool aligned);
extern "C" float FUN_1424cbc30(void* target, float value);

struct Task_142534fd0 {
    virtual void Release(int flags) = 0;
    long refCount;                          
};

struct SourceObject_142534fd0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual float unk70() = 0;
};

struct Slot_142534fd0 {
    SourceObject_142534fd0* source;         
};

struct FoundObject_142534fd0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(Task_142534fd0** task) = 0;
};

struct Finder_142534fd0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual FoundObject_142534fd0* unk18(void* filter) = 0;
};

struct FloatSource_142534fd0 {
    virtual void unk00() = 0;
    virtual float unk08() = 0;
};

struct Provider_142534fd0 {
    uint8_t unk00[0x100];                   
    FloatSource_142534fd0* source;          
};

struct Context_142534fd0 {
    uint8_t unk00[0x20];                    
    Provider_142534fd0* provider;           
    uint8_t unk28[0x08];                    
    void* callbackTarget;                   
    Finder_142534fd0* finder;               
};

extern "C" Task_142534fd0* FUN_142534c70(void* memory, Slot_142534fd0* owner);

bool FUN_142534fd0(Slot_142534fd0* slot, Context_142534fd0* context, float* out)
{
    Slot_142534fd0* owner = slot - 1;
    SourceObject_142534fd0* source = owner->source;
    if (source)
    {
        if (source->unk70() > 0.0f)
        {
            Finder_142534fd0* finder = context->finder;
            if (finder)
            {
                FoundObject_142534fd0* found = finder->unk18(&DAT_1465946a0);
                if (found)
                {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, false);
                    Task_142534fd0* task;
                    if (memory)
                    {
                        task = FUN_142534c70(memory, owner);
                        if (task)
                            _InterlockedIncrement(&task->refCount);
                    }
                    else
                        task = 0;
                    Task_142534fd0* local = task;
                    if (local)
                        _InterlockedIncrement(&local->refCount);
                    found->unk10(&local);
                    if (local)
                    {
                        Task_142534fd0* dying = local;
                        if (_InterlockedDecrement(&dying->refCount) == 0)
                            dying->Release(1);
                    }
                    if (task && _InterlockedDecrement(&task->refCount) == 0)
                        task->Release(1);
                }
            }
        }
        else
        {
            *out = 0.0f;
            return true;
        }
        float value = context->provider->source->unk08();
        *out = FUN_1424cbc30(context->callbackTarget, value);
        return true;
    }
    *out = 0.0f;
    return true;
}
}   // namespace f4m_142534fd0
