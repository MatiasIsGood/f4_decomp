// src/f4staging/f4blk_142900000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x142905060
namespace f4m_142905060 {
namespace Umbra
{
    // Private stand-ins until include/ has the types; field names below are
    // ours, gaps are named by offset.
    struct Tome
    {
        uint8_t unknown000[0xb4];
        unsigned int unknown0b4;
        unsigned int unknown0b8;
    };

    struct Table
    {
        uint8_t unknown000[0x40];
        uint64_t base;
        uint8_t unknown048[4];
        unsigned int unknown04c;

        // src: reasoned
        void* getEntry(int i) const { return (void*)(base + (unknown04c + i * 32)); }
    };

    class MappedTome
    {
    public:
        int index;
        int unknown004;
        void* entry;
        uint64_t entryValue;
        Tome* tome;
        int start;
        int nextStart;
        int length;
        int unknown02c;

        // src: reasoned (constructors: the default record, and one filled from the tome tables)
        MappedTome() {}
        explicit MappedTome(Tome* t) : index(0), entry(0), entryValue((uint64_t)t), tome(t), start(0), nextStart(0), length(0) {}
        MappedTome(int i, void* e, Tome* t, int ns)
        {
            index = i;
            entry = e;
            entryValue = *(uint64_t*)e;
            this->tome = t;
            nextStart = ns;
            start = ((int*)((char*)t + t->unknown0b4))[i];
            length = ((int*)((char*)t + t->unknown0b8))[i + 1] - ns;
        }
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryState
    {
    public:
        void mapTome(MappedTome& mappedTome, int index);

    private:
        Tome* tome;
        Table* pTable;
        uint8_t unknown010[0xa0];
        MappedTome mappedTome;
    };

    // src: PDB 1.10.155 (class and method names)
    void QueryState::mapTome(MappedTome& mappedTome, int index)
    {
        MappedTome result;
        void* entry = (pTable != 0 && index != -1) ? pTable->getEntry(index) : 0;
        if (entry != 0)
        {
            result = MappedTome(index, entry, tome, ((int*)((char*)tome + tome->unknown0b8))[index]);
            mappedTome = result;
            this->mappedTome = result;
            return;
        }
        result = MappedTome(tome);
        mappedTome = result;
        this->mappedTome = result;
    }
}
}   // namespace f4m_142905060

// @f4 0x1429051c0
namespace f4m_1429051c0 {
// src: reasoned layouts (from this function's accesses and the verified sibling traversal 0x1429052e0)
struct TraversalBox
{
    float minimum[3];
    int32_t nodeIndex;
    float maximum[3];
    uint8_t side;
    uint8_t axis;
    uint16_t flags;
};

// In this traversal the entry's mask is a byte (the split call passes it as two byte arguments).
struct TraversalEntry
{
    TraversalBox box;
    uint32_t childFlags;
    uint8_t pointMask;
    uint8_t unk25[3];
};

// The split-plane table of the traversal: a float array stored at a byte offset from its base, with an element count.
// Q14: the table is read through this array object's element accessor (as in the verified sibling 0x1429052e0).
struct SplitArray
{
    const uint8_t* data;
    uint32_t offset;
    uint32_t unk24;
    int32_t count;

    int getSize() const { return count; }
    float get(int i) const { return ((const float*)(data + offset))[i]; }
};

struct TraversalStack
{
    uint8_t unk00[0x18];
    SplitArray splits;
    int32_t top;
    TraversalEntry entries[40];
};

// The flag at the end is cleared on each pass, as the sibling's initial-mask flag is.
struct BoxTraversal
{
    void* unk00;
    TraversalStack stack;
    bool useInitialMask;
};

void FUN_1428e1da0(TraversalStack* stack, int children, float split, bool replaceTop, uint8_t lowerMask,
                   uint8_t upperMask);

// src: reasoned name (unknown; pops entries off a box traversal stack until a leaf box, which it copies out, splitting
// non-leaf boxes at their stored or middle plane; the sibling of the verified 0x1429052e0)
bool FUN_1429051c0(BoxTraversal* query, TraversalBox* box)
{
    while (query->stack.top != -1)
    {
        if (query->useInitialMask)
            query->useInitialMask = false;

        TraversalStack* stack = &query->stack;
        bool found = false;
        if (stack->entries[stack->top].box.axis == 3)
        {
            *box = stack->entries[stack->top].box;
            found = true;
        }
        else
        {
            ptrdiff_t index = stack->top;
            // Q14: the game tests the top entry's axis a second time here before splitting it (as in 0x1429052e0).
            if (stack->entries[index].box.axis != 3)
            {
                const TraversalBox& split = stack->entries[index].box;
                float position;
                if (split.nodeIndex < stack->splits.getSize())
                    position = stack->splits.get(split.nodeIndex);
                else
                {
                    const int axis = split.axis;
                    position = (split.maximum[axis] + split.minimum[axis]) * 0.5f;
                }
                FUN_1428e1da0(stack, 3, position, true, stack->entries[index].pointMask,
                              stack->entries[index].pointMask);
                continue;
            }
        }

        --stack->top;
        if (found)
            return true;
    }
    return false;
}
}   // namespace f4m_1429051c0

// @f4 0x1429052e0
namespace f4m_1429052e0 {
struct QueryPoint
{
    float x;
    float y;
    float z;
};

struct TraversalBox
{
    float minimum[3];
    int32_t nodeIndex;
    float maximum[3];
    uint8_t side;
    uint8_t axis;
    uint16_t flags;
};

struct TraversalEntry
{
    TraversalBox box;
    uint32_t childFlags;
    uint32_t pointMask;
};

// The split-plane table of the traversal: a float array stored at a byte offset from its base, with an element count.
// Q14: the table is read through this array object's element accessor; spelling the same address in the caller
// gives another register for the byte offset.
struct SplitArray
{
    const uint8_t* data;
    uint32_t offset;
    uint32_t unk24;
    int32_t count;

