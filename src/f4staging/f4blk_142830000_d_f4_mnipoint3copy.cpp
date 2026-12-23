// src/f4staging/f4blk_142830000_d_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>

// @f4 0x14283d740
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14283d740 {
// Q14: static const float 0.0f emits xorps instead of movss [rip] for NiUpdateData::fTime.
static const float g_fZero = 0.0f;
#define NIPOINT3COPY_SPECIAL_MEMBERS

// BSMeshCombiner::CombineSameFormatGPU: merges the shapes of three LOD lists that share one vertex
// format into a single new tri shape, copying their vertex and index buffers on the GPU.
// src: PC_PDB_2019 0x14283d740

struct NiRTTI;

// Q14: 16-byte alignment matches the game's 0x248-byte stack frame slot packing for NiBound locals.
class __declspec(align(16)) NiBound
{
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
    void Merge(const NiBound* other);
};

// Q14: row copy loads w,z,y,x and loops across rows to match the game's exact NiMatrix3 copy schedule.
struct NiPoint4
{
    NiPoint4& operator=(const NiPoint4& other)
    {
        float nw = other.w, nz = other.z, ny = other.y, nx = other.x;
        x = nx; y = ny; z = nz; w = nw;
        return *this;
    }
    float x, y, z, w;
};
struct NiMatrix3
{
    NiMatrix3& operator=(const NiMatrix3& other) { for (int r = 0; r < 3; ++r) m_pEntry[r] = other.m_pEntry[r]; return *this; }
    NiPoint4 m_pEntry[3];
};
struct NiTransform
{
    NiTransform& operator=(const NiTransform& other) { m_Rotate = other.m_Rotate; m_Translate = other.m_Translate; m_fScale = other.m_fScale; return *this; }
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class BSTriShape;

class BSShaderMaterial
{
public:
    virtual void unknown000(int32_t flags);
    virtual BSShaderMaterial* unknownVirtual008();
    virtual void unknown010(BSShaderMaterial* other);
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual int unknown030();

    uint8_t unknown008[0xb0];
    float fAlpha;
};

class NiObject
{
public:
    virtual void unknown000(); virtual void unknown008(); virtual const NiRTTI* GetRTTI(); virtual void unknown018(); virtual void unknown020();
    virtual void unknown028(); virtual void unknown030(); virtual void unknown038(); virtual void unknown040(); virtual void unknown048();
    virtual void unknown050(); virtual void unknown058(); virtual void unknown060(); virtual void unknown068(); virtual void unknown070();
    virtual void unknown078(); virtual void unknown080(); virtual void unknown088(); virtual void unknown090(); virtual void unknown098();
    virtual void unknown0a0(); virtual void unknown0a8(); virtual void unknown0b0(); virtual void unknown0b8(); virtual void unknown0c0();
    virtual void unknown0c8(); virtual void unknown0d0(); virtual void unknown0d8(); virtual void unknown0e0(); virtual void unknown0e8();
    virtual void unknown0f0(); virtual void unknown0f8(); virtual void unknown100(); virtual void unknown108(); virtual void unknown110();
    virtual void unknown118(); virtual void unknown120(); virtual void unknown128(); virtual void unknown130(); virtual void unknown138();
    virtual void unknown140(); virtual void unknown148(); virtual void AttachProperty(NiObject* object);
    virtual NiObject* unknown158(uint32_t* counts, int32_t listCount, uint64_t vertexDesc, uint32_t vertexCount,
        uint32_t triangleCount, void* rendererData);

    uint32_t m_uiRefCount;
};

class BSShaderProperty : public NiObject
{
public:
    void SetFlag(uint32_t flag, bool set);
    void SetMaterial(BSShaderMaterial* material, bool unique);

    uint8_t unknown010[0x1c];
    uint64_t ulFlags;
    uint8_t unknown038[0x20];
    BSShaderMaterial* pMaterial;
};

namespace BSGraphics
{
    class VertexBuffer;
    class IndexBuffer;
    class StructuredBuffer;
    class Buffer;

    struct TriShape
    {
        void* unknown000;
        VertexBuffer* pVertexBuffer;
        IndexBuffer* pIndexBuffer;
    };
}

class BSTriShape : public NiObject
{
public:
    BSTriShape(void* rendererData, uint64_t vertexDesc, uint32_t vertexCount, uint32_t triangleCount);

    uint8_t unknown010[0x50];
    NiPoint3 boundCenter;
    uint32_t unknown06c;
    NiTransform m_kWorld;
    int8_t unknown0b0[0x58];
    int64_t m_uFlags;
    uint8_t unknown110[16];
    NiBound kModelBound;
    void* spProperties[2];
    uint64_t unknown140;
    BSGraphics::TriShape* pRendererData;
    bool unknown150[0x10];
    int32_t TriangleCount;
    uint16_t VertexCount;
};

// The packed geometry extra data attached to a combined shape.
class BSPackedCombinedGeomDataExtra
{
public:
    BSPackedCombinedGeomDataExtra();
    void AddShape(BSTriShape* shape);
    void SetLeafAnimParams(float a, float b) { fExtraLeafAnimDatas[0] = a; fExtraLeafAnimDatas[1] = b; }

    uint8_t unknown000[0x90];
    uint64_t uiVertexDesc;
    uint32_t uiTotalVerts;
    unsigned int uiTotalPrims;
    float fExtraLeafAnimDatas[2];
    bool bOwnShapeData;
    uint8_t unknown0a9[7];
};

extern const NiRTTI DAT_146721908; // BSShaderProperty::ms_RTTI (src: PC_PDB_2019)

extern "C" void* FUN_141b138a0(void* pool, uint32_t size); // BSTObjectArenaScrapAlloc::Allocate (src: PC_PDB_2019)
void FUN_141b13830(void*); // BSTObjectArenaScrapAllocBase::BSTObjectArenaScrapAllocBase (src: PC_PDB_2019)
extern "C" int FUN_141b138c0(void* pool, void* block); // BSTObjectArenaScrapAlloc::Deallocate (src: PC_PDB_2019)
extern "C" void FUN_141b13890(void* pool); // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase (src: PC_PDB_2019)

struct ScrapSetNode
{
    BSTriShape* keys[6];
    ScrapSetNode* next;
    BSTriShape* values[0x6];
    unsigned int count;
};

struct ScrapSet
{
    void* pool;
    unsigned int count;
    uint32_t capacity;
    ScrapSetNode* head;
    ScrapSetNode* freeList;
};

extern "C" void* FUN_14283ff40(void* memory); // BSPackedCombinedGeomDataExtra::BSPackedCombinedGeomDataExtra (src: PC_PDB_2019)
extern "C" void* FUN_141bb65f0(void* memory, BSGraphics::TriShape* data, uint64_t vertexDesc, uint32_t vertexCount, uint32_t triangleCount); // BSTriShape::BSTriShape (src: PC_PDB_2019)
bool FUN_1428412d0(ScrapSet* set, BSTriShape** key, BSTriShape** value); // BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl (src: PC_PDB_2019)
extern "C" void FUN_1428401b0(ScrapSet* set); // BSTBTreePolicy<BSTriShape const *, BSTriShape const *, BSTScrapSet<BSTriShape const *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy (src: PC_PDB_2019)

// Q14: scrap-arena B-tree map stand-in for the per-shape vertex offset table, scoped to the copy loop.
struct MeshOffsetsEntry
{
    const void* key;
    uint16_t value;
};
struct MeshOffsetsNode
{
    MeshOffsetsEntry entries[4];
    MeshOffsetsNode* children[5];
    uint32_t count;
};
struct MeshOffsetsAccum
{
    MeshOffsetsEntry entry;
    MeshOffsetsNode* child;
};
struct MeshOffsetsFunctor
{
    uint16_t* pPrevious;
    int32_t uiAdded;
};
struct NoOpFunctor
{
    uint8_t dummy;
};
extern "C" void FUN_14283ecb0(void* map, MeshOffsetsNode** slot, NoOpFunctor* functor, bool release); // BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode (src: PC_PDB_2019)
extern "C" bool FUN_14283eed0(void* map, MeshOffsetsNode* node, uint32_t* split, MeshOffsetsAccum* accum,
    const void* const* key, const uint16_t* value, MeshOffsetsFunctor* functor, bool unique); // BSTBTreePolicy<void const *, unsigned short, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry (src: PC_PDB_2019)
struct MeshOffsetsTree
{
    MeshOffsetsTree()
    {
        FUN_141b13830(this);
        count = 0; capacity = 4; root = 0; freeList = 0;
        MeshOffsetsNode* node = (MeshOffsetsNode*)FUN_141b138a0(this, 0x80);
        node->count = 0; node->children[0] = 0; root = node;
    }
    ~MeshOffsetsTree()
    {
        MeshOffsetsNode* r = root;
        if (r) {
            uint32_t n = r->count;
            if (n) {
                NoOpFunctor noop;
                MeshOffsetsNode** slot = r->children;
                do { FUN_14283ecb0(this, slot, &noop, true); ++slot; } while (--n);
                FUN_14283ecb0(this, slot, &noop, true);
            }
            FUN_141b138c0(this, r);
            capacity -= 4;
        }
        MeshOffsetsNode* spare = freeList;
        root = 0;
        while (spare) { MeshOffsetsNode* node = spare; spare = spare->children[0]; FUN_141b138c0(this, node); }
        count = 0; FUN_141b13890(this);
    }
    MeshOffsetsNode* AllocateNode()
    {
        MeshOffsetsNode* node = freeList;
        if (node) freeList = node->children[0];
        else { node = (MeshOffsetsNode*)FUN_141b138a0(this, 0x80); capacity += 4; }
        return node;
    }
    bool SetAt(const void* const& key, const uint16_t& value, uint16_t& prevValue)
    {
        if (!root) {
            MeshOffsetsNode* node = AllocateNode();
            node->count = 0; root = node; node->children[0] = 0;
        }
        MeshOffsetsNode* oldRoot = root;
        MeshOffsetsFunctor functor;
        functor.pPrevious = &prevValue;
        MeshOffsetsAccum accum;
        accum.entry.key = 0;
        accum.entry.value = 0;
        accum.child = 0;
        uint32_t split = 0;
        functor.uiAdded = 1;
        bool inserted = FUN_14283eed0(this, oldRoot, &split, &accum, &key, &value, &functor, true);
        if (split) {
            MeshOffsetsNode* node = AllocateNode();
            node->count = 1; node->children[0] = oldRoot;
            node->entries[0].key = accum.entry.key;
            node->entries[0].value = accum.entry.value;
            node->children[1] = accum.child;
            root = node;
        }
        count += functor.uiAdded;
        return inserted;
    }
    uint64_t pool;
    uint32_t count;
    uint32_t capacity;
    MeshOffsetsNode* root;
    MeshOffsetsNode* freeList;
};


namespace BSGraphics
{
    class Renderer
    {
    public:
        StructuredBuffer* CreateStructuredBuffer(uint32_t type, uint32_t count, bool a, bool b, const void* data, bool c, bool d);
        IndexBuffer* CreateIndexBuffer(uint32_t count, const uint16_t* indices);
        void FUN_141d0dcc0(IndexBuffer* buffer); // CreateBufferUAV (src: PC_PDB_2019)
        VertexBuffer* CreateVertexBuffer(uint32_t& size, void* data, uint32_t stride, uint64_t vertexDesc);
        void FUN_141d0dbb0(VertexBuffer* buffer); // CreateBufferUAV (src: PC_PDB_2019)
        void FUN_141d0dca0(IndexBuffer* buffer); // CreateBufferSR (src: PC_PDB_2019)
        void ClearBufferUAVSRV(IndexBuffer* buffer);
        void ClearBufferUAVSRV(VertexBuffer* buffer);
        void DecRef(StructuredBuffer* buffer);
        void DecRef(VertexBuffer* buffer);
        void DecRef(IndexBuffer* buffer);
        TriShape* FUN_141d0bee0(VertexBuffer* vertexBuffer, uint64_t vertexDesc, IndexBuffer* indexBuffer); // CreateTriShape (src: PC_PDB_2019)
    };

    void WaitBufferUntilReady(const Buffer* buffer, bool wait);
    void WaitStructuredBufferUntilReady(const StructuredBuffer* buffer, bool wait);
    bool EnableBypassHeap(bool enable);
}

extern BSGraphics::Renderer DAT_1461e0900; // BSGraphics renderer instance (src: PC_PDB_2019)

// One shape's transform and per-shape alpha, held for the GPU copy pass.
struct CombineItem
{
    CombineItem() { transform.m_fScale = 1.0f; }
    void* operator new[](size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    void operator delete[](void* memory) {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    NiTransform transform;
    float fAlpha;
    uint8_t unknown044[0xc];
};

class BSMeshCombinerUtility
{
public:
    struct VBCopyConstantBuffer
    {
        uint32_t destOffset;
        uint32_t sourceStride;
        uint32_t destStride;
        uint32_t item;
        unsigned int vertexBase;
        uint32_t vertexCount;
        unsigned int pad[2];
    };

    struct IBOffsetConstantBuffer
    {
        uint32_t dwordCount;
        uint32_t sourceOffset;
        uint32_t destOffset;
        uint32_t vertexBase;
        uint32_t indexCount;
        unsigned int pad[3];
    };

    struct VertexBufferCSData
    {
        CombineItem* items;
        BSGraphics::StructuredBuffer* extraBuffer;
        BSGraphics::VertexBuffer* vertexBuffer;
        NiBound* bound;
        int64_t firstVertexDesc;
        int64_t vertexDesc;
        uint32_t extraBytes;
        uint32_t vertexCount;
        uint32_t itemCount;
        bool useAlpha;
        bool fullPrecision;
        uint8_t unknown03e[2];
    };

    static void CopyVertexBuffer(BSGraphics::VertexBuffer* source, BSGraphics::VertexBuffer* dest, VBCopyConstantBuffer& copy, BSGraphics::StructuredBuffer* extra);
    static void CopyIndexBuffer(BSGraphics::IndexBuffer* source, BSGraphics::IndexBuffer* dest, IBOffsetConstantBuffer& copy);
    static void ProcessBuffers(VertexBufferCSData& data);
};

struct NiUpdateData
{
    float fTime;
    void* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

extern "C" void FUN_141b8f880(const NiPoint3* point, NiTransform* transform, NiPoint3* result); // NiPoint3::TransformPoint (src: PC_PDB_2019)
extern NiObject* DAT_145c08f08; // combined-shape factory singleton (src: PC_PDB_2019)
extern "C" NiObject* FUN_141b94b00(NiObject* __restrict object); // NiObject::Clone (src: PC_PDB_2019)
extern "C" void FUN_141b978c0(NiObject* object, BSPackedCombinedGeomDataExtra* extra); // NiObjectNET::AddExtraData (src: PC_PDB_2019)
extern "C" void FUN_141ba3be0(NiObject* object, NiUpdateData* update); // NiAVObject::Update (src: PC_PDB_2019)
extern "C" uint64_t FUN_141bb1620(BSTriShape* shape); // BSGeometry::GetVertexDesc (src: PC_PDB_2019)

class BSMeshCombiner
{
public:
    struct DescEntry
    {
        struct ShapeEntry
        {
            BSTriShape* shape;
            uint16_t startIndex;
            uint16_t unknown00a;
            unsigned int triangleCount;
        };

        struct ShapeList : BSTArrayHeapAllocator, BSTArrayBase
        {
            ShapeEntry& operator[](uint32_t index) { return static_cast<ShapeEntry*>(data)[index]; }
            const ShapeEntry& operator[](uint32_t index) const { return static_cast<const ShapeEntry*>(data)[index]; }
        };

        uint64_t uldesc;
        ShapeList shapes[3];
        uint32_t unknown050;
        float fExtraLeafAnimData[2];
        bool bHasExtraLeafAnimData;
    };

private:
    BSTriShape* CombineSameFormatGPU(const DescEntry& Entry);
public:

    BSTArray<DescEntry, BSTArrayHeapAllocator> entries;
    BSTArray<void*, BSTArrayHeapAllocator> markers;
    bool bGenerateExtra;
};

static inline int64_t ShiftOffset(uint64_t newDesc, uint64_t desc, uint64_t flags, unsigned int nibble)
{
    if (desc & flags)
        newDesc = (newDesc & ~(0xFull << (4 * nibble))) | ((uint64_t)(((uint32_t)(desc >> (4 * nibble - 2)) & 0x3c) + 8) << (nibble * 4 - 2));
    return newDesc;
}

BSTriShape* BSMeshCombiner::CombineSameFormatGPU(const DescEntry& Entry)
{
    BSTriShape* firstShape = 0;
    for (uint32_t i = 0; i < 3; ++i) {
        if (Entry.shapes[i].size > 0) {
            firstShape = Entry.shapes[i][0].shape;
            break;
        }
    }
    uint32_t triangleTotal = 0;
    unsigned int vertexTotal = 0;
    uint64_t desc = Entry.uldesc;
    uint32_t extraBytes = 0;
    uint64_t newDesc = desc;
    bool fullPrecision = ((uint8_t)(desc >> 2) & 0x3c) == 0;
    if (fullPrecision) {
        extraBytes = (unsigned int)(8);
        newDesc = (desc & ~0xFull) | ((uint64_t)(((uint32_t)(desc << 2) & 0x3c) + 8) >> 2) | 0x40000000000000ull;
        newDesc = ShiftOffset(newDesc, desc, 0x80200000000000ull, 2);
        newDesc = ShiftOffset(newDesc, desc, 0x100400000000000ull, 3);
        newDesc = ShiftOffset(newDesc, desc, 0x200800000000000ull, 4);
        newDesc = ShiftOffset(newDesc, desc, 0x401000000000000ull, 5);
        newDesc = ShiftOffset(newDesc, desc, 0x802000000000000ull, 6);
        newDesc = (uint64_t)(ShiftOffset(newDesc, desc, 0x1004000000000000ull, 7));
        newDesc = (uint64_t)(ShiftOffset(newDesc, desc, 0x2008000000000000ull, 8));
        newDesc = ShiftOffset(newDesc, desc, 0x4010000000000000ull, 9);
        newDesc = ShiftOffset(newDesc, desc, 0x8020000000000000ull, 10);
    }

    BSPackedCombinedGeomDataExtra* skinData = 0;
    if (bGenerateExtra) {
        void* memory = MemoryManager::Instance().Allocate(0xb0, 0, false);
        skinData = memory ? (BSPackedCombinedGeomDataExtra*)FUN_14283ff40(memory) : 0;
        if (Entry.bHasExtraLeafAnimData) {
            skinData->SetLeafAnimParams(Entry.fExtraLeafAnimData[0], Entry.fExtraLeafAnimData[1]);
        }
    }

    ScrapSet added;
    FUN_141b13830(&added);
    added.count = 0;
    added.capacity = 6;
    added.head = 0;
    added.freeList = 0;
    ScrapSetNode* block = (ScrapSetNode*)FUN_141b138a0(&added, 0x80);
    block->count = 0;
    block->next = 0;
    added.head = block;

    for (uint32_t k = 0; k < 3; ++k) {
        for (uint32_t i = 0; i < Entry.shapes[k].size; ++i) {
            BSTriShape* pshape = Entry.shapes[k][i].shape;
            triangleTotal += Entry.shapes[k][i].triangleCount;
            if (FUN_1428412d0(&added, &pshape, &pshape)) {
                vertexTotal += pshape->VertexCount;
                if (skinData)
                    skinData->AddShape(pshape);
            }
        }
    }

    uint32_t stride = (uint32_t)(newDesc << 2) & 0x3c;
    uint32_t sourceStride = (uint32_t)(desc << 2) & 0x3c;
    BSShaderProperty* property = (BSShaderProperty*)firstShape->spProperties[1];
    bool useAlpha;
    if ((property->ulFlags & 0x10) > 0 && !bGenerateExtra && property->GetRTTI() == &DAT_146721908) {
        useAlpha = true;
        if (!(newDesc & 0x802000000000000ull)) {
            uint64_t withColor = (newDesc & ~0xF000000ull) | ((uint64_t)stride << 22);
            stride += 4;
            newDesc = (withColor & ~0xFull) | ((uint64_t)stride >> 0x2) | 0x2000000000000ull;
        }
        property->SetFlag(0x25, true);
    } else {
        useAlpha = false;
    }

    uint32_t indexTotal = 0;
    for (uint32_t k = 0; k < 3; ++k) {
        DescEntry::ShapeList& list = const_cast<DescEntry::ShapeList&>(Entry.shapes[k]);
        for (uint32_t i = 0; i < list.size; ++i)
            indexTotal += list[i].triangleCount * 3;
    }

    bool oldState = BSGraphics::EnableBypassHeap(true);
    BSGraphics::StructuredBuffer* extraBuffer = fullPrecision ? 0 : DAT_1461e0900.CreateStructuredBuffer(4, vertexTotal, true, false, 0, false, false);
    BSGraphics::IndexBuffer* indexBuffer = DAT_1461e0900.CreateIndexBuffer(((indexTotal + 1) & ~1u) + 2, 0);
    DAT_1461e0900.FUN_141d0dcc0(indexBuffer);
    unsigned int dataSize = (uint32_t)stride * vertexTotal;
    BSGraphics::VertexBuffer* vertexBuffer = DAT_1461e0900.CreateVertexBuffer(dataSize, 0, (uint64_t)stride, newDesc);
    DAT_1461e0900.FUN_141d0dbb0(vertexBuffer);
    BSGraphics::WaitBufferUntilReady((BSGraphics::Buffer*)vertexBuffer, false);
    BSGraphics::WaitBufferUntilReady((BSGraphics::Buffer*)indexBuffer, false);
    BSGraphics::WaitStructuredBufferUntilReady(extraBuffer, false);
    BSGraphics::EnableBypassHeap(oldState);

    uint32_t itemCount = Entry.shapes[0].size + Entry.shapes[1].size + Entry.shapes[2].size;
    CombineItem* items = new CombineItem[itemCount];

    NiBound bnd;
    bnd.m_kCenter = NiPoint3::ZERO;
    bnd.m_iRadiusAsInt = 0;
    uint32_t plodLevels[3] = { 0 };
    uint16_t usindexOffset = 0;
    uint32_t indexOffset = 0;
    unsigned int item = 0;
    uint32_t destOffset = extraBytes;

    BSMeshCombinerUtility::IBOffsetConstantBuffer ibocb;
    {
        // Q14: block scope destroys mesh_offsets right after the copy loop, matching the game's teardown placement.
        MeshOffsetsTree mesh_offsets;

    for (uint32_t k = 0; k < 3; ++k) {
        DescEntry::ShapeList& list = const_cast<DescEntry::ShapeList&>(Entry.shapes[k]);
        {
            uint32_t i = 0;
            if (i < list.size)
            {
                do
                {
                    BSTriShape* pshape = list[i].shape;
                    BSShaderMaterial* material = ((BSShaderProperty*)pshape->spProperties[1])->pMaterial;
                    if (useAlpha && material->unknown030() == 2)
                        items[item].fAlpha = material->fAlpha;
                    else
                        items[item].fAlpha = 1.0f;
                    BSGraphics::TriShape* data = pshape->pRendererData;
                    uint16_t uicurrentIndexOffset = 0;
                    bool inserted = mesh_offsets.SetAt(pshape, usindexOffset, uicurrentIndexOffset);
                    if (inserted) {
                        items[item].transform = pshape->m_kWorld;
                        NiPoint3 newCenter;
                        NiBound& rb = pshape->kModelBound;
                        FUN_141b8f880(&rb.m_kCenter, &items[item].transform, &newCenter);
                        NiBound transformedBound;
                        transformedBound.m_kCenter = newCenter;
                        transformedBound.m_fRadius = rb.m_fRadius;
                        bnd.Merge(&transformedBound);
                        uint32_t count = pshape->VertexCount;
                        BSGraphics::VertexBuffer* srcVB = data->pVertexBuffer;
                        BSMeshCombinerUtility::VBCopyConstantBuffer constantBuffer;
                        constantBuffer.destOffset = destOffset;
                        constantBuffer.destStride = (int32_t)stride;
                        constantBuffer.sourceStride = (uint32_t)sourceStride;
                        constantBuffer.vertexCount = count;
                        constantBuffer.vertexBase = usindexOffset;
                        constantBuffer.item = item;
                        BSMeshCombinerUtility::CopyVertexBuffer(srcVB, vertexBuffer, constantBuffer, extraBuffer);
                        uicurrentIndexOffset = usindexOffset;
                        usindexOffset += count;
                        destOffset += count * (uint32_t)stride;
                    }
                    uint32_t indexCount = list[i].triangleCount * 3;
                    DAT_1461e0900.FUN_141d0dca0(data->pIndexBuffer);
                    // Q14: binding startIndex before computing sourceOffset keeps the doubled byte offset in eax without swapping edi/ebx.
                    uint16_t si = list[i].startIndex;
                    ibocb.destOffset = indexOffset;
                    ibocb.sourceOffset = si * 2;
                    uint32_t next = indexOffset + indexCount * 2;
                    ibocb.dwordCount = (((next + 3) & ~3u) - (indexOffset & ~3u)) >> 2;
                    ibocb.vertexBase = uicurrentIndexOffset;
                    ibocb.indexCount = indexCount;
                    BSMeshCombinerUtility::CopyIndexBuffer(data->pIndexBuffer, indexBuffer, ibocb);
                    DAT_1461e0900.ClearBufferUAVSRV(data->pIndexBuffer);
                    indexOffset = next;
                    plodLevels[k] += list[i].triangleCount;
                    ++item;
                    ++i;
                } while (i < list.size);
            }
        }
    }
    }
    BSMeshCombinerUtility::VertexBufferCSData vbData;
    vbData.items = items;
    vbData.extraBuffer = extraBuffer;
    vbData.vertexBuffer = vertexBuffer;
    vbData.bound = &bnd;
    vbData.firstVertexDesc = FUN_141bb1620(firstShape); // BSGeometry::GetVertexDesc (src: PC_PDB_2019)
    vbData.vertexDesc = newDesc;
    vbData.extraBytes = extraBytes;
    vbData.vertexCount = vertexTotal;
    vbData.itemCount = itemCount;
    vbData.useAlpha = useAlpha;
    vbData.fullPrecision = fullPrecision;
    BSMeshCombinerUtility::ProcessBuffers(vbData);
    DAT_1461e0900.ClearBufferUAVSRV(vertexBuffer);
    DAT_1461e0900.ClearBufferUAVSRV(indexBuffer);
    if (extraBuffer)
        DAT_1461e0900.DecRef(extraBuffer);
    BSGraphics::TriShape* data = DAT_1461e0900.FUN_141d0bee0(vertexBuffer, newDesc, indexBuffer);
    DAT_1461e0900.DecRef(vertexBuffer);
    DAT_1461e0900.DecRef(indexBuffer);

    BSTriShape* pshape;
    if (plodLevels[1] == 0 && plodLevels[2] == 0) {
        void* memory = MemoryManager::Instance().Allocate(0x170, 0x10, true);
        pshape = memory ? (BSTriShape*)FUN_141bb65f0(memory, data, newDesc, vertexTotal, triangleTotal) : 0;
    } else {
        pshape = (BSTriShape*)DAT_145c08f08->unknown158(plodLevels, 3, newDesc, vertexTotal, triangleTotal, data);
    }
    pshape->kModelBound.m_fRadius = bnd.m_fRadius;
    pshape->boundCenter = bnd.m_kCenter;
    delete[] items;

    if (useAlpha) {
        BSShaderMaterial* material = property->pMaterial->unknownVirtual008();
        material->unknown010(property->pMaterial);
        material->fAlpha = 1.0f;
        property->SetMaterial(material, false);
        material->unknown000(1);
    }
    NiObject* clone = FUN_141b94b00(property);
    if (clone)
        clone->AttachProperty(pshape);
    BSShaderProperty* old = (BSShaderProperty*)pshape->spProperties[1];
    if (old != clone) {
        if (clone)
            _InterlockedIncrement((long*)&clone->m_uiRefCount);
        *(1 + pshape->spProperties) = clone;
        if (old && _InterlockedDecrement((long*)&old->m_uiRefCount) == 0)
            old->unknown008();
    }
    if (firstShape->spProperties[0])
        pshape->AttachProperty(FUN_141b94b00((NiObject*)firstShape->spProperties[0]));
    if (skinData) {
        skinData->uiVertexDesc = newDesc;
        FUN_141b978c0(pshape, skinData);
        pshape->m_uFlags |= 0x200;
    }
    NiUpdateData u;
    u.fTime = g_fZero;
    u.pCamera = 0;
    u.Flags = 0;
    u.RenderObjects = 0;
    u.FadeNodeDepth = 0;
    FUN_141ba3be0(pshape, &u);
    FUN_1428401b0(&added);
    return (BSTriShape*)(pshape);
}
}   // namespace f4m_14283d740
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
