// src/f4staging/f4blk_1424f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1424f3020
namespace f4m_1424f3020 {
struct Block_1424f3020 {
    uint64_t raw[0x380 / 8];
    Block_1424f3020* next;
};

struct BlockQueue_1424f3020 {
    uint64_t unk00;
    Block_1424f3020* head;
    Block_1424f3020** tailPtr;
    Block_1424f3020* tail;
    Block_1424f3020* freeList;
    uint64_t unk28;
    Block_1424f3020* cur;

    void FUN_141b138c0(Block_1424f3020* blk);
    void FUN_1424f3020(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue_1424f3020::FUN_1424f3020(bool freeBlock) {
    Block_1424f3020* blk = head;
    Block_1424f3020* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        FUN_141b138c0(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace f4m_1424f3020

// @f4 0x1424f30a0
namespace f4m_1424f30a0 {
struct Node_1424f30a0
{
    char pad00[0x1500];
    Node_1424f30a0* next;           // 0x1500
};

struct List_1424f30a0
{
    void FUN_141b138c0() throw();
    void FUN_1424f30a0(uint8_t flag);

    char pad00[8];
    Node_1424f30a0* head;           // 0x08
    Node_1424f30a0** headRef;       // 0x10
    Node_1424f30a0* current;        // 0x18
    Node_1424f30a0* freeList;       // 0x20
    Node_1424f30a0* a28;            // 0x28
    Node_1424f30a0* a30;            // 0x30
};

void List_1424f30a0::FUN_1424f30a0(uint8_t flag)
{
    uint32_t release = flag;
    Node_1424f30a0** pHead = &head;
    Node_1424f30a0* node = *pHead;
    Node_1424f30a0* next = node->next;
    if (node == current)
    {
        headRef = pHead;
        a28 = 0;
        a30 = 0;
        current = 0;
    }
    else
    {
        a30 = next;
    }
    if ((uint8_t)release)
    {
        FUN_141b138c0();
        *pHead = next;
    }
    else
    {
        node->next = freeList;
        Node_1424f30a0* old = *pHead;
        *pHead = next;
        freeList = old;
    }
}
}   // namespace f4m_1424f30a0

// @f4 0x1424f3140
namespace f4m_1424f3140 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_1424f3140(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1424f3140(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1424f3140

// @f4 0x1424f3200
namespace f4m_1424f3200 {
int FUN_1424f3200(void* p) { return *(int*)p; }
}   // namespace f4m_1424f3200

// @f4 0x1424f3210
namespace f4m_1424f3210 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* FUN_1424f3210(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_1424f3210

// @f4 0x1424f3230
namespace f4m_1424f3230 {
struct SourceStruct {
    uint64_t unk_0x00;
    void* field_0x08;
    uint32_t unk_0x10;
    uint32_t field_0x14;
    uint32_t field_0x18;
};

extern "C" void* FUN_1424f3230(SourceStruct* self, void* dest) {
    uint32_t count = self->field_0x18;

    if (count == 0) {
        *(void**)dest = nullptr;
    } else {
        void* base = self->field_0x08;
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *(void**)dest = static_cast<void*>(static_cast<uint8_t*>(base) + offset);
    }

    return dest;
}
}   // namespace f4m_1424f3230

// @f4 0x1424f3260
namespace f4m_1424f3260 {
struct Src_1424f3260 {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" void FUN_1424f3260(Src_1424f3260* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, uint32_t);
    Func f = reinterpret_cast<Func>(vtable[4]);
    f(obj, self->unk00);
    void** vtable2 = *reinterpret_cast<void***>(obj);
    Func f2 = reinterpret_cast<Func>(vtable2[4]);
    f2(obj, self->unk04);
}
}   // namespace f4m_1424f3260

// @f4 0x1424f32a0
namespace f4m_1424f32a0 {
struct VTable_1424f32a0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*func20)(void* self, uint32_t* out);
};

struct Object_1424f32a0 {
    VTable_1424f32a0* vtable;
};

extern "C" void FUN_1424f32a0(uint32_t* out, Object_1424f32a0* obj)
{
    uint32_t value;
    obj->vtable->func20(obj, &value);
    out[0] = value;
    obj->vtable->func20(obj, &value);
    out[1] = value;
}
}   // namespace f4m_1424f32a0

// @f4 0x1424f32f0
namespace f4m_1424f32f0 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows MovementLargeDelta::DesiredState here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// Clears a spin lock, releasing its owning thread and lock count.
void FUN_1424f32f0(PairOfUInt32* lock)
{
    lock->first = 0;
    lock->second = 0;
}
}   // namespace f4m_1424f32f0

// @f4 0x1424f3300
namespace f4m_1424f3300 {
struct Src_1424f3260 {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" void FUN_1424f3300(Src_1424f3260* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, uint32_t);
    Func f = reinterpret_cast<Func>(vtable[4]);
    f(obj, self->unk00);
    void** vtable2 = *reinterpret_cast<void***>(obj);
    Func f2 = reinterpret_cast<Func>(vtable2[4]);
    f2(obj, self->unk04);
}
}   // namespace f4m_1424f3300

// @f4 0x1424f3340
namespace f4m_1424f3340 {
struct VTable_1424f32a0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*func20)(void* self, uint32_t* out);
};

struct Object_1424f32a0 {
    VTable_1424f32a0* vtable;
};

extern "C" void FUN_1424f3340(uint32_t* out, Object_1424f32a0* obj)
{
    uint32_t value;
    obj->vtable->func20(obj, &value);
    out[0] = value;
    obj->vtable->func20(obj, &value);
    out[1] = value;
}
}   // namespace f4m_1424f3340

// @f4 0x1424f3390
namespace f4m_1424f3390 {
struct Object_1424f3390
{
    void FUN_1424f3390();

    void* first; // 0x00
    void* second; // 0x08
};

// Clears both pointers.
void Object_1424f3390::FUN_1424f3390()
{
    first = NULL;
    second = NULL;
}
}   // namespace f4m_1424f3390

// @f4 0x1424f33a0
namespace f4m_1424f33a0 {
struct Stream_1424f33a0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(uint32_t value);
};

// Writes the record's four 32-bit values to the stream (its fifth virtual function), one after the other.
void FUN_1424f33a0(const uint32_t* record, Stream_1424f33a0* stream)
{
    stream->Write(record[0]);
    stream->Write(record[1]);
    stream->Write(record[2]);
    stream->Write(record[3]);
}
}   // namespace f4m_1424f33a0

// @f4 0x1424f33f0
namespace f4m_1424f33f0 {
class DispatchInterface1424f33f0_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424f33f0_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424f33f0_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424f33f0_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint32_t FUN_1424f33f0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface1424f33f0_1b*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1) = value3;
    reinterpret_cast<DispatchInterface1424f33f0_2f*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value7 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value7;
    reinterpret_cast<DispatchInterface1424f33f0_44*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value11 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value11;
    reinterpret_cast<DispatchInterface1424f33f0_59*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value15 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value15;
    return value15;
}
}   // namespace f4m_1424f33f0

