// src/f4staging/f4blk_141080000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x14108c030
namespace f4m_14108c030 {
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

extern HashEntry* FUN_14108adf0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14108c030(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14108adf0(table, entries);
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
}   // namespace f4m_14108c030

// @f4 0x14108c180
namespace f4m_14108c180 {
struct HashMap_14108c180
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14108a700(HashMap_14108c180* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14108b9c0(HashMap_14108c180* map);

void FUN_14108c180(HashMap_14108c180* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14108a700(map, map->entries, keyHash, key, value, &result))
        FUN_14108b9c0(map);
}
}   // namespace f4m_14108c180

// @f4 0x14108c210
namespace f4m_14108c210 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0() throw();
    virtual void vf1();
    int m8;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

unsigned char FUN_14108a700(Object3*, void*, int, void*, void*, void*);
void FUN_14108b9c0(Object3*);
void FUN_141b10830(void*, void*, int);

void FUN_14108c210(Object2* apArg1, void* apArg2, Object* apArg3)
{
    void* tmp;
    int tmp2;
    int8_t tmp3;
    tmp = apArg3;
    if (0 != apArg3)
    {
        _InterlockedIncrement((long*)&apArg3->m8);
    }
    Object3* sub = (Object3*)&apArg1->m8;
    FUN_141b10830(&tmp2, apArg2, 0);
    int value2 = tmp2;
    if ((FUN_14108a700(sub, (&sub->m20)[0], tmp2, &apArg2, &tmp, &tmp3)) == 0)
    {
        do
        {
            FUN_14108b9c0(sub);
        } while ((FUN_14108a700(sub, sub->m20, value2, &apArg2, &tmp, &tmp3)) == 0);
    }
    if (0 != apArg3)
    {
        if (_InterlockedDecrement((long*)&apArg3->m8) == 0)
        {
            apArg3->vf1();
        }
    }
}
}   // namespace f4m_14108c210

// @f4 0x14108c3d0
namespace f4m_14108c3d0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14108c3d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14108c3d0

// @f4 0x14108c420
namespace f4m_14108c420 {
// A resource record held by pointer in the database.
struct ResEntry {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags0c;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* database, ResEntry* entry);

// When the record's 3-bit kind (bits 28-30 of flags0c) is 1 or 2, notify the
// database section at offset 0x100. Always reports success.
bool FUN_14108c420(void* unused, ResEntry** entryPtr)
{
    ResEntry* entry = *entryPtr;
    void* database = DAT_1458cd0a0;

    unsigned int kind = entry->flags0c & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u) {
        FUN_14000e040((char*)database + 0x100, entry);
        (void)entry->flags0c;
    }
    return true;
}
}   // namespace f4m_14108c420

// @f4 0x14108c4e0
namespace f4m_14108c4e0 {
void FUN_140390f00(void*, void*);
void FUN_140e8f180(void*, void*);

void FUN_14108c4e0(void* apArg1, void* apArg2)
{
    FUN_140390f00(apArg1, apArg2);
    FUN_140e8f180((uint8_t*)apArg1 + 0x18, apArg2);
}
}   // namespace f4m_14108c4e0

// @f4 0x14108c520
namespace f4m_14108c520 {
void FUN_140390fa0(void*, void*);
void FUN_140e8f200(void*, void*);

void FUN_14108c520(void* apArg1, void* apArg2)
{
    FUN_140390fa0(apArg1, apArg2);
    FUN_140e8f200((uint8_t*)apArg1 + 0x18, apArg2);
}
}   // namespace f4m_14108c520

// @f4 0x14108c630
namespace f4m_14108c630 {
uint64_t FUN_14001de60(uint64_t, uint64_t);
class DispatchInterface14108c630_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
class DispatchInterface14108c630_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_140e8f200(uint64_t, uint64_t);
uint64_t FUN_140390fa0(uint64_t, uint64_t);

uint64_t FUN_14108c630(uint64_t arg1, uint64_t arg2)
{
    FUN_14001de60(arg2, arg1);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface14108c630_21*>(arg2)->Invoke();
    if (static_cast<uint8_t>(callResult2) < 8) {
        const uint64_t callResult3 = FUN_140d06e20(arg2, arg1 + 0x20, 4, 4);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult4 = reinterpret_cast<DispatchInterface14108c630_4f*>(arg2)->Invoke();
        if (static_cast<uint8_t>(callResult4) < 8) {
            return callResult4;
        }
        const uint64_t callResult5 = FUN_140e8f200(arg1 + 0x24, arg2);
        return callResult5;
    }
    const uint64_t callResult3 = FUN_140390fa0(arg1 + 0x8, arg2);
    const uint64_t callResult4 = FUN_140d06e20(arg2, arg1 + 0x20, 4, 4);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface14108c630_4f*>(arg2)->Invoke();
    if (static_cast<uint8_t>(callResult5) < 8) {
        return callResult5;
    }
    const uint64_t callResult6 = FUN_140e8f200(arg1 + 0x24, arg2);
    return callResult6;
}
}   // namespace f4m_14108c630

