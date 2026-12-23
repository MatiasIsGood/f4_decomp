// src/f4staging/f4blk_140730000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"

// @f4 0x1407352b0
namespace f4m_1407352b0 {
extern "C" __declspec(thread) int DAT_146a8c9c0;

extern "C" const float DAT_142c4b1f0;
extern "C" const float DAT_142c5442c;
extern "C" const __m128 DAT_142c48f30;

extern "C" void* DAT_1458cd0a0;
extern "C" void* DAT_1458d0aa8;
extern "C" void* DAT_145ac64f0;

extern "C" int FUN_140198b90(void* apInstance, void* apHandle, bool abArg, unsigned int auiArg);
extern "C" void FUN_1403f62f0(void* apNode, bool abForce);
extern "C" float FUN_140734bf0(void* apSelf, void* apObject);
extern "C" void FUN_1407354c0(void* apObject);
extern "C" void FUN_140735650(void** appOut, void* apHandle, unsigned int auiFlags);
extern "C" void FUN_140d589f0(void* apInstance, void* apObject, void* apParent, bool abFirst, bool abSecond);
extern "C" void FUN_141ba6b50(void* apObject);
extern "C" void FUN_1427af460(void* apInstance, void* apObject);

class NiNode;

struct NiUpdateData
{
    float fTime;
    void* pCamera;
    unsigned long long uiFlags;
    unsigned int uiUpdateMode;

    NiUpdateData(float afTime = 0.0f)
    {
        pCamera = 0;
        uiFlags = 0;
        uiUpdateMode = 0;
        fTime = afTime;
    }
};

class NiObject
{
public:
    virtual void* GetRTTI() const;
    virtual void V01();
    virtual NiNode* IsNode() const;
    virtual NiNode* IsNode();
};

class NiAVObject : public NiObject
{
public:
    virtual NiNode* IsNode_2();                                              // slot 4
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48();
    virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52();
    virtual void UpdateTransformAndBounds(NiUpdateData* apData);            // slot 53

    char m_pad08[0x28];
    NiTransform m_kLocal;   // 0x30
};

class BSTempEffectParticle
{
public:
    char m_pad00[0x10];
    float fLifetime;                // 0x10
    char m_pad14[0x1c];
    NiAVObject* spParticleObject;   // 0x30
    void* spCloneTask;              // 0x38
    void* ModelHandle;              // 0x40
    NiNode* spParentNode;           // 0x48
    NiMatrix3 Rotation;             // 0x50
    NiPoint3 Position;              // 0x80
    float fScale;                   // 0x8c
    unsigned int uiFlags;           // 0x90

protected:
    void Init();    // src: PC_PDB_2019 0x1407352b0
};

// Saves the thread-local marker for the scope.
struct ThreadMarker
{
    int saved;
    ThreadMarker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x3e; }
};

void BSTempEffectParticle::Init()
{
    ThreadMarker marker;

    if (spCloneTask == 0
        && (unsigned int)FUN_140198b90(DAT_1458cd0a0, &ModelHandle, true, 7) == 0)
    {
        FUN_140735650((void**)&spParticleObject, &ModelHandle, uiFlags);
    }

    if (spParticleObject != 0)
    {
        if ((uiFlags & 4) != 0)
        {
            float fControllerLifetime = FUN_140734bf0(this, spParticleObject);
            if (fControllerLifetime != DAT_142c4b1f0)
            {
                if (fControllerLifetime < DAT_142c5442c)
                    fControllerLifetime = DAT_142c5442c;
                fLifetime = fControllerLifetime;
            }
        }

        NiNode* pNode = spParticleObject->IsNode_2();
        if (pNode != 0)
            FUN_1403f62f0(pNode, false);

        {
            NiPoint3& kDst = spParticleObject->m_kLocal.m_Translate;
            kDst.x = Position.x;
            kDst.y = Position.y;
            kDst.z = Position.z;
        }
        {
            NiMatrix3& kDst = spParticleObject->m_kLocal.m_Rotate;
            {
                float w = Rotation.m_pEntry[0].v.w;
                float z = Rotation.m_pEntry[0].v.z;
                float y = Rotation.m_pEntry[0].v.y;
                float x = Rotation.m_pEntry[0].v.x;
                kDst.m_pEntry[0].v.x = x;
                kDst.m_pEntry[0].v.y = y;
                kDst.m_pEntry[0].v.z = z;
                kDst.m_pEntry[0].v.w = w;
            }
            {
                float x = Rotation.m_pEntry[1].v.x;
                float y = Rotation.m_pEntry[1].v.y;
                float z = Rotation.m_pEntry[1].v.z;
                float w = Rotation.m_pEntry[1].v.w;
                kDst.m_pEntry[1].v.x = x;
                kDst.m_pEntry[1].v.y = y;
                kDst.m_pEntry[1].v.z = z;
                kDst.m_pEntry[1].v.w = w;
            }
            {
                float x = Rotation.m_pEntry[2].v.x;
                float y = Rotation.m_pEntry[2].v.y;
                float z = Rotation.m_pEntry[2].v.z;
                float w = Rotation.m_pEntry[2].v.w;
                kDst.m_pEntry[2].v.x = x;
                kDst.m_pEntry[2].v.y = y;
                kDst.m_pEntry[2].v.z = z;
                kDst.m_pEntry[2].v.w = w;
            }
        }
        _mm_store_ss(&spParticleObject->m_kLocal.m_fScale, _mm_and_ps(_mm_load_ss(&fScale), DAT_142c48f30));

        FUN_140d589f0(DAT_145ac64f0, spParticleObject, spParentNode, true, true);
        FUN_1407354c0(spParticleObject);
        FUN_141ba6b50(spParticleObject);

        NiUpdateData updateData;
        spParticleObject->UpdateTransformAndBounds(&updateData);
        FUN_1427af460(DAT_1458d0aa8, spParticleObject);
    }

    DAT_146a8c9c0 = marker.saved;
}
}   // namespace f4m_1407352b0
