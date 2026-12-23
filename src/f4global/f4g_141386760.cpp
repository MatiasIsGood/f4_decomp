// src: PC_PDB_2019 0x141386760
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "NiMatrix3.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "BSScript_ICachedErrorMessage.h"
#include "havok_base.h"
#include <intrin.h>

extern float DAT_142c66a64;
extern float DAT_142c4b1d0;
extern const float DAT_143816394;
extern const __m128 DAT_142d93990;
extern const __m128 DAT_142d939a0;
extern const __m128 DAT_142d939c0;
extern void* DAT_145aa4288;
extern uint32_t DAT_1438cce04;
extern uint32_t DAT_145a69260;
extern void* const DAT_142c56418[];
extern void (__cdecl DAT_142bd23c0)();

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct NoInitTag {};
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(NoInitTag) {}
    ~NiPointer()
    {
        T* p = m_pObject;
        if (p)
            p->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void unk008();
        virtual void unk010();
        virtual void unk018();
        virtual void unk020();
        virtual void unk028();
        virtual void unk030();
        virtual void unk038();
        virtual void unk040();
        virtual void unk048();
        virtual void unk050();
        virtual void unk058();
        virtual void unk060();
        virtual void unk068();
        virtual void unk070();
        virtual void unk078();
        virtual void unk080();
        virtual void unk088();
        virtual void unk090();
        virtual void unk098();
        virtual void unk0a0();
        virtual void unk0a8();
        virtual void unk0b0();
        virtual void unk0b8();
        virtual void unk0c0();
        virtual void unk0c8();
        virtual void unk0d0();
        virtual void unk0d8();
        virtual void unk0e0();
        virtual void unk0e8();
        virtual void unk0f0();
        virtual void unk0f8();
        virtual void unk100();
        virtual void unk108();
        virtual void unk110();
        virtual void unk118();
        virtual void unk120();
        virtual void unk128();
        virtual void unk130();
        virtual void unk138();
        virtual void unk140();
        virtual void unk148();
        virtual void unk150();
        virtual void unk158();
        virtual void unk160();
        virtual void unk168();
        virtual void unk170();
        virtual void unk178();
        virtual void unk180();
        virtual void unk188();
        virtual void unk190();
        virtual void unk198();
        virtual void unk1a0();
        virtual void unk1a8();
        virtual void unk1b0();
        virtual void unk1b8();
        virtual void unk1c0();
        virtual void unk1c8();
        virtual void unk1d0();
        virtual void unk1d8();
        virtual void PostError(const ICachedErrorMessage& arMsg, uint32_t auiStackID, uint32_t aeSeverity);

        void TraceStack(const char* apMsg, uint32_t auiStackID, uint32_t aeSeverity)
        {
            BSScript::Internal::CachedErrorMessageImpl<const char*> msg(apMsg);
            PostError(msg, auiStackID, aeSeverity);
        }
    };

    class TypeInfo
    {
    public:
        TypeInfo()
        {
            uType = 0;
            uiRawType = 0;
        }
        union {
            uint64_t uType;
            uint32_t uiRawType;
        };
    };

    class Variable
    {
    public:
        Variable() : VarType(), uVal(0) {}
        Variable(const Variable& arOther) : VarType(), uVal(0)
        {
            Assign(arOther);
        }
    private:
        void Assign(const Variable& arOther);
    public:

        TypeInfo VarType;
        uint64_t uVal;
    };
}

extern BSScript::Variable DAT_145a69250;

class ExtraDataList;
void FUN_14008db60(ExtraDataList* apExtraList, const ObjectRefHandle& ahRef);

class ExtraDataList
{
public:
    ~ExtraDataList();
    void SetAshPileRef(const ObjectRefHandle& ahRef) { FUN_14008db60(this, ahRef); }

    uint32_t uiRefCount;
};

struct DismemberedLimbEntry
{
    uint8_t pad00[0x28];
    uint8_t bFlag;
};

struct ExtraDismemberedLimbs
{
    uint8_t pad00[0x20];
    DismemberedLimbEntry** pEntries;
    uint8_t pad28[0x8];
    uint32_t uiCount;
};

struct hknpBody
{
    uint8_t pad00[0x48];
    const void* pShape;
};

struct __declspec(align(16)) bhkPickData
{
    bhkPickData(uint32_t aFilter, const NiPoint3& arFrom, const NiPoint3& arTo);
    ~bhkPickData()
    {
        if (pHitObject)
            pHitObject->removeReference();
    }

    uint8_t pad00[0x60];
    __m128 vHitPos;        // 0x60
    __m128 vHitNormal;     // 0x70
    uint8_t pad80[0x28];
    uint32_t uiShapeKey;   // 0xa8
    uint8_t padAC[0x14];
    hkReferencedObject* pHitObject; // 0xc0
    uint64_t ulFlags;      // 0xc8
    uint8_t padD0[0x10];   // 0xd0..0xe0
};

