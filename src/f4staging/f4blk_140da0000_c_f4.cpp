// src/f4staging/f4blk_140da0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140dac560
namespace f4m_140dac560 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle {
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

struct BSIntrusiveRefCounted {
    mutable volatile long refCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }
private:
    char requestData[0x140 - 0xc];
};

class PathingRequest : public BSPathingRequest {};
class PathingRequestFly : public PathingRequest {
public:
    BSPointerHandle<TESObjectREFR> hConditionSubject;

private:
    char flightData[0x1c];
};

class PathingRequestFlyTakeOff : public PathingRequestFly {
public:
    static PathingRequestFlyTakeOff* Create();
};
static_assert(sizeof(PathingRequestFlyTakeOff) == 0x160, "Takeoff request layout");
extern "C" PathingRequestFlyTakeOff* FUN_1407960a0(void* storage);

inline PathingRequestFlyTakeOff* PathingRequestFlyTakeOff::Create()
{
    void* storage = MemoryManager::GetSingleton().Allocate(sizeof(PathingRequestFlyTakeOff), 0, false);
    return storage ? FUN_1407960a0(storage) : nullptr;
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
    template <class T> static void Release(T* ptr)
    {
        if (ptr)
            ptr->DecRef();
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer(T* ptr) : ptr(ptr) { if (ptr) Policy::Acquire(ptr); }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, Policy>& other) : ptr(other.get())
    {
        if (ptr)
            Policy::Acquire(ptr);
    }
    ~BSTSmartPointer() { Policy::Release(ptr); }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class BSNavmeshInfo;
class BSPathingCell;
template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray;
class BSPathingLocation {
public:
    ~BSPathingLocation();

private:
    float location[3];
    const BSNavmeshInfo* navMesh;
    const BSTArray<const BSNavmeshInfo*>* navMeshes;
    BSTSmartPointer<BSPathingCell> cell;
    uint16_t triangle;
    uint8_t flags;
    uint8_t clientData;
};

class Actor : public TESObjectREFR {
public:
    bool HasRequestedFlight();
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& request);
    void RequestFlight();
};

class Pathing {
public:
    BSPathingLocation MakePathingLocation(const Actor* actor);
};
extern Pathing* DAT_1458cd038;
extern const float DAT_142c48d68; // Maximum pathing radius.

class BSPathingAvoidNodeArray;
class ActorMover {
public:
    static void BuildRequest(Actor* actor, const BSTSmartPointer<BSPathingRequest>& request,
        const BSPathingLocation& location, float radius, BSPathingAvoidNodeArray* avoidNodes, bool allowIncomplete);
};

// src: PC_PDB_2019 0x140dac560
void Actor::RequestFlight()
{
    if (!HasRequestedFlight()) {
        BSTSmartPointer<PathingRequestFlyTakeOff> request = PathingRequestFlyTakeOff::Create();
        request->hConditionSubject = GetHandle();
        ActorMover::BuildRequest(this, request, DAT_1458cd038->MakePathingLocation(this), DAT_142c48d68, nullptr, false);
        SetPathfindingGoal(request);
    }
}
}   // namespace f4m_140dac560

// @f4 0x140dac6c0
namespace f4m_140dac6c0 {
struct SmartPointer;

struct PathRequest {
    virtual void DeleteThis(int flag);
    virtual int GetId();
    virtual void vf2();
    virtual void vf3();
    virtual int CheckRequest(SmartPointer& request);
    long m_refCount;
};

struct SmartPointer {
    PathRequest* m_ptr;
    SmartPointer() : m_ptr(nullptr) {}
    static void Release(PathRequest* p) {
        if (p != nullptr) {
            if (_InterlockedDecrement(&p->m_refCount) == 0) {
                p->DeleteThis(1);
            }
        }
    }
    ~SmartPointer() {
        Release(m_ptr);
    }
};

struct MovementControllerNPC {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual PathRequest* GetCurrentPathingRequest(void* name);
};

struct Actor {
    uint8_t pad0[0x318];
    MovementControllerNPC* spMovementController;
    bool FUN_140dac6c0();
};

extern unsigned char DAT_146594838[];

void* FUN_140dadfb0(void* self);
void FUN_140f21130(void* mover, void* request);
int FUN_140796180();

bool Actor::FUN_140dac6c0()
{
    __declspec(align(8u)) SmartPointer sprequest;
    
    FUN_140f21130((FUN_140dadfb0(this)), &sprequest);

    
    
    PathRequest* pPath = (spMovementController != nullptr) ? spMovementController->GetCurrentPathingRequest(DAT_146594838) : nullptr;

    bool result = (&sprequest.m_ptr)[0] != nullptr &&
                  (&sprequest.m_ptr)[0]->GetId() == FUN_140796180() &&
                  pPath != nullptr &&
                  pPath->CheckRequest(sprequest) == 0;
    return result;
}
}   // namespace f4m_140dac6c0

