// src/f4staging/f4blk_141080000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14108e050
namespace f4m_14108e050 {
bool FUN_14108e0e0(void* a, void* b, float value);

bool FUN_14108e050(void* a, void* b)
{
    return !FUN_14108e0e0(a, b, -1.0f);
}
}   // namespace f4m_14108e050

// @f4 0x14108e080
namespace f4m_14108e080 {
// Global float factor read from the executable's data section.
extern float DAT_145ac7a08;

// The temporary block assembled on the stack and handed to the callee.
struct CalcBlock {
    float f0;
    float f4;
    float f8;
    void* ptr;
};

// The caller's input block, laid out identically to CalcBlock.
struct InputBlock {
    float f0;
    float f4;
    float f8;
    void* ptr;
};

// Stand-in for the owning object: the sub-object the callee updates is at +0x98.
struct Owner {
    char beforeSubObject[0x98];
    CalcBlock subObject;
};

extern void FUN_14108fa50(void* subObject, CalcBlock* block, float factor);

void FUN_14108e080(Owner* self, const InputBlock* input) {
    CalcBlock block;
    block.f0 = input->f0;
    block.f4 = input->f4;
    block.f8 = input->f8;
    block.ptr = input->ptr;
    FUN_14108fa50(&self->subObject, &block, DAT_145ac7a08);
}
}   // namespace f4m_14108e080

// @f4 0x14108e1f0
namespace f4m_14108e1f0 {
float FUN_14014cb20(uint8_t);

extern float DAT_142c4b7a8;

uint8_t FUN_14108e1f0(uint64_t arg1)
{
    const uint8_t value91 = *reinterpret_cast<const uint8_t*>(arg1 + 0x6f);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(value91)) >= 4)) {
        const float callResult181 = FUN_14014cb20(static_cast<uint8_t>(static_cast<uint32_t>(value91)));
        const float value231 = DAT_142c4b7a8;
        if (!(callResult181 >= value231)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x6f) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x6f) + 1);
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace f4m_14108e1f0

// @f4 0x14108e370
namespace f4m_14108e370 {
struct Object;

struct Object
{
	char pad00[0x5c];
	float f5c;
	char pad60[0x18];
	float f78;
};

extern float DAT_145ac7a08;

float FUN_14108e370(Object* apThis)
{
	float v0 = DAT_145ac7a08 - apThis->f5c;
	if ((v0) >= 1.0f)
	{
	return 0.0f;
	}
	return apThis->f78;
}
}   // namespace f4m_14108e370

// @f4 0x14108e3a0
namespace f4m_14108e3a0 {
struct CombatState;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct CombatState
{
    uint8_t pad0[0x18];
    Object2* pCombatController;
    uint8_t pad20[0x4f];
    unsigned char cCurrentConfidence;
    float fThreatRatio;
    float fConfidenceModifier;
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50;
    uint8_t pad58[0x10];
    int m68;
    int m6c;
    uint8_t pad70[0x108];
    void* m178;
};

struct Object3
{
    int m0;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual unsigned char vf126();
    uint8_t pad8[0x128];
    int m130;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
};

extern int DAT_1438cce04;
bool FUN_140023870(void*, void*);
float FUN_14014cb50(float);
float FUN_14103efd0(void*, int);

struct StackPair1_14108e3a0
{
    StackObj20 tmp2;
    int tmp3;
};

bool FUN_14108e3a0(CombatState* apThis)
{
    StackPair1_14108e3a0 pair1;
    int32_t tmp;
    void* value;
    Object3* sub;
    int value3;
    Object5* __restrict value5;
    Object4* value6;
    int value7;
    unsigned char result2;
    float result3;
    float value10;
    float result4;
    bool value12;
    Object6* sub2;
    long result5;
    void* result6;
    if (apThis->pCombatController->m6c != 0)
    {
        tmp = apThis->pCombatController->m68;
        value = apThis->pCombatController->m178;
        sub = (value != 0) ? (Object3*)&DAT_1438cce04 : (Object3*)&tmp;
        value3 = sub->m0;
        pair1.tmp2.m10 = value;
        pair1.tmp2.m0 = 0;
        pair1.tmp3 = value3;
        value5 = 0;
        value6 = (Object4*)value;
        if (value3 != 0)
        {
            FUN_140023870(&pair1.tmp3, &pair1.tmp2);
            value5 = (Object5*)pair1.tmp2.m0;
            value6 = (Object4*)pair1.tmp2.m0;
        }
        value7 = value6->m130;
        pair1.tmp2.m8 = value6;
        if ((value7 & 0x1e0000) != 0xe0000)
        {
            result2 = value6->vf126();
            if (result2 == 0)
            {
                auto t1 = apThis->pCombatController->m50;
                result3 = FUN_14103efd0(t1, 0);
                if (result3 > 0.0f)
                {
                    value10 = (float)apThis->cCurrentConfidence;
                    if ((apThis->cCurrentConfidence & 0xfb) != 0)
                    {
                        value10 = value10 + apThis->fConfidenceModifier;
                    }
                    result4 = FUN_14014cb50(value10);
                    value12 = (result4 > apThis->fThreatRatio);
                    goto L_cc;
                }
            }
        }
        value12 = 1;
        L_cc:
        if (value5 != 0)
        {
            sub2 = (Object6*)&value5->m20;
            result5 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
            if (((result5 - 1) & 0x3ff) == 0)
            {
                result6 = sub2->vf1();
            }
        }
        return value12;
    }
    return 0;
}
}   // namespace f4m_14108e3a0

