// src/f4staging/f4blk_142030000_0_f5_mhkmasktocmpfdat142e8a4c0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142e8a4c0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142030030
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_142030030 {
#define HK_MASKTOCMP_F DAT_142e8a4c0

class hclPlaneShape;

struct hclCollidable
{
    char m_pad[0x90];
};

struct hclSimClothData
{
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_friction;
        float m_radius;
    };

    char m_pad00[0x38];
    hkArray<ParticleData> m_particleDatas;
    char m_pad48[0xF8 - 0x48];
    hkArray<hkUint32> m_collidableMasks;
    hkArray<hkBool> m_particlePinchDetectionEnabled;
    char m_pad118[0x128 - 0x118];
    hkUint16 m_maxPinchDetectionPriority;
};

class hclSimClothInstance
{
public:
    char m_pad00[0x10];
    const hclSimClothData* m_simClothData;
    char m_pad18[0x188 - 0x18];
    void* m_pinchData188;
    char m_pad190[0x198 - 0x190];
    void* m_pinchData198;
    void* m_pinchData1A0;
    void* m_pinchData1A8;
    char m_pad1B0[0x1C0 - 0x1B0];
    const hclCollidable* m_collidablePerInstanceDatas;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    inline hkLocalArray(int capacity)
        : hkArray<T>(hkFinishLoadedObjectFlag())
        , m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_size = 0;
        this->m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = this->m_data;
    }

    inline ~hkLocalArray()
    {
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    inline void setSizeUnchecked(int size)
    {
        this->m_size = size;
    }

    inline T* getLocalMemory() const { return m_localMemory; }
    inline int getInitialCapacity() const { return m_initialCapacity; }

protected:
    T* m_localMemory;
    int m_initialCapacity;
};

class hclPinchedContactHandlerCPU
{
public:
    void* m_p198;
    void* m_p1A0;
    void* m_p1A8;
    void* m_p188;
    hkUint16 m_maxPriority;

    inline hclPinchedContactHandlerCPU(hclSimClothInstance* simClothInstance, const hclSimClothData* simClothData)
        : m_p198(simClothInstance->m_pinchData198)
        , m_p1A0(simClothInstance->m_pinchData1A0)
        , m_p1A8(simClothInstance->m_pinchData1A8)
        , m_p188(simClothInstance->m_pinchData188)
        , m_maxPriority(simClothData->m_maxPinchDetectionPriority)
    {
    }
};

class hclRegularContactHandler
{
};

static size_t _g_ro_sink;

// @f4-second-body
extern "C" void FUN_142029fc0(
    const hclCollidable* collidable,
    const hkLocalArray<hkUint16>& particleIndices,
    const hkLocalArray<float>& particleFrictions,
    const hkLocalArray<float>& particleRadiuses,
    hclSimClothInstance* simClothInstance,
    float timestep,
    hclPinchedContactHandlerCPU& contactHandler)
{
    _g_ro_sink = (size_t)collidable
        + (size_t)particleIndices.begin() + particleIndices.getSize() + (size_t)particleIndices.getLocalMemory() + particleIndices.getInitialCapacity()
        + (size_t)particleFrictions.begin() + particleFrictions.getSize() + (size_t)particleFrictions.getLocalMemory() + particleFrictions.getInitialCapacity()
        + (size_t)particleRadiuses.begin() + particleRadiuses.getSize() + (size_t)particleRadiuses.getLocalMemory() + particleRadiuses.getInitialCapacity()
        + (size_t)simClothInstance + (size_t)timestep
        + (size_t)contactHandler.m_p198 + (size_t)contactHandler.m_p1A0
        + (size_t)contactHandler.m_p1A8 + (size_t)contactHandler.m_p188 + contactHandler.m_maxPriority;
}

