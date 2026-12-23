// src/f4staging/f4blk_140bf0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bf78f0
namespace f4m_140bf78f0 {
class BSFixedString
{
public:
    const char* data;
    BSFixedString(const char* apString);
    ~BSFixedString();
};

class BSEffectShaderMaterial
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    float fAlpha;
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSEffectShaderMaterial* pMaterial;
};

class BSEffectShaderProperty : public BSShaderProperty
{
public:
};

class NiNode;
class BSGeometry;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual NiNode* IsNode();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual BSGeometry* IsGeometry();
    virtual void VFunc48();
    virtual void VFunc50();
    virtual void VFunc58();
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void VFunc70();
    virtual void VFunc78();
    virtual void VFunc80();
    virtual void VFunc88();
    virtual void VFunc90();
    virtual void VFunc98();
    virtual void VFuncA0();
    virtual void VFuncA8();
    virtual void VFuncB0();
    virtual void VFuncB8();
    virtual void VFuncC0();
    virtual void VFuncC8();
    virtual void VFuncD0();
    virtual void VFuncD8();
    virtual void VFuncE0();
    virtual void VFuncE8();
    virtual void VFuncF0();
    virtual void VFuncF8();
    virtual void VFunc100();
    virtual void VFunc108();
    virtual void VFunc110();
    virtual void VFunc118();
    virtual void VFunc120();
    virtual void VFunc128();
    virtual void VFunc130();
    virtual void VFunc138();
    virtual void VFunc140();
    virtual void VFunc148();
    virtual void VFunc150();
    virtual void VFunc158();
    virtual void VFunc160();
    virtual void VFunc168();
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk08[36];
    NiAVObject** pChildren;
};

class BSGeometry : public NiAVObject
{
public:
    uint64_t unk08[38];
    BSShaderProperty* pShaderProperty;
};

class SimpleAnimationGraphManagerHolder
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class BSIntrusiveRefCounted
{
public:
    uint64_t uiRefCount;
};

class WorkshopMenuGeometry : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    NiNode* spdbGlass;
    NiNode* spDisplay3DRoot;

    void SetGeometryAlpha(const char* apName, float afAlpha);
};

// src: PC_PDB_2019 0x140bf78f0
void WorkshopMenuGeometry::SetGeometryAlpha(const char* apName, float afAlpha)
{
    NiNode* pGlass = spdbGlass;
    NiAVObject* pObject = pGlass->GetObjectByName(BSFixedString(apName));
    if (pObject)
    {
        BSGeometry* pGeom = pObject->IsNode() ? pObject->IsNode()->pChildren[0]->IsGeometry() : pObject->IsGeometry();
        if (pGeom)
        {
            BSEffectShaderProperty* pEffect = dynamic_cast<BSEffectShaderProperty*>(pGeom->pShaderProperty);
            if (pEffect)
            {
                pEffect->pMaterial->fAlpha = afAlpha;
            }
        }
    }
}
}   // namespace f4m_140bf78f0
