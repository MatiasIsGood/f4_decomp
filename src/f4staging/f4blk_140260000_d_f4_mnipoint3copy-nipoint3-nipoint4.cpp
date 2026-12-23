// src/f4staging/f4blk_140260000_d_f4_mnipoint3copy-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "BSTArray_inst.h"

// @f4 0x14026d370
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_14026d370 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace NVFlex {
struct Quaternion {
    float x, y, z, w;
};

namespace timer {
class CPU;
}
template <class T> class Timer {
    const char* name;
    double enterTime;
    bool myTimerOff;

public:
    Timer(const char*);
    ~Timer();
};

class PinnedArrayAllocator {
public:
    void* data;
    unsigned capacity;
    bool Allocate(unsigned count, unsigned stride);
    bool Reallocate(unsigned count, unsigned keep, unsigned shift, unsigned tail, unsigned stride);
};

// The solver grows the shared array through its allocator and copies the old prefix.
template <class T, class Allocator> struct SolverArray : BSTArray<T, Allocator> {
    T* items() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
    void resize(unsigned count) {
        if (count == 0) {
            if (this->data)
                this->size = 0;
        } else if (count != this->size && count > this->capacity) {
            if (!(this->capacity == 0 ? this->Allocate(count, sizeof(T))
                                      : this->Reallocate(count, this->size, 0, 0, sizeof(T))))
                return;
        }
        this->size = count;
    }
};

struct FlexExtAsset {
    NiPoint4* particles;
    int particleCount;
    unsigned char constraints[0x24];
    int* shapeIndices;
    int shapeIndexCount;
    unsigned char shapeData[0x14];
    NiPoint3* shapeCenters;
};
struct FlexExtInstance {
    void* instanceData;
    FlexExtAsset* asset;
};
typedef BSTArray<Quaternion, PinnedArrayAllocator> RotationArray;
// SetSize receives the pinned rotation array as its object and the new count as its argument.
extern bool FUN_14025cae0(RotationArray*, unsigned);

class Simulation {
    struct Instance {
        Quaternion rotation;
        NiPoint3 translation;
        float transformData;
        int particleOffset;
        int hostIndex(unsigned localIndex) const { return particleOffset + localIndex; }
        unsigned char state[0x14];
        FlexExtInstance* instance;
    };

    void updateHostSideSolverData();
public:
    unsigned char solverState[0x198];
    SolverArray<NiPoint4, BSTArrayHeapAllocator> newParticles;
    SolverArray<NiPoint3, BSTArrayHeapAllocator> newVelocities;
    SolverArray<int, BSTArrayHeapAllocator> newPhases;
    SolverArray<int, PinnedArrayAllocator> rigidOffsets;
    SolverArray<int, PinnedArrayAllocator> rigidIndices;
    SolverArray<float, PinnedArrayAllocator> rigidCoefficients;
    SolverArray<NiPoint3, PinnedArrayAllocator> rigidLocalPositions;
    BSTArray<int, PinnedArrayAllocator> rigidDebrisIds;
    RotationArray rigidRotations;
    SolverArray<NiPoint3, PinnedArrayAllocator> rigidTranslations;
    unsigned char collisionState[0x98];
    SolverArray<Instance, BSTArrayHeapAllocator> instances;
    int groupCounter;
    NiPoint4* positions;
    int* phases;
    NiPoint3* velocities;
    int* activeIndices;
    int numActive;
};

// src: PC_PDB_2019 0x14026d370
void Simulation::updateHostSideSolverData() {
    Timer<timer::CPU> t("NVFlex::Simulation::updateHostSideSolverData");
    const unsigned rigidCount = instances.size;
    numActive = 0;
    int indexCount = 0;
    for (int64_t i = 0; i < rigidCount; ++i) {
        FlexExtAsset* asset = instances.items()[i].instance->asset;
        numActive += asset->particleCount;
        indexCount += asset->shapeIndexCount;
    }
    newParticles.resize(numActive);
    newVelocities.resize(numActive);
    newPhases.resize(numActive);
    rigidTranslations.resize(rigidCount);
    FUN_14025cae0(&rigidRotations, rigidCount);
    rigidCoefficients.resize(rigidCount);
    rigidOffsets.resize(rigidCount + 1);
    rigidIndices.resize(indexCount);
    rigidLocalPositions.resize(indexCount);

    // Q14: Bind the instance list and vector outputs before walking the rigid bodies.
    auto& bodies = instances;
    auto& particleOutput = newParticles;
    auto& velocityOutput = newVelocities;
    auto& localPositions = rigidLocalPositions;
    rigidOffsets[0] = 0;
    numActive = 0;
    int shapeIndex = 0;
    int64_t i = 0;
    if (i < rigidCount) {
        unsigned nextShape = 1;
        do {
            Instance& rigid = bodies.items()[i];
            FlexExtAsset* asset = rigid.instance->asset;
            const int particleBase = numActive;
            const int particlesInRigid = asset->particleCount;
            for (int j = 0; j < particlesInRigid; ++j) {
                particleOutput[particleBase + j] = positions[rigid.hostIndex(j)];
                const NiPoint3& velocity = velocities[rigid.hostIndex(j)];
                velocityOutput[particleBase + j] = velocity;
                newPhases[particleBase + j] = phases[rigid.particleOffset + j];
            }
            numActive += particlesInRigid;
            rigidCoefficients.items()[i] = 1.0f;
            rigidTranslations.items()[i] = rigid.translation;
            static_cast<Quaternion*>(rigidRotations.data)[i] = rigid.rotation;
            const int numIndices = asset->shapeIndexCount;
            for (int j = 0; j < numIndices; ++j) {
                const NiPoint3& center = asset->shapeCenters[0];
                const NiPoint4::NiPoint4Struct& p = asset->particles[j].v;
                NiPoint3 relative(p.x - center.x, p.y - center.y, p.z - center.z);
                localPositions[shapeIndex + j] = relative;
                rigidIndices[shapeIndex + j] = particleBase + asset->shapeIndices[j];
            }
            shapeIndex += numIndices;
            rigidOffsets[nextShape++] = shapeIndex;
            rigid.particleOffset = particleBase;
        } while (++i < rigidCount);
    }
    for (int i = 0; i < numActive; ++i)
        activeIndices[i] = i;
    if (numActive) {
        memcpy(positions, newParticles.data, sizeof(NiPoint4) * newParticles.size);
        memcpy(velocities, newVelocities.data, sizeof(NiPoint3) * newVelocities.size);
        memcpy(phases, newPhases.data, sizeof(int) * newPhases.size);
    }
}
} // namespace NVFlex
}   // namespace f4m_14026d370
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