// @f4 0x14108c6b0
namespace f4m_14108c6b0 {
class CombatController;

extern void FUN_141b10fd0(BSTArrayHeapAllocator* self);  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern void FUN_141b10d00(BSTArrayBase* self);           // BSTArrayBase::BSTArrayBase

template <class T>
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    HeapArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    float x, y, z;
};
extern NiPoint3 DAT_145c08da0;
extern float DAT_145ac7a08;

class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}
    float fTime;
};

class AITimer {
public:
    AITimer() : fStartTime(-FLT_MAX), fTimer(-FLT_MAX) {}
    void Start(float afTimer)
    {
        fStartTime = DAT_145ac7a08;
        fTimer = afTimer;
    }
    float fStartTime, fTimer;
};

namespace BSRandom {
float Float(float aMin, float aMax);
}

class CombatDialogueManager {
public:
    void SetDialogueTimer(CombatController* apCombatController, int aiDialogueType, int aiDialogueTopic, bool abResult, float afTime) const;
};
extern CombatDialogueManager* DAT_145a5c978;

extern SettingT<GameSettingCollection> fCombatConfidenceModifierMin;
extern SettingT<GameSettingCollection> fCombatConfidenceModifierMax;

enum ACTOR_LOS_LOCATION { ACTOR_LOS_LOCATION_NONE = 0 };
class CombatUnreachableTarget;
class CombatThreat;
class UnreachableLocation;

class CombatState {
public:
    CombatState(CombatController* apCombatController);

    HeapArray<CombatUnreachableTarget> UnreachableTargetArray;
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
    ACTOR_LOS_LOCATION eTargetLOSLocation;
    NiPoint3 TargetLastSeenLocation;
    NiPoint3 TargetLastVisibleLocation;
    AITimeStamp fTargetLastSeenTimeStamp;
    AITimeStamp fTargetLastDetectedTimeStamp;
    AITimeStamp fTargetLastObstructedTimeStamp;
    float fTargetVisibility;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastAttackedTimeStamp;
    AITimeStamp fLastDamagedTimeStamp;
    AITimeStamp fLastIncapacitatedTimeStamp;
    AITimeStamp fPathStartedTimeStamp;
    bool bInitializing;
    bool bFleeing;
    unsigned char cStartingConfidence;
    unsigned char cCurrentConfidence;
    float fThreatRatio;
    float fConfidenceModifier;
    float fContinuousDamageTaken;
    float fThreatScore;
    HeapArray<CombatThreat*> AnticipatedThreatArray;
    HeapArray<UnreachableLocation> UnreachableLocations;
    AITimer ThreatRatioUpdateTimer;
    AITimer ThreatUpdateTimer;
};

// src: PC_PDB_2019 0x14108c6b0
CombatState::CombatState(CombatController* apCombatController)
    : pCombatController(apCombatController),
      bTargetDetected(false),
      bTargetLost(true),
      bTargetKnown(false),
      bTargetSuspected(false),
      bTargetInvestigated(false),
      bTargetConfirmed(false),
      bTargetLOS(false),
      bTarget360LOS(false),
      bTargetObstructed(true),
      eTargetLOSLocation(ACTOR_LOS_LOCATION_NONE),
      TargetLastSeenLocation(DAT_145c08da0),
      TargetLastVisibleLocation(DAT_145c08da0),
      fTargetVisibility(1.0f),
      bInitializing(false),
      bFleeing(false),
      cStartingConfidence(0),
      cCurrentConfidence(0),
      fThreatRatio(100.0f),
      fConfidenceModifier(0.0f),
      fContinuousDamageTaken(0.0f),
      fThreatScore(0.0f)
{
    fConfidenceModifier = BSRandom::Float(fCombatConfidenceModifierMin.uValue.f, fCombatConfidenceModifierMax.uValue.f);
    ThreatUpdateTimer.Start(0.1f);
    DAT_145a5c978->SetDialogueTimer(apCombatController, 3, 34, false, -1.0f);
}
}   // namespace f4m_14108c6b0

