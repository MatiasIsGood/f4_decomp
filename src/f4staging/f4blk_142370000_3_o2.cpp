// src/f4staging/f4blk_142370000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x142373100
namespace f4m_142373100 {
struct FUN_142373100_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_142373100_Deque
{
    float FUN_142373100() const;

    uint8_t          unk00[0x78];
    uint64_t         count; // 0x78
    uint8_t          unkPad[0x10];
    FUN_142373100_Entry**   map;   // 0x90
};

float FUN_142373100_Deque::FUN_142373100() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_142373100

// @f4 0x142373130
namespace f4m_142373130 {
struct FUN_142373130_Entry
{
    float    first;
    float    value; // 0x04

};

// Reasoned: a deque of 16-entry blocks; the value (+4) of the last entry.
struct FUN_142373130_Deque
{
    float FUN_142373130() const;

    uint8_t          unk00[0x78];
    uint64_t         count; // 0x78
    uint8_t          unkPad[0x10];
    FUN_142373130_Entry**  map;   // 0x90
};

float FUN_142373130_Deque::FUN_142373130() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_142373130

// @f4 0x142373160
namespace f4m_142373160 {
namespace Scaleform { namespace Render {

struct TessMesh
{
    uint32_t MeshIdx;
    uint32_t Style1;
    uint32_t Style2;
    uint32_t Flags1;
    uint32_t Flags2;
    uint32_t StartVertex;
    uint32_t VertexCount;
};

class Tessellator
{
public:
    void GetMesh(unsigned meshIdx, TessMesh* mesh) const;

    char pad0[0x378];
    TessMesh** MeshPages;
};

// src: PC_PDB_2019 0x142373160
void Tessellator::GetMesh(unsigned meshIdx, TessMesh* mesh) const
{
    *mesh = MeshPages[meshIdx >> 4][meshIdx & 15];
    mesh->StartVertex = 0;
}

}}
}   // namespace f4m_142373160

// @f4 0x1423731c0
namespace f4m_1423731c0 {
struct Obj {
    char m_pad[0x360];
    int m_value;
};

int FUN_1423731c0(Obj* self) { return self->m_value; }
}   // namespace f4m_1423731c0

// @f4 0x1423731d0
namespace f4m_1423731d0 {
struct FUN_1423731d0_Entry
{
    uint32_t value;
    uint8_t  unk04[0x1c];
};

// Reasoned: the value of entry i (32-byte entries at 0x388).
struct FUN_1423731d0_Table
{
    uint32_t FUN_1423731d0(uint32_t index) const;

    uint8_t              unk000[0x388];
    FUN_1423731d0_Entry* entries; // 0x388
};

uint32_t FUN_1423731d0_Table::FUN_1423731d0(uint32_t index) const
{
    return entries[index].value;
}
}   // namespace f4m_1423731d0

// @f4 0x1423731f0
namespace f4m_1423731f0 {
uint32_t FUN_1423731f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x378);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) >> 4) * 8));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + (static_cast<uint64_t>((static_cast<uint32_t>(arg2) & 15)) * 0x1c) + 0x18);
    return value3;
}
}   // namespace f4m_1423731f0

// @f4 0x142373220
namespace f4m_142373220 {
// A 32-byte element whose first member is a pointer.
struct Element32_142373220
{
	void* m_value;  // 00
	void* unk08;
	void* unk10;
	void* unk18;
};

// An object whose array of 32-byte elements starts at the pointer held at +8.
struct Element32Owner_142373220
{
	void* unk00;
	Element32_142373220* m_elements;  // 08

	void* FUN_142373220(unsigned __int64 a_index);
};

// Returns the first member of element a_index.
void* Element32Owner_142373220::FUN_142373220(unsigned __int64 a_index)
{
	return m_elements[a_index].m_value;
}
}   // namespace f4m_142373220

// @f4 0x142373230
namespace f4m_142373230 {
struct Getter142373230 {
    void* f00;
    void* value08;
};

void* FUN_142373230(Getter142373230* self) {
    return self->value08;
}
}   // namespace f4m_142373230

