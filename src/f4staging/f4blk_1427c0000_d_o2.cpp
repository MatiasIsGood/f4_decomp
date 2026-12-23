// src/f4staging/f4blk_1427c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <cstdint>

// @f4 0x1427cd200
namespace f4m_1427cd200 {
class BSShaderMaterial;

void FUN_142826550(BSShaderMaterial* material, uint32_t unk1, uint32_t unk2, bool unk3);

// A lighting shader property: flags at 0x30, its material at 0x58.  src: modding community (F4SE BSShaderProperty)
class BSLightingShaderProperty {
public:
    void LoadTextureSet(uint32_t unk1);

    char unk00[0x30];
    uint64_t flags;
    char unk38[0x20];
    BSShaderMaterial* shaderMaterial;
};

// Loads the material's textures (callers usually pass 0).  src: modding community (F4SE 0.6.23)
void BSLightingShaderProperty::LoadTextureSet(uint32_t unk1)
{
    FUN_142826550(shaderMaterial, unk1, 0, (flags & 0x1000) <= 0);
}
}   // namespace f4m_1427cd200

// @f4 0x1427cd220
namespace f4m_1427cd220 {
extern unsigned char DAT_146721908[];

class NiRTTI
{
public:
	const char* m_pcName;
	const NiRTTI* m_pkBaseRTTI;
};

class NiAVObject;
class NiNode;
class BSGeometry;
class BSFadeNode;
class BSMultiBoundNode;
class NiSwitchNode;
class NiCollisionObject;
class NiTimeController;
class NiExtraDataContainer;
class NiProperty;

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

template <class T>
class NiTNewInterface
{
};

template <class T, class U>
class NiTArray
{
public:
	virtual ~NiTArray();
	T* m_pBase;
	unsigned short m_usMaxSize;
	unsigned short m_usSize;
	unsigned short m_usESize;
	unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiObject : public NiRefObject
{
public:
	virtual const NiRTTI* GetRTTI();
	virtual const NiNode* IsNode();
	virtual NiNode* IsNode_2();
	virtual NiSwitchNode* IsSwitchNode();
	virtual BSFadeNode* IsFadeNode();
	virtual BSMultiBoundNode* IsMultiBoundNode();
	virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
	BSFixedString m_kName;
	NiPointer<NiTimeController> m_spControllers;
	NiExtraDataContainer* pExtra;
};

struct NiBound
{
	NiPoint3 m_kCenter;
	float m_fRadius;
};

class NiAVObject : public NiObjectNET
{
public:
	NiNode* m_pkParent;
	NiTransform m_kLocal;
	NiTransform m_kWorld;
	NiBound m_kWorldBound;
	NiTransform m_kPreviousWorld;
	NiPointer<NiCollisionObject> m_spCollisionObject;
	unsigned __int64 m_uFlags;
	unsigned __int64 uiUserData;
	float fFadeAmount;
	unsigned char eMultType;
	unsigned char cMeshLODFadingLevel;
	unsigned char ucCurrentMeshLODLevel;
	unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
public:
	NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
	unsigned int DirtyState;
	float fMeshLODFadeAmount;
};

class BSGeometry : public NiAVObject
{
public:
	NiBound kModelBound;
	NiPointer<NiProperty> spProperties[2];
};

class NiProperty : public NiObjectNET
{
};

class BSShaderProperty : public NiProperty
{
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
	static BSLightingShaderProperty* FindPerPixelLighting(NiNode* apNode);
	static BSLightingShaderProperty* FindPerPixelLighting_Recurse(NiNode* apNode);
};

// src: PC_PDB_2019 0x1427cd220
BSLightingShaderProperty* BSLightingShaderProperty::FindPerPixelLighting(NiNode* apNode)
{
	unsigned short childCount = apNode->m_kChildren.m_usSize;
	if (childCount == 0)
		return 0;

	unsigned int childIndex = childCount - 1;
	for (;;)
	{
		NiAVObject* child = apNode->m_kChildren.m_pBase[childIndex].m_pObject;
		if (child != 0)
		{
			NiNode* childNode = child->IsNode_2();
			BSGeometry* childGeometry = child->IsGeometry();
			if (childNode != 0 && childGeometry == 0)
			{
				if (childNode->m_kChildren.m_usSize > 0)
				{
					NiAVObject* firstChild = childNode->m_kChildren.m_pBase[0].m_pObject;
					if (firstChild != 0)
						childGeometry = firstChild->IsGeometry();
				}
			}
			if (childGeometry != 0)
			{
				NiProperty* property = childGeometry->spProperties[1].m_pObject;
				if (property != 0 && property->GetRTTI() == (const NiRTTI*)DAT_146721908)
					return static_cast<BSLightingShaderProperty*>(property);
			}
			if (childIndex == 0)
				break;
			--childIndex;
			continue;
		}
		if (childIndex == 0)
			break;
		--childIndex;
	}
	return FindPerPixelLighting_Recurse(apNode);
}
}   // namespace f4m_1427cd220

// @f4 0x1427cd300
namespace f4m_1427cd300 {
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class BSLightingShaderProperty;

class NiRTTI;

extern const NiRTTI DAT_146721908;

class BSShaderProperty : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    static BSLightingShaderProperty* FindPerPixelLighting_Recurse(NiNode* apNode);
};

class NiAVObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();

