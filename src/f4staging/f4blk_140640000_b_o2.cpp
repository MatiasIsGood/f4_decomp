// src/f4staging/f4blk_140640000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14064b040
namespace f4m_14064b040 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140649190(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14064b040(void* object, uint32_t flags)
{
    FUN_140649190(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14064b040

// @f4 0x14064b0a0
namespace f4m_14064b0a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141ccc7d0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14064b0a0(void* object, uint32_t flags)
{
    FUN_141ccc7d0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14064b0a0

// @f4 0x14064b100
namespace f4m_14064b100 {
class BSCullingGroup {
public:
    struct CullerArenaAlloc;
};

struct CullState {
    bool planes[5];

    CullState()
    {
        planes[0] = false;
        planes[1] = false;
        planes[2] = false;
        planes[3] = false;
        planes[4] = false;
    }
};

class BSCuller {
    unsigned char frustumState[0x3060];
    CullState states[512];
    void* visibleSet;
    BSCullingGroup* cullingGroup;

public:
    BSCuller() : visibleSet(nullptr), cullingGroup(nullptr) {}
};

template <class T, class Allocator, unsigned PageSize> class BSTObjectArena {
    void* Reserve();

public:
    T* Allocate();
};

// src: PC_PDB_2019 0x14064b100
template <> BSCuller* BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Allocate()
{
    void* storage = Reserve();
    return storage ? new (storage) BSCuller : nullptr;
}
}   // namespace f4m_14064b100

// @f4 0x14064b160
namespace f4m_14064b160 {
namespace BSCullingGroup {
    // The page allocator of the culling group's arenas.  src: PC_PDB_2019 (class name)
    struct CullerArenaAlloc {
        // BSCullingGroup::CullerArenaAlloc::Deallocate  // src: PC_PDB_2019 (static member)
        static void Deallocate(void* block);
    };
}

namespace CullingJob {
    // One group of objects a culling job tests (0x40 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
    struct SubGroup {
        // CullingJob::SubGroup::~SubGroup  // src: PC_PDB_2019
        ~SubGroup();
        uint8_t pad00[0x40];
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x14064b160
template <>
void BSTObjectArena<CullingJob::SubGroup, BSCullingGroup::CullerArenaAlloc, 16>::Clear(bool freePages)
{
    while (size) {
        front->~SubGroup();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<CullingJob::SubGroup*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_14064b160

// @f4 0x14064b2a0
namespace f4m_14064b2a0 {
namespace BSCullingGroup {
    // The page allocator of the culling group's arenas.  src: PC_PDB_2019 (class name)
    struct CullerArenaAlloc {
        // BSCullingGroup::CullerArenaAlloc::Deallocate  // src: PC_PDB_2019 (static member)
        static void Deallocate(void* block);
    };
}

// A culler: tests objects against the view (0x3a70 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
class BSCuller {
public:
    // BSCuller::~BSCuller  // src: PC_PDB_2019
    ~BSCuller();
    uint8_t pad0000[0x3a70];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x14064b2a0
template <>
void BSTObjectArena<BSCuller, BSCullingGroup::CullerArenaAlloc, 1>::Clear(bool freePages)
{
    while (size) {
        front->~BSCuller();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSCuller*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_14064b2a0

// @f4 0x14064b3e0
namespace f4m_14064b3e0 {
extern "C" void FUN_141ccc7d0(void* self);
extern "C" void FUN_14064b590(void* self, uint8_t flag);

struct FUN_14064b3e0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" void FUN_14064b3e0(FUN_14064b3e0_Struct* self, uint8_t flag)
{
    FUN_141ccc7d0(reinterpret_cast<void*>(self->unk28));
    uint64_t base = self->unk00;
    self->unk28 += 0x40;
    if (self->unk28 >= base + 0x400) {
        FUN_14064b590(self, flag);
    }
    --self->unk30;
}
}   // namespace f4m_14064b3e0

// @f4 0x14064b430
namespace f4m_14064b430 {
void FUN_141ccb900(void* p) throw();

struct Pool_14064b430 {
    char* base;
    char pad[0x20];
    char* cur;
    int32_t count;
    void FUN_14064b600(bool flag) throw();
    void FUN_14064b430(bool flag) throw();
};

void Pool_14064b430::FUN_14064b430(bool flag) throw() {
    FUN_141ccb900(cur);
    cur += 0x3a70;
    if (cur >= base + 0x3a70) {
        FUN_14064b600(flag);
    }
    --count;
}
}   // namespace f4m_14064b430

// @f4 0x14064b590
namespace f4m_14064b590 {
extern "C" void FUN_141ccdaa0();

struct Node_14064b590 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct List_14064b590 {
    Node_14064b590* head;
    Node_14064b590* unk08;
    Node_14064b590* unk10;
    Node_14064b590* unk18;
    Node_14064b590* unk20;
    Node_14064b590* unk28;
};

extern "C" void FUN_14064b590(List_14064b590* self, uint8_t flag)
{
    Node_14064b590* head = self->head;
    Node_14064b590* saved = *reinterpret_cast<Node_14064b590**>(reinterpret_cast<uint8_t*>(head) + 0x400);

    if (head == self->unk10) {
        self->unk08 = reinterpret_cast<Node_14064b590*>(self);
        self->unk20 = nullptr;
        self->unk28 = nullptr;
        self->unk10 = nullptr;
    } else {
        self->unk28 = saved;
    }

    if (flag != 0) {
        FUN_141ccdaa0();
        self->head = saved;
        return;
    }

    Node_14064b590* unk18 = self->unk18;
    *reinterpret_cast<Node_14064b590**>(reinterpret_cast<uint8_t*>(head) + 0x400) = unk18;
    Node_14064b590* oldHead = self->head;
    self->head = saved;
    self->unk18 = oldHead;
}
}   // namespace f4m_14064b590

// @f4 0x14064b600
namespace f4m_14064b600 {
uint64_t FUN_141ccdaa0(uint64_t);

uint64_t FUN_14064b600(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(value131 + 0x3a70);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value131 != value231)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    } else {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value161;
    }
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        const uint64_t callResult571 = FUN_141ccdaa0(value131);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        result = callResult571;
    } else {
        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        *reinterpret_cast<uint64_t*>(value131 + 0x3a70) = value761;
        const uint64_t value871 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(arg1) = value161;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value871;
        result = value871;
    }
    return result;
}
}   // namespace f4m_14064b600

// @f4 0x14064b670
namespace f4m_14064b670 {
struct Pool_14064b670;

extern "C" void* FUN_141ccda80(unsigned int size);

struct Block_14064b670
{
    unsigned char data[0x3a70];
    Block_14064b670* next;
};

struct Pool_14064b670
{
    unsigned char pad_0[0x8];
    Block_14064b670** tail;
    Block_14064b670* current;
    Block_14064b670* recycled;
    unsigned char* cursor;
    Block_14064b670* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_14064b670(Pool_14064b670* pool)
{
    Block_14064b670* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x3a70)
    {
        Block_14064b670* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_14064b670*)FUN_141ccda80(0x3a78);
        }
        if (fresh != 0)
        {
            Block_14064b670** link = &fresh->next;
            *link = 0;
            Block_14064b670** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x3a70;
    return result;
}
}   // namespace f4m_14064b670

// @f4 0x14064b710
namespace f4m_14064b710 {
// Frustum plane: out-of-line default ctor FUN_141baac60.
class Plane_FUN_141baac60 {
public:
    Plane_FUN_141baac60() throw();
    float normal[3];
    float constant;
};

struct FrustumPlanes {
    Plane_FUN_141baac60 planes[6];
    uint32_t activePlanes;
    uint32_t planeMask;
};

struct Camera {
    char prefix[0x70];
    char world;
    char padding[0xef];
    char frustum;
};

struct Owner {
    char prefix[0x160];
    Camera* camera;
};

void FUN_141bab570(FrustumPlanes* planes, void* frustum, void* world) throw();
void FUN_141ccc7e0(Owner* owner, FrustumPlanes* planes) throw();

void FUN_14064b710(Owner* owner, Camera* camera) throw()
{
    owner->camera = camera;
    FrustumPlanes planes;
    planes.activePlanes = 0x3f;
    planes.planeMask = 0x3f;
    FUN_141bab570(&planes, &camera->frustum, &camera->world);
    FUN_141ccc7e0(owner, &planes);
}
}   // namespace f4m_14064b710

// @f4 0x14064b7d0
namespace f4m_14064b7d0 {
struct RecordState
{
    uint32_t values[28];
};

struct StateOwner
{
    void FUN_14064b7d0(const RecordState& source);

    RecordState& GetState()
    {
        return *reinterpret_cast<RecordState*>(reinterpret_cast<char*>(this) + 0xac);
    }
};

void StateOwner::FUN_14064b7d0(const RecordState& source)
{
    RecordState& destination = GetState();
    destination.values[0] = source.values[0];
    destination.values[1] = source.values[1];
    destination.values[2] = source.values[2];
    destination.values[3] = source.values[3];
    destination.values[4] = source.values[4];
    destination.values[5] = source.values[5];
    destination.values[6] = source.values[6];
    destination.values[7] = source.values[7];
    destination.values[8] = source.values[8];
    destination.values[9] = source.values[9];
    destination.values[10] = source.values[10];
    destination.values[11] = source.values[11];
    destination.values[12] = source.values[12];
    destination.values[13] = source.values[13];
    destination.values[14] = source.values[14];
    destination.values[15] = source.values[15];
    destination.values[16] = source.values[16];
    destination.values[17] = source.values[17];
    destination.values[18] = source.values[18];
    destination.values[19] = source.values[19];
    destination.values[20] = source.values[20];
    destination.values[21] = source.values[21];
    destination.values[22] = source.values[22];
    destination.values[23] = source.values[23];
    destination.values[24] = source.values[24];
    destination.values[25] = source.values[25];
    destination.values[26] = source.values[26];
    destination.values[27] = source.values[27];
}
}   // namespace f4m_14064b7d0

// @f4 0x14064b8d0
namespace f4m_14064b8d0 {
struct SourceData
{
    __m128 data0;
    __m128 data1;
    __m128 data2;
    __m128 data3;
};

struct TargetData
{
    uint8_t unknown000[0xed0];
    __m128 data0;
    __m128 data1;
    __m128 data2;
    __m128 data3;
};

void FUN_14064b8d0(TargetData* object, const SourceData* source)
{
    object->data0 = source->data0;
    object->data1 = source->data1;
    object->data2 = source->data2;
    object->data3 = source->data3;
}
}   // namespace f4m_14064b8d0

// @f4 0x14064b900
namespace f4m_14064b900 {
// A plane: its normal and its distance.  src: modding community (Buffout 4 PDB)
struct NiPlane {
    float normalX;
    float normalY;
    float normalZ;
    float constant;
};

// The planes of a view frustum.  src: modding community (Buffout 4 PDB)
class NiFrustumPlanes {
public:
    void SetPlane(uint32_t index, const NiPlane& plane);

    NiPlane planes[6];
};

// src: modding community (Buffout 4 PDB)
void NiFrustumPlanes::SetPlane(uint32_t index, const NiPlane& plane)
{
    planes[index].normalX = plane.normalX;
    planes[index].normalY = plane.normalY;
    planes[index].normalZ = plane.normalZ;
    planes[index].constant = plane.constant;
}
}   // namespace f4m_14064b900

// @f4 0x14064b930
namespace f4m_14064b930 {
struct Obj {
    char m_pad[0x11f];
    unsigned char m_value;
};

void FUN_14064b930(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_14064b930

// @f4 0x14064b940
namespace f4m_14064b940 {
struct RefCounted_14064b940
{
    virtual void Unk00();
    virtual void Release();

    long refCount;              
};

struct Holder_14064b940
{
    uint8_t unk000[0x320];
    RefCounted_14064b940* object;   
};

void FUN_14064b940(Holder_14064b940* holder, RefCounted_14064b940** source)
{
    RefCounted_14064b940* incoming = *source;
    RefCounted_14064b940* previous = holder->object;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release();
    }
}
}   // namespace f4m_14064b940

// @f4 0x14064b980
namespace f4m_14064b980 {
// BSCullingGroup::StartAdding  // src: PDB 1.10.155

struct BSCuller;
struct BSCullingGroup;

extern "C" BSCuller* FUN_14064b670(void* arena);
extern "C" void FUN_14064b710(BSCullingGroup* group, const void* camera);

#pragma pack(push, 1)
struct GeometryFlags  // src: PDB 1.10.155 (BSCuller::GeometryFlags)
{
    bool bCullResults;
    bool bAlwaysRender;
    bool bBeginGroupingAlphas;
    bool bEndGroupingAlphas;
    bool bNoSortGroupedAlphas;
};
#pragma pack(pop)

struct BSCuller  // src: PDB 1.10.155
{
    char pad00[0x3060];
    GeometryFlags pFlags[512];
    void* pCompoundFrustum;
    unsigned int uiSize;
    bool bBeginGroupingAlphas;
    bool bEndGroupingAlphas;
    bool bNoSortGroupedAlphas;
    bool bIgnorePrecull;
};

struct CullerArena
{
    char arena[0x38];
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    char pad00[0x60];
    CullerArena kP1SubGroupA;
    CullerArena kNodeCuller;
    BSCuller* pCurN;
    CullerArena kP1GeomCuller;
    BSCuller* pCurP1;
    CullerArena kP2GeomCuller;
    BSCuller* pCurP2;
    char pad158[0x12];
    bool bIgnorePrecull;
};

void FUN_14064b980(BSCullingGroup* group, const void* apCamera)
{
    BSCuller* culler = FUN_14064b670(&group->kNodeCuller);
    if (culler != nullptr)
    {
        int i = 511;
        for (bool* flags = &culler->pFlags[0].bBeginGroupingAlphas; i >= 0; --i)
        {
            flags[-2] = false;
            flags[-1] = false;
            flags[0] = false;
            flags[1] = false;
            flags[2] = false;
            flags += 5;
        }
        culler->pCompoundFrustum = nullptr;
        culler->uiSize = 0;
        culler->bBeginGroupingAlphas = false;
        culler->bEndGroupingAlphas = false;
        culler->bNoSortGroupedAlphas = false;
        culler->bIgnorePrecull = false;
    }
    else
    {
        culler = nullptr;
    }
    group->pCurN = culler;

    culler = FUN_14064b670(&group->kP1GeomCuller);
    if (culler != nullptr)
    {
        int i = 511;
        for (bool* flags = &culler->pFlags[0].bBeginGroupingAlphas; i >= 0; --i)
        {
            flags[-2] = false;
            flags[-1] = false;
            flags[0] = false;
            flags[1] = false;
            flags[2] = false;
            flags += 5;
        }
        culler->pCompoundFrustum = nullptr;
        culler->uiSize = 0;
        culler->bBeginGroupingAlphas = false;
        culler->bEndGroupingAlphas = false;
        culler->bNoSortGroupedAlphas = false;
        culler->bIgnorePrecull = false;
    }
    else
    {
        culler = nullptr;
    }
    group->pCurP1 = culler;

    culler = FUN_14064b670(&group->kP2GeomCuller);
    if (culler != nullptr)
    {
        int i = 511;
        for (bool* flags = &culler->pFlags[0].bBeginGroupingAlphas; i >= 0; --i)
        {
            flags[-2] = false;
            flags[-1] = false;
            flags[0] = false;
            flags[1] = false;
            flags[2] = false;
            flags += 5;
        }
        culler->pCompoundFrustum = nullptr;
        culler->uiSize = 0;
        culler->bBeginGroupingAlphas = false;
        culler->bEndGroupingAlphas = false;
        culler->bNoSortGroupedAlphas = false;
        culler->bIgnorePrecull = false;
    }
    else
    {
        culler = nullptr;
    }
    group->pCurP2 = culler;

    group->pCurN->bIgnorePrecull = group->bIgnorePrecull;
    group->pCurP1->bIgnorePrecull = group->bIgnorePrecull;
    group->pCurP2->bIgnorePrecull = group->bIgnorePrecull;
    FUN_14064b710(group, apCamera);
}
}   // namespace f4m_14064b980

// @f4 0x14064bb00
namespace f4m_14064bb00 {
struct Matrix4 {
    __m128 rows[4];
};

static inline __m128 TransformRow(__m128 row, const Matrix4& b)
{
    __m128 x = _mm_shuffle_ps(row, row, 0x00);
    __m128 y = _mm_shuffle_ps(row, row, 0x55);
    __m128 z = _mm_shuffle_ps(row, row, 0xaa);
    __m128 w = _mm_shuffle_ps(row, row, 0xff);
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(w, b.rows[3]), _mm_mul_ps(y, b.rows[1])), _mm_add_ps(_mm_mul_ps(z, b.rows[2]), _mm_mul_ps(x, b.rows[0])));
}

Matrix4 FUN_14064bb00(const Matrix4& a, const Matrix4& b)
{
    __m128 r0 = TransformRow(a.rows[0], b);
    __m128 r1 = TransformRow(a.rows[1], b);
    __m128 r2 = TransformRow(a.rows[2], b);
    __m128 r3 = TransformRow(a.rows[3], b);
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    Matrix4 result;
    result.rows[0] = r0;
    result.rows[1] = r1;
    result.rows[2] = r2;
    result.rows[3] = r3;
    return result;
}
}   // namespace f4m_14064bb00

// @f4 0x14064bd30
namespace f4m_14064bd30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14064bd30(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14064bd30

// @f4 0x14064bd80
namespace f4m_14064bd80 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14064bd80(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14064bd80

// @f4 0x14064bdf0
namespace f4m_14064bdf0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14064bdf0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14064bdf0

// @f4 0x14064be50
namespace f4m_14064be50 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_14064be50(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_14064be50

// @f4 0x14064bec0
namespace f4m_14064bec0 {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct Cls_14064bec0 {
    uint8_t unk00[0x1c];
    uint32_t field1c;
};

extern "C" bool FUN_14064bec0(Cls_14064bec0* self, uint32_t delta)
{
    unsigned long long tick = GetTickCount64();
    uint32_t r9d = self->field1c;
    uint32_t r8d = r9d & 0x7FFFFFFFU;
    if ((uint32_t)tick > r8d) {
        uint32_t eax = (uint32_t)tick + delta;
        eax ^= r9d;
        eax &= 0x7FFFFFFFU;
        eax ^= r9d;
        self->field1c = eax;
        return true;
    }
    return false;
}
}   // namespace f4m_14064bec0
