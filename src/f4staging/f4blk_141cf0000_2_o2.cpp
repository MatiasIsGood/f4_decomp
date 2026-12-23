// src/f4staging/f4blk_141cf0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141cf2150
namespace f4m_141cf2150 {
// src: PC_PDB_2019 0x141cf2150
struct BSCompoundFrustum_FunctionOp {
    int op;
    int jp;
    int jf;
};

struct BSCompoundFrustum_FunctionOpArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(unsigned int aiNewSize);
    BSCompoundFrustum_FunctionOp& operator[](unsigned int i) { return static_cast<BSCompoundFrustum_FunctionOp*>(data)[i]; }
};

struct NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;
};

struct NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_uiPad0;
    unsigned int m_uiPad1;
};

struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSCompoundFrustum {
    NiFrustumPlanesArray kPlanes;
    BSCompoundFrustum_FunctionOpArray kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    void* pCamera;
    void* pCPUFeatures;
    int iFreePlane;
    int iFreeOp;
    int iFirstOp;
    bool bSkipViewFrustum;
    bool bPrethreaded;

    void ShiftOps(int aiShift, bool abFillNoop);
};

void BSCompoundFrustum::ShiftOps(int aiShift, bool abFillNoop)
{
    if (aiShift > 0) {
        if (iFreeOp + aiShift >= static_cast<int>(kFunctionOperators.size)) {
            int grow = aiShift > 10 ? aiShift : 10;
            kFunctionOperators.SetSize(kFunctionOperators.size + grow);
        }
        int i = iFreeOp + aiShift - 1;
        for (; i >= aiShift; --i)
            kFunctionOperators[i].op = kFunctionOperators[i - aiShift].op;
        if (abFillNoop) {
            for (; i > 0; --i)
                kFunctionOperators[i].op = 0;
        }
        iFreeOp += aiShift;
    } else if (aiShift < 0) {
        aiShift = -aiShift;
        if (iFreeOp > aiShift) {
            for (int j = 0; j < iFreeOp - aiShift; ++j)
                kFunctionOperators[j].op = kFunctionOperators[j + aiShift].op;
            iFreeOp -= aiShift;
        } else {
            iFreeOp = 0;
        }
    }
}
}   // namespace f4m_141cf2150

// @f4 0x141cf22a0
namespace f4m_141cf22a0 {
class NiPlane {
    __m128 equation;
};

class NiFrustumPlanes {
    NiPlane planes[6];
    unsigned int activePlanes;
    unsigned int planeMask;
};

class NiCamera;
namespace BSCoreUtils { struct BSCPUFeatures; }

class NiFrustumPlanesArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

struct BSCompoundFrustum_FunctionOp {
    enum Code { GroupIntersection = 4, GroupUnion, EndGroup };
    Code code;
    unsigned int argument1;
    unsigned int argument2;
};

class BSCompoundFrustum_FunctionOpArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    BSCompoundFrustum_FunctionOp& operator[](unsigned int index) {
        return static_cast<BSCompoundFrustum_FunctionOp*>(data)[index];
    }
};

struct BSCompoundFrustum {
    void MakeIntoUnion();
    void ShiftOps(int shift, bool clearNew);

private:
    typedef BSCompoundFrustum_FunctionOp FunctionOp;

    void EnsureOperationSpace() {
        if (operationCount + 1 >= static_cast<int>(operations.size))
            operations.SetSize(operations.size + 10);
    }
    NiFrustumPlanesArray planeSets;
    BSCompoundFrustum_FunctionOpArray operations;
    NiFrustumPlanes cameraPlanes;
    NiPoint3 cameraPosition;
    const NiCamera* camera;
    const BSCoreUtils::BSCPUFeatures* cpuFeatures;
    int planeSetCount;
    int operationCount;
};

inline void BSCompoundFrustum::ShiftOps(int shift, bool clearNew) {
    if (shift > 0) {
        if (operationCount + shift >= static_cast<int>(operations.size)) {
            const int growth = shift > 10 ? shift : 10;
            operations.SetSize(operations.size + growth);
        }

        int index = operationCount + shift - 1;
        for (; index >= shift; --index)
            operations[index].code = operations[index - shift].code;
        if (clearNew) {
            for (; index > 0; --index)
                operations[index].code = static_cast<FunctionOp::Code>(0);
        }
        operationCount += shift;
    } else if (shift < 0) {
        const int removed = -shift;
        if (operationCount <= removed) {
            operationCount = 0;
        } else {
            for (int index = 0; index < operationCount - removed; ++index)
                operations[index].code = operations[index + removed].code;
            operationCount -= removed;
        }
    }
}

