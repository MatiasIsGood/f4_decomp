// src/f4staging/f4blk_141fb0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141fb6e70
namespace f4m_141fb6e70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned DAT_145b02f18;   // thread slot of the monitor stream
extern unsigned DAT_145b02960;   // thread slot of the stack allocator
extern bool DAT_1465773e4;       // set once the product check has passed
struct Vector {
    __m128 quad;
    Vector() {}
    Vector(const Vector& other) : quad(other.quad) {}
    Vector& operator=(const Vector& other) { quad = other.quad; return *this; }
};
extern const Vector DAT_143828470;   // zero vector

void FUN_141ebffe0();
void FUN_141ebfbd0(bool* enabled);

struct TimerEvent {
    const char* label;
    unsigned cycle;
    void SetTime() { cycle = static_cast<unsigned>(__rdtsc()); }
};

struct MonitorStream {
    TimerEvent* start;
    TimerEvent* next;
    TimerEvent* end;
    TimerEvent* limit;

    bool MemoryAvailable() const { return next < limit; }
    TimerEvent* GetEnd() const { return next; }
    void SetEnd(TimerEvent* event) { next = event; }
    void Mark(const char* label)
    {
        if (MemoryAvailable()) {
            TimerEvent* event = GetEnd();
            event->label = label;
            event->SetTime();
            SetEnd(event + 1);
        }
    }
};

struct StackAllocator;
void* FUN_141506f20(StackAllocator* allocator, int byteCount);
void FUN_141507190(StackAllocator* allocator, void* block, int byteCount);

struct StackAllocator {
    void* vtable;
    void* implementation;
    int slabSize;
    char* current;
    char* end;
    char* firstNonLifoEnd;

    void* Allocate(int byteCount)
    {
        char* block = current;
        char* next = block + byteCount;
        if (byteCount <= slabSize && next <= end) {
            current = next;
            return block;
        }
        return FUN_141506f20(this, byteCount);
    }

    void Free(void* block, int byteCount)
    {
        int rounded = (byteCount + 15) & ~15;
        if (byteCount <= slabSize && static_cast<char*>(block) + rounded == current && firstNonLifoEnd != block)
            current = static_cast<char*>(block);
        else
            FUN_141507190(this, block, rounded);
    }
};

struct HeapAllocator {
    virtual void Destroy();
    virtual void* BlockAlloc(int byteCount);
    virtual void BlockFree(void* block, int byteCount);
    virtual void* BufAlloc(int& byteCount);
    virtual void BufFree(void* block, int byteCount);
};
struct ContainerHeapAllocator : HeapAllocator {
    virtual void Destroy();
    virtual void* BlockAlloc(int byteCount);
    virtual void BlockFree(void* block, int byteCount);
    virtual void* BufAlloc(int& byteCount);
    virtual void BufFree(void* block, int byteCount);
};
extern ContainerHeapAllocator DAT_14382a4d0;
inline HeapAllocator& GetContainerHeap() { return DAT_14382a4d0; }

template <class T>
struct Array {
    T* data;
    int count;
    int capacityAndFlags;
};

struct ParticleData {
    float mass;
    float inverseMass;
    float radius;
    float friction;
};

struct SimCloth {
    void* vtable;
    unsigned memorySizeAndFlags;
    unsigned referenceCount;
    __m128 gravity;
    const char* name;
    float collisionTolerance;
    float subSteps;
    float totalMass;
    float minParticleRadius;
    Array<ParticleData> particles;
};

struct ClothInstance;

struct ClothAction {
    virtual void Destroy();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Apply(ClothInstance* instance, float timeStep, __m128* forces);
};

struct ClothInstance {
    void* vtable;
    unsigned memorySizeAndFlags;
    unsigned referenceCount;
    SimCloth* cloth;
    Array<__m128> positions;
    Array<__m128> previousPositions;
    Array<__m128> workBuffers[13];      // not read here; purpose unconfirmed
    float timeScale;
    float velocityScale;
    Array<void*> constraintStates[5];   // not read here; purpose unconfirmed
    void* world;
    Array<ClothAction*> actions;
};

// Four vectors processed together, one lane per particle.
struct VectorBlock {
    __m128 lanes[4];

