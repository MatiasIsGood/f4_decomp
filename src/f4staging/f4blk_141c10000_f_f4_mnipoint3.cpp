// src/f4staging/f4blk_141c10000_f_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141c1ffb0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c1ffb0 {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141c1ffb0

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

extern const float DAT_14384a538;
extern const float DAT_14384a53c;
extern const float DAT_14384a540;
extern const NiQuaternion DAT_145c0a848;

class NiQuatTransform
{
public:
    __forceinline NiQuatTransform() { m_kTranslate.x = DAT_14384a538; m_kTranslate.y = DAT_14384a53c; m_kTranslate.z = DAT_14384a540; m_kRotate = DAT_145c0a848; }
    void SetTranslateValid(bool abValid) { if (!abValid) m_kTranslate.x = -3.402823466e+38F; }
    void SetRotateValid(bool abValid) { if (!abValid) m_kRotate.m_fX = -3.402823466e+38F; }
    void SetScaleValid(bool abValid) { if (!abValid) m_fScale = -3.402823466e+38F; }
    void MakeInvalid() { SetTranslateValid(false); SetRotateValid(false); SetScaleValid(false); }

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

class NiTransformData;

template<class T> class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
};

class NiInterpolator : public NiObject
{
public:
    float m_fLastTime;
    uint32_t m_uiPad14;
};

class NiKeyBasedInterpolator : public NiInterpolator
{
protected:
    NiKeyBasedInterpolator();
};

class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    __forceinline NiTransformInterpolator() : m_spData(0), m_usLastTransIdx(0), m_usLastRotIdx(0), m_usLastScaleIdx(0), bPose(false) { m_kTransformValue.SetTranslateValid(false); m_kTransformValue.SetRotateValid(false); m_kTransformValue.SetScaleValid(false); }
    virtual ~NiTransformInterpolator();
    static NiObject* CreateObject();

    NiQuatTransform m_kTransformValue;
    NiPointer<NiTransformData> m_spData;
    unsigned short m_usLastTransIdx;
    unsigned short m_usLastRotIdx;
    unsigned short m_usLastScaleIdx;
    bool bPose;
};

NiObject* NiTransformInterpolator::CreateObject()
{
    MemoryContextScope kScope(0x74);
    return new NiTransformInterpolator;
}
}   // namespace f4m_141c1ffb0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
