// src/f4staging/f4blk_142840000_3_f4_mbsscraparray-bstarray-nipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSFixedString.h"

// @f4 0x142843460
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_142843460 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// Rebuilds a geometry's packed vertex buffer from the builder's per-vertex data: unpacks positions,
// normals, tangents and colours to float arrays, runs two visitors over the vertex map, recentres
// the positions on the bound, packs everything back and hands the new buffer to the renderer.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(uint32_t context) : iOldMemContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }
    uint32_t iOldMemContext;
};

class NiBound
{
public:
    NiBound()
    {
        center = NiPoint3::ZERO;
        radiusAsInt = 0;
    }
    NiPoint3 center;
    union
    {
        float radius;
        int radiusAsInt;
    };
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

extern NiColorA DAT_143848ca0;
extern char DAT_146721908;
extern BSFixedString DAT_146723180;

class BSMeshCombinerUtility
{
public:
    static void* TryScrapAlloc(uint32_t size);
    static void TryScrapFree(void* block);
};

class BSShaderMaterial
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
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
    float emitScale;
};

class BSShaderProperty
{
public:
    virtual void v00();
    virtual void v01();
    virtual const void* GetRTTI();
    virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53();
    virtual int QShader();

    void SetFlag(uint32_t flag, bool set);
    void SetMaterial(BSShaderMaterial* material, bool flag);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t flags;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSShaderMaterial* material;
};

namespace BSGraphics
{
    class Buffer;

    class TriShape
    {
    public:
        uint64_t unk00;
        Buffer* stream08;
        Buffer* stream10;
    };

    class Renderer
    {
    public:
        TriShape* CreateTriShape(uint32_t& size, void* vertices, uint64_t desc, uint16_t* indices, uint32_t indexCount);
    };

    extern Renderer gRenderer;

    void WaitBufferUntilReady(const Buffer* stream, bool flag);

    namespace Utility
    {
        void ConvertUByteToFloatStream(float* dst, uint32_t dstStride, const uint8_t* src, uint32_t srcStride, uint32_t count, float scale, float bias, uint16_t* unused);
        void ConvertFloatToUByteStream(uint8_t* dst, uint32_t dstStride, float* src, uint32_t srcStride, uint32_t count, float scale, float bias, uint16_t* unused);
        uint64_t InsertVertexColors(const uint8_t* src, uint64_t desc, uint32_t count, const NiColorA* colors, uint8_t* dst);
    }
}

namespace DirectX
{
    namespace PackedVector
    {
        float* XMConvertHalfToFloatStream(float* dst, size_t dstStride, const uint16_t* src, size_t srcStride, size_t count);
        uint16_t* XMConvertFloatToHalfStream(uint16_t* dst, size_t dstStride, const float* src, size_t srcStride, size_t count);
    }
}

class NiObjectNET
{
public:
    bool RemoveExtraData(const BSFixedString& name);
};

class BSGeometry : public NiObjectNET
{
public:
    uint64_t GetVertexDesc() const;
    uint32_t GetVertexAttributeOffset(uint32_t attribute) const { return (uint32_t)((vertexDesc >> (4 * attribute + 2)) & 0x3C); }
    void FUN_141bb15e0(BSGraphics::TriShape* data);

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
    NiPoint3 translate;
    uint32_t unk6C;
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
    uint64_t flags;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint32_t unk128;
    float radius;
    uint64_t unk130;
    BSShaderProperty* shaderProperty;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t vertexDesc;
    uint64_t unk158;
};

class BSTriShape : public BSGeometry
{
public:
    uint32_t TriangleCount;
    uint16_t VertexCount;
};

class BSFadeNode;

static inline uint32_t VertexSize(const BSGeometry* geom) { return (uint32_t)(geom->vertexDesc << 2) & 0x3C; }
static inline uint32_t AttributeOffset(uint64_t desc, uint32_t shift) { return (uint32_t)(desc >> shift) & 0x3C; }

