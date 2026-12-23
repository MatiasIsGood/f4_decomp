// src/f4staging/f4blk_1411d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1411dc0d0
namespace f4m_1411dc0d0 {
union NiPoint3
{
	struct
	{
		float x;
		float y;
		float z;
	};
};

struct BSPathingLocation
{
	NiPoint3 location;
	const void* navMesh;
	const void* navMeshes;
	void* cell;
	unsigned short triangle;
	unsigned char flags;
	unsigned char clientData;
};

static_assert(sizeof(BSPathingLocation) == 0x30, "BSPathingLocation layout");

extern "C" BSPathingLocation* FUN_1424891f0(BSPathingLocation*, const BSPathingLocation*);

struct BSPathingStart
{
	BSPathingLocation location;
	float tangent;

	void CopyLocationFrom(const BSPathingLocation* source)
	{
		const unsigned char clientData = location.clientData;
		FUN_1424891f0(&location, source);
		location.clientData = clientData;
	}
};

struct BSIntrusiveRefCounted
{
	volatile long uiRefCount;
};

struct BSPathingRequest : BSIntrusiveRefCounted
{
	virtual void DeleteThis(int flags);
	BSPathingStart start;
};

class CombatPathingRequest : public BSPathingRequest
{
};

struct CombatPathController;

template <class T>
struct NiPointer
{
	T* m_pObject;
};

struct CombatEventSource;

struct BSHandleRefObject
{
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;

	void DecRef()
	{
		const long refCount = _InterlockedDecrement(&m_uiRefCount);
		if ((refCount & 0x3ff) == 0)
			DeleteThis();
	}
};

struct ActorBase
{
	virtual ~ActorBase();
	unsigned char objectData[0x18];
};

struct Actor : ActorBase, BSHandleRefObject
{
	unsigned char actorData[0x328 - 0x30];
	CombatEventSource* pCombatController;
};

class CombatPath;
class CombatPathingRequest;

struct CombatPathStateChangeEvent
{
	Actor* pAttacker;
	CombatPath* pPath;
	unsigned int uiOldState;
	unsigned int uiNewState;
};

struct PathRestartLocals
{
	NiPointer<Actor> actor;
	unsigned char eventPadding[8];
	CombatPathStateChangeEvent event;
	BSPathingLocation location;
};

struct CombatObject
{
	virtual ~CombatObject();
	virtual void DeleteThis();
	virtual unsigned int GetObjectType();
	virtual void SaveGame(void*);
	virtual void LoadGame(void*);
	unsigned char objectData[8];
};

struct BSPathingRequest;

// src: PDB 1.10.155
template <class T>
struct CombatFlagsT
{
	int flags;
};

class CombatPath : public CombatObject
{
public:
	struct Handle
	{
		unsigned int bits;
	};

	enum STATE
	{
		kStateInterrupted = 6
	};

	enum SPEED
	{
		kSpeedNormal = 0
	};

	struct AITimer
	{
		unsigned int time;
		unsigned int flags;
	};

	Handle hActor;
	STATE eState;
	STATE eLastState;
	SPEED eSpeed;
	AITimer retryTimer;
	AITimer waitTimer;
	NiPointer<CombatPathController> spPathController;
	CombatFlagsT<int> pathFlags;

protected:
	void RestartInterruptedPath();  // src: PC_PDB_2019 0x1411dc0d0
	void UpdateRequest();           // src: PDB 1.10.155

private:
	virtual void Update();
	virtual void Queue();
	virtual void Start();
	virtual void* GetPathDestination(unsigned int);
	virtual bool GetPathDestination2(BSPathingLocation*);
	virtual bool GetPathDistance(float*);
	virtual bool CheckFinalPathSegment();
	virtual bool CalculatePathLocation(float, NiPoint3*);
	virtual void SetSpeed(float);
	virtual void SetSpeed2(SPEED);
	virtual void SetAccelerationDecelerationMult(float, float);
	virtual void* GetPathRequest(unsigned int);
	virtual CombatPathingRequest* GetRequest();
	virtual BSPathingRequest* GetPathingRequest();
	virtual unsigned int GetPathType();
	virtual unsigned int GetRequestType();
	virtual void BuildRequest(CombatFlagsT<int>);
	virtual void UpdateDestination();
	virtual void SetupDestination();
	virtual void SetupRequest();
	virtual bool StartRequest();
	virtual bool QueueRequest();
	virtual bool BuildPath();
	virtual CombatPathingRequest* CreateRequest();
	virtual CombatPathingRequest* CloneRequest();
};

struct CombatPathController : CombatObject
{
	NiPointer<CombatPathController> spNextController;