// @f4-second-body
extern "C" void FUN_14202a860(
    const hclCollidable* collidable,
    const hkLocalArray<hkUint16>& particleIndices,
    const hkLocalArray<float>& particleFrictions,
    const hkLocalArray<float>& particleRadiuses,
    hclSimClothInstance* simClothInstance,
    float timestep,
    hclRegularContactHandler& contactHandler)
{
    _g_ro_sink = (size_t)collidable
        + (size_t)particleIndices.begin() + particleIndices.getSize() + (size_t)particleIndices.getLocalMemory() + particleIndices.getInitialCapacity()
        + (size_t)particleFrictions.begin() + particleFrictions.getSize() + (size_t)particleFrictions.getLocalMemory() + particleFrictions.getInitialCapacity()
        + (size_t)particleRadiuses.begin() + particleRadiuses.getSize() + (size_t)particleRadiuses.getLocalMemory() + particleRadiuses.getInitialCapacity()
        + (size_t)simClothInstance + (size_t)timestep + (size_t)&contactHandler;
}

// src: PC_PDB_2019 0x142030030
template <typename Shape>
void _collectParticles(
    int collidableIndex,
    bool dynamic,
    hclSimClothInstance* simClothInstance,
    float timestep,
    bool collidablePinchDetectionEnabled,
    bool doPinchDetection)
{
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    const hkArray<hclSimClothData::ParticleData>& particleDatasArr = simClothData->m_particleDatas;
    const int numParticles = particleDatasArr.getSize();
    const hclCollidable* collidable = &simClothInstance->m_collidablePerInstanceDatas[collidableIndex];

    hkUint32 collidableMask = 0;
    if (!dynamic)
    {
        int clamped = (collidableIndex < 30) ? collidableIndex : 30;
        collidableMask = 1u << clamped;
    }

    hkLocalArray<hkUint16> collectedNonPinchEnabledParticles(numParticles);
    int numNonPinch = 0;

    if (collidablePinchDetectionEnabled && doPinchDetection)
    {
        hkLocalArray<hkUint16> collectedPinchEnabledParticles(numParticles);
        
        int numPinched = 0;
        if (!dynamic)
        {
            const hkBool* pinchFlags = simClothData->m_particlePinchDetectionEnabled.begin();
            const hkUint32* masks = simClothData->m_collidableMasks.begin();
            for (hkUint16 i = 0; i < numParticles; ++i)
            {
                if (*masks & collidableMask)
                {
                    if (*pinchFlags)
                    {
                        collectedPinchEnabledParticles[numPinched++] = i;
                    }
                    else
                    {
                        collectedNonPinchEnabledParticles[numNonPinch++] = i;
                    }
                }
                ++masks;
                ++pinchFlags;
            }
        }
        else
        {
            const hkBool* pinchFlags = simClothData->m_particlePinchDetectionEnabled.begin();
            const hclSimClothData::ParticleData* pdata = particleDatasArr.begin();
            for (hkUint16 i = 0; i < numParticles; ++i)
            {
                if (pdata->m_invMass != 0.0f)
                {
                    if (*pinchFlags)
                    {
                        collectedPinchEnabledParticles[numPinched++] = i;
                    }
                    else
                    {
                        collectedNonPinchEnabledParticles[numNonPinch++] = i;
                    }
                }
                ++pinchFlags;
                ++pdata;
            }
        }

        collectedPinchEnabledParticles.setSizeUnchecked(numPinched);
        collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);

        if ((hkUint32)numPinched > 0)
        {
            hclPinchedContactHandlerCPU pinchedContactHandler(simClothInstance, simClothData);
            hkLocalArray<float> particleFrictions(numPinched);
            hkLocalArray<float> particleRadiuses(numPinched);
            particleFrictions.setSizeUnchecked(numPinched);
            particleRadiuses.setSizeUnchecked(numPinched);

            hkUint16 i = 0;
            if (numPinched > 0)
            {
                const hclSimClothData::ParticleData* particleDatas = particleDatasArr.begin();
                for (; i < numPinched; ++i)
                {
                    const hkUint16 pIdx = collectedPinchEnabledParticles[i];
                    particleFrictions[i] = particleDatas[pIdx].m_friction;
                    particleRadiuses[i] = particleDatas[pIdx].m_radius;
                }
            }

            FUN_142029fc0(
                collidable,
                collectedPinchEnabledParticles,
                particleFrictions,
                particleRadiuses,
                simClothInstance,
                timestep,
                pinchedContactHandler);
        }
    }
    else
    {
        if (!dynamic)
        {
            const hkUint32* masks = simClothData->m_collidableMasks.begin();
            for (hkUint16 i = 0; i < numParticles; ++i)
            {
                if (*masks & collidableMask)
                {
                    collectedNonPinchEnabledParticles[numNonPinch++] = i;
                }
                ++masks;
            }
        }
        else
        {
            const hclSimClothData::ParticleData* pdata = particleDatasArr.begin();
            for (hkUint16 i = 0; i < numParticles; ++i)
            {
                if (pdata->m_invMass != 0.0f)
                {
                    collectedNonPinchEnabledParticles[numNonPinch++] = i;
                }
                ++pdata;
            }
        }
        collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);
    }

    if ((hkUint32)numNonPinch > 0)
    {
        hclRegularContactHandler regularContactHandler;
        hkLocalArray<float> particleFrictions(numNonPinch);
        hkLocalArray<float> particleRadiuses(numNonPinch);
        particleFrictions.setSizeUnchecked(numNonPinch);
        particleRadiuses.setSizeUnchecked(numNonPinch);

        if (numNonPinch > 0)
        {
            const hclSimClothData::ParticleData* particleDatas = particleDatasArr.begin();
            for (hkUint16 i = 0; i < numNonPinch; ++i)
            {
                const hkUint16 pIdx = collectedNonPinchEnabledParticles[i];
                particleFrictions[i] = particleDatas[pIdx].m_friction;
                particleRadiuses[i] = particleDatas[pIdx].m_radius;
            }
        }

        FUN_14202a860(
            collidable,
            collectedNonPinchEnabledParticles,
            particleFrictions,
            particleRadiuses,
            simClothInstance,
            timestep,
            regularContactHandler);
    }
}

