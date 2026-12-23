// src/f4staging/f4blk_141020000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <float.h>
#include "NiPoint3.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141024100
namespace f4m_141024100 {
class Actor;
class CombatGroup;

template <unsigned int Size, unsigned int Bits>
struct BSUntypedPointerHandle
{
};

template <class T, class H>
class BSPointerHandle
{
public:
    unsigned int uiHandle;   // index into the pointer handle table
};

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();
};

template <class T>
class CombatFlagsT
{
public:
    T iFlags;
};

void FUN_14001de60(BGSLoadGameBuffer * apBuffer, void * apHandle);
void FUN_140d06e20(BGSLoadGameBuffer * apBuffer, void * apData, unsigned int uiSize, unsigned int uiAlignment);
void FUN_1408ab020(void * apFlags, BGSLoadGameBuffer * apBuffer);

// src: PDB 1.10.155
class CombatActor
{
public:
    void FUN_141024100(BGSLoadGameBuffer * apLoadGameBuffer, CombatGroup * apGroup);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int> Flags;
};

// src: PDB 1.10.155 - CombatActor::LoadGame
void CombatActor::FUN_141024100(BGSLoadGameBuffer * apLoadGameBuffer, CombatGroup * apGroup)
{
    FUN_14001de60(apLoadGameBuffer, &hActor);
    FUN_140d06e20(apLoadGameBuffer, &fWeightedDPS, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &fCombatStrength, 4, 4);
    if (apLoadGameBuffer->GetVersion() >= 0x12u)
        FUN_1408ab020(&Flags, apLoadGameBuffer);
}
}   // namespace f4m_141024100

// @f4 0x141024170
namespace f4m_141024170 {
// src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    float x;
    float y;
    float z;
};
// NiPoint3::ZERO.  src: modding community (Gamebryo)
extern const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 (class names)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
};
class Actor;
class HandleManager;
// A handle to a reference.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : iHandle(0) {}
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        iHandle = other.iHandle;
        return *this;
    }
    uint32_t iHandle;
};
// The empty handle.  src: reasoned
extern const BSPointerHandle<Actor> DAT_1438cce04;
// The handle table's interface for one type.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound name)
    static BSPointerHandle<T> CreateHandle(T* apObject);
};
// The count part of a reference's handle count.  src: reasoned
class BSHandleRefObject {
public:
    uint8_t pad00[0x8];
    uint32_t uiRefCountAndHandle;
};
// A reference that is an actor.  src: PC_PDB_2019 (class name); layout src: reasoned
class Actor {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject kHandleRef;
};
// Gives a handle to an actor, or the empty handle for an actor no handle is held to.  src: reasoned
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && (apActor->kHandleRef.uiRefCountAndHandle & 0x3ff) == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

// src: PC_PDB_2019 (bound name)
extern SettingT<GameSettingCollection> fCombatStealthPointMax;

// A place in the world: a position and the space it is in.  src: PC_PDB_2019 (class name); layout src: reasoned
class BGSWorldLocation {
public:
    BGSWorldLocation()
    {
        kLocation = DAT_145c08da0;
        pSpace = 0;
    }
    NiPoint3 kLocation;
    float fPad0C;
    void* pSpace;
};
// A time in the AI's clock.  src: PC_PDB_2019 (class name); layout src: reasoned
class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}
    float fTime;
};
// How well each side detects the other.  src: PC_PDB_2019 (class name); layout src: reasoned
class DetectionLevels {
public:
    DetectionLevels() : sDetectionLevel(-1000), sDetectedLevel(-1000) {}
    int16_t sDetectionLevel;
    int16_t sDetectedLevel;
};

// One actor in a combat.  src: PC_PDB_2019 (class name); layout src: reasoned
class CombatActor {
public:
    CombatActor(Actor* apActor) : fValue04(-1.0f), fValue08(-1.0f), uiValue0C(0)
    {
        hActor = GetActorHandle(apActor);
    }
    BSPointerHandle<Actor> hActor;               // +00
    float fValue04;                              // +04
    float fValue08;                              // +08
    uint32_t uiValue0C;                          // +0C
};

// An actor a combat group fights.  src: PC_PDB_2019 (class and field names, field types)
class CombatTarget : public CombatActor {
public:
    // src: PC_PDB_2019 (bound name)
    CombatTarget(Actor* apActor);

