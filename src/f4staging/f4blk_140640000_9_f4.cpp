// src/f4staging/f4blk_140640000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140649190
namespace f4m_140649190 {
class BSGeometry : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            if (arOther.m_pObject)
                arOther.m_pObject->IncRefCount();
            m_pObject = arOther.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

struct TextureEntry;

extern "C" bool FUN_141b6e100(TextureEntry* apEntry);
extern "C" void FUN_1400f06c0(void* apQueue, TextureEntry* apEntry);

struct TextureEntryQueue
{
    uint64_t m_kHead;
    uint64_t m_kTail;
    uint64_t m_kLock;

    void Push(TextureEntry* apEntry)
    {
        FUN_1400f06c0(this, apEntry);
    }
};

struct TextureEntryDB
{
    TextureEntry* m_apEntryTable[0x44e0];
    TextureEntryQueue m_kQueues[64];
    uint32_t m_uiCurrentQueue;

    void Release(TextureEntry* apEntry)
    {
        if (FUN_141b6e100(apEntry))
        {
            uint32_t uiIdx = m_uiCurrentQueue + 0x3fu;
            const uint32_t* pIdx = &uiIdx;
            m_kQueues[*pIdx & 0x3fu].Push(apEntry);
        }
    }
};

extern "C" TextureEntryDB* DAT_1458d0800;

struct TextureHandle
{
    TextureEntry* m_pEntry;

    ~TextureHandle()
    {
        if (m_pEntry)
            DAT_1458d0800->Release(m_pEntry);
    }
};

class BSFixedString
{
public:
    ~BSFixedString();

    const char* m_pData;
};

class Precipitation
{
private:
    virtual ~Precipitation();

public:
    struct OcclusionMapData
    {
        ~OcclusionMapData();

        uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
        uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
        uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    };

    uint64_t m_kAlignPad;
    OcclusionMapData kOcclusionData;
    BSFixedString WaterEnvMapName;
    TextureHandle hWaterEnvMapTexture;
    NiPointer<BSGeometry> spCurrentPrecip;
    NiPointer<BSGeometry> spLastPrecip;
    float fLastCubeSize;
    float fCurrentParticleDensity;
    float fLastParticleDensity;
    float PrevWetness;
};

// src: PC_PDB_2019 0x140649190
Precipitation::~Precipitation()
{
    spCurrentPrecip = 0;
    spLastPrecip = 0;
}
}   // namespace f4m_140649190
