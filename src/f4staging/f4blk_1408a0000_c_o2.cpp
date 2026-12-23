// src/f4staging/f4blk_1408a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "BSPathingLocation.h"
#include <intrin.h>

// @f4 0x1408acd60
namespace f4m_1408acd60 {
class Actor;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatAimController;
class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatPathController;
class CombatSuppressiveFireBehavior;
class BSPathingRequest;

// Stand-in for the engine's ref-counted pointer (one member, no code of its own is used here).
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// Stand-in for the combat flag word: the accessors the combat code uses on it.
template <class T>
struct CombatFlagsT
{
    T Flags;

    bool IsSet(unsigned int bit) const
    {
        return ((Flags >> bit) & 1) != 0;
    }

    void ClearFlag(T mask)
    {
        Flags &= ~mask;
    }
};

// Stand-in for the path request: only the flag word's offset is known; the rest is left as gaps.
class CombatPathingRequest
{
public:
    enum FLAG_BIT
    {
        FINISHED = 0,
        BUILT = 1,
    };

    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint32_t : 32;
    CombatFlagsT<unsigned int> Flags;
};

// Stand-in for the combat object base: the virtual slots up to the path's own.
class CombatObject
{
public:
    virtual ~CombatObject() = 0;
    virtual void DeleteThis() = 0;
    virtual unsigned int GetObjectType() = 0;
    virtual void SaveGame(BGSSaveGameBuffer* buffer) = 0;
    virtual void LoadGame(BGSLoadGameBuffer* buffer) = 0;

    unsigned int uiRefCount;
};

// Stand-in for the base path: virtual slots in vtable order, members at their offsets.
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        NONE = 0,
        BUILDING = 1,
        FOLLOWING = 2,
        RETRYING = 3,
        PAUSED = 4,
        COMPLETED = 5,
        FAILED = 6,
        QUEUED = 7,
        BUILT = 8,
        REQUEUING = 9,
        STATE_COUNT = 10
    };

    enum SPEED
    {
        SPEED_NONE = 0,
    };

    enum FLAG
    {
        HAS_CHILD_PATH = 2,
    };

    virtual void Update() = 0;
    virtual void Queue() = 0;
    virtual void Start() = 0;
    virtual void* GetPathDestination(unsigned int index) = 0;
    virtual bool GetPathDestination(BSPathingLocation& location) const = 0;
    virtual bool GetPathDistance(float& distance) const = 0;
    virtual bool CheckFinalPathSegment() const = 0;
    virtual bool CalculatePathLocation(float distance, NiPoint3& location) const = 0;
    virtual void SetSpeed(float speed) = 0;
    virtual void SetSpeed(SPEED speed) = 0;
    virtual void SetAccelerationDecelerationMult(float acceleration, float deceleration) = 0;
    virtual void* GetPathRequest(unsigned int index) = 0;
    virtual CombatPathingRequest* GetRequest() = 0;
    virtual BSPathingRequest* GetPathingRequest() = 0;
    virtual unsigned int GetPathType() = 0;
    virtual unsigned int GetRequestType() = 0;
    virtual void BuildRequest(CombatFlagsT<int64_t> flags) = 0;
    virtual void UpdateDestination() = 0;
    virtual void SetupDestination() = 0;
    virtual void SetupRequest() = 0;
    virtual bool StartRequest() = 0;
    virtual bool QueueRequest() = 0;

protected:
    bool StartQueuedPath();
    void SetState(STATE state);
    bool QFollowing() const { return eState == FOLLOWING; }
    bool QFinished() const { return eState == COMPLETED || eState == FAILED; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// The covered path (the class whose function this is): members at their offsets.
class CombatCoveredPath : public CombatPath
{
protected:
    bool StartQueuedPath();

    STATE eInternalState;
    NiPointer<CombatPath> spCoveredPath;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CoverTimer;
};

// src: PC_PDB_2019 0x1408acd60
bool CombatCoveredPath::StartQueuedPath()
{
    STATE eNextState;

    if (eInternalState == NONE)
    {
        if (!QFinished())
            QueueRequest();

        if (QFollowing())
        {
            CombatPathingRequest* pRequest;
            // Q14: the request is fetched on both arms of this test (the state is NONE here); the two
            // assignments give the request pointer its own register for the flag tests below.
            if (eInternalState == NONE)
                pRequest = GetRequest();
            else
                pRequest = GetRequest();

            if (pRequest->Flags.IsSet(CombatPathingRequest::BUILT) && pRequest->Flags.IsSet(CombatPathingRequest::FINISHED))
                eNextState = FOLLOWING;
            else
                eNextState = BUILDING;
        }
        else
            eNextState = BUILDING;

        SetState(eNextState);
        eInternalState = QUEUED;
        return true;
    }

    if (CombatPath::StartQueuedPath())
    {
        eNextState = FOLLOWING;
        SetState(eNextState);
        eInternalState = eNextState;
        Flags.ClearFlag(HAS_CHILD_PATH);
        return true;
    }

    return false;
}
}   // namespace f4m_1408acd60