    DetectionLevels DetectionLevel;              // +10
    float fStealthPoints;                        // +14
    BGSWorldLocation LastKnownLocation;          // +18
    BGSWorldLocation LastDetectedLocation;       // +30
    BGSWorldLocation LastSeenLocation;           // +48
    BGSWorldLocation LastVisibleLocation;        // +60
    BGSWorldLocation LastAttackLocation;         // +78
    BGSWorldLocation LastDetectedEventLocation;  // +90
    AITimeStamp fLastSeenTimeStamp;              // +A8
    AITimeStamp fLastDetectedTimeStamp;          // +AC
    AITimeStamp fLastKnownTimeStamp;             // +B0
    AITimeStamp fLastAttackTimeStamp;            // +B4
    AITimeStamp fLastDetectedEventTimeStamp;     // +B8
    AITimeStamp fSuspectedTimeStamp;             // +BC
    AITimeStamp fLostTimeStamp;                  // +C0
    BSPointerHandle<Actor> hDetectingMember;     // +C4
    uint16_t usAttackerCount;                    // +C8
};

// Builds a combat target for an actor: full stealth points, no known places or times.
// The member constructors set the places, times and detection levels.
// src: PC_PDB_2019 0x141024170
CombatTarget::CombatTarget(Actor* apActor) :
    CombatActor(apActor),
    fStealthPoints(fCombatStealthPointMax.uValue.f - 1.0f),
    usAttackerCount(0)
{
}
}   // namespace f4m_141024170

// @f4 0x141024350
namespace f4m_141024350 {
struct NiPoint3 {
    float x, y, z;
    void operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }
};

class TESForm;
struct BGSWorldLocation {
    NiPoint3 position;
    TESForm* cellOrWorldSpace;
};

struct AITimeStamp {
    float time;
    bool IsNewerThan(const AITimeStamp& previous) const { return time > previous.time; }
};

struct DetectionLevels {
    int16_t current, previous;
};
bool FUN_140f5f440(DetectionLevels*, DetectionLevels);

static inline float Higher(float current, float update)
{
    return current > update ? current : update;
}

class CombatTarget {
public:
    uint32_t targetHandle;
    float level, stealthPoints;
    uint32_t state;
    DetectionLevels detection;
    float minimumValue;
    BGSWorldLocation lastKnown, location30, location48, location60, location78, location90;
    AITimeStamp pairedLocationTime, location30Time, lastKnownTime, location78Time, location90Time;
    AITimeStamp timeBC, timeC0;
    uint32_t attackedMember;
    uint16_t attackerCount, flags;

    void Merge(const CombatTarget& incoming);
};

// src: CombatGroup caller resolves the target's actor handle before merging records.
// CommonLib's CombatTarget and BGSWorldLocation names describe the corresponding record types.
void CombatTarget::Merge(const CombatTarget& incoming)
{
    level = Higher(level, incoming.level);
    stealthPoints = Higher(stealthPoints, incoming.stealthPoints);
    FUN_140f5f440(&detection, incoming.detection);
    if (!(incoming.minimumValue >= minimumValue))
        minimumValue = incoming.minimumValue;

    if (incoming.location30Time.IsNewerThan(location30Time)) {
        location30Time = incoming.location30Time;
        location30 = incoming.location30;
    }
    if (incoming.pairedLocationTime.IsNewerThan(pairedLocationTime)) {
        pairedLocationTime = incoming.pairedLocationTime;
        location48 = incoming.location48;
        location60 = incoming.location60;
    }
    if (incoming.lastKnownTime.IsNewerThan(lastKnownTime)) {
        lastKnownTime = incoming.lastKnownTime;
        lastKnown = incoming.lastKnown;
    }
    if (incoming.timeBC.IsNewerThan(timeBC))
        timeBC = incoming.timeBC;
    if (incoming.timeC0.IsNewerThan(timeC0))
        timeC0 = incoming.timeC0;
    if (incoming.location78Time.IsNewerThan(location78Time)) {
        location78Time = incoming.location78Time;
        location78 = incoming.location78;
    }
    if (incoming.location90Time.IsNewerThan(location90Time)) {
        location90Time = incoming.location90Time;
        location90 = incoming.location90;
    }
    attackerCount += incoming.attackerCount;
    state = incoming.state;
}
}   // namespace f4m_141024350

// @f4 0x141024560
namespace f4m_141024560 {
extern float DAT_145ac7a08;

struct AITimer
{
    float fTime;
};

class CombatTarget
{
public:
    void SetSuspected(bool abValue);