// @f4 0x14108c860
namespace f4m_14108c860 {
void FUN_141090cf0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_14108c860(int64_t *arg1)
{
  if (arg1[0x13] != 0) {
    FUN_141b111f0((uint64_t)(arg1 + 0x13));
    *(uint32_t *)(arg1 + 0x15) = 0;
  }
  FUN_141b10fc0((uint64_t)(arg1 + 0x15));
  FUN_141b11250((uint64_t)(arg1 + 0x13));
  FUN_141090cf0((uint64_t)(arg1 + 0x10));
  if (*arg1 != 0) {
    FUN_141b111f0((uint64_t)(arg1));
    *(uint32_t *)(arg1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(arg1 + 2));
  FUN_141b11250((uint64_t)(arg1));
  return;
}
}   // namespace f4m_14108c860

// @f4 0x14108c8f0
namespace f4m_14108c8f0 {
struct FUN_14108c8f0_Array {
    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

void FUN_141b111f0(FUN_14108c8f0_Array* array);

// Frees the array storage when requested and resets the element count.
void FUN_14108c8f0(FUN_14108c8f0_Array* array, int unused, int release)
{
    if (release) {
        if (array->data) {
            FUN_141b111f0(array);
            array->size = 0;
        }
    }
}
}   // namespace f4m_14108c8f0

// @f4 0x14108ccd0
namespace f4m_14108ccd0 {
extern float DAT_145ac7a08;
extern float DAT_143726648;

struct Timer_14108ccd0
{
    void FUN_14108ccd0();
    void FUN_14108e230();

    char pad00[0xb0];
    float time;         // 0xb0
    float interval;     // 0xb4
};

void Timer_14108ccd0::FUN_14108ccd0()
{
    if (DAT_145ac7a08 - time >= interval)
    {
        FUN_14108e230();
        float nextInterval = DAT_143726648;
        float now = DAT_145ac7a08;
        time = now;
        interval = nextInterval;
    }
}
}   // namespace f4m_14108ccd0

// @f4 0x14108cd30
namespace f4m_14108cd30 {
extern float DAT_145ac7a08;
extern float DAT_1437263d8;

struct CombatTarget;
bool FUN_14089e270(CombatTarget* target);

struct CombatManager;
extern CombatManager* DAT_145a5c978;
void FUN_141022d00(CombatManager* manager, CombatTarget* target, uint32_t type, uint32_t flags, bool force, float delay);

struct CombatAlarm {
    void FUN_14108cd30();

    uint8_t unk00[0x18];
    CombatTarget* target;
    uint8_t unk20[0x38];
    uint32_t lastTime;
};

// Records the time and raises the alarm for a valid target.
void CombatAlarm::FUN_14108cd30() {
    float now = DAT_145ac7a08;
    lastTime = *reinterpret_cast<uint32_t*>(&now);
    if (FUN_14089e270(target)) {
        FUN_141022d00(DAT_145a5c978, target, 5, 0x40, false, DAT_1437263d8);
    }
}
}   // namespace f4m_14108cd30

// @f4 0x14108cda0
namespace f4m_14108cda0 {
struct FloatHolder_14108cda0 {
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
    float value;  
};

extern float DAT_145ac7a08;

void FUN_14108cda0(FloatHolder_14108cda0* holder)
{
    float temp = DAT_145ac7a08;
    *(int*)&holder->value = (int)*(int*)&temp;
}
}   // namespace f4m_14108cda0

// @f4 0x14108cdc0
namespace f4m_14108cdc0 {
// Does nothing (an empty override or callback).
void FUN_14108cdc0()
{
}
}   // namespace f4m_14108cdc0

// @f4 0x14108cdd0
namespace f4m_14108cdd0 {
struct FloatHolder {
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
    float value;  
};

extern float DAT_145ac7a08;

void FUN_14108cdd0(FloatHolder* holder)
{
    float temp = DAT_145ac7a08;
    *(int*)&holder->value = (int)*(int*)&temp;
}
}   // namespace f4m_14108cdd0

// @f4 0x14108cdf0
namespace f4m_14108cdf0 {
extern float DAT_145ac7a08;
extern const float DAT_14371cfd0;

struct Obj_14108cdf0 {
    char pad[0x5c];
    float lastTime;
    float other;
    char pad2[0x78 - 0x64];
    float accum;
    void FUN_14108cdf0(float unused, float delta);
};

union Bits_14108cdf0 { float f; uint32_t u; };
void Obj_14108cdf0::FUN_14108cdf0(float unused, float delta) {
    float t = DAT_145ac7a08 - lastTime;
    float base = t >= DAT_14371cfd0 ? 0.0f : accum;
    accum = base + delta;
    lastTime = DAT_145ac7a08;
    Bits_14108cdf0 b;
    b.f = delta > 0.0f ? DAT_145ac7a08 : other;
    *(uint32_t*)&other = b.u;
}
}   // namespace f4m_14108cdf0

// @f4 0x14108ce60
namespace f4m_14108ce60 {
// Does nothing (an empty override or callback).
void FUN_14108ce60()
{
}
}   // namespace f4m_14108ce60

// @f4 0x14108ce70
namespace f4m_14108ce70 {
extern float DAT_145ac7a08;     // current AI time

class AITimeStamp
{
public:
    AITimeStamp() : fStamp(DAT_145ac7a08) {}
    float fStamp;
};

class TESObjectREFR;
class DoorTeleportData;

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const T1& a, const T2& b) : first(a), second(b) {}
    T1 first;
    T2 second;
};

template <class T>
class CombatBlackboardKey
{
public:
    int id;
};

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& key, const T& value) throw();
};

