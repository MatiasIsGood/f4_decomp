// src/f4staging/f4blk_140760000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140766080
namespace f4m_140766080 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140766080
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140760eb0(HashMap_140766080* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140765080(HashMap_140766080* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140766080(HashMap_140766080* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140760eb0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140765080(map);
    }
}
}   // namespace f4m_140766080

// @f4 0x140766110
namespace f4m_140766110 {
struct HashMap_140766110
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140761080(HashMap_140766110* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140765190(HashMap_140766110* map);

void FUN_140766110(HashMap_140766110* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140761080(map, map->entries, keyHash, key, value, &result))
        FUN_140765190(map);
}
}   // namespace f4m_140766110

// @f4 0x1407661a0
namespace f4m_1407661a0 {
struct HashMap_1407661a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1407611b0(HashMap_1407661a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1407652a0(HashMap_1407661a0* map);

void FUN_1407661a0(HashMap_1407661a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1407611b0(map, map->entries, keyHash, key, value, &result))
        FUN_1407652a0(map);
}
}   // namespace f4m_1407661a0

// @f4 0x1407663d0
namespace f4m_1407663d0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
    void (*unknown018)(uint64_t);
    int32_t unknown020;
};

void FUN_1407663d0(Object* object)
{
    object->unknown018(object->unknown010 + object->unknown020);
}
}   // namespace f4m_1407663d0

// @f4 0x1407663e0
namespace f4m_1407663e0 {
// Fires a signal slot that is bound to a member of NavMeshObstacleManager. This
// pack's RTTI owner string (src: RTTI) puts it at virtual function slot 2 of the
// member slot of the two argument signal carrying a world pointer and a body
// identifier, so this is the navigation system's listener being fired by a physics
// body report.
//
// The slot, as evidenced by these 23 bytes:
//   +0x10  a pointer that a signed count is added to: the bound object.
//   +0x18  the address actually called, taken straight out of memory. A call
//          through the object's own table would read the table first, so this is a
//          per slot callable - which is why the pack lists no callees.
//   +0x20  a signed 32 bit value, sign extended before the add: the adjustment
//          applied to the bound object, so the callable is entered with the
//          adjusted address rather than with this object.
//   +0x08  is never read here, so only that something sits between the table
//          pointer and the bound object is implied, not what it holds.
// The slot holds three separate fields rather than one pointer to member: that
// representation keeps the adjustment below the function address, and here the
// adjustment sits above it.
//
// The frame is 32 bytes of call home space and nothing else, and the callable is
// entered with a real call rather than the tail jump this body would otherwise
// allow. That is the by value handle: a class typed argument of register size keeps
// the call a call while the value itself never leaves its register. The owner string
// names that argument as a struct type, and the frame is where even that shows;
// nothing here reads it, so its layout is not evidenced beyond being a struct of
// register size passed by value.
//
// Nothing about the receiving class enters this function - the bound object is
// reached through the slot and never cast, and the payload is only forwarded - so
// the code a slot bound to a navigation obstacle manager emits is the code a slot
// bound to any other class emits. That is why this function and the identically
// typed physics interface slot are the same 23 bytes: one adapter shape, instantiated
// per receiving class, with nothing in it about what it is bound to. The world
// pointer is spelled a class and the body identifier a struct because that is how the
// owner string encodes them, which is a claim about the signature rather than about
// the code: the two spellings compile alike here.

class hknpWorld;

// The body identifier the signal carries: the same payload the physics interface's
// two argument signal carries.
struct hknpBodyId
{
    unsigned int value;
};

// A two argument signal slot bound to a member of NavMeshObstacleManager: the same
// signal shape as the physics interface's, and so the same fields, but a slot of
// its own.
struct hkNavMeshObstacleBodySlot2
{
    typedef void (*hkSignalSlotFn)(void* object, hknpWorld* world, hknpBodyId bodyId);

    void FUN_1407663e0(hknpWorld* world, hknpBodyId bodyId);

    void* m_table;              // +0x00  where this slot's own table pointer sits: the owner string
                                //        puts this function at virtual function slot 2
    void* m_next;               // +0x08  not touched by this function
    char* m_object;             // +0x10  the bound object
    hkSignalSlotFn m_function;  // +0x18  the callable
    int m_offset;               // +0x20  signed adjustment to m_object
};

void hkNavMeshObstacleBodySlot2::FUN_1407663e0(hknpWorld* world, hknpBodyId bodyId)
{
    m_function(m_object + m_offset, world, bodyId);
}
}   // namespace f4m_1407663e0