struct __declspec(align(16)) NEW_REFR_DATA
{
    NEW_REFR_DATA(const NiPoint3& arLoc, const NiPoint3& arDir, TESBoundObject* apObj, TESObjectCELL* apInterior, void* apWorld)
        : pVtable(DAT_142c56418)
        , Location(arLoc)
        , Direction(arDir)
        , pObject(apObj)
        , pInterior(apInterior)
        , pWorld(apWorld)
        , pAddToRef(0)
        , unk40(_mm_setzero_si128())
        , vExtraZero(_mm_castps_si128(_mm_setzero_ps()))
        , unk60(0)
        , uiFlags(0x1000000)
        , bForcePersist(true)
        , bClearInitiallyDisabled(false)
    {}

    ~NEW_REFR_DATA()
    {
        ExtraDataList* p = pExtraList;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
        {
            p->~ExtraDataList();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    void* const* pVtable;      // 0x00
    NiPoint3 Location;         // 0x08
    NiPoint3 Direction;        // 0x14
    TESBoundObject* pObject;   // 0x20
    TESObjectCELL* pInterior;  // 0x28
    void* pWorld;              // 0x30
    void* pAddToRef;           // 0x38
    __m128i unk40;             // 0x40
    union {
        __m128i vExtraZero;
        struct {
            ExtraDataList* pExtraList; // 0x50
            uint64_t unk58;            // 0x58
        };
    };
    uint64_t unk60;            // 0x60
    uint32_t uiFlags;          // 0x68
    bool bForcePersist;        // 0x6c
    bool bClearInitiallyDisabled; // 0x6d
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};
extern Pathing* DAT_1458cd038;

class TESDataHandler
{
public:
    ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA& arData);
};
extern TESDataHandler* DAT_1458cf080;

__declspec(noalias) bool FUN_140023740(ActorHandle& arHandle, NiPointer<Actor>& arspOut);
__declspec(noalias) bool FUN_14000ac90(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arspOut);
static __forceinline void ResolveRef(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arspOut) { arspOut.m_pObject = 0; FUN_14000ac90(arHandle, arspOut); }
ObjectRefHandle* FUN_14000a8a0(ObjectRefHandle* apOut, TESObjectREFR* apRef);
ExtraDismemberedLimbs* FUN_1400971c0(const ExtraDataList* apExtraList);
void FUN_140105f20(bhkPickData* apPickData, uint32_t aFilter, const NiPoint3& arFrom, const NiPoint3& arTo);
void* FUN_1400fbe70(void* apTES, bhkPickData& arPickData);
bool FUN_141d72fd0(const bhkPickData* apPickData);
const hknpBody* FUN_141d72c70(const bhkPickData* apPickData);
uint32_t FUN_141d8c310(const void* apShape, uint32_t auiShapeKey);
bool FUN_141d8f650(uint32_t auiMaterial);
bool FUN_14248f360(void* apPathing, BSPathingLocation& arLoc, NiPoint3& arNormal);
void FUN_1424891c0(BSPathingLocation* apLoc);
void FUN_141c93da0(const NiPoint3A& arNormal, NiMatrix3& arMatrix);
void* FUN_14040f290(TESObjectREFR* apRef);
void FUN_1403f3890(TESObjectREFR* apRef, bool abDropped);
void FUN_1403f4e00(TESObjectREFR* apRef, bool abPersists);
void FUN_1401547a0(TESForm* apForm, uint16_t ausFlags, bool abSet);
ObjectRefHandle* FUN_140411410(TESObjectREFR* apRef, ObjectRefHandle* apOut);
void FUN_141359110(const TESForm* apForm, const char* apMsg, BSScript::IVirtualMachine* apVM, uint32_t auiStackID, uint32_t aeSeverity);
void FUN_142936bcc(void (__cdecl *apFunc)());

inline bhkPickData::bhkPickData(uint32_t aFilter, const NiPoint3& arFrom, const NiPoint3& arTo)
{
    FUN_140105f20(this, aFilter, arFrom, arTo);
}

static __forceinline float ExtractScaledLane(const __m128& v, const __m128& mask)
{
    __m128 t = _mm_and_ps(_mm_load_ps(reinterpret_cast<const float*>(&mask)), v);
    __m128 u = _mm_or_ps(t, _mm_shuffle_ps(t, t, 0x4e));
    __m128 r = _mm_or_ps(u, _mm_shuffle_ps(u, u, 0xb1));
    return _mm_cvtss_f32(r) * DAT_143816394;
}

namespace GameScript {
namespace {

class AttachAshPileFunctor
{
public:
    virtual ~AttachAshPileFunctor();
    virtual BSScript::Variable operator()();