template void _collectParticles<hclPlaneShape>(
    int collidableIndex,
    bool dynamic,
    hclSimClothInstance* simClothInstance,
    float timestep,
    bool collidablePinchDetectionEnabled,
    bool doPinchDetection);
}   // namespace f4m_142030030
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x142030850
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_142030850 {
#define HK_MASKTOCMP_F DAT_142e8a4c0

class hclPointContactPlanesShape;

struct hclCollidable
{
    char m_pad[0x90];
};

struct hclSimClothData
{
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_friction;
        float m_radius;
    };

    char m_pad00[0x38];
    hkArray<ParticleData> m_particleDatas;
    char m_pad48[0xF8 - 0x48];
    hkArray<hkUint32> m_collidableMasks;
    hkArray<hkBool> m_particlePinchDetectionEnabled;
    char m_pad118[0x128 - 0x118];
    hkUint16 m_maxPinchDetectionPriority;
};

class hclSimClothInstance
{
public:
    char m_pad00[0x10];
    const hclSimClothData* m_simClothData;
    char m_pad18[0x188 - 0x18];
    void* m_pinchData188;
    char m_pad190[0x198 - 0x190];
    void* m_pinchData198;
    void* m_pinchData1A0;
    void* m_pinchData1A8;
    char m_pad1B0[0x1C0 - 0x1B0];
    const hclCollidable* m_collidablePerInstanceDatas;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    inline hkLocalArray(int capacity)
        : hkArray<T>(hkFinishLoadedObjectFlag())
        , m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_size = 0;
        this->m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = this->m_data;
    }

    inline ~hkLocalArray()
    {
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    inline void setSizeUnchecked(int size)
    {
        this->m_size = size;
    }

    inline T* getLocalMemory() const { return m_localMemory; }
    inline int getInitialCapacity() const { return m_initialCapacity; }

protected:
    T* m_localMemory;
    int m_initialCapacity;
};

class hclPinchedContactHandlerCPU
{
public:
    void* m_p198;
    void* m_p1A0;
    void* m_p1A8;
    void* m_p188;
    hkUint16 m_maxPriority;

