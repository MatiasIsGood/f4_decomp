// src/f4staging/f4blk_1406f0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include <cmath>

// @f4 0x1406f3470
namespace f4m_1406f3470 {
// src: PC_PDB_2019 0x1406f3470

class Actor
{
public:
    int32_t FUN_140d7a580();
};

class BGSPackage;

// One package data value: bools keep their value in bit 1 of the flags byte, numbers and forms at +0x10.
struct PackageDataValue
{
    bool GetBool() const
    {
        return (flags >> 1) & 1;
    }

    void* vtable;
    uint8_t flags;
    uint8_t padding09[7];
    union
    {
        float number;
        void* object;
    };
};

struct BGSProcessParams
{
    Actor* actor;
    void* target;
    BGSPackage* package;
};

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
};

class ExtraDataList;

// The 0x20 handle-reference base of a reference: a vtable (DeleteThis at slot 1) and the handle/reference count.
class HandleRefObject
{
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct PatrolRefData
{
    float idleTime;
};

class ExtraDataList
{
public:
    class TESObjectREFR* FUN_14008dc80(class BGSKeyword* keyword, bool allowCleared) const;
    PatrolRefData* FUN_140093b50() const;
};

class TESObjectREFR
{
public:
    static TESObjectREFR* FromHandleRef(HandleRefObject* object)
    {
        return reinterpret_cast<TESObjectREFR*>(reinterpret_cast<uint8_t*>(object) - 0x20);
    }

    uint8_t unknown00[0x20];
    HandleRefObject handleRef;
    uint8_t unknown30[0x100 - 0x30];
    ExtraDataList* extraList;
};

// An owning reference pointer; the reference count lives in the handle-reference base.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        if (m_pObject != object)
        {
            if (object)
            {
                _InterlockedIncrement(&object->handleRef.refCount);
            }
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
            {
                previous->handleRef.DecRefHandle();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// One slot of the global handle table: the age and in-use bits, and the object's handle-reference base.
struct HandleEntry
{
    uint32_t bits;
    HandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer)
{
    const uint32_t value = handle.handle;
    if (value == 0)
    {
        pointer = 0;
        return false;
    }

    const uint32_t index = value & 0x1fffff;
    const HandleEntry& entry = DAT_1438cd030[index];
    pointer = entry.object ? T::FromHandleRef(entry.object) : 0;
    if ((entry.bits & 0x4000000) != 0 && (entry.bits & 0x3e00000) == (value & 0x3e00000) &&
        (static_cast<uint32_t>(pointer.m_pObject->handleRef.refCount) >> 11) == index)
    {
        return true;
    }
    pointer = 0;
    return false;
}

inline NiPointer<TESObjectREFR> GetReferencePointer(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> pointer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, pointer);
    return pointer;
}

class IPackageDataAIWorldLocationHandle;
class TESWorldSpace;
class TESObjectCELL;
class BGSWorldLocation;
struct NiPoint3;

// The location a procedure works around (slot order from the game's location vtables).
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const = 0;
    virtual void RecycleChildren() const = 0;
    virtual bool IsRefInSameSpace(TESObjectREFR* ref) const = 0;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* ref) const = 0;
    virtual bool IsRefAt(TESObjectREFR* ref) const = 0;
    virtual float GetRadius() const = 0;
    virtual const NiPoint3* GetCenter() const = 0;
    virtual TESObjectCELL* GetParentCell() const = 0;
    virtual TESWorldSpace* GetWorldSpace() const = 0;
    virtual float GetOuterBoundRadius() const = 0;
    virtual float GetInnerRadius() const = 0;
    virtual bool IsMobile() const = 0;
    virtual bool GetPathingShouldOrientAtEnd() const = 0;
    virtual bool GetUseCenter() const = 0;
    virtual float GetHeading() const = 0;
    virtual bool GetWorldLocation(BGSWorldLocation& location) const = 0;
    virtual bool CanBeReached() const = 0;
    virtual BSPointerHandle<TESObjectREFR> GetReference() const = 0;
    virtual bool IsValid() const = 0;
};


struct PatrolIdleTime
{
    float seconds;
};

struct SandboxExecState
{
    void* vtable;
    uint8_t unknown08[0x38];
    const IAIWorldLocation* location;
    void* useFurniture;
    uint8_t unknown50[0x14];
    uint32_t flags;
    uint8_t unknown68[0x38];
    PatrolIdleTime patrolIdle;
    uint8_t unknownA4[0xc];
    float minWanderRadius;
    float maxWanderRadius;
    uint8_t unknownB8[0x18];
    float energy;
    float searchRadius;
    uint8_t unknownD8[0xf];
    bool preferPreferredPath;
    bool hasPatrolIdle;
    uint8_t unknownE9;
    bool noIdleChatter;
    bool joinScenes;