// @f4 0x140dac770
namespace f4m_140dac770 {
class TESForm {
public:
    virtual ~TESForm();

private:
    char formFields[0x18];
};

class TESObjectREFR : public TESForm {
protected:
    char referenceFields[0xc0 - sizeof(TESForm)];
    __declspec(align(16)) NiPoint3 angle;
    __declspec(align(16)) NiPoint3 position;
};

class BSIntrusiveRefCounted {
protected:
    mutable volatile long refCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest() throw();
    virtual uint32_t GetType() const;

    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

private:
    char requestFields[0x140 - 0xc];
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

private:
    const char* data;
};

class TESIdleForm : public TESForm {
public:
    char idleFields[0x50 - sizeof(TESForm)];
    BSFixedString eventName;
};

class PathingRequest : public BSPathingRequest {};

class PathingRequestFly : public PathingRequest {
public:
    uint32_t conditionSubjectHandle;
    uint32_t flightFlags;
    TESIdleForm* flightIdle;
};

extern "C" uint32_t FUN_140796180();

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* object) { object->DecRef(); }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object)
            Policy::Release(object);
    }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class BGSAction : public TESForm {};

class ActionInput {
public:
    enum ACTIONPRIORITY { kNormal };

    struct Data {
        Data() : value(0.0f) {}
        union {
            float value;
            uint32_t equipIndex;
        };
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data);

private:
    char inputFields[0x20];
};

class ActionOutput {
public:
    enum SequenceType { kNoSequence };

    ActionOutput() : sequenceType(kNoSequence), idleSequence(nullptr), selectedIdle(nullptr), sequenceIndex(0) {}

    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    uint32_t sequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() {}

protected:
    BGSActionData(TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, const Data& data)
        : ActionInput(kNormal, subject, action, target, data), flags(0) {}

private:
    uint32_t flags;
};

class TESActionData : public BGSActionData {
public:
    virtual ~TESActionData() {}

    TESActionData(TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, const Data& data)
        : BGSActionData(subject, action, target, data) {}
};

static_assert(sizeof(TESActionData) == 0x60, "TESActionData layout");

class ActorMediator {
public:
    bool DoAction(BGSActionData& actionData);
};

extern ActorMediator* DAT_145aa4710;

class ActorMover {
public:
    bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& request) const;
};

enum DEFAULT_OBJECT { kActionStartFlight = 0x4d, kTotalDefaultObjects = 0x18a };

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    TESForm* objects[kTotalDefaultObjects];
};

enum FLY_STATE { kTakingOff = 1 };

class Actor : public TESObjectREFR {
public:
    void StartFlight(FLY_STATE newState);
    bool SetFlyState(FLY_STATE newState);
    ActorMover* GetCurrentActorMover() const;

protected:
    void SetupGraphTweener(const NiPoint3& targetPosition, const NiPoint3& targetRotation);
};

// src: PC_PDB_2019 0x140dac770
void Actor::StartFlight(FLY_STATE newState)
{
    if (newState != kTakingOff)
        SetFlyState(newState);

    BGSDefaultObjectManager& defaults = BGSDefaultObjectManager::QInstance();
    const ActionInput::Data input;
    TESActionData actionData(this, static_cast<BGSAction*>(defaults.objects[kActionStartFlight]), nullptr, input);
    BSTSmartPointer<BSPathingRequest> request;
    GetCurrentActorMover()->GetCurrentRequest(request);
    if (request.get() && request->GetType() == FUN_140796180()) {
        const PathingRequestFly* flight = static_cast<const PathingRequestFly*>(request.get());
        if (flight && flight->flightIdle)
            actionData.animEvent = flight->flightIdle->eventName;
    }

    __declspec(align(16)) NiPoint3 targetRotation = {0.0f, 0.0f, angle.z};
    SetupGraphTweener(position, targetRotation);
    DAT_145aa4710->DoAction(actionData);
}
}   // namespace f4m_140dac770

// @f4 0x140dacd80
namespace f4m_140dacd80 {
class TESObjectREFR;
class NiAVObject;

class BSHandleRefObject
{
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&iRefCount) & 0x3ff) == 0)
			DeleteThis();
	}

	volatile long iRefCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	T* operator->() const { return m_pObject; }
	operator T*() const { return m_pObject; }

	T* m_pObject;
};

class BSIntrusiveRefCounted
{
public:
	volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Release(T* apObject)
	{
		if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
			delete apObject;
	}
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		T* p = pPtr;
		if (p)
			RefCount::Release(p);
	}
	T* operator->() const { return pPtr; }
	operator T*() const { return pPtr; }

	T* pPtr;
};

