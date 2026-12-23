// src/f4staging/f4blk_141050000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410573d0
namespace f4m_1410573d0 {
extern float DAT_145ac7a08;
extern float DAT_1437220d0;
extern char DAT_145ad7b20;

struct DisarmSource { char pad[0x58]; void* caster; };

// Applies a disarm effect to the caster held by the source object.
void FUN_1409bb070(void* caster, const char* keyword, float* values);

void FUN_1410573d0(void* /*self*/, DisarmSource* source)
{
    float values[2] = { DAT_145ac7a08, DAT_1437220d0 };
    FUN_1409bb070(source->caster, &DAT_145ad7b20, values);
}
}   // namespace f4m_1410573d0

// @f4 0x141057410
namespace f4m_141057410 {
uint32_t FUN_14108a550(const char* name);

extern uint32_t DAT_145ad80d8;
extern uint32_t DAT_145ad80dc;

// Returns the type id of the combat disarm behaviour, looked up by name on first use.
uint32_t FUN_141057410()
{
    if (!(DAT_145ad80dc & 1)) {
        DAT_145ad80dc |= 1;
        DAT_145ad80d8 = FUN_14108a550("CombatMagicCasterDisarm");
    }
    return DAT_145ad80d8;
}
}   // namespace f4m_141057410

// @f4 0x141057470
namespace f4m_141057470 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int FUN_141057470(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141057470

// @f4 0x141057910
namespace f4m_141057910 {
extern float DAT_143722118;
extern float DAT_14372d328;

struct EffectItem
{
    float GetMagnitude() const;
};

struct MagicItemObject
{
    char pad[0x38];
    EffectItem* pEffect;
};

struct CombatInventory
{
    char pad[0x1c4];
    float fEffectiveDistanceMin;
};

struct CombatController
{
    char pad[0x50];
    CombatInventory* pCombatInventory;
};

struct MagicItemHandle
{
    MagicItemObject* m_pObject;
    MagicItemObject* operator->() const { return m_pObject; }
};

struct CombatMagicCasterCloak
{
    virtual bool CheckStopCast(CombatController const* apCombatController);
    char pad[8];
    MagicItemHandle spMagicItem;
};

// src: PC_PDB_2019 0x141057910
bool CombatMagicCasterCloak::CheckStopCast(CombatController const* apCombatController)
{
    float factor = DAT_14372d328;
    bool bResult = false;
    EffectItem* pEffect = spMagicItem->pEffect;
    float magnitude = pEffect->GetMagnitude();
    float scaled = magnitude * factor;
    float sum = DAT_143722118 + scaled;
    if (!(sum >= apCombatController->pCombatInventory->fEffectiveDistanceMin))
        bResult = true;
    return bResult;
}
}   // namespace f4m_141057910

// @f4 0x141057980
namespace f4m_141057980 {
extern uint32_t DAT_145ad80e4, DAT_145ad80e0;
extern const char DAT_142d5d438[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterCloak; caches the registered type ID.
uint32_t FUN_141057980() {
    if (!(DAT_145ad80e4 & 1)) {
        DAT_145ad80e4 |= 1;
        return DAT_145ad80e0 = FUN_14108a550(DAT_142d5d438);
    }
    return DAT_145ad80e0;
}
}   // namespace f4m_141057980

// @f4 0x1410579c0
namespace f4m_1410579c0 {
class CombatMagicCasterLight;

unsigned int FUN_1410579c0(const CombatMagicCasterLight*)
{
    return 0x4u;
}
}   // namespace f4m_1410579c0

// @f4 0x1410579d0
namespace f4m_1410579d0 {
// CombatMagicCasterTargetEffect::CheckShouldEquip  // src: PC_PDB_2019 0x1410579d0

class Actor;
class MagicItem;
class CombatController;
class CombatInventoryItemMagic;

extern unsigned char DAT_1438cce04[];  // the invalid handle value

// src: PDB 1.10.155
template <unsigned int INDEX_BITS = 21, unsigned int FLAG_BITS = 3>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle()
    {
        iBits = *reinterpret_cast<const unsigned int *>(DAT_1438cce04);
    }

    BSUntypedPointerHandle(const BSUntypedPointerHandle &a_rhs) : iBits(a_rhs.iBits) {}

    unsigned int iBits;  // 0x00
};

// src: PDB 1.10.155
class HandleManager
{
};

// src: PDB 1.10.155
template <class T, class Handle = BSUntypedPointerHandle<21, 3> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle &a_rhs) : Handle(a_rhs) {}
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer &a_rhs) : m_pObject(a_rhs.m_pObject) {}

    T *m_pObject;  // 0x00
};

class CombatHandlePtr;

