// src/f4staging/f4blk_142370000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142374000
namespace f4m_142374000 {
struct Element
{
    uint32_t fields[4];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_1423768b0(Object* object, uint64_t blockIndex);

void FUN_142374000(Object* object, const Element* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_1423768b0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    block[slot] = *value;
    ++object->count;
}
}   // namespace f4m_142374000

// @f4 0x142374070
namespace f4m_142374070 {
struct ScriptStackEntry {
    uint64_t value;
    uint64_t type;
};

struct ScriptStack {
    uint64_t allocatorState;
    size_t size;
    size_t blockCapacity;
    size_t blockCount;
    ScriptStackEntry** blocks;

    void FUN_142376950(size_t blockIndex);
    void FUN_142374070(const ScriptStackEntry& entry);
};

void ScriptStack::FUN_142374070(const ScriptStackEntry& entry)
{
    const size_t blockIndex = size / 16;
    if (blockIndex >= blockCapacity) {
        FUN_142376950(blockIndex);
    }

    ScriptStackEntry* block = blocks[blockIndex];
    const size_t slot = size % 16;
    block[slot] = entry;
    ++size;
}
}   // namespace f4m_142374070

// @f4 0x1423740d0
namespace f4m_1423740d0 {
struct BlockPool;

struct Record
{
    uint64_t payload[3];
};

struct RecordPage
{
    enum { Capacity = 16 };
    Record records[Capacity];
};

struct PagedRecords
{
    BlockPool* pool;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    RecordPage** pages;

    void FUN_1423769f0(size_t pageIndex);
    void FUN_1423740d0(const Record& record);
};

void PagedRecords::FUN_1423740d0(const Record& record)
{
    const size_t pageIndex = size / RecordPage::Capacity;
    if (pageIndex >= pageCount)
    {
        FUN_1423769f0(pageIndex);
    }
    pages[pageIndex]->records[size % RecordPage::Capacity] = record;
    ++size;
}
}   // namespace f4m_1423740d0

// @f4 0x142374140
namespace f4m_142374140 {
struct AllocationPool;
struct Entry;

struct PagedArray
{
    AllocationPool* pool;
    size_t size;
    size_t blockCount;
    size_t blockCapacity;
    Entry*** blocks;