    void SetFlag(uint32_t flag, bool value)
    {
        if (value)
        {
            flags |= flag;
        }
        else
        {
            flags &= ~flag;
        }
    }
    bool GetFlag(uint32_t flag) const
    {
        return (flags & flag) != 0;
    }
};

class BGSProcessContext
{
public:
    void FUN_140717100();
    BGSPackage* GetPackage() const
    {
        return rParams.package;
    }

    BGSProcessParams& rParams;
    SandboxExecState& rExecState;
};

class BGSSceneFillerSingleton
{
public:
    void FUN_14002a000(Actor& actor);
};

extern BGSSceneFillerSingleton* DAT_145a057e0;
extern float DAT_14371acb8;
extern float DAT_14371bc48;
extern float DAT_14371bc60;
extern float DAT_145ac7a08;

struct ParameterArray
{
    const PackageDataValue* FUN_1406c09e0(uint32_t index, BGSPackage* package) const;

    bool GetBool(uint32_t index, const BGSProcessContext& context, bool defaultValue) const
    {
        const PackageDataValue* value = FUN_1406c09e0(index, context.GetPackage());
        return value ? value->GetBool() : defaultValue;
    }
    float GetFloat(uint32_t index, const BGSProcessContext& context, float defaultValue) const
    {
        const PackageDataValue* value = FUN_1406c09e0(index, context.GetPackage());
        return value ? value->number : defaultValue;
    }
    void* GetObject(uint32_t index, const BGSProcessContext& context) const
    {
        const PackageDataValue* value = FUN_1406c09e0(index, context.GetPackage());
        return value ? value->object : 0;
    }

    void* data;
};

class BGSProcedureBase
{
public:
    IPackageDataAIWorldLocationHandle* FUN_1406c0780(BGSProcessContext& context, uint32_t index, const IAIWorldLocation*& location) const;

    void* vtable;
    ParameterArray params;
};

class BGSProcedureSandbox : public BGSProcedureBase
{
public:
    void InitExecState(BGSProcessContext& arContext) const;
};

void BGSProcedureSandbox::InitExecState(BGSProcessContext& arContext) const
{
    SandboxExecState& state = arContext.rExecState;
    Actor* actor = arContext.rParams.actor;
    if (state.location && state.location->IsValid())
    {
        return;
    }

    FUN_1406c0780(arContext, 0, state.location);
    if (!state.location || !state.location->IsValid())
    {
        arContext.FUN_140717100();
        return;
    }

    state.SetFlag(0x1, params.GetBool(1, arContext, false));
    state.SetFlag(0x2, params.GetBool(2, arContext, false));
    state.SetFlag(0x8, params.GetBool(4, arContext, false));
    state.SetFlag(0x10, params.GetBool(5, arContext, false));
    state.SetFlag(0x40, params.GetBool(9, arContext, state.GetFlag(0x10)));
    state.SetFlag(0x20, params.GetBool(6, arContext, false));
    state.preferPreferredPath = params.GetBool(7, arContext, false);
    state.energy = params.GetFloat(8, arContext, static_cast<float>(actor->FUN_140d7a580()));
    state.searchRadius = params.GetFloat(10, arContext, DAT_14371acb8);
    state.joinScenes = params.GetBool(11, arContext, false);
    state.noIdleChatter = params.GetBool(12, arContext, false);
    state.useFurniture = params.GetObject(13, arContext);
    state.minWanderRadius = fabsf(params.GetFloat(14, arContext, DAT_14371bc48));
    state.maxWanderRadius = -fabsf(params.GetFloat(15, arContext, DAT_14371bc60));

    if (state.joinScenes)
    {
        DAT_145a057e0->FUN_14002a000(*actor);
    }

    state.hasPatrolIdle = false;
    NiPointer<TESObjectREFR> sploc = GetReferencePointer(state.location->GetReference());
    TESObjectREFR* ref = sploc.m_pObject;
    if (ref)
    {
        if (ref->extraList->FUN_14008dc80(0, true))
        {
            const PatrolRefData* patrol = ref->extraList->FUN_140093b50();
            if (patrol)
            {
                PatrolIdleTime idle = { DAT_145ac7a08 + patrol->idleTime };
                state.hasPatrolIdle = true;
                state.patrolIdle = idle;
            }
        }
        ref->handleRef.DecRefHandle();
    }
}
}   // namespace f4m_1406f3470

