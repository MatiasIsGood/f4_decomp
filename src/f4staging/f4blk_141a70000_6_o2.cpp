// src/f4staging/f4blk_141a70000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a76380
namespace f4m_141a76380 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[12]; };

Elem* FUN_141a76380(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_141a76380

// @f4 0x141a763d0
namespace f4m_141a763d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

struct LifoAllocator_14162f5f0_141a763d0
{
    void* vtable;
    uint64_t unk08;
    int slabSize;
    uint32_t unk14;
    char* cur;
    char* end;
    char* firstNonLifoEnd;
};

void FUN_141507190(LifoAllocator_14162f5f0_141a763d0* allocator, void* p, int numBytes);

void FUN_141a763d0(void* p, int count)
{
    int numBytes = (count * 96 + 127) & ~127;
    LifoAllocator_14162f5f0_141a763d0* allocator = static_cast<LifoAllocator_14162f5f0_141a763d0*>(TlsGetValue(DAT_145b02960));
    int alignedSize = (numBytes + 15) & ~15;
    if (numBytes <= allocator->slabSize && static_cast<char*>(p) + alignedSize == allocator->cur &&
        allocator->firstNonLifoEnd != p)
    {
        allocator->cur = static_cast<char*>(p);
    }
    else
    {
        FUN_141507190(allocator, p, alignedSize);
    }
}
}   // namespace f4m_141a763d0

// @f4 0x141a76450
namespace f4m_141a76450 {
// src: PC_PDB_2019 0x141a76450
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkLifoAllocator {
public:
  char pad[0x10];
  int m_slabSize;
  char* m_cur;
  char* m_end;
  void* callSlab(int size) { return allocateFromNewSlab(size); }
protected:
  void* allocateFromNewSlab(int size);
};
struct hkLocalBuffer { void* m_data; int m_size; };
hkLocalBuffer* FUN_141a76450(hkLocalBuffer* self, int capacity, const char* what)
{
  hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
  int sz = (capacity * 96 + 0x7f) & 0xffffff80;
  char* cur = a->m_cur;
  char* next = cur + sz;
  void* p;
  if (sz > a->m_slabSize || next > a->m_end)
    p = a->callSlab(sz);
  else {
    a->m_cur = next;
    p = cur;
  }
  self->m_data = p;
  self->m_size = capacity;
  return self;
}
}   // namespace f4m_141a76450

// @f4 0x141a764d0
namespace f4m_141a764d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeapa764d0
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long DAT_145b02960;

// The scrap heap's general free (block and its 16-byte aligned size).
void FUN_141507190(ScrapHeapa764d0* a_heap, void* a_block, int a_size);

// A block of 96-byte elements taken from the scrap heap: data at +0, element count at +8.
struct ScrapBlocka764d0
{
	void*  m_data;   // 00
	int    m_count;  // 08

	void FUN_141a764d0();
};

// Gives the block back: when it is the newest block on the thread's scrap stack, the top just moves back down to it;
// otherwise the heap's general free takes it.
void ScrapBlocka764d0::FUN_141a764d0()
{
	void* block = m_data;
	int size = (m_count * 96 + 0x7f) & ~0x7f;
	ScrapHeapa764d0* heap = static_cast<ScrapHeapa764d0*>(TlsGetValue(DAT_145b02960));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(block) + aligned == heap->m_top && heap->m_floor != block) {
		heap->m_top = static_cast<char*>(block);
		return;
	}
	FUN_141507190(heap, block, aligned);
}
}   // namespace f4m_141a764d0