    int getSize() const { return count; }
    float get(int i) const { return ((const float*)(data + offset))[i]; }
};

struct TraversalStack
{
    uint8_t unk00[0x18];
    SplitArray splits;
    int32_t top;
    TraversalEntry entries[40];
};

struct PointTraversal
{
    const QueryPoint* points;
    uint32_t unk08;
    uint32_t initialMask;
    TraversalStack stack;
    bool useInitialMask;
};

bool FUN_1429038b0(PointTraversal* query, TraversalStack** stack, uint32_t mask);
void FUN_142902270(TraversalStack* stack, int children, float split, bool replaceTop, uint32_t lowerMask,
                   uint32_t upperMask);

// src: reasoned name (unknown; pops entries off a box traversal stack until a leaf box holds query points, splitting
// non-leaf boxes at their stored or middle plane)
bool FUN_1429052e0(PointTraversal* query, TraversalBox* box, uint32_t* mask)
{
    while (query->stack.top != -1)
    {
        bool active;
        if (query->useInitialMask)
        {
            TraversalStack* current = &query->stack;
            active = FUN_1429038b0(query, &current, query->initialMask);
            query->useInitialMask = false;
        }
        else
        {
            TraversalStack* stack = &query->stack;
            TraversalEntry& entry = stack->entries[stack->top];
            uint32_t remaining = entry.pointMask;
            const float minX = entry.box.minimum[0];
            const float minY = entry.box.minimum[1];
            const float minZ = entry.box.minimum[2];
            const float maxX = entry.box.maximum[0];
            const float maxY = entry.box.maximum[1];
            const float maxZ = entry.box.maximum[2];
            uint32_t accepted = 0;
            int pointIndex = 0;
            while (remaining != 0 && pointIndex < 32)
            {
                unsigned long skipped;
                _BitScanForward(&skipped, remaining);
                pointIndex += skipped;
                const QueryPoint& point = query->points[pointIndex];
                if (point.x >= minX && point.x <= maxX && point.y >= minY && point.y <= maxY && point.z >= minZ &&
                    point.z <= maxZ)
                    accepted |= 1 << pointIndex;
                ++pointIndex;
                remaining >>= skipped + 1;
            }
            if (accepted != 0)
            {
                entry.pointMask = accepted;
                active = true;
            }
            else
                active = false;
        }

        TraversalStack* stack = &query->stack;
        bool found = false;
        if (active)
        {
            if (stack->entries[stack->top].box.axis == 3)
            {
                *box = stack->entries[stack->top].box;
                found = true;
                *mask = stack->entries[stack->top].pointMask;
            }
            else
            {
                ptrdiff_t index = stack->top;
                // Q14: the game tests the top entry's axis a second time here before splitting it.
                if (stack->entries[index].box.axis != 3)
                {
                    const TraversalBox& split = stack->entries[index].box;
                    float position;
                    if (split.nodeIndex < stack->splits.getSize())
                        position = stack->splits.get(split.nodeIndex);
                    else
                        position = (split.maximum[split.axis] + split.minimum[split.axis]) * 0.5f;
                    FUN_142902270(stack, 3, position, true, stack->entries[index].pointMask,
                                  stack->entries[index].pointMask);
                    continue;
                }
            }
        }

        --stack->top;
        if (found)
            return true;
    }
    return false;
}
}   // namespace f4m_1429052e0

// @f4 0x1429055a0
namespace f4m_1429055a0 {
// Umbra runtime: sets up the per-tome state of a query. It frees the two mappers of the
// previous tome, resets the stack allocator, and maps two bit arrays of the new tome.
// src: symbol map for QueryState (getTagManager reads the tag manager at A0), ImpTomeCollection (its
// constructor fills 30 and the result at 38), ImpTome, StackAlloc, TagManager, ArrayMapper, DataArray.
// The other class names, the method name and the field names are reasoned guesses.

namespace Umbra
{

class StackAlloc
{
public:
    void* allocate(size_t size, const char* info)
    {
        uint8_t* p = pCurrent;
        uint8_t* next = p + ((size + 15) & ~(size_t)15);
        if (next > pEnd)
            return NULL;
        pCurrent = next;
        return p;
    }
    void deallocate(void* ptr)
    {
        if (ptr)
            pCurrent = (uint8_t*)ptr;
    }
    void reset()
    {
        uiSize = pEnd - pStart;
        pCurrent = pStart;
    }