// @f4 0x14108e4b0
namespace f4m_14108e4b0 {
extern uint32_t DAT_145ad94f8;

bool FUN_14108e4b0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x58);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x48);
    const uint32_t value4 = DAT_145ad94f8;
    return (value4 & value3) > 0;
}
}   // namespace f4m_14108e4b0

// @f4 0x14108e730
namespace f4m_14108e730 {
// src: PC_PDB_2019 0x14108e730

extern float DAT_145ac7a08; // current AI time

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct AITimeStamp
{
    float fTime;

    static AITimeStamp GetCurrent()
    {
        AITimeStamp stamp;
        stamp.fTime = DAT_145ac7a08;
        return stamp;
    }
};

struct ActorHandle
{
    ActorHandle() {}
    ActorHandle(const ActorHandle& other) : uiHandle(other.uiHandle) {}
    uint32_t uiHandle;
};

class Actor
{
public:
    ActorHandle FUN_140d89690(); // GetActorHandle
};

struct DetectionState
{
    uint8_t stateData[0x10];
    NiPoint3 LastSeenLocation;    // +0x10
    NiPoint3 LastVisibleLocation; // +0x1c
    uint8_t levelData[0x50 - 0x28];
    uint32_t bFlag0 : 1;
    uint32_t bFlag1 : 1;
    uint32_t bLOS : 1;
    uint32_t b360LOS : 1;
    uint32_t eLOSLocation : 3;
};

class CombatGroup
{
public:
    bool FUN_141028280(Actor* apTarget, int& arDetectionLevel, AITimeStamp& arLastDetected, bool& arKnown, bool& arLost,
                       bool& arSuspected, bool& arInvestigated, bool& arConfirmed) const; // GetTargetDetectionData
};

class CombatController
{
public:
    void FUN_1408a0000(bool abInactive); // SetInactive

    uint8_t eventSource[0x40];
    CombatGroup* pCombatGroup;
    uint8_t stateData[0x6c - 0x48];
    uint32_t hTarget;
    uint8_t controllerData[0x18c - 0x70];
    bool bInactive;
};

class CombatState
{
public:
    void UpdateDetection(Actor* apTarget, const DetectionState* apDetectionState);

    uint8_t UnreachableTargetArray[0x18];
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    bool bTarget360LOS;
    bool bTargetObstructed;
    uint32_t eTargetLOSLocation;
    NiPoint3 TargetLastSeenLocation;
    NiPoint3 TargetLastVisibleLocation;
    AITimeStamp fTargetLastSeenTimeStamp;
    AITimeStamp fTargetLastDetectedTimeStamp;
    AITimeStamp fTargetLastObstructedTimeStamp;
};

void CombatState::UpdateDetection(Actor* apTarget, const DetectionState* apDetectionState)
{
    const uint32_t targetHandle = pCombatController->hTarget;
    if (apTarget->FUN_140d89690().uiHandle == targetHandle)
    {
        int detectionLevel = 0;
        pCombatController->pCombatGroup->FUN_141028280(apTarget, detectionLevel, fTargetLastDetectedTimeStamp, bTargetKnown,
                                                       bTargetLost, bTargetSuspected, bTargetInvestigated, bTargetConfirmed);
        bTargetDetected = detectionLevel > 0;
        bTargetObstructed = !apDetectionState->b360LOS;
        bTargetLOS = false;
        bTarget360LOS = false;
        eTargetLOSLocation = 0;
        if (bTargetKnown)
        {
            bTargetLOS = apDetectionState->bLOS;
            bTarget360LOS = apDetectionState->b360LOS;
            eTargetLOSLocation = apDetectionState->eLOSLocation;
            if (bTarget360LOS)
            {
                fTargetLastSeenTimeStamp = AITimeStamp::GetCurrent();
                TargetLastSeenLocation = apDetectionState->LastSeenLocation;
                TargetLastVisibleLocation = apDetectionState->LastVisibleLocation;
            }
            if (pCombatController->bInactive)
                pCombatController->FUN_1408a0000(false);
        }
        if (bTargetObstructed)
            fTargetLastObstructedTimeStamp = AITimeStamp::GetCurrent();
    }
}
}   // namespace f4m_14108e730

