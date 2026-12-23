// src/f4staging/f4blk_140da0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140dae3f0
namespace f4m_140dae3f0 {
extern "C" void* FUN_140dadfb0(void* a1, void* a2, void* a3, void* a4);
extern "C" void FUN_140f1ee00(void* handle, void* a2, void* a3, void* a4, float a5, uint64_t a6);

// The per-thread flag at TLS offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

// src: reasoned name — runs the operation with the thread flag set.
void FUN_140dae3f0(void* a1, void* a2, void* a3, void* a4, float a5, uint64_t a6)
{
    int32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x4a;

    FUN_140f1ee00(FUN_140dadfb0(a1, a2, a3, a4), a2, a3, a4, a5, a6);

    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_140dae3f0

// @f4 0x140dae490
namespace f4m_140dae490 {
extern __declspec(thread) int DAT_146a8c9c0;
void* FUN_140dadfb0(void*, void*, float, void*);
void* FUN_140f1f050(void*, void*, float, void*);

void FUN_140dae490(void* apArg1, void* apArg2, float apArg3, void* apArg4)
{
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x4a;
    void* result = FUN_140dadfb0(apArg1, apArg2, apArg3, apArg4);
    FUN_140f1f050(result, apArg2, apArg3, apArg4);
    DAT_146a8c9c0 = value;
}
}   // namespace f4m_140dae490

// @f4 0x140dae520
namespace f4m_140dae520 {
extern __declspec(thread) int DAT_146a8c9c0;
void* FUN_140dadfb0(void*, void*, void*, void*);
void* FUN_140f1f0d0(void*, void*, void*, void*, float, float, float, void*);

void FUN_140dae520(void* apArg1, void* apArg2, void* apArg3, void* apArg4, float apArg5, float apArg6, float apArg7, void* apArg8)
{
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x4a;
    FUN_140f1f0d0((FUN_140dadfb0(apArg1, apArg2, apArg3, apArg4)), apArg2, apArg3, apArg4, apArg5, apArg6, apArg7, apArg8);
    DAT_146a8c9c0 = value;
}
}   // namespace f4m_140dae520

// @f4 0x140dae5e0
namespace f4m_140dae5e0 {
extern __declspec(thread) int DAT_146a8c9c0;
void* FUN_140dadfb0(void*, void*);
void* FUN_140f1f270(void*, void*, float, float, void*);

void FUN_140dae5e0(void* apArg1, void* apArg2, float apArg3, float apArg4, void* apArg5)
{
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x4a;
    FUN_140f1f270((FUN_140dadfb0(apArg1, apArg2)), apArg2, apArg3, apArg4, apArg5);
    DAT_146a8c9c0 = value;
}
}   // namespace f4m_140dae5e0

// @f4 0x140dae680
namespace f4m_140dae680 {
void FUN_140f21660(void*, void*);
void* FUN_140dadfb0(void*, void*);

void FUN_140dae680(void* apArg1, void* apArg2)
{
    void* result = FUN_140dadfb0(apArg1, apArg2);
    FUN_140f21660(result, apArg2);
}
}   // namespace f4m_140dae680

// @f4 0x140dae6b0
namespace f4m_140dae6b0 {
void FUN_140f217c0(void*, void*);
void* FUN_140dadfb0(void*, void*);

void FUN_140dae6b0(void* apArg1, void* apArg2)
{
    void* result = FUN_140dadfb0(apArg1, apArg2);
    FUN_140f217c0(result, apArg2);
}
}   // namespace f4m_140dae6b0

// @f4 0x140dae6e0
namespace f4m_140dae6e0 {
void FUN_140f21710(void*, void*);
void* FUN_140dadfb0(void*, void*);

void FUN_140dae6e0(void* apArg1, void* apArg2)
{
    void* result = FUN_140dadfb0(apArg1, apArg2);
    FUN_140f21710(result, apArg2);
}
}   // namespace f4m_140dae6e0

// @f4 0x140dae710
namespace f4m_140dae710 {
void FUN_140f21870(void*, void*);
void* FUN_140dadfb0(void*, void*);

void FUN_140dae710(void* apArg1, void* apArg2)
{
    void* result = FUN_140dadfb0(apArg1, apArg2);
    FUN_140f21870(result, apArg2);
}
}   // namespace f4m_140dae710

// @f4 0x140dae8e0
namespace f4m_140dae8e0 {
void FUN_140f21130(void*, void*);
void* FUN_140dadfb0(void*, void*);

void FUN_140dae8e0(void* apArg1, void* apArg2)
{
    void* result = FUN_140dadfb0(apArg1, apArg2);
    FUN_140f21130(result, apArg2);
}
}   // namespace f4m_140dae8e0

// @f4 0x140dae910
namespace f4m_140dae910 {
void FUN_140f21240(void*, void*);
void* FUN_140dadfb0(void*, void*);

void FUN_140dae910(void* apArg1, void* apArg2)
{
    void* result = FUN_140dadfb0(apArg1, apArg2);
    FUN_140f21240(result, apArg2);
}
}   // namespace f4m_140dae910

// @f4 0x140dae940
namespace f4m_140dae940 {
// addr: 0x140dae940

class NiPoint3_140dae940
{
public:
    NiPoint3_140dae940(const NiPoint3_140dae940& o) throw() : x(o.x), y(o.y), z(o.z) {}
    float x, y, z;
};

template <int A, int B>
class BSUntypedPointerHandle_140dae940
{
public:
    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle_140dae940<21, 5> >
class BSPointerHandle_140dae940 : public H
{
};

class TESObjectREFR_140dae940;

enum PROCESS_TYPE_140dae940 { PROCESS_HIGH_140dae940 = 0 };
class AIProcess_140dae940
{
public:
    BSPointerHandle_140dae940<TESObjectREFR_140dae940> FUN_140e462f0() const;

    char pad00[0xdf];
    unsigned char cProcessLevel;
    PROCESS_TYPE_140dae940 GetProcessLevel() const { return static_cast<PROCESS_TYPE_140dae940>(cProcessLevel); }
};

class ActorMover_140dae940
{
public:
    bool FUN_140f1ff70(NiPoint3_140dae940 aTargetPoint, float afAngleTolerance);
};

class Actor_140dae940
{
public:
    bool FUN_140d89ba0() const;
    ActorMover_140dae940* FUN_140dadfb0() const;
    bool FUN_140dae940(NiPoint3_140dae940 aTargetPoint, float afAngleTolerance);

    char pad00[0x130];
    unsigned int pad130 : 14;
    unsigned int moveMode : 3;
    unsigned int pad131 : 15;
    char pad134[0x300 - 0x134];
    AIProcess_140dae940* pCurrentProcess;         // 0x300

    unsigned int GetMoveState() const { return moveMode; }
};

// src: reasoned from PC_PDB_2019 0x140dae940 names
bool Actor_140dae940::FUN_140dae940(NiPoint3_140dae940 aTargetPoint, float afAngleTolerance)
{
    bool bResult = true;
    if (FUN_140d89ba0())
    {
        unsigned int state = GetMoveState();
        if (state == 0 || state == 3)
        {
            AIProcess_140dae940* process = pCurrentProcess;
            PROCESS_TYPE_140dae940 level = process ? process->GetProcessLevel() : PROCESS_HIGH_140dae940;
            if (!process || level != PROCESS_HIGH_140dae940 || !process->FUN_140e462f0().iBits)
                bResult = FUN_140dadfb0()->FUN_140f1ff70(aTargetPoint, afAngleTolerance);
        }
    }
    return bResult;
}
}   // namespace f4m_140dae940

// @f4 0x140daea10
namespace f4m_140daea10 {
// src: PC_PDB_2019 0x140daea10
// Actor::RequestRotate(float afTargetAngle, float afAngleTolerance)

class TESObjectREFR;
class ActorMover;

template <uint32_t Size, uint64_t Index>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() : m_handle(0) {}

	uint32_t m_handle;
};

template <class T, class HandleType>
class BSPointerHandle
{
public:
	BSPointerHandle() : m_handle() {}

	operator bool() const { return 0 != m_handle.m_handle; }

	HandleType m_handle;
};

class AIProcess
{
public:
	uint8_t unk000[0xDF];
	uint8_t processLevel;

	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetPathLookAtTarget() const;
};

class ActorMover
{
public:
	bool RequestRotateActor(float afTargetAngle, float afAngleTolerance);
};

class Actor
{
public:
	bool IsMobile() const;
	bool RequestRotate(float afTargetAngle, float afAngleTolerance);
	ActorMover* GetCurrentActorMover() const;
	int32_t GetProcessLevel() const { return process ? process->processLevel : -1; }
	uint8_t unk000[0x130];
	uint32_t actorState;
	uint8_t unk134[0x300 - 0x134];
	AIProcess* process;
};

bool Actor::RequestRotate(float afTargetAngle, float afAngleTolerance)
{
	bool result = true;
	if (IsMobile())
	{
		uint32_t sitSleepState = (actorState >> 14) & 7;
		if (sitSleepState == 0 || sitSleepState == 3)
		{
			if (GetProcessLevel() != 0 || !process->GetPathLookAtTarget())
			{
				result = GetCurrentActorMover()->RequestRotateActor(afTargetAngle, afAngleTolerance);
			}
		}
	}

	return result;
}
}   // namespace f4m_140daea10

// @f4 0x140daeab0
namespace f4m_140daeab0 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
};

struct AIProcess
{
    ObjectRefHandle FUN_140e462f0();

