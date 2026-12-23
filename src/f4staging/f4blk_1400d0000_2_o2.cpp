// src/f4staging/f4blk_1400d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x1400d20a0
namespace f4m_1400d20a0 {
void FUN_141b41d70(void*, void*);

struct S { char pad[8]; void* p8; };

void* FUN_1400d20a0(S* self, void* p)
{
    FUN_141b41d70(self, p);
    self->p8 = *(void**)((char*)p + 8);
    return self;
}
}   // namespace f4m_1400d20a0

// @f4 0x1400d20d0
namespace f4m_1400d20d0 {
void FUN_141b41ca0(void* apThis);

void* FUN_1400d20d0(void* apThis)
{
	FUN_141b41ca0(apThis);
	return apThis;
}
}   // namespace f4m_1400d20d0

// @f4 0x1400d20f0
namespace f4m_1400d20f0 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_141b41d70(NiObject* object1, NiObject* object2);

NiObject* FUN_1400d20f0(NiObject* object1, NiObject* object2, NiObject* object3)
{
    FUN_141b41d70(object1, object2);
    FUN_141b41d70(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8), object3);
    return object1;
}
}   // namespace f4m_1400d20f0

// @f4 0x1400d2120
namespace f4m_1400d2120 {
void FUN_141b41ca0(void*);

void* FUN_1400d2120(char* self)
{
    FUN_141b41ca0(self);
    FUN_141b41ca0(self + 8);
    return self;
}
}   // namespace f4m_1400d2120

// @f4 0x1400d2280
namespace f4m_1400d2280 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

struct ScratchAllocator
{
    void* dispatch;
    void* slab;
    int32_t maximumInlineSize;
    uintptr_t cursor;
    uintptr_t limit;
};

void* FUN_141506f20(ScratchAllocator* allocator, int32_t bytes);

inline void* AllocateScratch(uint32_t count)
{
    ScratchAllocator* allocator = static_cast<ScratchAllocator*>(TlsGetValue(DAT_145b02960));
    const int32_t bytes = (count * sizeof(uint32_t) + 127u) & ~127u;
    const uintptr_t cursor = allocator->cursor;
    const uintptr_t next = cursor + bytes;
    if (bytes > allocator->maximumInlineSize || next > allocator->limit)
        return FUN_141506f20(allocator, bytes);
    allocator->cursor = next;
    return reinterpret_cast<void*>(cursor);
}

struct ScratchArray
{
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
    void* allocation;
    uint32_t initialCapacity;
};

ScratchArray* FUN_1400d2280(ScratchArray* array, int32_t capacity)
{
    const int32_t externalStorage = INT32_MIN;
    array->capacityAndFlags = externalStorage;
    array->initialCapacity = capacity;
    array->data = 0;
    array->size = 0;

    void* storage = capacity ? AllocateScratch(capacity) : 0;
    array->data = storage;
    array->allocation = storage;
    array->capacityAndFlags = capacity | externalStorage;
    return array;
}
}   // namespace f4m_1400d2280

// @f4 0x1400d23e0
namespace f4m_1400d23e0 {
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 DAT_145c08da0;  // origin point (0, 0, 0)

// Five points followed by a distance that starts out as the largest float.
struct PointSetWithDistance
{
    NiPoint3 points[5];
    float distance;
};

// Constructor: resets every point to the origin and the distance to FLT_MAX.
PointSetWithDistance* FUN_1400d23e0(PointSetWithDistance* self)
{
    for (int i = 0; i < 5; ++i)
        self->points[i] = DAT_145c08da0;
    self->distance = 3.402823466e+38F;
    return self;
}
}   // namespace f4m_1400d23e0

// @f4 0x1400d24b0
namespace f4m_1400d24b0 {
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



Object* FUN_1400d24b0(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg2->u0;
	apThis->u10 = apArg2->u4;
	apThis->u14 = apArg2->u8;
	return apThis;
}
}   // namespace f4m_1400d24b0

