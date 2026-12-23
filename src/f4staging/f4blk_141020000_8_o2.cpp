// src/f4staging/f4blk_141020000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"

// @f4 0x1410283a0
namespace f4m_1410283a0 {
extern "C" void* FUN_140d89690(void* self, void* out);
extern "C" void* FUN_14102b780(void* self, void* key);

extern "C" bool FUN_1410283a0(void* self, void* arg)
{
    bool result = true;
    if (arg != nullptr) {
        void* key;
        void* entry = FUN_140d89690(arg, &key);
        void* found = FUN_14102b780(self, entry);
        if (found != nullptr) {
            result = ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(found) + 0xC) >> 0x11) & 1) != 0;
        }
    }
    return result;
}
}   // namespace f4m_1410283a0

// @f4 0x1410283f0
namespace f4m_1410283f0 {
struct Entry_1410283f0
{
    uint8_t unk00[0xe];
    uint8_t enabled : 1; // 0x0e bit 0
    uint8_t unk0E_1 : 7;

    bool IsEnabled() const { return enabled ? true : false; }
};

struct Key_1410283f0
{
    void* value;
};

struct Object_1410283f0;
void*            FUN_140d89690(void* source, Key_1410283f0* key);
Entry_1410283f0* FUN_14102b780(Object_1410283f0* object, void* key);

struct Object_1410283f0
{
    bool FUN_1410283f0(void* source);
};

bool Object_1410283f0::FUN_1410283f0(void* source)
{
    if (source)
    {
        Key_1410283f0 key;
        Entry_1410283f0* entry = FUN_14102b780(this, FUN_140d89690(source, &key));
        if (entry)
        {
            return entry->IsEnabled();
        }
    }
    return false;
}
}   // namespace f4m_1410283f0

// @f4 0x141028440
namespace f4m_141028440 {
// BSReadWriteLock (write side used here).
struct BSReadWriteLock_141028440
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Holds the write lock for its scope.
struct BSAutoWriteLock_141028440
{
    explicit BSAutoWriteLock_141028440(BSReadWriteLock_141028440* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_141028440() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_141028440* lock;
};

struct Entry_141028440
{
    char pad00[0xc];
    uint32_t flags;                   // 0xc
};

struct Key_141028440;

Key_141028440* FUN_140d89690(void* source, void* scratch) throw();

class Registry_141028440
{
public:
    bool FUN_141028440(void* source);
    Entry_141028440* FUN_14102b780(Key_141028440* key) throw();

    char pad00[0x120];
    BSReadWriteLock_141028440 lock;   // 0x120
};

// Looks the source up under the write lock; returns bit 20 of the entry's flags.
bool Registry_141028440::FUN_141028440(void* source)
{
    BSAutoWriteLock_141028440 guard(&lock);
    bool result;
    if (source)
    {
        void* scratch;
        Entry_141028440* entry = FUN_14102b780(FUN_140d89690(source, &scratch));
        if (entry)
            result = (entry->flags >> 20) & 1;
        else
            result = false;
    }
    else
        result = false;
    return result;
}
}   // namespace f4m_141028440

// @f4 0x1410284c0
namespace f4m_1410284c0 {
// The looked-up object; the tested bit is at +0xc.  src: reasoned name
struct LookupResult {
    char pad00[0x0c];   // +0x00
    uint32_t flags0c;   // +0x0c
};

// Reads the id stored in the argument object.  src: reasoned name
extern "C" uint32_t* FUN_140d89690(void* object, uint32_t* id);

// Resolves an id through the owner.  src: reasoned name
extern "C" LookupResult* FUN_14102b780(void* self, uint32_t* id);

// Reports whether the resolved object has the tested flag.  src: reasoned name
bool HasTestFlag(void* self, void* object)
{
    bool found = false;

    if (object != NULL) {
        uint32_t id;
        uint32_t* resolved = FUN_140d89690(object, &id);
        LookupResult* result = FUN_14102b780(self, resolved);
        if (result != NULL)
            found = ((result->flags0c >> 0x15) & 1) != 0;
    }

    return found;
}
}   // namespace f4m_1410284c0

// @f4 0x141028510
namespace f4m_141028510 {
extern float DAT_145ac7a08;

struct SourceObject;
struct TrackedKey;

// Tracking record; flag bit 0 at 0x0e marks it as finished.
struct TrackRecord
{
    uint8_t pad00[0xe];
    uint8_t flags;      // 0x0e
    uint8_t pad0f[0xa1];
    float startTime;    // 0xb0
};

TrackedKey* FUN_140d89690(SourceObject* source, uint32_t* keyOut);

struct Tracker
{
    float FUN_141028510(SourceObject* source);
};

TrackRecord* FUN_14102b780(Tracker* tracker, TrackedKey* key);

// Time since the source started being tracked: 0 when finished, the largest float when not tracked.
float Tracker::FUN_141028510(SourceObject* source)
{
    if (source)
    {
        uint32_t key;
        TrackRecord* record = FUN_14102b780(this, FUN_140d89690(source, &key));
        if (record)
        {
            if (record->flags & 1)
                return 0.0f;
            return DAT_145ac7a08 - record->startTime;
        }
    }
    return FLT_MAX;
}
}   // namespace f4m_141028510

// @f4 0x141028580
namespace f4m_141028580 {
template <int32_t A, int32_t B>
class BSUntypedPointerHandle  // src: symbol registry
{
public:
	uint32_t handle;
};

class Actor;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle  // src: symbol registry
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& a_rhs) : value(a_rhs.value) {}