// @f4 0x1408ace20
namespace f4m_1408ace20 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_1408ace20
{
    virtual ~NiRefObject_1408ace20();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: reasoned
struct Controller_1408ace20
{
    void FUN_1408ace20();
    void FUN_1411dc520(int32_t state); // sets the state
    void FUN_1408acfe0();
    bool FUN_1408acc50();
    bool FUN_1408acd60();
    void FUN_1408aced0();

    uint8_t                unk00[0x14];
    int32_t                state;     // 0x14
    uint8_t                unk18[0x28];
    int32_t                nextState; // 0x40
    uint32_t               unk44;
    void*                  target;    // 0x48
    uint8_t                unk50[8];
    NiRefObject_1408ace20* pending;   // 0x58
};

// Advances the controller's state and drops the pending object.
void Controller_1408ace20::FUN_1408ace20()
{
    if (state == 7)
    {
        FUN_1411dc520(8);
        nextState = 8;
        return;
    }
    FUN_1408acfe0();
    if (target && FUN_1408acc50())
    {
        FUN_1411dc520(2);
        nextState = 2;
    }
    else
    {
        int32_t s = state;
        if (s == 2)
            s = nextState;
        FUN_1411dc520(s);
        if (!FUN_1408acd60())
            FUN_1408aced0();
    }
    NiRefObject_1408ace20* old = pending;
    if (old)
    {
        pending = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1408ace20

// @f4 0x1408aced0
namespace f4m_1408aced0 {
extern "C" void FUN_1411dc520(void* self, uint32_t mode);
extern "C" void FUN_1411d99c0(void* self);

struct Cls_1408aced0 {
    void* vtable;
    uint8_t unk08[0xc];
    uint32_t unk14;
    uint8_t unk18[0x28];
    uint32_t unk40;
};

extern "C" void FUN_1408aced0(Cls_1408aced0* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(Cls_1408aced0*)>(vtbl[0x16])(self);
    uint32_t edx = self->unk14;
    if (edx == 6) {
        return;
    }
    uint32_t edi = self->unk40;
    if (edi == 7) {
        return;
    }
    if (edi == 8) {
        edi = 0;
    }
    if (edx == 1) {
        edx = 3;
    }
    FUN_1411dc520(self, edx);
    self->unk40 = edi;
    FUN_1411d99c0(self);
}
}   // namespace f4m_1408aced0

// @f4 0x1408acf30
namespace f4m_1408acf30 {
struct Object;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x10];
	float f28;
	float f2c;
	char pad30[0x10];
	unsigned int u40;
};

extern float DAT_145ac7a08;
unsigned char FUN_1411dbe20();
void FUN_1411dc520(Object*, unsigned int);
unsigned char FUN_1411dbea0(Object*);
void FUN_1408aced0(Object*);

void FUN_1408acf30(Object* apThis)
{
	if (apThis->u40 != 9)
	{
	unsigned char r0 = FUN_1411dbe20();
	if (!(unsigned char)r0)
	{
	FUN_1411dc520(apThis, 6);
	apThis->u40 = 6;
	return;
	}
	}
	if (apThis->u40 == 7)
	{
	unsigned char r2 = FUN_1411dbea0(apThis);
	unsigned int v0 = (unsigned char)r2 ? 9 : 6;
	unsigned int v1;
	v1 = 6;
	if ((v0) != 6)
	{
	v1 = apThis->u14;
	}
	FUN_1411dc520(apThis, v1);
	apThis->u40 = v0;
	return;
	}
	float v2 = DAT_145ac7a08 - apThis->f28;
	if ((v2) >= apThis->f2c)
	{
	FUN_1408aced0(apThis);
	}
}
}   // namespace f4m_1408acf30

// @f4 0x1408acfe0
namespace f4m_1408acfe0 {
struct Reference_1408afa90;

struct RefCounted_1408acfe0
{
    void** vtable;                 
    long refCount;                 
};

struct LookedUpObject_1408acfe0
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    RefCounted_1408acfe0 ref20;    
    uint64_t unk30;                
    uint64_t unk38;                
    uint64_t unk40;                
    uint64_t unk48;                
    uint64_t unk50;                
    uint64_t unk58;                
    uint64_t unk60;                
    uint64_t unk68;                
    uint64_t unk70;                
    uint64_t unk78;                
    uint64_t unk80;                
    uint64_t unk88;                
    uint64_t unk90;                
    uint64_t unk98;                
    uint64_t unkA0;                
    uint64_t unkA8;                
    uint64_t unkB0;                
    uint64_t unkB8;                
    uint64_t unkC0;                
    uint64_t unkC8;                
    uint64_t unkD0;                
    uint64_t unkD8;                
    uint64_t unkE0;                
    uint64_t unkE8;                
    uint64_t unkF0;                
    uint64_t unkF8;                
    uint64_t unk100;               
    uint64_t unk108;               
    uint64_t unk110;               
    uint64_t unk118;               
    uint64_t unk120;               
    uint64_t unk128;               
    uint64_t unk130;               
    uint64_t unk138;               
    uint64_t unk140;               
    uint64_t unk148;               
    uint64_t unk150;               
    uint64_t unk158;               
    uint64_t unk160;               
    uint64_t unk168;               
    uint64_t unk170;               
    uint64_t unk178;               
    uint64_t unk180;               
    uint64_t unk188;               
    uint64_t unk190;               
    uint64_t unk198;               
    uint64_t unk1A0;               
    uint64_t unk1A8;               
    uint64_t unk1B0;               
    uint64_t unk1B8;               
    uint64_t unk1C0;               
    uint64_t unk1C8;               
    uint64_t unk1D0;               
    uint64_t unk1D8;               
    uint64_t unk1E0;               
    uint64_t unk1E8;               
    uint64_t unk1F0;               
    uint64_t unk1F8;               
    uint64_t unk200;               
    uint64_t unk208;               
    uint64_t unk210;               
    uint64_t unk218;               
    uint64_t unk220;               
    uint64_t unk228;               
    uint64_t unk230;               
    uint64_t unk238;               
    uint64_t unk240;               
    uint64_t unk248;               
    uint64_t unk250;               
    uint64_t unk258;               
    uint64_t unk260;               
    uint64_t unk268;               
    uint64_t unk270;               
    uint64_t unk278;               
    uint64_t unk280;               
    uint64_t unk288;               
    uint64_t unk290;               
    uint64_t unk298;               
    uint64_t unk2A0;               
    uint64_t unk2A8;               
    uint64_t unk2B0;               
    uint64_t unk2B8;               
    uint64_t unk2C0;               
    uint64_t unk2C8;               
    uint64_t unk2D0;               
    uint64_t unk2D8;               
    uint64_t unk2E0;               
    uint64_t unk2E8;               
    uint64_t unk2F0;               
    uint64_t unk2F8;               
    uint64_t unk300;               
    uint64_t unk308;               
    uint64_t unk310;               
    uint64_t unk318;               
    uint64_t unk320;               
    RefCounted_1408acfe0* ref328;  
};

struct LookupResult_1408acfe0
{
    LookedUpObject_1408acfe0* object; 
    uint64_t unk08;                    
};

struct TempData_1408acfe0
{
    uint64_t unk00;                
    uint64_t unk08;                
};

struct Object_1408acfe0
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint32_t formID10;             
    uint32_t unk14;                
    uint64_t unk18;                
    uint64_t unk20;                
    uint64_t unk28;                
    uint64_t unk30;                
    uint32_t flags38;              
    uint32_t unk3c;                
    uint64_t unk40;                
    uint64_t unk48;                
    RefCounted_1408acfe0* ref50;   
    uint64_t unk58;                
    RefCounted_1408acfe0* ref60;   
    uint64_t unk68;                
    uint32_t unk70;                
    uint32_t unk74;                
};

