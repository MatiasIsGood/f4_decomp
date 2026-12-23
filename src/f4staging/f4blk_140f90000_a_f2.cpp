// src/f4staging/f4blk_140f90000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140f9a9d0
namespace f4m_140f9a9d0 {
class hkbGeneratorOutput;

// src: RTTI. Only the application culling slot is identified here.
class NiAVObject
{
public:
    virtual void UnidentifiedSlot00();
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();
    virtual void UnidentifiedSlot21();
    virtual void UnidentifiedSlot22();
    virtual void UnidentifiedSlot23();
    virtual void UnidentifiedSlot24();
    virtual void UnidentifiedSlot25();
    virtual void UnidentifiedSlot26();
    virtual void UnidentifiedSlot27();
    virtual void UnidentifiedSlot28();
    virtual void UnidentifiedSlot29();
    virtual void UnidentifiedSlot30();
    virtual void UnidentifiedSlot31();
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual void UnidentifiedSlot36();
    virtual void UnidentifiedSlot37();
    virtual void UnidentifiedSlot38();
    virtual void UnidentifiedSlot39();
    virtual void UnidentifiedSlot40();
    virtual void UnidentifiedSlot41();
    virtual void UnidentifiedSlot42();
    virtual void UnidentifiedSlot43();
    virtual void UnidentifiedSlot44();
    virtual void SetAppCulled(bool culled);  // src: NiAVObject symbols
};

class BSShaderUtil
{
public:
    static void SetMaterialAlpha(NiAVObject* object, float alpha, bool recurse);  // src: PC_PDB_2019
};

class BShkFloatController
{
public:
    virtual ~BShkFloatController();
    virtual void UnidentifiedSlot01();
    float GetRawValue(const hkbGeneratorOutput& arOutput) const;  // src: PC_PDB_2019

protected:
    const void* binding;  // src: reasoned name for the controller state preceding its target
    NiAVObject* target;  // src: reasoned name from the scene object receiving the fade
};

class BGShkMatFadeController : public BShkFloatController
{
public:
    virtual void Sync(const hkbGeneratorOutput& arOutput);

private:
    float fLastFade;  // src: PC_PDB_2019
};

extern const float DAT_142cbf224;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x140f9a9d0
void BGShkMatFadeController::Sync(const hkbGeneratorOutput& arOutput)
{
    NiAVObject* object = target;
    if (!object)
        return;

    const float rawFade = GetRawValue(arOutput);
    float alpha = rawFade;
    if (rawFade == DAT_142cbf224 && DAT_142cbf224 == fLastFade)
        return;

    if (rawFade > DAT_142c48d60)
        alpha = DAT_142c48d60;
    else if (rawFade < 0.0f)
        alpha = 0.0f;

    if (alpha == fLastFade)
        return;

    const bool culled = alpha == 0.0f;
    object->SetAppCulled(culled);
    fLastFade = rawFade;
    if (!culled)
        BSShaderUtil::SetMaterialAlpha(object, alpha, false);
}
}   // namespace f4m_140f9a9d0
