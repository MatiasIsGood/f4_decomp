// src/f4staging/f4blk_142840000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x142842000
namespace f4m_142842000 {
struct Node_142842000;
struct Leaf_142842000;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_142842000 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_142842000* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_142842000* AsLeaf();
};

struct Node_142842000 {
    uint8_t unk00[0x128];
    Object_142842000** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_142842510(void* visitor, Leaf_142842000* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_142842000(Object_142842000* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_142842000* leaf = object->AsLeaf()) {
            result = FUN_142842510(visitor, leaf);
        } else if (Node_142842000* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_142842000* child = node->children[i];
                result = FUN_142842000(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_142842000

// @f4 0x1428420c0
namespace f4m_1428420c0 {
struct Node_1428420c0;
struct Leaf_1428420c0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1428420c0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1428420c0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1428420c0* AsLeaf();
};

struct Node_1428420c0 {
    uint8_t unk00[0x128];
    Object_1428420c0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_142842700(void* visitor, Leaf_1428420c0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1428420c0(Object_1428420c0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1428420c0* leaf = object->AsLeaf()) {
            result = FUN_142842700(visitor, leaf);
        } else if (Node_1428420c0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1428420c0* child = node->children[i];
                result = FUN_1428420c0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1428420c0

// @f4 0x1428422a0
namespace f4m_1428422a0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1428422a0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1428422a0

// @f4 0x142842370
namespace f4m_142842370 {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual unsigned __int64 V64();
};

void FUN_1428be180(unsigned __int64);

unsigned int FUN_142842370(void*, Arg1* apArg1)
{
	unsigned __int64 r0 = apArg1->V64();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	FUN_1428be180(v0);
	}
	return 0;
}
}   // namespace f4m_142842370

// @f4 0x1428423a0
namespace f4m_1428423a0 {
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

extern NiRTTI DAT_145c0a160;
extern NiRTTI DAT_1467331d0;
extern NiRTTI DAT_1467331c0;
extern NiRTTI DAT_1467336a8;
extern NiRTTI DAT_146721908;

class BSGeometry;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void v08();
    virtual const NiRTTI* GetRTTI() const;
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual BSGeometry* IsGeometry();
};

class NiAVObject : public NiObject
{
public:
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
};

class BSShaderProperty : public NiObject
{
public:
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint64_t m_uiFlags;
};

class NiAlphaProperty : public NiObject
{
public:
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t m_uFlags;
};

class BSGeometry : public NiAVObject
{
public:
    void* unk120;
    void* unk128;
    NiAlphaProperty* m_spAlphaProperty;
    BSShaderProperty* m_spShaderProperty;
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BS_VISIT_CONTINUE = 0,
        BS_VISIT_STOP = 1
    };
}


namespace BSMultiIndexTriShapeUtils
{
    class DoProcessMultiIndexGeometry
    {
    public:
        NiPoint3 vWorldDirection;
        float fThreshold;
        bool& bProcessed;
        BSVisit::BSVisitControl operator()(NiAVObject* apAVObject);
    };
}

// src: PC_PDB_2019 0x1428423a0
BSVisit::BSVisitControl BSMultiIndexTriShapeUtils::DoProcessMultiIndexGeometry::operator()(NiAVObject* apAVObject)
{
    BSGeometry* pGeometry = apAVObject->IsGeometry();
    bool bType0;
    bool bType1;
    bool bType2;
    bool bType3;
    if (!pGeometry)
    {
        bType0 = false;
        bType1 = false;
        bType2 = false;
        bType3 = false;
    }
    else
    {
        bType0 = pGeometry->GetRTTI() == &DAT_145c0a160;
        bType1 = pGeometry->GetRTTI() == &DAT_1467331d0;
        bType2 = pGeometry->GetRTTI() == &DAT_1467331c0;
        bType3 = pGeometry->GetRTTI() == &DAT_1467336a8;
    }
    bool bFlag = false;
    bool bAlphaTest = false;
    bool bAlphaBlend = false;
    if (pGeometry && (bType0 || bType1 || bType2 || bType3))
    {
        BSShaderProperty* pShader = pGeometry->m_spShaderProperty;
        bool bLighting;
        if (!pShader)
            bLighting = false;
        else
            bLighting = pShader->GetRTTI() == &DAT_146721908;
        if ((pShader->m_uiFlags & 0x4000000) > 0)
            bFlag = true;
        NiAlphaProperty* pAlpha = pGeometry->m_spAlphaProperty;
        if (pAlpha)
        {
            bAlphaTest = (pAlpha->m_uFlags >> 9) & 1;
            bAlphaBlend = pAlpha->m_uFlags & 1;
        }
        if (bLighting && !bAlphaTest && !bAlphaBlend && (!bFlag || bType1))
        {
            const uint32_t previousContext = DAT_146a8c9c0;
            DAT_146a8c9c0 = 0;
            float fTmp = this->fThreshold;
            (void)fTmp;
            DAT_146a8c9c0 = previousContext;
        }
    }
    return BSVisit::BS_VISIT_CONTINUE;
}
}   // namespace f4m_1428423a0

// @f4 0x142842700
namespace f4m_142842700 {
extern const float DAT_142c48d60;
extern const float DAT_142c4caf0;

void FUN_142841c40(void* array, void* functor);

struct BSMultiIndexTriShape;
struct BSFadeNode;
struct BSGeometry;

struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

struct BSMultiIndexTriShape {
    char padding[0x1cc];
    NiColorA fMaterialParams;
    float fMaterialScale;
    float fNormalDampener;
};

struct BSGeometryVTbl {
    void* reserved[0x40];
    BSMultiIndexTriShape* (*IsMultiIndexTriShape)(BSGeometry*);
};

struct BSGeometry {
    BSGeometryVTbl* vftable;
};

struct BSMaterialObjectVTbl {
    void (*destructor)(void*);
    void (*EnsureLoaded)(void*);
};

struct BSMaterialObject {
    BSMaterialObjectVTbl* vftable;
    float fFalloffScale;
    float fFalloffBias;
    float fNoiseUVScale;
    float fMaterialUVScale;
    float projectionDir[3];
    float fNormalDampener;
    float fRed;
    float fGreen;
    float fBlue;
    int biSinglePass;
    BSTArrayBase PropertyA;
};

struct DoProcessShaderProperty {
    BSMaterialObject* pMaterial;
    BSFadeNode* pFadeNode;
};

struct DoSetShaderProperty {
    BSMultiIndexTriShape* pMITriShape;
    BSFadeNode* pFadeNode;
};

int FUN_142842700(DoProcessShaderProperty* self, BSGeometry* apGeometry)
{
    BSMultiIndexTriShape* tri = apGeometry->vftable->IsMultiIndexTriShape(apGeometry);
    if (tri)
    {
        BSFadeNode* fadeNode = self->pFadeNode;
        BSMaterialObject* material = self->pMaterial;
        {
            DoSetShaderProperty setShaderPropertyFunctor;
            setShaderPropertyFunctor.pFadeNode = fadeNode;
            setShaderPropertyFunctor.pMITriShape = tri;
            material->vftable->EnsureLoaded(material);
            FUN_142841c40(&material->PropertyA, &setShaderPropertyFunctor);
        }

        NiColorA params = tri->fMaterialParams;
        params.r = self->pMaterial->fFalloffScale;
        params.g = self->pMaterial->fFalloffBias;
        params.b = 1.0f / self->pMaterial->fNoiseUVScale;
        tri->fMaterialParams = params;
        float fScale = 0.0001f;
        if (1.0f / self->pMaterial->fMaterialUVScale >= fScale)
            fScale = 1.0f / self->pMaterial->fMaterialUVScale;
        tri->fMaterialScale = fScale;
        tri->fNormalDampener = self->pMaterial->fNormalDampener;
    }
    return 0;
}
}   // namespace f4m_142842700

// @f4 0x142842800
namespace f4m_142842800 {
struct NiRTTI;

// src: RTTI and the virtual type query.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI and the shader flag setter.
struct BSShaderProperty
{
    void SetFlag(unsigned int flag, bool enabled);

    uintptr_t unknown00, unknown08, unknown10, unknown18;
    uintptr_t unknown20, unknown28, unknown30, unknown38;
    uintptr_t unknown40;
    void* shaderData;
};

// src: reasoned from the shader property used while combining geometry.
struct CombinedGeometry
{
    uintptr_t unknown000, unknown008, unknown010, unknown018;
    uintptr_t unknown020, unknown028, unknown030, unknown038;
    uintptr_t unknown040, unknown048, unknown050, unknown058;
    uintptr_t unknown060, unknown068, unknown070, unknown078;
    uintptr_t unknown080, unknown088, unknown090, unknown098;
    uintptr_t unknown0A0, unknown0A8, unknown0B0, unknown0B8;
    uintptr_t unknown0C0, unknown0C8, unknown0D0, unknown0D8;
    uintptr_t unknown0E0, unknown0E8, unknown0F0, unknown0F8;
    uintptr_t unknown100, unknown108, unknown110, unknown118;
    uintptr_t unknown120, unknown128, unknown130, unknown138;
    uintptr_t unknown140, unknown148, unknown150, unknown158;
    uintptr_t unknown160, unknown168, unknown170, unknown178;
    uintptr_t unknown180, unknown188, unknown190, unknown198;
    uintptr_t unknown1A0, unknown1A8, unknown1B0, unknown1B8;
    BSShaderProperty* shaderProperty;
};

// src: reasoned from the callback's lighting property check and shader data assignment.
struct CombinedGeometryShaderVisitor
{
    CombinedGeometry* geometry;
    void* shaderData;

    int Visit(NiObject* const& property) const;
};

extern const NiRTTI DAT_146721908;
void FUN_1428be1c0(CombinedGeometry* geometry, NiObject* property);

// src: reasoned from the callback's shader data assignment.
int CombinedGeometryShaderVisitor::Visit(NiObject* const& property) const
{
    const auto hasLightingType = [](NiObject* candidate) {
        return candidate && candidate->GetRTTI() == &DAT_146721908;
    };
    if (property && hasLightingType(property)) {
        FUN_1428be1c0(geometry, property);
        geometry->shaderProperty->shaderData = shaderData;
        geometry->shaderProperty->SetFlag(26, true);
    }
    return 1;
}
}   // namespace f4m_142842800
