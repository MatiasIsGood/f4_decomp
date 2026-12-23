// src/f4staging/f4blk_141d80000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d83bd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d83bd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpPhysicsSystemData : public hkReferencedObject
{
};

class hknpPhysicsSystem : public hkReferencedObject
{
};

class bhkWorld;

class bhkPhysicsSystem : public NiRefObject
{
public:
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual hknpPhysicsSystem* CreateSystemInstance(bhkWorld& arWorld, const hkTransformf& arInitialTransf);

    bool CreateInstance(bhkWorld& arWorld, const hkTransformf& arInitialTransf);
    bool ChangeWorld(bhkWorld& arWorld, const hkTransformf& arInitialTransf);

    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;
};

// src: PC_PDB_2019 0x141d83bd0
bool bhkPhysicsSystem::CreateInstance(bhkWorld& arWorld, const hkTransformf& arInitialTransf)
{
    bool bCreated = false;
    if (!spSystemInstance && spSystemData)
    {
        spSystemInstance.setAndDontIncrementRefCount(CreateSystemInstance(arWorld, arInitialTransf));
        bCreated = true;
    }
    else
    {
        ChangeWorld(arWorld, arInitialTransf);
    }
    return bCreated;
}
}   // namespace f4m_141d83bd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d83ed0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d83ed0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class bhkWorld;

class hknpWorld : public hkReferencedObject
{
};

class hknpBSWorld : public hknpWorld
{
public:
    unsigned char pad10[0x6C0];
    bhkWorld* pBhkWorld;

    bhkWorld* GetBhkWorld() const { return pBhkWorld; }
};

class hknpPhysicsSystemData : public hkReferencedObject
{
};

class hknpPhysicsSystem : public hkReferencedObject
{
public:
    unsigned char pad10[0x08];
    hknpWorld* m_world;

    void removeFromWorld();
};

class bhkWorld : public NiRefObject
{
public:
    unsigned char pad10[0x50];
    hkRefPtr<hknpBSWorld> spWorldNP;

    void RemovePhysicsSystem(hknpPhysicsSystem& arSystem);
};

class bhkPhysicsSystem : public NiRefObject
{
public:
    bool CreateInstance(bhkWorld& arWorld, const hkTransformf& arInitialTransf);
    bool ChangeWorld(bhkWorld& arWorld, const hkTransformf& arInitialTransf);

    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;
};

// src: PC_PDB_2019 0x141d83ed0
bool bhkPhysicsSystem::ChangeWorld(bhkWorld& arWorld, const hkTransformf& arInitialTransf)
{
    bool bChanged = false;
    if (spSystemInstance)
    {
        hknpWorld* pOldNPWorld = spSystemInstance->m_world;
        if (pOldNPWorld != arWorld.spWorldNP)
        {
            bhkWorld* pOldWorld = pOldNPWorld ? static_cast<hknpBSWorld*>(pOldNPWorld)->GetBhkWorld() : 0;
            if (pOldWorld)
                pOldWorld->RemovePhysicsSystem(*spSystemInstance);
            else
                spSystemInstance->removeFromWorld();

            spSystemInstance = 0;
            CreateInstance(arWorld, arInitialTransf);
            bChanged = true;
        }
    }
    return bChanged;
}
}   // namespace f4m_141d83ed0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