    BSFixedString kName;
    void* pControllers;
    void* pExtraData;
    uint64_t unk28;
    NiNode* pParent;
    uint64_t unk38;
    NiTransform kLocal;
    NiTransform kWorld;
    NiTransform kPreviousWorld;
    NiPoint3 kWorldBoundCenter;
    float fWorldBoundRadius;
    uint64_t uiFlags;
    uint64_t unk118;
};

class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

protected:
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    unsigned int GetChildCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int auiIndex) const { return m_kChildren.GetAt(auiIndex); }

    NiTObjectArray m_kChildren;
    uint32_t uiDirtyState;
    float fMeshLODFadeAmount;
};

class BSGeometry : public NiAVObject
{
public:
    BSShaderProperty* QShaderProperty() const { return pShaderProperty; }

    NiPoint3 kModelBoundCenter;
    float fModelBoundRadius;
    void* pAlphaProperty;
    BSShaderProperty* pShaderProperty;
};

// src: PC_PDB_2019 0x1427cd300
BSLightingShaderProperty* BSLightingShaderProperty::FindPerPixelLighting_Recurse(NiNode* apNode)
{
    BSLightingShaderProperty* pResult = 0;
    if (apNode->GetChildCount() == 0)
    {
        return 0;
    }

    unsigned int uiChildCount = apNode->GetChildCount();
    for (unsigned int uiIndex = 0; uiIndex < uiChildCount; ++uiIndex)
    {
        if (pResult)
        {
            return pResult;
        }

        NiAVObject* pChild = apNode->GetAt(uiIndex);
        if (pChild)
        {
            if (pChild->IsNode())
            {
                pResult = FindPerPixelLighting_Recurse(static_cast<NiNode*>(pChild));
            }
            else if (pChild->IsGeometry())
            {
                BSShaderProperty* pProperty = static_cast<BSGeometry*>(pChild)->QShaderProperty();
                if (pProperty && pProperty->GetRTTI() == &DAT_146721908)
                {
                    return static_cast<BSLightingShaderProperty*>(pProperty);
                }
            }
        }
    }

    return pResult;
}
}   // namespace f4m_1427cd300

// @f4 0x1427cd3e0
namespace f4m_1427cd3e0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1427cd3e0(Obj* self) { return (Obj*)((char*)self + 0xc0); }
}   // namespace f4m_1427cd3e0

// @f4 0x1427cd3f0
namespace f4m_1427cd3f0 {
struct Type;extern Type DAT_146721908;struct Node;struct Object;
struct Property{virtual void v0();virtual void v1();virtual Type* GetType();void* p8;void* p10;void* p18;void* p20;void* p28;unsigned __int64 flags:32;void FUN_1427bc3e0(unsigned,bool);void FUN_140054170();void FUN_1427ca160(float);unsigned __int64 GetFlags(){return flags;}};
struct Object{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual Node* AsNode();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual Object* AsGeometry();void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;Property* property;};
struct Node{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;Object** children;unsigned short capacity,count;};
void FUN_1427cd3f0(Object*o,bool enabled,float value,bool other){if(!o)return;if(o->AsGeometry()){Property*p=o->AsGeometry()->property;if(p){p->FUN_1427bc3e0(2,enabled);if(p->GetType()==&DAT_146721908&&(p->GetFlags()&0x8000ui64)<=0){p->FUN_140054170();p->FUN_1427bc3e0(13,enabled);p->FUN_1427ca160(value);}}}else{Node*n=o->AsNode();if(n){unsigned count=n->count;for(unsigned i=0;i<count;++i){Object*c=n->children[i];if(c)FUN_1427cd3f0(c,enabled,value,other);}}}}
}   // namespace f4m_1427cd3f0

