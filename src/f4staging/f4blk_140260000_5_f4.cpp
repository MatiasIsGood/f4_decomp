// src/f4staging/f4blk_140260000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"

// @f4 0x140265bd0
namespace f4m_140265bd0 {
struct Object;
struct Type_1458e1160;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct Object
{
	void** pVtable;
	char pad08[0x138];
	Type_1458e1160* p140;
};

struct Type_1458e1160
{
	char pad00[0x8];
	volatile long u8;
};

extern Type_1458e1160* DAT_1458e1160;
extern char DAT_142c677cc[];
extern void* DAT_142c675a8[];
void FUN_141cd4710();
void FUN_141b97820(Object*, const BSFixedString&);

Object* FUN_140265bd0(Object* apThis)
{
	FUN_141cd4710();
	apThis->pVtable = DAT_142c675a8;
	Type_1458e1160* v0 = (Type_1458e1160*)DAT_1458e1160;
	apThis->p140 = v0;
	if (v0)
	{
	_InterlockedIncrement(&v0->u8);
	}
	FUN_141b97820(apThis, BSFixedString((const char*)DAT_142c677cc));
	return apThis;
}
}   // namespace f4m_140265bd0

// @f4 0x140265cb0
namespace f4m_140265cb0 {
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiNode;
class NiAVObject;


template<class T> class NiPointer {
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

class NiObject : public NiRefObject {};
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};
class NiMatrix3 { public: float m_pEntry[3][4]; };
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};
class NiAVObject : public NiObjectNET {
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
template<class T> class NiTArray {
public:
    virtual ~NiTArray();
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }
    unsigned short GetSize() const { return m_usSize; }
    bool TryGet(unsigned int i, NiAVObject*& apOut) const {
        if (i >= m_usSize)
            return false;
        apOut = m_pBase[i].m_pObject;
        return true;
    }
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};
class NiNode : public NiAVObject {
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};
class BSNiNode : public NiNode {
public:
    virtual ~BSNiNode();
};
namespace NVFlex {
class DebrisInstanceManager : public NiObject {
public:
    void RemoveDebrisInstance(NiAVObject* apObject);
};
class DebrisNode : public BSNiNode {
public:
    virtual ~DebrisNode();
    NiPointer<DebrisInstanceManager> m_instanceManager;
};
}

// src: PDB 1.10.155
NVFlex::DebrisNode::~DebrisNode()
{
    NiAVObject* pChild = 0;
    for (unsigned int i = 0; m_kChildren.TryGet(i, pChild); ++i) {
        if (pChild)
            m_instanceManager.m_pObject->RemoveDebrisInstance(pChild);
    }
}
}   // namespace f4m_140265cb0