static inline int PrecisionState(uint64_t desc)
{
    uint64_t bits = desc & 0x40100000000000ULL;
    return (bits == 0x40100000000000ULL || bits == 0) ? 1 : 0;
}

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

    uint64_t unk00;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
    void* Allocate(uint32_t size) const;
    void Deallocate(void* block) const;
};

struct MeshOffsetsEntry
{
    const void* key;
    uint16_t value;
    uint16_t pad0A;
    uint32_t pad0C;
};

template <class K, class T, class E, class A, int N, bool M>
class BSTBTreePolicy : public A
{
public:
    struct NoOpFunctor {};
    struct Node
    {
        E entries[4];
        Node* children[5];
        uint32_t count;
        uint32_t pad6C;
    };

    BSTBTreePolicy()
    {
        entryCount = 0;
        usedSize = 4;
        root = 0;
        freeList = 0;
        Node* first = (Node*)this->Allocate(N);
        first->count = 0;
        first->children[0] = 0;
        root = first;
    }

    ~BSTBTreePolicy()
    {
        NoOpFunctor noop;
        Node* block = root;
        if (block) {
            uint32_t n = block->count;
            if (n) {
                Node** slot = &block->children[0];
                do {
                    ClearNode(slot, noop, true);
                    ++slot;
                } while (--n);
                ClearNode(slot, noop, true);
            }
            this->Deallocate(block);
            usedSize -= 4;
        }
        Node* rest = freeList;
        root = 0;
        while (rest) {
            Node* dead = rest;
            rest = rest->children[0];
            this->Deallocate(dead);
        }
        entryCount = 0;
    }

private:
    template <class F>
    void ClearNode(Node** slot, F& functor, bool recursive);

public:
    uint32_t entryCount;
    uint32_t usedSize;
    Node* root;
    Node* freeList;
};

typedef BSTBTreePolicy<const void*, uint16_t, MeshOffsetsEntry, BSTObjectArenaScrapAlloc, 128, false> MeshOffsetsTree;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

struct VertexEntry
{
    uint64_t key;
    uint32_t value;
    VertexEntry* next;
};

struct VertexRecord
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

static inline bool IsEmptySlot(const VertexEntry* cur, const VertexEntry* end) { return cur < end && !cur->next; }

struct VertexIter
{
    VertexIter(VertexEntry* entries, uint32_t capacity) : cur(0), end(0)
    {
        if (entries) {
            cur = entries;
            end = entries + capacity;
            while (IsEmptySlot(cur, end))
                ++cur;
        }
    }
    void Next()
    {
        do
            ++cur;
        while (cur < end && !cur->next);
    }

    VertexEntry* cur;
    VertexEntry* end;
};

class BSPackedCombinedGeomDataExtra;

struct PackVisitor
{
    int FUN_142846710(uint64_t key, VertexRecord* record) const;
    PackVisitor(uint32_t* a, MeshOffsetsTree* b, uint16_t* c, uint32_t* d, uint32_t* e, bool* f, uint8_t** g, uint32_t* h, uint32_t* i, uint16_t** j)
        : pass(a), pool(b), nextIndex(c), packedStride(d), stride(e), fullPrecision(f), vertexOut(g), positionOffset(h), indexCount(i), indexOut(j) {}

    uint32_t* pass;
    MeshOffsetsTree* pool;
    uint16_t* nextIndex;
    uint32_t* packedStride;
    uint32_t* stride;
    bool* fullPrecision;
    uint8_t** vertexOut;
    uint32_t* positionOffset;
    uint32_t* indexCount;
    uint16_t** indexOut;
};

struct UnpackVisitor
{
    int FUN_142846a60(uint64_t key, uint32_t index) const;
    UnpackVisitor(const BSPackedCombinedGeomDataExtra* a, uint32_t* b, BSScrapArray<bool>* c, uint8_t* d, NiBound* e, BSFadeNode** f, NiPoint3** g, uint32_t* h, NiPoint3** i, bool* j, NiColorA** k)
        : builder(a), pass(b), done(c), found(d), bound(e), extra(f), positions(g), count(h), normals(i), hasColor(j), colors(k) {}

