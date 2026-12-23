// src/f4staging/f4blk_140090000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>

// @f4 0x14009a080
namespace f4m_14009a080 {
extern "C" void* FUN_1400436a0(void*, uint8_t);
extern "C" void* FUN_141ca9d80(void*, uint32_t, uint32_t);
extern "C" float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
void FUN_14009a080(void* a1, float* out)
{
    void* p = FUN_1400436a0(a1, 0xaa);
    if (p) {
        void* q = *(void**)((char*)p + 0x20);
        if (q) {
            void* r = FUN_141ca9d80(q, 0, 0);
            if (r) {
                __m128 v = *(__m128*)r;
                _mm_store_ss(&out[0], v);
                _mm_store_ss(&out[1], _mm_shuffle_ps(v, v, 0x55));
                _mm_store_ss(&out[2], _mm_shuffle_ps(v, v, 0xaa));
                return;
            }
        }
    }
    out[0] = DAT_145c08da0;
    out[1] = DAT_145c08da4;
    out[2] = DAT_145c08da8;
}
}   // namespace f4m_14009a080

// @f4 0x14009a110
namespace f4m_14009a110 {
extern "C" void* FUN_1400436a0(void*, uint8_t);
extern "C" void* FUN_141ca9d80(void*, uint32_t, uint32_t);
extern "C" float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
void FUN_14009a110(void* a1, float* out)
{
    void* p = FUN_1400436a0(a1, 0xaa);
    if (p) {
        void* q = *(void**)((char*)p + 0x20);
        if (q) {
            void* r = FUN_141ca9d80(q, 0, 0);
            if (r) {
                __m128 v = *(__m128*)((char*)r + 0x10);
                _mm_store_ss(&out[0], v);
                _mm_store_ss(&out[1], _mm_shuffle_ps(v, v, 0x55));
                _mm_store_ss(&out[2], _mm_shuffle_ps(v, v, 0xaa));
                return;
            }
        }
    }
    out[0] = DAT_145c08da0;
    out[1] = DAT_145c08da4;
    out[2] = DAT_145c08da8;
}
}   // namespace f4m_14009a110

// @f4 0x14009a1a0
#pragma push_macro("F4_UPDATE_INIT")
namespace f4m_14009a1a0 {
// src: PC_PDB_2019 0x14009a1a0
// ExtraDataList::GetWaterCurrentActionArray

struct BSExtraData;
struct ExtraWaterData;
struct MemoryManager;

namespace BSCurrent {
class ActionArray {
public:
    ActionArray(unsigned int auiCreateSize);
    void* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiEffectiveSize;
    unsigned int uiCount;
};
}

struct ExtraDataList {
    BSCurrent::ActionArray* GetWaterCurrentActionArray(bool abCreate, unsigned int auiCreateSize);
};

struct ExtraWaterData {
    char pad[0x20];
    BSCurrent::ActionArray* pActionArray;
};

// Callees, by placeholder address (their real names are bound in the shared map).
BSExtraData* FUN_1400436a0(ExtraDataList* self, unsigned char type);
BSExtraData* FUN_140042fa0(ExtraDataList* self, BSExtraData* extra);
ExtraWaterData* FUN_1400c3e40(void* memory, void* arg);
void FUN_141b0f450(char* initState, int* fence);
void* FUN_141b0efd0(MemoryManager* self, unsigned __int64 size, unsigned int tag, bool clear);
BSCurrent::ActionArray* FUN_141ca9780(void* memory, unsigned int size);

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

#define F4_UPDATE_INIT() do { if (DAT_1438cce00 != 2u) FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), reinterpret_cast<int*>(&DAT_1438cce00)); } while (0)

BSCurrent::ActionArray* ExtraDataList::GetWaterCurrentActionArray(bool abCreate, unsigned int auiCreateSize)
{
    ExtraWaterData* water = reinterpret_cast<ExtraWaterData*>(FUN_1400436a0(this, 0xaau));

    if (abCreate && !water)
    {
        F4_UPDATE_INIT();
        void* mem = FUN_141b0efd0(&DAT_1438cc980, sizeof(ExtraWaterData), 0u, false);
        water = mem ? FUN_1400c3e40(mem, 0) : 0;
        FUN_140042fa0(this, reinterpret_cast<BSExtraData*>(water));
    }

    if (water)
    {
        if (!water->pActionArray && abCreate)
        {
            F4_UPDATE_INIT();
            void* mem = FUN_141b0efd0(&DAT_1438cc980, sizeof(BSCurrent::ActionArray), 0u, false);
            water->pActionArray = mem ? FUN_141ca9780(mem, auiCreateSize) : 0;
        }
    }
    return water ? water->pActionArray : 0;
}
}   // namespace f4m_14009a1a0
#pragma pop_macro("F4_UPDATE_INIT")