    uint8_t unk000[0xdf];
    uint8_t processLevel;
};

struct MovementController
{
    bool FUN_140f20650(NiPoint3 position, void* target, float speed);
};

struct ActorState
{
    const void* const* vtable;
    uint32_t moveMode : 14;
    uint32_t flyState : 3;
    uint32_t lifeState : 4;
    uint32_t knockState : 4;
    uint32_t unk08 : 7;
    uint32_t flags0C;
};

struct Actor
{
    bool FUN_140d89ba0();
    MovementController* FUN_140dadfb0();
    bool FUN_140daeab0(const NiPoint3& position, void* target, float speed);

    // Without a process the actor counts as low process (3).
    uint32_t GetProcessLevel() const { return currentProcess ? currentProcess->processLevel : 3; }

    uint8_t unk000[0x128];
    ActorState actorState;
    uint8_t unk138[0x300 - 0x138];
    AIProcess* currentProcess;
};

bool Actor::FUN_140daeab0(const NiPoint3& position, void* target, float speed)
{
    bool result = true;
    if (FUN_140d89ba0()) {
        // Only when not flying or hovering.
        uint32_t state = actorState.flyState;
        if (state == 0 || state == 3) {
            if (GetProcessLevel() != 0 || currentProcess->FUN_140e462f0().handle == 0)
                result = FUN_140dadfb0()->FUN_140f20650(position, target, speed);
        }
    }
    return result;
}
}   // namespace f4m_140daeab0