	Handle value;
};

class Actor  // src: RTTI
{
public:
	BSPointerHandle<Actor> GetActorHandle();
};

struct AITimeStamp
{
	float time;  // 00
};

class CombatTarget  // src: RTTI
{
public:
	uint8_t     unk00[0xB4];
	AITimeStamp lastSeen;  // B4
};

extern const float DAT_145ac7a08;  // current AI time
extern const float DAT_142c48d68;  // FLT_MAX

class CombatGroup  // src: RTTI
{
public:
	const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> a_handle) const;
	float FUN_141028580(Actor* a_actor);
};

float CombatGroup::FUN_141028580(Actor* a_actor)
{
	if (a_actor) {
		const CombatTarget* target = GetCombatTargetForActor(a_actor->GetActorHandle());
		if (target) {
			AITimeStamp lastSeen = target->lastSeen;
			return DAT_145ac7a08 - lastSeen.time;
		}
	}
	return DAT_142c48d68;
}
}   // namespace f4m_141028580

// @f4 0x1410285e0
namespace f4m_1410285e0 {
struct Actor;
struct TESForm;

// src: PDB 1.10.155
struct BGSWorldLocation
{
    NiPoint3 Point;
    TESForm* pSpace;
};

// src: PDB 1.10.155
struct CombatFlags
{
    unsigned short flagsLow;
    unsigned char flagsHigh;
    unsigned char flagsUpper;
};

// src: PDB 1.10.155
struct DetectionLevels
{
    short sVisualLevel;
    short sSoundLevel;
};

// src: PDB 1.10.155
struct AITimeStamp
{
    float fTimeStamp;
};

// src: PDB 1.10.155
struct CombatActor
{
    unsigned int hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlags Flags;
};

// src: PDB 1.10.155
struct CombatTarget : CombatActor
{
    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    unsigned int hDetectingMember;
    unsigned short usAttackerCount;
};

struct CombatGroup
{
    float GetTargetLastSuspectedTime(Actor* apTarget) const;
};

extern const float DAT_142c48d68;
extern float DAT_145ac7a08;

extern "C" unsigned __int64 FUN_140d89690(Actor* apTarget, unsigned __int64* pHandle);
extern "C" const CombatTarget* FUN_14102b780(const CombatGroup* pCombatGroup, unsigned __int64 actorHandle);

// src: PC_PDB_2019 0x1410285e0
float CombatGroup::GetTargetLastSuspectedTime(Actor* apTarget) const
{
    unsigned __int64 ActorHandle;
    const CombatTarget* CombatTargetForActor;
    float v6;
    unsigned __int64 v7;
    const CombatTarget* v8;
    float result;
    Actor* apTargeta;
    unsigned __int64 v11;

    if (apTarget != nullptr
        && (ActorHandle = FUN_140d89690(apTarget, &v11),
            (CombatTargetForActor = FUN_14102b780(this, ActorHandle)) != nullptr))
    {
        memcpy(&apTargeta, &CombatTargetForActor->fLastAttackTimeStamp.fTimeStamp, sizeof(float));
        v6 = DAT_145ac7a08 - *(float*)&apTargeta;
    }
    else
    {
        v6 = DAT_142c48d68;
    }

    if (apTarget != nullptr
        && (v7 = FUN_140d89690(apTarget, reinterpret_cast<unsigned __int64*>(&apTargeta)),
            (v8 = FUN_14102b780(this, v7)) != nullptr))
    {
        if ((v8->Flags.flagsHigh & 1) != 0)
            result = 0.0f;
        else
            result = DAT_145ac7a08 - v8->fLastKnownTimeStamp.fTimeStamp;
    }
    else
    {
        result = DAT_142c48d68;
    }

    if (result >= v6)
        return v6;
    return result;
}
}   // namespace f4m_1410285e0