// @f4 0x142373240
namespace f4m_142373240 {
// Object accessor: returns the pointer held at offset 8.
class Unk142373240 {
public:
    void* unk00;
    void* unk08;
    void* FUN_142373240();
};

void* Unk142373240::FUN_142373240() {
    return unk08;
}
}   // namespace f4m_142373240

// @f4 0x142373250
namespace f4m_142373250 {
// FUN_142373250 (0x142373250): returns the 8-byte member at offset 0x8.
// The class is not yet in include/ (owner unknown), so a stand-in class carries the
// layout; only the member's offset matters for this getter.  src: reasoned name
struct F4Block142373250 {
    void* unk00;  // offset 0x0
    void* unk08;  // offset 0x8

    void* FUN_142373250();
};

void* F4Block142373250::FUN_142373250() {
    return unk08;
}
}   // namespace f4m_142373250

// @f4 0x142373260
namespace f4m_142373260 {
struct Getter142373260 {
    void* f00;
    void* value08;
};

void* FUN_142373260(Getter142373260* self) {
    return self->value08;
}
}   // namespace f4m_142373260

// @f4 0x142373270
namespace f4m_142373270 {
struct ObjectWithPointer8 {
  void *unk00;
  void *pointer8;
};

void *FUN_142373270(ObjectWithPointer8 *object) { return object->pointer8; }
}   // namespace f4m_142373270

// @f4 0x142373280
namespace f4m_142373280 {
struct Getter142373280 {
    void* f00;
    void* value08;
};

void* FUN_142373280(Getter142373280* self) {
    return self->value08;
}
}   // namespace f4m_142373280

// @f4 0x142373290
namespace f4m_142373290 {
struct Getter142373290 {
    void* f00;
    void* value08;
};

void* FUN_142373290(Getter142373290* self) {
    return self->value08;
}
}   // namespace f4m_142373290

// @f4 0x1423732a0
namespace f4m_1423732a0 {
struct Getter1423732a0 {
    void* f00;
    void* value08;
};

void* FUN_1423732a0(Getter1423732a0* self) {
    return self->value08;
}
}   // namespace f4m_1423732a0

// @f4 0x1423732b0
namespace f4m_1423732b0 {
struct Getter1423732b0 {
    void* f00;
    void* value08;
};

void* FUN_1423732b0(Getter1423732b0* self) {
    return self->value08;
}
}   // namespace f4m_1423732b0

// @f4 0x1423732c0
namespace f4m_1423732c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1423732c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423732c0

// @f4 0x1423732d0
namespace f4m_1423732d0 {
struct Getter1423732d0 {
    void* f00;
    void* value08;
};

void* FUN_1423732d0(Getter1423732d0* self) {
    return self->value08;
}
}   // namespace f4m_1423732d0

// @f4 0x1423732e0
namespace f4m_1423732e0 {
// The holder whose second pointer field this accessor returns.
struct Holder {
    void* unk00;
    void* unk08;
};

// Return the pointer stored at offset 8 of the holder.
void* FUN_1423732e0(Holder* self)
{
    return self->unk08;
}
}   // namespace f4m_1423732e0

// @f4 0x1423732f0
namespace f4m_1423732f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1423732f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423732f0