    StackAlloc* pParent;
    uint8_t* pStart;
    uint8_t* pEnd;
    uint8_t* pCurrent;
    size_t uiSize;
};

class TagManager
{
public:
    uint32_t uiUnknown00;   // meaning unknown
    int iTag;
};

// Saves the current tag and restores it on destruction.
struct ScopedTag
{
    ScopedTag(TagManager* pManager) : pManager(pManager)
    {
        int iTag = pManager->iTag;
        pManager->iTag = iTag + 1;
        iSavedTag = iTag;
    }
    ~ScopedTag()
    {
        if (pManager)
            pManager->iTag = iSavedTag;
    }

    TagManager* pManager;
    int iSavedTag;
};

// An array stored as an offset from a base pointer.
class DataArray
{
public:
    DataArray(const void* pBase, uint32_t uiOffset, int iElemSize, int iCount)
        : pBase(pBase), uiOffset(uiOffset), iElemSize(iElemSize), iCount(iCount) {}

    const void* getPtr() const
    {
        if (!uiOffset)
            return NULL;
        return (const uint8_t*)pBase + uiOffset;
    }

    const void* pBase;
    uint32_t uiOffset;
    int iElemSize;
    int iCount;
};

// Gives access to an array of a tome. With no cache it points straight at the data.
class ArrayMapper
{
public:
    ArrayMapper(StackAlloc* pAlloc, TagManager* pTags, int iElemSize)
        : pAllocator(pAlloc), kTag(pTags)
    {
        iElementSize = iElemSize;
    }

    void setArray(const DataArray& kArray)
    {
        pData = kArray.getPtr();
        iCount = kArray.iCount;
    }

    StackAlloc* pAllocator;     // 00
    const void* pData;          // 08
    const void* pSource;        // 10
    ScopedTag kTag;             // 18
    int iElementSize;           // 28
    int iUnknown2C;             // meaning unknown
    int iUnknown30;             // meaning unknown
    int iCount;                 // 34
};

// Tome data. Only the fields used here are named.
class ImpTome
{
public:
    enum { kVersion = 0x12 };   // name is a guess

    DataArray getFirstArray() const { return DataArray(this, uiFirstArrayOffset, 4, uiPackedCount >> 5); }
    DataArray getMatrix() const { return DataArray(this, uiMatrixOffset, 4, (iCellCount * iBitsPerCell + 31) >> 5); }