    char pad0[0xc];
    uint32_t flagsLow : 20;
    uint32_t bSuspected : 1;
    uint32_t flagsHigh : 11;
    char pad10[0xbc - 0x10];
    AITimer suspectedTimer;

    bool IsSuspected() const { return bSuspected ? true : false; }
};

// src: PC_PDB_2019 0x141024560
void CombatTarget::SetSuspected(bool abValue)
{
    if (IsSuspected() != abValue)
    {
        if (abValue)
        {
            bSuspected = 1;
            AITimer t; t.fTime = DAT_145ac7a08;
            suspectedTimer = t;
        }
        else
        {
            bSuspected = 0;
            AITimer t; t.fTime = -3.402823466e+38F;
            suspectedTimer = t;
        }
    }
}
}   // namespace f4m_141024560

// @f4 0x1410245c0
namespace f4m_1410245c0 {
class Actor;
class TESForm;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
};

template <class T> class CombatFlagsT {
public:
    bool IsSet(T flag) const { return (bits & flag) != 0; }
    void Set(T flag, bool enabled) {
        if (enabled)
            bits |= flag;
        else
            bits &= ~flag;
    }
private:
    T bits;
};

class CombatActor {
protected:
    BSPointerHandle<Actor> actorHandle;
    float damagePerSecond;
    float combatStrength;
    CombatFlagsT<int> flags;
};

class DetectionLevels {
    int16_t levels[2];
};

class BGSWorldLocation {
    NiPoint3 position;
    TESForm* space;
};

extern "C" float DAT_145ac7a08; // Current AI time, also used by GetTargetLastDetectedEventLocation.
class AITimeStamp {
public:
    explicit AITimeStamp(float value) : time(value) {}
private:
    float time;
};

class CombatTarget : public CombatActor {
public:
    void SetLost(bool lost);
private:
    enum { kKnown = 1 << 16, kLost = 1 << 17 };
    DetectionLevels detectionLevels;
    float stealthPoints;
    BGSWorldLocation lastKnownLocation;
    BGSWorldLocation lastDetectedLocation;
    BGSWorldLocation lastSeenLocation;
    BGSWorldLocation lastVisibleLocation;
    BGSWorldLocation lastAttackLocation;
    BGSWorldLocation lastDetectedEventLocation;
    AITimeStamp lastVisibleTime;
    AITimeStamp lastDetectedTime;
    AITimeStamp lastKnownTime;
    AITimeStamp lastAttackTime;
    AITimeStamp lastDetectedEventTime;
    AITimeStamp lastSuspectedTime;
    AITimeStamp lastLostTime;
    BSPointerHandle<Actor> detectingActor;
    uint16_t attackerCount;
};

// src: PC_PDB_2019 0x1410245c0
void CombatTarget::SetLost(bool lost)
{
    if (flags.IsSet(kLost) != lost) {
        flags.Set(kLost, lost);
        lastLostTime = AITimeStamp(lost ? DAT_145ac7a08 : -FLT_MAX);
        flags.Set(kKnown, lost ? false : flags.IsSet(kKnown));
    }
}
}   // namespace f4m_1410245c0

// @f4 0x141024640
namespace f4m_141024640 {
// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

class CombatGroup;

// src: PC_PDB_2019 (CombatActor)
class CombatActor
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup* apGroup) const;

    uint8_t pad00[0x10];
};

// src: PC_PDB_2019 (DetectionLevels)
class DetectionLevels
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiLevels;
};

// src: PC_PDB_2019 (BGSWorldLocation)
class BGSWorldLocation
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTime;
};

// src: PC_PDB_2019 (CombatTarget)
class CombatTarget : public CombatActor
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup* apGroup) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefCount();
    }

    DetectionLevels DetectionLevel;                 // 10
    float fStealthPoints;                           // 14
    BGSWorldLocation LastKnownLocation;             // 18
    BGSWorldLocation LastDetectedLocation;          // 30
    BGSWorldLocation LastSeenLocation;              // 48
    BGSWorldLocation LastVisibleLocation;           // 60
    BGSWorldLocation LastAttackLocation;            // 78
    BGSWorldLocation LastDetectedEventLocation;     // 90
    AITimeStamp fLastSeenTimeStamp;                 // a8
    AITimeStamp fLastDetectedTimeStamp;             // ac
    AITimeStamp fLastKnownTimeStamp;                // b0
    AITimeStamp fLastAttackTimeStamp;               // b4
    AITimeStamp fLastDetectedEventTimeStamp;        // b8
    AITimeStamp fSuspectedTimeStamp;                // bc
    AITimeStamp fLostTimeStamp;                     // c0
    ActorHandle hDetectingMember;                   // c4
    uint16_t usAttackerCount;                       // c8
};

