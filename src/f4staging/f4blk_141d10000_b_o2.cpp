// src/f4staging/f4blk_141d10000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "NiTransform.h"
#include <new>
#include <string.h>
#include <stdint.h>

// @f4 0x141d1b0e0
namespace f4m_141d1b0e0 {
struct PixelShader
{
    char data[0x78];
};

extern PixelShader DAT_146505e80[];
extern unsigned int DAT_146541e80;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* mgr, unsigned __int64 size, unsigned int align, bool zero);

// src: PC_PDB_2019 0x141d1b0e0
extern "C" PixelShader* FUN_141d1b0e0()
{
    if (DAT_146541e80 < 0x800)
        return &DAT_146505e80[DAT_146541e80++];
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* p = FUN_141b0efd0(&DAT_1438cc980, 0x78, 0, false);
    DAT_146541e80++;
    return (PixelShader*)p;
}
}   // namespace f4m_141d1b0e0

// @f4 0x141d1b3f0
namespace f4m_141d1b3f0 {
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct ID3D11Buffer;
struct ID3D11Query;
struct D3D11_QUERY_DESC {
  unsigned Query, MiscFlags;
};
enum {
  D3D11_QUERY_EVENT = 0,
  D3D11_USAGE_STAGING = 3,
  D3D11_CPU_ACCESS_READ = 0x20000
};
struct D3D11_BUFFER_DESC {
  unsigned ByteWidth, Usage, BindFlags, CPUAccessFlags, MiscFlags,
      StructureByteStride;
};
struct D3D11_BOX {
  unsigned left, top, front, right, bottom, back;
};
struct ID3D11Device;
struct ID3D11DeviceContext;
struct DeviceMethods {
  void *unknown[3];
  long (*CreateBuffer)(ID3D11Device *, const D3D11_BUFFER_DESC *, const void *,
                       ID3D11Buffer **);
  void *resourcesAndShaders[20];
  long (*CreateQuery)(ID3D11Device *, const D3D11_QUERY_DESC *, ID3D11Query **);
};
struct ID3D11Device {
  const DeviceMethods *methods;
};
struct ContextMethods {
  void *beforeEnd[28];
  void (*End)(ID3D11DeviceContext *, ID3D11Query *);
  void *beforeCopy[17];
  void (*CopySubresourceRegion)(ID3D11DeviceContext *, ID3D11Buffer *, unsigned,
                                unsigned, unsigned, unsigned, ID3D11Buffer *,
                                unsigned, const D3D11_BOX *);
};
struct ID3D11DeviceContext {
  const ContextMethods *methods;
};

namespace BSGraphics {
class Buffer {
public:
  ID3D11Buffer *pBuffer;
  void *pData;
  char resourceState[0x20];
  unsigned uiSize;
  char allocationState[0x14];
  unsigned uiDataOffset;
  bool bPendingCopy;
};
class TriShapeDataAccess {
public:
  ID3D11Query *pQuery;
  ID3D11Buffer *pStagingBuffer;
  Buffer *pVertexBuffer;
  Buffer *pIndexBuffer;
  unsigned uiVertexSize;
  void *pVertexData;
  void *pIndexData;
};
class Renderer {
public:
  bool GetTriShapeDataIsReady(TriShapeDataAccess *);
};
void WaitBufferUntilReady(const Buffer *, ID3D11DeviceContext *);
} // namespace BSGraphics
class TriShapeAccessPool;
class QueryQueue;
extern TriShapeAccessPool *DAT_1461e3080;
extern QueryQueue DAT_1461dff00;
extern CRITICAL_SECTION DAT_1461e2e90;
extern ID3D11Device *DAT_14609bf88;
extern ID3D11DeviceContext *DAT_1461ddc60;
extern __declspec(thread) ID3D11DeviceContext *DAT_146a8cb18;
extern BSGraphics::Renderer DAT_1461e0900;
extern void *FUN_141d1e7d0(TriShapeAccessPool *);
extern ID3D11Query *FUN_141d20310(QueryQueue *);

namespace BSGraphics {
// src: PC_PDB_2019 0x141d1b3f0
TriShapeDataAccess *CreateTriShapeDataAccess(Buffer *apVB, Buffer *apIB,
                                             bool abWait) {
  TriShapeDataAccess *access =
      static_cast<TriShapeDataAccess *>(FUN_141d1e7d0(DAT_1461e3080));
  access->pVertexBuffer = apVB;
  access->pIndexBuffer = apIB;
  bool ready = !apIB->bPendingCopy && (apVB ? !apVB->bPendingCopy : 1);
  if (apIB->pData && ready) {
    access->pStagingBuffer = 0;
    access->pVertexData = apVB ? apVB->pData : 0;
    access->pIndexData = apIB->pData;
    access->pQuery = 0;
    access->uiVertexSize = 0;
  } else {
    EnterCriticalSection(&DAT_1461e2e90);
    access->pVertexData = 0;
    access->pIndexData = 0;
    access->uiVertexSize = apVB ? apVB->uiSize : 0;
    ID3D11Query *query = FUN_141d20310(&DAT_1461dff00);
    if (!query) {
      D3D11_QUERY_DESC queryDesc = {D3D11_QUERY_EVENT, 0};
      DAT_14609bf88->methods->CreateQuery(DAT_14609bf88, &queryDesc, &query);
    }
    access->pQuery = query;
    WaitBufferUntilReady(apVB, DAT_1461ddc60);
    WaitBufferUntilReady(apIB, DAT_1461ddc60);
    D3D11_BUFFER_DESC bufferdesc = {access->uiVertexSize + apIB->uiSize,
                                    D3D11_USAGE_STAGING,
                                    0,
                                    D3D11_CPU_ACCESS_READ,
                                    0,
                                    0};
    DAT_14609bf88->methods->CreateBuffer(DAT_14609bf88, &bufferdesc, 0,
                                         &access->pStagingBuffer);
    D3D11_BOX box;
    box.top = box.front = 0;
    box.bottom = 1;
    box.back = 1;
    if (apVB) {
      box.left = apVB->uiDataOffset;
      box.right = box.left + apVB->uiSize;
      DAT_146a8cb18->methods->CopySubresourceRegion(
          DAT_146a8cb18, access->pStagingBuffer, 0, 0, 0, 0, apVB->pBuffer, 0,
          &box);
    }
    box.left = apIB->uiDataOffset;
    box.right = box.left + apIB->uiSize;
    DAT_1461ddc60->methods->CopySubresourceRegion(
        DAT_1461ddc60, access->pStagingBuffer, 0, access->uiVertexSize, 0, 0,
        apIB->pBuffer, 0, &box);
    DAT_1461ddc60->methods->End(DAT_1461ddc60, access->pQuery);
    while (abWait) {
      if (DAT_1461e0900.GetTriShapeDataIsReady(access))
        break;
      Sleep(1);
    }
    LeaveCriticalSection(&DAT_1461e2e90);
  }
  return access;
}
} // namespace BSGraphics
}   // namespace f4m_141d1b3f0