// @f4 0x1424f3490
namespace f4m_1424f3490 {
bool FUN_1424f3490(uint32_t packed, uint32_t* out)
{
    uint32_t group = packed >> 16;
    bool valid = group < 3 && (packed & 0xffff) < 4;
    if (valid) {
        out[0] = group;
        out[1] = packed & 0xffff;
    }
    return valid;
}
}   // namespace f4m_1424f3490

// @f4 0x1424f34c0
namespace f4m_1424f34c0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

uint8_t FUN_1424f34c0(uint32_t argument1, uint32_t *argument2)
{
    uint8_t valid = (argument1 >> 0x10) < 3 && (argument1 & 0xffff) < 7;
    if (valid) {
        *argument2 = argument1 >> 0x10;
        *(argument2 + 1) = argument1 & 0xffff;
    }
    return valid;
}
}   // namespace f4m_1424f34c0

// @f4 0x1424f3830
namespace f4m_1424f3830 {
extern "C" unsigned char __ImageBase[];
extern const char DAT_142c4bb83[];
extern const char DAT_142c5cf1c[];

int BSsprintf(char*, unsigned long long, const char*, ...);

struct MovementLargeDelta {
    struct CurrentState {
        int eFromSpeed;      // SPEED of the state we are coming from
        int eFromDirection;  // FROM_DIRECTION of that state
    };

