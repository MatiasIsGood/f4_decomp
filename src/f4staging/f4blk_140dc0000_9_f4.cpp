// src/f4staging/f4blk_140dc0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>

// @f4 0x140dc9790
namespace f4m_140dc9790 {
// src: PC_PDB_2019 0x140dc9790

namespace BSRandom {
    unsigned int UnsignedInt(unsigned int auiMax);
}

namespace BGSBodyPartDefs {
    enum LIMB_ENUM {
        LIMB_NONE = -1,
        LIMB_TORSO = 0
    };
}

extern bool FUN_140409a60(TESObjectREFR* apThis, BGSBodyPartDefs::LIMB_ENUM aeLimb);

extern unsigned int DAT_143728010;
extern unsigned int DAT_143728028;
extern unsigned int DAT_143728040;
extern unsigned int DAT_143728058;
extern unsigned int DAT_143728070;
extern unsigned int DAT_143728b98;
extern unsigned int DAT_143728bb0;

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0) {
            delete apPtr;
        }
    }
};

template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        T* p = pPtr;
        if (p) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
                delete p;
            }
        }
    }
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;

    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance& operator=(BGSObjectInstance const& arOther);
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData)
        : BGSObjectInstance(apObject, apInstanceData) {}

    T* GetObject() const { return static_cast<T*>(pObject); }
    typename T::InstanceData* GetInstanceData() const {
        return static_cast<typename T::InstanceData*>(spInstanceData.pPtr);
    }
};

class TESObjectWEAP : public TESForm {
public:
    struct InstanceData : public TBO_InstanceData {
        unsigned char pad_0010[0x108];
        int eHitBehavior;
    };

    int GetHitBehavior(InstanceData const* apInstanceData) const {
        return apInstanceData ? apInstanceData->eHitBehavior : eHitBehavior;
    }

    unsigned char pad_0020[0x290];
    int eHitBehavior;
};

struct PART_DATA {
    unsigned char pad_0000[0x80];
    ActorValueInfo* pActorValue;
    unsigned char pad_0088[0x0c];
    unsigned char cFlags;
    unsigned char cType;
    unsigned char pad_0096[0x02];
    unsigned char cExplodeChance;
    unsigned char cSeverChance;
};

class BGSBodyPart {
public:
    unsigned char pad_0000[0x80];
    PART_DATA Data;
};

class HitData {
public:
    unsigned char pad_0000[0xd0];
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;
};

// src: PC_PDB_2019 0x140dc9790
void CheckLimbExplodeOrDismember(
    Actor* apActor,
    BGSBodyPart const* apBodyPart,
    HitData const& arData,
    BGSObjectInstance const& arDismemberObject,
    bool abBloodyMess,
    bool& arbDismember,
    bool& arbExplode)
{
    bool bDismember = false;
    bool bExplode = false;
    bool bAlwaysExplode = false;
    bool bCanExplode = true;
    bool bCanDismember = true;
    BGSBodyPartDefs::LIMB_ENUM eLimb = BGSBodyPartDefs::LIMB_NONE;

    if (apBodyPart) {
        bCanExplode = (apBodyPart->Data.cFlags & 8) != 0;
        bCanDismember = (apBodyPart->Data.cFlags & 1) != 0;

        bool bLimbCrippled = !(apBodyPart->Data.pActorValue == 0 ||
            apActor->GetActorValue(*apBodyPart->Data.pActorValue) > 0.0f);

        eLimb = static_cast<BGSBodyPartDefs::LIMB_ENUM>(apBodyPart->Data.cType);
        bool bHitThisLimb = (eLimb == arData.eDamageLimb);
        bool bIsTorso = (eLimb == BGSBodyPartDefs::LIMB_TORSO);
        unsigned int uiExplodeChance = apBodyPart->Data.cExplodeChance;
        unsigned int uiSeverChance = apBodyPart->Data.cSeverChance;
        bAlwaysExplode = ((apBodyPart->Data.cFlags & 0x40) != 0) && (uiExplodeChance >= 100);

        if (bLimbCrippled) {
            if (bCanDismember) {
                bDismember = BSRandom::UnsignedInt(100) < uiSeverChance;
            }
            if (!bAlwaysExplode && bCanExplode && !bIsTorso) {
                bExplode = BSRandom::UnsignedInt(100) < uiExplodeChance;
            }
            if ((bDismember || (bExplode && !bAlwaysExplode)) && bHitThisLimb) {
                if (arDismemberObject.pObject && arDismemberObject.pObject->cFormType == 0x2b) {
                    BGSObjectInstanceT<TESObjectWEAP> weapon;
                    weapon = BGSObjectInstanceT<TESObjectWEAP>(
                        static_cast<TESObjectWEAP*>(arDismemberObject.pObject),
                        arDismemberObject.spInstanceData.pPtr);
                    if (weapon.GetObject()) {
                        int eHitBehavior = weapon.GetObject()->GetHitBehavior(weapon.GetInstanceData());
                        switch (eHitBehavior) {
                        case 1:
                            bDismember = true;
                            bExplode = false;
                            break;
                        case 2:
                            bDismember = false;
                            bExplode = true;
                            break;
                        case 3:
                            bDismember = false;
                            bExplode = false;
                            break;
                        }
                    }
                }
            }
        }

        if (!bExplode && !bAlwaysExplode && bCanExplode) {
            if (abBloodyMess) {
                if (bIsTorso) {
                    if (bHitThisLimb && bLimbCrippled) {
                        bExplode = BSRandom::UnsignedInt(100) < DAT_143728070;
                    }
                } else if (bHitThisLimb && bLimbCrippled) {
                    bExplode = BSRandom::UnsignedInt(100) < DAT_143728058;
                } else if (bLimbCrippled) {
                    bExplode = BSRandom::UnsignedInt(100) < DAT_143728040;
                } else {
                    bExplode = BSRandom::UnsignedInt(100) < DAT_143728028;
                }
            } else if (!bIsTorso && bLimbCrippled) {
                bExplode = BSRandom::UnsignedInt(100) < DAT_143728bb0;
            }
        }

        if (!bDismember && !bExplode && !bAlwaysExplode && bCanDismember) {
            unsigned int uiRoll = BSRandom::UnsignedInt(100);
            if (abBloodyMess) {
                bDismember = uiRoll < DAT_143728010;
            } else {
                bDismember = uiRoll < DAT_143728b98;
            }
        }
    }

    bool bAlreadyDismembered = FUN_140409a60(apActor, eLimb);
    arbDismember = (arbDismember | bDismember) && !bAlreadyDismembered && bCanDismember;
    arbExplode = (arbExplode | bAlwaysExplode | bExplode) && !bAlreadyDismembered && bCanExplode;
}
}   // namespace f4m_140dc9790
