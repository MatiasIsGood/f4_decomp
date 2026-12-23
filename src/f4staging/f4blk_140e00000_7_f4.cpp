// src/f4staging/f4blk_140e00000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e073d0
namespace f4m_140e073d0 {
// src: PC_PDB_2019 0x140e073d0

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR;
class Actor;

// Reference owner query at vtable slot 0xB6.
class TESObjectREFRVirtuals {
public:
    virtual void VFunc000();
    virtual void VFunc001();
    virtual void VFunc002();
    virtual void VFunc003();
    virtual void VFunc004();
    virtual void VFunc005();
    virtual void VFunc006();
    virtual void VFunc007();
    virtual void VFunc008();
    virtual void VFunc009();
    virtual void VFunc00A();
    virtual void VFunc00B();
    virtual void VFunc00C();
    virtual void VFunc00D();
    virtual void VFunc00E();
    virtual void VFunc00F();
    virtual void VFunc010();
    virtual void VFunc011();
    virtual void VFunc012();
    virtual void VFunc013();
    virtual void VFunc014();
    virtual void VFunc015();
    virtual void VFunc016();
    virtual void VFunc017();
    virtual void VFunc018();
    virtual void VFunc019();
    virtual void VFunc01A();
    virtual void VFunc01B();
    virtual void VFunc01C();
    virtual void VFunc01D();
    virtual void VFunc01E();
    virtual void VFunc01F();
    virtual void VFunc020();
    virtual void VFunc021();
    virtual void VFunc022();
    virtual void VFunc023();
    virtual void VFunc024();
    virtual void VFunc025();
    virtual void VFunc026();
    virtual void VFunc027();
    virtual void VFunc028();
    virtual void VFunc029();
    virtual void VFunc02A();
    virtual void VFunc02B();
    virtual void VFunc02C();
    virtual void VFunc02D();
    virtual void VFunc02E();
    virtual void VFunc02F();
    virtual void VFunc030();
    virtual void VFunc031();
    virtual void VFunc032();
    virtual void VFunc033();
    virtual void VFunc034();
    virtual void VFunc035();
    virtual void VFunc036();
    virtual void VFunc037();
    virtual void VFunc038();
    virtual void VFunc039();
    virtual void VFunc03A();
    virtual void VFunc03B();
    virtual void VFunc03C();
    virtual void VFunc03D();
    virtual void VFunc03E();
    virtual void VFunc03F();
    virtual void VFunc040();
    virtual void VFunc041();
    virtual void VFunc042();
    virtual void VFunc043();
    virtual void VFunc044();
    virtual void VFunc045();
    virtual void VFunc046();
    virtual void VFunc047();
    virtual void VFunc048();
    virtual void VFunc049();
    virtual void VFunc04A();
    virtual void VFunc04B();
    virtual void VFunc04C();
    virtual void VFunc04D();
    virtual void VFunc04E();
    virtual void VFunc04F();
    virtual void VFunc050();
    virtual void VFunc051();
    virtual void VFunc052();
    virtual void VFunc053();
    virtual void VFunc054();
    virtual void VFunc055();
    virtual void VFunc056();
    virtual void VFunc057();
    virtual void VFunc058();
    virtual void VFunc059();
    virtual void VFunc05A();
    virtual void VFunc05B();
    virtual void VFunc05C();
    virtual void VFunc05D();
    virtual void VFunc05E();
    virtual void VFunc05F();
    virtual void VFunc060();
    virtual void VFunc061();
    virtual void VFunc062();
    virtual void VFunc063();
    virtual void VFunc064();
    virtual void VFunc065();
    virtual void VFunc066();
    virtual void VFunc067();
    virtual void VFunc068();
    virtual void VFunc069();
    virtual void VFunc06A();
    virtual void VFunc06B();
    virtual void VFunc06C();
    virtual void VFunc06D();
    virtual void VFunc06E();
    virtual void VFunc06F();
    virtual void VFunc070();
    virtual void VFunc071();
    virtual void VFunc072();
    virtual void VFunc073();
    virtual void VFunc074();
    virtual void VFunc075();
    virtual void VFunc076();
    virtual void VFunc077();
    virtual void VFunc078();
    virtual void VFunc079();
    virtual void VFunc07A();
    virtual void VFunc07B();
    virtual void VFunc07C();
    virtual void VFunc07D();
    virtual void VFunc07E();
    virtual void VFunc07F();
    virtual void VFunc080();
    virtual void VFunc081();
    virtual void VFunc082();
    virtual void VFunc083();
    virtual void VFunc084();
    virtual void VFunc085();
    virtual void VFunc086();
    virtual void VFunc087();
    virtual void VFunc088();
    virtual void VFunc089();
    virtual void VFunc08A();
    virtual void VFunc08B();
    virtual void VFunc08C();
    virtual void VFunc08D();
    virtual void VFunc08E();
    virtual void VFunc08F();
    virtual void VFunc090();
    virtual void VFunc091();
    virtual void VFunc092();
    virtual void VFunc093();
    virtual void VFunc094();
    virtual void VFunc095();
    virtual void VFunc096();
    virtual void VFunc097();
    virtual void VFunc098();
    virtual void VFunc099();
    virtual void VFunc09A();
    virtual void VFunc09B();
    virtual void VFunc09C();
    virtual void VFunc09D();
    virtual void VFunc09E();
    virtual void VFunc09F();
    virtual void VFunc0A0();
    virtual void VFunc0A1();
    virtual void VFunc0A2();
    virtual void VFunc0A3();
    virtual void VFunc0A4();
    virtual void VFunc0A5();
    virtual void VFunc0A6();
    virtual void VFunc0A7();
    virtual void VFunc0A8();
    virtual void VFunc0A9();
    virtual void VFunc0AA();
    virtual void VFunc0AB();
    virtual void VFunc0AC();
    virtual void VFunc0AD();
    virtual void VFunc0AE();
    virtual void VFunc0AF();
    virtual void VFunc0B0();
    virtual void VFunc0B1();
    virtual void VFunc0B2();
    virtual void VFunc0B3();
    virtual void VFunc0B4();
    virtual void VFunc0B5();
    virtual TESObjectREFR* GetActorCause();
};

class TESObjectREFR : public TESObjectREFRVirtuals {
public:
    uint8_t TESFormData[0x18];
    BSHandleRefObject HandleRefObject;
};

template <class T>
class NiPointer {
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject) {
            pObject->HandleRefObject.DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            if (apObject) {
                apObject->HandleRefObject.IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld) {
                pOld->HandleRefObject.DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle kHandle;
};

class HandleManager;

// One slot of the reference handle table: the handle bits issued for it and the object's ref count block.
struct HandleTableEntry {
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        const uint32_t iBits = arHandle.kHandle.iBits;
        if (iBits) {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = DAT_1438cd030[uiIndex];
            BSHandleRefObject* pRefObject = rEntry.pObject;
            arSmartPointer = pRefObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(pRefObject) - 0x20) : 0;
            const uint32_t iEntryBits = rEntry.iBits;
            if ((iEntryBits & 0x4000000) && (iEntryBits & 0x3E00000) == uiAge
                && (static_cast<uint32_t>(arSmartPointer.pObject->HandleRefObject.uiRefCount) >> 11) == uiIndex) {
                return true;
            }
        }
        arSmartPointer = 0;
        return false;
    }
};