// @f4 0x1427cd520
namespace f4m_1427cd520 {
// src: PC_PDB_2019 0x1427cd520

class BSGeometry;

class BSLightingShaderProperty {
public:
    uint8_t unk00[0x30];
    uint64_t flags;

    uint32_t DetermineBaseTechnique(BSGeometry* apGeom) const;
};

uint32_t BSLightingShaderProperty::DetermineBaseTechnique(BSGeometry*) const {
    uint64_t f = flags;
    bool b01 = (f & 0x2ULL) > 0;
    bool b12 = (f & 0x1000ULL) > 0;
    bool b61 = (f & 0x2000000000000000ULL) > 0;
    bool b07 = (f & 0x80ULL) > 0;
    bool b38 = (f & 0x4000000000ULL) > 0;
    bool b18 = (f & 0x40000ULL) > 0;
    bool b10 = (f & 0x400ULL) > 0;
    bool b21 = (f & 0x200000ULL) > 0;
    bool b14 = (f & 0x4000ULL) > 0;
    bool b46 = (f & 0x400000000000ULL) > 0;
    bool b33 = (f & 0x200000000ULL) > 0;
    bool b34 = (f & 0x400000000ULL) > 0;
    bool b23 = (f & 0x800000ULL) > 0;
    bool b56 = (f & 0x100000000000000ULL) > 0;
    bool b53 = (f & 0x20000000000000ULL) > 0;
    bool b37 = (f & 0x2000000000ULL) > 0;
    bool b17 = (f & 0x20000ULL) > 0;

    uint32_t tech = 0;
    uint32_t sub = 0;
    if (b37) {
        sub = 1;
    }
    if (b01) {
        sub |= 2;
    }
    if (b12) {
        sub |= 4;
    }
    if (b23) {
        sub |= 8;
    }
    if (b53) {
        sub |= 0x10;
    }
    if (b07) {
        tech = 1;
    }
    if (b38) {
        tech = 2;
    }
    if (b10) {
        tech = 4;
    }
    if (b21) {
        tech = 5;
    }
    if (b18) {
        tech = 6;
    }
    if (b14) {
        tech = 8;
    }
    if (b46) {
        tech = 0x13;
    }
    if (b33) {
        tech = 0x12;
    }
    if (b56) {
        tech = 0xb;
    }
    if (b61) {
        tech = 0xc;
    }
    if (b34) {
        tech = 0xd;
    }
    if (b17) {
        tech = 0x10;
    }
    return (tech << 8) | sub;
}
}   // namespace f4m_1427cd520

// @f4 0x1427cd700
namespace f4m_1427cd700 {
// An object carrying a 64-bit flag word at +0x30.  src: reasoned name
struct FlagOwner
{
    uint8_t m_auGap00[0x30];
    uint64_t m_uFlags;  // 0x30
};

// src: reasoned name — maps the flag word to a small feature mask.
uint32_t FUN_1427cd700(FlagOwner* self)
{
    uint64_t flags = self->m_uFlags;
    uint32_t mask = ((flags & 0x1000) <= 0) ? 0x1a : 2;

    if ((flags & 2) > 0)
        mask |= 4;
    if ((flags & 0x2000000000ULL) > 0)
        mask |= 1;
    if ((flags & 0x4000) > 0)
        mask |= 0x20;
    if ((flags & 0x20000) > 0)
        mask |= 0x40;

    if ((flags & 0x2000000000000000ULL) > 0 && (flags & 0x1000000000000000ULL) <= 0)
        mask |= 1u << 26;
    if ((flags & 0x2000000000000000ULL) > 0 && (flags & 0x1000000000000000ULL) > 0)
        mask |= 1u << 30;

    return mask;
}
}   // namespace f4m_1427cd700