    static void GenerateIdleSelectionString(const CurrentState& arFromState, char* apBuffer,
                                            unsigned int auiMaxBufferSize);
};

// src: PC_PDB_2019 0x1424f3830
void MovementLargeDelta::GenerateIdleSelectionString(const CurrentState& arFromState, char* apBuffer,
                                                     unsigned int auiMaxBufferSize)
{
    const char* const* speedNames = (const char* const*)(&__ImageBase[0x38a4818]);
    const char* const* directionNames = (const char* const*)(&__ImageBase[0x38a4830]);

    bool moving = arFromState.eFromSpeed != 0;
    BSsprintf(apBuffer, auiMaxBufferSize, "%s%s%s", speedNames[arFromState.eFromSpeed],
              moving ? DAT_142c5cf1c : DAT_142c4bb83,
              moving ? directionNames[arFromState.eFromDirection] : DAT_142c4bb83);
}
}   // namespace f4m_1424f3830

// @f4 0x1424f38b0
namespace f4m_1424f38b0 {
// src: PC_PDB_2019 0x1424f38b0

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (BSsprintf and its parameters)
int BSsprintf(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

// the two tables of names (speeds and directions), globals the shared map does not name
extern const char* const DAT_1438a4818[];
extern const char* const DAT_1438a4850[];

// src: PDB 1.10.155 (the scope's enumerations, DesiredState and GenerateIdleSelectionString)
namespace MovementLargeDelta
{
enum SPEED
{
    STANDING = 0,
    WALKING = 1,
    RUNNING = 2,
    SPEED_COUNT = 3
};

enum TO_DIRECTION
{
    TO_FACING_FORWARD = 0,
    TO_STRAFING_RIGHT = 1,
    TO_STRAFING_BACKWARD = 2,
    TO_STRAFING_LEFT = 3,
    TO_FACING_RIGHT = 4,
    TO_FACING_BACKWARD = 5,
    TO_FACING_LEFT = 6,
    TO_DIRECTION_COUNT = 7
};

struct DesiredState
{
    SPEED eToSpeed;
    TO_DIRECTION eToDirection;
};

void GenerateIdleSelectionString(const DesiredState& arToState, char* apBuffer, unsigned int auiMaxBufferSize);

void GenerateIdleSelectionString(const DesiredState& arToState, char* apBuffer, unsigned int auiMaxBufferSize)
{
    const bool bMoving = arToState.eToSpeed != STANDING;
    const bool bNotStrafing = arToState.eToDirection < TO_STRAFING_RIGHT || arToState.eToDirection > TO_STRAFING_LEFT;
    const char* pszDirection = (bMoving || bNotStrafing) ? DAT_1438a4850[arToState.eToDirection] : "";
    const char* pszSeparator = (bMoving || bNotStrafing) ? "_" : "";
    BSsprintf(apBuffer, auiMaxBufferSize, "%s%s%s", DAT_1438a4818[arToState.eToSpeed], pszSeparator, pszDirection);
}
}
}   // namespace f4m_1424f38b0

// @f4 0x1424f3950
namespace f4m_1424f3950 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c980d8[];
}

void FUN_1424f3950(void* self)
{
    *(void**)self = DAT_142c980d8;
}
}   // namespace f4m_1424f3950

// @f4 0x1424f3970
namespace f4m_1424f3970 {
struct SearchState_1424f3970
{
    uint32_t first;                  
    uint32_t second;                 
};

struct SearchObject_1424f3970
{
    virtual void unk00() = 0;        
    virtual void unk08() = 0;        
    virtual int unk10(SearchState_1424f3970* state) = 0;  
};

void FUN_1424f3970(SearchObject_1424f3970* object)
{
    SearchState_1424f3970 state = {0, 0};
    int result = object->unk10(&state);
    if (result == 1)
    {
        for (uint32_t first = 1; result == 1 && first < 3; ++first)
        {
            state.first = first;
            for (uint32_t second = 0; result == 1 && second < 4; ++second)
            {
                state.second = second;
                result = object->unk10(&state);
            }
        }
    }
}
}   // namespace f4m_1424f3970

