// src/f4staging/f4blk_142030000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1420330e0
namespace f4m_1420330e0 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexPlanesShape;
class hclPinchedContactHandlerCPU;
extern void FUN_14202cf40(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420330e0
template <>
void iterateParticles<hclConvexPlanesShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    FUN_14202cf40(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_1420330e0

// @f4 0x142033340
namespace f4m_142033340 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclConvexPlanesShape;
class hclRegularContactHandler;
extern void FUN_14202d720(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033340
template <>
void iterateParticles<hclConvexPlanesShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    FUN_14202d720(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142033340

// @f4 0x1420335a0
namespace f4m_1420335a0 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPlaneShape;
class hclPinchedContactHandlerCPU;
extern void FUN_142029fc0(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x1420335a0
template <>
void iterateParticles<hclPlaneShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    FUN_142029fc0(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_1420335a0

// @f4 0x142033800
namespace f4m_142033800 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPlaneShape;
class hclRegularContactHandler;
extern void FUN_14202a860(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033800
template <>
void iterateParticles<hclPlaneShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    FUN_14202a860(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142033800

// @f4 0x142033a60
namespace f4m_142033a60 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPointContactPlanesShape;
class hclPinchedContactHandlerCPU;
extern void FUN_14202c090(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033a60
template <>
void iterateParticles<hclPointContactPlanesShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    FUN_14202c090(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142033a60

// @f4 0x142033cc0
namespace f4m_142033cc0 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclPointContactPlanesShape;
class hclRegularContactHandler;
extern void FUN_14202c860(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclRegularContactHandler&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033cc0
template <>
void iterateParticles<hclPointContactPlanesShape,hclRegularContactHandler>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclRegularContactHandler& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    FUN_14202c860(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142033cc0

// @f4 0x142033f20
namespace f4m_142033f20 {
template <class T>
struct hkLocalArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;

    explicit hkLocalArray(int count) : m_initialCapacity(count) {
        m_data = count ? hkAllocateStack<T>(count) : 0;
        m_capacityAndFlags = count | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = m_data;
    }

    const T& operator[](int index) const { return m_data[index]; }
};

class hclSimClothData {
public:
    struct ParticleData { float m_mass, m_invMass, m_radius, m_friction; };
};

class hclSimClothInstance;
class hclCollidable;
class hclSphereShape;
class hclPinchedContactHandlerCPU;
extern void FUN_14202b030(const hclCollidable*, const hkLocalArray<unsigned short>&,
    const hkLocalArray<float>&, const hkLocalArray<float>&, hclSimClothInstance*, float, hclPinchedContactHandlerCPU&);

template <class Shape, class Handler>
void iterateParticles(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, Handler& contactHandler);

// src: PC_PDB_2019 0x142033f20
template <>
void iterateParticles<hclSphereShape,hclPinchedContactHandlerCPU>(int numCollectedParticles,
    const hkLocalArray<unsigned short>& collectedParticles, const hclCollidable *pCollidable,
    hclSimClothInstance *simClothInstance, float timestep,
    const hkArray<hclSimClothData::ParticleData>& particleDatas, hclPinchedContactHandlerCPU& contactHandler) {
    hkLocalArray<float> radii(numCollectedParticles);
    float* const radiusData = radii.m_localMemory;
    const int capacityAndFlags = radii.m_capacityAndFlags;

    hkLocalArray<float> frictions(numCollectedParticles);
    float* const frictionData = frictions.m_localMemory;
    radii.m_size = numCollectedParticles;
    frictions.m_size = numCollectedParticles;

    for (unsigned short i = 0; i < numCollectedParticles; ++i) {
        const hclSimClothData::ParticleData& data = particleDatas[collectedParticles[i]];
        radiusData[i] = data.m_radius;
        frictionData[i] = data.m_friction;
    }

    FUN_14202b030(pCollidable, collectedParticles, radii, frictions, simClothInstance, timestep, contactHandler);

    hkDeallocateStack(frictionData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&frictions)._bufFree<float>(
            frictionData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);

    hkDeallocateStack(radiusData, numCollectedParticles);
    if (capacityAndFlags >= 0)
        hkContainerHeapAllocator().get(&radii)._bufFree<float>(
            radiusData, capacityAndFlags & hkArrayBase<float>::CAPACITY_MASK);
}
}   // namespace f4m_142033f20