// @f4 0x141a767a0
namespace f4m_141a767a0 {
struct hknpRagdollKeyFrameArray
{
    void* data;
    int size;
    int capacityAndFlags;
    void Init() { data = 0; size = 0; capacityAndFlags = 0x80000000; }
};

struct hknpRagdollKeyFrameHierarchyController
{
    const void* vtable;
    char base08[0x38];
    hknpRagdollKeyFrameArray bones;
    char pad50[0x18];
    void* rootTarget;
    void* rootSource;
    char pad78[0x48];
    hknpRagdollKeyFrameArray targets;
    hknpRagdollKeyFrameArray outputs;
};

extern const void* const DAT_142e00328;
void FUN_141a74e20(hknpRagdollKeyFrameHierarchyController* controller, void* ragdoll, bool flag);
void FUN_141a76b90(hknpRagdollKeyFrameHierarchyController* controller, void* ragdoll, void* skeleton, bool flag);
void FUN_141a769b0(hknpRagdollKeyFrameHierarchyController* controller, void* params, void* world);

// src: RTTI hknpRagdollKeyFrameHierarchyController (constructor)
hknpRagdollKeyFrameHierarchyController* ConstructRagdollKeyFrameHierarchyController(hknpRagdollKeyFrameHierarchyController* controller, void* ragdoll, void* skeleton, void* params, void* world)
{
    FUN_141a74e20(controller, ragdoll, true);
    controller->vtable = &DAT_142e00328;
    controller->bones.Init();
    controller->rootTarget = 0;
    controller->rootSource = 0;
    controller->targets.Init();
    controller->outputs.Init();
    FUN_141a76b90(controller, ragdoll, skeleton, true);
    FUN_141a769b0(controller, params, world);
    return controller;
}
}   // namespace f4m_141a767a0

// @f4 0x141a76860
namespace f4m_141a76860 {
struct Inner_141a76860 {
    uint8_t unk00[0x20];
    int32_t* firstValues;
    int32_t firstCount;
    uint8_t unk2c[0x1c];
    int32_t* secondValues;
    int32_t secondCount;
};

struct Container_141a76860 {
    uint8_t unk00[0x10];
    Inner_141a76860* inner;
    uint8_t unk18[0xb8];
    int32_t* results;
};

static inline int32_t findIndex_141a76860(Inner_141a76860* inner, int32_t* Inner_141a76860::*valuesField, int64_t count, int32_t target)
{
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0)
    {
        const int32_t* values = inner->*valuesField;
        do
        {
            if (*values == target)
                return index;
            ++i;
            ++index;
            ++values;
        } while (i < count);
    }
    return -1;
}

int32_t* FUN_141a76860(Container_141a76860* container, int32_t value)
{
    Inner_141a76860* inner = container->inner;
    int32_t result = 0;
    int32_t first = findIndex_141a76860(inner, &Inner_141a76860::firstValues, inner->firstCount, value);
    if (first == -1)
        result = -1;
    else
        result = findIndex_141a76860(inner, &Inner_141a76860::secondValues, inner->secondCount, first);
    return &container->results[result];
}
}   // namespace f4m_141a76860

// @f4 0x141a768f0
namespace f4m_141a768f0 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

class hknpRagdoll;
class hknpWorld;

namespace hknpRagdollKeyFrameHierarchyUtility {
struct ControlData {
    float m_hierarchyGain;
    float m_velocityDamping;
    float m_accelerationGain;
    float m_velocityGain;
    float m_positionGain;
    float m_positionMaxLinearVelocity;
    float m_positionMaxAngularVelocity;
    float m_snapGain;
    float m_snapMaxLinearVelocity;
    float m_snapMaxAngularVelocity;
    float m_snapMaxLinearDistance;
    float m_snapMaxAngularDistance;
};

struct RagdollControl {
    hknpRagdoll* m_ragdoll;
    hknpWorld* m_world;
    float m_deltaTime;
    const int* m_controlDataIndices;
    const float* m_boneWeights;
};
}

class hknpRagdollController : public hkReferencedObject {
protected:
    hkRefPtr<hknpRagdoll> m_ragdoll;
    float m_weight;
    hkArray<hkQsTransformf> m_desiredPoseLocalSpace;
    hkArray<float> m_boneWeights;
};

