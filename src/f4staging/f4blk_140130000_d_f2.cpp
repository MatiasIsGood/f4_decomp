// src/f4staging/f4blk_140130000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14013d090
namespace f4m_14013d090 {
class TESForm;

class TESObjectREFR
{
public:
	uint8_t unk00[0xE0];
	TESForm* pObjectReference;  // E0
};

struct DestructionStageData
{
	uint8_t modelDamageStage;     // 00
	uint8_t healthPercentage;     // 01
	uint8_t flags;                // 02
	uint8_t pad03;
	unsigned int selfDamagePerSecond;  // 04
};

struct DestructibleObjectData
{
	unsigned int health;              // 00
	uint8_t numStages;                // 04
	uint8_t pad05[3];
	DestructionStageData** stagesArray;  // 08
};

inline float NiCeil(float f)
{
	float result = (float)(int)f;
	if (result - f < 0.0f)
		result += 1.0f;
	return result;
}

class BGSDestructibleObjectForm
{
public:
	static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);
	unsigned int GetMaxHealth(TESObjectREFR* apRef);
	static unsigned int GetSelfDamage(TESObjectREFR* apRef, float afHealth);

	void* vtbl;
	DestructibleObjectData* pData;  // 08
};

// src: PC_PDB_2019 0x14013d090
unsigned int BGSDestructibleObjectForm::GetSelfDamage(TESObjectREFR* apRef, float afHealth)
{
	if (!apRef || afHealth == 0.0f)
		return 0;
	BGSDestructibleObjectForm* pForm = GetDestructionForm(apRef->pObjectReference);
	if (!pForm)
		return 0;
	DestructibleObjectData* pData = pForm->pData;
	if (!pData)
		return 0;
	const float fPercent = afHealth * 100.0f / (float)pForm->GetMaxHealth(apRef);
	const uint8_t ucPercent = (uint8_t)NiCeil(fPercent);
	unsigned int uiDamage = 0;
	for (unsigned int i = 0; i < pData->numStages; ++i) {
		DestructionStageData* pStage = pData->stagesArray[i];
		if (pStage->healthPercentage < ucPercent)
			break;
		uiDamage = pStage->selfDamagePerSecond;
	}
	return uiDamage;
}
}   // namespace f4m_14013d090

// @f4 0x14013d230
namespace f4m_14013d230 {
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual NiAVObject* v004();
    virtual void v005();
    virtual NiAVObject* v006();

    char pad08[0x108 - 0x08];
    uint64_t uiFlags;
    void SetFlag37() { uiFlags |= 0x2000000000ull; }
    char pad110[0x1a0 - 0x110];
    float f1a0;
    float f1a4;
    char pad1a8[0x1b4 - 0x1a8];
    float f1b4;
    void Set1a0(float f) { f1a0 = f; }
    void Set1a4(float f) { f1a4 = f; }
    void Set1b4(float f) { f1b4 = f; }
};

inline bool TestBit(uint64_t auiFlags, int aiBit) { return (auiFlags >> aiBit) & 1; }
inline bool TestBit32(uint32_t auiFlags, int aiBit) { return (auiFlags >> aiBit) & 1; }
inline bool TestBit8(uint8_t auiFlags, int aiBit) { return (auiFlags >> aiBit) & 1; }

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    uint32_t iHandle;
};

extern uint32_t DAT_1438cce04;

class TESForm;
class TESObjectREFR;
class TESObjectCELL;
class QueuedReference;
class TESModel;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long uiRefCount;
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
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct SmartPtr_14000ac90;
template <class T>
inline const unsigned int* HandleBits(const BSPointerHandle<T>& arHandle) { return &arHandle.iHandle; }
__declspec(nothrow) bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arSmartPointer);

class ExtraDataList
{
public:
    float GetObjectHealth();
    TESModel* GetModelSwap() const;
};

bool RemoveObjectHealthExtraData(ExtraDataList* apList);
bool RemoveModelSwapExtraData(ExtraDataList* apList);

class TESForm
{
public:
    virtual ~TESForm();

    void SetDestroyed(bool abDestroyed);

    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t cInGameFormFlags;
    uint8_t pad1a[6];

};

struct LoadedRefData
{
    char pad00[0x20];
    uint8_t bFlag0 : 1;
    bool Flag0() const { return bFlag0; }
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088(uint32_t a, uint32_t b);
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual NiAVObject* Get3D() const;

    void DetachFromParentRef3D();
    void DetachAllChildRef3D();
    void AttachToParentRef3D();
    void AttachAllChildRef3D();
    void Enable(bool abResetInventory);
    BSPointerHandle<TESObjectREFR> GetEnableStateParent() const;
    BSPointerHandle<TESObjectREFR> GetHandle();

    char pad30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    char padc0[0xe0 - 0xc0];
    TESForm* pObjectReference;
    char pade8[0xf0 - 0xe8];
    LoadedRefData* pLoadedData;
    char padf8[0x100 - 0xf8];
    ExtraDataList* pExtraList;

    bool LoadedFlag() const { return pLoadedData ? pLoadedData->Flag0() : false; }
};

struct DestructibleObjectData
{
    uint32_t iHealth;
    uint8_t cNumStages;
};

