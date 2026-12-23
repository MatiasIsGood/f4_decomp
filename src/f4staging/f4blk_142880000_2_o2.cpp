// src/f4staging/f4blk_142880000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1428820e0
namespace f4m_1428820e0 {
namespace BSGraphics {
    class IndexBuffer;
    class TriShape;
    class DynamicTriShape;
    class DynamicTriShapeDrawData;
    class Renderer {
    public:
        void DrawTriShape(TriShape*, unsigned int, unsigned int, IndexBuffer*);
        void DrawDynamicTriShape(DynamicTriShape*, DynamicTriShapeDrawData&, unsigned int, unsigned int, IndexBuffer*);
    };
}
class BSGeometrySegmentData {
public:
    struct DrawRange { unsigned int startIndex, triangleCount; };
    unsigned char unk000[0x20];
    DrawRange* ranges;
    unsigned char rangeCount;
    unsigned char unk029[0xb];
    unsigned int totalTriangles;
    unsigned char unk038[5];
    bool drawWhole;
    void GetDrawRange(unsigned int i, unsigned int& startIndex, unsigned int& numPrims) const
    {
        if (drawWhole) {
            startIndex = 0;
            numPrims = totalTriangles;
        } else {
            startIndex = ranges[i].startIndex;
            numPrims = ranges[i].triangleCount;
        }
    }
    unsigned char GetDrawCount() const {
        if (drawWhole && totalTriangles > 0)
            return 1;
        return rangeCount;
    }
    void UpdateDrawData();
};
class BSTriShape;
struct GeometryVTable {
    void* earlier[0x3b];
    BSGeometrySegmentData* (*GetSegmentData)(BSTriShape*);
    void* unk3c;
    BSGraphics::IndexBuffer* (*GetCustomIndexBuffer)(BSTriShape*);
};
class BSShaderProperty {
public:
    unsigned char unk000[0x30];
    unsigned __int64 flags;
};
class BSTriShape {
public:
    GeometryVTable* vtable;
    unsigned char unk008[0x130];
    BSShaderProperty* shaderProperty;
    void* spSkinInstance;
    void* pRendererData;
    unsigned char unk150[0x10];
    unsigned int TriangleCount;
};
class BSRenderPass {
public:
    unsigned char unk000[0x4c];
    unsigned char eAccumulationHint;
};
extern bool DAT_14609a008;
extern unsigned int DAT_146721ab8;
extern BSGraphics::Renderer DAT_1461e0900;

// src: PC_PDB_2019 0x1428820e0
void DrawSegmentedShape(BSTriShape* apShape, BSRenderPass* apPass, BSGraphics::DynamicTriShapeDrawData* apDynamicDrawData)
{
    void* rendererData = apShape->pRendererData;
    BSGeometrySegmentData* segments = apShape->vtable->GetSegmentData(apShape);
    unsigned int uistartIndex[10], uinumPrims[10];
    unsigned char rangeCount;
    if (segments && !DAT_14609a008 && apPass->eAccumulationHint != 21 &&
        ((apShape->shaderProperty->flags & (1ull << 52)) <= 0 || DAT_146721ab8 - 33 <= 3)) {
        segments->UpdateDrawData();
        rangeCount = segments->GetDrawCount();
        for (unsigned int i = 0; i < rangeCount; ++i) {
            segments->GetDrawRange(i, uistartIndex[i], uinumPrims[i]);
            uinumPrims[i] *= 3;
        }
    } else {
        rangeCount = 1;
        uistartIndex[0] = 0;
        uinumPrims[0] = apShape->TriangleCount * 3;
    }
    for (unsigned int i = 0; i < rangeCount; ++i) {
        BSGraphics::IndexBuffer* indices = apShape->vtable->GetCustomIndexBuffer(apShape);
        if (apDynamicDrawData)
            DAT_1461e0900.DrawDynamicTriShape(static_cast<BSGraphics::DynamicTriShape*>(rendererData),
                *apDynamicDrawData, uistartIndex[i], uinumPrims[i] / 3, indices);
        else
            DAT_1461e0900.DrawTriShape(static_cast<BSGraphics::TriShape*>(rendererData),
                uistartIndex[i], uinumPrims[i] / 3, indices);
    }
}
}   // namespace f4m_1428820e0

// @f4 0x142882280
namespace f4m_142882280 {
struct AlphaGroupEntry
{
    uint64_t unk00, unk08, unk10;
    float sortDepth;    // 0x18
    uint32_t unk1c;
    uint64_t unk20;
};

// qsort comparison of BSBatchRenderer::SortGroupingAlphaGroups: lowest value first.
int FUN_142882280(const void* left, const void* right)
{
    return static_cast<int>(static_cast<const AlphaGroupEntry*>(left)->sortDepth - static_cast<const AlphaGroupEntry*>(right)->sortDepth);
}
}   // namespace f4m_142882280

// @f4 0x1428822b0
namespace f4m_1428822b0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1428822b0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1428822b0