	virtual void Init(CombatPath*);
	virtual void Start(CombatPath*);
	virtual void Update(CombatPath*);
	virtual void Finish(CombatPath*);
	virtual void Fail(CombatPath*);
	virtual void Shutdown(CombatPath*);
};

struct CombatEventSource
{
	void* eventVtable;
	bool NotifyInternal(const CombatPathStateChangeEvent&);
};

extern "C" bool FUN_140023740(CombatPath::Handle*, NiPointer<Actor>*);
extern "C" void FUN_1411dba90(CombatPath*);
extern "C" bool FUN_1411e0460(CombatEventSource*, const CombatPathStateChangeEvent&);
extern "C" BSPathingLocation* FUN_142489110(BSPathingLocation*, const NiPoint3&, const NiPoint3&);
extern "C" void FUN_1424891c0(BSPathingLocation*);

static_assert(sizeof(CombatPath) == 0x40, "CombatPath layout");

// src: PC_PDB_2019 0x1411dc0d0
void CombatPath::RestartInterruptedPath()
{
	PathRestartLocals locals;
	CombatPath::Handle actorHandle;
	BSPathingRequest* pathingRequest = GetPathingRequest();
	if (pathingRequest != nullptr
		&& (_InterlockedIncrement(&pathingRequest->uiRefCount), (pathingRequest->start.location.flags & 2) > 0))
	{
		UpdateRequest();
		CombatPathingRequest* request = GetRequest();
		const BSPathingLocation* sourceLocation = FUN_142489110(
			&locals.location, pathingRequest->start.location.location, request->start.location.location);
		request = GetRequest();
		request->start.CopyLocationFrom(sourceLocation);
		FUN_1424891c0(&locals.location);
		Start();
	}
	else
	{
		const STATE oldState = eState;
		if (oldState != kStateInterrupted)
		{
			eState = kStateInterrupted;
			if (spPathController.m_pObject != nullptr)
			{
				CombatPathController* controller = spPathController.m_pObject;
				do
				{
					CombatPathController* nextController = controller->spNextController.m_pObject;
					controller->Fail(this);
					controller = nextController;
				} while (controller != nullptr);
			}

			actorHandle = hActor;
			locals.actor.m_pObject = nullptr;
			FUN_140023740(&actorHandle, &locals.actor);
			Actor* actor = locals.actor.m_pObject;
			if (actor)
			{
				CombatEventSource* combatController = actor->pCombatController;
				const unsigned int flags = pathFlags.flags;
				if (combatController && ((unsigned char)(flags >> 4) & 1) == 0)
				{
					CombatPathStateChangeEvent* stateEvent = &locals.event;
					stateEvent->pAttacker = actor;
					stateEvent->pPath = this;
					stateEvent->uiOldState = oldState;
					stateEvent->uiNewState = eState;
					FUN_1411e0460(combatController, *stateEvent);
				}

				actor->DecRef();
			}
		}
	}

	if (pathingRequest && _InterlockedDecrement(&pathingRequest->uiRefCount) == 0)
		pathingRequest->DeleteThis(1);
}
}   // namespace f4m_1411dc0d0

// @f4 0x1411dc280
namespace f4m_1411dc280 {
class CombatPath;
class MovementControllerNPC;
class CombatPath {
protected:
    void StartPath();
};
class MovementControllerNPC {
public:
    void SetSprinting(bool);
};

bool FUN_140023740(uint8_t *, uint8_t *);
uint8_t * FUN_140dadbf0(uint8_t *);

inline bool bit_5(uint32_t f) { return (f >> 5) & 1; }

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

// src: PC_PDB_2019 0x1411dc280
void CombatPath::StartPath()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    int64_t *v4;
    int64_t *v5;
    uint8_t *v6;
    uint32_t home_8;
    uint8_t *s18 [2];