// @f4 0x141d1b730
namespace f4m_141d1b730 {
typedef unsigned long long VertexDescriptor;
struct DeviceContext;
struct InputLayout;
struct RasterState;
struct GpuBuffer;
struct MappedResource {
  __m128 *data;
  unsigned rowPitch, depthPitch;
};
struct ContextMethods {
  void *beforeDraw[12];
  void (*drawIndexed)(DeviceContext *, unsigned, unsigned, int);
  void *draw;
  long (*map)(DeviceContext *, GpuBuffer *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*unmap)(DeviceContext *, GpuBuffer *, unsigned);
  void *setConstantBuffers;
  void (*setLayout)(DeviceContext *, InputLayout *);
  void (*setVertexBuffers)(DeviceContext *, unsigned, unsigned,
                           GpuBuffer *const *, const unsigned *,
                           const unsigned *);
  void (*setIndexBuffer)(DeviceContext *, GpuBuffer *, unsigned, unsigned);
  void *beforeRaster[23];
  void (*setRasterState)(DeviceContext *, RasterState *);
};
struct DeviceContext {
  ContextMethods *methods;
};
struct LayoutCache {
  struct Entry {
    VertexDescriptor descriptor;
    InputLayout *layout;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *find(VertexDescriptor key) const;
  bool FUN_141d1c580(Entry *, unsigned, const VertexDescriptor *,
                     InputLayout *const *, unsigned *);
  void FUN_141d20930();
  void insert(const VertexDescriptor &key, unsigned bucket,
              InputLayout *const &value);
};
void FUN_141b10830(unsigned *, VertexDescriptor, unsigned);
// __forceinline: the game inlines this lookup (its loop is in the listing at
// +0x137); MSVC 2012 keeps a plain inline out of line here.
__forceinline LayoutCache::Entry *
LayoutCache::find(VertexDescriptor key) const {
  unsigned hash;
  FUN_141b10830(&hash, key, 0);
  Entry *found = 0;
  if (entries) {
    Entry *entry = entries + (hash & (capacity - 1));
    if (entry && entry->next) {
      do {
        if (entry->descriptor == key) {
          found = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != sentinel);
    }
  }
  return found;
}
inline void LayoutCache::insert(const VertexDescriptor &key, unsigned bucket,
                                InputLayout *const &value) {
  unsigned position;
  while (!FUN_141d1c580(entries, bucket, &key, &value, &position))
    FUN_141d20930();
}
struct RenderThread {
  char renderingState[0x2fb8];
  LayoutCache layouts;
};
extern __declspec(thread) DeviceContext *DAT_146a8cb18;
extern __declspec(thread) RenderThread *DAT_146a8cb20;
extern GpuBuffer *DAT_1461ddc20;
extern RasterState *DAT_14609c8c0[2][3][9][2];
extern bool DAT_14609a008;
// DirectXMath g_XMMask3 and g_XMIdentityR3, bound by address (no DirectXMath
// header in the kit).
extern const __m128 DAT_142c49380, DAT_142c48f50;
InputLayout *FUN_141d15e90(VertexDescriptor);
struct Buffer {
  GpuBuffer *resource;
  char state[0x40];
  unsigned offset;
  void FUN_141d09810(DeviceContext *);
};
struct Geometry {
  VertexDescriptor descriptor;
  Buffer *vertices, *indices;
};
struct DrawSegment {
  unsigned firstIndex, triangles;
};
struct Segments {
  char geometryState[0x20];
  DrawSegment *segments;
  unsigned count;
  char segmentation[8];
  unsigned triangles;
  char visibility[5];
  bool single;
  void FUN_141b9ddb0();
};
struct MatrixRows {
  __m128 row[4];

  MatrixRows transpose() const {
    MatrixRows result;
    __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
    result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
    result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
    __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
    result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
    return result;
  }
};
struct ObjectTransform {
  __m128 rotation[3], translateScale;
  MatrixRows matrix() const {
    __m128 translation = translateScale;
    MatrixRows m;
    __m128 scale =
        _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    m.row[3] = _mm_castsi128_ps(
        _mm_or_si128(_mm_castps_si128(_mm_and_ps(DAT_142c49380, translation)),
                     _mm_castps_si128(DAT_142c48f50)));
    m.row[0] = _mm_mul_ps(rotation[0], scale);
    m.row[1] = _mm_mul_ps(rotation[1], scale);
    m.row[2] = _mm_mul_ps(rotation[2], scale);
    return m;
  }
};
struct DrawRecord {
  Geometry *geometry;
  const ObjectTransform *transform;
  Segments *segments;
  unsigned indexCount;
  unsigned short cull, bias;
};
struct RasterOptions {
  char pipelineState[0xb8];
  int fillMode;
  unsigned rasterSettings[2];
  int scissor;
};
// src: PC_PDB_2019 0x141d1b730
// BSGraphics::RenderZPrePass(const RendererShadowState &, const
// ZPrePassDrawData &, unsigned __int64 &, unsigned short &, unsigned short &).
// Rule 1 (bound by address): written as FUN_141d1b730 so DoZPrePass can carry
// it as a second body. The PDB's references are written as pointers (same
// code); RasterOptions and DrawRecord are stand-ins for RendererShadowState and
// ZPrePassDrawData with only the fields used here.
void FUN_141d1b730(RasterOptions *options, DrawRecord *draw,
                   VertexDescriptor *currentLayout, unsigned short *currentCull,
                   unsigned short *currentBias) {
  Geometry *geometry = draw->geometry;
  const ObjectTransform *transform = draw->transform;
  MappedResource mapped;
  DAT_146a8cb18->methods->map(DAT_146a8cb18, DAT_1461ddc20, 0, 4, 0, &mapped);
  MatrixRows *out = reinterpret_cast<MatrixRows *>(mapped.data);
  *out = transform->matrix().transpose();
  DAT_146a8cb18->methods->unmap(DAT_146a8cb18, DAT_1461ddc20, 0);
  VertexDescriptor masked = geometry->descriptor & 0x401000000000ffULL;
  const VertexDescriptor key = masked;
  if (masked != *currentLayout) {
    *currentLayout = key;
    RenderThread *thread = DAT_146a8cb20;
    InputLayout *layout;
    unsigned bucket;
    LayoutCache::Entry *found = thread->layouts.find(key);
    bool present = found != 0;
    if (present)
      layout = found->layout;
    if (!present) {
      layout = FUN_141d15e90(masked);
      InputLayout *created = layout;
      FUN_141b10830(&bucket, masked, 0);
      thread->layouts.insert(key, bucket, created);
    }
    DAT_146a8cb18->methods->setLayout(DAT_146a8cb18, layout);
  }
  if (*currentCull != draw->cull || *currentBias != draw->bias) {
    *currentCull = draw->cull;
    *currentBias = draw->bias;
    DAT_146a8cb18->methods->setRasterState(
        DAT_146a8cb18, DAT_14609c8c0[options->fillMode][*currentCull]
                                    [*currentBias][options->scissor]);
  }
  geometry->indices->FUN_141d09810(DAT_146a8cb18);
  DAT_146a8cb18->methods->setIndexBuffer(DAT_146a8cb18,
                                         geometry->indices->resource, 57,
                                         geometry->indices->offset);
  unsigned offset;
  unsigned stride = unsigned((geometry->descriptor << 2) & 60);
  offset = geometry->vertices->offset;
  geometry->vertices->FUN_141d09810(DAT_146a8cb18);
  DAT_146a8cb18->methods->setVertexBuffers(
      DAT_146a8cb18, 0, 1, &geometry->vertices->resource, &stride, &offset);
  Segments *segments = draw->segments;
  if (segments && !DAT_14609a008) {
    segments->FUN_141b9ddb0();
    unsigned count =
        segments->single && segments->triangles > 0 ? 1 : segments->count;
    for (unsigned i = 0; i < count; ++i) {
      unsigned first, triangles;
      if (segments->single) {
        first = 0;
        triangles = segments->triangles;
      } else {
        const DrawSegment &segment = segments->segments[i];
        first = segment.firstIndex;
        triangles = segment.triangles;
      }
      DAT_146a8cb18->methods->drawIndexed(DAT_146a8cb18, triangles * 3, first,
                                          0);
    }
  } else {
    DAT_146a8cb18->methods->drawIndexed(DAT_146a8cb18, draw->indexCount, 0, 0);
  }
}
}   // namespace f4m_141d1b730

// @f4 0x141d1bb00
namespace f4m_141d1bb00 {
struct ID3D11Resource {};
struct ID3D11Buffer : ID3D11Resource {};
struct ID3D11InputLayout;
struct ID3D11RasterizerState;
struct ID3D11SamplerState;
struct ID3D11ShaderResourceView;

struct D3D11_MAPPED_SUBRESOURCE {
    void *pData;
    unsigned RowPitch;
    unsigned DepthPitch;
};

struct ID3D11DeviceContext {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void PSSetShaderResources(unsigned StartSlot, unsigned NumViews,
                                      ID3D11ShaderResourceView *const *ppShaderResourceViews);
    virtual void v9();
    virtual void PSSetSamplers(unsigned StartSlot, unsigned NumSamplers, ID3D11SamplerState *const *ppSamplers);
    virtual void v11();
    virtual void DrawIndexed(unsigned IndexCount, unsigned StartIndexLocation, int BaseVertexLocation);
    virtual void v13();
    virtual long Map(ID3D11Resource *pResource, unsigned Subresource, int MapType, unsigned MapFlags,
                     D3D11_MAPPED_SUBRESOURCE *pMappedResource);
    virtual void Unmap(ID3D11Resource *pResource, unsigned Subresource);
    virtual void v16();
    virtual void IASetInputLayout(ID3D11InputLayout *pInputLayout);
    virtual void IASetVertexBuffers(unsigned StartSlot, unsigned NumBuffers,
                                    ID3D11Buffer *const *ppVertexBuffers, const unsigned *pStrides,
                                    const unsigned *pOffsets);
    virtual void IASetIndexBuffer(ID3D11Buffer *pIndexBuffer, int Format, unsigned Offset);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void RSSetState(ID3D11RasterizerState *pRasterizerState);
};

typedef unsigned long long VertexDescriptor;
struct NoOpPreviousValueFunctor {};

struct LayoutCache {
    struct Entry {
        VertexDescriptor descriptor;
        ID3D11InputLayout *layout;
        Entry *next;
        Entry(Entry *link, const VertexDescriptor &key, ID3D11InputLayout *const &value)
            : descriptor(key), layout(value), next(link) {}
    };
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    Entry *FUN_141d1fb70(Entry *);
    Entry *find(VertexDescriptor key) const;
    void FUN_141d20930();
    void insert(const VertexDescriptor &key, unsigned bucket, ID3D11InputLayout *const &value);
};

void FUN_141b10830(unsigned &, VertexDescriptor, unsigned);
ID3D11InputLayout *FUN_141d15e90(VertexDescriptor);

typedef LayoutCache::Entry LayoutEntry;

// SetAt passes the table object in the first argument and the five insert arguments after it.
// @f4-second-body 0x141d1c580
bool FUN_141d1c580(LayoutCache *self, LayoutEntry *apTable, unsigned auiHashValue,
                   const VertexDescriptor &aKey, ID3D11InputLayout *const &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {
        LayoutEntry *slot = &apTable[auiHashValue & (self->capacity - 1)];
        if (!slot->next) {
            new (slot) LayoutEntry(self->sentinel, aKey, aValue);
            --self->freeCount;
            inserted = true;
        } else {
            LayoutEntry *item = slot;
            do {
                if (item->descriptor == aKey) {
                    item->layout = aValue;
                    inserted = true;
                    break;
                }
                item = item->next;
            } while (item != self->sentinel);
            if (!inserted) {
                LayoutEntry *fresh = self->FUN_141d1fb70(apTable);
                if (fresh) {
                    unsigned hash;
                    FUN_141b10830(hash, slot->descriptor, 0);
                    LayoutEntry *head = &apTable[hash & (self->capacity - 1)];
                    if (slot == head) {
                        new (fresh) LayoutEntry(slot->next, aKey, aValue);
                        slot->next = fresh;
                    } else {
                        while (head->next != slot)
                            head = head->next;
                        memcpy_s(fresh, sizeof(LayoutEntry), slot, sizeof(LayoutEntry));
                        head->next = fresh;
                        new (slot) LayoutEntry(self->sentinel, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

__forceinline LayoutCache::Entry *LayoutCache::find(VertexDescriptor key) const {
    unsigned hash;
    FUN_141b10830(hash, key, 0);
    Entry *found = 0;
    if (entries) {
        Entry *entry = entries + (hash & (capacity - 1));
        if (entry && entry->next) {
            do {
                if (entry->descriptor == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}

__forceinline void LayoutCache::insert(const VertexDescriptor &key, unsigned bucket, ID3D11InputLayout *const &value) {
    NoOpPreviousValueFunctor functor;
    while (!FUN_141d1c580(this, entries, bucket, key, value, functor))
        FUN_141d20930();
}

struct RenderThread {
    char renderingState[0x2fb8];
    LayoutCache layouts;
};

namespace BSGraphics {
struct Buffer {
    ID3D11Buffer *pBuffer;
    char bufferState[0x40];
    unsigned DataOffset;
};
extern void FUN_141d09810(const Buffer *apBuffer, ID3D11DeviceContext *apContext);
struct VertexBuffer : Buffer {};
struct IndexBuffer : Buffer {};
struct TriShape {
    VertexDescriptor uiVertexDesc;
    VertexBuffer *pVB;
    IndexBuffer *pIB;
    unsigned uiRefCount;
};
struct Texture {
    ID3D11ShaderResourceView *pSRView;
    char streamingState[0x34];
    unsigned char uiMinLOD;
};
} // namespace BSGraphics
struct BSGeometrySegmentData {
    struct DrawData {
        unsigned uiStartIndex, uiNumPrimitives;
    };
    char geometryState[0x20];
    DrawData *pSegmentDrawData;
    unsigned uiNumDraws, uiNumSegments, uiTotalNumSegments, uiTotalNumPrimitives;
    unsigned uiSegToZeroMap;
    bool bSegmentsChanged, bIgnoreSegments;
    void FUN_141b9ddb0();
};
struct NiAlphaProperty {
    char propertyState[0x28];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
};
struct NiColorA {
    float r, g, b, a;
};

struct MatrixRows {
    __m128 row[4];
    MatrixRows transpose() const {
        MatrixRows result;
        __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
        __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
        __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
        result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
        result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
        __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
        result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
        result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
        return result;
    }
};
extern const __m128 DAT_142c49380, DAT_142c48f50;
static inline MatrixRows matrix(const NiTransform &transform) {
    __m128 translation = _mm_load_ps(&transform.m_Translate.x);
    MatrixRows m;
    __m128 scale = _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    m.row[3] = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(_mm_and_ps(DAT_142c49380, translation)),
                                             _mm_castps_si128(DAT_142c48f50)));
    m.row[0] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt), scale);
    m.row[1] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt), scale);
    m.row[2] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt), scale);
    return m;
}

namespace BSGraphics {
struct RendererShadowState {
    char renderTargets[0xb8];
    int eRasterStateFillMode;
    char rasterModes[0xc4 - 0xbc];
    int eRasterStateScissorMode;
};
struct ZPrePassDrawData {
    TriShape *pTriShape;
    const NiTransform *pTransform;
    BSGeometrySegmentData *pSegmentData;
    unsigned uiNumIndices;
    unsigned short CullMode;
    unsigned short DepthBiasMode;
};
struct AlphaTestZPrePassDrawData : ZPrePassDrawData {
    const Texture *pTexture;
    const NiAlphaProperty *pAlpha;
    NiColorA TexCoordTransform;
    unsigned ClampMode;
};
} // namespace BSGraphics

extern __declspec(thread) ID3D11DeviceContext *DAT_146a8cb18;
extern __declspec(thread) RenderThread *DAT_146a8cb20;
extern ID3D11Buffer *DAT_1461ddc20;
extern ID3D11Buffer *DAT_1461ddc30;
extern ID3D11RasterizerState *DAT_14609c8c0[2][3][9][2];
extern ID3D11SamplerState *DAT_14609d350[][80];
extern bool DAT_14609a008;
extern float DAT_142c5b73c, DAT_142e36090, DAT_142c57a78;

__forceinline void DrawSegments(BSGeometrySegmentData *segments, unsigned indexCount) {
    if (segments && !DAT_14609a008) {
        segments->FUN_141b9ddb0();
        unsigned count =
            segments->bIgnoreSegments && segments->uiTotalNumPrimitives > 0 ? 1 : segments->uiNumDraws;
        for (unsigned i = 0; i < count; ++i) {
            unsigned first, triangles;
            if (segments->bIgnoreSegments) {
                first = 0;
                triangles = segments->uiTotalNumPrimitives;
            } else {
                const BSGeometrySegmentData::DrawData &segment = segments->pSegmentDrawData[i];
                first = segment.uiStartIndex;
                triangles = segment.uiNumPrimitives;
            }
            DAT_146a8cb18->DrawIndexed(triangles * 3, first, 0);
        }
    } else {
        DAT_146a8cb18->DrawIndexed(indexCount, 0, 0);
    }
}

namespace BSGraphics {
// src: PC_PDB_2019 0x141d1bb00
void RenderAlphaTestZPrePass(const BSGraphics::RendererShadowState &rshadowState,
                             const BSGraphics::AlphaTestZPrePassDrawData &aZPreData,
                             unsigned long long &aVertexDesc, unsigned short &aCullmode,
                             unsigned short &aDepthBiasMode, ID3D11SamplerState **aCurSamplerState) {
    const NiTransform *transform = aZPreData.pTransform;
    const Texture *texture = aZPreData.pTexture;
    TriShape *geometry = aZPreData.pTriShape;
    const NiAlphaProperty *material = aZPreData.pAlpha;
    bool sso = (geometry->uiVertexDesc & 0x802000000000000ULL) != 0;
    VertexDescriptor uivertexdesc = (geometry->uiVertexDesc & 0xc030000f000fffULL) | 0x2000000000000ULL;
    const VertexDescriptor key = uivertexdesc;
    D3D11_MAPPED_SUBRESOURCE mappedData;
    DAT_146a8cb18->Map(DAT_1461ddc20, 0, 4, 0, &mappedData);
    *static_cast<MatrixRows *>(mappedData.pData) = matrix(*transform).transpose();
    float *pf = reinterpret_cast<float *>(mappedData.pData);
    pf[16] = aZPreData.TexCoordTransform.r;
    pf[17] = aZPreData.TexCoordTransform.g;
    pf[18] = aZPreData.TexCoordTransform.b;
    pf[19] = aZPreData.TexCoordTransform.a;
    DAT_146a8cb18->Unmap(DAT_1461ddc20, 0);
    DAT_146a8cb18->Map(DAT_1461ddc30, 0, 4, 0, &mappedData);
    static_cast<float *>(mappedData.pData)[0] = material->m_ucAlphaTestRef * DAT_142c5b73c + DAT_142e36090;
    static_cast<float *>(mappedData.pData)[1] = sso ? 0.0f : DAT_142c57a78;
    DAT_146a8cb18->Unmap(DAT_1461ddc30, 0);
    DAT_146a8cb18->PSSetShaderResources(0, 1, &texture->pSRView);
    ID3D11SamplerState *sampler = DAT_14609d350[aZPreData.ClampMode][texture->uiMinLOD];
    if (*aCurSamplerState != sampler) {
        *aCurSamplerState = sampler;
        DAT_146a8cb18->PSSetSamplers(0, 1, &sampler);
    }
    if (uivertexdesc != aVertexDesc) {
        aVertexDesc = uivertexdesc;
        RenderThread *thread = DAT_146a8cb20;
        ID3D11InputLayout *layout;
        unsigned bucket;
        LayoutCache::Entry *found = thread->layouts.find(uivertexdesc);
        bool present = found != 0;
        if (present)
            layout = found->layout;
        if (!present) {
            layout = FUN_141d15e90(uivertexdesc);
            ID3D11InputLayout *const &pinputlayout = static_cast<ID3D11InputLayout *>(layout);
            FUN_141b10830(bucket, uivertexdesc, 0);
            thread->layouts.insert(key, bucket, pinputlayout);
        }
        DAT_146a8cb18->IASetInputLayout(layout);
    }
    if (aCullmode != aZPreData.CullMode || aDepthBiasMode != aZPreData.DepthBiasMode) {
        aCullmode = aZPreData.CullMode;
        aDepthBiasMode = aZPreData.DepthBiasMode;
        DAT_146a8cb18->RSSetState(DAT_14609c8c0[rshadowState.eRasterStateFillMode][aCullmode][aDepthBiasMode]
                                               [rshadowState.eRasterStateScissorMode]);
    }
    FUN_141d09810(geometry->pIB, DAT_146a8cb18);
    DAT_146a8cb18->IASetIndexBuffer(geometry->pIB->pBuffer, 57, geometry->pIB->DataOffset);
    unsigned uioffset;
    unsigned uistride = unsigned((geometry->uiVertexDesc << 2) & 60);
    uioffset = geometry->pVB->DataOffset;
    FUN_141d09810(geometry->pVB, DAT_146a8cb18);
    DAT_146a8cb18->IASetVertexBuffers(0, 1, &geometry->pVB->pBuffer, &uistride, &uioffset);
    DrawSegments(aZPreData.pSegmentData, aZPreData.uiNumIndices);
}
} // namespace BSGraphics
}   // namespace f4m_141d1bb00

// @f4 0x141d1bff0
namespace f4m_141d1bff0 {
extern __declspec(thread) uint8_t DAT_146a8d534;

uint8_t FUN_141d1bff0(uint8_t argument1)

{
  uint8_t value1;
  value1 = DAT_146a8d534;
  DAT_146a8d534 = argument1;
  return value1;
}
}   // namespace f4m_141d1bff0
