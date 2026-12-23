#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "Actor.h"
#include "ActorValue.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"

// Actor::DoTrap, Actor vtable slot 113.
// src: PC_PDB_2019 0x140d8d9b0

struct hknpBodyId
{
    int m_value;
};

struct hknpBody
{
    unsigned char m_unknown000[0x44];
    unsigned int m_flags;          // 0x44
    unsigned char m_unknown048[0x20];
    int m_motionId;                // 0x68
    unsigned int m_unknown06c;
    unsigned short m_materialId;   // 0x70
    unsigned char m_unknown072[0x1e];
};

struct hknpMotion
{
    hkVector4f m_centerOfMassAndMassFactor;   // 0x00
    unsigned char m_unknown010[0x70];
};

struct hknpMaterial
{
    unsigned char m_unknown000[0x10];
    unsigned char m_triggerType;   // 0x10
    unsigned char m_unknown011[0x3f];
};

struct hknpMaterialLibrary
{
    unsigned char m_unknown000[0x28];
    hknpMaterial* m_entries;   // 0x28
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyManager
{
    unsigned char m_unknown000[0x10];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
};

struct hknpMotionManager
{
    unsigned char m_unknown000[0x8];
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
};

class hknpWorld
{
public:
    unsigned char m_unknown000[0x10];
    hknpBodyManager m_bodyManager;                       // 0x10
    unsigned char m_unknown030[0xa8];
    hknpMotionManager m_motionManager;                   // 0xd8
    unsigned char m_unknown110[0x4d8];
    hknpMaterialLibrary* m_materialLibrary;               // 0x5c8
    unsigned char m_unknown5d0[0xc0];
    hknpThreadSafetyCheck m_threadSafetyCheck;            // 0x690
};

class bhkWorld
{
public:
    unsigned char m_unknown000[0x60];
    hknpWorld* spWorldNP;   // 0x60
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class bhkCharacterController
{
public:
    void* m_vtbl;   // 0x0
};

struct CharacterControllerVtbl
{
    unsigned char m_unknown000[0x1c8];
    void (*GetVelocity)(bhkCharacterController* apSelf, hkVector4f* apVelocity);
};

class PlayerCharacter
{
public:
    unsigned char m_unknown000[0xb5c];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hGrabbedObject;   // 0xb5c
};

class TrapEntry
{
public:
    unsigned char m_unknown000[0x18];
    hknpBodyId BodyId;                                                   // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x1c
};

class TargetEntry
{
public:
    unsigned char m_unknown000[0x8];
    unsigned int uiFlags;         // 0x8
    unsigned char m_unknown00c[0x14];
    hkVector4f PositionAtHit;     // 0x20
};

struct ActorVtbl
{
    unsigned char m_unknown000[0x460];
    void* (*Get3D)(Actor* apSelf);
    unsigned char m_unknown468[0x600 - 0x468];
    bool (*IsDead)(Actor* apSelf, bool abIncludeDead);
};

class TaskQueueInterface
{
public:
    void QueueActorTriggerPain(Actor* apActor, bool a1, bool a2);
};

#include "NiPointer.h"
#include "NiPoint4.h"

extern NiPointer<PlayerCharacter> pPlayer;   // pPlayer
extern TESObjectREFR* DAT_1459d6fd0;                // pPlayerRefr
extern TaskQueueInterface* DAT_145ac64f0;
extern hkVector4f DAT_145ac67c0;
extern const float DAT_142c4b198;

class HandleManager;

// One slot of the handle table: in-use, age and index bits, and the object.
struct HandleEntry
{
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries
extern HandleEntry DAT_1438cd030[];

// Turns handles into objects.
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut)
    {
        const unsigned int iBits = arHandle.iBits;
        if (iBits)
        {
            const unsigned int iIndex = iBits & 0x1fffff;
            const unsigned int iAge = iBits & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[iIndex];
            arSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
                || (static_cast<BSHandleRefObject*>(static_cast<T*>(arSmartPointerOut))->m_uiRefCount >> 11) != iIndex)
            {
                arHandle.iBits = 0;
                arSmartPointerOut = 0;
            }
        }
        else
        {
            arSmartPointerOut = 0;
        }
        return static_cast<T*>(arSmartPointerOut) != 0;
    }

    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut)
    {
        const unsigned int iBits = arHandle.iBits;
        if (iBits)
        {
            const unsigned int iIndex = iBits & 0x1fffff;
            const unsigned int iAge = iBits & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[iIndex];
            arSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
                || (static_cast<BSHandleRefObject*>(static_cast<T*>(arSmartPointerOut))->m_uiRefCount >> 11) != iIndex)
            {
                arSmartPointerOut = 0;
            }
        }
        else
        {
            arSmartPointerOut = 0;
        }
        return static_cast<T*>(arSmartPointerOut) != 0;
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandleManager;

extern "C"
{
    float FUN_140d866a0(Actor* apActor);
    bhkCharacterController* FUN_140e72d50(AIProcess* apProcess);
    bool FUN_140d79eb0(Actor* apActor, float afDamage, Actor* apAttacker);
}

// The positions and velocity a trap hit works with.
struct TrapContact
{
    hkVector4f trapLoc;
    hkVector4f targetVel;
    hkQTransform worldTransf;
};