    home_8 = *(uint32_t *)(self + 0x10);
    s18[0] = (uint8_t *)0x0;
    FUN_140023740((uint8_t *)&home_8, (uint8_t *)s18);
    v2 = s18[0];
    if (s18[0] != (uint8_t *)0x0) {
        if (!bit_5(*(uint32_t *)(self + 0x38))) {
            v6 = FUN_140dadbf0(s18[0]);
            ((MovementControllerNPC *)(*(uint8_t **)v6))->SetSprinting(*(int *)(self + 0x1c) == 7);
            v5 = *(int64_t **)(self + 0x30);
            while (v5 != (int64_t *)0x0) {
                v4 = (int64_t *)v5[2];
                (*(void (**)(int64_t *, uint8_t *))(*v5 + 0x30))(v5,self);
                v5 = v4;
            }
            *(uint32_t *)(self + 0x38) = *(uint32_t *)(self + 0x38) | 0x20;
        }
        DecRefCount(v2 + 0x20);
    }
    return;
}
}   // namespace f4m_1411dc280

// @f4 0x1411dc490
namespace f4m_1411dc490 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    int m10;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern float DAT_1437241e8;
extern "C" void* FUN_140023740(void*, void*);
extern "C" Object2* FUN_140dadbf0(void*);
extern "C" void FUN_140daeda0(void*, float);
extern "C" void FUN_140f285a0(void*, bool);

struct __declspec(align(16)) NiPointerActor
{
    Object3* ptr;
    NiPointerActor() : ptr(0) {}
};

void FUN_1411dc490(Object* apArg1, float apArg2)
{
    int hpref = apArg1->m10;
    NiPointerActor spactor;
    FUN_140023740(&hpref, &spactor);
    void* value12 = spactor.ptr;
    if (spactor.ptr != 0)
    {
        Object3* value4 = spactor.ptr;
        float value3 = apArg2;
        if (!(0.0f < value3))
        {
            value3 = DAT_1437241e8;
        }
        FUN_140daeda0(value4, value3);
        Object2* result3 = FUN_140dadbf0(value4);
        auto t1 = result3->m0;
        FUN_140f285a0(t1, false);
        Object4* sub = (Object4*)((uint8_t*)value4 + 0x20);
        long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ffu) == 0)
        {
            sub->vf1();
        }
        value12 = value4;
    }
}
}   // namespace f4m_1411dc490

// @f4 0x1411dc520
namespace f4m_1411dc520 {
// src: PC_PDB_2019 0x1411dc520

class CombatPath;
struct Actor;

extern "C" bool FUN_140023740(void* pHandle, void** ppOut);
extern "C" void FUN_1411e0460(void* pSource, const void* pEvent);

// Engine object base with an intrusive reference count (0x18 bytes).
struct RefObj {
    virtual void Unknown0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;   // +0x08
};

// Receives combat events for an actor.
struct CombatEventSource;

struct Actor {
    void* m_pUnk00;               // +0x00
    void* m_pUnk08;               // +0x08
    void* m_pUnk10;               // +0x10
    void* m_pUnk18;               // +0x18
    RefObj m_refObject;           // +0x20
};

// The controller that owns the path while it is running. The two virtual slots this
// function reaches are the ones that register and unregister a path.
class CombatPathController {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void RemovePath(CombatPath* pPath);   // +0x40
    virtual void AddPath(CombatPath* pPath);      // +0x48
    void* m_pUnk08;                               // +0x08
    CombatPathController* m_pNext;                // +0x10
};

struct AITimer {
    float fTime;
    unsigned int uFlags;
};

struct CombatFlagBits {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int bNotifyStateChange : 1;   // bit 4
    unsigned int uRest : 27;
};

union CombatFlagsT {
    unsigned int uValue;
    CombatFlagBits bits;
};

// The engine smart pointer the handle manager hands out: the tracked object plus the
// manager's companion word.
class NiPointerActor {
public:
    Actor* m_pPointer;    // +0x00
    void* m_pUnk08;       // +0x08
};

struct CombatPathStateChangeEvent {
    Actor* pActor;
    CombatPath* pPath;
    int eLastState;
    int eState;
};

class CombatObject {
public:
    void* m_pUnk00;               // +0x00
    void* m_pUnk08;               // +0x08
};

class CombatPath : public CombatObject {
public:
    enum STATE {
        STATE_NONE = 0,
        STATE_INITIALIZING = 1,
        STATE_WAITING = 2,
        STATE_PATHING = 3,
        STATE_COMPLETE = 4,
        STATE_STOPPED = 5,
        STATE_ACTIVE = 6
    };

