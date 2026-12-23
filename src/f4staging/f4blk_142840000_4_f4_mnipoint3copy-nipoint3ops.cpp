// src/f4staging/f4blk_142840000_4_f4_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiTransform.h"

// @f4 0x1428444a0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1428444a0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiColorA;
class BSFadeNode;
class BSMergeInstancedTriShape;
class BSPackedCombinedGeomDataExtra;

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// Bounding sphere for the merged geometry.
struct NiBound {
    NiPoint3 kCenter;
    union {
        float fRadius;
        int iRadiusAsInt;
    };
};

struct NiRTTI;

class BSShaderMaterial {
  public:
    char pad00[0x30];
    int iRefCount;
    char pad34[0x84];
    float fLookupScale;
};

class BSShaderProperty {
  public:
    struct VTable {
        const void *beforeRTTI[2];
        const NiRTTI *(*GetRTTI)(const BSShaderProperty *);
        const void *beforeMaterialType[51];
        int (*GetMaterialType)(const BSShaderProperty *);
    };
    const VTable *vtable;
    const NiRTTI *GetRTTI() const { return vtable->GetRTTI(this); }
    int GetMaterialType() const { return vtable->GetMaterialType(this); }
    char pad08[0x28];
    unsigned __int64 uiFlags; // 0x30
    char pad38[0x20];
    BSShaderMaterial *pMaterial; // 0x58

    bool GetFlag(unsigned __int64 auiMask) const { return (uiFlags & auiMask) > 0; }
};

struct TriShapeRendererData {
    unsigned __int64 uiVertexDesc; // 0x0
    void *pVB;                     // 0x8
    void *pIB;                     // 0x10
};

class BSStaticTriShapeDB {
  public:
    struct CpuBuffer;
};

typedef BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator AlignedAllocator;

// SetAllocSize receives the aligned allocator's functor and the current capacity.
extern const void *DAT_142c6b140[];
struct AlignedAllocatorFunctor {
    const void **vtable;
    BSTAlignedHeapArrayAllocatorBase *allocator;
};
struct BoundsArray {
    AlignedAllocator allocator;
    BSTArrayBase kBase;
    void SetAllocSize(unsigned auiSize) {
        AlignedAllocatorFunctor functor = {DAT_142c6b140, &allocator};
        kBase.SetAllocSize(reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(functor), allocator.iAllocSize,
                           auiSize, sizeof(NiBound));
    }
};

class BSFadeNode {
  public:
    char pad000[0x180];
    BoundsArray MergedGeomBounds; // 0x180
};

// Both descriptor calls receive the shape unchanged at its geometry base.
extern unsigned __int64 FUN_141bb1620(const BSMergeInstancedTriShape *self); // BSGeometry::GetVertexDesc
extern void FUN_141bb1600(BSMergeInstancedTriShape *self,
                          unsigned __int64 auiVertexDesc);                    // BSGeometry::SetVertexDesc
extern unsigned int FUN_142845600(const BSPackedCombinedGeomDataExtra *self); // CalculateBestIndexAlignment
extern void *FUN_14285a090(unsigned int auiSize); // BSMeshCombinerUtility::TryScrapAlloc
extern void FUN_14285a120(void *apMem);           // BSMeshCombinerUtility::TryScrapFree
extern unsigned __int64 FUN_141d2cdb0(const unsigned char *apSource, unsigned __int64 aDesc, unsigned int aNumVerts,
                                      const NiColorA &arColorC, unsigned char *apDest);
extern void FUN_1427bc3e0(BSShaderProperty *self, unsigned int aiFlag, bool abSetFlag);
// The result supplies the descriptor and both buffer pointers.
extern TriShapeRendererData *FUN_141d0bc70(void *self, unsigned int &arDataSize, void *apVertexData,
                                           unsigned __int64 auiVertexDesc, unsigned short *apIndices,
                                           unsigned int auiIndexCount);
extern void FUN_141cd81a0(BSMergeInstancedTriShape *self, void *apShapeData, unsigned int aShapeCount);
extern void FUN_141cd81f0(BSMergeInstancedTriShape *self, void *apLookupTableData, unsigned int aDataSize);
extern void FUN_1427bc560(BSShaderProperty *self, BSShaderMaterial *apMaterial, bool abUnique);
extern void FUN_141d0db90(void *self, void *apBuffer);
extern void FUN_141d0dca0(void *self, void *apBuffer);
extern void FUN_141cd80d0(BSMergeInstancedTriShape *self, unsigned __int64 aVertexDesc,
                          unsigned int aIndexAlignment);