    inline hclPinchedContactHandlerCPU(hclSimClothInstance* simClothInstance, const hclSimClothData* simClothData)
        : m_p198(simClothInstance->m_pinchData198)
        , m_p1A0(simClothInstance->m_pinchData1A0)
        , m_p1A8(simClothInstance->m_pinchData1A8)
        , m_p188(simClothInstance->m_pinchData188)
        , m_maxPriority(simClothData->m_maxPinchDetectionPriority)
    {
    }
};

class hclRegularContactHandler
{
};

static size_t _g_ro_sink;

// @f4-second-body
extern "C" void FUN_14202c090(
    const hclCollidable* collidable,
    const hkLocalArray<hkUint16>& particleIndices,
    const hkLocalArray<float>& particleFrictions,
    const hkLocalArray<float>& particleRadiuses,
    hclSimClothInstance* simClothInstance,
    float timestep,
    hclPinchedContactHandlerCPU& contactHandler)
{
    _g_ro_sink = (size_t)collidable
        + (size_t)particleIndices.begin() + particleIndices.getSize() + (size_t)particleIndices.getLocalMemory() + particleIndices.getInitialCapacity()
        + (size_t)particleFrictions.begin() + particleFrictions.getSize() + (size_t)particleFrictions.getLocalMemory() + particleFrictions.getInitialCapacity()
        + (size_t)particleRadiuses.begin() + particleRadiuses.getSize() + (size_t)particleRadiuses.getLocalMemory() + particleRadiuses.getInitialCapacity()
        + (size_t)simClothInstance + (size_t)timestep
        + (size_t)contactHandler.m_p198 + (size_t)contactHandler.m_p1A0
        + (size_t)contactHandler.m_p1A8 + (size_t)contactHandler.m_p188 + contactHandler.m_maxPriority;
}

// @f4-second-body
extern "C" void FUN_14202c860(
    const hclCollidable* collidable,
    const hkLocalArray<hkUint16>& particleIndices,
    const hkLocalArray<float>& particleFrictions,
    const hkLocalArray<float>& particleRadiuses,
    hclSimClothInstance* simClothInstance,
    float timestep,
    hclRegularContactHandler& contactHandler)
{
    _g_ro_sink = (size_t)collidable
        + (size_t)particleIndices.begin() + particleIndices.getSize() + (size_t)particleIndices.getLocalMemory() + particleIndices.getInitialCapacity()
        + (size_t)particleFrictions.begin() + particleFrictions.getSize() + (size_t)particleFrictions.getLocalMemory() + particleFrictions.getInitialCapacity()
        + (size_t)particleRadiuses.begin() + particleRadiuses.getSize() + (size_t)particleRadiuses.getLocalMemory() + particleRadiuses.getInitialCapacity()
        + (size_t)simClothInstance + (size_t)timestep + (size_t)&contactHandler;
}