    void SetState(STATE aeState);

    unsigned int hActor;                     // +0x10
    STATE eState;                            // +0x14
    STATE eLastState;                        // +0x18
    int eSpeed;                              // +0x1c
    AITimer RetryTimer;                      // +0x20
    AITimer WaitTimer;                       // +0x28
    CombatPathController* spPathController;  // +0x30
    CombatFlagsT Flags;                      // +0x38
};

void CombatPath::SetState(STATE aeState)
{
    const STATE eOldState = eState;
    if (eOldState == aeState)
        return;

    eState = aeState;

    switch (aeState) {
    case STATE_WAITING:
        RetryTimer.fTime = -3.402823466e+38F;
        break;
    case STATE_STOPPED:
        {
            CombatPathController* pController = spPathController;
            while (pController) {
                CombatPathController* pNext = pController->m_pNext;
                pController->RemovePath(this);
                pController = pNext;
            }
        }
        break;
    case STATE_ACTIVE:
        {
            CombatPathController* pController = spPathController;
            while (pController) {
                CombatPathController* pNext = pController->m_pNext;
                pController->AddPath(this);
                pController = pNext;
            }
        }
        break;
    }

    unsigned int hActorCopy = hActor;
    NiPointerActor spactor;
    spactor.m_pPointer = NULL;
    FUN_140023740(&hActorCopy, (void**)&spactor.m_pPointer);

    Actor* pActor = spactor.m_pPointer;
    if (pActor) {
        CombatEventSource* pSource = *(CombatEventSource**)((char*)pActor + 0x328);
        const bool bSuppressEvent = ((Flags.uValue >> 4) & 1) != 0;
        if (pSource && !bSuppressEvent) {
            CombatPathStateChangeEvent event;
            event.pActor = pActor;
            event.pPath = this;
            event.eLastState = eOldState;
            event.eState = eState;
            FUN_1411e0460(pSource, &event);
        }

        RefObj* pRef = &pActor->m_refObject;
        if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3FF) == 0)
            pRef->DeleteThis();
    }
}
}   // namespace f4m_1411dc520

// @f4 0x1411dc630
namespace f4m_1411dc630 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
void FUN_1411dc630(UnknownRecord* record, int value)
{
    record->unk18 = value;
}
}   // namespace f4m_1411dc630

// @f4 0x1411dc640
namespace f4m_1411dc640 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A combat path request with several weighted goals.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathRequestWeightedMultiGoal();

    void* actor;
    BSTArray goals;
};

// src: modding community (Buffout 4 PDB)
CombatPathRequestWeightedMultiGoal::CombatPathRequestWeightedMultiGoal() : actor(0)
{
}
}   // namespace f4m_1411dc640

// @f4 0x1411dc680
namespace f4m_1411dc680 {
extern "C" {
    void FUN_1411dfc60(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
};

TargetObject* FUN_1411dc680(TargetObject* self) {
    self->unk_field_0 = 0;
    FUN_1411dfc60(&self->unk_field_1);
    return self;
}
}   // namespace f4m_1411dc680

// @f4 0x1411dc6b0
namespace f4m_1411dc6b0 {
class CombatPath;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(Allocator::data)[index]; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(Allocator::data)[index]; }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

class BSNavmeshInfo;
class BSPathingCell;

class BSPathingLocation {
    NiPoint3 location;
    const BSNavmeshInfo* navMesh;
    const BSTArray<const BSNavmeshInfo*>* navMeshes;
    BSTSmartPointer<BSPathingCell> cell;
    uint16_t triangle;
    uint8_t flags;
    uint8_t clientData;
};

class CombatPathingLocationWeightedGoal {
    BSPathingLocation location;
    float goalRadius;

public:
    __declspec(align(8)) float weight;
};

static_assert(sizeof(CombatPathingLocationWeightedGoal) == 0x40, "Weighted goal size");

class CombatPathingRequestMultiGoal {
public:
    void SetGoalWeight(unsigned int index, float weight)
    {
        typedef BSTArray<CombatPathingLocationWeightedGoal> GoalArray;
        GoalArray& goals = *reinterpret_cast<GoalArray*>(reinterpret_cast<char*>(this) + 0x168);
        goals[index].weight = weight;
    }
};

template <class Request>
class CombatPathRequest {
protected:
    BSTSmartPointer<Request> spRequest;
};

class CombatPathRequestWeightedMultiGoal : public CombatPathRequest<CombatPathingRequestMultiGoal> {
public:
    void SetupRequest(CombatPath* path);

private:
    BSTArray<float> goalWeights;
};

// src: PC_PDB_2019 0x1411dc6b0
void CombatPathRequestWeightedMultiGoal::SetupRequest(CombatPath*)
{
    CombatPathingRequestMultiGoal* request = spRequest.operator->();
    for (unsigned int index = 0; index < goalWeights.size; ++index)
        request->SetGoalWeight(index, goalWeights[index]);
}
}   // namespace f4m_1411dc6b0