class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController {
    hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData> m_controlDatas;
    hknpRagdollKeyFrameHierarchyUtility::RagdollControl m_ragdollControl;

public:
    void updateControlData(const hknpRagdollKeyFrameHierarchyUtility::ControlData& data);
};

// src: PC_PDB_2019 0x141a768f0
void hknpRagdollKeyFrameHierarchyController::updateControlData(
    const hknpRagdollKeyFrameHierarchyUtility::ControlData& data)
{
    m_controlDatas.clear();
    m_controlDatas._pushBack(DAT_14382a4d0, data);
    m_ragdollControl.m_controlDataIndices = nullptr;
}
}   // namespace f4m_141a768f0

// @f4 0x141a769b0
namespace f4m_141a769b0 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

class hknpRagdoll;
class hknpWorld;

namespace hknpRagdollKeyFrameHierarchyUtility
{
struct ControlData
{
    float m_hierarchyGain;
    float m_velocityDamping;
    float m_accelerationGain;
    float m_velocityGain;
    float m_positionGain;
    float m_positionMaxLinearVelocity;
    float m_positionMaxAngularVelocity;
    float m_snapGain;
    float m_snapMaxLinearVelocity;
    float m_snapMaxAngularVelocity;
    float m_snapMaxLinearDistance;
    float m_snapMaxAngularDistance;
};

struct RagdollControl
{
    hknpRagdoll* m_ragdoll;
    hknpWorld* m_world;
    float m_deltaTime;
    const int* m_controlDataIndices;
    const float* m_boneWeights;
};
}

class hknpRagdollController : public hkReferencedObject
{
protected:
    hkRefPtr<hknpRagdoll> m_ragdoll;
    float m_weight;
    hkArray<hkQsTransformf> m_desiredPoseLocalSpace;
    hkArray<float> m_boneWeights;
};

class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController
{
public:
    void updateControlData(const hkArrayBase<const hknpRagdollKeyFrameHierarchyUtility::ControlData>& controlData,
                           const int* controlDataIndices);

private:
    hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData> m_controlData;
    hknpRagdollKeyFrameHierarchyUtility::RagdollControl m_ragdollControl;
};

// src: PC_PDB_2019 0x141a769b0
void hknpRagdollKeyFrameHierarchyController::updateControlData(
    const hkArrayBase<const hknpRagdollKeyFrameHierarchyUtility::ControlData>& controlData,
    const int* controlDataIndices)
{
    m_controlData.clear();
    m_controlData._append(DAT_14382a4d0, controlData.begin(), controlData.getSize());
    m_ragdollControl.m_controlDataIndices = controlDataIndices;
}
}   // namespace f4m_141a769b0

// @f4 0x141a76a20
namespace f4m_141a76a20 {
struct hknpBodyId
{
    enum { INVALID = 0x7fffffff };
    bool isValid() const { return m_value != INVALID; }
    bool operator!=(const hknpBodyId& o) const { return m_value != o.m_value; }
    static hknpBodyId invalid() { hknpBodyId b; b.m_value = INVALID; return b; }
    uint32_t m_value;
};

class hknpWorld;

namespace hknpRagdollKeyFrameHierarchyUtility
{
struct WorkElem { char pad[0x40]; };
void initialize(const hknpWorld* world, hknpBodyId bodyId, WorkElem& elem);
}

struct hknpRagdoll
{
    char pad00[0x20];
    hknpBodyId* m_bodyIds;      // 0x20
    char pad28[0x48 - 0x28];
    int* m_boneToBodyMap;       // 0x48
};

class hknpRagdollController
{
public:
    virtual ~hknpRagdollController();
    char pad08[0x38];
};

class hknpRagdollKeyFrameHierarchyController : public hknpRagdollController
{
public:
    void reinitialize(int boneIndex);

