// src/f4staging/f4blk_141020000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x141028210
namespace f4m_141028210 {
struct Local10;
struct Result1;

struct Local10
{
	char pad00[0x8];
};

struct Result1
{
	char pad00[0xc];
	unsigned int uc;
	unsigned short u10;
	char pad12[0x2];
	float f14;
};

unsigned __int64 FUN_140d89690(unsigned __int64, void*);
Result1* FUN_14102b780(unsigned __int64, unsigned __int64);

unsigned int FUN_141028210(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Local10 kLocal10;
	if (auiArg1)
	{
	unsigned __int64 r0 = FUN_140d89690(auiArg1, &kLocal10);
	Result1* r1 = FUN_14102b780(auiArg0, r0);
	if (r1)
	{
	if ((short)((unsigned short)r1->u10) > 0)
	{
	unsigned int v0 = r1->uc >> 0x11;
	if (0.0f < r1->f14 || ((unsigned char)(v0) & 1))
	{
	return 0;
	}
	}
	return (short)((unsigned short)r1->u10);
	}
	}
	return 0xfffffc18;
}
}   // namespace f4m_141028210

// @f4 0x141028280
namespace f4m_141028280 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { this->handle = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

class Actor
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

class AITimeStamp
{
public:
    float fTimeStamp;
};

class CombatTarget
{
public:
    bool IsLost() const
    {
        return (static_cast<uint8_t>(flags >> 17) & 1) != 0;
    }

    int GetDetectionLevel() const
    {
        if (detectionLevel > 0 && (unk14 > 0.0f || IsLost()))
        {
            return 0;
        }
        return detectionLevel;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t flags;             // 0x0c
    int16_t detectionLevel;     // 0x10
    uint16_t pad12;
    float unk14;                // 0x14
    uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30;
    uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50;
    uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70;
    uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90;
    uint64_t unk98; uint64_t unkA0; uint32_t unkA8;
    AITimeStamp lastDetectedTimeStamp; // 0xac
};

class CombatGroup
{
public:
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> handle) const;
    bool GetTargetDetectionData(Actor* apTarget, int& ariDetectionLevel, AITimeStamp& arfLastDetectedTimeStamp,
        bool& arbKnown, bool& arbLost, bool& arbSuspected, bool& arbInvestigated, bool& arbConfirmed) const;
};

// src: PC_PDB_2019 0x141028280
bool CombatGroup::GetTargetDetectionData(Actor* apTarget, int& ariDetectionLevel, AITimeStamp& arfLastDetectedTimeStamp,
    bool& arbKnown, bool& arbLost, bool& arbSuspected, bool& arbInvestigated, bool& arbConfirmed) const
{
    const CombatTarget* target = apTarget ? GetCombatTargetForActor(apTarget->GetActorHandle()) : 0;
    if (target)
    {
        ariDetectionLevel = target->GetDetectionLevel();
        arfLastDetectedTimeStamp = target->lastDetectedTimeStamp;
        arbKnown = (target->flags & 0x10000) != 0;
        arbLost = (target->flags & 0x20000) != 0;
        arbSuspected = (target->flags & 0x100000) != 0;
        arbInvestigated = (target->flags & 0x400000) != 0;
        arbConfirmed = (target->flags & 0x200000) != 0;
    }
    else
    {
        ariDetectionLevel = -1000;
        arfLastDetectedTimeStamp.fTimeStamp = -FLT_MAX;
        arbKnown = false;
        arbLost = false;
        arbSuspected = false;
        arbInvestigated = false;
        arbConfirmed = false;
    }
    return target != 0;
}
}   // namespace f4m_141028280

