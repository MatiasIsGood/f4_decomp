// src/f4staging/f4blk_142840000_d_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x14284d1a0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14284d1a0 {
#define NIPOINT3_SPECIAL_MEMBERS

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    void* operator new[](size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    T* pObject;
};

enum BATCHRENDERER_CREATION_MODE
{
    MODE_99 = 0x63,
    MODE_100 = 0x64
};

class BSShaderAccumulator : public NiRefObject
{
public:
    BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeMode);
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    unsigned char pad_0010[0xb0 - 0x10];
    bool bByteB0;
    unsigned char pad_00b1[0x560 - 0xb1];
    unsigned int uiDword560;
    unsigned char pad_0564[0x590 - 0x564];
};

class NiVisibleArray;
class BSPortalGraphEntry
{
public:
    BSPortalGraphEntry();
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    unsigned char pad_0000[0x148];
};

class BSGeometryListCullingProcess
{
public:
    BSGeometryListCullingProcess(NiVisibleArray* apVisibleSet);
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    unsigned char pad_0000[0x11c];
    bool bByte11C;
    bool bByte11D;
    unsigned char pad_011e[0x150 - 0x11e];
    BSPortalGraphEntry* pPortalGraphEntry;
    unsigned char pad_0158[0x228 - 0x158];
};

class NiCamera : public NiRefObject
{
public:
    NiCamera();
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }

    unsigned char pad_0010[0x1a0 - 0x10];
};

class BSShadowFrustumLight : public NiRefObject
{
public:
    BSShadowFrustumLight(float afLeft, float afRight, float afNear, float afTop, float afFar);
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }

    unsigned char pad_0010[0x210 - 0x10];
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class AutoMemContextScope
{
public:
    AutoMemContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~AutoMemContextScope() { DAT_146a8c9c0 = uiSaved; }
    uint32_t uiSaved;
};

extern NiPointer<BSShaderAccumulator> DAT_146723350;
extern NiPointer<BSShaderAccumulator> DAT_146723358;
extern NiPointer<BSShaderAccumulator> DAT_146723378;
extern BSGeometryListCullingProcess* DAT_1467232d0;
extern BSGeometryListCullingProcess* DAT_1467232d8;
extern NiPointer<NiCamera> DAT_1467232f8;
extern unsigned int DAT_1438c93e0;
extern unsigned int DAT_1438c93f8;
extern unsigned int DAT_1467231c8;
extern unsigned int DAT_1467231cc;
extern NiPointer<BSShadowFrustumLight>* DAT_1467231c0;
extern float DAT_1467232c8;
extern NiPoint3 DAT_1467239e0;
extern NiPoint3 DAT_1467239ec;
extern NiPoint3 DAT_1467239f8;
extern float DAT_146723a04;
extern float DAT_146723a08;
extern float DAT_146723a04;
extern float DAT_146723a08;

namespace DrawWorld
{
    void Init();
}

// src: PC_PDB_2019 0x14284d1a0
void DrawWorld::Init()
{
    AutoMemContextScope memScope(0x18);

    DAT_146723350 = new BSShaderAccumulator(MODE_99);
    DAT_146723350->uiDword560 = 0x18;
    DAT_146723358 = new BSShaderAccumulator(MODE_99);
    DAT_146723358->uiDword560 = 0x18;
    DAT_146723358->bByteB0 = true;
    DAT_146723378 = new BSShaderAccumulator(MODE_100);
    DAT_146723378->uiDword560 = 0x14;

    DAT_1467232d0 = new BSGeometryListCullingProcess(0);
    DAT_1467232d8 = new BSGeometryListCullingProcess(0);
    BSPortalGraphEntry* pEntry = new BSPortalGraphEntry;
    DAT_1467232d0->pPortalGraphEntry = pEntry;
    DAT_1467232d8->pPortalGraphEntry = pEntry;
    DAT_1467232d0->bByte11C = true;
    DAT_1467232d8->bByte11C = true;
    DAT_1467232d0->bByte11D = true;
    DAT_1467232d8->bByte11D = true;

    DAT_1467232f8 = new NiCamera;

    DAT_1467231c8 = DAT_1438c93e0;
    DAT_1467231cc = DAT_1438c93f8;
    unsigned int uiCount = DAT_1467231c8 > DAT_1467231cc ? DAT_1467231c8 : DAT_1467231cc;
    DAT_1467231c0 = new NiPointer<BSShadowFrustumLight>[uiCount];
    for (unsigned int i = 0; i < uiCount; ++i)
        DAT_1467231c0[i] = new BSShadowFrustumLight(10.0f, 10.0f, 1.0f, 10.0f, 20.0f);

    DAT_1467232c8 = 1.0f;
    DAT_1467239e0 = NiPoint3(0.6f, 1.52f, 3.31f);
    DAT_1467239ec = NiPoint3(2.0f, 2.0f, 2.0f);
    DAT_1467239f8 = NiPoint3(1.0f, 1.0f, 1.0f);
    DAT_146723a04 = 0.75f;
    DAT_146723a08 = 0.0f;
}
}   // namespace f4m_14284d1a0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