// @f4 0x140daeb70
namespace f4m_140daeb70 {
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum PROCESS_TYPE { kInvalidProcess = -1, kHighProcess = 0 };

class AIProcess {
public:
    ObjectRefHandle GetPathLookAtTarget() const;
    PROCESS_TYPE GetProcessType() const { return static_cast<PROCESS_TYPE>(processType); }

private:
    char beforeProcessType[0xdf];
    uint8_t processType;
};

class BSPathingRequest;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

class ActorMover {
public:
    bool RequestRotateActor(float angle, BSTSmartPointer<BSPathingRequest>& request, float speed);
};

class Actor {
public:
    bool RequestRotate(float angle, BSTSmartPointer<BSPathingRequest>& request, float speed);
    bool IsMobile() const;
    ActorMover* GetCurrentActorMover() const;
    PROCESS_TYPE GetCurrentProcessType() const
    {
        return pCurrentProcess ? pCurrentProcess->GetProcessType() : kInvalidProcess;
    }

    bool CanRotate()
    {
        if (IsMobile()) {
            const unsigned flyState = (stateFlags >> 14) & 7;
            if (flyState == kNotFlying || flyState == kHovering) {
                const AIProcess* process = pCurrentProcess;
                if (GetCurrentProcessType() != kHighProcess || !process->GetPathLookAtTarget().value)
                    return true;
            }
        }
        return false;
    }

private:
    enum { kNotFlying = 0, kHovering = 3 };

    char beforeStateFlags[0x130];
    uint32_t stateFlags;
    char beforeCurrentProcess[0x300 - 0x134];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140daeb70
bool Actor::RequestRotate(float angle, BSTSmartPointer<BSPathingRequest>& request, float speed)
{
    bool rotated = true;
    if (CanRotate())
        rotated = GetCurrentActorMover()->RequestRotateActor(angle, request, speed);
    return rotated;
}
}   // namespace f4m_140daeb70

// @f4 0x140daec10
namespace f4m_140daec10 {
extern __declspec(thread) int DAT_146a8c9c0;

extern "C" void* DAT_1459d6fd0;
extern "C" bool FUN_140d89ba0(void* self);
extern "C" bool FUN_140d72ae0(void* self, bool flag);
extern "C" void* FUN_140dadfb0(void* self);
extern "C" bool FUN_140f1fc80(void* mover, float angle, float tolerance);

struct StateGuard
{
    int saved;
    StateGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x4a; }
    ~StateGuard() { DAT_146a8c9c0 = saved; }
};

struct Actor
{
    char gap[0x130];
    unsigned int flags;
    bool RotateActor(float afTargetAngle, float afAngleTolerance);
};

// src: PC_PDB_2019 0x140daec10
bool Actor::RotateActor(float afTargetAngle, float afAngleTolerance)
{
    StateGuard guard;
    if (!FUN_140d89ba0(this))
        return true;
    if (this != DAT_1459d6fd0 && FUN_140d72ae0(this, true))
        return true;
    unsigned int mode = (flags >> 0xe) & 7;
    if (mode != 0 && mode != 3)
        return true;
    void* mover = FUN_140dadfb0(this);
    return FUN_140f1fc80(mover, afTargetAngle, afAngleTolerance);
}
}   // namespace f4m_140daec10