// @f4 0x142882340
namespace f4m_142882340 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142882340(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142882340

// @f4 0x142882360
namespace f4m_142882360 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142882360(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142882360

// @f4 0x142882390
namespace f4m_142882390 {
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
RecordArray* FUN_142882390(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_142882390

// @f4 0x1428823b0
namespace f4m_1428823b0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1428823b0: construct the array allocator and base, then return it.
void* FUN_1428823b0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1428823b0

// @f4 0x142882540
namespace f4m_142882540 {
struct BSBatchRenderer_CommandBufferPassesDataEntry;  // BSBatchRenderer::CommandBufferPassesDataEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>
struct BSBatchRenderer_CommandBufferPassesDataEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142882540();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSBatchRenderer_CommandBufferPassesDataEntryArray::FUN_142882540()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142882540

// @f4 0x142882580
namespace f4m_142882580 {
struct BSBatchRenderer_PassGroup;  // BSBatchRenderer::PassGroup
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>
struct BSBatchRenderer_PassGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_142882580();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSBatchRenderer_PassGroupArray::FUN_142882580()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_142882580

// @f4 0x142882770
namespace f4m_142882770 {
struct RefObject_142882770 {
    virtual void unk00(int flags) = 0;
};

struct RefElement_142882770 {
    RefObject_142882770* object;   
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t unk20;                
};

struct ArrayHeader_142882770 {
    int32_t count;   
    int32_t unk04;   
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(uint64_t*,int*);

void* FUN_142882770(RefElement_142882770* data, uint32_t flags)
{
    if (flags & 2)
    {
        int32_t index = reinterpret_cast<ArrayHeader_142882770*>(data)[-1].count;
        RefElement_142882770* current = data + index;
        for (--index; index >= 0; --index)
        {
            --current;
            RefObject_142882770* object = current->object;
            if (object != 0)
            {
                object->unk00(1);
                current->object = 0;
            }
        }
        ArrayHeader_142882770* header = reinterpret_cast<ArrayHeader_142882770*>(data) - 1;
        if (flags & 1)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450((uint64_t*)(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)), &DAT_1438cce00);
            (*reinterpret_cast<MemoryManager*>(&DAT_1438cc980)).Deallocate(header, false);
        }
        return header;
    }

    RefObject_142882770* object = data->object;
    if (object != 0)
    {
        object->unk00(1);
        data->object = 0;
    }
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((uint64_t*)(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)), &DAT_1438cce00);
        (*reinterpret_cast<MemoryManager*>(&DAT_1438cc980)).Deallocate(data, false);
    }
    return data;
}
}   // namespace f4m_142882770

// @f4 0x1428828a0
namespace f4m_1428828a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428833d0(void*, int, int);

void* FUN_1428828a0(void* apArg1, int apArg2)
{
    FUN_1428833d0(apArg1, 0, 0);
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
}   // namespace f4m_1428828a0

// @f4 0x142882900
namespace f4m_142882900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14287e860(void*, int);

void* FUN_142882900(void* apArg1, int apArg2)
{
    FUN_14287e860(apArg1, apArg2);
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
}   // namespace f4m_142882900

// @f4 0x142882960
namespace f4m_142882960 {
struct MemoryManager;
struct HeapObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

HeapObject* FUN_142882960(HeapObject* object, uint32_t deleteFlags)
{
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_142882960

// @f4 0x1428829b0
namespace f4m_1428829b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1428829b0(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1428829b0

// @f4 0x142882a00
namespace f4m_142882a00 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_142882a00(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf0(1);
        apArg1->m0 = 0;
    }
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
}   // namespace f4m_142882a00

// @f4 0x142882a70
namespace f4m_142882a70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_142882a70(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_142882a70

// @f4 0x142882ac0
namespace f4m_142882ac0 {
// BSBatchRenderer::CommandBufferPassesDataEntry  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct CommandBufferPassesDataEntry {
    CommandBufferPassesDataEntry() : first(0), second(0) {}

    void* first;  // src: reasoned (cleared by the constructor)
    void* second;  // src: reasoned (cleared by the constructor)
};

// BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>
struct CommandBufferPassesDataEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t CommandBufferPassesDataEntryArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CommandBufferPassesDataEntry));
    if (index != (uint32_t)-1) {
        new (&static_cast<CommandBufferPassesDataEntry*>(data)[index]) CommandBufferPassesDataEntry;
    }
    return index;
}
}   // namespace f4m_142882ac0

// @f4 0x142882b20
namespace f4m_142882b20 {
// BSBatchRenderer::PassGroup  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct PassGroup {
    PassGroup() : passes(0), count(0), index(0xFFFFFFFF) {}

    void* passes;  // src: reasoned (cleared by the constructor)
    uint32_t count;  // src: reasoned (0)
    uint32_t index;  // src: reasoned (-1: none)
};

// BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>
struct PassGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t PassGroupArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PassGroup));
    if (index != (uint32_t)-1) {
        new (&static_cast<PassGroup*>(data)[index]) PassGroup;
    }
    return index;
}
}   // namespace f4m_142882b20