bool FUN_14000ac90(const unsigned int* ahHandle, NiPointer<TESObjectREFR>& aspObject);

inline NiPointer<TESObjectREFR> LookUpRef(const unsigned int& ahHandle)
{
	TESObjectREFR* p = 0;
	FUN_14000ac90(&ahHandle, *reinterpret_cast<NiPointer<TESObjectREFR>*>(&p));
	NiPointer<TESObjectREFR> sp;
	sp.m_pObject = p;
	return sp;
}

// Collision filter info: layer in the low bits, system group in the high 16 bits.
class CFilter
{
public:
	CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}

	unsigned int GetSystemGroup() const { return reinterpret_cast<const unsigned short*>(&uiFilter)[1]; }
	void SetSystemGroup(unsigned int auiGroup) { uiFilter = (uiFilter & 0xffff) | (auiGroup << 16); }

	unsigned int uiFilter;
};

class bhkNPCollisionObject
{
public:
	virtual void v00();
	CFilter GetCollisionFilterInfo() const;
};

enum COL_LAYER
{
	COL_LAYER_UNIDENTIFIED = 0,
};

class bhkCharacterController : public bhkNPCollisionObject
{
public:
	virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
	virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
	virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
	virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
	virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
	virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
	virtual void SetCollisionFilterInfo(CFilter aFilter);
};

namespace bhkUtilFunctions
{
	bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
	void SetLayerAndGroup(NiAVObject* apObject, COL_LAYER aeLayer, unsigned int auiGroup);
}

class AIProcess
{
public:
	bhkCharacterController* GetCharController();
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
	virtual ~BSPathingRequest();
	virtual unsigned int GetClassType() const;
};

unsigned int FUN_1407932a0();

class PathingRequestFlyAction : public BSPathingRequest
{
public:
	char pad10[0x154];
	unsigned int hTarget;
	char pad168[0x2c];
	unsigned int uiOriginalGroup;
};

class ActorMover
{
public:
	bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& arRequest) const;
};

class TESObjectREFR
{
public:
	virtual NiAVObject* Get3D() const;

	char pad8[0x12];
	unsigned char formType;
	char pad1b[5];
	BSHandleRefObject handleRefObject;

	void DecRefCount() { handleRefObject.DecRefCount(); }
};

class Actor : public TESObjectREFR
{
public:
	ActorMover* GetCurrentActorMover() const;
	void ConfigureFlightActionCollision(bool abSetting);

	__forceinline unsigned int GetCollisionGroup() const
	{
		bhkCharacterController* controller = currentProcess ? currentProcess->GetCharController() : 0;
		return (controller ? controller->GetCollisionFilterInfo() : CFilter(0)).GetSystemGroup();
	}

	char pad30[0x2d0];
	AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140dacd80
void Actor::ConfigureFlightActionCollision(bool abSetting)
{
	BSTSmartPointer<BSPathingRequest> sprequest;
	GetCurrentActorMover()->GetCurrentRequest(sprequest);
	if (sprequest && sprequest->GetClassType() == FUN_1407932a0())
	{
		PathingRequestFlyAction* flyAction = static_cast<PathingRequestFlyAction*>(sprequest.pPtr);
		unsigned int group;
		if (abSetting)
			group = GetCollisionGroup();
		else
			group = flyAction->uiOriginalGroup;
		NiPointer<TESObjectREFR> sptarget = LookUpRef(flyAction->hTarget);
		if (sptarget)
		{
			Actor* targetActor = sptarget->formType == 0x41 ? static_cast<Actor*>(sptarget.m_pObject) : 0;
			NiAVObject* target3D = sptarget->TESObjectREFR::Get3D();
			if (abSetting)
			{
				unsigned int originalGroup = 0;
				if (targetActor)
					originalGroup = targetActor->GetCollisionGroup();
				else
				{
					bhkNPCollisionObject* collisionObject = bhkUtilFunctions::FindFirstCollisionObject(target3D);
					if (collisionObject)
						originalGroup = collisionObject->GetCollisionFilterInfo().GetSystemGroup();
				}
				flyAction->uiOriginalGroup = originalGroup;
			}
			if (targetActor && targetActor->currentProcess)
			{
				bhkCharacterController* controller = targetActor->currentProcess->GetCharController();
				if (controller)
				{
					CFilter filter = controller->GetCollisionFilterInfo();
					filter.SetSystemGroup(group);
					controller->SetCollisionFilterInfo(filter);
				}
			}
			if (target3D)
				bhkUtilFunctions::SetLayerAndGroup(target3D, COL_LAYER_UNIDENTIFIED, group);
		}
	}
}
}   // namespace f4m_140dacd80