// src: PC_PDB_2019 0x141cf22a0
void BSCompoundFrustum::MakeIntoUnion() {
    if (operations[0].code == FunctionOp::GroupUnion) {
        int depth = 1;
        int index = 1;
        while (depth > 0 && index < operationCount) {
            switch (operations[index].code) {
            case FunctionOp::GroupIntersection:
            case FunctionOp::GroupUnion:
                ++depth;
                break;
            case FunctionOp::EndGroup:
                --depth;
                break;
            }
            ++index;
        }
        if (index == operationCount && depth == 0) {
            --operationCount;
            return;
        }
    }

    EnsureOperationSpace();
    ShiftOps(1, false);
    operations[0].code = FunctionOp::GroupUnion;
}
}   // namespace f4m_141cf22a0

// @f4 0x141cf23b0
namespace f4m_141cf23b0 {
// One entry of the type sequence.  src: reasoned name
struct Elem {
    int32_t type;   // +0x00
    int32_t f1;     // +0x04
    int32_t f2;     // +0x08
};

// The object owning the type sequence.  src: reasoned name
struct Obj {
    uint8_t pad0[0x18];
    Elem* data;        // +0x18
    uint8_t pad20[0x08];
    int32_t capacity;  // +0x28
    uint8_t pad2c[0xc4 - 0x2c];
    int32_t count;     // +0xc4
};

extern "C" void FUN_141cf3330(Elem** dataSlot, uint32_t newCapacity);

// Consumes a balanced type run from the front or pushes a new run start.  src: reasoned name
void FUN_141cf23b0(Obj* self)
{
    Elem* data = self->data;
    if (data->type == 4) {
        int32_t depth = 1;
        int32_t i;
        for (i = 1; depth > 0 && i < self->count; ++i) {
            int32_t v = data[(uint32_t)i].type;
            if (v >= 4) {
                if (v > 5) {
                    if (v == 6)
                        --depth;
                } else
                    ++depth;
            }
        }
        if (i == self->count && depth == 0) {
            self->count = self->count - 1;
            return;
        }
    }
    if (self->count + 1 >= self->capacity)
        FUN_141cf3330(&self->data, self->capacity + 0xa);
    if (self->count + 1 >= self->capacity)
        FUN_141cf3330(&self->data, self->capacity + 0xa);
    for (int32_t j = self->count; j >= 1; --j)
        self->data[(uint32_t)j].type = self->data[(uint32_t)(j - 1)].type;
    Elem* d = self->data;
    ++self->count;
    d->type = 4;
}
}   // namespace f4m_141cf23b0

// @f4 0x141cf24c0
namespace f4m_141cf24c0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiPlane {
  NiPoint3 normal;
  float constant;
};
struct Frustum {
  NiPlane planes[6];
  unsigned active;
  float frustumState[3];
};
struct Operator {
  unsigned value, pass, fail;
};
struct BSPortal {
  char geometry[0x108];
  bool clippedEdges[4];
  bool FUN_141cca640(const Frustum &);
  unsigned openEdges() const {
    return (((((!clippedEdges[3] * 2u) | !clippedEdges[2]) * 2u) |
             !clippedEdges[1]) *
            2u) |
           !clippedEdges[0];
  }
};
struct OperatorArray {
  Operator *data;
  unsigned size, capacity;
  void *allocator;
  void FUN_141cf3330(unsigned);
};
struct BSCompoundFrustum {
  Frustum *planes;
  unsigned capacity, allocation;
  void *planeStorage;
  OperatorArray ops;
  char frustumState[0x90];
  unsigned numFrusta;
  int numOps;
  void FUN_141cf33c0(unsigned);
  void FUN_141cf2810();
  // src: FNV twin BSCompoundFrustum::BuildForPortal.
  void BuildForPortal(const BSCompoundFrustum &source, BSPortal *portal);
};
void BSCompoundFrustum::BuildForPortal(const BSCompoundFrustum &source,
                                       BSPortal *portal) {
  int opOffset = 0, frustumOffset = 0;
  int count = source.numOps;
  ops.FUN_141cf3330(count);
  FUN_141cf33c0(source.numFrusta);
  for (int i = 0; i < count; ++i) {
    switch (source.ops.data[unsigned(i)].value) {
    case 7:
    case 8: {
      bool intersect = portal->FUN_141cca640(
          source.planes[source.ops.data[unsigned(i + 1)].value]);
      ops.data[unsigned(i - opOffset)].value =
          source.ops.data[unsigned(i)].value;
      ++numOps;
      ops.data[unsigned(i - opOffset + 1)].value = numFrusta;
      ++numOps;
      const Frustum &original =
          source.planes[source.ops.data[unsigned(i + 1)].value];
      planes[unsigned(source.ops.data[unsigned(i + 1)].value - frustumOffset)] =
          original;
      ++numFrusta;
      if (intersect && portal->openEdges() == 15)
        planes[unsigned(source.ops.data[unsigned(i + 1)].value - frustumOffset)]
            .active = 0;
      ++i;
      break;
    }
    default:
      ops.data[unsigned(i - opOffset)].value =
          source.ops.data[unsigned(i)].value;
      ++numOps;
      break;
    }
  }
  numOps = count - opOffset;
  FUN_141cf2810();
}
}   // namespace f4m_141cf24c0

