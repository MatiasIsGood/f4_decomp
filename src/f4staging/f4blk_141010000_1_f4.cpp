// src/f4staging/f4blk_141010000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141011160
namespace f4m_141011160 {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject: a reference-counted combat object)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 (CombatCoverLocation, 192 bytes)
class CombatCoverLocation : public CombatObject
{
};

// The key of a value on a combat blackboard.  src: PC_PDB_2019 (CombatBlackboardKey<T>)
template <class T>
class CombatBlackboardKey
{
public:
    unsigned int uiID;
};

// src: PC_PDB_2019 (CombatBlackboard)
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

// src: PC_PDB_2019 (CombatController: its blackboard at 0x58)
class CombatController
{
public:
    const CombatBlackboard& GetBlackboard() const { return *pBlackboard; }

    char cData[0x58];
    CombatBlackboard* pBlackboard;
};

// src: PC_PDB_2019 (Actor, 1168 bytes: pCombatController at 0x328)
class Actor
{
public:
    char cData[0x328];
    CombatController* pCombatController;
};

extern const CombatBlackboardKey<NiPointer<CombatCoverLocation> > DAT_145ad7480;   // the blackboard key of the cover location

namespace CombatCoverActorUtilities
{
    CombatCoverLocation* GetCoverLocation(const Actor& arActor);
}

// The cover location on the actor's combat blackboard, or null out of combat.
// src: PC_PDB_2019 0x141011160
CombatCoverLocation* CombatCoverActorUtilities::GetCoverLocation(const Actor& arActor)
{
    CombatController* pController = arActor.pCombatController;
    return pController ? pController->GetBlackboard().GetValue(DAT_145ad7480) : NiPointer<CombatCoverLocation>();
}
}   // namespace f4m_141011160

// @f4 0x141011c00
namespace f4m_141011c00 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    inline NiPoint3() {}
    inline NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    inline NiPoint3(const NiPoint3& arRhs) : x(arRhs.x), y(arRhs.y), z(arRhs.z) {}

    inline NiPoint3 operator-(const NiPoint3& arRhs) const
    {
        return NiPoint3(x - arRhs.x, y - arRhs.y, z - arRhs.z);
    }

    inline float Dot(const NiPoint3& arRhs) const
    {
        return x * arRhs.x + y * arRhs.y + z * arRhs.z;
    }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    float w;

    inline NiPoint3A() {}
    inline NiPoint3A(const NiPoint3& arPoint) : NiPoint3(arPoint.x, arPoint.y, arPoint.z) {}
    inline NiPoint3A(__m128 aVec)
    {
        _mm_store_ps(&x, aVec);
    }

    inline NiPoint3A operator+(const NiPoint3A& arRhs) const
    {
        return NiPoint3A(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&arRhs.x)));
    }
};

extern const NiPoint3 DAT_145c08da0;
extern float DAT_143720528;
extern float DAT_143720540;

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    inline NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    inline ~NiPointer()
    {
        if (m_pObject && _InterlockedDecrement(&m_pObject->uiRefCount) == 0)
            m_pObject->DeleteThis();
    }

    inline NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            m_pObject = apObject;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                pOld->DeleteThis();
        }
        return *this;
    }

    inline T* operator->() const { return m_pObject; }
    inline operator T*() const { return m_pObject; }
};

class CombatCoverEdge
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPoint3 StartPos;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    NiPoint3 Direction;

    bool GetCoverHeight(float afMinOffset, float afMaxOffset, unsigned char& aucMinHeight, unsigned char& aucMaxHeight) const;
    float GetHeading() const;
};

class CombatCoverLocation
{
public:
    virtual ~CombatCoverLocation();
    virtual void DeleteThis();

    volatile long uiRefCount;
    uint32_t pad0c;
    CombatCoverEdge Edge;
    uint64_t unk58;
    uint64_t unk60;
    int eType;
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint32_t unka8;
    uint8_t uiFlags;

    inline bool IsLowCover() const
    {
        switch (eType)
        {
        case 2:
        case 3:
        case 4:
            return true;
        default:
            return false;
        }
    }
};

class BSReadWriteLock
{
public:
    uint64_t lockData;
    void LockForRead();
    void UnlockRead();
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInit);
}

template <class T>
class CombatBlackboardKey
{
public:
    uint64_t KeyData;
};

extern CombatBlackboardKey<NiPointer<CombatCoverLocation> > DAT_145ad7480;

class CombatBlackboard
{
public:
    struct Entry
    {
        const void* pKey;
        uint32_t uiOffset;
        uint32_t pad0c;
        Entry* pNext;
    };

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;
    uint8_t* pBuffer;
    uint64_t unk38;
    mutable BSReadWriteLock Lock;