// @f4 0x1410286a0
namespace f4m_1410286a0 {
struct Reference;
struct ReferenceHandle
{
    uint32_t value;
};
struct ReferenceSettings
{
    ReferenceHandle handle;
    uint32_t flags;
    float minimum;
    float maximum;
    float rate;
    float weight;
};
struct ReferenceSettingsTable;

extern float DAT_143723588;
const ReferenceHandle* FUN_140d89690(const Reference* reference, ReferenceHandle* handle);
const ReferenceSettings* FUN_14102b780(const ReferenceSettingsTable* table, const ReferenceHandle* handle);

float FUN_1410286a0(const ReferenceSettingsTable* table, const Reference* reference)
{
    if (reference)
    {
        ReferenceHandle handle;
        const ReferenceSettings* settings = FUN_14102b780(table, FUN_140d89690(reference, &handle));
        if (settings)
            return settings->weight;
    }
    return DAT_143723588;
}
}   // namespace f4m_1410286a0

// @f4 0x141028840
namespace f4m_141028840 {
// src: PC_PDB_2019 0x141028840
// CombatGroup::GetTargetLastDetectedTimeStamp (Game/AI/Combat/CombatGroup.cpp)

extern float DAT_142c4b1f4;

class TESForm;
class Actor;

struct BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
};

template <unsigned N, unsigned M>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : Base(o) {}
};

class AITimeStamp {
public:
    float fTimeStamp;
    AITimeStamp() : fTimeStamp(DAT_142c4b1f4) {}
};

class CombatTarget {
public:
    unsigned int hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int Flags;
    int DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
};

class Actor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

class CombatGroup {
public:
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
    AITimeStamp GetTargetLastDetectedTimeStamp(Actor* apTarget) const;
};

AITimeStamp CombatGroup::GetTargetLastDetectedTimeStamp(Actor* apTarget) const
{
    const CombatTarget* pTarget = 0;
    if (apTarget) {
        pTarget = GetCombatTargetForActor(apTarget->GetActorHandle());
    }
    AITimeStamp stamp = pTarget ? pTarget->fLastDetectedTimeStamp : AITimeStamp();
    return stamp;
}
}   // namespace f4m_141028840

// @f4 0x1410288b0
namespace f4m_1410288b0 {
extern float DAT_145ac7a08;

extern void* FUN_140d89690(void* form, void* out);
extern void* FUN_14102b780(void* list, void* id);

struct Result {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t pad;
    uint64_t handle;
};

bool FUN_1410288b0(void* list, void* form, Result* out, float threshold)
{
    void* obj;
    if (form == 0) {
        obj = 0;
        goto done;
    }
    {
        uint32_t key;
        void* id = FUN_140d89690(form, &key);
        obj = FUN_14102b780(list, id);
        if (obj == 0) {
            goto fail;
        }
        if (DAT_145ac7a08 - *(float*)((char*)obj + 0xAC) >= threshold) {
            goto fail;
        }
        out->x = *(uint32_t*)((char*)obj + 0x30);
        out->y = *(uint32_t*)((char*)obj + 0x34);
        out->z = *(uint32_t*)((char*)obj + 0x38);
        out->handle = *(uint64_t*)((char*)obj + 0x40);
        goto done;
    }
fail:
    obj = 0;
done:
    return obj != 0;
}
}   // namespace f4m_1410288b0