    void FUN_142376a90(size_t block);
    void FUN_142374140(Entry* const& value);
};

void PagedArray::FUN_142374140(Entry* const& value)
{
    const size_t block = size / 16;
    if (block >= blockCount)
        FUN_142376a90(block);

    blocks[block][size % 16] = value;
    ++size;
}
}   // namespace f4m_142374140

// @f4 0x1423741a0
namespace f4m_1423741a0 {
// A segmented array of pointers: 16 items per block.
struct BlockList1423741a0 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void FUN_1423741a0(void* const& item);
};
// Make room for block `block`.
void FUN_142376b30(BlockList1423741a0* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList1423741a0::FUN_1423741a0(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        FUN_142376b30(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_1423741a0

// @f4 0x142374200
namespace f4m_142374200 {
// A segmented array of pointers: 16 items per block.
struct BlockList142374200 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void FUN_142374200(void* const& item);
};
// Make room for block `block`.
void FUN_142376bd0(BlockList142374200* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList142374200::FUN_142374200(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        FUN_142376bd0(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_142374200

// @f4 0x142374260
namespace f4m_142374260 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint32_t unknown014;
    uint32_t unknown018;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142376c70(Object* object, uint64_t blockIndex);

void FUN_142374260(Object* object, const Element* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
        FUN_142376c70(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 0xf;
    object->blocks[blockIndex][slot] = *value;
    ++object->count;
}
}   // namespace f4m_142374260

// @f4 0x1423742e0
namespace f4m_1423742e0 {
struct Elem20_1423742e0 {
    uint32_t d[5];
};

void InsertArenaPointerTableBlockOfSize140(uint64_t* p, uint64_t blockIdx);

struct Table_1423742e0 {
    uint64_t unk00;
    uint64_t count;
    uint64_t blockCap;
    uint64_t unk18;
    Elem20_1423742e0** pages;
};

void target_1423742e0(Table_1423742e0* self, const Elem20_1423742e0& item) {
    uint64_t block = self->count >> 4;
    if (block >= self->blockCap) {
        InsertArenaPointerTableBlockOfSize140(&self->unk00, block);
    }
    self->pages[block][self->count & 0xF] = item;
    ++self->count;
}
}   // namespace f4m_1423742e0

// @f4 0x142374360
namespace f4m_142374360 {
extern "C" void FUN_142376db0(void* self, uint64_t count);

struct Cls_142374360 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    void** unk20;
};

struct Item_142374360 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_142374360(Cls_142374360* self, Item_142374360* item)
{
    uint64_t idx = self->unk08 >> 3;
    if (idx >= self->unk10) {
        FUN_142376db0(self, idx);
    }
    uint32_t slot = static_cast<uint32_t>(self->unk08) & 7;
    uint64_t offset = static_cast<uint64_t>(slot) * 3;
    Item_142374360* dst = reinterpret_cast<Item_142374360*>(
        reinterpret_cast<uint8_t*>(self->unk20[idx]) + offset * 8);
    dst->unk00 = item->unk00;
    dst->unk08 = item->unk08;
    dst->unk10 = item->unk10;
    ++self->unk08;
}
}   // namespace f4m_142374360

// @f4 0x1423743d0
namespace f4m_1423743d0 {
extern "C" void* FUN_14207ffe0(void* ptr, uint64_t size);
extern "C" void* FUN_142936d38(void* dest, int value, uint64_t count);

struct FUN_1423743d0_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" void* FUN_1423743d0(FUN_1423743d0_Struct* self, uint64_t count)
{
    self->unk08 = count;
    uint64_t size = count * count * 2;
    void* ptr = FUN_14207ffe0(self->unk00, size);
    self->unk10 = ptr;
    return FUN_142936d38(ptr, 0xFF, size);
}
}   // namespace f4m_1423743d0

// @f4 0x142374420
namespace f4m_142374420 {
extern "C" void* FUN_14207ffe0(void* ptr, uint64_t size);
extern "C" void* FUN_142936d38(void* dest, int value, uint64_t size);
extern "C" void* FUN_142936d44(void* dest, const void* src, uint64_t size);

struct Container_142374420 {
    void* unk00;
    uint64_t count;
    void* data;
};

extern "C" void FUN_142374420(Container_142374420* self, uint64_t newCount)
{
    if (newCount > self->count) {
        uint64_t bytes = newCount * 4;
        void* block = FUN_14207ffe0(self->unk00, bytes);
        FUN_142936d38(block, 0, bytes);
        if (self->data != nullptr && self->count != 0) {
            FUN_142936d44(block, self->data, self->count * 4);
        }
        self->data = block;
        self->count = newCount;
    } else {
        self->count = newCount;
    }
}
}   // namespace f4m_142374420

// @f4 0x1423744c0
namespace f4m_1423744c0 {
// Scaleform::Render::ArrayUnsafe<unsigned long>  // src: PDB 1.10.155
struct ArrayUnsafe_ulong {
    void* pHeap;        // +0
    uint64_t Size;      // +8
    void* Array;        // +0x10
};

void* FUN_14207ffe0(void* pHeap, uint64_t size);
void FUN_142936d38(void* dst, int val, uint64_t count);
void FUN_142936d44(void* dst, void* src, uint64_t count);

void FUN_1423744c0(ArrayUnsafe_ulong* pArr, uint64_t size) {
    if (size > pArr->Size) {
        uint64_t byteSize = size * 4;
        void* pNew = FUN_14207ffe0(pArr->pHeap, byteSize);
        FUN_142936d38(pNew, 0, byteSize);
        void* pOld = pArr->Array;
        if (pOld != nullptr && pArr->Size != 0) {
            FUN_142936d44(pNew, pOld, pArr->Size * 4);
        }
        pArr->Array = pNew;
    }
    pArr->Size = size;
}
}   // namespace f4m_1423744c0

// @f4 0x142374560
namespace f4m_142374560 {
// An arena that hands out blocks it frees all at once.
struct Arena {
    void* FUN_14207ffe0(size_t bytes);
};

// A pointer array whose storage comes from an arena.
struct ArenaPointerArray {
    void FUN_142374560(size_t count);

    Arena* arena;
    size_t capacity;
    void** data;
};

// Sets the capacity, moving the pointers into a larger zero-filled block from the arena when it grows.
void ArenaPointerArray::FUN_142374560(size_t count)
{
    if (count > capacity) {
        void** block = static_cast<void**>(arena->FUN_14207ffe0(count * sizeof(void*)));
        memset(block, 0, count * sizeof(void*));
        if (data && capacity) {
            memcpy(block, data, capacity * sizeof(void*));
        }
        data = block;
    }
    capacity = count;
}
}   // namespace f4m_142374560

// @f4 0x142374600
namespace f4m_142374600 {
extern "C" void* FUN_14207ffe0(void* ptr, uint64_t size);
extern "C" void* FUN_142936d38(void* dst, int val, uint64_t size);
extern "C" void* FUN_142936d44(void* dst, const void* src, uint64_t size);

struct Cls_142374600 {
    void* unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" void FUN_142374600(Cls_142374600* self, uint64_t count)
{
    if (count > self->unk08) {
        void* old = self->unk00;
        uint64_t bytes = count * 0x18;
        void* mem = FUN_14207ffe0(old, bytes);
        FUN_142936d38(mem, 0, bytes);
        void* src = self->unk10;
        if (src != nullptr) {
            uint64_t oldCount = self->unk08;
            if (oldCount != 0) {
                FUN_142936d44(mem, src, oldCount * 0x18);
            }
        }
        self->unk10 = mem;
        self->unk08 = count;
        return;
    }
    self->unk08 = count;
}
}   // namespace f4m_142374600

// @f4 0x1423746a0
namespace f4m_1423746a0 {
struct TargetStruct
{
    uint8_t unk00[0x3ac];
    float value;
    uint8_t unk3b4[0x1c];
};

extern "C" void FUN_1423746a0(TargetStruct* self, float val)
{
    self->value = val;
    if (val > 0.0f)
    {
        *(uint8_t*)&self->unk3b4[0] = 1;
    }
    else
    {
        *(uint8_t*)&self->unk3b4[0] = 0;
    }
}
}   // namespace f4m_1423746a0

// @f4 0x1423746c0
namespace f4m_1423746c0 {
// Reasoned: sets the mode (0x18); mode 2 is stored as 0 with the special flag (0x21) set.
struct FUN_1423746c0_Object
{
    void FUN_1423746c0(int32_t mode);

    uint8_t unk00[0x18];
    int32_t mode;    // 0x18
    uint8_t unk1C[5];
    bool    special; // 0x21
};

void FUN_1423746c0_Object::FUN_1423746c0(int32_t m)
{
    if (m == 2)
    {
        mode = 0;
        special = true;
    }
    else
    {
        mode = m;
        special = false;
    }
}
}   // namespace f4m_1423746c0

// @f4 0x1423746e0
namespace f4m_1423746e0 {
namespace Scaleform
{
namespace Render
{
class Matrix2x4DataFloat
{
public:
    float m[8];
};

class Matrix2x4Float : public Matrix2x4DataFloat
{
public:
    Matrix2x4Float& SetRectToRect(float srcX1, float srcY1, float srcX2, float srcY2,
                                  float dstX1, float dstY1, float dstX2, float dstY2);
    Matrix2x4Float& SetParlToParl(const float* src, const float* dst);
};
}
}

extern "C" Scaleform::Render::Matrix2x4Float& FUN_1421da180(Scaleform::Render::Matrix2x4Float* obj,
                                                            const float* src, const float* dst);

// src: PC_PDB_2019 0x1423746e0
Scaleform::Render::Matrix2x4Float& Scaleform::Render::Matrix2x4Float::SetRectToRect(
    float srcX1, float srcY1, float srcX2, float srcY2,
    float dstX1, float dstY1, float dstX2, float dstY2)
{
    float src[6] = {srcX1, srcY1, srcX2, srcY1, srcX2, srcY2};
    float dst[6] = {dstX1, dstY1, dstX2, dstY1, dstX2, dstY2};

    return FUN_1421da180(this, src, dst);
}
}   // namespace f4m_1423746e0

// @f4 0x142374770
namespace f4m_142374770 {
// name: copy record

// src: reasoned name (copies a float, its >0 flag and a dword from a source record into a target object)
void CopyFloatAndPositiveFlag_142374770(void* target, const void* source)
{
    float value = *(const float*)source;
    *(float*)((char*)target + 0x1c) = value;
    *(uint8_t*)((char*)target + 0x20) = value > 0.0f;
    *(uint32_t*)((char*)target + 0x3b4) = *(const uint32_t*)((const char*)source + 0xc);
}
}   // namespace f4m_142374770

// @f4 0x142374790
namespace f4m_142374790 {
// Two pointers taken from a table entry and looked up together.
struct NamePair {
    void* name;
    void* scope;
};

// One entry of the name table.
struct NameEntry {
    void* name;
    uint64_t unk08;
    uint64_t unk10;
    void* scope;
};

struct LookupTable;
void* FUN_142370cf0(NamePair* pair, uint32_t flags, void* name, LookupTable* table);

struct NameResolver {
    void* FUN_142374790(uint32_t index);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t table[14];
    NameEntry* entries;
};

// Looks up the name and scope of the indexed entry in the resolver's table.
void* NameResolver::FUN_142374790(uint32_t index)
{
    uint64_t slot = index;
    void* name = entries[slot].name;
    NamePair pair;
    pair.scope = entries[slot].scope;
    pair.name = name;
    return FUN_142370cf0(&pair, 0, name, reinterpret_cast<LookupTable*>(table));
}
}   // namespace f4m_142374790

// @f4 0x1423747d0
namespace f4m_1423747d0 {
struct BufferSegment
{
    size_t byteSize;
    size_t usedWords;
    size_t wordCapacity;
    uint64_t* words;
};

struct BufferSegments
{
    void* allocator;
    BufferSegment* entries;
    size_t count;
    size_t capacity;

    BufferSegment& At(size_t index) { return entries[index]; }
};

void FUN_142372400(BufferSegments*);

bool FUN_1423747d0(BufferSegments* segments, size_t index, size_t splitOffset)
{
    BufferSegment& segment = segments->At(index);
    size_t originalSize = segment.byteSize;
    if (splitOffset >= originalSize)
        return false;

    size_t firstSize = splitOffset & ~size_t(15);
    splitOffset /= 16;
    size_t remainingUsed = segment.usedWords - splitOffset;
    size_t remainingCapacity = segment.wordCapacity - splitOffset;
    uint64_t* remainingWords = segment.words + splitOffset;

    FUN_142372400(segments);

    segments->At(index).usedWords = splitOffset;
    segments->At(index).wordCapacity = splitOffset;
    segments->At(index).byteSize = firstSize;

    size_t last = segments->count - 1;
    segments->At(last).usedWords = remainingUsed;
    segments->At(last).wordCapacity = remainingCapacity;
    segments->At(last).byteSize = originalSize - firstSize;
    segments->At(last).words = remainingWords;
    return true;
}
}   // namespace f4m_1423747d0

// @f4 0x1423748b0
namespace f4m_1423748b0 {
// src: PC_PDB_2019 0x1423748b0 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, template arguments, helper names)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, GetSize, operator[])
        template <class T, int Bits, int Grow>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }

            T& operator[](unsigned __int64 index)
            {
                return Pages[index >> Bits][index & ((1 << Bits) - 1)];
            }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (members)
        struct TessVertex
        {
            float x;
            float y;
            unsigned int Idx;
            unsigned short Styles[2];
            unsigned short Flags;
            unsigned short Mesh;
        };

        // src: PDB 1.10.155 (members)
        struct TessMesh
        {
            unsigned int MeshIdx;
            unsigned int Style1;
            unsigned int Style2;
            unsigned int Flags1;
            unsigned int Flags2;
            unsigned int StartVertex;
            unsigned int VertexCount;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, SplitMeshes, splitMesh)
        class Tessellator : public TessBase
        {
        public:
            void SplitMeshes();

        private:
            void splitMesh(TessMesh* mesh);

        public:
            uint8_t unknown008[0x1c];
            unsigned int VertexLimit;
            uint8_t unknown028[0x2f0];
            ArrayPaged<TessVertex, 4, 16> MeshVertices;
            uint8_t unknown340[0x18];
            ArrayPaged<TessMesh, 4, 4> Meshes;
        };

        void Tessellator::SplitMeshes()
        {
            // split every mesh over the vertex limit, then renumber the vertices; repeat until no mesh was split
            for (;;)
            {
                bool finished = true;
                unsigned __int64 count = Meshes.GetSize();
                for (unsigned __int64 m = 0; m < count; ++m)
                {
                    if (Meshes[m].VertexCount > VertexLimit)
                    {
                        splitMesh(&Meshes[m]);
                        finished = false;
                    }
                }
                if (finished)
                    break;

                for (unsigned __int64 m = 0; m < Meshes.GetSize(); ++m)
                    Meshes[m].VertexCount = 0;

                for (unsigned __int64 k = 0; k < MeshVertices.GetSize(); ++k)
                {
                    TessVertex& vertex = MeshVertices[k];
                    if (vertex.Mesh != 0xFFFF)
                        vertex.Idx = Meshes[vertex.Mesh].VertexCount++;
                }
            }
        }
    }
}
}   // namespace f4m_1423748b0

// @f4 0x142374a30
namespace f4m_142374a30 {
namespace Scaleform {
namespace Render {

class LinearHeap;

struct TessVertex {
    float x;
    float y;
    unsigned Index;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

template <class T, unsigned PageShift, unsigned InitialPageCount>
class ArrayPaged {
public:
    size_t GetSize() const { return Size; }

    T& operator[](size_t index) { return Pages[index >> PageShift][index & ((1u << PageShift) - 1)]; }

private:
    LinearHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class T>
class __declspec(align(16)) Matrix2x4 {
public:
    Matrix2x4()
    {
        M[0][0] = T(1);
        M[1][1] = T(1);
        M[1][2] = T(0);
        M[0][1] = T(0);
        M[0][2] = T(0);
        M[0][3] = T(0);
        M[1][0] = T(0);
        M[1][3] = T(0);
    }

    Matrix2x4(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
    }

    Matrix2x4& SetParlToParl(const T* source, const T* dest);
    void SetInverse(const Matrix2x4& other);

    Matrix2x4& SetRectToRect(T sx1, T sy1, T sx2, T sy2, T dx1, T dy1, T dx2, T dy2)
    {
        const T source[6] = {sx1, sy1, sx2, sy1, sx2, sy2};
        const T dest[6] = {dx1, dy1, dx2, dy1, dx2, dy2};
        return SetParlToParl(source, dest);
    }

    void Transform(T* x, T* y) const
    {
        const T oldX = *x;
        const T oldY = *y;
        *x = oldX * M[0][0] + oldY * M[0][1] + M[0][3];
        *y = oldX * M[1][0] + oldY * M[1][1] + M[1][3];
    }

    Matrix2x4& Invert()
    {
        const Matrix2x4 original(*this);
        SetInverse(original);
        return *this;
    }

private:
    T M[2][4];
};

class Tessellator {
public:
    virtual Matrix2x4<float> StretchTo(float x1, float y1, float x2, float y2);

private:
    uint8_t TessellationState[0x20c];
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
    uint8_t MeshState[0xf4];
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
};

// src: PDB 1.10.155, shared symbol map
Matrix2x4<float> Tessellator::StretchTo(float x1, float y1, float x2, float y2)
{
    Matrix2x4<float> matrix;
    if (MinX >= MaxX || MinY >= MaxY) {
        MinX = 1e30f;
        MinY = 1e30f;
        MaxX = -1e30f;
        MaxY = -1e30f;
        for (size_t i = 0; i < MeshVertices.GetSize(); ++i) {
            const TessVertex vertex = MeshVertices[i];
            if (vertex.x < MinX)
                MinX = vertex.x;
            if (vertex.y < MinY)
                MinY = vertex.y;
            if (vertex.x > MaxX)
                MaxX = vertex.x;
            if (vertex.y > MaxY)
                MaxY = vertex.y;
        }
    }
    if (MinX < MaxX && MinY < MaxY) {
        matrix.SetRectToRect(MinX, MinY, MaxX, MaxY, x1, y1, x2, y2);
        for (size_t i = 0; i < MeshVertices.GetSize(); ++i) {
            TessVertex& vertex = MeshVertices[i];
            matrix.Transform(&vertex.x, &vertex.y);
        }
        matrix.Invert();
    }
    return matrix;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142374a30

// @f4 0x142374d40
namespace f4m_142374d40 {
// src: PC_PDB_2019 0x142374d40
// Scaleform::Render::Tessellator::Tessellate(bool),
// from Scaleform/Render/Render_Tessellator.cpp.

namespace Scaleform {
namespace Render {

typedef float    CoordType;
typedef int16_t  SInt16;
typedef uint16_t UInt16;
typedef size_t   UPInt;

const CoordType MaxCoord =  1.0e30f;
const CoordType MinCoord = -1.0e30f;

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

// Page-based array used by the tessellator. Pages are fixed-size blocks of
// 1 << PageSh elements; a page is allocated on first use.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    void allocPage(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T>
class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    size_t      Size;
    T*          Array;
};

// Fixed n-by-n matrix of style flags kept in the linear heap.
template<class T>
class ArrayMatrix
{
public:
    typedef T ValueType;

    __forceinline void Resize(UPInt size)
    {
        Size = size;
        Array = (T*)pHeap->Alloc(size * size * sizeof(T));
        memset(Array, 0xFF, size * size * sizeof(T));
    }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

// Array of independently growing arrays, used for the per-mesh triangles.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayJagged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void AddArray();

private:
    struct ArrayType
    {
        UPInt   Size;
        UPInt   NumPages;
        UPInt   MaxPages;
        T**     Pages;
    };

    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};

struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};

struct TessMesh
{
    unsigned MeshIdx;
    unsigned Style1;
    unsigned Style2;
    unsigned Flags1;
    unsigned Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
};

enum TessStyleFlags
{
    TessStyleTranslucent = 0x0001,
    TessStyleOpaque      = 0x0002,
    TessStyleFactorHalf  = 0x0004,
    TessStyleFactorOne   = 0x0008,
    TessStyleMixColors   = 0x0010,
    TessStyleUseColor2   = 0x0020,
    TessStyleComplex     = 0x8000
};

// The tessellator's polymorphic base; only the vfptr slot matters for layout.
class TessBase
{
protected:
    void* vfptr;
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    struct SrcVertexType
    {
        CoordType x, y;
    };

    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

    struct TriangleType
    {
        union
        {
            struct { MonoVertexType *v1, *v2, *v3; } m;
            struct { unsigned v1, v2, v3; } t;
        } d;
    };

private:
    struct PathType
    {
        unsigned start;
        unsigned end;
        unsigned leftStyle;
        unsigned rightStyle;
    };

    struct EdgeType
    {
        unsigned  lower;  // Edge lower point (global index)
        CoordType slope;  // Change in X for a unit Y increase
    };

    struct MonoChainType
    {
        unsigned    edge;
        unsigned    end;
        CoordType   ySort;
        CoordType   xb;
        CoordType   xt;

        SInt16      dir;
        UInt16      flags;

        UInt16      leftStyle;
        UInt16      rightStyle;
        UInt16      leftBelow;
        UInt16      leftAbove;
        UInt16      rightBelow;
        UInt16      rightAbove;

        unsigned    posIntr;
        unsigned    posScan;
    };

    struct IntersectionType;
    struct ScanChainType;
    struct BaseLineType;
    struct PendingEndType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;

    struct MonotoneType
    {
        MonoVertexType* start;
        union
        {
            struct
            {
                unsigned    lastIdx;
                unsigned    prevIdx1;
                unsigned    prevIdx2;
            } m;
            struct
            {
                unsigned    startTriangle;
                unsigned    numTriangles;
                unsigned    meshIdx;
            } t;
        }               d;
        unsigned        style;
        BaseLineType*   lowerBase;
    };

    void clearHeap1();
    void monotonize();

    unsigned setMesh(unsigned style);
    unsigned setMesh(unsigned style1, unsigned style2);

    void processStrokerEdges();
    void processEdgeAA();
    void triangulateMonotoneAA(MonotoneType* m);

    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    bool                                        StrokerMode;
    bool                                        InvasiveMerge;
    bool                                        HasComplexFill;
    unsigned                                    VertexLimit;

    ArrayUnsafe<unsigned long>                  ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    ArrayPaged<SrcVertexType, 4, 16>            SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;

    ArrayPaged<MonoChainType*, 4, 8>            ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8>            InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;

    ArrayUnsafe<int>                            StyleCounts;

    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;

    ArrayPaged<ScanChainType, 4, 8>             ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8>             ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    ArrayPaged<PendingEndType, 4, 4>            PendingEnds;

    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    ArrayPaged<TessVertex, 4, 16>               MeshVertices;

    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayJagged<TriangleType, 4, 16>            MeshTriangles;

    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;

    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
    ArrayPaged<MonoVertexType*, 4, 8>           LeftChain;
    ArrayPaged<MonoVertexType*, 4, 8>           RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    ArrayUnsafe<EdgeAAType>                     EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;

    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;

    ArrayPaged<StarVertexType, 4, 16>           StarVertices;

public:
    void SplitMeshes();
    void Tessellate(bool autoSplitMeshes = false);

private:
    int                                         FakeVar;
};

//-----------------------------------------------------------------------
void Tessellator::Tessellate(bool autoSplitMeshes)
{
    UPInt i;

    MinX  = MaxCoord;
    MinY  = MaxCoord;
    MaxX  = MinCoord;
    MaxY  = MinCoord;
    monotonize();

    // Reserve Meshes[0] specifically for solid fills
    //-----------------
    TessMesh solidMesh;
    solidMesh.MeshIdx = 0;
    solidMesh.Style1 = solidMesh.Style2 = 0;
    solidMesh.Flags1 = solidMesh.Flags2 = 0;
    solidMesh.VertexCount = 0;
    solidMesh.StartVertex = 0;
    Meshes.PushBack(solidMesh);

    if (HasComplexFill)
    {
        StyleMatrix.Resize(MaxStyle + 1);
        for(i = 0; i < Paths.GetSize(); ++i)
        {
            const PathType& p = Paths[i];
            if (p.leftStyle && p.rightStyle)
                setMesh(p.leftStyle, p.rightStyle);
        }
        for(i = 0; i < Paths.GetSize(); ++i)
        {
            const PathType& p = Paths[i];
            if (p.leftStyle)  setMesh(p.leftStyle);
            if (p.rightStyle) setMesh(p.rightStyle);
        }
    }

    clearHeap1();

    for(i = 0; i < Meshes.GetSize(); ++i)
        MeshTriangles.AddArray();

    if (EdgeAAFlag)
    {
        if (StrokerMode)
        {
            setMesh(1);
            EdgeAAFlag = false;
            for(i = 0; i < Monotones.GetSize(); ++i)
            {
                triangulateMonotoneAA(&Monotones[i]);
            }
            EdgeAAFlag = true;
            processStrokerEdges();
        }
        else
        {
            processEdgeAA();
        }
    }
    else
    {
        for(i = 0; i < Monotones.GetSize(); ++i)
        {
            triangulateMonotoneAA(&Monotones[i]);
        }
    }

    // Re-numerate vertices to match mesh triangles
    //-----------------------
    for (i = 0; i < MeshVertices.GetSize(); ++i)
    {
        TessVertex& v = MeshVertices[i];
        if (v.Mesh != 0xFFFF) v.Idx = Meshes[v.Mesh].VertexCount++;
    }

    if (autoSplitMeshes && VertexLimit && MeshVertices.GetSize() > VertexLimit)
    {
        SplitMeshes();
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142374d40
