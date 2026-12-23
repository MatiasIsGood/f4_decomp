// src/f4staging/f4blk_140f00000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>

// @f4 0x140f00900
namespace f4m_140f00900 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
    void Unitize();

    float x, y, z;
};

// NiPoint3::ZERO
extern const NiPoint3 DAT_145c08da0;

class NiMatrix3
{
public:
    void GetRow(unsigned int uiRow, NiPoint3& kRow) const
    {
        kRow.x = m_pEntry[uiRow][0];
        kRow.y = m_pEntry[uiRow][1];
        kRow.z = m_pEntry[uiRow][2];
    }

    float m_pEntry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long c = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(c);
    }

    void CheckDelete(const long& c)
    {
        if (c == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) {}
    ~NiPointer()
    {
        T* p = m_pObject;
        DecRef(p);
    }

    static void DecRef(T*& rp)
    {
        if (rp)
            rp->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
public:
    unsigned char pad10[0x70 - 0x10];
    NiTransform m_kWorld;
};

class NiNode : public NiAVObject
{
};

class Actor : public NiRefObject
{
};

class TESCamera
{
public:
    bool GetCameraRoot(NiPointer<NiNode>& rspNode);
};

class PlayerCamera : public TESCamera
{
public:
    static PlayerCamera* GetSingleton();
};

extern PlayerCamera* DAT_1458ceb28;

inline PlayerCamera* PlayerCamera::GetSingleton()
{
    return DAT_1458ceb28;
}

class PlayerCharacter
{
public:
    static PlayerCharacter* GetSingleton();
    void GetAutoAimActor(NiPointer<Actor>& rspActor) const;
};

extern PlayerCharacter* DAT_145aa4388;

inline PlayerCharacter* PlayerCharacter::GetSingleton()
{
    return DAT_145aa4388;
}

namespace PlayerMagnetismUtil
{
// src: PC_PDB_2019 0x140f00900
class ActorTargetFinder
{
public:
    ActorTargetFinder();

    NiPointer<Actor> spActorTarget;
    NiPointer<Actor> spAutoAimActor;
    NiPoint3 AimingPos;
    NiPoint3 AimingDir;
    NiPoint3 AimingDirPerpXY;
    NiPoint3 AimingDirUp;
    float fBestTargetScore;
    float fAimingPosProjUp;
    bool bIsValid;
};

ActorTargetFinder::ActorTargetFinder() : fBestTargetScore(FLT_MAX)
{
    NiPointer<NiNode> spcamRoot;
    PlayerCamera::GetSingleton()->GetCameraRoot(spcamRoot);
    NiNode* pcamRoot = spcamRoot;
    if (pcamRoot)
    {
        AimingPos = pcamRoot->m_kWorld.m_Translate;
        pcamRoot->m_kWorld.m_Rotate.GetRow(1, AimingDir);
        AimingDirPerpXY = NiPoint3(-AimingDir.y, AimingDir.x, 0);
        AimingDirPerpXY.Unitize();
        pcamRoot->m_kWorld.m_Rotate.GetRow(2, AimingDirUp);
        fAimingPosProjUp = AimingDirUp.Dot(AimingPos);
        PlayerCharacter::GetSingleton()->GetAutoAimActor(spAutoAimActor);
    }
    else
    {
        AimingPos = DAT_145c08da0;
        AimingDir = DAT_145c08da0;
        AimingDirPerpXY = DAT_145c08da0;
        AimingDirUp = DAT_145c08da0;
        fAimingPosProjUp = 0.0f;
    }
    bIsValid = !(DAT_145c08da0 == AimingDir);
}
}
}   // namespace f4m_140f00900