    template <class T>
    bool Get(const CombatBlackboardKey<T>& arKey, T& arValue) const
    {
        Lock.LockForRead();
        unsigned int uiHash = 0;
        int iOffset = -1;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(&arKey), 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pCur = &pEntries[uiHash & (uiSize - 1)];
            if (pCur && pCur->pNext)
            {
                while (pCur)
                {
                    if (pCur->pKey == &arKey)
                    {
                        pFound = pCur;
                        break;
                    }
                    pCur = pCur->pNext;
                    if (pCur == pSentinel)
                        break;
                }
            }
        }
        if (pFound)
        {
            iOffset = static_cast<int>(pFound->uiOffset);
            if ((iOffset & 0xf0000000) == 0)
            {
                arValue = *reinterpret_cast<T*>(pBuffer + iOffset);
            }
        }
        bool bOk = (iOffset & 0xf0000000) == 0;
        Lock.UnlockRead();
        return bOk;
    }
};

class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    CombatBlackboard* pBlackboard;
    uint64_t unk60, unk68;
    uint32_t unk70;
    uint32_t eState;
};

class TESObjectREFR
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8;
    NiPoint3A Location;
};

class Actor : public TESObjectREFR
{
public:
    uint64_t unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320;
    CombatController* pCombatController;

    unsigned char GetTraversalFlags() const;
};

float FUN_140d86590(Actor* apActor);

class ActionInput
{
public:
    struct Data
    {
        union
        {
            int iData;
            float fData;
        };
        inline Data() : fData(0.0f) {}
    };
};

class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_MANTLE = 0x1c
    };

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88;

    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aData = ActionInput::Data());
    ~CombatAnimation();

    bool Check();
    bool GetTranslation(NiPoint3& arTranslation);
};

class BSUtilities
{
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned int auiAxis);
};

struct FindTriangleForLocationFilter
{
    uint64_t vtable;
    float fMinHeight;
    float fMaxHeight;
};

class FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
public:
    unsigned char ucTraversalFlags;
    uint8_t pad11;
    uint16_t pad12;
    uint32_t pad14;
    uint64_t unk18;

    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinHeight, float afMaxHeight);
};

class BSPathingLocation
{
public:
    NiPoint3 Location;
    uint32_t pad0c;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint32_t pad2c;

    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arRhs);
    bool ResolveNavMeshLocation(FindTriangleForLocationFilter& arFilter);
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectREFR* apRef);
};

extern Pathing* DAT_1458cd038;

namespace CombatCoverActorUtilities
{
// src: PC_PDB_2019 0x141011c00
bool CalculateMantleLocation(Actor* apActor, BSPathingLocation& arMantleLocation);
}

bool CombatCoverActorUtilities::CalculateMantleLocation(Actor* apActor, BSPathingLocation& arMantleLocation)
{
    bool bResult = false;
    NiPointer<CombatCoverLocation> spcurrentCoverLocation(0);
    unsigned char ucminCoverHeight;
    unsigned char ucmaxCoverHeight;
    CombatController* pCombatController = apActor->pCombatController;

    if (pCombatController && pCombatController->eState == 3
        && pCombatController->pBlackboard->Get(DAT_145ad7480, spcurrentCoverLocation))
    {
        if (spcurrentCoverLocation->IsLowCover() || (spcurrentCoverLocation->uiFlags & 0x60))
        {
            NiPoint3 mantleTranslation = DAT_145c08da0;
            CombatAnimation mantleAnimation(apActor, CombatAnimation::ANIM_MANTLE);
            if (mantleAnimation.Check() && mantleAnimation.GetTranslation(mantleTranslation))
            {
                ucminCoverHeight = 0;
                ucmaxCoverHeight = 0;
                float fHalfWidth = FUN_140d86590(apActor) * 0.5f;
                const CombatCoverEdge& rEdge = spcurrentCoverLocation->Edge;
                float fOffset = (apActor->Location - rEdge.StartPos).Dot(rEdge.Direction);
                if (rEdge.GetCoverHeight(fOffset - fHalfWidth, fOffset + fHalfWidth, ucminCoverHeight, ucmaxCoverHeight)
                    && ucminCoverHeight == ucmaxCoverHeight && ucminCoverHeight <= 0x50)
                {
                    float fHeading = rEdge.GetHeading();
                    BSUtilities::RotateVector(mantleTranslation, -fHeading, 2);
                    FindTriangleForLocationTraversableFilter filter(apActor->GetTraversalFlags(), 0.0f, DAT_143720540);
                    BSPathingLocation mantleLocation = DAT_1458cd038->MakePathingLocation(
                        apActor->Location + NiPoint3A(mantleTranslation), apActor);
                    if (mantleLocation.ResolveNavMeshLocation(filter)
                        && !(apActor->Location.z - mantleLocation.Location.z >= DAT_143720528))
                    {
                        arMantleLocation = mantleLocation;
                        bResult = true;
                    }
                }
            }
        }
    }

    return bResult;
}
}   // namespace f4m_141011c00