    const BSPackedCombinedGeomDataExtra* builder;
    uint32_t* pass;
    BSScrapArray<bool>* done;
    uint8_t* found;
    NiBound* bound;
    BSFadeNode** extra;
    NiPoint3** positions;
    uint32_t* count;
    NiPoint3** normals;
    bool* hasColor;
    NiColorA** colors;
};

class BSPackedCombinedGeomDataExtra
{
public:
    void BuildTriShapeData(BSTriShape& arShape, BSFadeNode* apFadeNode) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t capacity;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    VertexEntry* entries;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    VertexRecord* records;
    uint64_t unk80;
    uint32_t vertexSlots;
    uint32_t unk8C;
    uint64_t unk90;
    uint32_t uiTotalVerts;
    uint32_t uiTotalPrims;
    template <class F>
    void ForEach1(const F& f) const {
        VertexIter it(entries, capacity);
        VertexEntry* last = entries ? entries + capacity : 0;
        int result = 1;
        while (it.cur != last && result == 1) {
            uint32_t idx = it.cur->value;
            VertexRecord* pRec = records;
            uint64_t k = it.cur->key;
            result = f.FUN_142846710(k, pRec + idx);
            it.Next();
        }
    }
    template <class F>
    void ForEach2(const F& f) const {
        VertexIter it(entries, capacity);
        VertexEntry* last = entries ? entries + capacity : 0;
        int result = 1;
        while (it.cur != last && result == 1) {
            result = f.FUN_142846a60(it.cur->key, it.cur->value);
            it.Next();
        }
    }
};