    char pad40[0x10];
    const hknpRagdoll* m_ragdoll;           // 0x50
    hknpWorld* m_world;                     // 0x58
    char pad60[0xc0 - 0x60];
    hknpRagdollKeyFrameHierarchyUtility::WorkElem* m_buffer;    // 0xc0
};

// src: PC_PDB_2019 0x141a76a20
void hknpRagdollKeyFrameHierarchyController::reinitialize(int boneIndex)
{
    int bodyIndex = m_ragdoll->m_boneToBodyMap[boneIndex];
    hknpBodyId bodyId = (bodyIndex != -1) ? m_ragdoll->m_bodyIds[bodyIndex] : hknpBodyId::invalid();
    if (bodyId.isValid())
        hknpRagdollKeyFrameHierarchyUtility::initialize(m_world, bodyId, m_buffer[boneIndex]);
}
}   // namespace f4m_141a76a20

// @f4 0x141a76ad0
namespace f4m_141a76ad0 {
// src: reasoned - hknpRagdollKeyFrameHierarchyController constructor.

extern "C" char DAT_142e00328[];

struct Self
{
    void* m_vtbl;
    char m_pad0[0x40 - 8];
    void* m_p40;
    int m_i48;
    volatile int m_i4c;
    char m_pad1[0x68 - 0x50];
    void* m_p68;
    void* m_p70;
    char m_pad2[0xc0 - 0x78];
    void* m_pc0;
    int m_ic8;
    volatile int m_icc;
    void* m_pd0;
    int m_id8;
    volatile int m_idc;
};

void FUN_141a74e20(void* self, void* arg, bool flag);
void FUN_141a76b90(void* self, void* a, void* b, bool flag);

Self* FUN_141a76ad0(Self* self, void* arg2, void* arg3, bool flag)
{
    FUN_141a74e20(self, arg2, flag);

    self->m_vtbl = DAT_142e00328;
    self->m_i4c = 0x80000000;
    self->m_p40 = 0;
    self->m_i48 = 0;
    self->m_p68 = 0;
    self->m_p70 = 0;
    self->m_pc0 = 0;
    self->m_ic8 = 0;
    self->m_icc = 0x80000000;
    self->m_idc = 0x80000000;
    self->m_pd0 = 0;
    self->m_id8 = 0;

    FUN_141a76b90(self, arg2, arg3, flag);
    return self;
}
}   // namespace f4m_141a76ad0

// @f4 0x141a76b90
namespace f4m_141a76b90 {
class hkMemoryAllocator;

// Shared heap allocator used by the container classes.
extern hkMemoryAllocator DAT_14382a4d0;

// src: reasoned name
struct hkResult
{
    hkResult() {}

    int m_enum; // src: reasoned name
};

class hkArrayUtil
{
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

// src: reasoned name
template <class T>
class hkArray
{
public:
    // src: reasoned name
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    T* begin() { return m_data; }
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    // src: reasoned name
    void reserve(int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(DAT_14382a4d0, this, newSize, sizeof(T));
        }
    }

    // src: reasoned name
    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    T* m_data;              // src: reasoned name
    int m_size;             // src: reasoned name
    int m_capacityAndFlags; // src: reasoned name
};

// src: reasoned name
struct hkaBone
{
    uint64_t unk00; // src: reasoned name
    uint64_t unk08; // src: reasoned name
};

// src: reasoned name
class hkaSkeleton
{
public:
    uint64_t unk00;              // src: reasoned name
    uint64_t unk08;              // src: reasoned name
    uint64_t unk10;              // src: reasoned name
    uint64_t unk18;              // src: reasoned name
    uint64_t unk20;              // src: reasoned name
    hkArray<hkaBone> m_bones;    // src: reasoned name
};

class hknpRagdoll
{
public:
    uint64_t unk00;          // src: reasoned name
    uint64_t unk08;          // src: reasoned name
    uint64_t unk10;          // src: reasoned name
    uint64_t unk18;          // src: reasoned name
    uint64_t unk20;          // src: reasoned name
    uint64_t unk28;          // src: reasoned name
    uint64_t unk30;          // src: reasoned name
    uint64_t unk38;          // src: reasoned name
    hkaSkeleton* m_skeleton; // src: reasoned name
};

class hknpWorld;

namespace hknpRagdollKeyFrameHierarchyUtility
{
    struct WorkElem
    {
        uint64_t unk00; // src: reasoned name
        uint64_t unk08; // src: reasoned name
        uint64_t unk10; // src: reasoned name
        uint64_t unk18; // src: reasoned name
        uint64_t unk20; // src: reasoned name
        uint64_t unk28; // src: reasoned name
        uint64_t unk30; // src: reasoned name
        uint64_t unk38; // src: reasoned name
    };

