// src/f4staging/f4blk_141cd0000_e_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x141cdea80
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141cdea80 {
#define NIPOINT3_SPECIAL_MEMBERS

class NiColorA {
public:
    NiColorA() : r(0), g(0), b(0), a(0) {}

    float r, g, b, a;
};

class BSGeometry;
class NiProperty;
struct NiPropertyMethods {
    void* destructor;
    void (*DeleteThis)(NiProperty*);
    void* inherited[40];
    bool (*SetupGeometry)(NiProperty*, BSGeometry*);
};
class NiProperty {
public:
    const NiPropertyMethods* methods;
    long m_uiRefCount;
};
class BSEffectShaderProperty : public NiProperty {};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject) {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld) {
                unsigned int uiCount = _InterlockedDecrement(&pOld->m_uiRefCount);
                if (uiCount == 0)
                    pOld->methods->DeleteThis(pOld);
            }
        }
        return *this;
    }

    T* m_pObject;
};

class NiAVObject {
public:
    char avObject[0x120];
};
class BSGeometry : public NiAVObject {
public:
    float kModelBound[4];
    NiPointer<NiProperty> spProperties[2];
};
class BSTriShape : public BSGeometry {};

class BSShaderResourceManager;
struct BSShaderResourceManagerMethods {
    void* destructor;
    BSTriShape* (*CreateTriShape)(BSShaderResourceManager*, unsigned int, const unsigned short*, unsigned int,
                                  const NiPoint3*, void*, void*, void*, void*, void*, const NiColorA*,
                                  void*, void*, void*, void*, void*, bool);
    void* inherited[40];
    BSEffectShaderProperty* (*CreateEffectShaderProperty)(BSShaderResourceManager*, bool, bool);
};
class BSShaderResourceManager {
public:
    const BSShaderResourceManagerMethods* methods;
};

// the box's 12 triangles
extern const unsigned short DAT_142e32730[36];
// the resource manager singleton
extern BSShaderResourceManager* DAT_145c08f08;
// The eight unit corners and their initialisation guard: a function-local static in the game. The shared map has
// no name for the array, so both are written as data placeholders with the guard spelled out.
extern __declspec(align(16)) NiPoint3 DAT_14609a0c0[8];
extern unsigned int DAT_14609a120;

class BSTestObjects {
public:
    static NiAVObject* CreateBox(const NiPoint3& arExtents, const NiColorA* apColor);
};

// src: PC_PDB_2019 0x141cdea80
NiAVObject* BSTestObjects::CreateBox(const NiPoint3& arExtents, const NiColorA* apColor) {
    if (!(DAT_14609a120 & 1)) {
        DAT_14609a120 |= 1;
        new (&DAT_14609a0c0[0]) NiPoint3(0.5f, 0.5f, 0.5f);
        new (&DAT_14609a0c0[1]) NiPoint3(0.5f, 0.5f, -0.5f);
        new (&DAT_14609a0c0[2]) NiPoint3(0.5f, -0.5f, 0.5f);
        new (&DAT_14609a0c0[3]) NiPoint3(0.5f, -0.5f, -0.5f);
        new (&DAT_14609a0c0[4]) NiPoint3(-0.5f, 0.5f, 0.5f);
        new (&DAT_14609a0c0[5]) NiPoint3(-0.5f, 0.5f, -0.5f);
        new (&DAT_14609a0c0[6]) NiPoint3(-0.5f, -0.5f, 0.5f);
        new (&DAT_14609a0c0[7]) NiPoint3(-0.5f, -0.5f, -0.5f);
    }

    NiPoint3 pvertex[8];
    for (int i = 0; i < 8; ++i) {
        pvertex[i].x = DAT_14609a0c0[i].x * arExtents.x;
        pvertex[i].y = DAT_14609a0c0[i].y * arExtents.y;
        pvertex[i].z = DAT_14609a0c0[i].z * arExtents.z;
    }

    NiColorA pcolorA[8];
    if (apColor) {
        for (unsigned int i = 0; i < 8; ++i)
            pcolorA[i] = *apColor;
    }

    unsigned short ptrilist[36];
    for (int i = 0; i < 36; ++i)
        ptrilist[i] = DAT_142e32730[i];
    BSTriShape* pShape = DAT_145c08f08->methods->CreateTriShape(DAT_145c08f08, 12, ptrilist, 8, pvertex,
        0, 0, 0, 0, 0, apColor ? pcolorA : 0, 0, 0, 0, 0, 0, false);
    BSEffectShaderProperty* pProperty = DAT_145c08f08->methods->CreateEffectShaderProperty(DAT_145c08f08, false, false);
    if (pProperty)
        pProperty->methods->SetupGeometry(pProperty, pShape);
    pShape->spProperties[1] = pProperty;
    return pShape;
}
}   // namespace f4m_141cdea80
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