// src: PC_PDB_2019 0x142843460
void BSPackedCombinedGeomDataExtra::BuildTriShapeData(BSTriShape& arShape, BSFadeNode* apFadeNode) const
{
    AutoMemContext memContext(0x2C);
    uint64_t desc = arShape.GetVertexDesc();
    bool b32bitPositions = PrecisionState(desc) == 1;
    uint32_t uivertSize = VertexSize(&arShape);
    uint32_t uivertOffset = b32bitPositions ? 8 : 0;
    uint32_t uidstVertSize = uivertSize - uivertOffset;
    uint8_t* pvb_current = (uint8_t*)BSMeshCombinerUtility::TryScrapAlloc(uiTotalVerts * uivertSize);
    uint16_t* pib_current = (uint16_t*)BSMeshCombinerUtility::TryScrapAlloc(uiTotalPrims * 3 * 2);
    uint32_t uitotalIndexCount = 0;
    {
        MeshOffsetsTree mesh_offsets;
        uint16_t usindexOffset = 0;
        uint8_t* vertexOut = pvb_current;
        uint16_t* indexOut = pib_current;
        for (uint32_t l = 0; l < 3; ++l) {
            ForEach1(PackVisitor(&l, &mesh_offsets, &usindexOffset, &uidstVertSize, &uivertSize, &b32bitPositions, &vertexOut, &uivertOffset, &uitotalIndexCount, &indexOut));
        }
    }

    NiPoint3* ppos = (NiPoint3*)BSMeshCombinerUtility::TryScrapAlloc(uiTotalVerts * 3 * 4);
    NiPoint3* pnbt = (NiPoint3*)BSMeshCombinerUtility::TryScrapAlloc(uiTotalVerts * 9 * 4);
    uint8_t* src = pvb_current + uivertOffset;
    DirectX::PackedVector::XMConvertHalfToFloatStream(&ppos[0].x, 12, (const uint16_t*)src, uivertSize, uiTotalVerts);
    DirectX::PackedVector::XMConvertHalfToFloatStream(&ppos[0].y, 12, (const uint16_t*)(src + 2), uivertSize, uiTotalVerts);
    DirectX::PackedVector::XMConvertHalfToFloatStream(&ppos[0].z, 12, (const uint16_t*)(src + 4), uivertSize, uiTotalVerts);
    DirectX::PackedVector::XMConvertHalfToFloatStream(&pnbt[2 * uiTotalVerts].x, 12, (const uint16_t*)(src + 6), uivertSize, uiTotalVerts);

    if (desc & 0x200800000000000ULL) {
        uint32_t n = arShape.GetVertexAttributeOffset(3);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[0].x, 3, pvb_current + n, uivertSize, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[0].y, 3, pvb_current + n + 1, uivertSize, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[0].z, 3, pvb_current + n + 2, uivertSize, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[2 * uiTotalVerts].y, 3, pvb_current + n + 3, uivertSize, uiTotalVerts, -1.0f, 1.0f, 0);
    }
    if (desc & 0x401000000000000ULL) {
        uint32_t t = arShape.GetVertexAttributeOffset(4);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[uiTotalVerts].x, 3, pvb_current + t, uivertSize, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[uiTotalVerts].y, 3, pvb_current + t + 1, uivertSize, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[uiTotalVerts].z, 3, pvb_current + t + 2, uivertSize, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertUByteToFloatStream(&pnbt[2 * uiTotalVerts].z, 3, pvb_current + t + 3, uivertSize, uiTotalVerts, -1.0f, 1.0f, 0);
    }

    BSShaderProperty* property = arShape.shaderProperty;
    NiColorA* pcolors = (NiColorA*)BSMeshCombinerUtility::TryScrapAlloc(uiTotalVerts << 4);
    bool doColorRemap;
    if (property && property->GetRTTI() == &DAT_146721908 && ((property->flags & 0x10) > 0 || (property->flags & 0x20) > 0)) {
        doColorRemap = true;
        if (desc & 0x802000000000000ULL) {
            uint32_t c = arShape.GetVertexAttributeOffset(5);
            BSGraphics::Utility::ConvertUByteToFloatStream(&pcolors[0].r, 4, pvb_current + c, uivertSize, uiTotalVerts, 0.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertUByteToFloatStream(&pcolors[0].g, 4, pvb_current + c + 1, uivertSize, uiTotalVerts, 0.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertUByteToFloatStream(&pcolors[0].b, 4, pvb_current + c + 2, uivertSize, uiTotalVerts, 0.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertUByteToFloatStream(&pcolors[0].a, 4, pvb_current + c + 3, uivertSize, uiTotalVerts, 0.0f, 1.0f, 0);
        } else {
            for (uint32_t i = 0; i < uiTotalVerts; ++i)
                pcolors[i] = DAT_143848ca0;
        }
    } else {
        doColorRemap = false;
    }

    NiBound b;
    {
        uint32_t slots = vertexSlots;
        BSScrapArray<bool> added;
        if (added.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&added), slots, 1)) {
            if (added.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&added), added.capacity, added.size + slots, 1)) {
                uint8_t* p = (uint8_t*)added.data + added.size;
                for (uint32_t k = 0; k < slots; ++k) {
                    if (p)
                        *p = 0;
                    ++p;
                }
                added.size += slots;
            }
        }
        uint8_t bfirstBoundMerged = 0;
        uint32_t l = 0;
        uint32_t count = 0;
        for (; l < 3; ++l) {
            ForEach2(UnpackVisitor(this, &l, &added, &bfirstBoundMerged, &b, &apFadeNode, &ppos, &count, &pnbt, &doColorRemap, &pcolors));
        }
    }

    for (uint32_t i = 0; i < uiTotalVerts; ++i)
        ppos[i] -= b.center;

    if (b32bitPositions) {
        NiPoint3* bitangents = &pnbt[2 * uiTotalVerts];
        uint8_t* out = pvb_current;
        for (uint32_t i = 0; i < uiTotalVerts; ++i) {
            float* f = (float*)out;
            NiPoint3& p = ppos[i];
            f[0] = p.x;
            f[1] = p.y;
            f[2] = p.z;
            f[3] = bitangents[i].x;
            out += uivertSize;
        }
    } else {
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)pvb_current, uidstVertSize, &ppos[0].x, 12, uiTotalVerts);
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)(pvb_current + 2), uidstVertSize, &ppos[0].y, 12, uiTotalVerts);
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)(pvb_current + 4), uidstVertSize, &ppos[0].z, 12, uiTotalVerts);
        DirectX::PackedVector::XMConvertFloatToHalfStream((uint16_t*)(pvb_current + 6), uidstVertSize, &pnbt[2 * uiTotalVerts].x, 12, uiTotalVerts);
    }

    if (desc & 0x200800000000000ULL) {
        uint8_t* n = pvb_current + AttributeOffset(desc, 14);
        BSGraphics::Utility::ConvertFloatToUByteStream(n, uivertSize, &pnbt[0].x, 12, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertFloatToUByteStream(n + 1, uivertSize, &pnbt[0].y, 12, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertFloatToUByteStream(n + 2, uivertSize, &pnbt[0].z, 12, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertFloatToUByteStream(n + 3, uivertSize, &pnbt[2 * uiTotalVerts].y, 12, uiTotalVerts, -1.0f, 1.0f, 0);
    }
    if (desc & 0x401000000000000ULL) {
        uint8_t* t = pvb_current + AttributeOffset(desc, 18);
        BSGraphics::Utility::ConvertFloatToUByteStream(t, uivertSize, &pnbt[uiTotalVerts].x, 12, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertFloatToUByteStream(t + 1, uivertSize, &pnbt[uiTotalVerts].y, 12, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertFloatToUByteStream(t + 2, uivertSize, &pnbt[uiTotalVerts].z, 12, uiTotalVerts, -1.0f, 1.0f, 0);
        BSGraphics::Utility::ConvertFloatToUByteStream(t + 3, uivertSize, &pnbt[2 * uiTotalVerts].z, 12, uiTotalVerts, -1.0f, 1.0f, 0);
    }
    if (doColorRemap) {
        if (desc & 0x802000000000000ULL) {
            uint8_t* c = pvb_current + AttributeOffset(desc, 22);
            BSGraphics::Utility::ConvertFloatToUByteStream(c, uivertSize, &pcolors[0].r, 16, uiTotalVerts, 0.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(c + 1, uivertSize, &pcolors[0].g, 16, uiTotalVerts, 0.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(c + 2, uivertSize, &pcolors[0].b, 16, uiTotalVerts, 0.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(c + 3, uivertSize, &pcolors[0].a, 16, uiTotalVerts, 0.0f, 1.0f, 0);
        } else {
            uivertSize += 4;
            uint8_t* withColor = (uint8_t*)BSMeshCombinerUtility::TryScrapAlloc(uiTotalVerts * uivertSize);
            desc = BSGraphics::Utility::InsertVertexColors(pvb_current, desc, uiTotalVerts, pcolors, withColor);
            BSMeshCombinerUtility::TryScrapFree(pvb_current);
            pvb_current = withColor;
            property->SetFlag(0x25, true);
        }
    }

    uint32_t uitotalSize = uiTotalVerts * uivertSize;
    BSGraphics::TriShape* data = BSGraphics::gRenderer.CreateTriShape(uitotalSize, pvb_current, desc, pib_current, uitotalIndexCount);
    arShape.TriangleCount = uiTotalPrims;
    BSMeshCombinerUtility::TryScrapFree(ppos);
    BSMeshCombinerUtility::TryScrapFree(pnbt);
    BSMeshCombinerUtility::TryScrapFree(pvb_current);
    BSMeshCombinerUtility::TryScrapFree(pib_current);
    BSMeshCombinerUtility::TryScrapFree(pcolors);
    if (doColorRemap && property->QShader() == 8) {
        if (property->material->unk30 == 0)
            property->SetMaterial(property->material, true);
        property->material->emitScale = 1.0f;
    }
    arShape.radius = b.radius;
    arShape.translate = b.center;
    BSGraphics::WaitBufferUntilReady(data->stream10, false);
    BSGraphics::WaitBufferUntilReady(data->stream08, false);
    arShape.FUN_141bb15e0(data);
    arShape.flags &= ~0x200ULL;
    arShape.RemoveExtraData(DAT_146723180);
}
}   // namespace f4m_142843460
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
