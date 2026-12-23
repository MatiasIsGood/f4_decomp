// src/f4staging/f4blk_1424b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1424b6280
namespace f4m_1424b6280 {
void FUN_1424bb8f0();

void FUN_1424b6280(void)
{
    FUN_1424bb8f0();
    return;
}
}   // namespace f4m_1424b6280

// @f4 0x1424b6420
namespace f4m_1424b6420 {
struct Entry
{
    uint8_t unknown000[0x18];
    void* value;
};

struct SearchList
{
    uint8_t unknown000[0x100];
    Entry** entries;
    uint8_t unknown108[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_1424b6420(SearchList* list, SearchValue* target)
{
    uint32_t count = list->count;
    uint32_t index = 0;
    if (count != 0)
    {
        void* wanted = target->value;
        Entry** entries = list->entries;
        do
        {
            Entry* entry = *entries;
            if (entry->value == wanted)
                return (int)index;
            ++index;
            ++entries;
        } while (index < count);
    }
    return -1;
}
}   // namespace f4m_1424b6420

// @f4 0x1424b6460
namespace f4m_1424b6460 {
struct Object
{
    uint8_t unknown000[0x100];
    void** entries;
    uint8_t unknown108[0x8];
    uint32_t count;
};

struct Node
{
    uint8_t unknown000[0x18];
    void* value;
};

struct Key
{
    void* value;
};

int FUN_1424b6460(Object* object, Key* key, void** result)
{
    uint32_t index = 0;
    uint32_t count = object->count;
    if (count != 0)
    {
        void** entries = object->entries;
        void** cursor = entries;
        do
        {
            Node* node = (Node*)*cursor;
            if (node->value == key->value)
            {
                if (index == 0xffffffff)
                    break;
                *result = entries[index];
                return (int)index;
            }
            ++index;
            ++cursor;
        } while (index < count);
    }
    *result = 0;
    return -1;
}
}   // namespace f4m_1424b6460

// @f4 0x1424b64c0
namespace f4m_1424b64c0 {
template <class T>
struct SimpleArray_1424b64c0 : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        T* p;
        iterator(T* a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        T& operator*() const { return *p; }
    };
    iterator begin() { return iterator(!size ? 0 : (T*)data); }
    iterator end() { return iterator(!size ? 0 : (T*)data + size); }
};

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    unsigned int pad0c;
    unsigned int TriangleFlags;
    unsigned int pad14;

    unsigned short GetCoverCount() const { return (unsigned short)(TriangleFlags >> 13) & 7; }
};

class BSNavmeshObstacleUndoData
{
public:
    char pad00[0x38];
    SimpleArray_1424b64c0<unsigned short> DisabledTrianglesA;
    SimpleArray_1424b64c0<unsigned short> BoundsTrianglesA;
};

class BSNavmesh
{
public:
    unsigned int GetUndoDataMaxObstacleCount(BSNavmeshObstacleUndoData* apUndoData);

    char pad00[0x28];
    SimpleArray_1424b64c0<BSNavmeshTriangle> Triangles;
};

// src: PC_PDB_2019 0x1424b64c0
unsigned int BSNavmesh::GetUndoDataMaxObstacleCount(BSNavmeshObstacleUndoData* apUndoData)
{
    unsigned int uiMax = 0;
    for (SimpleArray_1424b64c0<unsigned short>::iterator it = apUndoData->DisabledTrianglesA.begin(), e = apUndoData->DisabledTrianglesA.end(); it != e; ++it)
    {
        unsigned short c = ((BSNavmeshTriangle*)Triangles.data)[*it].GetCoverCount();
        if (uiMax <= c)
            uiMax = c;
    }
    for (SimpleArray_1424b64c0<unsigned short>::iterator it = apUndoData->BoundsTrianglesA.begin(), e = apUndoData->BoundsTrianglesA.end(); it != e; ++it)
    {
        unsigned short c = ((BSNavmeshTriangle*)Triangles.data)[*it].GetCoverCount();
        if (uiMax <= c)
            uiMax = c;
    }
    return uiMax;
}
}   // namespace f4m_1424b64c0

// @f4 0x1424b6590
namespace f4m_1424b6590 {
struct Object;
struct Type1_118;
struct Local8;

struct Object
{
	char pad00[0x118];
	Type1_118* p118;
};

struct Member8_Type1_118
{
	char data[0x20];
	unsigned __int64 u20;
};

struct Type1_118
{
	char pad00[0x8];
	Member8_Type1_118 k8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void FUN_141b107a0(void*, unsigned int, unsigned int);
void FUN_1424baee0(void*, unsigned __int64, unsigned int, void*, unsigned __int64);

void FUN_1424b6590(Object* apThis, unsigned short auiArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	Member8_Type1_118* t = &apThis->p118->k8;
	FUN_141b107a0(&kLocal8, (unsigned short)auiArg1, 0);
	FUN_1424baee0(t, t->u20, kLocal8.u0, &auiArg1, auiArg2);
}
}   // namespace f4m_1424b6590

// @f4 0x1424b6fa0
namespace f4m_1424b6fa0 {
struct Record_1424b6fa0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90, field98, fielda0, fielda8, fieldb0, fieldb8, fieldc0, fieldc8;
    unsigned int value;
};

// src: reasoned - squares the record's 32-bit value with unsigned wrapping.
unsigned int GetSquaredValue(const Record_1424b6fa0* record)
{
    return record->value * record->value;
}
}   // namespace f4m_1424b6fa0

// @f4 0x1424b6fb0
namespace f4m_1424b6fb0 {
struct Object;

struct Object
{
	char pad00[0xd0];
	unsigned int ud0;
	char padd4[0x24];
	unsigned __int64 uf8;
};



unsigned __int64 FUN_1424b6fb0(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->ud0 * apThis->ud0;
	if ((unsigned int)auiArg1 >= (v0))
	{
	return 0;
	}
	return apThis->uf8 + (((unsigned __int64)((unsigned int)auiArg1) * 3) * 8);
}
}   // namespace f4m_1424b6fb0

// @f4 0x1424b6fe0
namespace f4m_1424b6fe0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct NavmeshGrid {
    unsigned int width;
    char unknown04[0x24];
    BSTArray<unsigned short, BSTArrayHeapAllocator>* cells;

    const BSTArray<unsigned short, BSTArrayHeapAllocator>* GetTriangles(unsigned int row,
                                                                        unsigned int column) const {
        const unsigned int rowStart = row * width;
        return &cells[rowStart + column];
    }
};

class BSNavmesh {
public:
    const BSTArray<unsigned short, BSTArrayHeapAllocator>* GetTrianglesForGridCell(unsigned int row,
                                                                                  unsigned int column) const;

private:
    char unknown00[0xD0];
    NavmeshGrid triangleGrid;
};

// src: PC_PDB_2019 0x1424b6fe0
const BSTArray<unsigned short, BSTArrayHeapAllocator>* BSNavmesh::GetTrianglesForGridCell(
    unsigned int row, unsigned int column) const {
    return triangleGrid.GetTriangles(row, column);
}
}   // namespace f4m_1424b6fe0
