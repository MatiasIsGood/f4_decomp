// src/f4staging/f4blk_140740000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x140749f80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140749f80 {
#define BSTARRAY_SPECIAL_MEMBERS

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;   // name is a guess
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& left, const T& right) const
    {
        if (left > right)
            return 1;
        if (right > left)
            return -1;
        return 0;
    }
};

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

class TESForm
{
public:
    // Unknown virtuals keep their offsets in the primary table.
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void SetAltered(bool abAltered);

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class NavMeshInfoMap : public TESForm {};

class TES
{
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};
extern TES* DAT_145aa4288;   // the TES singleton

class TESChildCell
{
public:
    virtual ~TESChildCell();
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct NavMeshWarningData
{
    uint32_t uiUnknown00;        // meaning unknown
    uint16_t usTriangleA;        // name is a guess: a triangle index added to the delete list
    uint16_t usTriangleB;        // name is a guess: a triangle index added to the delete list
    uint64_t uiUnknown08;        // meaning unknown
};

class BSNavmeshCoverEdge
{
public:
    uint16_t usVertexA;   // name is a guess: tested against the vertex count
    uint16_t usVertexB;   // name is a guess: tested against the vertex count
    uint32_t uiFlags;     // name is a guess
};

struct BSNavmeshVertex;
struct BSNavmeshTriangle
{
    uint16_t vertices[3], edges[3];   // names are a guess: triangle corner and edge indices
    float uiUnknown0C;                // meaning unknown
    uint32_t flags;                   // name is a guess
    uint8_t uiUnknown14;              // meaning unknown
};

extern uint32_t DAT_1438a55d8;   // cover edge flag (meaning is a guess): first vertex index not used
extern uint32_t DAT_1438a55e8;   // cover edge flag (meaning is a guess): second vertex index not used
extern const uint32_t DAT_142cfe9f0[3];   // cover edge "has cover" mask, one per triangle edge

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    uint16_t QCoverEdgeCount() const;
    const BSNavmeshCoverEdge& QCoverEdge(uint16_t ausIndex) const;
    uint16_t GetCoverIndexForEdge(uint16_t ausTriangle, int aiEdge) const;

    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
};

extern SettingT<INISettingCollection> bINIGlobalNavMeshCheck;
extern SettingT<INISettingCollection> bINIGlobalNavMeshCheckDeleteWarningTriangles;

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    virtual void InitItemImpl();
    void ClearNavMesh(bool, bool);
    bool CheckNavMesh(bool, BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>*);
    void DeleteTriangle(uint16_t);
    void ClearCoverData(bool);
};

template <class T, class Functor, class Allocator>
uint32_t ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, uint32_t auiLow,
                                 uint32_t auiHigh)
{
    uint32_t left = auiLow;
    uint32_t right = auiHigh;
    const T& pivot = arArray[auiLow];
    while (left < right)
    {
        while (left < right && arFunctor(arArray[right], pivot) > 0)
            --right;
        while (left < right && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < right)
        {
            T& leftItem = arArray[left];
            T& rightItem = arArray[right];
            T temp = leftItem;
            leftItem = rightItem;
            rightItem = temp;
        }
    }
    T& lowItem = arArray[auiLow];
    T& rightItem = arArray[right];
    T temp = lowItem;
    lowItem = rightItem;
    rightItem = temp;
    return right;
}

template <class T, class Functor, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, uint32_t auiLow,
                             uint32_t auiHigh)
{
    if (auiLow < auiHigh)
    {
        uint32_t pivot = ArrayPartitionRecursive(arArray, arFunctor, auiLow, auiHigh);
        if (pivot > 0)
            ArrayQuickSortRecursive(arArray, arFunctor, auiLow, pivot - 1);
        if (pivot < arArray.size - 1)
            ArrayQuickSortRecursive(arArray, arFunctor, pivot + 1, auiHigh);
    }
}

template <class T, class Functor, class Allocator>
void ArrayQuickSort(BSTArray<T, Allocator>& arArray, const Functor& arFunctor)
{
    if (arArray.size > 1)
        ArrayQuickSortRecursive(arArray, arFunctor, 0, arArray.size - 1);
}

// src: PC_PDB_2019 0x140749f80
void NavMesh::InitItemImpl()
{
    // form flag bit 5: deleted, bit 1: altered (meaning is a guess)
    if (static_cast<bool>((iFormFlags >> 5) & 1))
    {
        bool altered = static_cast<bool>((DAT_145aa4288->GetNavMeshInfoMap()->iFormFlags >> 1) & 1);
        ClearNavMesh(false, true);
        DAT_145aa4288->GetNavMeshInfoMap()->SetAltered(altered);
    }

    if (!static_cast<bool>((iFormFlags >> 5) & 1))
    {
        if (bINIGlobalNavMeshCheck.uValue.b)
        {
            BSTArray<NavMeshWarningData, BSTArrayHeapAllocator> warningTriangles;
            CheckNavMesh(true, &warningTriangles);
            if (bINIGlobalNavMeshCheckDeleteWarningTriangles.uValue.b && warningTriangles.size)
            {
                BSTArray<uint16_t, BSScrapArrayAllocator> deleteTriangles;
                for (uint32_t i = 0; i < warningTriangles.size; ++i)
                {
                    if (warningTriangles[i].usTriangleA != 0xffff)
                        AddUnique(deleteTriangles, warningTriangles[i].usTriangleA);
                    if (warningTriangles[i].usTriangleB != 0xffff)
                        AddUnique(deleteTriangles, warningTriangles[i].usTriangleB);
                }
                ArrayQuickSort(deleteTriangles, ArrayQuickSortFunctor<uint16_t>());
                // highest index first, so the indices still to delete stay valid
                for (int i = deleteTriangles.size - 1; i != -1; --i)
                    DeleteTriangle(deleteTriangles[i]);
                SetAltered(true);
            }
        }
        else if (static_cast<bool>((iFormFlags >> 1) & 1))
        {
            CheckNavMesh(false, 0);
        }
    }

    bool valid = true;
    for (uint16_t i = 0; i < QCoverEdgeCount() && valid; ++i)
    {
        const BSNavmeshCoverEdge& edge = QCoverEdge(i);
        uint16_t vertexA = (edge.uiFlags & DAT_1438a55d8) ? 0xffff : edge.usVertexA;
        uint16_t vertexB = (edge.uiFlags & DAT_1438a55e8) ? 0xffff : edge.usVertexB;
        valid = (vertexA < Vertices.size || vertexA == 0xffff) && (vertexB < Vertices.size || vertexB == 0xffff);
    }

    for (uint16_t i = 0; i < Triangles.size && valid; ++i)
    {
        BSNavmeshTriangle& triangle = Triangles[i];
        for (uint32_t j = 0; j < 3 && valid; ++j)
            if ((triangle.flags & DAT_142cfe9f0[j]) > 0 && GetCoverIndexForEdge(i, j) >= QCoverEdgeCount())
                valid = false;
            else
                valid = true;
    }

    if (!valid)
        ClearCoverData(false);
}
}   // namespace f4m_140749f80
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