extern void FUN_141d097b0(void *apBuffer, bool aShouldEscalateRequest);
// The second argument is the newly created renderer object. The shape is passed without a base adjustment.
extern void FUN_141bb15e0(BSMergeInstancedTriShape *self, TriShapeRendererData *apData);
// The object base for RemoveExtraData has the same address as the shape.
extern bool FUN_141b97a60(BSMergeInstancedTriShape *self, const BSFixedString &kKey);

extern char DAT_1461e0900[]; // BSGraphics::Renderer instance
extern const NiColorA DAT_143848ca0;
extern const BSFixedString DAT_146723180;
extern const NiRTTI DAT_146721908;
extern const NiPoint3 DAT_145c08da0;

struct BSTObjectArenaScrapAllocBase {
    void *pArena;
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned int auiSize) const;
    void Deallocate(void *apBlock) const;
};

extern void FUN_14283ecb0(void *self, void *appNode, void *arFunctor,
                          bool abFreeMemory); // BSTBTreePolicy::ClearNode<NoOpFunctor>

// Mesh offsets are stored in a tree with 128-byte nodes.
struct MeshOffsetsTree {
    struct Node {
        struct Entry {
            const void *source;
            unsigned short offset;
        };
        Entry kEntries[4];
        Node *pChildren[5]; // 0x40
        unsigned uiCount;   // 0x68
        char pad6c[0x14];
    };
    struct NoOpFunctor {};

    BSTObjectArenaScrapAlloc kAlloc; // 0x0
    unsigned uiSize;                 // 0x8
    unsigned uiCapacity;             // 0xc
    Node *pRoot;                     // 0x10
    Node *pFree;                     // 0x18

    Node *NewNode() {
        Node *pnode = static_cast<Node *>(kAlloc.Allocate(sizeof(Node)));
        pnode->uiCount = 0;
        pnode->pChildren[0] = 0;
        return pnode;
    }

    MeshOffsetsTree() : uiSize(0), uiCapacity(4), pRoot(0), pFree(0) { pRoot = NewNode(); }

    ~MeshOffsetsTree() {
        Node *proot = pRoot;
        if (proot) {
            NoOpFunctor functor;
            unsigned uicount = proot->uiCount;
            if (uicount) {
                Node **ppchild = proot->pChildren;
                do {
                    FUN_14283ecb0(this, ppchild, &functor, true);
                    ++ppchild;
                } while (--uicount);
                FUN_14283ecb0(this, ppchild, &functor, true);
            }
            kAlloc.Deallocate(proot);
            uiCapacity -= 4;
        }
        Node *pfree = pFree;
        pRoot = 0;
        while (pfree) {
            Node *pblock = pfree;
            pfree = pfree->pChildren[0];
            kAlloc.Deallocate(pblock);
        }
        uiSize = 0;
    }
};

class BSMergeInstancedTriShape {
  public:
    struct ShapeData {
        NiTransform transform;
        float color;
    };

    char pad000[0x60];
    NiPoint3 kLocalTranslate; // 0x60
    char pad06c[0x9c];
    unsigned __int64 uiFlags; // 0x108
    char pad110[0x1c];
    float fWorldBoundRadius; // 0x12c
    char pad130[0x8];
    BSShaderProperty *pShaderProperty; // 0x138
    char pad140[0x10];
    unsigned __int64 uiVertexDesc; // 0x150
    char pad158[0x8];
    unsigned int uiTotalAlignedTris; // 0x160
    unsigned short usNumVerts;       // 0x164
    char pad166[0x3a];
    unsigned int uiLODTris[3]; // 0x1a0

    unsigned int GetVertexSize() const { return static_cast<unsigned int>(uiVertexDesc << 2) & 0x3c; }
};

static __forceinline unsigned int GetAttributeOffset(unsigned __int64 auiDesc, unsigned int auiAttribute) {
    return static_cast<unsigned int>(auiDesc >> (auiAttribute * 4 - 2)) & 0x3c;
}