// @f4 0x140daecd0
namespace f4m_140daecd0 {
extern float DAT_1437928f8;
extern float DAT_1437928e0;
extern float DAT_142c86928;
extern float DAT_142c81a7c;

class bhkCharacterController
{
public:
    char pad00[0x37c];
    float fValue;           // 0x37c
};

class AIProcess
{
public:
    bhkCharacterController* GetCharController();

    char pad00[0xdf];
    unsigned char bFlag;    // 0xdf
    unsigned int GetFlag() const { return bFlag; }
};

class Actor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual bool v192(bool flag);

    unsigned int CalcRestrictions(float afTime);

    char pad08[0x300 - 8];
    AIProcess* pCurrentProcess;     // 0x300
};

// src: PC_PDB_2019 0x140daecd0
unsigned int Actor::CalcRestrictions(float afTime)
{
    unsigned int result = 0;
    AIProcess* process = pCurrentProcess;
    unsigned int f = process ? process->GetFlag() : 0;
    if (process && !f && afTime >= DAT_1437928f8)
    {
        bhkCharacterController* cc = process->GetCharController();
        unsigned int flag;
        if (cc && !(DAT_142c81a7c * DAT_142c86928 >= cc->fValue))
            flag = 1;
        else
            flag = 0;
        if (afTime >= DAT_1437928e0)
            result = 8;
        if (v192(false) && flag)
            result |= 4;
        if (result && flag)
            result |= 3;
    }
    return result;
}
}   // namespace f4m_140daecd0

// @f4 0x140daeda0
namespace f4m_140daeda0 {
extern "C" unsigned long _tls_index;
extern "C" __declspec(thread) long g_146a8c9c0;

extern char DAT_1458d50b0;

class Actor;
class ActorMover;

class RefCountedBase
{
public:
    void** vtable;
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    T* ptr;
};

class ActorMover
{
public:
    void StopMoving(float aDeceleration);
    void ClearPath();
};

class Actor
{
public:
    char pad00[0xb8];
    void* unkB8;
    char padC0[0x130 - 0xc0];
    unsigned int uiFlags;

    void StopMoving(float afDecelerationMult);
    bool GetMount(NiPointer<Actor>& aMount) const;
    ActorMover* GetCurrentActorMover() const;
};

extern "C" void FUN_14081d3d0(void* aHolder, const void* aName, bool aValue);

// src: PC_PDB_2019 0x140daeda0
void Actor::StopMoving(float afDecelerationMult)
{
    struct { long old; } tlsState;
    tlsState.old = g_146a8c9c0;
    g_146a8c9c0 = 0x4a;

    if (unkB8)
    {
        if ((uiFlags >> 14 & 7) == 0 || (uiFlags >> 14 & 7) == 5)
        {
            NiPointer<Actor> spMount;
            spMount.ptr = 0;
            bool bMounted = GetMount(spMount);
            Actor* pMount = spMount.ptr;

            bool bSkip;
            if (bMounted)
            {
                unsigned int mountFlags = pMount->uiFlags;
                if ((mountFlags >> 14 & 7) != 0 && (mountFlags >> 14 & 7) != 5)
                    bSkip = true;
                else
                    bSkip = false;
            }
            else
                bSkip = false;

            if (pMount)
            {
                RefCountedBase* base = reinterpret_cast<RefCountedBase*>(reinterpret_cast<char*>(pMount) + 0x20);
                long remaining = _InterlockedExchangeAdd(&base->refCount, -1) - 1;
                if ((remaining & 0x3ff) == 0)
                {
                    void** vt = base->vtable;
                    reinterpret_cast<void (__fastcall *)(RefCountedBase*)>(vt[1])(base);
                }
            }
            if (!bSkip)
                GetCurrentActorMover()->StopMoving(afDecelerationMult);
        }
    }
    else
    {
        GetCurrentActorMover()->ClearPath();
    }

    FUN_14081d3d0(reinterpret_cast<char*>(this) + 0x48, &DAT_1458d50b0, false);
    g_146a8c9c0 = tlsState.old;
}
}   // namespace f4m_140daeda0