// @f4 0x140766490
namespace f4m_140766490 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int FUN_140766490(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140766490

// @f4 0x1407664d0
namespace f4m_1407664d0 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int FUN_1407664d0(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1407664d0

// @f4 0x140766510
namespace f4m_140766510 {
// Capture object for the obstacle-task navigation-mesh operation lambda.
struct ObstacleTaskCapture {
    const void* sourceHandleList;  // captured handle-list pointer (pEntry)
    const void* newEntry;          // captured resource-entry pointer
};

ObstacleTaskCapture* FUN_140766510(ObstacleTaskCapture* self, const void* sourceHandleList, const void* newEntry)
{
    self->sourceHandleList = sourceHandleList;
    self->newEntry = newEntry;
    return self;
}
}   // namespace f4m_140766510

// @f4 0x140766530
namespace f4m_140766530 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140766530(void **item);
};

bool HolderStub::FUN_140766530(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140766530

// @f4 0x140766570
namespace f4m_140766570 {
// src: PC_PDB_2019 (enum name)
enum DEBUGTEXT_LOCATION {
    DEBUGTEXT_LOCATION_0 = 0  // src: reasoned name
};

// src: PC_PDB_2019 (enum name), values from the debug strings
enum OBSTACLE_TASK_TYPE {
    OBSTACLE_TASK_ADD_OBSTACLE = 0x10,
    OBSTACLE_TASK_ADD_OBSTACLE_FOR_UPDATE = 0x11,
    OBSTACLE_TASK_REMOVE_OBSTACLE = 0x20,
    OBSTACLE_TASK_REMOVE_OBSTACLE_FOR_UPDATE = 0x21,
    OBSTACLE_TASK_ADD_DOOR = 0x30,
    OBSTACLE_TASK_REMOVE_DOOR = 0x40
};

// src: PC_PDB_2019 (class name)
class IDebugText {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    // src: reasoned name
    virtual void Printf(DEBUGTEXT_LOCATION location, uint32_t lineCount, const char* format, ...);
};

// src: PC_PDB_2019 (class name)
class BSNavmeshObstacleData {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint32_t id;  // 118 // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class ObstacleTaskNavMeshOperation {
public:
    // src: PC_PDB_2019 0x140766570
    void PrintDebugText(DEBUGTEXT_LOCATION location, IDebugText* text);

    BSNavmeshObstacleData* obstacle;  // 00 NiPointer<BSNavmeshObstacleData>
    OBSTACLE_TASK_TYPE type;          // 08
};

// src: PC_PDB_2019 0x140766570
void ObstacleTaskNavMeshOperation::PrintDebugText(DEBUGTEXT_LOCATION location, IDebugText* text)
{
    const char* format;
    switch (type) {
    case OBSTACLE_TASK_ADD_OBSTACLE:
        format = "\tAdd Obstacle %08x";
        break;
    case OBSTACLE_TASK_ADD_OBSTACLE_FOR_UPDATE:
        format = "\tAdd Obstacle for Update %08x";
        break;
    case OBSTACLE_TASK_REMOVE_OBSTACLE:
        format = "\tRemove Obstacle %08x";
        break;
    case OBSTACLE_TASK_REMOVE_OBSTACLE_FOR_UPDATE:
        format = "\tRemove Obstacle for Update %08x";
        break;
    case OBSTACLE_TASK_ADD_DOOR:
        format = "\tAdd Door %08x";
        break;
    case OBSTACLE_TASK_REMOVE_DOOR:
        format = "\tRemove Door %08x";
        break;
    default:
        return;
    }
    text->Printf(location, 1, format, obstacle->id);
}
}   // namespace f4m_140766570

// @f4 0x1407666b0
namespace f4m_1407666b0 {
struct RefCounted_1407666b0
{
    virtual void unk00(int flags) = 0;
    long refCount;
};

struct Child_1407666b0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object2_1407666b0;

extern uint8_t DAT_142cff338[];

void FUN_1407678f0(Child_1407666b0* child);
void FUN_141b60b30(Object2_1407666b0* obj);

static inline void ReleaseRef_1407666b0(RefCounted_1407666b0* obj)
{
    if (obj != 0 && _InterlockedDecrement(&obj->refCount) == 0)
        obj->unk00(1);
}

struct Object2_1407666b0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted_1407666b0* unk20;
    RefCounted_1407666b0* unk28;
    Child_1407666b0 unk30;

    __forceinline ~Object2_1407666b0()
    {
        vtable = DAT_142cff338;
        FUN_1407678f0(&unk30);
        ReleaseRef_1407666b0(unk28);
        ReleaseRef_1407666b0(unk20);
        FUN_141b60b30(this);
    }
};

void FUN_1407666b0(Object2_1407666b0* obj)
{
    obj->~Object2_1407666b0();
}
}   // namespace f4m_1407666b0

// @f4 0x140766ca0
namespace f4m_140766ca0 {
class ObstacleTaskNavMeshOperation { char pad[0x20]; };

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>& arArray, F& arCompare, unsigned aiLeft, unsigned aiRight);

template <class T, class F, class A>
void ArrayQuickSortRecursive(BSTArray<T, A>& arArray, F& arCompare, unsigned aiLeft, unsigned aiRight);

template <class T, class F, class A>
void ArrayQuickSort(BSTArray<T, A>& arArray, F& arCompare)
{
    if (arArray.size > 1)
    {
        unsigned right = arArray.size - 1;
        if (right == 0)
            return;
        unsigned pivot = ArrayPartitionRecursive<T, F, A>(arArray, arCompare, 0, right);
        if (pivot != 0)
            ArrayQuickSortRecursive<T, F, A>(arArray, arCompare, 0, pivot - 1);
        if (pivot < arArray.size - 1)
            ArrayQuickSortRecursive<T, F, A>(arArray, arCompare, pivot + 1, right);
    }
}

class ObstacleTaskData
{
public:
    char pad[0x30];
    BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator> Operations;

    static int SortOperationsFunction(const ObstacleTaskNavMeshOperation& a, const ObstacleTaskNavMeshOperation& b);
    void SortOperations();
};

// src: PC_PDB_2019 0x140766ca0
void ObstacleTaskData::SortOperations()
{
    ArrayQuickSort<ObstacleTaskNavMeshOperation, int(const ObstacleTaskNavMeshOperation&, const ObstacleTaskNavMeshOperation&), BSTArrayHeapAllocator>(Operations, SortOperationsFunction);
}
}   // namespace f4m_140766ca0