// @f4 0x14009a2b0
namespace f4m_14009a2b0 {
extern "C" void* FUN_1400436a0(void*, uint8_t);
extern "C" void FUN_141ca9a00(void*);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, int);

void FUN_14009a2b0(void* a1)
{
    void* p = FUN_1400436a0(a1, 0xaa);
    if (!p) return;
    void* q = *(void**)((char*)p + 0x20);
    if (q) {
        FUN_141ca9a00(q);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, q, 0);
    }
    *(void**)((char*)p + 0x20) = nullptr;
}
}   // namespace f4m_14009a2b0

// @f4 0x14009a4d0
namespace f4m_14009a4d0 {
extern "C" void* FUN_1400436a0(void*, uint8_t);
extern "C" float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
void FUN_14009a4d0(void* a1, float* out)
{
    void* p = FUN_1400436a0(a1, 0xab);
    if (p) {
        out[0] = *(float*)((char*)p + 0x64);
        out[1] = *(float*)((char*)p + 0x68);
        out[2] = *(float*)((char*)p + 0x6c);
    } else {
        out[0] = DAT_145c08da0;
        out[1] = DAT_145c08da4;
        out[2] = DAT_145c08da8;
    }
}
}   // namespace f4m_14009a4d0

// @f4 0x14009a530
namespace f4m_14009a530 {
struct Point
{
    float x;
    float y;
    float z;
};

struct ExtraDataList;
struct ExtraPosition
{
    uint8_t recordData[0x58];
    Point position;
};

ExtraPosition* FUN_1400436a0(ExtraDataList* list, uint8_t type);
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_14009a530(ExtraDataList* list, Point& position)
{
    ExtraPosition* extra = FUN_1400436a0(list, 0xab);
    if (extra)
    {
        position = extra->position;
    }
    else
    {
        position.x = DAT_145c08da0;
        position.y = DAT_145c08da4;
        position.z = DAT_145c08da8;
    }
}
}   // namespace f4m_14009a530

// @f4 0x14009a590
namespace f4m_14009a590 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

static __forceinline void* MemoryManagerAllocate(size_t size) throw()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

template <int A, int B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H> class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; return *this; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& aRhs) throw();

    const char* data;
};

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& a) { x = a.x; y = a.y; z = a.z; return *this; }
};

class BSExtraData
{
public:
    void* vfptr;
    BSExtraData* next;
    uint32_t pad10;
    uint32_t pad14;
};

class ExtraGroupConstraint : public BSExtraData
{
public:
    ExtraGroupConstraint(int aiConstraintType, ObjectRefHandle ahEntityB, const BSFixedString& arAttachNodeNameA,
                         const BSFixedString& arAttachNodeNameB, const NiPoint3& arConstraintOffsetA,
                         const NiPoint3& arConstraintOffsetB, unsigned int auiOriginalCollisionGroupB,
                         float afDynamicMassScaleB) throw();
    static void* operator new(size_t size) throw() { return MemoryManagerAllocate(size); }