// @f4 0x1411dc7e0
namespace f4m_1411dc7e0 {
struct RecordReader;
struct IDArray
{
    uint32_t* entries;
};
struct SavedIDs
{
    void* vtable;
    IDArray ids;
};

void FUN_1411e1dd0(SavedIDs* saved);
uint32_t FUN_140d06dc0(RecordReader* reader);
void FUN_1400dd1f0(IDArray* ids, uint32_t count);
void FUN_140d06e20(RecordReader* reader, uint32_t* entry, uint32_t size, uint32_t chunkSize);

void FUN_1411dc7e0(SavedIDs* saved, RecordReader* reader)
{
    FUN_1411e1dd0(saved);
    const uint32_t count = FUN_140d06dc0(reader);
    FUN_1400dd1f0(&saved->ids, count);
    for (uint32_t index = 0; index < count; ++index)
    {
        FUN_140d06e20(reader, &saved->ids.entries[index], sizeof(uint32_t), sizeof(uint32_t));
    }
}
}   // namespace f4m_1411dc7e0

// @f4 0x1411dc9d0
namespace f4m_1411dc9d0 {
struct BSPathingSolution
{
    volatile long refCount;
};

struct BSPathingRequest
{
    virtual void vf0(int);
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
    virtual void vf11(BSPathingSolution**);
    virtual void vf12();
    virtual void vf13(int);
    long refCount;
    uint32_t unk_c;
    uint8_t loc1[0x48];
    uint8_t loc2[0x48];
};

struct BSActorPathingMessageQueue
{
    long refCount;
};

struct QueuedPathData
{
    BSActorPathingMessageQueue* m0;
    BSPathingRequest* m8;
    BSPathingSolution* m10;
};

struct CombatPath;

struct CombatPathRequestStraightPath
{
    BSPathingRequest* request;

    bool FUN_1411dc9d0(CombatPath* apPath);
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_145a5c770;

extern "C" void* FUN_14000da30(void*, int);
extern "C" void* FUN_1411df200(void*, void*, void*);
BSPathingSolution* FUN_1411f8a10(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
extern "C" void FUN_14249c4f0(void*);

static inline void FreePathingSolution(BSPathingSolution* p)
{
    if (p)
    {
        if (_InterlockedDecrement((long*)&p->refCount) == 0)
        {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, p, 0);
        }
    }
}

bool CombatPathRequestStraightPath::FUN_1411dc9d0(CombatPath* apPath)
{
    BSPathingRequest* r0 = this->request;
    BSPathingSolution* sppath = FUN_1411f8a10(r0->loc1, r0->loc2);
    if (sppath)
    {
        _InterlockedIncrement((long*)&sppath->refCount);
    }
    this->request->vf11(&sppath);
    this->request->vf13(0);
    BSPathingRequest* req = this->request;
    if (req)
    {
        _InterlockedIncrement(&req->refCount);
    }
    void* mgr = DAT_145a5c770;
    QueuedPathData queued;
    queued.m0 = 0;
    queued.m8 = 0;
    queued.m10 = 0;
    if (req)
    {
        _InterlockedIncrement(&req->refCount);
        queued.m8 = req;
    }
    BSPathingSolution* sol = sppath;
    if (sol)
    {
        _InterlockedIncrement((long*)&sol->refCount);
        queued.m10 = sol;
    }
    FUN_1411df200(mgr, apPath, &queued);
    if (queued.m10)
    {
        if (_InterlockedDecrement((long*)&queued.m10->refCount) == 0)
        {
            FUN_14249c4f0(queued.m10);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, queued.m10, 0);
        }
    }
    if (queued.m8)
    {
        if (_InterlockedDecrement(&queued.m8->refCount) == 0)
        {
            queued.m8->vf0(1);
        }
    }
    if (queued.m0)
    {
        if (_InterlockedDecrement(&queued.m0->refCount) == 0)
        {
            FUN_14000da30(queued.m0, 1);
        }
    }
    if (req)
    {
        if (_InterlockedDecrement(&req->refCount) == 0)
        {
            req->vf0(1);
        }
    }
    FreePathingSolution(sppath);
    return true;
}
}   // namespace f4m_1411dc9d0

