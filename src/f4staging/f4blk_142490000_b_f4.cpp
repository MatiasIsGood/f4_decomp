// src/f4staging/f4blk_142490000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x14249b1f0
namespace f4m_14249b1f0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
};

extern void FUN_141b10d00(BSTArrayBase*);
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
public:
    BSTArray() { FUN_141b10d00(this); }
};

struct PathEndpoint {
    unsigned char triangleLocation[32];
    void* pathData;
    PathEndpoint() : pathData(nullptr) {}
};
struct SegmentTriangle;
struct SegmentEdge;
struct TrianglePathSegment {
    PathEndpoint start, end;
    BSTArray<SegmentTriangle, BSScrapArrayAllocator> triangles;
    BSTArray<SegmentEdge, BSScrapArrayAllocator> edges;
};
template<>
// src: PC_PDB_2019 0x14249b1f0
void BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    TrianglePathSegment* next = static_cast<TrianglePathSegment*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) TrianglePathSegment;
}
}   // namespace f4m_14249b1f0

// @f4 0x14249b410
namespace f4m_14249b410 {
struct BSNavmeshTriangle {
	unsigned short Vertices[3];
	unsigned short Triangles[3];
	float fHeight;
	unsigned int TriangleFlags;
	unsigned char ucTraversalFlags;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		T* p = pPtr;
		if (p && _InterlockedExchangeAdd(&p->uiRefCount, -1) - 1 == 0)
			delete p;
	}
	T* operator->() const { return pPtr; }
	T* pPtr;
};

class BSNavmesh {
public:
	virtual ~BSNavmesh();
	volatile long uiRefCount;
	char pad0c[0x28 - 0x0c];
	BSNavmeshTriangle* pTriangles;
	unsigned int uiTrianglesCapacity;
	unsigned int uiTrianglesSize;

	bool GetMatchingTri(unsigned short ausTri, int aiEdge, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspMesh, unsigned short& arusTri);
};

__declspec(noalias) bool TraversalFlagsAreCompatible(unsigned char a, unsigned char b);

// src: PC_PDB_2019 0x14249b410 (`anonymous namespace'::GatherOpenEdges)
bool FUN_14249b410(BSNavmesh* apNavmesh, unsigned short ausTri, int aiEdge, const BSNavmeshTriangle& arTriangle, unsigned char aucActorTraversalFlags)
{
	bool bOpen = arTriangle.Triangles[aiEdge] == 0xFFFF;
	if (!bOpen) {
		bOpen = true;
		BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spotherMesh;
		unsigned short usotherTri = 0xFFFF;
		if (apNavmesh->GetMatchingTri(ausTri, aiEdge, spotherMesh, usotherTri)) {
			const BSNavmeshTriangle* pTri = &spotherMesh->pTriangles[usotherTri];
			if (pTri)
				bOpen = !TraversalFlagsAreCompatible(aucActorTraversalFlags, pTri->ucTraversalFlags);
		}
	}
	return bOpen;
}
}   // namespace f4m_14249b410
