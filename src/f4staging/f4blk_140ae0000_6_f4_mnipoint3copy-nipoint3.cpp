// src/f4staging/f4blk_140ae0000_6_f4_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140ae60d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140ae60d0 {
// Fallout 4 1.10.163, 0x140ae60d0: Interface3D::Renderer::MainScreen_AddSpotLight (Interface3DRenderer.obj).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
    T *pObject;
    NiPointer() {}
    NiPointer(T *apObject) {
        if (apObject)
            apObject->IncRefCount();
        pObject = apObject;
    }
    ~NiPointer() {
        if (pObject && !_InterlockedDecrement(reinterpret_cast<long *>(&pObject->m_uiRefCount)))
            pObject->DeleteThis();
    }
    // takes a reference into an empty pointer
    void Set(T *apObject) {
        if (apObject) {
            apObject->IncRefCount();
            pObject = apObject;
        }
    }
};

class NiColor {
public:
    float r, g, b;
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
};

class NiAVObject : public NiRefObject {
public:
    using NiRefObject::DeleteThis;
    static void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 16, true); }
    char pad010[0x60 - 0x10];
    NiPoint3 m_kTranslate;
    char pad06c[0x120 - 0x6c];
};

class NiLight : public NiAVObject {
public:
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
};

class NiPointLight : public NiLight {
public:
    NiPointLight();
    char pointData[0x190 - 0x148];
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    unsigned int Add(const T &aValue);
};

namespace Interface3D {
class Renderer {
public:
    struct LightParams {
        int type;
        float spotFOV;
        NiPoint3 lookAtPos;
        NiPointer<NiAVObject> lookAtObject;
        NiPointer<NiLight> light;
        LightParams() : lookAtObject(0) {}
    };

    char pad000[0x59];
    bool NeedsLightSetup;
    char pad05a[0x1c8 - 0x5a];
    BSTArray<LightParams, BSTArrayHeapAllocator> MainLightsA;

    void MainScreen_AddSpotLight(NiPoint3 aTranslation, NiPoint3 aLookAtPosition, NiAVObject *apLookAtObject, float aFOV,
                                 NiColor aDiffuse, float aRadius, float afDimmerVal, bool abCastShadows);
};
}

// src: PC_PDB_2019 0x140ae60d0
void Interface3D::Renderer::MainScreen_AddSpotLight(NiPoint3 aTranslation, NiPoint3 aLookAtPosition,
                                                    NiAVObject *apLookAtObject, float aFOV, NiColor aDiffuse,
                                                    float aRadius, float afDimmerVal, bool abCastShadows) {
    NiLight *pLight = new NiPointLight;
    LightParams params;
    NiPoint3 kTranslate(aTranslation);
    pLight->m_kTranslate.x = kTranslate.x;
    pLight->m_kTranslate.y = kTranslate.y;
    params.type = abCastShadows ? 1 : 0; // Q14: placed between the .y and .z stores to give the game's store order
    pLight->m_kTranslate.z = kTranslate.z;
    pLight->m_kDiff = aDiffuse;
    pLight->m_kSpec = NiColor(aRadius, 0.0f, 0.0f);
    pLight->m_fDimmer = afDimmerVal;
    params.light.Set(pLight);
    params.spotFOV = aFOV;
    params.lookAtPos = aLookAtPosition;
    params.lookAtObject.Set(apLookAtObject);
    MainLightsA.Add(params);
    NeedsLightSetup = true;
}
}   // namespace f4m_140ae60d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