// @f4 0x141028950
namespace f4m_141028950 {
class Actor;
class TESForm;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

private:
    float x, y, z;
};
class BGSWorldLocation {
    NiPoint3 position;
    TESForm* space;
};

extern "C" float DAT_145ac7a08;

class AITimeStamp {
public:
    float GetElapsedTime() const { return DAT_145ac7a08 - time; }

private:
    float time;
};

class CombatActor {
    BSPointerHandle<Actor> actorHandle;
    float damagePerSecond;
    float combatStrength;
    int flags;
};

class DetectionLevels {
    int16_t levels[2];
};

class CombatTarget : public CombatActor {
public:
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
};

class CombatGroup {
public:
    bool GetTargetLastKnownLocation(Actor* actor, BGSWorldLocation& location, float maxAge) const;
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> actor) const;
};

// src: PC_PDB_2019 0x141028950
bool CombatGroup::GetTargetLastKnownLocation(Actor* actor, BGSWorldLocation& location, float maxAge) const
{
    const CombatTarget* target = actor ? GetCombatTargetForActor(actor->GetActorHandle()) : 0;
    if (target && !(target->lastKnownTime.GetElapsedTime() >= maxAge))
        location = target->lastKnownLocation;
    else
        target = 0;
    return target != 0;
}
}   // namespace f4m_141028950

// @f4 0x141028af0
namespace f4m_141028af0 {
// What is copied out of a cached entry: a position and an 8-byte value.
struct CachedSighting
{
	NiPoint3 m_position;  // 00
	uint32_t m_pad0C;     // 0C
	uint64_t m_value;     // 10
};

struct CacheEntry
{
	void* unk00;              // 00
	void* unk08;              // 08
	void* unk10;              // 10
	void* unk18;              // 18
	void* unk20;              // 20
	void* unk28;              // 28
	void* unk30;              // 30
	void* unk38;              // 38
	void* unk40;              // 40
	void* unk48;              // 48
	void* unk50;              // 50
	void* unk58;              // 58
	NiPoint3 m_position;      // 60
	uint32_t m_pad6C;         // 6C
	uint64_t m_value;         // 70
	void* unk78;              // 78
	void* unk80;              // 80
	void* unk88;              // 88
	void* unk90;              // 90
	void* unk98;              // 98
	void* unkA0;              // A0
	float m_time;             // A8
};

struct TESObjectREFR;
struct SightingCache;

// The current game time.
extern float DAT_145ac7a08;

uint32_t* FUN_140d89690(TESObjectREFR* a_ref, uint32_t* a_handle);
CacheEntry* FUN_14102b780(SightingCache* a_cache, uint32_t* a_handle);

struct SightingCache
{
	bool FUN_141028af0(TESObjectREFR* a_ref, CachedSighting* a_out, float a_maxAge);
};

// Copies out what is cached for the reference when it is younger than the given age.
bool SightingCache::FUN_141028af0(TESObjectREFR* a_ref, CachedSighting* a_out, float a_maxAge)
{
	uint32_t handle;
	CacheEntry* entry = a_ref ? FUN_14102b780(this, FUN_140d89690(a_ref, &handle)) : 0;
	if (entry && !(DAT_145ac7a08 - entry->m_time >= a_maxAge)) {
		a_out->m_position = entry->m_position;
		a_out->m_value = entry->m_value;
	} else {
		entry = 0;
	}
	return entry != 0;
}
}   // namespace f4m_141028af0