class CombatController
{
public:
    bool FUN_14089e260() const throw();     // IsFleeing
    char pad[0x58];
    CombatBlackboard* pBlackboard;      // 0x58
};

struct TESForm_14108ce70
{
    char pad00[0x1a];
    uint8_t formType;                   // 0x1a
};

class TESBoundObject;

class TESObjectREFR
{
public:
    DoorTeleportData* FUN_14047fc20() const throw();    // GetTeleport
    char pad00[0xe0];
    TESForm_14108ce70* pBaseForm;       // 0xe0
};

typedef BSTTuple<TESObjectREFR*, AITimeStamp> RefStamp;
extern CombatBlackboardKey<RefStamp> DAT_145ad94e0;

class CombatState
{
public:
    void ActivatedReference(TESObjectREFR* apRef, TESBoundObject*, int, bool);

    char pad00[0x18];
    CombatController* pCombatController;    // 0x18
};

// src: PC_PDB_2019 0x14108ce70
void CombatState::ActivatedReference(TESObjectREFR* apRef, TESBoundObject*, int, bool)
{
    if (pCombatController->FUN_14089e260() && apRef->pBaseForm->formType == 0x20 && apRef->FUN_14047fc20())
    {
        CombatBlackboard* bb = pCombatController->pBlackboard;
        bb->Set<RefStamp>(DAT_145ad94e0, RefStamp(apRef, AITimeStamp()));
    }
}
}   // namespace f4m_14108ce70

// @f4 0x14108cef0
namespace f4m_14108cef0 {
extern float DAT_145ac7a08;
extern float DAT_1437249f8;

// src: symbol map
class AITimeStamp
{
public:
    AITimeStamp() : fTime(DAT_145ac7a08) {}

    float fTime;
};

// src: symbol map
class AITimer
{
public:
    AITimer() : fStart(DAT_145ac7a08), fDuration(DAT_1437249f8) {}

    float fStart;
    float fDuration;
};

// src: symbol map
template <class T>
class CombatBlackboardKey;

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& aKey, const T& aValue);

    template <class T>
    void SetValue(const CombatBlackboardKey<T>& aKey, T aValue)
    {
        Set(aKey, aValue);
    }
};

extern CombatBlackboardKey<AITimeStamp> DAT_145ad8560;
extern CombatBlackboardKey<AITimer> DAT_145ad8b18;

class CombatController
{
public:
    CombatBlackboard* GetBlackboard() const { return pBlackboard; }

    char pad00[0x58];
    CombatBlackboard* pBlackboard;
};

// src: PC_PDB_2019 CombatState
class CombatState
{
public:
    void Disarmed();

    char pad00[0x18];
    CombatController* pCombatController;
};

// src: PC_PDB_2019 0x14108cef0
void CombatState::Disarmed()
{
    pCombatController->GetBlackboard()->SetValue(DAT_145ad8560, AITimeStamp());
    pCombatController->GetBlackboard()->Set(DAT_145ad8b18, AITimer());
}
}   // namespace f4m_14108cef0