// @f4 0x142373300
namespace f4m_142373300 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142373300(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373300

// @f4 0x142373310
namespace f4m_142373310 {
struct Object
{
    void *field00;
    void *value;
};

void *FUN_142373310(const Object *object)
{
    return object->value;
}
}   // namespace f4m_142373310

// @f4 0x142373320
namespace f4m_142373320 {
struct Getter142373320 {
    void* f00;
    void* value08;
};

void* FUN_142373320(Getter142373320* self) {
    return self->value08;
}
}   // namespace f4m_142373320

// @f4 0x142373330
namespace f4m_142373330 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142373330(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373330

// @f4 0x142373340
namespace f4m_142373340 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142373340(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373340

// @f4 0x142373350
namespace f4m_142373350 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142373350(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373350

// @f4 0x142373360
namespace f4m_142373360 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142373360(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373360

// @f4 0x142373370
namespace f4m_142373370 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142373370(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373370

// @f4 0x142373380
namespace f4m_142373380 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142373380(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373380

// @f4 0x142373390
namespace f4m_142373390 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142373390(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142373390

// @f4 0x1423733a0
namespace f4m_1423733a0 {
struct Object_1423733a0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1423733a0(const Object_1423733a0* object)
{
    return object->value;
}
}   // namespace f4m_1423733a0

// @f4 0x1423733b0
namespace f4m_1423733b0 {
// src: PC_PDB_2019 0x1423733b0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, template arguments, helper names)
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

            const T& operator[](unsigned __int64 index) const
            {
                return Pages[index >> Bits][index & ((1 << Bits) - 1)];
            }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested type, GetSrcBounds)
        class Tessellator : public TessBase
        {
        public:
            struct SrcVertexType
            {
                float x;
                float y;
            };

            void GetSrcBounds(float* x1, float* y1, float* x2, float* y2) const;

            uint8_t unknown008[0x68];
            ArrayPaged<SrcVertexType, 4, 16> SrcVertices;
        };

        void Tessellator::GetSrcBounds(float* x1, float* y1, float* x2, float* y2) const
        {
            // start from an empty box and grow it around every source vertex
            float lowX = 1e30f;
            float lowY = 1e30f;
            float highX = -1e30f;
            float highY = -1e30f;
            for (unsigned __int64 index = 0; index < SrcVertices.GetSize(); ++index)
            {
                SrcVertexType v = SrcVertices[index];
                if (v.x < lowX)
                    lowX = v.x;
                if (v.y < lowY)
                    lowY = v.y;
                if (v.x > highX)
                    highX = v.x;
                if (v.y > highY)
                    highY = v.y;
            }
            *x1 = lowX;
            *y1 = lowY;
            *x2 = highX;
            *y2 = highY;
        }
    }
}
}   // namespace f4m_1423733b0

// @f4 0x1423735b0
namespace f4m_1423735b0 {
namespace Scaleform
{
namespace Render
{
struct TessVertex
{
    float x;
    float y;
    uint16_t Idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint32_t unk10;
};

struct TessMesh;

class TessBase
{
public:
    virtual ~TessBase() {}
};

class Tessellator : public TessBase
{
public:
    struct TriangleType
    {
        uint32_t V[3];
        uint32_t E[3];
    };

    template <class T, int PageSh>
    struct ArrayPaged
    {
        uint64_t unk00[4];
        T** Pages;

        const T& operator[](size_t i) const
        {
            return Pages[i >> PageSh][i & ((1 << PageSh) - 1)];
        }
    };

    struct TrianglePageArray
    {
        uint64_t unk00[3];
        TriangleType** Pages;

        const TriangleType& operator[](size_t i) const
        {
            return Pages[i >> 4][i & 0xf];
        }
    };

    struct ArrayJaggedTriangles
    {
        uint64_t unk00;
        TrianglePageArray* Meshes;
    };

    virtual void GetTrianglesI16(unsigned int meshIdx, unsigned short* idx, unsigned int start, unsigned int num) const;

    uint8_t unk08[0x310];
    ArrayPaged<TessVertex, 4> MeshVertices;
    uint8_t unk340[0x40];
    ArrayJaggedTriangles MeshTriangles;
};

// src: PC_PDB_2019 0x1423735b0
void Tessellator::GetTrianglesI16(unsigned int meshIdx, unsigned short* idx, unsigned int start, unsigned int num) const
{
    for (unsigned int i = 0; i < num; ++i)
    {
        const TriangleType& tri = MeshTriangles.Meshes[meshIdx][start + i];
        *idx++ = MeshVertices[tri.V[0]].Idx;
        *idx++ = MeshVertices[tri.V[1]].Idx;
        *idx++ = MeshVertices[tri.V[2]].Idx;
    }
}
}
}
}   // namespace f4m_1423735b0

// @f4 0x1423736a0
namespace f4m_1423736a0 {
struct Obj {
    char m_pad[0x320];
    int m_value;
};

int FUN_1423736a0(Obj* self) { return self->m_value; }
}   // namespace f4m_1423736a0

// @f4 0x1423736b0
namespace f4m_1423736b0 {
// Tessellated vertex: position, index, two style words, flags and owning mesh.
struct TessVertex {
    float x;
    float y;
    uint32_t idx;
    uint16_t styles[2];
    uint16_t flags;
    uint16_t mesh;
};

// Output mesh state: its index and the next vertex to scan.
struct TessMesh {
    uint32_t meshIdx;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t startVertex;
};

// Paged array of vertices, 16 per page.
struct TessVertexPages {
    uint64_t size;
    uint64_t unk08;
    uint64_t unk10;
    TessVertex** pages;
    const TessVertex& operator[](uint64_t index) const { return pages[index >> 4][index & 15]; }
    uint64_t GetSize() const { return size; }
};

struct Tessellator {
    // The vertex pages sit at +0x320 of the tessellator.
    const TessVertexPages& GetMeshVertices() const {
        return *reinterpret_cast<const TessVertexPages*>(reinterpret_cast<const uint8_t*>(this) + 0x320);
    }
    uint32_t FUN_1423736b0(TessMesh* mesh, TessVertex* vertices, uint32_t count);
};

// Copies up to count vertices that belong to the mesh, advancing its scan position.
uint32_t Tessellator::FUN_1423736b0(TessMesh* mesh, TessVertex* vertices, uint32_t count) {
    uint32_t i = 0;
    while (i < count && mesh->startVertex < GetMeshVertices().GetSize()) {
        const TessVertex& vertex = GetMeshVertices()[mesh->startVertex];
        if (vertex.mesh == mesh->meshIdx)
            vertices[i++] = GetMeshVertices()[mesh->startVertex];
        ++mesh->startVertex;
    }
    return i;
}
}   // namespace f4m_1423736b0

// @f4 0x142373780
namespace f4m_142373780 {
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            bool Intersection(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy, float* x, float* y, float epsilon);
        }
    }
}

// Intersection point of lines AB and CD; false when they are (nearly) parallel.
// src: PC_PDB_2019 0x142373780
bool Scaleform::Render::Math2D::Intersection(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy, float* x, float* y, float epsilon)
{
    float na = (ay - cy) * (dx - cx) - (ax - cx) * (dy - cy);
    float den = (dy - cy) * (bx - ax) - (dx - cx) * (by - ay);

    if (float(fabs(den)) < epsilon)
        return false;

    float u = na / den;
    *x = ax + u * (bx - ax);
    *y = ay + u * (by - ay);
    return true;
}
}   // namespace f4m_142373780

// @f4 0x1423738b0
namespace f4m_1423738b0 {
extern "C" float FUN_142937ace(float x);

extern "C" float FUN_1423738b0(float x0, float y0, float x1, float y1, float px, float py)
{
    float dx = x1 - x0;
    float dy = y1 - y0;
    float len = FUN_142937ace(dy * dy + dx * dx);
    if (len == 0.0f) {
        float ex = px - x0;
        float ey = py - y0;
        return FUN_142937ace(ey * ey + ex * ex);
    }
    float nx = px - x1;
    float ny = py - y1;
    return (nx * dy - ny * dx) / len;
}
}   // namespace f4m_1423738b0

// @f4 0x1423739f0
namespace f4m_1423739f0 {
struct Entry_1423739f0
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Arena_1423739f0
{
    uint64_t count;                 // 0x00: low 4 bits = slot, rest = block
    uint64_t blocks;                // 0x08
    uint64_t pad10;
    Entry_1423739f0** table;        // 0x18
};

void InsertSplitArenaPointerTableBlock(void* const* self, uint64_t* arena, uint64_t block);

struct ArenaSet_1423739f0
{
    void* first;                    // 0x00
    Arena_1423739f0* arenas;        // 0x08

    void FUN_1423739f0(uint64_t index, const Entry_1423739f0* value);
};

void ArenaSet_1423739f0::FUN_1423739f0(uint64_t index, const Entry_1423739f0* value)
{
    Arena_1423739f0* arena = &arenas[index];
    uint64_t block = arena->count >> 4;
    if (block >= arena->blocks)
        InsertSplitArenaPointerTableBlock(&first, &arena->count, block);
    Entry_1423739f0* slot = &arena->table[block][arena->count & 0xf];
    *slot = *value;
    ++arenas[index].count;
}
}   // namespace f4m_1423739f0

// @f4 0x142373a90
namespace f4m_142373a90 {
struct IntegerBlockStorage
{
    void* owner;
    unsigned __int64 size;
    unsigned __int64 blockCount;
    void* allocator;
    int** blocks;
};

extern void FUN_142376090(IntegerBlockStorage* storage, unsigned __int64 blockIndex);

// src: reasoned name; appends an integer to segmented storage with eight integers per block.
void AppendIntegerToBlockStorage(IntegerBlockStorage* storage, const int* value)
{
    unsigned __int64 blockIndex = storage->size >> 3;
    if (blockIndex >= storage->blockCount)
        FUN_142376090(storage, blockIndex);
    unsigned int offset = static_cast<unsigned int>(storage->size) & 7;
    storage->blocks[blockIndex][offset] = *value;
    ++storage->size;
}
}   // namespace f4m_142373a90

// @f4 0x142373af0
namespace f4m_142373af0 {
extern "C" void FUN_142376130(void* self, uint64_t count);

struct Cls_142373af0 {
    uint8_t unk00[8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unk18[8];
    uint32_t** blocks;
};

extern "C" void FUN_142373af0(Cls_142373af0* self, uint32_t* value)
{
    uint64_t index = self->count >> 4;
    if (index >= self->capacity) {
        FUN_142376130(self, index);
    }
    uint32_t offset = static_cast<uint32_t>(self->count) & 0xF;
    uint32_t* block = self->blocks[index];
    block[offset] = *value;
    ++self->count;
}
}   // namespace f4m_142373af0

// @f4 0x142373b50
namespace f4m_142373b50 {
// A segmented array of pointers: 16 items per block.
struct BlockList142373b50 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void FUN_142373b50(void* const& item);
};
// Make room for block `block`.
void FUN_1423761d0(BlockList142373b50* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList142373b50::FUN_142373b50(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        FUN_1423761d0(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_142373b50

// @f4 0x142373bb0
namespace f4m_142373bb0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    uint64_t** blocks;
};

void FUN_142376270(Object* object, uint64_t blockIndex);

void FUN_142373bb0(Object* object, uint64_t* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
        FUN_142376270(object, blockIndex);
    object->blocks[blockIndex][(uint32_t)object->count & 0xf] = *value;
    object->count++;
}
}   // namespace f4m_142373bb0

// @f4 0x142373c10
namespace f4m_142373c10 {
struct QueuedItem;

// Queue of pointers stored in pages of 16.
struct PagedQueue
{
    void* header;
    size_t count;          // 0x08
    size_t pageCount;      // 0x10
    void* unk18;
    QueuedItem*** pages;   // 0x20

    void FUN_142376310(size_t page);
    void FUN_142373c10(QueuedItem* const* item);
};

// Appends the item, adding a page when the last one is full.
void PagedQueue::FUN_142373c10(QueuedItem* const* item)
{
    size_t page = count >> 4;
    if (page >= pageCount)
        FUN_142376310(page);
    pages[page][count & 15] = *item;
    ++count;
}
}   // namespace f4m_142373c10

// @f4 0x142373c70
namespace f4m_142373c70 {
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

void FUN_1423763b0(Object* object, uint64_t blockIndex);

void FUN_142373c70(Object* object, const Element* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
        FUN_1423763b0(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 0xf;
    object->blocks[blockIndex][slot] = *value;
    ++object->count;
}
}   // namespace f4m_142373c70

// @f4 0x142373cf0
namespace f4m_142373cf0 {
// A segmented array of pointers: 16 items per block.
struct BlockList142373cf0 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void FUN_142373cf0(void* const& item);
};
// Make room for block `block`.
void FUN_142376450(BlockList142373cf0* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList142373cf0::FUN_142373cf0(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        FUN_142376450(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_142373cf0

// @f4 0x142373d50
namespace f4m_142373d50 {
extern "C" void FUN_1423764f0(void* aOwner, size_t aIndex);

struct Elem {
    uint64_t first;
    uint64_t second;
};

struct Chunk {
    Elem items[16];
};

struct SegArray {
    void*   allocator;     // 0x00
    size_t  count;         // 0x08
    size_t  chunkCount;    // 0x10
    size_t  mapCapacity;   // 0x18
    Chunk** chunks;        // 0x20
};

void FUN_142373d50(SegArray* aThis, const Elem* aValue)
{
    size_t idx = aThis->count >> 4;
    if (idx >= aThis->chunkCount)
        FUN_1423764f0(aThis, idx);

    Chunk* chunk = aThis->chunks[idx];
    size_t slot = aThis->count & 0xf;
    chunk->items[slot].first = aValue->first;
    chunk->items[slot].second = aValue->second;
    ++aThis->count;
}
}   // namespace f4m_142373d50

// @f4 0x142373db0
namespace f4m_142373db0 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142376590(Container* container, uint64_t index);

void FUN_142373db0(Container* container, Element* source)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        FUN_142376590(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    Element* block = container->blocks[index];
    Element* dest = &block[slot];
    dest->unknown000 = source->unknown000;
    dest->unknown004 = source->unknown004;
    dest->unknown008 = source->unknown008;
    ++container->count;
}
}   // namespace f4m_142373db0

// @f4 0x142373e20
namespace f4m_142373e20 {
struct PackedRecord_142373e20 {
    uint32_t unk00;  
    uint32_t unk04;  
    uint32_t unk08;  
    uint32_t unk0c;  
    uint32_t unk10;  
    uint32_t unk14;  
    uint32_t unk18;  
    uint32_t unk1c;  
    uint32_t unk20;  
    uint32_t unk24;  
    uint32_t unk28;  
};

struct RecordBlock_142373e20 {
    PackedRecord_142373e20* records;  
};

struct RecordPool_142373e20 {
    uint64_t unk00;                    
    uint64_t count;                    
    uint64_t blockCapacity;            
    uint64_t unk18;                    
    RecordBlock_142373e20** blocks;    
};

void FUN_142376630(void* pool, uint64_t blockIndex);

void FUN_142373e20(RecordPool_142373e20* pool, const PackedRecord_142373e20* source)
{
    uint64_t blockIndex = pool->count >> 4;
    if (blockIndex >= pool->blockCapacity)
        FUN_142376630(pool, blockIndex);

    uint32_t slot = (uint32_t)pool->count & 0xf;
    PackedRecord_142373e20* block = (PackedRecord_142373e20*)pool->blocks[blockIndex];
    PackedRecord_142373e20* dest = block + slot;

    *dest = *source;
    pool->count++;
}
}   // namespace f4m_142373e20

// @f4 0x142373ec0
namespace f4m_142373ec0 {
struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_1423766d0(Object* object, uint64_t blockIndex);

void FUN_142373ec0(Object* object, const Element* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_1423766d0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    block[slot] = *value;
    ++object->count;
}
}   // namespace f4m_142373ec0

// @f4 0x142373f20
namespace f4m_142373f20 {
// A 32-byte queued record.
struct Record
{
    uint64_t data[4];
};

// Growable sequence stored in fixed blocks of 16 records.
struct BlockList
{
    uint64_t unk00;
    size_t count;        // 0x08
    size_t blockCount;   // 0x10
    uint64_t unk18;
    Record** blocks;     // 0x20

    void FUN_142373f20(const Record& record);
};

void FUN_142376770(BlockList* list, size_t blockIndex);

// Appends a record, adding a block first when the last one is full.
void BlockList::FUN_142373f20(const Record& record)
{
    size_t block = count / 16;
    if (block >= blockCount)
        FUN_142376770(this, block);
    blocks[block][count % 16] = record;
    ++count;
}
}   // namespace f4m_142373f20

// @f4 0x142373fa0
namespace f4m_142373fa0 {
struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142376810(Object* object, uint64_t blockIndex);

void FUN_142373fa0(Object* object, const Element* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_142376810(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    block[slot] = *value;
    ++object->count;
}
}   // namespace f4m_142373fa0