// src: PC_PDB_2019 0x142030850
template <typename Shape>
void _collectParticles(
    int collidableIndex,
    bool dynamic,
    hclSimClothInstance* simClothInstance,
    float timestep,
    bool collidablePinchDetectionEnabled,
    bool doPinchDetection)
{
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    const hkArray<hclSimClothData::ParticleData>& particleDatasArr = simClothData->m_particleDatas;
    const int numParticles = particleDatasArr.getSize();
    const hclCollidable* collidable = &simClothInstance->m_collidablePerInstanceDatas[collidableIndex];

    hkUint32 collidableMask = 0;
    if (!dynamic)
    {
        collidableMask = 0x80000000u;
    }

    hkLocalArray<hkUint16> collectedNonPinchEnabledParticles(numParticles);
    int numNonPinch = 0;

    if (collidablePinchDetectionEnabled && doPinchDetection)
    {
        hkLocalArray<hkUint16> collectedPinchEnabledParticles(numParticles);
        
        int numPinched = 0;
        if (!dynamic)
        {
            const hkBool* pinchFlags = simClothData->m_particlePinchDetectionEnabled.begin();
            const hkUint32* masks = simClothData->m_collidableMasks.begin();
            for (hkUint16 i = 0; i < numParticles; ++i)
            {
                if (*masks & collidableMask)
                {
                    if (*pinchFlags)
                    {
                        collectedPinchEnabledParticles[numPinched++] = i;
                    }
                    else
                    {
                        collectedNonPinchEnabledParticles[numNonPinch++] = i;
                    }
                }
                ++masks;
                ++pinchFlags;
            }
        }
        else
        {
            const hkBool* pinchFlags = simClothData->m_particlePinchDetectionEnabled.begin();
            const hclSimClothData::ParticleData* pdata = particleDatasArr.begin();
            for (hkUint16 i = 0; i < numParticles; ++i)
            {
                if (pdata->m_invMass != 0.0f)
                {
                    if (*pinchFlags)
                    {
                        collectedPinchEnabledParticles[numPinched++] = i;
                    }
                    else
                    {
                        collectedNonPinchEnabledParticles[numNonPinch++] = i;
                    }
                }
                ++pinchFlags;
                ++pdata;
            }
        }

        collectedPinchEnabledParticles.setSizeUnchecked(numPinched);
        collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);

        if ((hkUint32)numPinched > 0)
        {
            hclPinchedContactHandlerCPU pinchedContactHandler(simClothInstance, simClothData);
            hkLocalArray<float> particleFrictions(numPinched);
            hkLocalArray<float> particleRadiuses(numPinched);
            particleFrictions.setSizeUnchecked(numPinched);
            particleRadiuses.setSizeUnchecked(numPinched);

            hkUint16 i = 0;
            if (numPinched > 0)
            {
                const hclSimClothData::ParticleData* particleDatas = particleDatasArr.begin();
                for (; i < numPinched; ++i)
                {
                    const hkUint16 pIdx = collectedPinchEnabledParticles[i];
                    particleFrictions[i] = particleDatas[pIdx].m_friction;
                    particleRadiuses[i] = particleDatas[pIdx].m_radius;
                }
            }

            FUN_14202c090(
                collidable,
                collectedPinchEnabledParticles,
                particleFrictions,
                particleRadiuses,
                simClothInstance,
                timestep,
                pinchedContactHandler);
        }
    }
    else
    {
        if (!dynamic)
        {
            const hkUint32* masks = simClothData->m_collidableMasks.begin();
            for (hkUint16 i = 0; i < numParticles; ++i)
            {
                if (*masks & collidableMask)
                {
                    collectedNonPinchEnabledParticles[numNonPinch++] = i;
                }
                ++masks;
            }
        }
        else
        {
            const hclSimClothData::ParticleData* pdata = particleDatasArr.begin();
            for (hkUint16 i = 0; i < numParticles; ++i)
            {
                if (pdata->m_invMass != 0.0f)
                {
                    collectedNonPinchEnabledParticles[numNonPinch++] = i;
                }
                ++pdata;
            }
        }
        collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);
    }

    if ((hkUint32)numNonPinch > 0)
    {
        hclRegularContactHandler regularContactHandler;
        hkLocalArray<float> particleFrictions(numNonPinch);
        hkLocalArray<float> particleRadiuses(numNonPinch);
        particleFrictions.setSizeUnchecked(numNonPinch);
        particleRadiuses.setSizeUnchecked(numNonPinch);

        if (numNonPinch > 0)
        {
            const hclSimClothData::ParticleData* particleDatas = particleDatasArr.begin();
            for (hkUint16 i = 0; i < numNonPinch; ++i)
            {
                const hkUint16 pIdx = collectedNonPinchEnabledParticles[i];
                particleFrictions[i] = particleDatas[pIdx].m_friction;
                particleRadiuses[i] = particleDatas[pIdx].m_radius;
            }
        }

        FUN_14202c860(
            collidable,
            collectedNonPinchEnabledParticles,
            particleFrictions,
            particleRadiuses,
            simClothInstance,
            timestep,
            regularContactHandler);
    }
}

template void _collectParticles<hclPointContactPlanesShape>(
    int collidableIndex,
    bool dynamic,
    hclSimClothInstance* simClothInstance,
    float timestep,
    bool collidablePinchDetectionEnabled,
    bool doPinchDetection);
}   // namespace f4m_142030850
#pragma pop_macro("HK_MASKTOCMP_F")