// src: PC_PDB_2019 0x141024640
void CombatTarget::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup* apGroup) const
{
    CombatActor::SaveGame(apSaveGameBuffer, apGroup);
    DetectionLevel.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fStealthPoints);
    apSaveGameBuffer->Write(usAttackerCount);
    SaveActor(apSaveGameBuffer, hDetectingMember);
    LastKnownLocation.SaveGame(apSaveGameBuffer);
    LastDetectedLocation.SaveGame(apSaveGameBuffer);
    LastSeenLocation.SaveGame(apSaveGameBuffer);
    LastVisibleLocation.SaveGame(apSaveGameBuffer);
    LastAttackLocation.SaveGame(apSaveGameBuffer);
    LastDetectedEventLocation.SaveGame(apSaveGameBuffer);
    fLastDetectedTimeStamp.SaveGame(apSaveGameBuffer);
    fLastKnownTimeStamp.SaveGame(apSaveGameBuffer);
    fLastSeenTimeStamp.SaveGame(apSaveGameBuffer);
    fLostTimeStamp.SaveGame(apSaveGameBuffer);
    fLastAttackTimeStamp.SaveGame(apSaveGameBuffer);
    fLastDetectedEventTimeStamp.SaveGame(apSaveGameBuffer);
    fSuspectedTimeStamp.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_141024640

// @f4 0x1410247e0
namespace f4m_1410247e0 {
// The save-game load buffer exposes its revision through its virtual table.
class BGSLoadGameBuffer
{
public:
    virtual void FirstVirtual();
    virtual unsigned char GetVersion();
};

class CombatGroup;

struct BGSWorldLocation
{
    unsigned char data[24];
};

struct AITimeStamp
{
    float value;
};

struct DetectionLevels
{
    unsigned int value;
};

struct CombatTarget                            // src: PC_PDB_2019 0x1410247e0
{
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer, CombatGroup* apGroup);

    // CombatActor base
    unsigned int hActor;                       // 0x00
    float fWeightedDPS;                        // 0x04
    float fCombatStrength;                     // 0x08
    unsigned int Flags;                        // 0x0c
    DetectionLevels DetectionLevel;            // 0x10
    float fStealthPoints;                      // 0x14
    BGSWorldLocation LastKnownLocation;        // 0x18
    BGSWorldLocation LastDetectedLocation;     // 0x30
    BGSWorldLocation LastSeenLocation;         // 0x48
    BGSWorldLocation LastVisibleLocation;      // 0x60
    BGSWorldLocation LastAttackLocation;       // 0x78
    BGSWorldLocation LastDetectedEventLocation; // 0x90
    AITimeStamp fLastSeenTimeStamp;            // 0xa8
    AITimeStamp fLastDetectedTimeStamp;        // 0xac
    AITimeStamp fLastKnownTimeStamp;           // 0xb0
    AITimeStamp fLastAttackTimeStamp;          // 0xb4
    AITimeStamp fLastDetectedEventTimeStamp;   // 0xb8
    AITimeStamp fSuspectedTimeStamp;           // 0xbc
    AITimeStamp fLostTimeStamp;                // 0xc0
    unsigned int hDetectingMember;             // 0xc4
    unsigned short usAttackerCount;            // 0xc8
};

extern "C" {
void FUN_14001de60(void* aBuffer, void* aHandle);
void FUN_140d06e20(void* aBuffer, void* aData, unsigned int aFirst, unsigned int aSecond);
void FUN_1408ab020(void* aFlags, void* aBuffer);
void FUN_140f5f520(void* aDetection, void* aBuffer);
void FUN_1408ab000(void* aFlags, void* aBuffer);
void FUN_140390fa0(void* aLocation, void* aBuffer);
void FUN_140e8f200(void* aStamp, void* aBuffer);
}