static __forceinline void SetAttributeOffset(unsigned __int64 &aruiDesc, unsigned int auiAttribute,
                                             unsigned int auiOffset) {
    aruiDesc = (aruiDesc & ~(0xfui64 << (auiAttribute * 4))) |
               (static_cast<unsigned __int64>(auiOffset) << (auiAttribute * 4 - 2));
}

static __forceinline bool HasAttribute(unsigned __int64 auiDesc, unsigned int auiAttribute) {
    return (auiDesc & (0x401ui64 << (auiAttribute + 43))) != 0;
}

static __forceinline void ShiftAttribute(unsigned __int64 &aruiNewDesc, unsigned __int64 auiDesc,
                                         unsigned int auiAttribute) {
    if (HasAttribute(auiDesc, auiAttribute))
        SetAttributeOffset(aruiNewDesc, auiAttribute, GetAttributeOffset(auiDesc, auiAttribute) - 8);
}

class BSPackedCombinedGeomDataExtra {
  public:
    struct GeomData {
        NiTransform transform;
        NiBound bound;
        float color;
    };

    struct ShapeData {
        const BSTArray<GeomData, AlignedAllocator> *instances;
        unsigned int uiLODTris[3];
        unsigned int startIndex[3];
        unsigned int uiNumVerts;
    };

    struct ShapeArray : BSTArray<ShapeData, BSTArrayHeapAllocator> {
        const ShapeData *items() const { return static_cast<const ShapeData *>(data); }
        const ShapeData &operator[](unsigned index) const { return items()[index]; }
        bool empty() const { return size == 0; }
        struct iterator {
            const ShapeData *p;
            iterator(const ShapeData *a) : p(a) {}
            const ShapeData *operator->() const { return p; }
            iterator &operator++() {
                ++p;
                return *this;
            }
            bool operator!=(const iterator &other) const { return p != other.p; }
        };
        iterator begin() const { return empty() ? 0 : items(); }
        iterator end() const { return empty() ? 0 : items() + size; }
    };

    struct MapEntry {
        const BSStaticTriShapeDB::CpuBuffer *pKey; // 0x0
        unsigned int uiValue;                      // 0x8
        MapEntry *pNext;                           // 0x10
    };

    struct MapIterator {
        MapEntry *pEntry;
        MapEntry *pEnd;
        MapIterator(MapEntry *first, unsigned capacity) : pEntry(0), pEnd(0) {
            if (first) {
                pEntry = first;
                pEnd = first + capacity;
                while (atEmpty())
                    ++pEntry;
            }
        }
        explicit MapIterator(MapEntry *last) : pEntry(last), pEnd(last) {}
        bool atEmpty() const { return pEntry < pEnd && !pEntry->pNext; }
        MapIterator &operator++() {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const MapIterator &arOther) const { return pEntry != arOther.pEntry; }
    };

    struct Map {
        void *pHashPolicy;
        unsigned int uiTraits;
        unsigned int uiCapacity; // 0xc
        unsigned int uiFree;
        unsigned int uiGood;
        MapEntry *pSentinel; // 0x18
        void *pAllocator;
        MapEntry *pEntries; // 0x28

        template <class F> __forceinline void ForEach(const F &func, const ShapeArray &shapes) const {
            MapIterator it = begin();
            MapIterator itEnd = end();
            unsigned iresult = 1;
            while (it != itEnd && iresult == 1) {
                iresult = func.Visit(it.pEntry->pKey, it.pEntry->uiValue, shapes);
                ++it;
            }
        }
        MapIterator begin() const { return MapIterator(pEntries, uiCapacity); }
        MapIterator end() const { return MapIterator(pEntries ? pEntries + uiCapacity : 0); }
    };

    // Each buffer contributes to the same running vertex and index totals.
    struct MergeFunctor {
        unsigned int &lodIndex;
        MeshOffsetsTree &meshOffsets;
        unsigned short &currentShapeIndex;
        unsigned int &vertexSize;
        unsigned char *&pvertexBuffer_current;
        unsigned int &bestIndexAlignment;
        unsigned short *&pindexBuffer_current;
        unsigned int &totalIndexBeingCopied;
        unsigned short *&pCurrentShapeId;
        unsigned int &indexOffset;
        bool &firstBoundToMerge;
        NiBound &mergedObjectBounds;
        BSFadeNode *&apFadeNode;
        BSMergeInstancedTriShape::ShapeData *&pshapeDatas;
        bool &doColor;
        template <class Array>
        unsigned Visit(const BSStaticTriShapeDB::CpuBuffer *buffer, unsigned index, const Array &array) const {
            return FUN_142846f10(this, buffer, array[index]);
        }
    };

