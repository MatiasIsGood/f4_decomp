// src/f4staging/f4blk_1424b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1424b4400
namespace f4m_1424b4400 {
enum MEM_CONTEXT
{
    MC_NM_DATA = 0x48
};

struct BSNavmeshVertex;
struct BSNavmeshEdgeExtraInfo;

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];      // 0x00
    unsigned short Triangles[3];     // 0x06
    float fHeight;                   // 0x0c
    unsigned int TriangleFlags;      // 0x10
    unsigned char ucTraversalFlags;  // 0x14
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }

    static void Release(T* apObj)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
        {
            delete apObj;
        }
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    ~BSTSmartPointer()
    {
        if (pPtr)
        {
            RefCountPolicy<T>::Release(pPtr);
        }
    }

    BSTSmartPointer& operator=(T* const& apPtr)
    {
        if (apPtr != pPtr)
        {
            if (apPtr)
            {
                RefCountPolicy<T>::Acquire(apPtr);
            }
            if (pPtr)
            {
                RefCountPolicy<T>::Release(pPtr);
            }
            pPtr = apPtr;
        }
        return *this;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT aContext)
        : uiOldContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = static_cast<uint32_t>(aContext);
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = uiOldContext;
    }

private:
    uint32_t uiOldContext;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();                                         // vftable slot 0
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;    // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles; // 0x28

    // Q14: GetMatchingEdge is defined earlier in BSNavmesh.cpp; noalias reflects intra-TU alias analysis that its out-params do not escape
    __declspec(noalias) bool GetMatchingEdge(unsigned short aTriangle, int aEdgeIndex, BSNavmesh*& arpOtherMesh, unsigned short& arOtherTriangle, int& arOtherEdgeIndex);

    BSNavmeshEdgeExtraInfo* SetEmptyEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex);
    void DeleteExtraEdgeInfo(unsigned short aEdgeInfoIndex);
    void ClearPortal(unsigned short aTriangle, int aEdgeIndex);
};

// src: PC_PDB_2019 0x1424b4400
void BSNavmesh::ClearPortal(unsigned short aTriangle, int aEdgeIndex)
{
    AutoMemContext memContext(MC_NM_DATA);
    BSTSmartPointer<BSNavmesh> spOtherMesh;
    unsigned short usotherTri = 0xFFFF;
    int iotherEdge = -1;

    BSNavmesh* pOtherMesh = nullptr;
    if (GetMatchingEdge(aTriangle, aEdgeIndex, pOtherMesh, usotherTri, iotherEdge))
    {
        spOtherMesh = pOtherMesh;
        spOtherMesh->SetEmptyEdgeExtraInfo(usotherTri, iotherEdge);
        BSNavmeshTriangle* pOtherTriangles = static_cast<BSNavmeshTriangle*>(spOtherMesh->Triangles.data);
        spOtherMesh->DeleteExtraEdgeInfo(pOtherTriangles[usotherTri].Triangles[iotherEdge]);
    }

    SetEmptyEdgeExtraInfo(aTriangle, aEdgeIndex);
    BSNavmeshTriangle* pTriangles = static_cast<BSNavmeshTriangle*>(Triangles.data);
    DeleteExtraEdgeInfo(pTriangles[aTriangle].Triangles[aEdgeIndex]);
}
}   // namespace f4m_1424b4400