    int iConstraintType;
    ObjectRefHandle hEntityB;
    BSFixedString AttachNodeNameA;
    BSFixedString AttachNodeNameB;
    NiPoint3 ConstraintOffsetA;
    NiPoint3 ConstraintOffsetB;
    unsigned int uiOriginalCollisionGroupB;
    float fDynamicMassScaleB;
};

class ExtraDataList;
extern BSExtraData* FUN_1400436a0(ExtraDataList const* self, unsigned char acType) throw();  // ExtraDataList::GetExtraData

class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    void AddGroupConstraint(int aiConstraintType, ObjectRefHandle ahEntityB, const BSFixedString& arAttachNodeNameA,
                            const BSFixedString& arAttachNodeNameB, const NiPoint3& arConstraintOffsetA,
                            const NiPoint3& arConstraintOffsetB, unsigned int auiOriginalCollisionGroupB,
                            float afDynamicMassScaleB);
};

// src: PC_PDB_2019 0x14009a590
void ExtraDataList::AddGroupConstraint(int aiConstraintType, ObjectRefHandle ahEntityB,
                                       const BSFixedString& arAttachNodeNameA, const BSFixedString& arAttachNodeNameB,
                                       const NiPoint3& arConstraintOffsetA, const NiPoint3& arConstraintOffsetB,
                                       unsigned int auiOriginalCollisionGroupB, float afDynamicMassScaleB)
{
    ScopedMemoryContext scope(0x5e);
    ExtraGroupConstraint* pextra = static_cast<ExtraGroupConstraint*>(FUN_1400436a0(this, 0xae));
    if (!pextra) {
        AddExtra(new ExtraGroupConstraint(aiConstraintType, ahEntityB, arAttachNodeNameA, arAttachNodeNameB,
                                          arConstraintOffsetA, arConstraintOffsetB, auiOriginalCollisionGroupB,
                                          afDynamicMassScaleB));
    } else {
        pextra->iConstraintType = aiConstraintType;
        pextra->hEntityB = ahEntityB;
        pextra->AttachNodeNameA = arAttachNodeNameA;
        pextra->AttachNodeNameB = arAttachNodeNameB;
        pextra->ConstraintOffsetA = arConstraintOffsetA;
        pextra->ConstraintOffsetB = arConstraintOffsetB;
        pextra->uiOriginalCollisionGroupB = auiOriginalCollisionGroupB;
        pextra->fDynamicMassScaleB = afDynamicMassScaleB;
    }
}
}   // namespace f4m_14009a590

// @f4 0x14009a740
namespace f4m_14009a740 {
// src: PC_PDB_2019 0x14009a740

struct BSExtraData {
    char          pad0[0x18];
    float         slack;          // +0x18
    float         thickness;      // +0x1c
    unsigned int  halfX;          // +0x20
    unsigned int  halfY;          // +0x24
    unsigned int  halfZ;          // +0x28
    bool          detached;       // +0x2c
};

struct ExtraDataList {
    char          pad0[8];
    void*         BaseExtraList;
    char          pad1[0x18];
    BSExtraData*  GetByType(unsigned char type);

    bool GetBendableSplineInfo(float* apfThickness, float* apfSlack, NiPoint3* apHalfExtents, bool* apDetachedEnd) const;
};

extern "C" {
    extern const float DAT_142c52e94;
    extern const unsigned int DAT_145c08da0;
}

bool ExtraDataList::GetBendableSplineInfo(float* apfThickness, float* apfSlack, NiPoint3* apHalfExtents, bool* apDetachedEnd) const
{
    BSExtraData* extra = const_cast<ExtraDataList*>(this)->GetByType(0xb4);

    if (apfThickness) {
        float t;
        if (extra)
            t = extra->thickness;
        else
            t = DAT_142c52e94;
        *apfThickness = t;
    }

    if (apfSlack) {
        float s;
        if (extra)
            s = extra->slack;
        else
            s = 0.0f;
        *apfSlack = s;
    }

    if (apHalfExtents) {
        const unsigned int* src;
        if (extra)
            src = &extra->halfX;
        else
            src = &DAT_145c08da0;
        memcpy(apHalfExtents, src, 12);
    }

    if (apDetachedEnd)
        *apDetachedEnd = extra ? extra->detached : false;

    return extra != 0;
}
}   // namespace f4m_14009a740

