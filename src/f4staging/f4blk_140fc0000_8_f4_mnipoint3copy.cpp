// src/f4staging/f4blk_140fc0000_8_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"

// @f4 0x140fc8380
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140fc8380 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiAVObject;
class NiNode;
class bhkNPCollisionObject;
class BGSMaterialType : public TESForm
{
};
struct BGSSaveLoadFormHeader
{
    unsigned char cData[0x10];
};

// src: RTTI (TESObjectREFR); only the slots this function needs
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void vf04a();
    virtual void vf04b();
    virtual void vf04c();
    virtual void vf04d();
    virtual void vf04e();
    virtual void vf04f();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf05a();
    virtual void vf05b();
    virtual void vf05c();
    virtual void vf05d();
    virtual void vf05e();
    virtual void vf05f();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf06a();
    virtual void vf06b();
    virtual void vf06c();
    virtual void vf06d();
    virtual void vf06e();
    virtual void vf06f();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf07a();
    virtual void vf07b();
    virtual void vf07c();
    virtual void vf07d();
    virtual void vf07e();
    virtual void vf07f();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf08a();
    virtual void vf08b();
    // src: reasoned name (slot 140, the reference's loaded 3D root)
    virtual NiAVObject* Get3D() const;
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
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

class HandleManager;

struct HandleEntry
{
    uint32_t uiBits;             // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];   // the handle table of the handle manager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm* apForm, unsigned int auiVersion);
    void SaveDataEndian(const void* apData, unsigned int auiLength, unsigned int auiSize, unsigned int auiVersion);
    template <class T>
    void SaveData(const T* apValues, unsigned int auiSize, unsigned int auiVersion)
    {
        if (auiSize == sizeof(T))
            SaveValue(*apValues);
        else
            SaveDataEndian(apValues, auiSize, sizeof(T), auiVersion);
    }
    // src: reasoned name (writes one value of the buffer's own size in place; takes it by value)
    template <class T>
    void SaveValue(T value)
    {
        unsigned int uiEnd = iBufferPosition + sizeof(T);
        if (uiEnd > iBufferSize)
            ExpandBuffer(uiEnd);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = value;
        iBufferPosition = uiEnd;
    }

protected:
    void ExpandBuffer(unsigned int auiSize);

public:
    char* pBuffer;                  // 08
    unsigned int iBufferSize;       // 10
    unsigned int iBufferPosition;   // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveLoadFormHeader Header;   // 18
    TESForm* pForm;                 // 28
};

// src: PC_PDB_2019 (bhkCollisionQueryResultHandle)
struct bhkCollisionQueryResultHandle
{
    unsigned __int64 iHandle;
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
    };
}

enum COL_LAYER
{
};

enum ImpactResult
{
};

// src: PC_PDB_2019 (Projectile)
class Projectile
{
public:
    // src: PC_PDB_2019 (Projectile::ImpactData)
    struct ImpactData
    {
        void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

        NiPoint3 kLocation;                                                         // 00
        NiPoint3 kNormal;                                                           // 0c
        bhkCollisionQueryResultHandle hImpactDecalQuery;                            // 18
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollidee;   // 20
        NiPointer<bhkNPCollisionObject> spColObj;                                   // 28
        BGSMaterialType* pMaterialType;                                             // 30
        BGSBodyPartDefs::LIMB_ENUM eDamageLimb;                                     // 38
        COL_LAYER eCollisionLayer;                                                  // 3c
        NiPointer<NiNode> spClosestBone;                                            // 40
        ImpactResult eResultOverride;                                               // 48
        float fDecalSize;                                                           // 4c
        unsigned int iCollisionShapeKey;                                            // 50
        short sTargetWorldObjectCount;                                              // 54
        short sTargetWorldObjectIndex;                                              // 56
        bool bProcessed;                                                            // 58
        bool bSpellCast;                                                            // 59
        bool bEffectSpawned;                                                        // 5a
        bool bBackface;                                                             // 5b
    };
};

// src: symbol map (the lambda passed to BSVisit::TraverseScenegraphNPCollision in ImpactData::SaveGame; captures this)
struct lambda_515f487838d9bf3d9c19022d0b1ea5cd
{
    Projectile::ImpactData* pThis;
};

// src: symbol map (BSVisit::TraverseScenegraphNPCollision<lambda_515f487838d9bf3d9c19022d0b1ea5cd>)
unsigned int FUN_140fdc830(NiAVObject* apRoot, lambda_515f487838d9bf3d9c19022d0b1ea5cd& arFunctor);

// src: PC_PDB_2019 0x140fc8380
void Projectile::ImpactData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(&kLocation, sizeof(kLocation), 0);
    apSaveGameBuffer->SaveData(&kNormal, sizeof(kNormal), 0);
    apSaveGameBuffer->SaveFormID(pMaterialType, 0);
    apSaveGameBuffer->SaveDataEndian(&eDamageLimb, 4, 4, 0);
    apSaveGameBuffer->SaveData(&bProcessed, sizeof(bProcessed), 0);
    sTargetWorldObjectCount = 0;
    sTargetWorldObjectIndex = 0;
    NiPointer<TESObjectREFR> spcollidee;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCollidee, spcollidee);
    if (spcollidee && spColObj) {
        lambda_515f487838d9bf3d9c19022d0b1ea5cd kFunctor = { this };
        FUN_140fdc830(spcollidee->Get3D(), kFunctor);
    }
    apSaveGameBuffer->SaveData(&sTargetWorldObjectCount, sizeof(sTargetWorldObjectCount), 0);
    apSaveGameBuffer->SaveData(&sTargetWorldObjectIndex, sizeof(sTargetWorldObjectIndex), 0);
    apSaveGameBuffer->SaveFormID(spcollidee, 0);
    apSaveGameBuffer->SaveDataEndian(&eCollisionLayer, 4, 4, 0);
    apSaveGameBuffer->SaveDataEndian(&eResultOverride, 4, 4, 0);
    apSaveGameBuffer->SaveData(&bSpellCast, sizeof(bSpellCast), 0);
    apSaveGameBuffer->SaveData(&fDecalSize, sizeof(fDecalSize), 0);
    apSaveGameBuffer->SaveData(&bEffectSpawned, sizeof(bEffectSpawned), 0);
    apSaveGameBuffer->SaveData(&bBackface, sizeof(bBackface), 0);
    apSaveGameBuffer->SaveData(&iCollisionShapeKey, sizeof(iCollisionShapeKey), 0);
}
}   // namespace f4m_140fc8380
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