    uint32_t uiRefCount;        // 0x08
    uint32_t uiStackID;         // 0x0c
    ActorHandle hTargetActor;   // 0x10
    TESBoundObject* pAshPile;   // 0x18
    BSScript::IVirtualMachine* pVM; // 0x20
};

BSScript::Variable AttachAshPileFunctor::operator()()
{
    NiPointer<Actor> ptargetActor;
    FUN_140023740(hTargetActor, ptargetActor);

    if (!ptargetActor)
    {
        pVM->TraceStack("Cannot turn a None actor into an ash pile", uiStackID, 2);
    }
    else if (!pAshPile)
    {
        FUN_141359110(ptargetActor, "Cannot replace the actor with a None ash pile", pVM, uiStackID, 2);
    }
    else
    {
        bool bHasDismembered = false;
        ExtraDismemberedLimbs* pLimbs = FUN_1400971c0(ptargetActor->spExtraList.pPtr);
        if (pLimbs)
        {
            uint32_t uiCount = pLimbs->uiCount;
            for (uint32_t i = 0; i < uiCount && !bHasDismembered; ++i)
            {
                DismemberedLimbEntry* pEntry = pLimbs->pEntries[i];
                bHasDismembered = (pEntry && pEntry->bFlag != 0);
            }
        }

        if (!bHasDismembered)
        {
            float fRotZ = ptargetActor->data.Angle.z;
            NiPoint3 kloc(ptargetActor->data.Location.x, ptargetActor->data.Location.y, ptargetActor->data.Location.z);
            NiPoint3 kfrom(kloc);
            kfrom.z += DAT_142c66a64;
            NiPoint3 krotation(0.0f, 0.0f, fRotZ);
            NiPoint3 kto(kloc);
            kto.z -= DAT_142c4b1d0;

            bool bHit = false;
            bhkPickData kpickData(0x60000, kfrom, kto);
            kpickData.ulFlags = 0x802280a;
            FUN_1400fbe70(DAT_145aa4288, kpickData);

            if (FUN_141d72fd0(&kpickData))
            {
                const hknpBody* pBody = FUN_141d72c70(&kpickData);
                uint32_t uiMat = FUN_141d8c310(pBody->pShape, kpickData.uiShapeKey);
                NiPoint3 khitNormal;
                if (FUN_141d8f650(uiMat))
                {
                    BSPathingLocation loc = DAT_1458cd038->MakePathingLocation(ptargetActor);
                    FUN_14248f360(DAT_1458cd038, loc, khitNormal);
                    FUN_1424891c0(&loc);
                }
                else
                {
                    khitNormal.x = ExtractScaledLane(kpickData.vHitNormal, DAT_142d93990);
                    khitNormal.y = ExtractScaledLane(kpickData.vHitNormal, DAT_142d939a0);
                    khitNormal.z = ExtractScaledLane(kpickData.vHitNormal, DAT_142d939c0);
                }

                NiMatrix3 krotMatrix;
                __declspec(align(16)) NiPoint3A kNormalA(khitNormal);
                FUN_141c93da0(kNormalA, krotMatrix);
                krotMatrix.ToEulerAnglesXYZ(krotation.x, krotation.y, krotation.z);

                kloc.x = ExtractScaledLane(kpickData.vHitPos, DAT_142d93990);
                kloc.y = ExtractScaledLane(kpickData.vHitPos, DAT_142d939a0);
                kloc.z = ExtractScaledLane(kpickData.vHitPos, DAT_142d939c0);
                bHit = true;
            }

            {
                TESObjectCELL* pCell = ptargetActor->pParentCell;
                void* pWorld = FUN_14040f290(ptargetActor);

                NEW_REFR_DATA refData(kloc, krotation, pAshPile, pCell, pWorld);

                NiPointer<TESObjectREFR> spashpile((NoInitTag()));
                ResolveRef(DAT_1458cf080->CreateReferenceAtLocation(refData), spashpile);

                FUN_1403f3890(spashpile, !bHit);
                spashpile->iFormFlags |= 0x8000000;
                FUN_1403f4e00(spashpile, true);
                FUN_1401547a0(spashpile, 0x40, true);

                ExtraDataList* pAshExtra = spashpile->spExtraList.pPtr;
                ObjectRefHandle hTargetHandle;
                pAshExtra->SetAshPileRef(*FUN_140411410(ptargetActor, &hTargetHandle));

                ObjectRefHandle hAshHandle;
                if ((spashpile->m_uiRefCount & 0x3ff) == 0)
                    hAshHandle.iBits = DAT_1438cce04;
                else
                    FUN_14000a8a0(&hAshHandle, spashpile);
                ptargetActor->spExtraList.pPtr->SetAshPileRef(hAshHandle);

                spashpile->AddChange(0x80000000);
                ptargetActor->AddChange(0x80000000);
            }
        }
    }

    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        DAT_145a69250.VarType.uType = 0;
        DAT_145a69250.VarType.uiRawType = 0;
        DAT_145a69250.uVal = 0;
        FUN_142936bcc(&DAT_142bd23c0);
    }
    return DAT_145a69250;
}

} // namespace
} // namespace GameScript