    uint16_t usVersion;         // 00
    uint16_t usUnknown02;       // meaning unknown
    uint32_t uiUnknown04;       // meaning unknown
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // meaning unknown
    uint64_t uiUnknown20;       // meaning unknown
    uint32_t uiUnknown28;       // meaning unknown
    uint32_t uiPackedCount;     // 2C: element count of the first array in the high 27 bits (name is a guess)
    uint64_t uiUnknown30;       // meaning unknown
    uint64_t uiUnknown38;       // meaning unknown
    uint64_t uiUnknown40;       // meaning unknown
    uint64_t uiUnknown48;       // meaning unknown
    uint64_t uiUnknown50;       // meaning unknown
    uint64_t uiUnknown58;       // meaning unknown
    uint64_t uiUnknown60;       // meaning unknown
    uint64_t uiUnknown68;       // meaning unknown
    uint64_t uiUnknown70;       // meaning unknown
    uint64_t uiUnknown78;       // meaning unknown
    uint64_t uiUnknown80;       // meaning unknown
    uint64_t uiUnknown88;       // meaning unknown
    int iCellCount;             // 90
    int iBitsPerCell;           // 94
    uint32_t uiMatrixOffset;    // 98: bit matrix, one row per cell (name is a guess)
    uint32_t uiUnknown9C;       // meaning unknown
    uint32_t uiFirstArrayOffset; // A0 (name is a guess)
};

// Tome collection data; the built tome sits at 40.
struct ImpTomeCollection
{
    uint64_t uiUnknown00;       // meaning unknown
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // meaning unknown
    uint64_t uiUnknown20;       // meaning unknown
    uint64_t uiUnknown28;       // meaning unknown
    bool bWideElements;         // 30: 8-byte elements in the first array (name is a guess)
    uint8_t ucUnknown31;        // meaning unknown
    uint16_t usUnknown32;       // meaning unknown
    uint32_t uiUnknown34;       // meaning unknown
    uint64_t uiUnknown38;       // meaning unknown
    const ImpTome* pTome;       // 40
};

// Set to the start of each new tome. Field meanings are unknown; the name is a guess.
struct TomeCursor
{
    TomeCursor(const ImpTome* pTome)
        : iUnknown00(0), pUnknown08(NULL), pTome10(pTome), pTome18(pTome),
          iUnknown20(0), iUnknown24(0), iUnknown28(0)
    {
    }

    int iUnknown00;             // meaning unknown
    const void* pUnknown08;     // meaning unknown
    const ImpTome* pTome10;     // set to the tome; meaning unknown
    const ImpTome* pTome18;     // set to the tome; meaning unknown
    int iUnknown20;             // meaning unknown
    int iUnknown24;             // meaning unknown
    int iUnknown28;             // meaning unknown
};

// Query state over one tome.
struct QueryState
{
    void setTome(const ImpTome* pTome, const ImpTomeCollection* pHolder);

    const ImpTome* pTome;       // 00
    const ImpTomeCollection* pHolder;  // 08
    ArrayMapper* pFirstMapper;  // 10
    uint64_t uiUnknown18;       // meaning unknown
    uint64_t uiUnknown20;       // meaning unknown
    uint64_t uiUnknown28;       // meaning unknown
    ArrayMapper* pMatrixMapper; // 30
    int iBitsPerCell;           // 38
    uint32_t uiUnknown3C;       // meaning unknown
    uint64_t uiUnknown40;       // meaning unknown
    StackAlloc kAllocator;      // 48
    uint64_t uiUnknown70;       // meaning unknown
    uint64_t uiUnknown78;       // meaning unknown
    uint64_t uiUnknown80;       // meaning unknown
    uint64_t uiUnknown88;       // meaning unknown
    uint64_t uiUnknown90;       // meaning unknown
    uint64_t uiUnknown98;       // meaning unknown
    TagManager kTagManager;     // A0
    uint64_t uiUnknownA8;       // meaning unknown
    TomeCursor kCursor;         // B0
};

}

using namespace Umbra;

// src: reasoned name (frees the mappers of the old tome, then maps the arrays of the new one)
void QueryState::setTome(const ImpTome* pNewTome, const ImpTomeCollection* pNewHolder)
{
    if (pMatrixMapper)
    {
        pMatrixMapper->~ArrayMapper();
        kAllocator.deallocate(pMatrixMapper);
    }
    if (pFirstMapper)
    {
        pFirstMapper->~ArrayMapper();
        kAllocator.deallocate(pFirstMapper);
    }
    kAllocator.reset();

    pTome = NULL;
    pHolder = NULL;
    pMatrixMapper = NULL;
    pFirstMapper = NULL;

    if (pNewHolder)
    {
        pHolder = pNewHolder;
        pNewTome = pNewHolder->pTome;
    }
    if (!pNewTome || pNewTome->usVersion != ImpTome::kVersion)
        return;
    pTome = pNewTome;

    pFirstMapper = new (kAllocator.allocate(sizeof(ArrayMapper), NULL))
        ArrayMapper(&kAllocator, &kTagManager, (pHolder ? pHolder->bWideElements : false) ? 8 : 4);
    pFirstMapper->setArray(pTome->getFirstArray());

    pMatrixMapper = new (kAllocator.allocate(sizeof(ArrayMapper), NULL)) ArrayMapper(&kAllocator, &kTagManager, 4);
    pMatrixMapper->setArray(pTome->getMatrix());

    iBitsPerCell = pTome->iBitsPerCell;
    kCursor = TomeCursor(pTome);
}
}   // namespace f4m_1429055a0

// @f4 0x142905790
namespace f4m_142905790 {
struct Arena_142905790 {
    void* owner;   // 00
    char* begin;   // 08
    char* end;     // 10
    char* cursor;  // 18
    size_t left;   // 20
};
struct Object_142905790 {
    char pad00[0x48];
    char fallback[0x28];    // 48
    Arena_142905790 arena;  // 70
    void* current;          // 98
};

// Sets up the arena over the buffer (16-aligned start), making it current; the fallback when there is no buffer.
void FUN_142905790(Object_142905790* object, char* buffer, size_t size)
{
    Arena_142905790* arena = &object->arena;
    char* begin = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(buffer) + 0xF) & ~static_cast<uintptr_t>(0xF));
    char* end = buffer + size;
    arena->end = end;
    arena->owner = 0;
    arena->begin = begin;
    arena->cursor = begin;
    arena->left = end - begin;
    if (buffer) {
        object->current = arena;
    } else {
        object->current = object->fallback;
    }
}
}   // namespace f4m_142905790