// @f4 0x14009a9c0
namespace f4m_14009a9c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    unsigned char m2c; // +0x2c
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    unsigned char m2c; // +0x2c
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140042fa0(void*, Object3*);
Object2* FUN_1400436a0(void*, unsigned char);
int FUN_140043ea0(void*, unsigned char);
Object3* FUN_1400c4bf0(void*);
unsigned char FUN_1400c4eb0(Object2*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);

void FUN_14009a9c0(void* apThis, Object* arSource)
{
    Object2* result = (Object2*)(FUN_1400436a0(arSource->m100, 0xb4));
    if (result != 0)
    {
        unsigned char result2 = FUN_1400c4eb0(result);
        if (result2 == 0)
        {
            Object2* result3 = (Object2*)(FUN_1400436a0(apThis, 0xb4));
            Object3* value10 = (Object3*)result3;
            if (result3 == 0)
            {
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                void* result5 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x30, 0, 0);
                Object3* value8;
                if (result5 != 0)
                {
                    Object3* result6 = (Object3*)FUN_1400c4bf0(result5);
                    value8 = result6;
                }
                else
                {
                    value8 = 0;
                }
                FUN_140042fa0(apThis, value8);
                value10 = value8;
            }
            value10->m18 = result->m18;
            value10->m1c = result->m1c;
            value10->m20 = result->m20;
            value10->m24 = result->m24;
            value10->m28 = result->m28;
            value10->m2c = result->m2c;
            return;
        }
    }
    FUN_140043ea0(apThis, 0xb4);
}
}   // namespace f4m_14009a9c0

// @f4 0x14009aac0
namespace f4m_14009aac0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

enum EXTRA_DATA_TYPE {
    kExtraData_MaterialSwap = 0xB9
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class BGSMaterialSwap;

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraMaterialSwap : public BSExtraData {
public:
    ExtraMaterialSwap() : BSExtraData(kExtraData_MaterialSwap), pSwap(nullptr) {}
    virtual ~ExtraMaterialSwap();

    BGSMaterialSwap* pSwap;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetMaterialSwap(BGSMaterialSwap* apSwap);
};

// src: PC_PDB_2019 0x14009aac0
void ExtraDataList::SetMaterialSwap(BGSMaterialSwap* apSwap)
{
    if (apSwap) {
        ExtraMaterialSwap* pExtra = static_cast<ExtraMaterialSwap*>(FUN_1400436a0(this, kExtraData_MaterialSwap));
        if (!pExtra) {
            pExtra = new ExtraMaterialSwap();
            AddExtra(pExtra);
        }
        pExtra->pSwap = apSwap;
    } else {
        RemoveExtra(kExtraData_MaterialSwap);
    }
}
}   // namespace f4m_14009aac0

// @f4 0x14009ab80
namespace f4m_14009ab80 {
extern "C" void* FUN_1400436a0(void* a, uint8_t tag);
void* FUN_14009ab80(void* a)
{
    void* r = FUN_1400436a0(a, 0xb9);
    if (r) return *(void**)((char*)r + 0x18);
    return nullptr;
}
}   // namespace f4m_14009ab80