// @f4 0x1400d24e0
namespace f4m_1400d24e0 {
// src: PDB 1.10.155
enum SPLINE_TYPE {
    SPLINE_TYPE_BEZIER = 0,
    SPLINE_TYPE_HERMITE = 1,
    SPLINE_TYPE_CATMULLROM = 2,
    SPLINE_TYPE_BSPLINE = 3,
    SPLINE_TYPE_COUNT = 4
};

// src: D3DX9 math library: the game's matrix type.
struct D3DXMATRIX {
    float m[4][4];
};

// src: PDB 1.10.155  BSTArray<T, Allocator> is the heap block and the element count.
template <class T, class Allocator>
struct __declspec(align(8)) BSTArray {
    Allocator allocator;
    BSTArrayBase elements;
};

// src: PC_PDB_2019 0x1400d24e0
class BSSpline {
public:
    BSSpline(SPLINE_TYPE splineType);

    BSTArray<NiPoint3, BSTArrayHeapAllocator> ControlPoints;
    SPLINE_TYPE eSplineType;
    D3DXMATRIX fBasisMatrix;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

extern __declspec(align(16)) D3DXMATRIX DAT_1436d2990;  // MatBezier
extern __declspec(align(16)) D3DXMATRIX DAT_1436d29d0;  // MatHermite
extern __declspec(align(16)) D3DXMATRIX DAT_1436d2a10;  // MatCatMullRom
extern __declspec(align(16)) D3DXMATRIX DAT_1436d2a50;  // MatBSpline

BSSpline::BSSpline(SPLINE_TYPE splineType)
{
    FUN_141b10fd0(&ControlPoints.allocator);
    FUN_141b10d00(&ControlPoints.elements);
    eSplineType = splineType;
    switch (splineType) {
    case SPLINE_TYPE_BEZIER:
        memcpy(&fBasisMatrix, &DAT_1436d2990, sizeof(D3DXMATRIX));
        break;
    case SPLINE_TYPE_HERMITE:
        memcpy(&fBasisMatrix, &DAT_1436d29d0, sizeof(D3DXMATRIX));
        break;
    case SPLINE_TYPE_CATMULLROM:
        memcpy(&fBasisMatrix, &DAT_1436d2a10, sizeof(D3DXMATRIX));
        break;
    case SPLINE_TYPE_BSPLINE:
        memcpy(&fBasisMatrix, &DAT_1436d2a50, sizeof(D3DXMATRIX));
        break;
    default:
        memcpy(&fBasisMatrix, &DAT_1436d2a10, sizeof(D3DXMATRIX));
        break;
    }
}
}   // namespace f4m_1400d24e0

// @f4 0x1400d2640
namespace f4m_1400d2640 {
extern "C" void FUN_140044040(BSTArrayHeapAllocator* allocator, const char* text, uint32_t flags);

// src: reasoned name from the zero initialization and nonempty string check.
BSTArrayHeapAllocator* InitializeAllocatorFromString(BSTArrayHeapAllocator* allocator, const char* text)
{
    allocator->data = 0;
    allocator->capacity = 0;
    if (text && *text)
        FUN_140044040(allocator, text, 0);
    return allocator;
}
}   // namespace f4m_1400d2640

// @f4 0x1400d2870
namespace f4m_1400d2870 {
void FUN_141b41ca0(void*);

struct S { uint32_t f0; char pad[4]; char arr[8]; uint32_t f10; };

void* FUN_1400d2870(S* self)
{
    self->f0 = 0;
    FUN_141b41ca0((char*)self + 8);
    self->f10 = 0;
    return self;
}
}   // namespace f4m_1400d2870

// @f4 0x1400d28d0
namespace f4m_1400d28d0 {
struct BhkNPCollisionObject;  // bhkNPCollisionObject
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<bhkNPCollisionObject*, BSScrapArrayAllocator>
struct BhkNPCollisionObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1400d28d0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BhkNPCollisionObjectPtrArrayScrap::FUN_1400d28d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1400d28d0

// @f4 0x1400d2900
namespace f4m_1400d2900 {
struct IKeywordFormBase;  // IKeywordFormBase
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<IKeywordFormBase*, BSScrapArrayAllocator>
struct IKeywordFormBasePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1400d2900();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void IKeywordFormBasePtrArrayScrap::FUN_1400d2900()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1400d2900

// @f4 0x1400d2930
namespace f4m_1400d2930 {
struct SubgraphIdentifier;  // SubgraphIdentifier
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>
struct SubgraphIdentifierArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1400d2930();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void SubgraphIdentifierArrayScrap::FUN_1400d2930()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1400d2930

// @f4 0x1400d2960
namespace f4m_1400d2960 {
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b114b0(uint64_t);

void FUN_1400d2960(int64_t argument1)
{
  int64_t *value1;
  uint64_t value2;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = (int64_t *)(*(int64_t *)(argument1 + 8) + 0x108);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*value1 != 0) {
          *value1 = 0;
        }
        value1 = value1 + 0x23;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b114b0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace f4m_1400d2960

// @f4 0x1400d29c0
namespace f4m_1400d29c0 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<bool, BSScrapArrayAllocator>
struct BoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1400d29c0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BoolArrayScrap::FUN_1400d29c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1400d29c0

// @f4 0x1400d29f0
namespace f4m_1400d29f0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1400d29f0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1400d29f0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1400d29f0

// @f4 0x1400d2a90
namespace f4m_1400d2a90 {
struct CellGrassData;  // CellGrassData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CellGrassData*, BSTArrayHeapAllocator>
struct CellGrassDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400d2a90();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CellGrassDataPtrArray::FUN_1400d2a90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400d2a90

// @f4 0x1400d2ad0
namespace f4m_1400d2ad0 {
extern "C" void FUN_141b11be0(void*);
extern "C" void FUN_141b10fc0(void*);
struct S { uint32_t flags; char pad4[4]; void* field08; char pad10[32]; uint32_t count; };
void FUN_1400d2ad0(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        FUN_141b11be0(self);
        self->count = 0;
    }
    return FUN_141b10fc0(&self->count);
}
}   // namespace f4m_1400d2ad0

// @f4 0x1400d2b10
namespace f4m_1400d2b10 {
struct DismemberedLimb;  // DismemberedLimb
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<DismemberedLimb*, BSTArrayHeapAllocator>
struct DismemberedLimbPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400d2b10();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DismemberedLimbPtrArray::FUN_1400d2b10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400d2b10

// @f4 0x1400d2b50
namespace f4m_1400d2b50 {
struct ScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArrayStorage {
    ScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

void FUN_141b114b0(ScrapArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* elements);

// src: reasoned name from releasing the scrap allocation and destroying the array base.
void DestroyScrapArrayStorage_1400d2b50(ScrapArrayStorage* array)
{
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->elements.size = 0;
    }
    FUN_141b10fc0(&array->elements);
}
}   // namespace f4m_1400d2b50

// @f4 0x1400d2b80
namespace f4m_1400d2b80 {
struct ScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArrayStorage {
    ScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

void FUN_141b114b0(ScrapArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* elements);

// src: reasoned name from releasing the scrap allocation and destroying the array base.
void DestroyScrapArrayStorage_1400d2b80(ScrapArrayStorage* array)
{
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->elements.size = 0;
    }
    FUN_141b10fc0(&array->elements);
}
}   // namespace f4m_1400d2b80

// @f4 0x1400d2bb0
namespace f4m_1400d2bb0 {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400d2bb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::FUN_1400d2bb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400d2bb0

// @f4 0x1400d2bf0
namespace f4m_1400d2bf0 {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400d2bf0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BreakableFXManager_ActiveFXArray::FUN_1400d2bf0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400d2bf0

// @f4 0x1400d2c30
namespace f4m_1400d2c30 {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400d2c30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSRefAliasInstanceDataArray::FUN_1400d2c30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400d2c30

// @f4 0x1400d2c70
namespace f4m_1400d2c70 {
struct FACTION_RANK;  // FACTION_RANK
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<FACTION_RANK, BSTArrayHeapAllocator>
struct FACTION_RANKArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400d2c70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void FACTION_RANKArray::FUN_1400d2c70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400d2c70

// @f4 0x1400d2cb0
namespace f4m_1400d2cb0 {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400d2cb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ExtraGuardedRefData_GuardInfoArray::FUN_1400d2cb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400d2cb0

// @f4 0x1400d2cf0
namespace f4m_1400d2cf0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_1400d2cf0(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_1400d2cf0

// @f4 0x1400d2d30
namespace f4m_1400d2d30 {
extern "C" void FUN_141b11be0(void*);
extern "C" void FUN_141b10fc0(void*);
struct S { uint32_t flags; char pad4[4]; void* field08; char pad10[8]; uint32_t count; };
void FUN_1400d2d30(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        FUN_141b11be0(self);
        self->count = 0;
    }
    return FUN_141b10fc0(&self->count);
}
}   // namespace f4m_1400d2d30

// @f4 0x1400d2d70
namespace f4m_1400d2d70 {
struct MarkerUsedData;  // MarkerUsedData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400d2d70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void MarkerUsedDataArray::FUN_1400d2d70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400d2d70

// @f4 0x1400d2db0
namespace f4m_1400d2db0 {
extern "C" void FUN_141b11be0(void*);
extern "C" void FUN_141b10fc0(void*);
struct S { uint32_t flags; char pad4[4]; void* field08; char pad10[8]; uint32_t count; };
void FUN_1400d2db0(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        FUN_141b11be0(self);
        self->count = 0;
    }
    return FUN_141b10fc0(&self->count);
}
}   // namespace f4m_1400d2db0

// @f4 0x1400d2df0
namespace f4m_1400d2df0 {
extern "C" void FUN_141b11be0(void*);
extern "C" void FUN_141b10fc0(void*);
struct S { uint32_t flags; char pad4[4]; void* field08; char pad10[8]; uint32_t count; };
void FUN_1400d2df0(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        FUN_141b11be0(self);
        self->count = 0;
    }
    return FUN_141b10fc0(&self->count);
}
}   // namespace f4m_1400d2df0

// @f4 0x1400d2e30
namespace f4m_1400d2e30 {
struct ScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArrayStorage {
    ScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

void FUN_141b114b0(ScrapArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* elements);

// src: reasoned name from releasing the scrap allocation and destroying the array base.
void DestroyScrapArrayStorage_1400d2e30(ScrapArrayStorage* array)
{
    if (array->allocator.data) {
        FUN_141b114b0(&array->allocator);
        array->elements.size = 0;
    }
    FUN_141b10fc0(&array->elements);
}
}   // namespace f4m_1400d2e30

// @f4 0x1400d2e60
namespace f4m_1400d2e60 {
struct Entry_1400d2e60
{
    char pad00[0x108];
    void* object;                   // 0x108
    char pad110[8];
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct Owner_1400d2e60
{
    void* unknown00;                // 0x00
    Entry_1400d2e60* data;          // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    BSTArrayBase_FUN_141b10fc0 base;    // 0x18
};

void FUN_141b114b0(Owner_1400d2e60* owner) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

void FUN_1400d2e60(Owner_1400d2e60* owner)
{
    Entry_1400d2e60* entry = owner->data;
    if (entry)
    {
        uint32_t count = owner->base.size;
        for (uint32_t i = 0; i < count; ++i)
        {
            if (entry[i].object)
                entry[i].object = 0;
        }
        FUN_141b114b0(owner);
        owner->base.size = 0;
    }
    FUN_141b10fc0(&owner->base);
}
}   // namespace f4m_1400d2e60

// @f4 0x1400d2ec0
namespace f4m_1400d2ec0 {
// src: PC_PDB_2019 0x1400d2ec0
// BSTArray<BSTSmallArray<SubgraphHandle,2>, BSTArrayHeapAllocator>::~BSTArray() (Shared/ExtraData/ExtraDataObjects.cpp):
// destroys the inner arrays, frees the heap block, then the BSTArrayBase and BSTArrayHeapAllocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    FUN_141b11250(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    uint64_t uiHandle;
};

template class BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>;
}   // namespace f4m_1400d2ec0

// @f4 0x1400d2f60
namespace f4m_1400d2f60 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem {
    virtual ~RefCountedItem();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_1400d2f60(RefCountedItemArray* array)
{
    RefCountedItem** items = static_cast<RefCountedItem**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_1400d2f60

// @f4 0x1400d2fe0
namespace f4m_1400d2fe0 {
struct AITimeStamp;  // AITimeStamp
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>
struct AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400d2fe0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void AITimeStampArray::FUN_1400d2fe0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1400d2fe0