// @f4 0x1429057e0
namespace f4m_1429057e0 {
// mov eax, 3. // src: reasoned name

int FUN_1429057e0(void)
{
    return 3;
}
}   // namespace f4m_1429057e0

// @f4 0x1429057f0
namespace f4m_1429057f0 {
// mov eax, 3. // src: reasoned name

int FUN_1429057f0(void)
{
    return 3;
}
}   // namespace f4m_1429057f0

// @f4 0x142905800
namespace f4m_142905800 {
// mov eax, 1. // src: reasoned name

int FUN_142905800(void)
{
    return 1;
}
}   // namespace f4m_142905800

// @f4 0x142905810
namespace f4m_142905810 {
// True when bit index is set in the bit array.
bool FUN_142905810(const uint32_t* bits, int32_t index)
{
    return (bits[index >> 5] & (1 << (index & 0x1F))) != 0;
}
}   // namespace f4m_142905810

// @f4 0x142905830
namespace f4m_142905830 {
struct Walker;
void FUN_142902270(Walker* self, unsigned arg, float f, bool flag, int v1, int v2);

struct Segment {
    float from[3];
    int position;
    float to[3];
    char mode;
    unsigned char axis;
    char pad[6];
    int value;
};

extern float DAT_142c4b1a0;

struct SampleBuffer {
    char* data;
    unsigned baseOffset;
    int pad;
    int count;

    float Get(int i) const { return *(float*)(data + baseOffset + i * 4); }
};

struct Walker {
    char head[0x18];
    SampleBuffer samples;
    int current;
    Segment segments[4];

    float Sample() const {
        const Segment& s = segments[current];
        int pos = s.position;
        if (pos < samples.count)
            return samples.Get(pos);
        unsigned a = s.axis;
        return (s.to[a] + s.from[a]) * DAT_142c4b1a0;
    }
    void Advance(unsigned arg);
};

// FUN_142905830: reasoned name unknown
void Walker::Advance(unsigned arg) {
    if (arg == 0 || segments[current].axis == 3) {
        current--;
        return;
    }
    float f = Sample();
    int v = segments[current].value;
    FUN_142902270(this, arg, f, true, v, v);
}
}   // namespace f4m_142905830

// @f4 0x1429058e0
namespace f4m_1429058e0 {
// Does nothing (an empty override or callback).
void FUN_1429058e0()
{
}
}   // namespace f4m_1429058e0

// @f4 0x1429058f0
namespace f4m_1429058f0 {
// Does nothing (an empty override or callback).
void FUN_1429058f0()
{
}
}   // namespace f4m_1429058f0

// @f4 0x142905900
namespace f4m_142905900 {
// Does nothing (an empty override or callback).
void FUN_142905900()
{
}
}   // namespace f4m_142905900

// @f4 0x142905910
namespace f4m_142905910 {
struct Entry_142905910 {
    char data[0x28];
};
struct Header_142905910 {
    char pad00[0x30];
    int32_t count;              // 30
    char pad34[0x24];
    Entry_142905910 entries[1]; // 58
};

// The end of the entry array of the header the holder points to.
Entry_142905910* FUN_142905910(Header_142905910** holder)
{
    Header_142905910* header = *holder;
    return &header->entries[header->count];
}
}   // namespace f4m_142905910

// @f4 0x142905930
namespace f4m_142905930 {
namespace Umbra {

// Cell: a reference to one cell of a tome (-1 fields mean "none").
class Cell {
public:
    bool valid() const;  // src: modding community (Buffout 4 PDB)

private:
    int tomeIndex;
    int cellIndex;
};

// Tells whether the cell refers to a real tome and cell.
bool Cell::valid() const
{
    return tomeIndex != -1 && cellIndex != -1;
}

}  // namespace Umbra
}   // namespace f4m_142905930