// @f4 0x1424f39f0
namespace f4m_1424f39f0 {
namespace MovementLargeDelta
{
// src: reasoned names for the two indices of a destination state
struct ToState
{
    unsigned int group;
    unsigned int index;
};

// src: reasoned name for the visitor's continuation result
enum VisitResult
{
    kContinue = 1
};

// src: PC_PDB_2019 0x1424f39f0
struct IEnumVisitor
{
    virtual ~IEnumVisitor() = 0;
    virtual VisitResult Visit(const ToState& state) = 0; // src: reasoned from the state callback
};

void ForEachPossibleToState(IEnumVisitor& arVisitor);
}

// src: PC_PDB_2019 0x1424f39f0
void MovementLargeDelta::ForEachPossibleToState(MovementLargeDelta::IEnumVisitor& arVisitor)
{
    ToState toState = { 0, 0 };
    VisitResult result = arVisitor.Visit(toState);
    if (result == kContinue)
    {
        unsigned int group = 1;
        for (unsigned int index = 4; result == kContinue && index < 7; ++index)
        {
            toState.index = index;
            result = arVisitor.Visit(toState);
        }

        VisitResult groupResult = result;
        for (; groupResult == kContinue && group < 3; ++group)
        {
            toState.group = group;
            for (unsigned int index = 0; groupResult == kContinue && index < 7; ++index)
            {
                toState.index = index;
                groupResult = arVisitor.Visit(toState);
            }
        }
    }
}
}   // namespace f4m_1424f39f0

// @f4 0x1424f3ab0
namespace f4m_1424f3ab0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source1424f3ab0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_1424f3ab0(Source1424f3ab0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_1424f3ab0

// @f4 0x1424f3ad0
namespace f4m_1424f3ad0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source1424f3ad0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_1424f3ad0(Source1424f3ad0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_1424f3ad0

// @f4 0x1424f3af0
namespace f4m_1424f3af0 {
struct ValueReader
{
    void** dispatch;

    int Read(uint32_t& value)
    {
        typedef int (*ReadValue)(ValueReader*, uint32_t&);
        return reinterpret_cast<ReadValue>(dispatch[4])(this, value);
    }
};

int FUN_1424f3af0(ValueReader* reader, uint32_t& result)
{
    uint32_t value;
    const int status = reader->Read(value);
    result = value;
    return status;
}
}   // namespace f4m_1424f3af0

// @f4 0x1424f3b40
namespace f4m_1424f3b40 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302f208[];
}

void FUN_1424f3b40(void* self)
{
    *(void**)self = DAT_14302f208;
}
}   // namespace f4m_1424f3b40

// @f4 0x1424f3b60
namespace f4m_1424f3b60 {
class StubOwner {
public:
    void FUN_1424f3b60(void* entry, int index);
};

// The entry slot needs no cleanup; the call is kept as a virtual-shaped hook.
void StubOwner::FUN_1424f3b60(void* entry, int index)
{
    (void)entry;
    (void)index;
}
}   // namespace f4m_1424f3b60

// @f4 0x1424f3b70
namespace f4m_1424f3b70 {
class IMovementPlayIdleResult;

unsigned int FUN_1424f3b70(const IMovementPlayIdleResult*)
{
    return 1u;
}
}   // namespace f4m_1424f3b70

// @f4 0x1424f3b80
namespace f4m_1424f3b80 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302f230[];
}

void FUN_1424f3b80(void* self)
{
    *(void**)self = DAT_14302f230;
}
}   // namespace f4m_1424f3b80

// @f4 0x1424f3ba0
namespace f4m_1424f3ba0 {
extern char* DAT_146593dc0;  // a manager singleton

struct Self_1424f3ba0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Run(void* first, void* second, void* third, void* context);
};