extern int DAT_145a5c970;
void FUN_140023740(const uint32_t*,Reference_1408afa90**);
void FUN_14089ed60(RefCounted_1408acfe0* object);
void FUN_1409b3be0(TempData_1408acfe0* data, Object_1408acfe0* self);
void FUN_14087ecd0(RefCounted_1408acfe0* object, uint32_t value, TempData_1408acfe0* data);

void FUN_1408acfe0(Object_1408acfe0* self)
{
    uint32_t key = self->formID10;
    LookupResult_1408acfe0 lookup;
    lookup.object = 0;
    FUN_140023740((const uint32_t*)&key, (Reference_1408afa90**)&lookup);
    LookedUpObject_1408acfe0* found = lookup.object;

    if (found != 0)
    {
        if (found->ref328 != 0)
        {
            if (self->ref50 != 0)
            {
                uint8_t flag = (uint8_t)(self->flags38 >> 13);
                if (flag & 1)
                {
                    FUN_14089ed60(found->ref328);
                    TempData_1408acfe0 temp;
                    FUN_1409b3be0(&temp, self);
                    FUN_14087ecd0(found->ref328, DAT_145a5c970, &temp);
                    self->flags38 &= 0xffffdfff;
                }
            }
        }
    }

    self->unk70 = 0xff7fffff;
    (&self->unk74)[0] = 0xff7fffff;

    RefCounted_1408acfe0* first = self->ref60;
    if (first != 0)
    {
        self->ref60 = 0;
        long count0 = _InterlockedDecrement(&first->refCount);
        if (count0 == 0)
            ((void (*)(RefCounted_1408acfe0*))first->vtable[1])(first);
    }

    RefCounted_1408acfe0* second = self->ref50;
    if (second != 0)
    {
        self->ref50 = 0;
        if (_InterlockedDecrement(&second->refCount) == 0)
            ((void (*)(RefCounted_1408acfe0*))second->vtable[1])(second);
    }

    if (lookup.object != 0)
    {
        RefCounted_1408acfe0* third = &lookup.object->ref20;
        if ((_InterlockedDecrement(&third->refCount) & 0x3ff) == 0)
            ((void (*)(RefCounted_1408acfe0*))third->vtable[1])(third);
    }
}
}   // namespace f4m_1408acfe0