// @f4 0x141cf2770
namespace f4m_141cf2770 {
struct BoneEntry_141cf2770
{
    uint8_t unk00[0x60];
    uint32_t value;
    uint8_t unk64[0x0c];
};

struct Skeleton_141cf2770
{
    BoneEntry_141cf2770* bones;
    uint8_t unk08[0x08];
    uint32_t count;
    uint8_t unk14[0x7c];
    uint32_t unk90;
    uint8_t unk94[0x2c];
    uint32_t unkC0;
};

void FUN_141cf2770(Skeleton_141cf2770* skeleton, uint32_t* __restrict values)
{
    uint32_t limit = skeleton->unkC0;
    values[0] = skeleton->unk90;
    if (skeleton->count < limit)
        limit = skeleton->count;

    BoneEntry_141cf2770* bone = skeleton->bones;
    uint32_t* end = values + limit;
    if (values != end)
    {
        do
        {
            uint32_t boneValue = bone->value;
            ++values;
            ++bone;
            *values = boneValue;
        } while (values != end);
    }
}
}   // namespace f4m_141cf2770

// @f4 0x141cf27c0
namespace f4m_141cf27c0 {
struct BoneEntry_141cf27c0
{
    uint8_t unk00[0x60];
    uint32_t value;                 
    uint8_t unk64[0x0c];
};

struct Skeleton_141cf27c0
{
    BoneEntry_141cf27c0* bones;     
    uint8_t unk08[0x08];
    uint32_t count;                 
    uint8_t unk14[0x7c];
    uint32_t unk90;                 
    uint8_t unk94[0x2c];
    uint32_t unkC0;                 
};

void FUN_141cf27c0(Skeleton_141cf27c0* skeleton, uint32_t* values)
{
    uint32_t limit = skeleton->unkC0;
    skeleton->unk90 = values[0];
    if (skeleton->count < limit)
        limit = skeleton->count;

    BoneEntry_141cf27c0* bone = skeleton->bones;
    uint32_t* end = values + limit;
    if (values != end)
    {
        do
        {
            ++values;
            bone->value = *values;
            ++bone;
        } while (values != end);
    }
}
}   // namespace f4m_141cf27c0

// @f4 0x141cf2810
namespace f4m_141cf2810 {
struct Entry_FUN_141cf2810 {int type;int a,b;};
struct Object_FUN_141cf2810 {char first[0x18];Entry_FUN_141cf2810* data;char unknown20[0xa4];int count;void FUN_141cf2810();};
void Object_FUN_141cf2810::FUN_141cf2810() {
 int original = 0;
 int removed = count;
 for (int i = 0; i < count; i++) {
  while (i < count && count > 0 && (data[(unsigned)(i + original)].type == 4 || data[(unsigned)(i + original)].type == 5) && data[(unsigned)(i + original + 1)].type == 6) {
   original += 2;
   count -= 2;
  }
  if (i + original < removed) {
   int* source = &data[(unsigned)(i + original)].type;
   data[(unsigned)(i)].type = *source;
   if (data[(unsigned)(i)].type == 7 || data[(unsigned)(i)].type == 8) {
    int* next = &data[(unsigned)(i + original + 1)].type;
    data[(unsigned)(i + 1)].type = *next;
    i++;
   }
  }
 }
}
}   // namespace f4m_141cf2810

// @f4 0x141cf2db0
namespace f4m_141cf2db0 {
extern "C" __declspec(dllimport) void __stdcall DebugBreak();

void FUN_141cf2db0(int64_t a1)
{
    int op;
    int balance;
    uint32_t index;

    balance = 0;
    index = 0;
    if (0 < *(int*)(a1 + 0xc4)) {
        do {
            op = *(int*)(*(int64_t*)(a1 + 0x18) + (uint64_t)index * 0xc);
            if ((unsigned int)(op - 4) > 1) {
                if (op == 6) {
                    balance = balance - 1;
                }
                else if ((unsigned int)(op - 7) <= 1) {
                    index = index + 1;
                }
            }
            else {
                balance = balance + 1;
            }
            if (balance < 0) {
                DebugBreak();
            }
            index = index + 1;
        } while ((int)index < *(int*)(a1 + 0xc4));
        if (balance != 0) {
            DebugBreak();
        }
    }
}
}   // namespace f4m_141cf2db0