// @f4 0x141028b90
namespace f4m_141028b90 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& arPoint) {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class TESForm;

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class CombatTarget {
public:
    uint32_t uiUnknown00;
    uint32_t uiUnknown04;
    uint32_t uiUnknown08;
    uint32_t uiUnknown0C;
    uint32_t uiUnknown10;
    uint32_t uiUnknown14;
    uint32_t uiUnknown18;
    uint32_t uiUnknown1C;
    uint32_t uiUnknown20;
    uint32_t uiUnknown24;
    uint32_t uiUnknown28;
    uint32_t uiUnknown2C;
    uint32_t uiUnknown30;
    uint32_t uiUnknown34;
    uint32_t uiUnknown38;
    uint32_t uiUnknown3C;
    uint32_t uiUnknown40;
    uint32_t uiUnknown44;
    uint32_t uiUnknown48;
    uint32_t uiUnknown4C;
    uint32_t uiUnknown50;
    uint32_t uiUnknown54;
    uint32_t uiUnknown58;
    uint32_t uiUnknown5C;
    uint32_t uiUnknown60;
    uint32_t uiUnknown64;
    uint32_t uiUnknown68;
    uint32_t uiUnknown6C;
    uint32_t uiUnknown70;
    uint32_t uiUnknown74;
    BGSWorldLocation LastAttackLocation;
    uint32_t uiUnknown90;
    uint32_t uiUnknown94;
    uint32_t uiUnknown98;
    uint32_t uiUnknown9C;
    uint32_t uiUnknownA0;
    uint32_t uiUnknownA4;
    uint32_t uiUnknownA8;
    uint32_t uiUnknownAC;
    uint32_t uiUnknownB0;
    float fLastAttackTime;
};

// Current AI timer value (uninitialized data, set at runtime).
extern float DAT_145ac7a08;

class CombatGroup {
public:
    bool GetTargetLastAttackLocation(Actor* apTarget, BGSWorldLocation& arLastAttackLocation, float afMaxTime) const;
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> ahActor) const;

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
};

// src: PC_PDB_2019 0x141028b90
bool CombatGroup::GetTargetLastAttackLocation(Actor* apTarget, BGSWorldLocation& arLastAttackLocation,
                                              float afMaxTime) const {
    const CombatTarget* pTarget = apTarget ? GetCombatTargetForActor(apTarget->GetActorHandle()) : nullptr;
    if (pTarget && !(DAT_145ac7a08 - pTarget->fLastAttackTime >= afMaxTime)) {
        arLastAttackLocation = pTarget->LastAttackLocation;
    } else {
        pTarget = nullptr;
    }
    return pTarget != nullptr;
}
}   // namespace f4m_141028b90

// @f4 0x141028d00
namespace f4m_141028d00 {
// src: PC_PDB_2019 0x141028d00
extern float DAT_145ac7a08; // current AI time

struct AITimeStamp_141028d00
{
    float fTime;
};

static inline float GetElapsed_141028d00(AITimeStamp_141028d00 aTime) { return DAT_145ac7a08 - aTime.fTime; }

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
};
class TESWorldSpace;

class BGSWorldLocation
{
public:
    NiPoint3 Location;
    TESWorldSpace* pWorldSpace;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : uiHandle(rhs.uiHandle) {}
    unsigned int uiHandle;
};
class Actor;
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) : H(rhs) {}
};

class Actor
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

class CombatTarget
{
public:
    char pad[0x90];
    BGSWorldLocation LastDetectedEventLocation;   // +0x90
    char padA8[0x10];
    AITimeStamp_141028d00 LastDetectedEventTime;  // +0xb8
};

class CombatGroup
{
public:
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> ahActor) const;
    bool GetTargetLastDetectedEventLocation(Actor& arTarget, BGSWorldLocation& arLastDetectedEventLocation, float afMaxTime) const;
};

bool CombatGroup::GetTargetLastDetectedEventLocation(Actor& arTarget, BGSWorldLocation& arLastDetectedEventLocation, float afMaxTime) const
{
    const CombatTarget* pTarget = &arTarget ? GetCombatTargetForActor(arTarget.GetActorHandle()) : NULL;
    if (!pTarget || GetElapsed_141028d00(pTarget->LastDetectedEventTime) >= afMaxTime)
        pTarget = NULL;
    else
        arLastDetectedEventLocation = pTarget->LastDetectedEventLocation;
    return pTarget != NULL;
}
}   // namespace f4m_141028d00