void CombatTarget::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer, CombatGroup* apGroup) // src: PC_PDB_2019 0x1410247e0
{
    FUN_14001de60(apLoadGameBuffer, &hActor);
    FUN_140d06e20(apLoadGameBuffer, &fWeightedDPS, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &fCombatStrength, 4, 4);
    if (apLoadGameBuffer->GetVersion() >= 0x12)
        FUN_1408ab020(&Flags, apLoadGameBuffer);
    FUN_140f5f520(&DetectionLevel, apLoadGameBuffer);
    FUN_140d06e20(apLoadGameBuffer, &fStealthPoints, 4, 4);
    FUN_140d06e20(apLoadGameBuffer, &usAttackerCount, 2, 2);
    if (apLoadGameBuffer->GetVersion() < 0x12)
    {
        short tempFlags = 0;
        FUN_1408ab000(&tempFlags, apLoadGameBuffer);
        Flags |= tempFlags << 16;
    }
    FUN_14001de60(apLoadGameBuffer, &hDetectingMember);
    FUN_140390fa0(&LastKnownLocation, apLoadGameBuffer);
    FUN_140390fa0(&LastDetectedLocation, apLoadGameBuffer);
    FUN_140390fa0(&LastSeenLocation, apLoadGameBuffer);
    FUN_140390fa0(&LastVisibleLocation, apLoadGameBuffer);
    FUN_140390fa0(&LastAttackLocation, apLoadGameBuffer);
    FUN_140390fa0(&LastDetectedEventLocation, apLoadGameBuffer);
    FUN_140e8f200(&fLastDetectedTimeStamp, apLoadGameBuffer);
    FUN_140e8f200(&fLastKnownTimeStamp, apLoadGameBuffer);
    FUN_140e8f200(&fLastSeenTimeStamp, apLoadGameBuffer);
    FUN_140e8f200(&fLostTimeStamp, apLoadGameBuffer);
    FUN_140e8f200(&fLastAttackTimeStamp, apLoadGameBuffer);
    FUN_140e8f200(&fLastDetectedEventTimeStamp, apLoadGameBuffer);
    FUN_140e8f200(&fSuspectedTimeStamp, apLoadGameBuffer);
}
}   // namespace f4m_1410247e0

// @f4 0x141024980
namespace f4m_141024980 {
// addr: 0x141024980
// src: public symbol PC_PDB_2019 0x141024980
// CombatMember::MergeData(arCombatMember)

class NiRefObject_141024980 {
public:
    virtual ~NiRefObject_141024980();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class CombatMember_141024980 {
public:
    float f0;
    float fA;
    float fB;
    uint32_t f3;
    NiRefObject_141024980* spCluster;
};

void FUN_141024980(CombatMember_141024980* self, CombatMember_141024980* op) {
    CombatMember_141024980& o = *op;
    float a = o.fA;
    self->fA = self->fA > a ? self->fA : a;
    float b = o.fB;
    self->fB = self->fB > b ? self->fB : b;
    NiRefObject_141024980* old = self->spCluster;
    NiRefObject_141024980* nw = o.spCluster;
    if (old != nw) {
        if (nw) _InterlockedIncrement(&nw->m_uiRefCount);
        self->spCluster = nw;
        if (old) {
            long count = _InterlockedDecrement(&old->m_uiRefCount);
            if (count == 0)
                old->DeleteThis();
        }
    }
    self->f3 = o.f3;
}
}   // namespace f4m_141024980

// @f4 0x141024a20
namespace f4m_141024a20 {
extern "C" {
    void FUN_141024020(void* param);
    void FUN_14108bbf0(void* param1, void* param2);
}

void FUN_141024a20(void* param_rcx, void* param_rdx) {
    FUN_141024020(param_rcx);
    void* arg_rdx = *(void**)((uint8_t*)param_rcx + 0x10);
    FUN_14108bbf0(param_rdx, arg_rdx);
}
}   // namespace f4m_141024a20

// @f4 0x141024a60
namespace f4m_141024a60 {
// The base of intrusively reference-counted scene objects.  src: modding community
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// A counted reference to a scene object.  src: modding community
template <class Type>
class NiPointer {
public:
    NiPointer& operator=(Type* newObject)
    {
        Type* oldObject = object;
        if (oldObject != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (oldObject) {
                oldObject->DecRefCount();
            }
        }
        return *this;
    }