class BGSDestructibleObjectForm
{
public:
    virtual ~BGSDestructibleObjectForm();

    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);
    static void UpdateDamageStageNodes(NiAVObject* apObject, unsigned int auiStage);
    static void ClearDestruction(TESObjectREFR* apRef);

    DestructibleObjectData* pData;
};

class BGSSaveLoadGame
{
public:
    bool SetThreadAllowChanges(bool abAllow);
};

class TES
{
public:
    void AttachModel(TESObjectREFR* apRef, TESObjectCELL* apCell, QueuedReference* apQueued, bool abFlag, NiAVObject* apObject);
};

template <class K, class V>
class NiTMapItem;

template <class T>
class DFALL;

template <class Alloc, class K, class V>
class NiTMapBase
{
public:
    bool RemoveAt(K aKey);
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
};

namespace Destructible
{
    NiTMap<BSPointerHandle<TESObjectREFR>, unsigned int>& QDestructibleObjects();
}

namespace TESObjectREFR_Events
{
    __declspec(nothrow) void SendDestructionStageChanged(const NiPointer<TESObjectREFR>& aspRef, unsigned int auiOldStage, unsigned int auiNewStage);
}

class CombatThreatMap
{
public:
    void RemoveThreat(TESForm* apForm);
};

inline BSPointerHandle<TESObjectREFR> GetHandleFor(TESObjectREFR* apRef)
{
    if ((apRef->uiRefCount & 0x3ff) == 0)
    {
        BSPointerHandle<TESObjectREFR> h;
        h.iHandle = DAT_1438cce04;
        return h;
    }
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);

}

__forceinline bool GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arPointer)
{
    return ResolveHandle_14000ac90(HandleBits(arHandle), reinterpret_cast<SmartPtr_14000ac90&>(arPointer));
}

extern float DAT_142c4b1f0;
extern __declspec(thread) uint32_t DAT_146a8c8bc;
extern BGSSaveLoadGame* DAT_145a73360;
extern TES* DAT_145aa4288;
extern CombatThreatMap* DAT_1458d3478;

void BGSDestructibleObjectForm::ClearDestruction(TESObjectREFR* apRef)
{
    if (!( TestBit32(apRef->iFormFlags, 24) ))
        return;
    BGSDestructibleObjectForm* pForm = GetDestructionForm(apRef->pObjectReference);
    if (apRef->pExtraList->GetObjectHealth() != DAT_142c4b1f0)
    {
        RemoveObjectHealthExtraData(apRef->pExtraList);
        if (TestBit32(apRef->iFormFlags, 23))
            apRef->SetDestroyed(false);
        if (apRef->pExtraList->GetModelSwap())
        {
            RemoveModelSwapExtraData(apRef->pExtraList);
            if (apRef->Get3D())
            {
                bool bAllow = !(DAT_146a8c8bc & 1);
                DAT_146a8c8bc |= 1;
                if (TestBit32(apRef->cInGameFormFlags, 2))
                {
                    apRef->DetachFromParentRef3D();
                    apRef->DetachAllChildRef3D();
                }
                apRef->v088(0, 0);
                DAT_145a73360->SetThreadAllowChanges(bAllow);
                DAT_145aa4288->AttachModel(apRef, apRef->pParentCell, 0, false, 0);
                if (apRef->Get3D())
                {
                    NiAVObject* p3D = apRef->Get3D();
                    if (p3D)
                    {
                        NiAVObject* pNode = p3D->v004();
                        if (pNode && TestBit(pNode->uiFlags, 14))
                        {
                            NiAVObject* pGeom = pNode->v006();
                            if (pGeom)
                            {
                                pGeom->f1b4 = 1.0f;
                                pGeom->f1a4 = 1.0f;
                                pGeom->f1a0 = 1.0f;
                                uint64_t* pu = &pGeom->uiFlags; *pu |= 0x2000000000ull;


                            }
                        }
                    }
                    if (!apRef->LoadedFlag())
                        apRef->v085();
                    if (TestBit32(apRef->cInGameFormFlags, 2))
                    {
                        apRef->AttachToParentRef3D();
                        apRef->AttachAllChildRef3D();
                    }
                }
            }
        }
        else if (apRef->Get3D())
        {
            UpdateDamageStageNodes(apRef->TESObjectREFR::Get3D(), 0);
        }
        if (!apRef->GetEnableStateParent().iHandle && TestBit32(apRef->iFormFlags, 11))
            apRef->Enable(true);
        BSPointerHandle<TESObjectREFR> href = GetHandleFor(apRef);
        Destructible::QDestructibleObjects().RemoveAt(href);
        DAT_1458d3478->RemoveThreat(apRef);
        int cStage = pForm->pData ? pForm->pData->cNumStages : 0;

        const unsigned int* pHandle = HandleBits(apRef->GetHandle());
        NiPointer<TESObjectREFR> spRef;
        ResolveHandle_14000ac90(pHandle, reinterpret_cast<SmartPtr_14000ac90&>(spRef));

        TESObjectREFR_Events::SendDestructionStageChanged(spRef, (uint8_t)cStage, 0);
    }
}
}   // namespace f4m_14013d230
