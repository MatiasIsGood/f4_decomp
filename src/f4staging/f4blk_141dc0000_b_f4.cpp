// src/f4staging/f4blk_141dc0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141dcb240
#pragma push_macro("VSLOT")
namespace f4m_141dcb240 {
struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dc7b90)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    hknpBodyId m_bodyId;   // 10
};

class bhkCharacterRigidBody
{
public:
    void* vtbl;                                   // 00
    hkUint8 pad08[0x10 - 0x08];
    hknpCharacterRigidBody* pCharacterRigidBody;  // 10
};

#define VSLOT(n) virtual void VirtualSlot##n();

class bhkCharRigidBodyController
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50)
    virtual void GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const;   // slot 51 (+0x198)
    VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63)
    virtual bhkWorld* GetbhkWorld() const;                // slot 64 (+0x200)
    VSLOT(65)
    virtual const hkTransformf& GetTransform() const;     // slot 66 (+0x210)

    hkUint8 pad008[0x1a0 - 0x8];
    hkVector4f kCenterOffset;                    // 1A0
    hkUint8 pad1b0[0x460 - 0x1b0];
    bhkCharacterRigidBody CharRigidBody;         // 460
};

// src: PC_PDB_2019 0x141dcb240
void bhkCharRigidBodyController::GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const
{
    if (CharRigidBody.pCharacterRigidBody && CharRigidBody.pCharacterRigidBody->m_bodyId.m_serialAndIndex != 0x7fffffff)
    {
        hkVector4f cntr = hkVector4f::getZero();
        bhkWorldLock lock(GetbhkWorld(), bhkWorldLock::kRead);
        hkTransformf curRbTransf;
        curRbTransf = GetTransform();
        if (abApplyCenterOffset)
            cntr.setRotatedDir(curRbTransf.getRotation(), kCenterOffset);
        arPos.setSub(curRbTransf.getTranslation(), cntr);
    }
    else
        arPos = hkVector4f::getZero();
}
}   // namespace f4m_141dcb240
#pragma pop_macro("VSLOT")

// @f4 0x141dcbb40
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141dcbb40 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

extern __declspec(thread) bool DAT_146a8d539;       // thread is inside a physics step
extern float DAT_146542c2c;                         // frame delta time

class bhkWorld;
class hknpBSWorld {
public:
    char worldState[0x6d0];
    bhkWorld* pOwner;
};
class bhkWorld {
public:
    char worldState[0x60];
    hknpBSWorld* world;
};

extern void FUN_141d6d890(hknpBSWorld const* self) throw();
extern void FUN_141d6d8f0(hknpBSWorld const* self) throw();
extern void FUN_141d6d8b0(hknpBSWorld const* self) throw();

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!DAT_146a8d539) {
            world = owner ? owner->world : 0;
            if (world)
                FUN_141d6d890(world);
        } else {
            mode = None;
            world = 0;
        }
    }
    ~WorldLock()
    {
        if (world) {
            if (mode == Read)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

class hknpCharacterRigidBody {
public:
    void setAngularVelocity(const hkVector4f& newAVel) throw();
};

class bhkCharacterRigidBody {
public:
    char pad0[0x10];
    hknpCharacterRigidBody* m_character;
    char pad1[0x20 - 0x18];
};

class bhkCharacterController {
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();  virtual void v4();
    virtual void v5();  virtual void v6();  virtual void v7();  virtual void v8();  virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void GetTransform(hkTransformf& arTransf) const throw();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63();
    virtual bhkWorld* GetbhkWorld() const throw();

    void SetTransform(const hkTransformf& arTransformC) throw();

    char pad0[0x300 - 8];
    unsigned int uiFlags;
    bool IsWarping() const { return (uiFlags >> 17) & 1; }
    char pad1[0x450 - 0x304];
};

class hknpCharacterRigidBodyListener {
public:
    virtual ~hknpCharacterRigidBodyListener();
    char pad[0x10 - 8];
};

class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener {
private:
    virtual void RotateImpl(const hkTransformf& arTransf, bool abForceWarp);
public:
    bhkCharacterRigidBody CharRigidBody;
};

// src: PC_PDB_2019 0x141dcbb40
void bhkCharRigidBodyController::RotateImpl(const hkTransformf& arTransf, bool abForceWarp)
{
    WorldLock lock(GetbhkWorld());
    const float fDelta = DAT_146542c2c;
    bhkWorld* pWorld = GetbhkWorld();
    if (fDelta > 0.0f && pWorld && !IsWarping() && !abForceWarp) {
        hkTransformf prevTransf;
        GetTransform(prevTransf);
        hkQuaternionf oldRotation;
        oldRotation.set(prevTransf.getRotation());
        hkQuaternionf newRotation;
        newRotation.set(arTransf.getRotation());
        hkQuaternionf invOld;
        invOld.setInverse(oldRotation);
        hkQuaternionf diffR;
        diffR.setMul(newRotation, invOld);
        diffR.normalize();
        hkVector4f nav = hkVector4f::getZero();
        const hkReal angle = diffR.getAngle();
        if (angle > 0.001f) {
            diffR.getAxis(nav);
            nav.mul(hkSimdFloat32(angle / fDelta));
        }
        CharRigidBody.m_character->setAngularVelocity(nav);
    } else {
        SetTransform(arTransf);
    }
}
}   // namespace f4m_141dcbb40
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