    Type* object;
};

// A saved game being read.
class LoadBuffer {
public:
    virtual void Unknown0();
    virtual uint8_t GetVersion();
};

void FUN_140d06e20(LoadBuffer* buffer, void* data, uint32_t size, uint32_t savedSize);

// Reads one plain value from the save.
template <class Type>
inline void LoadValue(LoadBuffer* buffer, Type& value)
{
    FUN_140d06e20(buffer, &value, sizeof(Type), sizeof(Type));
}

// A handle to a reference.
struct ReferenceHandle {
    uint32_t value;
};

void FUN_14001de60(LoadBuffer* buffer, ReferenceHandle* handle);

// A set of flags with its own way of loading.
struct SavedFlags {
    void FUN_1408ab020(LoadBuffer* buffer);

    uint32_t value;
};

NiRefObject* FUN_14108b190(LoadBuffer* buffer);

struct CombatRecord {
    void FUN_141024a60(LoadBuffer* buffer);

    ReferenceHandle target;
    uint32_t unk04;
    uint32_t unk08;
    SavedFlags flags;
    NiPointer<NiRefObject> object;
};

// Reads the record from a save. Saves from version 0x12 on store the flags before the object; older ones store a
// second flag word after it, which goes into the upper half.
void CombatRecord::FUN_141024a60(LoadBuffer* buffer)
{
    FUN_14001de60(buffer, &target);
    LoadValue(buffer, unk04);
    LoadValue(buffer, unk08);
    if (buffer->GetVersion() >= 0x12) {
        flags.FUN_1408ab020(buffer);
    }
    object = FUN_14108b190(buffer);
    if (buffer->GetVersion() < 0x12) {
        SavedFlags oldFlags;
        oldFlags.value = 0;
        oldFlags.FUN_1408ab020(buffer);
        flags.value |= oldFlags.value << 16;
    }
}
}   // namespace f4m_141024a60

// @f4 0x141024b30
namespace f4m_141024b30 {
extern "C" {
    extern void* DAT_1437b83e8[];
}

float FUN_141024b30(void* obj) {
    struct Source {
        uint8_t unk00[0x1c];
        int32_t index;
    };
    Source* src = (Source*)obj;
    int32_t idx = src->index;
    void* ptr = DAT_1437b83e8[idx];
    struct Target {
        uint64_t unk00;
        float val;
    };
    Target* target = (Target*)ptr;
    return target->val;
}
}   // namespace f4m_141024b30

// @f4 0x141024b50
namespace f4m_141024b50 {
extern float DAT_142c4b1f4;
extern float DAT_142c4b1f0;
extern float DAT_142c48d68;
extern float DAT_145ac7a08;
extern unsigned char DAT_1437b83e8[];

float FUN_141024b50(uint64_t arg1)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x20);
    const float value2 = DAT_142c4b1f4;
    if (!(!(value1 > value2))) {
        const float value3 = DAT_142c48d68;
        if (!(value1 >= value3)) {
            const int32_t value4 = *reinterpret_cast<const int32_t*>(arg1 + 0x1c);
            const float value5 = DAT_145ac7a08;
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DAT_1437b83e8) + (static_cast<uint64_t>(static_cast<int64_t>(value4)) * 8));
            const float value7 = *reinterpret_cast<const float*>(value6 + 0x8);
            return (value7 - (value5 - value1));
        }
        const float value4 = DAT_142c4b1f0;
        return value4;
    }
    const float value3 = DAT_142c4b1f0;
    return value3;
}
}   // namespace f4m_141024b50

// @f4 0x141024d30
namespace f4m_141024d30 {
struct Object;

struct Member18_Object
{
	char data[0x4];
};

struct Member1c_Object
{
	char data[0x4];
};

struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Member1c_Object k1c;
	Member20_Object k20;
	Member24_Object k24;
	Member28_Object k28;
};

void FUN_14001de60(unsigned __int64, void*);
void FUN_140390fa0(Object*, unsigned __int64);
void FUN_140e8f200(void*, unsigned __int64);
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);
void FUN_1408ab020(void*, unsigned __int64);

void FUN_141024d30(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14001de60(auiArg1, &apThis->k18);
	FUN_140390fa0(apThis, auiArg1);
	FUN_140e8f200(&apThis->k20, auiArg1);
	FUN_140d06e20(auiArg1, &apThis->k1c, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k24, 4, 4);
	FUN_1408ab020(&apThis->k28, auiArg1);
}
}   // namespace f4m_141024d30