// @f4 0x1411dcb80
namespace f4m_1411dcb80 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1411dcb80(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1411dcb80

// @f4 0x1411dcba0
namespace f4m_1411dcba0 {
struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
    uint8_t unknown00c[0x134];
    uint32_t unknown140;
};

struct Inner
{
    uint8_t unknown000[0x168];
    RefCounted* unknown168;
};

struct Outer
{
    Inner* unknown000;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint32_t unknown010;
};

void FUN_1411dcba0(Outer* object, const Source* source)
{
    RefCounted* target = object->unknown000->unknown168;
    if (target != 0)
        _InterlockedIncrement(&target->refCount);
    uint32_t value = source->unknown010;
    target->unknown140 = value;
    if (_InterlockedDecrement(&target->refCount) == 0)
        target->unknown000(1);
}
}   // namespace f4m_1411dcba0

// @f4 0x1411dcbe0
namespace f4m_1411dcbe0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_1411dcbe0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_1411dcbe0

// @f4 0x1411dcc00
namespace f4m_1411dcc00 {
extern "C" void* FUN_1411dcc00(void* dest, float val)
{
    struct Target {
        uint64_t unk00;
        float val;
    };

    Target* target = reinterpret_cast<Target*>(dest);
    target->val = val;
    target->unk00 = 0;

    return dest;
}
}   // namespace f4m_1411dcc00

// @f4 0x1411dcc20
namespace f4m_1411dcc20 {
extern "C" void FUN_1411dcc20(void* self, void* param_rdx)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(self);
    void** vtable = *reinterpret_cast<void***>(obj);
    uint8_t* ref = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(vtable) + 0x168);
    if (ref != nullptr) {
        _InterlockedIncrement(reinterpret_cast<long*>(ref + 8));
    }
    *reinterpret_cast<uint32_t*>(ref + 0x160) = *reinterpret_cast<uint32_t*>(obj + 8);
    *reinterpret_cast<uint32_t*>(ref + 0x140) = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param_rdx) + 0x10);
    if (_InterlockedDecrement(reinterpret_cast<long*>(ref + 8)) == 0) {
        void** vt = *reinterpret_cast<void***>(ref);
        typedef void (*ReleaseFunc)(void*, int);
        ReleaseFunc func = reinterpret_cast<ReleaseFunc>(vt[0]);
        func(ref, 1);
    }
}
}   // namespace f4m_1411dcc20

// @f4 0x1411dcd20
namespace f4m_1411dcd20 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void FUN_1411e1d30();
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_1411dcd20(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1411e1d30();
	FUN_140d06e20(auiArg1, &apThis->k8, 4, 4);
}
}   // namespace f4m_1411dcd20

// @f4 0x1411dcd60
namespace f4m_1411dcd60 {
void** FUN_1411dcd60(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace f4m_1411dcd60

// @f4 0x1411dcd80
namespace f4m_1411dcd80 {
extern "C" void FUN_14000a8a0(void* self);
extern "C" uint32_t DAT_1438cce04;

struct Cls_1411dcd80 {
    void* unk00;
    uint32_t unk08;
    float f0c;
    uint32_t unk10;
    float f14;
};

extern "C" Cls_1411dcd80* FUN_1411dcd80(Cls_1411dcd80* self, void* a2, float a3, uint32_t a4, float a5)
{
    self->unk00 = nullptr;
    (&self->unk08)[0] = 0;
    self->f0c = a3;
    self->f14 = a5;
    self->unk10 = a4;
    if (a2 != nullptr && (*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(a2) + 0x28) & 0x3FF) == 0) {
        (&self->unk08)[0] = DAT_1438cce04;
        return self;
    }
    FUN_14000a8a0(&a5);
    (&self->unk08)[0] = *reinterpret_cast<uint32_t*>(&a5);
    return self;
}
}   // namespace f4m_1411dcd80