// src: PDB 1.10.155
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 3> > &a_handle,
                                NiPointer<T> &a_spObject);
};

// src: PDB 1.10.155
class BSHandleRefObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;  // 0x08

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155
class Actor
{
public:
    unsigned char pad00[0x20];          // 0x00
    BSHandleRefObject handleRefObject;  // 0x20
};

// src: PDB 1.10.155
struct MagicItemVtbl
{
    unsigned char pad00[0x358];                      // 0x00
    int(__fastcall *GetDelivery)(const MagicItem *);  // 0x358
};

// src: PDB 1.10.155
class MagicItem
{
public:
    MagicItemVtbl *vtable;  // 0x00
};

// src: reasoned
struct InventoryItemMagicVtbl
{
    unsigned char pad00[0xb0];                                              // 0x00
    MagicItem *(__fastcall *GetMagic)(const CombatInventoryItemMagic *);    // 0xb0
};

// src: PDB 1.10.155
class CombatInventoryItemMagic
{
public:
    InventoryItemMagicVtbl *vtable;  // 0x00
};

// src: PDB 1.10.155
class CombatController
{
public:
    unsigned char pad00[0x68];           // 0x00
    BSUntypedPointerHandle<> hAttacker;  // 0x68
    BSUntypedPointerHandle<> hTarget;    // 0x6c
    unsigned char pad70[0x108];          // 0x70
    NiPointer<Actor> spCachedAttacker;   // 0x178
    NiPointer<Actor> spCachedTarget;     // 0x180

    bool IsSearching() const;
    bool IsFleeing() const;
};

// src: PDB 1.10.155
class CombatMagicCaster
{
public:
    static bool CheckCost(const CombatController *apCombatController,
                          const CombatInventoryItemMagic *apMagicItem);
    static bool CheckAlreadyCast(Actor *apActor, const MagicItem *apMagicItem);
    static bool CheckTargetValid(const CombatController *apCombatController, Actor *apActor,
                                 const CombatInventoryItemMagic *apMagicItem);
};

// A handle together with the cached pointer it stands for.
// src: reasoned
class CombatHandleSource
{
public:
    CombatHandleSource(Actor *apObject, BSPointerHandle<Actor> a_handle)
        : pObject(apObject),
          hHandle(apObject != nullptr
                      ? *reinterpret_cast<const BSPointerHandle<Actor> *>(DAT_1438cce04)
                      : a_handle)
    {
    }

    Actor *pObject;                  // 0x00
    BSPointerHandle<Actor> hHandle;  // 0x08
};

// A handle that has been turned into a smart pointer.
// src: reasoned
class CombatHandlePtr
{
public:
    NiPointer<Actor> spObject;  // 0x00
    Actor *pObject;             // 0x08
};

// src: PDB 1.10.155
class CombatMagicCasterTargetEffect : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController *apCombatController,
                                 const CombatInventoryItemMagic *apMagicItem);
};

bool FUN_140023870(const BSPointerHandle<Actor> &a_handle, NiPointer<Actor> &a_spObject) throw();
bool FUN_1410546e0(const CombatController *apController, const CombatInventoryItemMagic *apItem) throw();
bool FUN_141054980(Actor *apActor, const MagicItem *apMagicItem) throw();
bool FUN_141054800(const CombatController *apController, Actor *apActor, const CombatInventoryItemMagic *apItem) throw();

bool FUN_140d966c0(Actor *apActor) throw();

class CombatMagicCasterLight
{
public:
    static bool CheckShouldEquip(const CombatController *apCombatController,
                                 const CombatInventoryItemMagic *apMagicItem);
};


// src: PC_PDB_2019 0x1410579d0
bool CombatMagicCasterLight::CheckShouldEquip(const CombatController *apCombatController,
                                             const CombatInventoryItemMagic *apMagicItem)
{
    bool bShouldEquip = false;
    if (apCombatController->IsSearching() && !apCombatController->IsFleeing())
    {
        CombatHandleSource source(apCombatController->spCachedAttacker.m_pObject,
                                  apCombatController->hAttacker);
        Actor *pResolved = nullptr;
        Actor *pActor = source.pObject;
        CombatHandlePtr sptarget;
        sptarget.spObject.m_pObject = nullptr;

        if (source.hHandle.iBits != 0)
        {
            FUN_140023870(source.hHandle, sptarget.spObject);
            pResolved = sptarget.spObject.m_pObject;
            pActor = sptarget.spObject.m_pObject ? pResolved : nullptr;
            sptarget.pObject = pActor;
        }
        else
        {
            sptarget.pObject = pActor;
        }

        if (FUN_1410546e0(apCombatController, apMagicItem))
        {
            MagicItem *pMagic = apMagicItem->vtable->GetMagic(apMagicItem);
            if (!FUN_141054980(pActor, pMagic))
            {
                if (FUN_140d966c0(pActor))
                    bShouldEquip = true;
            }
        }

        if (pResolved != nullptr)
            pResolved->handleRefObject.DecRefHandle();
    }
    return bShouldEquip;
}
}   // namespace f4m_1410579d0