static_assert(offsetof(TrapEntry,BodyId)==0x18,"body");
static_assert(offsetof(TrapEntry,hRef)==0x1c,"reference");
static_assert(offsetof(TargetEntry,uiFlags)==8,"flags");
static_assert(offsetof(TargetEntry,PositionAtHit)==0x20,"position");
static_assert(offsetof(hknpBody,m_flags)==0x44,"body flags");
static_assert(offsetof(hknpBody,m_motionId)==0x68,"motion");
static_assert(offsetof(hknpBody,m_materialId)==0x70,"material");
static_assert(sizeof(hknpMotion)==128,"motion stride");
static_assert(sizeof(hknpMaterial)==80,"material stride");
static_assert(offsetof(hknpWorld,m_bodyManager)+offsetof(hknpBodyManager,m_bodies)==0x20,"bodies");
static_assert(offsetof(hknpWorld,m_motionManager)+offsetof(hknpMotionManager,m_motions)==0xe0,"motions");
static_assert(offsetof(hknpWorld,m_materialLibrary)==0x5c8,"library");
static_assert(offsetof(hknpWorld,m_threadSafetyCheck)==0x690,"read check");
// Holds read access to the physics world for one scope.
class hknpReadAccess
{
public:
    hknpReadAccess(hknpThreadSafetyCheck& arCheck) : m_rCheck(arCheck) { m_rCheck.acquireReadAccess(); }
    ~hknpReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpReadAccess& operator=(const hknpReadAccess&);
    hknpThreadSafetyCheck& m_rCheck;
};

void FUN_140d8d9b0(Actor* apThis, TrapEntry* apTrap, TargetEntry* apTarget)
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > htrapRef;
    htrapRef.iBits = apTrap->hRef.iBits;
    NiPointer<TESObjectREFR> sptrapRef;
    RefrHandleManager::GetSmartPointer(htrapRef, sptrapRef);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hgrabRef;
    hgrabRef.iBits = pPlayer->hGrabbedObject.iBits;
    NiPointer<TESObjectREFR> spgrab;
    RefrHandleManager::GetSmartPointer(static_cast<const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >&>(hgrabRef), spgrab);

    TESObjectREFR* trapRef = sptrapRef;
    TESObjectREFR* grabRef = spgrab;
    if ((apThis != (Actor*)DAT_1459d6fd0 || trapRef == nullptr || trapRef != grabRef)
        && (apTarget->uiFlags & 1) == 0)
    {
        bhkCharacterController* charController = nullptr;
        if (apThis->pCurrentProcess)
            charController = FUN_140e72d50(apThis->pCurrentProcess);

        if (apThis->pParentCell)
        {
            bhkWorld* world = apThis->pParentCell->GetHavokWorld();
            if (world)
            {
                hknpWorld* npWorld = world->spWorldNP;
                if (npWorld)
                {
                    const hknpBodyId bodyId = apTrap->BodyId;

                    const hknpBody* body;
                    {
                        hknpReadAccess readAccess(npWorld->m_threadSafetyCheck);
                        body = &npWorld->m_bodyManager.m_bodies[bodyId.m_value];
                    }

                    hknpMaterialLibrary* library;
                    {
                        hknpReadAccess readAccess(npWorld->m_threadSafetyCheck);
                        library = npWorld->m_materialLibrary;
                    }

                    TrapContact contact;

                    const bool bTrigger = library->m_entries[body->m_materialId].m_triggerType != 0;
                    if (!bTrigger)
                    {
                        if ((apTarget->uiFlags & 1) == 0)
                        {
                            contact.trapLoc = apTarget->PositionAtHit;
                        }
                        else
                        {
                            const int motionId = body->m_motionId;
                            const hknpMotion* motion;
                            {
                                hknpReadAccess readAccess(npWorld->m_threadSafetyCheck);
                                motion = &npWorld->m_motionManager.m_motions[motionId];
                            }
                            hkVector4f com = motion->m_centerOfMassAndMassFactor;
                            contact.worldTransf.m_translation = com;
                            {
                                hknpReadAccess readAccess(npWorld->m_threadSafetyCheck);
                            }
                            contact.trapLoc = com;
                        }
                    }
                    else
                    {
                        if ((apTarget->uiFlags & 1) == 0)
                        {
                            contact.trapLoc = apTarget->PositionAtHit;
                        }
                        else
                        {
                            const int motionId = body->m_motionId;
                            const hknpMotion* motion;
                            {
                                hknpReadAccess readAccess(npWorld->m_threadSafetyCheck);
                                motion = &npWorld->m_motionManager.m_motions[motionId];
                            }
                            contact.trapLoc = motion->m_centerOfMassAndMassFactor;
                        }
                    }
                    if (!bTrigger)
                    {
                        if (charController)
                            ((CharacterControllerVtbl*)charController->m_vtbl)->GetVelocity(charController, &contact.targetVel);
                    }
                    else
                    {
                        FUN_140d866a0(apThis);
                    }

                    bool bAlive = !(*(ActorVtbl**)apThis)->IsDead(apThis, false);
                    if ((body->m_flags & 0x7f) == 0x10)
                    {
                        ActorValue* values = &ActorValue::QInstance();
                        float resist = apThis->GetActorValue(*values->pPOISON_RESISTANCE) * DAT_142c4b198;
                        if (resist >= 1.0f)
                            resist = 1.0f;
                        float fMult = 0.0f;
                        float damage = (1.0f - resist) * fMult;
                        if (damage > 0.0f)
                        {
                            FUN_140d79eb0(apThis, damage, nullptr);
                            FUN_140d866a0(apThis);
                            (*(ActorVtbl**)apThis)->Get3D(apThis);
                            hkVector4f gamePos;
                            gamePos.m_quad = _mm_mul_ps(contact.trapLoc.m_quad, DAT_145ac67c0.m_quad);
                            NiPoint4 sourcePos;
                            _mm_store_ps(sourcePos.m_pt, gamePos.m_quad);
                            DAT_145ac64f0->QueueActorTriggerPain(apThis, true, true);
                            if (bAlive)
                                (*(ActorVtbl**)apThis)->IsDead(apThis, false);
                        }
                    }
                    apTarget->uiFlags |= 1;
                }
            }
        }
    }
}