// @f4 0x14108e890
namespace f4m_14108e890 {
class Actor;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiHandle == arOther.kHandle.uiHandle; }

    Handle kHandle;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

// src: PC_PDB_2019 (Actor::GetActorHandle)
class Actor
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// src: PC_PDB_2019 (CombatUnreachableTarget, 0x28 bytes; the target handle comes first)
class CombatUnreachableTarget
{
public:
    BSPointerHandle<Actor> hTarget;
    char cUnreachableData[0x24];
};

// src: PC_PDB_2019 (CombatController); the field at 0x6c is the handle of the current target, read from the game code
class CombatController
{
public:
    char cControllerData[0x6c];
    BSPointerHandle<Actor> hCurrentTarget;   // 0x6c
};

// src: PC_PDB_2019 (CombatState layout, first fields)
class CombatState
{
public:
    const CombatUnreachableTarget* GetUnreachableTarget(Actor* apTarget) const;

    BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> UnreachableTargetArray;   // 0x00
    CombatController* pCombatController;                                                // 0x18
};

// Finds the unreachable-target entry of an actor (the current combat target when none is given).
// src: PC_PDB_2019 0x14108e890
const CombatUnreachableTarget* CombatState::GetUnreachableTarget(Actor* apTarget) const
{
    const BSPointerHandle<Actor> hTarget = apTarget ? apTarget->GetActorHandle() : pCombatController->hCurrentTarget;
    unsigned int uiIndex = (unsigned int)-1;
    for (unsigned int i = 0; i < UnreachableTargetArray.GetSize() && uiIndex == (unsigned int)-1; ++i)
    {
        if (UnreachableTargetArray[i].hTarget == hTarget)
            uiIndex = i;
    }
    return uiIndex < (unsigned int)-1 ? &UnreachableTargetArray[uiIndex] : 0;
}
}   // namespace f4m_14108e890

// @f4 0x14108e920
namespace f4m_14108e920 {
// src: reasoned layout from this function: the found object (a float at +0x20)
struct FoundFloatObject {
    uint8_t unk00[0x20];
    float value;   // 20
};

class FoundFloatKey;
FoundFloatObject* FUN_14108e890(FoundFloatKey* key);   // finds the object

// src: the function's name is not known. Returns the found object's +0x20 float, or 0 when there is none.
float FUN_14108e920(FoundFloatKey* key)
{
    FoundFloatObject* object = FUN_14108e890(key);
    return object ? object->value : 0.0f;
}
}   // namespace f4m_14108e920

// @f4 0x14108e950
namespace f4m_14108e950 {
uint64_t FUN_14108e890();

extern unsigned char DAT_1459d6698[];

uint64_t FUN_14108e950()
{
    const uint64_t callResult1 = FUN_14108e890();
    if (!(callResult1 == 0)) {
        return (callResult1 + 8);
    }
    return reinterpret_cast<uintptr_t>(DAT_1459d6698);
}
}   // namespace f4m_14108e950

// @f4 0x14108e980
namespace f4m_14108e980 {
// The result holding the value at +0x24.  src: reasoned name
struct Result
{
    uint8_t  pad000[0x24];
    uint32_t field24;   // +0x24
};

// Looks the value up.  src: reasoned name
extern "C" Result* FUN_14108e890();

// The base value.  src: reasoned name
extern "C" float DAT_145ac7a08;
// The value used when the lookup fails.  src: reasoned name
extern "C" float DAT_142c4b1f4;

// Subtracts the looked-up value from the base.  src: reasoned name
float FUN_14108e980(void* unused1, void* unused2)
{
    Result* r = FUN_14108e890();
    if (r != NULL)
    {
        union { uint32_t u; float f; } v;
        v.u = r->field24;
        return DAT_145ac7a08 - v.f;
    }
    return DAT_142c4b1f4;
}
}   // namespace f4m_14108e980