// @f4 0x141024db0
namespace f4m_141024db0 {
extern void *DAT_1437b8408[];

int FUN_141024db0(void *, float value) {
  int remaining = 3;
  __int64 cursor = reinterpret_cast<__int64>(&DAT_1437b8408[3]);
  __int64 end = reinterpret_cast<__int64>(&DAT_1437b8408[0]);
  int result = 0;
  do {
    const char *object = *reinterpret_cast<const char *const *>(cursor);
    if (value >= *reinterpret_cast<const float *>(object + 8)) {
      result = remaining;
      break;
    }
    cursor -= 8;
    --remaining;
  } while (cursor > end);
  return result;
}
}   // namespace f4m_141024db0

// @f4 0x141024df0
namespace f4m_141024df0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8AndA(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint16_t*>(fields + 8) = 0;
    fields[10] = 0;
    return fields;
}
}   // namespace f4m_141024df0

// @f4 0x141024e10
namespace f4m_141024e10 {
extern uint32_t DAT_1438cce04;

struct RefObj {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t flags;
};

struct IdResult {
    uint32_t first;
    uint32_t second;
    uint16_t third;
    uint8_t fourth;
    IdResult() : first(0), second(0), third(0), fourth(0) {}
};

struct IdValue {
    uint32_t id;
};

void FUN_14000a8a0(IdValue* out, RefObj* obj);

IdResult* FUN_141024e10(IdResult* out, RefObj* a, RefObj* b)
{
    out->first = 0;
    out->second = 0;
    out->third = 0;
    out->fourth = 0;
    uint32_t x;
    if (a && (a->flags & 0x3ff) == 0) {
        x = DAT_1438cce04;
    } else {
        IdValue v;
        FUN_14000a8a0(&v, a);
        x = v.id;
    }
    out->first = x;
    if (b && (b->flags & 0x3ff) == 0) {
        out->second = DAT_1438cce04;
    } else {
        IdValue v;
        FUN_14000a8a0(&v, b);
        out->second = v.id;
    }
    return out;
}
}   // namespace f4m_141024e10

// @f4 0x141024ea0
namespace f4m_141024ea0 {
struct RefCounted {
    void** vtable;
    long refCount;
};

void* FUN_140023740(__int64, __int64);
__declspec(noalias) int FUN_141027800(__int64, __int64, __int64, __int64);

int FUN_141024ea0(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 unused;
        __int64 second;
    } locals;
    int value;
    unsigned int value2;
    __int64 value3;
    __int64 value4;
    int value5;
    unsigned int value6;
    __int64 value7;
    __int64 value8;
    int value9;
    __int64 ptr;
    __int64 ptr2;
    __int64 value10;
    value = 0;
    if (*(__int64*)((char*)obj + 0x10) != 0) {
        value2 = *(int*)((char*)obj2 + 0x10);
        value3 = (__int64)&value5;
        value4 = (__int64)&locals;
        (&locals.first)[0] = 0;
        value5 = value2;
        FUN_140023740(value3, value4);
        auto t3 = (char*)obj2;
        value6 = *(int*)(t3 + 0x14);
        auto* fieldPtr1 = &locals.second;
        value7 = (__int64)fieldPtr1;
        value8 = (__int64)&value9;
        value9 = value6;
        locals.second = 0;
        FUN_140023740(value8, value7);
        ptr = (&locals.first)[0];
        ptr2 = locals.second;
        if (ptr != 0) {
            if (ptr2 == 0) goto done;
            value10 = (&*(__int64*)((char*)obj2 + 0x28))[0];
            if (value10 != 0) {
                auto t2 = (char*)obj;
                value = FUN_141027800(*(__int64*)(t2 + 0x10), ptr, ptr2, value10);
            }
        }
        if (ptr2 != 0) {
            RefCounted* ref2 = (RefCounted*)(ptr2 + 32);
            if ((_InterlockedDecrement(&ref2->refCount) & 0x3ff) == 0) {
                ((void (*)(RefCounted*))ref2->vtable[1])(ref2);
            }
            ptr = locals.first;
        }
        done:
        if (ptr != 0) {
            RefCounted* ref = (RefCounted*)(ptr + 32);
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0) {
                ((void (*)(RefCounted*))ref->vtable[1])(ref);
            }
        }
    }
    return value;
}
}   // namespace f4m_141024ea0

// @f4 0x141024fb0
namespace f4m_141024fb0 {
struct Self141024fb0 {
    void* f000; void* f008;
    void* value;
};

// src: reasoned - field accessor at offset 0x10
void FUN_141024fb0(Self141024fb0* self)
{
    self->value = nullptr;
}
}   // namespace f4m_141024fb0