// Calls the object's fourth virtual function with its three arguments and the member at +0x28 of DAT_146593dc0.
void FUN_1424f3ba0(Self_1424f3ba0* object, void* first, void* second, void* third)
{
    object->Run(first, second, third, DAT_146593dc0 + 0x28);
}
}   // namespace f4m_1424f3ba0

// @f4 0x1424f3bd0
namespace f4m_1424f3bd0 {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {};

struct IMovementState {
  virtual ~IMovementState();
  virtual void v1();
  virtual void v2();
  virtual void DoGetLocation(NiPoint3 &arLocation) const;
  virtual void DoGetRotation(NiPoint3 &arRotation) const;
};
class IMovementQueryPathFollowing {};
class MovementCorrection;
struct IdleResultMovementData;
struct __declspec(align(16)) IdleSelectionMovementData {
  char data[0xf0];
  IdleSelectionMovementData();
};

namespace MovementSelectIdleUtils {
class SelectClosestIdleToPath {
public:
  SelectClosestIdleToPath(const IMovementState &arState,
                          const IMovementQueryPathFollowing &arPathFollowing,
                          float afDeceleration, float afDistanceToGoal,
                          float afSpeedAtGoal, bool abIdleRequired,
                          bool abShouldApplyMotionCorrection)
      : pState(&arState), pPathFollowing(&arPathFollowing),
        fDeceleration(afDeceleration), fDistanceToGoal(afDistanceToGoal),
        fSpeedAtGoal(afSpeedAtGoal), bIdleRequired(abIdleRequired),
        bShouldApplyMotionCorrection(abShouldApplyMotionCorrection) {}
  virtual void Filter();
  const IMovementState *pState;
  const IMovementQueryPathFollowing *pPathFollowing;
  float fDeceleration, fDistanceToGoal, fSpeedAtGoal;
  bool bIdleRequired, bShouldApplyMotionCorrection;
};

class PathStartIdleSelector {
public:
  PathStartIdleSelector(const IMovementState &arState,
                        const IMovementQueryPathFollowing &arPathFollowing,
                        float afTargetSpeed, float afDistanceToGoal)
      : pState(&arState), pPathFollowing(&arPathFollowing) {
    pState->DoGetLocation(StartLocation);
    pState->DoGetRotation(StartRotation);
    fTargetSpeed = afTargetSpeed;
    fDistanceToGoal = afDistanceToGoal;
  }
  bool BuildSelectionData(IdleSelectionMovementData &arRetData);
  bool BuildCorrectionData(const IdleResultMovementData &arResultData,
                           MovementCorrection &arOutCorrection);
  const IMovementState *pState;
  const IMovementQueryPathFollowing *pPathFollowing;
  NiPoint3A StartLocation;
  NiPoint3A StartRotation;
  float fTargetSpeed, fDistanceToGoal;
};
} // namespace MovementSelectIdleUtils

class IMovementSelectIdle {
public:
  virtual ~IMovementSelectIdle();
  virtual bool SelectIdle(const IdleSelectionMovementData &arData,
                          MovementSelectIdleUtils::SelectClosestIdleToPath &arFilter,
                          IdleResultMovementData &arOut);
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
};

namespace MovementSelectIdleUtils {
// src: PC_PDB_2019 0x1424f3bd0
bool PickPathStartIdle(const IMovementState &arState,
                       IMovementSelectIdle &arSelectIdleInterface,
                       const IMovementQueryPathFollowing &arPathFollowingInterface,
                       float afDesiredSpeeed, float afDeceleration,
                       float afDistanceToGoal, float afSpeedAtGoal,
                       bool abShouldApplyMotionCorrection,
                       IdleResultMovementData &arOutIdleData,
                       MovementCorrection &arOutCorrection,
                       bool abIdleRequired) {
  PathStartIdleSelector selector(arState, arPathFollowingInterface,
                                 afDesiredSpeeed, afDistanceToGoal);
  IdleSelectionMovementData selectIdleData;
  bool bResult = false;
  if (selector.BuildSelectionData(selectIdleData)) {
    SelectClosestIdleToPath filter(arState, arPathFollowingInterface,
                                   afDeceleration, afDistanceToGoal,
                                   afSpeedAtGoal, abIdleRequired,
                                   abShouldApplyMotionCorrection);
    if (arSelectIdleInterface.SelectIdle(selectIdleData, filter, arOutIdleData)) {
      bResult = !abShouldApplyMotionCorrection ||
                selector.BuildCorrectionData(arOutIdleData, arOutCorrection);
      if (!bResult)
        arSelectIdleInterface.v5();
    }
  }
  return bResult;
}
} // namespace MovementSelectIdleUtils
}   // namespace f4m_1424f3bd0