    struct RagdollControl
    {
        hknpRagdoll* m_ragdoll; // src: reasoned name
        hknpWorld* m_world;     // src: reasoned name
        uint64_t unk10;         // src: reasoned name
        uint64_t unk18;         // src: reasoned name
        uint64_t unk20;         // src: reasoned name
        uint64_t unk28;         // src: reasoned name
        uint64_t unk30;         // src: reasoned name
        uint64_t unk38;         // src: reasoned name
        uint64_t unk40;         // src: reasoned name
        uint64_t unk48;         // src: reasoned name
        uint64_t unk50;         // src: reasoned name
        uint64_t unk58;         // src: reasoned name
        uint64_t unk60;         // src: reasoned name
        WorkElem* m_workElems;  // src: reasoned name
    };

    // src: PC_PDB_2019 0x141a75490
    void initialize(const RagdollControl& control, WorkElem* workElems);
}

class hknpRagdollKeyFrameHierarchyController
{
public:
    virtual ~hknpRagdollKeyFrameHierarchyController();

private:
    void init(hknpRagdoll* ragdoll, hknpWorld* world, bool initializeWorkElems);

public:
    uint64_t unk08;                                                  // src: reasoned name
    hknpRagdoll* m_ragdoll;                                          // src: reasoned name
    uint64_t unk18;                                                  // src: reasoned name
    uint64_t unk20;                                                  // src: reasoned name
    uint64_t unk28;                                                  // src: reasoned name
    uint64_t unk30;                                                  // src: reasoned name
    uint64_t unk38;                                                  // src: reasoned name
    uint64_t unk40;                                                  // src: reasoned name
    uint64_t unk48;                                                  // src: reasoned name
    hknpRagdollKeyFrameHierarchyUtility::RagdollControl m_control;   // src: reasoned name
    hkArray<hknpRagdollKeyFrameHierarchyUtility::WorkElem> m_workElems; // src: reasoned name
    hkArray<int> m_boneStates;                                       // src: reasoned name
};

// src: PC_PDB_2019 0x141a76b90
void hknpRagdollKeyFrameHierarchyController::init(hknpRagdoll* ragdoll, hknpWorld* world, bool initializeWorkElems)
{
    m_control.m_ragdoll = ragdoll;
    m_control.m_world = world;
    if (initializeWorkElems)
    {
        m_workElems.setSize(m_ragdoll->m_skeleton->m_bones.getSize());
        m_control.m_workElems = m_workElems.begin();
        hknpRagdollKeyFrameHierarchyUtility::initialize(m_control, m_workElems.begin());

        m_boneStates.setSize(m_ragdoll->m_skeleton->m_bones.getSize());
        for (int i = 0; i < m_boneStates.getSize(); i++)
        {
            m_boneStates[i] = 0;
        }
    }
}
}   // namespace f4m_141a76b90

// @f4 0x141a76ee0
namespace f4m_141a76ee0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419c1960(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a76ee0(hkObj* self, uint32_t flags) {
    FUN_1419c1960(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a76ee0