// @f4 0x141cf2e30
namespace f4m_141cf2e30 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141cf2e30(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141cf2e30

// @f4 0x141cf2e50
namespace f4m_141cf2e50 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141cf2e50: construct the array allocator and base, then return it.
void* FUN_141cf2e50(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cf2e50

// @f4 0x141cf2e70
namespace f4m_141cf2e70 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141cf2e70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_141cf2e70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141cf2e70

// @f4 0x141cf2eb0
namespace f4m_141cf2eb0 {
struct NiFrustumPlanes;  // NiFrustumPlanes
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiFrustumPlanes, BSTArrayHeapAllocator>
struct NiFrustumPlanesArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141cf2eb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiFrustumPlanesArray::FUN_141cf2eb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141cf2eb0

// @f4 0x141cf2f10
namespace f4m_141cf2f10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cf08a0(void*, int);

void* FUN_141cf2f10(void* apArg1, int apArg2)
{
    FUN_141cf08a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cf2f10

// @f4 0x141cf2f70
#pragma push_macro("BIT")
namespace f4m_141cf2f70 {
namespace BSCoreUtils {
struct BSCPUFeatures {
  bool bLongMode;
  bool bFPU;
  bool bMMX;
  bool bMMXExt;
  bool bSSE;
  bool bSSE2;
  bool bSSE3;
  bool bSSSE3;
  bool bSSE41;
  bool bSSE42;
  bool bSSE4a;
  bool bAVX;
  bool bAVX2;
  bool bAVX512F;
  bool bAVX512DQ;
  bool bAVX512PF;
  bool bAVX512ER;
  bool bAVX512CD;
  bool bAVX512BW;
  bool bAVX512VL;
  bool bAES;
  bool bADX;
  bool bSHA;
  bool bXOP;
  bool bFMA;
  bool bFMA4;
};
}
extern BSCoreUtils::BSCPUFeatures DAT_14609a278;
extern bool DAT_14609a271;
#define BIT(x, n) (((x) & (1 << (n))) != 0)

// src: PC_PDB_2019 0x141cf2f70
const BSCoreUtils::BSCPUFeatures *const BSGetCPUFeatures() {
  if (!DAT_14609a271) {
    BSCoreUtils::BSCPUFeatures &f = DAT_14609a278;
    int info[4];
    __cpuid(info, 0);
    int maxLeaf = info[0];
    if (maxLeaf >= 1) {
      __cpuid(info, 1);
      f.bSSE3 = BIT(info[2], 0);
      f.bSSSE3 = BIT(info[2], 9);
      f.bFMA = BIT(info[2], 12);
      f.bSSE41 = BIT(info[2], 19);
      f.bSSE42 = BIT(info[2], 20);
      f.bAES = BIT(info[2], 25);
      f.bAVX = BIT(info[2], 28);
      f.bMMX = BIT(info[3], 23);
      f.bSSE = BIT(info[3], 25);
      f.bSSE2 = BIT(info[3], 26);
    }
    if (maxLeaf >= 7) {
      __cpuid(info, 7);
      f.bAVX2 = BIT(info[1], 5);
      f.bAVX512F = BIT(info[1], 16);
      f.bAVX512DQ = BIT(info[1], 17);
      f.bADX = BIT(info[1], 19);
      f.bAVX512PF = BIT(info[1], 26);
      f.bAVX512ER = BIT(info[1], 27);
      f.bAVX512CD = BIT(info[1], 28);
      f.bSHA = BIT(info[1], 29);
      f.bAVX512BW = BIT(info[1], 30);
      f.bAVX512VL = BIT(info[1], 31);
    }
    __cpuid(info, 0x80000000);
    if ((unsigned)info[0] >= 0x80000001) {
      __cpuid(info, 0x80000001);
      f.bSSE4a = BIT(info[2], 6);
      f.bXOP = BIT(info[2], 11);
      f.bFMA4 = BIT(info[2], 16);
      f.bFPU = BIT(info[3], 0);
      f.bMMXExt = BIT(info[3], 22);
      f.bLongMode = BIT(info[3], 29);
    }
    DAT_14609a271 = true;
  }
  return &DAT_14609a278;
}
}   // namespace f4m_141cf2f70
#pragma pop_macro("BIT")