// @f4 0x14108ec60
namespace f4m_14108ec60 {
struct Point { float x, y, z; };
struct Position { Point location; unsigned cellId; void* cell; };
struct TimedPosition { Position position; float time; };
struct Observation { void* target; Position position; float priority, time; };
struct Array { BSTArrayHeapAllocator heap; BSTArrayBase base; };
struct State {
    Array observations;
    void* owner;
    unsigned char flags[9];
    unsigned mode;
    Point origin, destination;
    float times[3];
    float distance;
    float timers[5];
    unsigned char enabled, priority, alert, status;
    float radius, duration, angle, confidence;
    Array targets, positions;
    struct Interval { float start, finish; } intervals[2];
};

struct Writer;
void FUN_140d0a110(Writer*, unsigned);
void FUN_140d09eb0(Writer*, const void*, unsigned, unsigned, unsigned);
void FUN_140d09a20(Writer*, unsigned, bool);
void FUN_140d09c70(Writer*, unsigned);
void FUN_140390f00(Position*, Writer*);
void FUN_140e8f180(float*, Writer*);
void FUN_140e8f060(State::Interval*, Writer*);
void FUN_14108c560(Observation*, Writer*);
struct Target { void* vtable; long references; unsigned flags, id; };
struct Writer {
    void* vtable;
    unsigned char* buffer;
    unsigned capacity, cursor;
    template<class T> void Write(T value) {
        unsigned end = cursor + sizeof(T);
        if (end > capacity) FUN_140d0a110(this, end);
        *reinterpret_cast<T*>(buffer + cursor) = value;
        cursor = end;
    }
    void WritePoint(Point value) {
        unsigned end = cursor + sizeof(Point);
        if (end > capacity) FUN_140d0a110(this, end);
        Point* out = reinterpret_cast<Point*>(buffer + cursor);
        out->x = value.x;
        out->y = value.y;
        out->z = value.z;
        cursor = end;
    }
};
void FUN_14108ec60(State* state, Writer* writer)
{
    writer->Write(state->flags[0]);
    writer->Write(state->flags[1]);
    writer->Write(state->flags[2]);
    writer->Write(state->flags[3]);
    writer->Write(state->flags[4]);
    writer->Write(state->flags[5]);
    writer->Write(state->flags[6]);
    writer->Write(state->flags[7]);
    writer->Write(state->flags[8]);
    FUN_140d09eb0(writer, &state->mode, 4, 4, 0);
    writer->WritePoint(state->origin);
    writer->WritePoint(state->destination);
    writer->Write(state->distance);
    writer->Write(state->confidence);
    writer->Write(state->alert);
    writer->Write(state->status);
    writer->Write(state->duration);
    writer->Write(state->radius);
    writer->Write(state->priority);
    writer->Write(state->angle);
    FUN_140e8f180(&state->times[0], writer);
    FUN_140e8f180(&state->times[1], writer);
    FUN_140e8f180(&state->times[2], writer);
    FUN_140e8f180(&state->timers[0], writer);
    FUN_140e8f180(&state->timers[1], writer);
    FUN_140e8f180(&state->timers[2], writer);
    FUN_140e8f180(&state->timers[3], writer);
    FUN_140e8f180(&state->timers[4], writer);
    unsigned count = state->observations.base.size;
    FUN_140d09c70(writer, count);
    for (unsigned i = 0; i < count; ++i)
        FUN_14108c560(static_cast<Observation*>(state->observations.heap.data) + i, writer);
    Array* positions = &state->positions;
    count = positions ? state->positions.base.size : 0;
    FUN_140d09c70(writer, count);
    for (unsigned i = 0; i < count; ++i) {
        TimedPosition& item = static_cast<TimedPosition*>(state->positions.heap.data)[i];
        FUN_140390f00(&item.position, writer);
        FUN_140e8f180(&item.time, writer);
    }
    Array* targets = &state->targets;
    count = targets ? state->targets.base.size : 0;
    FUN_140d09c70(writer, count);
    for (unsigned i = 0; i < count; ++i)
        FUN_140d09a20(writer, static_cast<Target**>(state->targets.heap.data)[i]->id, false);
    writer->Write(state->enabled);
    FUN_140e8f060(&state->intervals[0], writer);
    FUN_140e8f060(&state->intervals[1], writer);
}
}   // namespace f4m_14108ec60