// @f4 0x14009abb0
namespace f4m_14009abb0 {
struct MemoryManager;
struct BSExtraData;
struct BSInputEnableLayer;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
struct BSTSmartPointer
{
    T* pObject;


};

typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> InputEnableLayerPtr;

// Extra-data record of type 0xBD holding the input enable layer.
struct ExtraInputEnableLayer
{
    void* vtable;
    BSExtraData* pNext;
    uint8_t ucType;
    InputEnableLayerPtr spLayer;
};

extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
ExtraInputEnableLayer* FUN_1400c5f20(void* memory);
InputEnableLayerPtr& FUN_1400aca50(InputEnableLayerPtr* self, const InputEnableLayerPtr& other);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct ExtraDataList
{
    void SetInputEnableLayer(const InputEnableLayerPtr& apLayer);
};

ExtraInputEnableLayer* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140043ea0(ExtraDataList* list, uint8_t type);
void FUN_140042fa0(ExtraDataList* list, ExtraInputEnableLayer* extra);

// src: PC_PDB_2019 0x14009abb0
void ExtraDataList::SetInputEnableLayer(const InputEnableLayerPtr& apLayer)
{
    AllocationContextScope context;
    context.Enter(0x5e);
    if (apLayer.pObject)
    {
        ExtraInputEnableLayer* extra = FUN_1400436a0(this, 0xbd);
        if (!extra)
        {
            void* memory = AllocateExtra(0x20);
            extra = memory ? FUN_1400c5f20(memory) : 0;
            FUN_140042fa0(this, extra);
        }
        FUN_1400aca50(&extra->spLayer, apLayer);
    }
    else
    {
        FUN_140043ea0(this, 0xbd);
    }
    context.Leave();
}
}   // namespace f4m_14009abb0

// @f4 0x14009add0
namespace f4m_14009add0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_14009add0
{
    explicit ScopedMemoryContext_14009add0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14009add0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct BSExtraData
{
    char pad00[0x18];
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
};

class ExtraDirectAtTarget : public BSExtraData
{
public:
    ExtraDirectAtTarget() throw();
    char pad18[8];
};

extern uint32_t DAT_1438cce04;

void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();
void FUN_140043ea0(ExtraDataList* list, uint8_t type) throw();

struct ExtraTarget_14009add0 : public BSExtraData
{
    uint32_t value;                   // 0x18
};

void FUN_14009add0(ExtraDataList* list, uint32_t* id)
{
    ScopedMemoryContext_14009add0 scope(0x5e);
    if (*id != DAT_1438cce04)
    {
        BSExtraData* extra = list->GetByType(0xc3);
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
            extra = memory ? new (memory) ExtraDirectAtTarget() : 0;
            FUN_140042fa0(list, extra);
        }
        ((ExtraTarget_14009add0*)extra)->value = *id;
    }
    else
    {
        FUN_140043ea0(list, 0xc3);
    }
}
}   // namespace f4m_14009add0

// @f4 0x14009aec0
namespace f4m_14009aec0 {
extern "C" { void* FUN_1400436a0(void* a, uint8_t id); extern int32_t DAT_1438cce04; }
void FUN_14009aec0(void* unused, int32_t* out)
{
    void* p = FUN_1400436a0(unused, 0xc3);
    *out = p ? *(int32_t*)((char*)p + 0x18) : DAT_1438cce04;
}
}   // namespace f4m_14009aec0

// @f4 0x14009af00
namespace f4m_14009af00 {
extern "C" { void* FUN_1400436a0(void* a, uint8_t id); extern float DAT_142c48d60; }
float FUN_14009af00(void* unused)
{
    void* p = FUN_1400436a0(unused, 0xbe);
    return p ? *(float*)((char*)p + 0x18) : DAT_142c48d60;
}
}   // namespace f4m_14009af00

// @f4 0x14009af30
namespace f4m_14009af30 {
extern "C" { void* FUN_1400436a0(void* a, uint8_t id); extern float DAT_142c48d60; }
float FUN_14009af30(void* unused)
{
    void* p = FUN_1400436a0(unused, 0xbe);
    return p ? *(float*)((char*)p + 0x1c) : DAT_142c48d60;
}
}   // namespace f4m_14009af30