// @f4 0x1406f3d40
namespace f4m_1406f3d40 {
// src: PC_PDB_2019 0x1406f3d40

void* PackageDataArray_GetAt_1406c09e0(void* apArray, unsigned int auiIndex, void* apData);

struct PackageParam {
	void* vtbl;
	uint8_t flags;
	uint8_t pad09[7];
	union { float fValue; void* pValue; };
};

class Actor {
public:
	int GetActorBaseEnergyLevel();
};

struct PackageFlagsHolder {
	uint8_t pad00[0x28];
	uint16_t usFlags;
};

struct BGSProcessParams {
	Actor* pActor;
	void* p08;
	void* pData;
	PackageFlagsHolder* pPackage;
	void* GetData() const { return pData; }
	Actor* GetActor() const { return pActor; }
};

class ProcTarget {
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18();
	virtual bool IsValid();
};

class BGSProcessContext;

class BGSProcedureSandboxExecState {
public:
	uint8_t pad00[0x40];
	ProcTarget* pTarget;
	void* pObject;
	uint8_t pad50[0x14];
	uint32_t uiFlags;
	uint8_t pad68[0xb0 - 0x68];
	float fMinWander;
	float fMaxWander;
	uint8_t padb8[0xd0 - 0xb8];
	float fEnergy;
	float fRadius;
	uint8_t padd8[0xe7 - 0xd8];
	bool bE7;
	uint8_t pade8[2];
	bool bEA;
	bool bEB;
	void Process(BGSProcessContext& arContext);
};

class BGSProcessContext { public:
	BGSProcessParams& rParams;
	BGSProcedureSandboxExecState& rExecState;
	bool bNodeDone;
	bool bNodeSucceeded;
	bool bSuccessCompletesPackage;
};

extern const float DAT_14371acb8;
extern const float DAT_14371bc48;
extern const float DAT_14371bc60;


class BGSProcedureSandbox {
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08();
	virtual void Base_Process(BGSProcessContext& arContext) const;
	virtual void v10(); virtual void v11();
	virtual void Process(BGSProcessContext& arContext) const;

	void* ParamArray;

	bool GetBool(unsigned int i, BGSProcessContext& c) const {
		PackageParam* p = (PackageParam*)PackageDataArray_GetAt_1406c09e0((void*)&ParamArray, i, c.rParams.GetData());
		return p ? (bool)((p->flags >> 1) & 1) : false;
	}
	bool GetBool(unsigned int i, BGSProcessContext& c, bool d) const {
		PackageParam* p = (PackageParam*)PackageDataArray_GetAt_1406c09e0((void*)&ParamArray, i, c.rParams.GetData());
		if (p) d = (p->flags >> 1) & 1;
		return d;
	}
	float GetFloat(unsigned int i, BGSProcessContext& c, float d) const {
		PackageParam* p = (PackageParam*)PackageDataArray_GetAt_1406c09e0((void*)&ParamArray, i, c.rParams.GetData());
		if (p) d = p->fValue;
		return d;
	}
	void* GetPtr(unsigned int i, BGSProcessContext& c) const {
		PackageParam* p = (PackageParam*)PackageDataArray_GetAt_1406c09e0((void*)&ParamArray, i, c.rParams.GetData());
		if (p) p = (PackageParam*)p->pValue;
		return p;
	}
};

static inline void SetFlag(uint32_t& f, uint32_t m, bool b) {
	if (b) f |= m; else f &= ~m;
}

void BGSProcedureSandbox::Process(BGSProcessContext& arContext) const
{
	BGSProcedureSandboxExecState& rState = arContext.rExecState;
	if (GetBool(3, arContext))
		arContext.rParams.pPackage->usFlags |= 2;
	if (rState.pTarget && rState.pTarget->IsValid()) {
		if (GetBool(1, arContext)) rState.uiFlags |= 1; else rState.uiFlags &= ~1;
		if (GetBool(2, arContext)) rState.uiFlags |= 2; else rState.uiFlags &= ~2;
		if (GetBool(4, arContext)) rState.uiFlags |= 8; else rState.uiFlags &= ~8;
		if (GetBool(5, arContext)) rState.uiFlags |= 0x10; else rState.uiFlags &= ~0x10;
		if (GetBool(9, arContext, (bool)((rState.uiFlags >> 4) & 1))) rState.uiFlags |= 0x40; else rState.uiFlags &= ~0x40;
		if (GetBool(6, arContext)) rState.uiFlags |= 0x20; else rState.uiFlags &= ~0x20;
		rState.bE7 = GetBool(7, arContext);
		rState.fEnergy = GetFloat(8, arContext, (float)arContext.rParams.GetActor()->GetActorBaseEnergyLevel());
		rState.fRadius = GetFloat(10, arContext, DAT_14371acb8);
		rState.bEB = GetBool(11, arContext);
		rState.bEA = GetBool(12, arContext);
		rState.pObject = GetPtr(13, arContext);
		rState.fMinWander = std::abs(GetFloat(14, arContext, DAT_14371bc48));
		rState.fMaxWander = -std::abs(GetFloat(15, arContext, DAT_14371bc60));
		rState.Process(arContext);
	} else {
		Base_Process(arContext);
		if (rState.pTarget && rState.pTarget->IsValid())
			rState.Process(arContext);
	}
}
}   // namespace f4m_1406f3d40