    void GatherMass(const ParticleData* particles)
    {
        lanes[0] = _mm_set1_ps(particles[0].mass);
        lanes[1] = _mm_set1_ps(particles[1].mass);
        lanes[2] = _mm_set1_ps(particles[2].mass);
        lanes[3] = _mm_set1_ps(particles[3].mass);
    }
    void GatherInverseMass(const ParticleData* particles)
    {
        lanes[0] = _mm_set1_ps(particles[0].inverseMass);
        lanes[1] = _mm_set1_ps(particles[1].inverseMass);
        lanes[2] = _mm_set1_ps(particles[2].inverseMass);
        lanes[3] = _mm_set1_ps(particles[3].inverseMass);
    }
    void Load(const __m128* source)
    {
        lanes[0] = source[0];
        lanes[1] = source[1];
        lanes[2] = source[2];
        lanes[3] = source[3];
    }
    void Store(__m128* target) const
    {
        target[0] = lanes[0];
        target[1] = lanes[1];
        target[2] = lanes[2];
        target[3] = lanes[3];
    }
    void SetMul(const VectorBlock& scale, const __m128& value)
    {
        lanes[0] = _mm_mul_ps(scale.lanes[0], value);
        lanes[1] = _mm_mul_ps(scale.lanes[1], value);
        lanes[2] = _mm_mul_ps(scale.lanes[2], value);
        lanes[3] = _mm_mul_ps(scale.lanes[3], value);
    }
    void SetSub(const VectorBlock& left, const __m128* right)
    {
        lanes[0] = _mm_sub_ps(left.lanes[0], right[0]);
        lanes[1] = _mm_sub_ps(left.lanes[1], right[1]);
        lanes[2] = _mm_sub_ps(left.lanes[2], right[2]);
        lanes[3] = _mm_sub_ps(left.lanes[3], right[3]);
    }
    void Add(const __m128* other)
    {
        lanes[0] = _mm_add_ps(lanes[0], other[0]);
        lanes[1] = _mm_add_ps(lanes[1], other[1]);
        lanes[2] = _mm_add_ps(lanes[2], other[2]);
        lanes[3] = _mm_add_ps(lanes[3], other[3]);
    }
    void Add(const VectorBlock& other) { Add(other.lanes); }
    void Mul(const VectorBlock& other)
    {
        lanes[0] = _mm_mul_ps(lanes[0], other.lanes[0]);
        lanes[1] = _mm_mul_ps(lanes[1], other.lanes[1]);
        lanes[2] = _mm_mul_ps(lanes[2], other.lanes[2]);
        lanes[3] = _mm_mul_ps(lanes[3], other.lanes[3]);
    }
    void Mul(const __m128& value)
    {
        lanes[0] = _mm_mul_ps(lanes[0], value);
        lanes[1] = _mm_mul_ps(lanes[1], value);
        lanes[2] = _mm_mul_ps(lanes[2], value);
        lanes[3] = _mm_mul_ps(lanes[3], value);
    }
};

const __m128* FUN_141ddaf30(ClothInstance* instance);

// Advances every particle of a cloth instance by one Verlet step: applies the
// registered actions to a scratch force array, then integrates positions.
void FUN_141fb6e70(void* job, void* context, ClothInstance* instance, float timeStep)
{
    if (!DAT_1465773e4) {
        FUN_141ebffe0();
        FUN_141ebfbd0(&DAT_1465773e4);
    }
    if (!DAT_1465773e4)
        return;

    static_cast<MonitorStream*>(TlsGetValue(DAT_145b02f18))->Mark("TtIntegrate");

    SimCloth* cloth = instance->cloth;
    const __m128 timeStepSquared = _mm_set1_ps(timeStep * timeStep);
    const __m128* gravity = FUN_141ddaf30(instance);
    int particleCount = instance->positions.count;
    const __m128 velocityScale = _mm_set1_ps(instance->velocityScale);

    // Per-particle external forces, taken from the thread's stack allocator.
    __m128* forces;
    if (particleCount) {
        StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
        forces = static_cast<__m128*>(stack->Allocate((particleCount * 16 + 127) & ~127));
    } else {
        forces = 0;
    }
    int forceCapacity = particleCount | 0x80000000;
    Vector zero = DAT_143828470;
    __m128* force = forces;
    Vector* fill = reinterpret_cast<Vector*>(forces);
    for (int i = particleCount - 1; i >= 0; --i)
        *fill++ = zero;

    static_cast<MonitorStream*>(TlsGetValue(DAT_145b02f18))->Mark("TtActions");
    for (int i = 0; i < instance->actions.count; ++i) {
        ClothAction* action = instance->actions.data[i];
        if (action)
            action->Apply(instance, timeStep, forces);
    }
    static_cast<MonitorStream*>(TlsGetValue(DAT_145b02f18))->Mark("Et");

    const ParticleData* particle = cloth->particles.data;
    __m128* position = instance->positions.data;
    __m128* previous = instance->previousPositions.data;

    // Verlet step, four particles at a time.
    int blockCount = particleCount / 4;
    for (int block = 0; block < blockCount; ++block) {
        VectorBlock mass;
        mass.GatherMass(particle);
        VectorBlock inverseMass;
        inverseMass.GatherInverseMass(particle);
        VectorBlock current;
        current.Load(position);
        VectorBlock applied;
        applied.SetMul(mass, *gravity);
        applied.Add(force);
        applied.Mul(inverseMass);
        applied.Mul(timeStepSquared);
        VectorBlock next;
        next.SetSub(current, previous);
        next.Mul(velocityScale);
        next.Add(current);
        next.Add(applied);
        next.Store(position);
        current.Store(previous);
        particle += 4;
        position += 4;
        previous += 4;
        force += 4;
    }

    int remainder = particleCount & 3;
    for (int i = 0; i < remainder; ++i) {
        const __m128 current = position[i];
        __m128 applied = _mm_mul_ps(_mm_set1_ps(particle[i].mass), *gravity);
        const __m128 inverseMass = _mm_set1_ps(particle[i].inverseMass);
        applied = _mm_mul_ps(_mm_mul_ps(_mm_add_ps(applied, force[i]), inverseMass), timeStepSquared);
        __m128 next = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(current, previous[i]), velocityScale), current);
        position[i] = _mm_add_ps(applied, next);
        previous[i] = current;
    }
    static_cast<MonitorStream*>(TlsGetValue(DAT_145b02f18))->Mark("Et");

    static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960))->Free(forces, (particleCount * 16 + 127) & ~127);
    if (forceCapacity >= 0)
        GetContainerHeap().BufFree(forces, (forceCapacity & 0x3fffffff) * 16);
}
}   // namespace f4m_141fb6e70