// @f4 0x142882bd0
namespace f4m_142882bd0 {
struct BSBatchRenderer_CommandBufferPassesDataEntry;  // BSBatchRenderer::CommandBufferPassesDataEntry

// BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>
struct BSBatchRenderer_CommandBufferPassesDataEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSBatchRenderer_CommandBufferPassesDataEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSBatchRenderer::CommandBufferPassesDataEntry) */);
}
}   // namespace f4m_142882bd0

// @f4 0x142882c10
namespace f4m_142882c10 {
struct BSBatchRenderer_PassGroup;  // BSBatchRenderer::PassGroup

// BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>
struct BSBatchRenderer_PassGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSBatchRenderer_PassGroupArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSBatchRenderer::PassGroup) */);
}
}   // namespace f4m_142882c10

// @f4 0x142882c60
namespace f4m_142882c60 {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};


class BSBatchRenderer
{
public:
    struct CommandBufferPassesDataEntry
    {
        uint64_t unk00;
        uint64_t unk08;
    };

    struct CommandBufferPassesMapAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<CommandBufferPassesDataEntry, BSTArrayHeapAllocator>& entries, unsigned int index)
        {
            uint64_t key = entries[index].unk08;
            return static_cast<uint32_t>(key) + static_cast<uint32_t>(key >> 32);
        }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x142882c60
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int index, const Container& container)
{
    uint32_t hash = Access::GetHash(container, index) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (index << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(container, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (index << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (index << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>, BSBatchRenderer::CommandBufferPassesMapAccess> > CommandBufferScatterTable;

template bool CommandBufferScatterTable::BaseInsert(unsigned int, const BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>&);
}   // namespace f4m_142882c60

// @f4 0x142882db0
namespace f4m_142882db0 {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};


class BSBatchRenderer
{
public:
    class PassGroup
    {
    public:
        uint64_t unk00;
        uint32_t unk08;
        uint32_t unk0C;
    };

    struct RenderPassMapAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<PassGroup, BSTArrayHeapAllocator>& groups, unsigned int index) { return groups[index].unk08; }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x142882db0
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int index, const Container& container)
{
    uint32_t hash = Access::GetHash(container, index) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (index << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(container, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (index << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (index << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>, BSBatchRenderer::RenderPassMapAccess> > PassGroupScatterTable;

template bool PassGroupScatterTable::BaseInsert(unsigned int, const BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>&);
}   // namespace f4m_142882db0

// @f4 0x142882f20
namespace f4m_142882f20 {
struct BSBatchRenderer_CommandBufferPassesDataEntry;  // BSBatchRenderer::CommandBufferPassesDataEntry

// BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry, BSTArrayHeapAllocator>
struct BSBatchRenderer_CommandBufferPassesDataEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSBatchRenderer_CommandBufferPassesDataEntryArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142882f20

// @f4 0x142882f50
namespace f4m_142882f50 {
struct BSBatchRenderer_PassGroup;  // BSBatchRenderer::PassGroup

// BSTArray<BSBatchRenderer::PassGroup, BSTArrayHeapAllocator>
struct BSBatchRenderer_PassGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSBatchRenderer_PassGroupArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_142882f50

// @f4 0x142882f80
namespace f4m_142882f80 {
extern unsigned char DAT_143845978[];

void FUN_141b16b20(unsigned char* pointer);
void FUN_141b16980(unsigned char* pointer, int32_t count);

struct Object
{
    uint8_t unknown000[0x8];
    unsigned char* unknown008;
    int32_t unknown010;
    int32_t unknown014;
    int32_t unknown018;
    int32_t unknown01c;
};

void FUN_142882f80(Object* object, bool flag)
{
    unsigned char* pointer = object->unknown008;
    if (pointer == DAT_143845978)
        return;

    if (flag)
    {
        FUN_141b16b20(pointer);
        object->unknown008 = DAT_143845978;
        object->unknown014 = 1;
        object->unknown010 = 2;
        object->unknown018 = 0;
        object->unknown01c = 1;
        return;
    }

    FUN_141b16980(pointer, object->unknown010);
    int32_t value = object->unknown010;
    object->unknown018 = value;
    object->unknown01c = value - 1;
}
}   // namespace f4m_142882f80

// @f4 0x142882ff0
namespace f4m_142882ff0 {
extern "C" void FUN_14287d350(void* self);
extern "C" void FUN_14287d600(void* self, uint32_t a);

struct Node_142882ff0 {
    uint8_t unk00[0x40];
    Node_142882ff0* next;
};

extern "C" void FUN_142882ff0(Node_142882ff0** self, uint32_t a, uint8_t flag)
{
    if (flag) {
        Node_142882ff0* node = *self;
        if (node != nullptr) {
            do {
                Node_142882ff0* next = node->next;
                FUN_14287d350(node);
                FUN_14287d600(node, 0x58);
                node = next;
            } while (node != nullptr);
            *self = node;
            return;
        }
        *self = nullptr;
        return;
    }
    *self = nullptr;
}
}   // namespace f4m_142882ff0