// @f4 0x141057af0
namespace f4m_141057af0 {
// The object these tests run on (nothing of its layout is read here).
struct CheckedObject_141057af0
{
	bool FUN_141054cc0(void* a_target);
	bool FUN_141054e80(void* a_target);

	bool FUN_141057af0(void* a_target);
};

// True when FUN_141054cc0 passes for the target and FUN_141054e80 fails for the target.
bool CheckedObject_141057af0::FUN_141057af0(void* a_target)
{
	bool result = false;
	if (FUN_141054cc0(a_target)) {
		if (!FUN_141054e80(a_target)) {
			result = true;
		}
	}
	return result;
}
}   // namespace f4m_141057af0

// @f4 0x141057b60
namespace f4m_141057b60 {
uint8_t FUN_14089e270(void*);

bool FUN_141057b60(void*, void* object)
{
    return FUN_14089e270(object) == 0;
}
}   // namespace f4m_141057b60

// @f4 0x141057b80
namespace f4m_141057b80 {
extern uint32_t DAT_145ad80ec, DAT_145ad80e8;
extern const char DAT_142d5d4c8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterLight; caches the registered type ID.
uint32_t FUN_141057b80() {
    if (!(DAT_145ad80ec & 1)) {
        DAT_145ad80ec |= 1;
        return DAT_145ad80e8 = FUN_14108a550(DAT_142d5d4c8);
    }
    return DAT_145ad80e8;
}
}   // namespace f4m_141057b80

// @f4 0x141057be0
namespace f4m_141057be0 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int FUN_141057be0(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141057be0

// @f4 0x141057d30
namespace f4m_141057d30 {
// The object these tests run on (nothing of its layout is read here).
struct CheckedObject_141057d30
{
	bool FUN_141054cc0(void* a_target);
	bool FUN_141054e80(void* a_target);

	bool FUN_141057d30(void* a_target);
};

// True when FUN_141054cc0 passes for the target and FUN_141054e80 fails for the target.
bool CheckedObject_141057d30::FUN_141057d30(void* a_target)
{
	bool result = false;
	if (FUN_141054cc0(a_target)) {
		if (!FUN_141054e80(a_target)) {
			result = true;
		}
	}
	return result;
}
}   // namespace f4m_141057d30

// @f4 0x141057da0
namespace f4m_141057da0 {
extern uint32_t DAT_145ad80f4, DAT_145ad80f0;
extern const char DAT_142d5d558[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterInvisibility; caches the registered type ID.
uint32_t FUN_141057da0() {
    if (!(DAT_145ad80f4 & 1)) {
        DAT_145ad80f4 |= 1;
        return DAT_145ad80f0 = FUN_14108a550(DAT_142d5d558);
    }
    return DAT_145ad80f0;
}
}   // namespace f4m_141057da0

// @f4 0x141057e00
namespace f4m_141057e00 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int FUN_141057e00(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141057e00

// @f4 0x141057f10
namespace f4m_141057f10 {
// The object these tests run on (nothing of its layout is read here).
struct CheckedObject_141057f10
{
	bool FUN_141054cc0(void* a_target);
	bool FUN_141054e80(void* a_target);

	bool FUN_141057f10(void* a_target);
};

// True when FUN_141054cc0 passes for the target and FUN_141054e80 fails for the target.
bool CheckedObject_141057f10::FUN_141057f10(void* a_target)
{
	bool result = false;
	if (FUN_141054cc0(a_target)) {
		if (!FUN_141054e80(a_target)) {
			result = true;
		}
	}
	return result;
}
}   // namespace f4m_141057f10

// @f4 0x141057f80
namespace f4m_141057f80 {
extern uint32_t DAT_145ad80fc, DAT_145ad80f8;
extern const char DAT_142d5d5f8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterChameleon; caches the registered type ID.
uint32_t FUN_141057f80() {
    if (!(DAT_145ad80fc & 1)) {
        DAT_145ad80fc |= 1;
        return DAT_145ad80f8 = FUN_14108a550(DAT_142d5d5f8);
    }
    return DAT_145ad80f8;
}
}   // namespace f4m_141057f80

// @f4 0x141057fe0
namespace f4m_141057fe0 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int FUN_141057fe0(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141057fe0