// @f4 0x140daeec0
namespace f4m_140daeec0 {
// The thread-local state (TLS offset 0x9c0).  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

// Runs the guarded operation.  src: reasoned name
extern "C" void* FUN_140dadfb0(void* a1);

// Consumes the result.  src: reasoned name
extern "C" void FUN_140f1f820(void* a1);

// Runs the operation with the thread-local state set to 0x4a.
// src: reasoned name
void FUN_140daeec0(void* self)
{
    int32_t old = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x4a;
    FUN_140f1f820(FUN_140dadfb0(self));
    DAT_146a8c9c0 = old;
}
}   // namespace f4m_140daeec0

// @f4 0x140daef10
namespace f4m_140daef10 {
extern char DAT_146594830;

struct Result_140daef10
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Notify();     // slot 5 (0x28)
};

struct Provider_140daef10
{
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual Result_140daef10* Find(void* key);    // slot 3 (0x18)
};

struct Target_140daef10
{
    bool FUN_140f20ee0() throw();
    bool FUN_140f20df0() throw();
};

class Owner_140daef10
{
public:
    void FUN_140daef10();
    Target_140daef10* FUN_140dadfb0() throw();

    char pad[0x318];
    Provider_140daef10* provider;   // 0x318
};

void Owner_140daef10::FUN_140daef10()
{
    Target_140daef10* t = FUN_140dadfb0();
    if (t->FUN_140f20ee0() && !t->FUN_140f20df0())
    {
        Result_140daef10* r = provider->Find(&DAT_146594830);
        if (r)
            r->Notify();
    }
}
}   // namespace f4m_140daef10

// @f4 0x140daef70
namespace f4m_140daef70 {
extern "C" unsigned int DAT_1467347b4; // _tls_index
// Thread-local marker at .tls + 0x9c0
extern "C" __declspec(thread) int DAT_146a8c9c0;

struct Actor; // src: PDB 1.10.155
struct BSPathingRequest; // src: PDB 1.10.155
struct BSPathingLocation; // src: PDB 1.10.155
struct BSPathingAvoidNodeArray; // src: PDB 1.10.155

struct BSTSmartPointerReq // src: PDB 1.10.155
{
  void *m_ptr;
};

struct NiRefObjectBase // src: PDB 1.10.155
{
  void *__vftable;
  volatile long m_uiRefCount;
};

struct BSHandleRefObjectBase : NiRefObjectBase // src: PDB 1.10.155
{
};

struct ActorBase // src: PDB 1.10.155
{
  void *__vftable;
  volatile long m_uiRefCount;
  char pad[0x10];
  BSHandleRefObjectBase BSHandleRefObject; // offset 0x18
};

struct NiPointerActorType // src: PDB 1.10.155
{
  ActorBase *m_pObject;
};

extern "C" void FUN_140e0f810(ActorBase *thisActor, NiPointerActorType *spActor); // Actor::GetControllingActor
extern "C" void FUN_140f219a0(ActorBase *pActor, void *aspRequest, void *aGoalLocation, float afTargetRadius, void *apAvoidNodes, bool abWalkingExitsOnly); // ActorMover::BuildRequest

// Saves the thread-local marker on construction.
struct TlsMarker
{
  int saved;
  TlsMarker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x4a; }
};

// Actor::BuildRequest  // src: PDB 1.10.155
void FUN_140daef70(
    ActorBase *thisActor,
    BSTSmartPointerReq *aspRequest,
    BSPathingLocation *aGoalLocation,
    float afTargetRadius,
    BSPathingAvoidNodeArray *apAvoidNodes,
    bool abWalkingExitsOnly)
{
  TlsMarker marker;
  NiPointerActorType spActor;
  spActor.m_pObject = nullptr;
  FUN_140e0f810(thisActor, &spActor);

  FUN_140f219a0(
      spActor.m_pObject,
      aspRequest,
      aGoalLocation,
      afTargetRadius,
      apAvoidNodes,
      abWalkingExitsOnly);

  ActorBase *pControllingActor = spActor.m_pObject;
  if (pControllingActor != nullptr)
  {
    BSHandleRefObjectBase *pHandleRef = &pControllingActor->BSHandleRefObject;
    long newRefCount = _InterlockedDecrement(&pHandleRef->m_uiRefCount);
    if ((newRefCount & 0x3FF) == 0)
    {
      ((void (__fastcall *)(BSHandleRefObjectBase *))((void **)pHandleRef->__vftable)[1])(pHandleRef);
    }
  }
  DAT_146a8c9c0 = marker.saved;
}
}   // namespace f4m_140daef70
