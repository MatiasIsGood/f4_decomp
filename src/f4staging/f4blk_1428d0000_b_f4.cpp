// src/f4staging/f4blk_1428d0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <stdlib.h>

// @f4 0x1428db460
namespace f4m_1428db460 {
// src: PC_PDB_2019 0x1428db460

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const {
        return reinterpret_cast<const T*>(data)[index];
    }
    T& operator[](uint32_t index) {
        return reinterpret_cast<T*>(data)[index];
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = nullptr) {
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }
    NiPointer(const NiPointer& other) {
        T* object = other.m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject {
public:
    unsigned char pad_0010[0x100];
};

class NiCamera : public NiAVObject {
public:
    unsigned char pad_0110[0x30];
};

class NiAccumulator : public NiRefObject {
public:
};

class BSShaderAccumulator : public NiAccumulator {
public:
    void ClearDebugStats();
    unsigned char pad_0010[0x140];
    void* field_150;
};

class NiVisibleArray;

class BSCullingProcess {
public:
    void SetAccumulator(NiAccumulator* accumulator);

    void* vftable;
    unsigned char pad_0008[0x114];
    bool field_11c;
    bool field_11d;
    bool field_11e;
    bool field_11f;
    unsigned char pad_0120[0x30];
    void* field_150;
    unsigned int field_158;
    unsigned char pad_015c[0x2c];
    void* field_188;
    unsigned char pad_0190[0x18];
};

class BSParabolicCullingProcess : public BSCullingProcess {
public:
    BSParabolicCullingProcess(NiVisibleArray* visibleArray = nullptr);
    void SetCamera(NiCamera* camera, float radius, bool bUnknown);
    void SetBackAccumulator(NiAccumulator* accumulator);
    unsigned char pad_01a8[0x38];
};

class BSShaderUtil {
public:
    static void AccumulateScene(NiCamera* camera, NiAVObject* scene, BSCullingProcess& culler, bool bUnknown);
    static void AccumulateSceneArray(NiCamera* camera, const BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& objects, BSCullingProcess& culler, bool bUnknown);
};

class BSCullingGroup;

class BSLight : public NiRefObject {
public:
    unsigned char pad_0010[0xa8];
    struct LightData {
        unsigned char pad_0000[0x138];
        float fRadius;
    }* pLight;
    unsigned char pad_00c0[0x80];
    BSParabolicCullingProcess* pCullingProcess;
    unsigned char pad_0148[0x2b];
    bool field_173;
    unsigned char pad_0174[0x1c];
};

class BSShadowLight : public BSLight {
public:
    struct ShadowMapData {
        unsigned char pad_0000[0x40];
        NiPointer<NiCamera> spCamera;
        NiPointer<BSShaderAccumulator> spAccumulator;
        unsigned char pad_0050[0xa0];
    };

    unsigned int uiShadowMapCount;
    unsigned char pad_0194[0x4];
    BSTArray<ShadowMapData, BSTArrayHeapAllocator> aShadowMapData;
    unsigned char pad_01b0[0x8];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> aObjects;
    unsigned char pad_01d0[0x30];
};

class BSShadowParabolicLight : public BSShadowLight {
public:
    virtual void Accumulate(BSCullingGroup*);
};

struct SceneRootHolder {
    unsigned char pad_0000[0x128];
    struct Inner {
        unsigned char pad_0000[0x18];
        NiAVObject* pScene;
    }* pInner;
};

extern SceneRootHolder* DAT_146721b70;
extern BSParabolicCullingProcess DAT_1467334b0;
extern unsigned int DAT_146733690;
extern void __cdecl DAT_142c0bc10();

void BSShadowParabolicLight::Accumulate(BSCullingGroup*) {
    aShadowMapData[0].spAccumulator->ClearDebugStats();
    if (uiShadowMapCount > 1) {
        aShadowMapData[1].spAccumulator->ClearDebugStats();
    }

    bool bHasObjects = aObjects.size != 0;
    NiPointer<BSShaderAccumulator> spAccumulator = aShadowMapData[0].spAccumulator;
    NiPointer<NiCamera> spCamera = aShadowMapData[0].spCamera;
    NiPointer<BSShaderAccumulator> spBackAccumulator = (uiShadowMapCount == 2) ? aShadowMapData[1].spAccumulator : NiPointer<BSShaderAccumulator>(nullptr);

    pCullingProcess->SetAccumulator(spAccumulator);
    if (spBackAccumulator) {
        pCullingProcess->SetBackAccumulator(spBackAccumulator);
    }

    if ((DAT_146733690 & 1) == 0) {
        DAT_146733690 |= 1;
        new (&DAT_1467334b0) BSParabolicCullingProcess(nullptr);
        atexit(DAT_142c0bc10);
    }

    if (spAccumulator) {
        DAT_1467334b0.SetCamera(spCamera, pLight->fRadius, false);
        DAT_1467334b0.SetBackAccumulator(spBackAccumulator);
        DAT_1467334b0.SetAccumulator(spAccumulator);
        DAT_1467334b0.field_11e = true;
        DAT_1467334b0.field_158 = (field_173 != false) ? 4 : 3;
        DAT_1467334b0.field_188 = nullptr;
        DAT_1467334b0.field_11c = false;
        void* pCompoundFrustum = pCullingProcess ? pCullingProcess->field_150 : nullptr;
        DAT_1467334b0.field_150 = pCompoundFrustum;
        DAT_1467334b0.field_11f = false;
    }

    if (bHasObjects) {
        BSShaderUtil::AccumulateSceneArray(spCamera, aObjects, DAT_1467334b0, false);
    } else if (DAT_146721b70->pInner->pScene) {
        BSShaderUtil::AccumulateScene(spCamera, DAT_146721b70->pInner->pScene, DAT_1467334b0, false);
    }

    if (spAccumulator) {
        DAT_1467334b0.field_150 = nullptr;
    }
}
}   // namespace f4m_1428db460