// @f4 0x1410286f0
namespace f4m_1410286f0 {
extern const float DAT_142c4b1f4;

struct Entry_1410286f0
{
    char pad00[0xAC];
    float value;   // 0xac
};

struct Source_1410286f0;
void* FUN_140d89690(Source_1410286f0* source, uint32_t* out);

class Owner_1410286f0
{
public:
    Entry_1410286f0* FUN_14102b780(void* key);
    bool FUN_1410286f0(Source_1410286f0* source);
};

bool Owner_1410286f0::FUN_1410286f0(Source_1410286f0* source)
{
    if (source)
    {
        uint32_t tmp;
        Entry_1410286f0* entry = FUN_14102b780(FUN_140d89690(source, &tmp));
        if (entry && DAT_142c4b1f4 != entry->value)
            return true;
    }
    return false;
}
}   // namespace f4m_1410286f0

// @f4 0x141028750
namespace f4m_141028750 {
extern "C" void* FUN_140d89690(void* self, void* out);
extern "C" void* FUN_14102b780(void* self, void* arg);
extern "C" float DAT_142c4b1f4;

extern "C" bool FUN_141028750(void* self, void* arg)
{
    if (arg == nullptr) {
        goto fail;
    }
    {
        void* out;
        void* r = FUN_140d89690(arg, &out);
        void* p = FUN_14102b780(self, r);
        if (p == nullptr) {
            goto fail;
        }
        if (DAT_142c4b1f4 == *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0xB4)) {
            goto fail;
        }
    }
    return true;
fail:
    return false;
}
}   // namespace f4m_141028750

// @f4 0x1410287b0
namespace f4m_1410287b0 {
// addr: 0x1410287b0
// src: PC_PDB_2019 0x1410287b0
// src: public symbol name, PC_PDB_2019 0x1410287b0

class BSReadWriteLock_1410287b0;
class Actor_1410287b0;
class CombatTarget_1410287b0;
class CombatGroup_1410287b0;

struct BSPointerHandle_1410287b0 {
    uint32_t m_uiHandle;
};

// BSReadWriteLock::LockForRead, UnlockRead, Actor::GetActorHandle, CombatGroup::GetCombatTargetForActor
extern void FUN_141b10930(BSReadWriteLock_1410287b0* self) throw();
extern void FUN_141b10bf0(BSReadWriteLock_1410287b0* self) throw();
extern BSPointerHandle_1410287b0* FUN_140d89690(Actor_1410287b0* self, BSPointerHandle_1410287b0* result) throw();
extern const CombatTarget_1410287b0* FUN_14102b780(const CombatGroup_1410287b0* self, BSPointerHandle_1410287b0* ahActor) throw();

class BSReadWriteLock_1410287b0 {
public:
    void LockForRead() { FUN_141b10930(this); }
    void UnlockRead() { FUN_141b10bf0(this); }

    uint32_t uiWriterThread;
    int32_t iLock;
};

// Holds a read lock for the lifetime of the scope.
class BSAutoReadLock_1410287b0 {
public:
    explicit BSAutoReadLock_1410287b0(BSReadWriteLock_1410287b0* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock_1410287b0() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

private:
    BSReadWriteLock_1410287b0* pLock;
};

// A combat group's record of one target; the two floats hold -FLT_MAX until set.
class CombatTarget_1410287b0 {
public:
    uint8_t ucUnknown00[0xAC];
    float fUnknownAC;
    uint32_t uiUnknownB0;
    float fUnknownB4;
};

class CombatGroup_1410287b0 {
public:
    bool FUN_1410287b0(Actor_1410287b0* apTarget) const;