    char pad00[0x18];
    Map DataMap; // 0x18
    char pad48[0x30];
    ShapeArray ShapeDataA; // 0x78

    void BuildMergeInstancedTriShapeData(BSMergeInstancedTriShape &arShape, BSFadeNode *apFadeNode) const;
};

extern unsigned FUN_142846f10(const BSPackedCombinedGeomDataExtra::MergeFunctor *self,
                              const BSStaticTriShapeDB::CpuBuffer *apRendererData,
                              const BSPackedCombinedGeomDataExtra::ShapeData &arShapeData);

// src: PC_PDB_2019 0x1428444a0
void BSPackedCombinedGeomDataExtra::BuildMergeInstancedTriShapeData(BSMergeInstancedTriShape &arShape,
                                                                    BSFadeNode *apFadeNode) const {
    MemoryContext context(0x2c);
    unsigned __int64 uidesc = FUN_141bb1620(&arShape);
    unsigned int vertexSize = arShape.GetVertexSize();
    unsigned __int64 uiprecision = uidesc & 0x40100000000000ui64;
    // A compact position frees eight bytes before the remaining vertex attributes.
    if (uiprecision == 0x40100000000000ui64 || !uiprecision) {
        unsigned __int64 uinewDesc = uidesc & ~0x40000000000000ui64;
        ShiftAttribute(uinewDesc, uidesc, 2);
        ShiftAttribute(uinewDesc, uidesc, 3);
        ShiftAttribute(uinewDesc, uidesc, 4);
        ShiftAttribute(uinewDesc, uidesc, 5);
        ShiftAttribute(uinewDesc, uidesc, 6);
        ShiftAttribute(uinewDesc, uidesc, 7);
        ShiftAttribute(uinewDesc, uidesc, 8);
        ShiftAttribute(uinewDesc, uidesc, 9);
        ShiftAttribute(uinewDesc, uidesc, 10);
        vertexSize -= 8;
        uinewDesc = (uinewDesc & ~0xfui64) | (((static_cast<unsigned int>(uidesc << 2) & 0x3c) - 8 + 3) >> 2);
        uidesc = uinewDesc;
        FUN_141bb1600(&arShape, uidesc);
    }

    const unsigned initialVertexSize = vertexSize;
    unsigned int uitotalIndices = 0;
    unsigned int uishapeCount = 0;
    unsigned int uitotalTris = 0;
    unsigned int uitotalVerts = 0;
    unsigned int bestIndexAlignment = FUN_142845600(this);
    // Each level has its own index range. All levels share the vertex buffer.
    for (unsigned int uilod = 0; uilod < 3; ++uilod) {
        unsigned int uilodTris = 0;
        for (ShapeArray::iterator pshape = ShapeDataA.begin(), pend = ShapeDataA.end(); pshape != pend; ++pshape) {
            if (uilod == 0)
                uitotalVerts += pshape->uiNumVerts;
            unsigned int uitris = pshape->uiLODTris[uilod];
            if (uitris) {
                const unsigned int uiinstances = pshape->instances->size;
                const unsigned int padded = ((uitris - 1) / bestIndexAlignment + 1) * bestIndexAlignment;
                const unsigned int uialigned = padded * uiinstances;
                uishapeCount += uiinstances;
                uilodTris += uialigned;
                uitotalIndices += padded * 3 * uiinstances;
            }
        }
        uitotalTris += uilodTris;
        arShape.uiLODTris[uilod] = uilodTris;
    }

    unsigned char *pvertexBuffer = static_cast<unsigned char *>(FUN_14285a090(uitotalVerts * initialVertexSize));
    unsigned short *pindexBuffer = static_cast<unsigned short *>(FUN_14285a090(uitotalIndices * 2));
    unsigned int uishapeIdSize = uitotalTris / bestIndexAlignment * 2;
    if (uishapeIdSize & 3)
        uishapeIdSize += 2;
    unsigned short *pshapeIds = static_cast<unsigned short *>(FUN_14285a090(uishapeIdSize));

    unsigned int totalIndexBeingCopied = 0;
    unsigned short currentShapeIndex = 0;
    unsigned char *pvertexBuffer_current = pvertexBuffer;
    unsigned short *pindexBuffer_current = pindexBuffer;
    MeshOffsetsTree meshOffsets;

    if (apFadeNode)
        apFadeNode->MergedGeomBounds.SetAllocSize(uishapeCount);

    NiBound mergedObjectBounds;
    mergedObjectBounds.kCenter = DAT_145c08da0;
    mergedObjectBounds.iRadiusAsInt = 0;
    bool firstBoundToMerge = true;
    BSShaderProperty *pproperty = arShape.pShaderProperty;
    bool doColor = pproperty && pproperty->GetRTTI() == &DAT_146721908 &&
                   (pproperty->GetFlag(0x10) || pproperty->GetFlag(0x20));

    BSMergeInstancedTriShape::ShapeData *pshapeDatas = static_cast<BSMergeInstancedTriShape::ShapeData *>(
        FUN_14285a090(uishapeCount * sizeof(BSMergeInstancedTriShape::ShapeData)));
    unsigned int indexOffset = 0;
    unsigned short *pCurrentShapeId = pshapeIds;
    for (unsigned int lodIndex = 0; lodIndex < 3; ++lodIndex) {
        MergeFunctor functor = {lodIndex,
                                meshOffsets,
                                currentShapeIndex,
                                vertexSize,
                                pvertexBuffer_current,
                                bestIndexAlignment,
                                pindexBuffer_current,
                                totalIndexBeingCopied,
                                pCurrentShapeId,
                                indexOffset,
                                firstBoundToMerge,
                                mergedObjectBounds,
                                apFadeNode,
                                pshapeDatas,
                                doColor};
        DataMap.ForEach(functor, ShapeDataA);
    }

    for (unsigned int uishape = 0; uishape < uishapeCount; ++uishape)
        pshapeDatas[uishape].transform.m_Translate -= mergedObjectBounds.kCenter;

    if (doColor && !HasAttribute(uidesc, 6)) {
        vertexSize += 4;
        unsigned char *pcolored = static_cast<unsigned char *>(FUN_14285a090(uitotalVerts * vertexSize));
        uidesc = FUN_141d2cdb0(pvertexBuffer, uidesc, uitotalVerts, DAT_143848ca0, pcolored);
        FUN_14285a120(pvertexBuffer);
        pvertexBuffer = pcolored;
        FUN_1427bc3e0(pproperty, 0x25, true);
    }

    unsigned int uitotalSize = uitotalVerts * vertexSize;
    TriShapeRendererData *ptriShape =
        FUN_141d0bc70(DAT_1461e0900, uitotalSize, pvertexBuffer, uidesc, pindexBuffer, uitotalIndices);
    arShape.usNumVerts = static_cast<unsigned short>(uitotalVerts);
    arShape.uiTotalAlignedTris = uitotalTris;
    FUN_141cd81a0(&arShape, pshapeDatas, uishapeCount);
    FUN_141cd81f0(&arShape, pshapeIds, uishapeIdSize);
    FUN_14285a120(pvertexBuffer);
    FUN_14285a120(pindexBuffer);
    FUN_14285a120(pshapeIds);
    FUN_14285a120(pshapeDatas);

    if (doColor && pproperty->GetMaterialType() == 8) {
        if (pproperty->pMaterial->iRefCount == 0)
            FUN_1427bc560(pproperty, pproperty->pMaterial, true);
        pproperty->pMaterial->fLookupScale = 1.0f;
    }

    arShape.fWorldBoundRadius = mergedObjectBounds.fRadius;
    arShape.kLocalTranslate = mergedObjectBounds.kCenter;
    FUN_141d0db90(DAT_1461e0900, ptriShape->pVB);
    FUN_141d0dca0(DAT_1461e0900, ptriShape->pIB);
    FUN_141cd80d0(&arShape, ptriShape->uiVertexDesc, bestIndexAlignment);
    FUN_141d097b0(ptriShape->pIB, false);
    FUN_141d097b0(ptriShape->pVB, false);
    FUN_141bb15e0(&arShape, ptriShape);
    arShape.uiFlags &= ~0x200ui64;
    FUN_141b97a60(&arShape, DAT_146723180);
}
}   // namespace f4m_1428444a0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
