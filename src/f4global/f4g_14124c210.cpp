#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Actor.h"

// src: PC_PDB_2019 0x14124c210

class bhkWorld;
class HandleManager;

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        T* pTemp = m_pObject;
        if (pTemp)
            pTemp->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// BSPointerHandleManager<>::HandleEntry (0x10)
struct HandleEntry {
    unsigned int iBits;            // 0x0
    unsigned int uiPad04;          // 0x4
    BSHandleRefObject* pObject;    // 0x8
};
extern HandleEntry DAT_1438cd030[];

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arSmartPointer)
{
    const unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        const unsigned int uiIndex = uiBits & 0x1FFFFF;
        const unsigned int uiAge = uiBits & 0x3E00000;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<Actor*>(rEntry.pObject);
        if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
            || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        return FUN_140023870(arHandle, arSmartPointer);
    }
};

class VATS
{
public:
    unsigned char pad_0000[0x40];
    int iMode;   // 0x40
};

namespace CameraCaster
{
    bool Pick(bhkWorld* apWorld, const NiPoint3& arFrom, NiPoint3& arResult, Actor*& arCollidedActorP, float afReach);
}

extern "C" VATS* DAT_1458e2a30;   // VATS singleton
extern "C" float DAT_143804c38;   // default caster reach
extern "C" float DAT_143804c98;   // caster reach, first state / VATS
extern "C" float DAT_143804cb0;   // caster reach, second state
extern "C" float DAT_142c4b198;   // divisor used when the camera x distance is zero
extern "C" float DAT_142c48d60;   // 1.0f

class TESCameraState;

class PlayerCamera
{
public:
    unsigned char pad_0000[0x28];
    TESCameraState* currentState;                                     // 0x28
    unsigned char pad_0030[0x34];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    unsigned char pad_0068[0xa0];
    TESCameraState* firstPersonState;                                 // 0x108 (CameraStatesA[5])
    unsigned char pad_0110[0x28];
    TESCameraState* thirdPersonState;                                 // 0x138 (CameraStatesA[11])
    TESCameraState* vatsState;                                        // 0x140 (CameraStatesA[12])
    unsigned char pad_0148[0x38];
    float fCollisionDistPercent;                                      // 0x180
    unsigned char pad_0184[0x26];
    bool bTrailerCameraMode;                                          // 0x1aa

    bool ApplyCameraCaster(const NiPoint3& arFrom, NiPoint3& arCameraPos, Actor*& arCollidedActorP, NiPoint3* apCameraThroughPoint);
};

bool PlayerCamera::ApplyCameraCaster(const NiPoint3& arFrom, NiPoint3& arCameraPos, Actor*& arCollidedActorP, NiPoint3* apCameraThroughPoint)
{
    if (bTrailerCameraMode)
        return false;

    NiPointer<Actor> sptarget;
    bhkWorld* pWorld = 0;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, sptarget);
    bool firstCast = false;
    if (sptarget && sptarget->pParentCell)
        pWorld = sptarget->pParentCell->GetHavokWorld();

    fCollisionDistPercent = 1.0f;
    if (pWorld && (!currentState || currentState != firstPersonState))
    {
        float fReach = DAT_143804c38;
        if (!(currentState && currentState == thirdPersonState) && DAT_1458e2a30->iMode == 0)
        {
            if (currentState && currentState == vatsState)
                fReach = DAT_143804cb0;
        }
        else
            fReach = DAT_143804c98;

        NiPoint3 collisionPoint;
        if (!apCameraThroughPoint)
        {
            collisionPoint = arCameraPos;
            CameraCaster::Pick(pWorld, arFrom, collisionPoint, arCollidedActorP, fReach);
        }
        else
        {
            NiPoint3 throughPoint = *apCameraThroughPoint;
            collisionPoint = throughPoint;
            CameraCaster::Pick(pWorld, arFrom, collisionPoint, arCollidedActorP, fReach);
            if (collisionPoint == throughPoint)
            {
                collisionPoint = arCameraPos;
                CameraCaster::Pick(pWorld, throughPoint, collisionPoint, arCollidedActorP, fReach);
            }
        }

        if (arCameraPos != collisionPoint)
        {
            float fDot = 0.0f;
            NiPoint3 cameraAtVec = arFrom - arCameraPos;
            NiPoint3 hitVec = arFrom - collisionPoint;
            if (hitVec.x * hitVec.x + hitVec.y * hitVec.y + hitVec.z * hitVec.z <
                cameraAtVec.x * cameraAtVec.x + cameraAtVec.y * cameraAtVec.y + cameraAtVec.z * cameraAtVec.z)
            {
                NiPoint3 moveVec = collisionPoint - arCameraPos;
                float fCameraDistX = cameraAtVec.x;
                cameraAtVec.Unitize();
                firstCast = true;
                fDot = moveVec.x * cameraAtVec.x + moveVec.y * cameraAtVec.y + moveVec.z * cameraAtVec.z;
                arCameraPos = arCameraPos + cameraAtVec * fDot;
                float fPercent = arFrom.x - arCameraPos.x;
                if (fCameraDistX == 0.0f)
                    fCameraDistX = DAT_142c4b198;
                fPercent /= fCameraDistX;
                fCollisionDistPercent = fPercent > DAT_142c48d60 ? DAT_142c48d60 : (fPercent < 0.0f ? 0.0f : fPercent);
            }
        }
    }

    return firstCast;
}