// Position and direction of the hit.
class DamageImpactData {
public:
    NiPoint3 kLocation;
    float fLocationW;
    NiPoint3 kNormal;
    float fNormalW;
    uint8_t ImpactInfo[0x20];
};

class HitData {
public:
    DamageImpactData ImpactData;
    BSPointerHandle<Actor> hAggressor;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<TESObjectREFR> hSourceRef;
    void* spAttackData;
    uint8_t Weapon[0x10];
    void* pCriticalEffect;
    void* pHitEffect;
    void* spVATSCommand;
    const void* pAmmo;
    void* pDamageTypesA;
    float fHealthDamage;
};


class Actor : public TESObjectREFR {
protected:
    void DoWeaponKillForce(Actor* apAttacker, float afDamage, float afForceScale, const NiPoint3& arDirection, const NiPoint3& arPosition, bool abRanged, const HitData* apData);
    void DoWeaponKillForce(const HitData& arData, bool abRanged);
};

void Actor::DoWeaponKillForce(const HitData& arData, bool abRanged)
{
    BSPointerHandle<Actor> hTarget = arData.hTarget;
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (sptarget) {
        BSPointerHandle<TESObjectREFR> hSource = arData.hSourceRef;
        NiPointer<TESObjectREFR> spsourceRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hSource, spsourceRef);
        sptarget->DoWeaponKillForce(this, arData.fHealthDamage, 1.0f, arData.ImpactData.kNormal, arData.ImpactData.kLocation,
                                    (spsourceRef && spsourceRef->GetActorCause()) || abRanged, &arData);
    }
}
}   // namespace f4m_140e073d0