// @f4 0x1424f3d30
namespace f4m_1424f3d30 {
extern __m128 DAT_142c4a520;
extern float DAT_142c48d60;
extern float DAT_1438a8868;

bool FUN_1424eab50(float distance, float speed, float speedFactor, float targetSpeed, float adjustment, float& outA, float& outB, bool flag);

struct ObjectA_1424f3d30;
struct ObjectB_1424f3d30;
struct ObjectC_1424f3d30;

struct ObjectD_1424f3d30
{
    virtual void unk00();
    virtual bool unk08(void* data, void* selection, void* result);
};

struct ObjectE_1424f3d30
{
    float position[3];             
    uint32_t unk0c;                
    uint8_t unk10[0x20];           
    float velocity[3];             
    uint32_t unk3c;                
};

namespace MovementSelectIdleUtils
{
    // src: PC_PDB_2019 MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData
    struct SelectClosestIdleToMovementSelectionData
    {
        virtual void unk00();
        virtual bool unk08();

        ObjectC_1424f3d30* rIdleSelectionMovementDataC;
        ObjectA_1424f3d30* rStateC;
        ObjectB_1424f3d30* pPathFollowingInterfaceC;
        float fDistanceToGoalC;
        bool bCheckFinalHeadingC;
        bool bCheckFinalMovementRotationC;
    };
}

static inline float Length_1424f3d30(const float* values, __m128 mask)
{
    __m128 a = _mm_load_ps(values);
    __m128 sum = _mm_mul_ps(a, a);
    __m128 pair = _mm_shuffle_ps(sum, sum, 0x66);
    sum = _mm_add_ss(sum, pair);
    pair = _mm_shuffle_ps(pair, pair, 0x55);
    sum = _mm_add_ss(sum, pair);
    sum = _mm_shuffle_ps(sum, sum, 0x00);
    __m128 root = _mm_sqrt_ps(sum);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(mask, root), root));
}

static inline float ScaledLength_1424f3d30(const float* values, __m128 mask)
{
    return Length_1424f3d30(values, mask) * (DAT_142c48d60 - DAT_1438a8868);
}

bool FUN_1424f3d30(
    ObjectA_1424f3d30* state,
    ObjectD_1424f3d30* selector,
    ObjectB_1424f3d30* query,
    ObjectC_1424f3d30* data,
    float speed,
    float maxDistance,
    float targetDistance,
    bool flag1,
    bool flag2,
    ObjectE_1424f3d30& result)
{
    MovementSelectIdleUtils::SelectClosestIdleToMovementSelectionData selection;
    selection.rIdleSelectionMovementDataC = data;
    selection.rStateC = state;
    selection.pPathFollowingInterfaceC = query;
    selection.fDistanceToGoalC = maxDistance;
    selection.bCheckFinalHeadingC = flag1;
    selection.bCheckFinalMovementRotationC = flag2;

    bool accepted = selector->unk08(data, &selection, &result);
    if (accepted)
    {
        __m128 mask = _mm_load_ps(DAT_142c4a520.m128_f32);
        float lengthA = Length_1424f3d30(&result.position[0], mask);
        float outA = 0.0f;
        float threshold = ScaledLength_1424f3d30(&result.velocity[0], DAT_142c4a520);
        float adjusted = maxDistance - lengthA;
        float outB = threshold;
        FUN_1424eab50(speed, speed, threshold, targetDistance, adjusted, outA, outB, true);
        accepted = outB >= threshold;
    }
    return accepted;
}
}   // namespace f4m_1424f3d30