    uint8_t ucUnknown000[0x120];
    mutable BSReadWriteLock_1410287b0 Lock;
};

// CombatGroup::GetTargetObserved
bool CombatGroup_1410287b0::FUN_1410287b0(Actor_1410287b0* apTarget) const {
    BSAutoReadLock_1410287b0 lock(&Lock);
    if (apTarget) {
        BSPointerHandle_1410287b0 hTarget;
        const CombatTarget_1410287b0* pTarget = FUN_14102b780(this, FUN_140d89690(apTarget, &hTarget));
        if (pTarget && (-FLT_MAX != pTarget->fUnknownAC || -FLT_MAX != pTarget->fUnknownB4)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1410287b0

// @f4 0x1410289f0
namespace f4m_1410289f0 {
// FUN_1410289f0: fetches the last known position record for a_ref if it is younger than a_maxAge,
// copying it to a_out. Returns whether a fresh record was found.

struct RefHandle
{
    RefHandle() {}

    uint32_t value;
};

struct TESObjectREFR
{
    RefHandle FUN_140d89690();
};

struct KnownPosition
{
    unsigned char pad00[0x48];
    float x;
    float y;
    float z;
    uint32_t pad54;
    void* cell;
    unsigned char pad60[0x48];
    float timestamp;
};

struct KnownPositionOut
{
    float x;
    float y;
    float z;
    uint32_t pad0c;
    void* cell;
};

extern float DAT_145ac7a08;

struct PositionMemory
{
    bool FUN_1410289f0(TESObjectREFR* a_ref, KnownPositionOut* a_out, float a_maxAge);
    KnownPosition* FUN_14102b780(const RefHandle& a_handle);
};

bool PositionMemory::FUN_1410289f0(TESObjectREFR* a_ref, KnownPositionOut* a_out, float a_maxAge)
{
    KnownPosition* known;
    if (a_ref && (known = FUN_14102b780(a_ref->FUN_140d89690())) != 0 &&
        DAT_145ac7a08 - known->timestamp < a_maxAge) {
        a_out->x = known->x;
        a_out->y = known->y;
        a_out->z = known->z;
        a_out->cell = known->cell;
    } else {
        known = 0;
    }
    return known != 0;
}
}   // namespace f4m_1410289f0

// @f4 0x141028c40
namespace f4m_141028c40 {
class TESForm;

class NiPoint3
{
public:
	NiPoint3& operator=(const NiPoint3& arPoint)
	{
		x = arPoint.x;
		y = arPoint.y;
		z = arPoint.z;
		return *this;
	}

	float x;
	float y;
	float z;
};

class BGSWorldLocation
{
public:
	NiPoint3 Point;
	TESForm* pSpace;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle.Handle) {}

	HANDLE Handle;
};

class Actor
{
public:
	BSPointerHandle<Actor> GetActorHandle();
};

// The combat system's current time (no symbol yet).
extern float g_145ac7a08;

class CombatTarget
{
public:
	unsigned char pad00[0x18];
	BGSWorldLocation LastDetectedLocation;
	unsigned char pad30[0x78 - 0x30];
	BGSWorldLocation LastSeenLocation;
	unsigned char pad90[0xb0 - 0x90];
	float fLastDetectedTime;
	float fLastSeenTime;
};

class CombatGroup
{
public:
	const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> ahActor) const;
	bool GetTargetLastSuspectedLocation(Actor* apTarget, BGSWorldLocation& arLastSuspectedLocation, float afMaxTime) const;
};

// A target this group has seen or detected within the given time, or null.
inline const CombatTarget* FindRecentTarget(const CombatGroup* apGroup, Actor* apTarget, float afMaxTime)
{
	if (apTarget)
	{
		const CombatTarget* pTarget = apGroup->GetCombatTargetForActor(apTarget->GetActorHandle());
		if (pTarget)
		{
			const float currentTime = g_145ac7a08;
			if (currentTime - pTarget->fLastSeenTime < afMaxTime || currentTime - pTarget->fLastDetectedTime < afMaxTime)
			{
				return pTarget;
			}
		}
	}
	return 0;
}

// src: PC_PDB_2019 0x141028c40
bool CombatGroup::GetTargetLastSuspectedLocation(Actor* apTarget, BGSWorldLocation& arLastSuspectedLocation, float afMaxTime) const
{
	const CombatTarget* pTarget = FindRecentTarget(this, apTarget, afMaxTime);
	if (pTarget)
	{
		arLastSuspectedLocation = pTarget->fLastSeenTime > pTarget->fLastDetectedTime ? pTarget->LastSeenLocation : pTarget->LastDetectedLocation;
	}
	return pTarget != 0;
}
}   // namespace f4m_141028c40
