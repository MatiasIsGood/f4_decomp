// src/f4staging/f4blk_142890000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x1428911d0
namespace f4m_1428911d0 {
extern void* DAT_146732e08;

void FUN_1428911d0()
{
    DAT_146732e08 = 0;
}
}   // namespace f4m_1428911d0

// @f4 0x1428911f0
namespace f4m_1428911f0 {
namespace BSSkin {
class Instance {
public:
  char objectAndBones[0x28];
  struct BoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
  } BoneTransA;
};
} // namespace BSSkin
class BSMergeInstancedTriShape;
namespace BSGraphics {
class TriShape;
}
class BSGeometry {
public:
  // Virtual slot 63 receives the geometry as its first argument.
  struct Methods {
    void *baseMethods[63];
    BSMergeInstancedTriShape *(*IsBSMergeInstancedTriShape)(BSGeometry *);
  } *methods;
  char objectState[0x138];
  BSSkin::Instance *spSkinInstance;
  BSGraphics::TriShape *pRendererData;
  unsigned __int64 uiVertexDesc;
  unsigned char ucType;
  char shapeState[7];
};
class BSTriShape : public BSGeometry {
public:
  unsigned uiNumTriangles;
};
class BSMeshLODTriShape : public BSTriShape {
public:
  unsigned GetNumPrimitivesAtLodMode(unsigned auiLODMode) const;
};
class BSMergeInstancedTriShape : public BSTriShape {
public:
  unsigned GetNumPrimitivesAtLodMode(unsigned auiLODMode) const;
};
struct DrawBuffer {
  unsigned constantBytes;
  unsigned char valid, textureCount, shaderResourceCount, flags;
  unsigned boneBytes, rasterMode, instanceCount, startIndex;
  char graphicsState[0x24];
  unsigned indexCount;
  char commands[0x28];
  BSTriShape *dynamicShape;
  unsigned __int64 instances;
  unsigned stencilRef, worldOffset, previousWorldOffset;
};

struct ID3D11InputLayout;
struct ID3D11BlendState;
namespace BSGraphics {
class VertexBuffer;
class IndexBuffer;
class VertexShader;
struct ImmutableConstantBuffer;
struct CommandBufferPlatform {
  ID3D11InputLayout *pIl;
  VertexBuffer *pVb;
  IndexBuffer *pIb;
  ImmutableConstantBuffer *pPSPerGeometryConstants;
  ID3D11BlendState *pBlend;
  unsigned uiStride;
};
struct CommandBufferTexture {
  void *pTexture;
  void *pSampler;
  unsigned uiSlot;
};
struct CommandBufferShaderResource {
  void *pResource;
  unsigned uiSlot;
};
enum AlphaBlendMode : int;
enum AlphaBlendWriteMode : int;
class Renderer {
public:
  void BuildDrawCommandBuffer(TriShape *, CommandBufferPlatform *, VertexShader *, AlphaBlendMode,
                              AlphaBlendWriteMode, const char *, unsigned, const char *, unsigned,
                              unsigned);
};
} // namespace BSGraphics
extern BSGraphics::Renderer DAT_1461e0900;

class BSShader {
public:
  struct BuildCommandBufferParam {
    BSTriShape *pGeometry;
    unsigned uiVertexConstantCount, uiPixelConstantCount, uiTextureCount, uiShaderResourceCount,
        uiLODMode;
    const char *pVertexConstants, *pPixelConstants;
    BSGraphics::CommandBufferTexture *pTextures;
    BSGraphics::CommandBufferShaderResource *pShaderResources;
    BSGraphics::VertexShader *pVertexShader;
    BSGraphics::AlphaBlendMode eAlphaBlendMode;
    BSGraphics::AlphaBlendWriteMode eWriteMode;
    unsigned eRasterMode, uiStencilRef, uiWorldOffset, uiPreviousWorldOffset, uiInstanceCount;
    unsigned uiFlags;
  };
  void *BuildCommandBuffer(BuildCommandBufferParam &);
};

// src: PC_PDB_2019 0x1428911f0
void *BSShader::BuildCommandBuffer(BuildCommandBufferParam &aParam) {
  unsigned boneTransformBytes =
      aParam.pGeometry->spSkinInstance ? aParam.pGeometry->spSkinInstance->BoneTransA.size * 48 : 0;
  unsigned vertexBytes = aParam.uiVertexConstantCount * 16;
  unsigned pixelBytes = aParam.uiPixelConstantCount * 16;
  unsigned headerBytes =
      unsigned(sizeof(DrawBuffer) + sizeof(BSGraphics::CommandBufferPlatform)) + vertexBytes;
  unsigned tableBytes =
      2u * boneTransformBytes +
      unsigned(sizeof(BSGraphics::CommandBufferTexture)) * aParam.uiTextureCount +
      unsigned(sizeof(BSGraphics::CommandBufferShaderResource)) * aParam.uiShaderResourceCount;
  size_t commandBytes = headerBytes + tableBytes;
  DrawBuffer *buffer = static_cast<DrawBuffer *>(
      MemoryManager::Instance().Allocate(static_cast<unsigned>(commandBytes), 0, false));
  char *constants = reinterpret_cast<char *>(buffer + 1) + 2 * boneTransformBytes;
  BSGraphics::CommandBufferTexture *textures =
      reinterpret_cast<BSGraphics::CommandBufferTexture *>(constants + vertexBytes);
  BSGraphics::CommandBufferShaderResource *shaderResources =
      reinterpret_cast<BSGraphics::CommandBufferShaderResource *>(textures + aParam.uiTextureCount);
  BSGraphics::CommandBufferPlatform *platform = reinterpret_cast<BSGraphics::CommandBufferPlatform *>(
      shaderResources + aParam.uiShaderResourceCount);
  BSTriShape *shape = aParam.pGeometry;
  BSMergeInstancedTriShape *merge = shape->methods->IsBSMergeInstancedTriShape(shape);
  buffer->dynamicShape = aParam.pGeometry->ucType == 4 ? aParam.pGeometry : 0;
  buffer->boneBytes = boneTransformBytes * 2;
  buffer->constantBytes = vertexBytes;
  buffer->textureCount = static_cast<unsigned char>(aParam.uiTextureCount);
  buffer->shaderResourceCount = static_cast<unsigned char>(aParam.uiShaderResourceCount);
  buffer->valid = 1;
  unsigned &rasterMode = buffer->rasterMode;
  rasterMode = aParam.eRasterMode;
  buffer->startIndex = 0;
  if (merge) {
    unsigned &count = buffer->indexCount;
    count = aParam.pGeometry->ucType == 5 ? merge->GetNumPrimitivesAtLodMode(aParam.uiLODMode) * 3
                                          : aParam.pGeometry->uiNumTriangles * 3;
  } else {
    unsigned &count = buffer->indexCount;
    count = aParam.pGeometry->ucType == 5
                ? static_cast<const BSMeshLODTriShape *>(shape)->GetNumPrimitivesAtLodMode(
                      aParam.uiLODMode) *
                      3
                : aParam.pGeometry->uiNumTriangles * 3;
  }
  buffer->instances = 0;
  buffer->stencilRef = aParam.uiStencilRef;
  buffer->worldOffset = aParam.uiWorldOffset;
  buffer->previousWorldOffset = aParam.uiPreviousWorldOffset;
  buffer->instanceCount = aParam.uiInstanceCount;
  buffer->flags = static_cast<unsigned char>(aParam.uiFlags);
  memcpy(constants, aParam.pVertexConstants, vertexBytes);
  memcpy(textures, aParam.pTextures, aParam.uiTextureCount * sizeof(BSGraphics::CommandBufferTexture));
  memcpy(shaderResources, aParam.pShaderResources,
         aParam.uiShaderResourceCount * sizeof(BSGraphics::CommandBufferShaderResource));
  DAT_1461e0900.BuildDrawCommandBuffer(aParam.pGeometry->pRendererData, platform, aParam.pVertexShader,
                                       aParam.eAlphaBlendMode, aParam.eWriteMode,
                                       aParam.pVertexConstants, aParam.uiVertexConstantCount * 16,
                                       aParam.pPixelConstants, pixelBytes, buffer->boneBytes);
  return buffer;
}
}   // namespace f4m_1428911f0

// @f4 0x142891430
namespace f4m_142891430 {
void FUN_142891bf0();

void FUN_142891430(void)
{
    FUN_142891bf0();
    return;
}
}   // namespace f4m_142891430

// @f4 0x142891440
namespace f4m_142891440 {
// src: PC_PDB_2019 0x142891440
class BSIStream;

class BSReloadShaderI
{
public:
    virtual void ReloadShaders(BSIStream* apStream) = 0;
};

class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    virtual void ReloadShaders(BSIStream* apStream) override;
    void Load(BSIStream* apStream);
};

// src: PC_PDB_2019 0x142891440
void BSShader::ReloadShaders(BSIStream* apStream)
{
    Load(apStream);
}
}   // namespace f4m_142891440

// @f4 0x142891450
namespace f4m_142891450 {
struct KeyedObject
{
    uint32_t id;
};

// Entry that keys on the object's own id.
struct ObjectEntry
{
    KeyedObject* value;
    ObjectEntry* next;
};

// Entry that stores the id next to the object.
struct IdEntry
{
    uint32_t key;
    KeyedObject* value;
    IdEntry* next;
};

template <class E>
struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    E* sentinel;
    uint64_t pad18;
    E* entries;
    uint64_t pad28;
};

struct LoadStream
{
    uint64_t pad00;
    uint64_t input;
    bool hasData;
};

struct ObjectMaps
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ScatterTable<ObjectEntry> mapA;
    ScatterTable<IdEntry> mapB;
    ScatterTable<IdEntry> mapC;
    ScatterTable<ObjectEntry> mapD;
    ScatterTable<ObjectEntry> mapE;

    void FUN_142891450(LoadStream* stream);
};

extern uint8_t DAT_1461e0900;
extern void FUN_141cc5a20(uint64_t* input, uint32_t* out, uint32_t size);
extern KeyedObject* FUN_141d10580(void* registry, LoadStream* stream);
extern KeyedObject* FUN_141d10880(void* registry, LoadStream* stream);
extern KeyedObject* FUN_141d10a30(void* registry, LoadStream* stream);
extern KeyedObject* FUN_141d10d40(void* registry, LoadStream* stream);
extern KeyedObject* FUN_141d10fb0(void* registry, LoadStream* stream);
extern void FUN_142895210(ScatterTable<ObjectEntry>* table);
extern void FUN_142895010(ScatterTable<IdEntry>* table);
extern void FUN_142894f10(ScatterTable<IdEntry>* table);
extern void FUN_142895110(ScatterTable<ObjectEntry>* table);
extern void FUN_142894e10(ScatterTable<ObjectEntry>* table);

template <class E>
static inline E* FindFree(ScatterTable<E>* t, E* entries)
{
    E* freeEntry = 0;
    uint32_t freeCount = t->freeCount;
    if (freeCount) {
        do {
            t->freeCursor = (t->freeCursor - 1) & (t->capacity - 1);
            E* c = &entries[t->freeCursor];
            if (!c->next)
                freeEntry = c;
        } while (!freeEntry);
        t->freeCount = freeCount - 1;
    }
    return freeEntry;
}

// Reads five id-keyed object lists from a save stream into the five lookup maps.
void ObjectMaps::FUN_142891450(LoadStream* stream)
{
    uint32_t countA = 0;
    uint32_t countB = 0;
    uint32_t countC = 0;
    uint32_t countD = 0;
    uint32_t countE = 0;
    uint32_t key;
    if (stream->hasData) {
        FUN_141cc5a20(&stream->input, &countA, 4);
        FUN_141cc5a20(&stream->input, &countB, 4);
        FUN_141cc5a20(&stream->input, &countC, 4);
        FUN_141cc5a20(&stream->input, &countD, 4);
        FUN_141cc5a20(&stream->input, &countE, 4);
        for (uint32_t i = 0; i < countA; ++i) {
            KeyedObject* obj = FUN_141d10580(&DAT_1461e0900, stream);
            if (obj) {
                ScatterTable<ObjectEntry>* t = &mapA;
                key = obj->id;
                for (;;) {
                    ObjectEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        ObjectEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            ObjectEntry* end = t->sentinel;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        ObjectEntry* e = bucket;
                        do {
                            if (e->value->id == key) {
                                e->value = obj;
                                goto nextA;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        ObjectEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            ObjectEntry* home = &entries[bucket->value->id & (t->capacity - 1)];
                            if (bucket == home) {
                                ObjectEntry* chain = bucket->next;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(ObjectEntry), bucket, sizeof(ObjectEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    FUN_142895210(t);
                }
            }
        nextA:;
        }
        for (uint32_t i = 0; i < countB; ++i) {
            KeyedObject* obj = FUN_141d10880(&DAT_1461e0900, stream);
            if (obj) {
                ScatterTable<IdEntry>* t = &mapB;
                key = obj->id;
                for (;;) {
                    IdEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        IdEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            IdEntry* end = t->sentinel;
                            bucket->key = key;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        IdEntry* e = bucket;
                        do {
                            if (e->key == key) {
                                e->value = obj;
                                goto nextB;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        IdEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            IdEntry* home = &entries[bucket->key & (t->capacity - 1)];
                            if (bucket == home) {
                                IdEntry* chain = bucket->next;
                                freeEntry->key = key;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(IdEntry), bucket, sizeof(IdEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->key = key;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    FUN_142895010(t);
                }
            }
        nextB:;
        }
        for (uint32_t i = 0; i < countC; ++i) {
            KeyedObject* obj = FUN_141d10a30(&DAT_1461e0900, stream);
            if (obj) {
                ScatterTable<IdEntry>* t = &mapC;
                key = obj->id;
                for (;;) {
                    IdEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        IdEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            IdEntry* end = t->sentinel;
                            bucket->key = key;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        IdEntry* e = bucket;
                        do {
                            if (e->key == key) {
                                e->value = obj;
                                goto nextC;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        IdEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            IdEntry* home = &entries[bucket->key & (t->capacity - 1)];
                            if (bucket == home) {
                                IdEntry* chain = bucket->next;
                                freeEntry->key = key;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(IdEntry), bucket, sizeof(IdEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->key = key;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    FUN_142894f10(t);
                }
            }
        nextC:;
        }
        for (uint32_t i = 0; i < countD; ++i) {
            KeyedObject* obj = FUN_141d10d40(&DAT_1461e0900, stream);
            if (obj) {
                ScatterTable<ObjectEntry>* t = &mapD;
                key = obj->id;
                for (;;) {
                    ObjectEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        ObjectEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            ObjectEntry* end = t->sentinel;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        ObjectEntry* e = bucket;
                        do {
                            if (e->value->id == key) {
                                e->value = obj;
                                goto nextD;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        ObjectEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            ObjectEntry* home = &entries[bucket->value->id & (t->capacity - 1)];
                            if (bucket == home) {
                                ObjectEntry* chain = bucket->next;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(ObjectEntry), bucket, sizeof(ObjectEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    FUN_142895110(t);
                }
            }
        nextD:;
        }
        for (uint32_t i = 0; i < countE; ++i) {
            KeyedObject* obj = FUN_141d10fb0(&DAT_1461e0900, stream);
            if (obj) {
                ScatterTable<ObjectEntry>* t = &mapE;
                key = obj->id;
                for (;;) {
                    ObjectEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        ObjectEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            ObjectEntry* end = t->sentinel;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        ObjectEntry* e = bucket;
                        do {
                            if (e->value->id == key) {
                                e->value = obj;
                                goto nextE;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        ObjectEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            ObjectEntry* home = &entries[bucket->value->id & (t->capacity - 1)];
                            if (bucket == home) {
                                ObjectEntry* chain = bucket->next;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(ObjectEntry), bucket, sizeof(ObjectEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    FUN_142894e10(t);
                }
            }
        nextE:;
        }
    }
}
}   // namespace f4m_142891450

// @f4 0x142891bf0
namespace f4m_142891bf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x2c];
    int m2c;
    int m30;
    int m34;
    uint8_t pad38[0x10];
    Object2* m48;
    uint8_t pad50[0xc];
    int m5c;
    int m60;
    int m64;
    uint8_t pad68[0x10];
    Object3* m78;
    uint8_t pad80[0xc];
    int m8c;
    int m90;
    int m94;
    uint8_t pad98[0x10];
    Object4* ma8;
    uint8_t padb0[0xc];
    int mbc;
    int mc0;
    int mc4;
    uint8_t padc8[0x10];
    Object5* md8;
    uint8_t pade0[0xc];
    int mec;
    int mf0;
    int mf4;
    uint8_t padf8[0x10];
    Object6* m108;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    void* m0;
    void* m8;
};

struct Object4
{
    void* m0;
    void* m8;
};

struct Object5
{
    void* m0;
    void* m8;
};

struct Object6
{
    void* m0;
    void* m8;
};

extern "C" unsigned char DAT_1461e0900[];
extern "C" void FUN_141d10860(void*, void*);
extern "C" void FUN_141d10a10(void*, void*);
extern "C" void FUN_141d10bc0(void*, void*);
extern "C" void FUN_141d10f10(void*, void*);
extern "C" void FUN_141d11140(void*, void*);

void FUN_142891bf0(Object* apArg1)
{
    Object2* value2 = apArg1->m48;
    int value3 = 0;
    if (value2 != 0)
    {
        int value4 = apArg1->m2c;
        if (value4 != 0)
        {
            do
            {
                value4--;
                if (value2->m8 != 0)
                {
                    FUN_141d10860(&DAT_1461e0900, value2->m0);
                    (&value2->m8)[0] = 0;
                }
                value2 = (Object2*)((uint8_t*)value2 + 0x10);
            } while (value4 != 0);
        }
    }
    else
    {
        (&apArg1->m2c)[0] = value3;
    }
    int value5 = apArg1->m2c;
    (&apArg1->m30)[0] = value5;
    (&apArg1->m34)[0] = value5;
    if (apArg1->m78 != 0)
    {
        int value7 = apArg1->m5c;
        if (value7 != 0)
        {
            Object3* value6 = (Object3*)((uint8_t*)apArg1->m78 + 0x10);
            do
            {
                value7--;
                if (((void**)value6)[0] != 0)
                {
                    FUN_141d10a10(&DAT_1461e0900, ((void**)value6)[-1]);
                    ((void**)value6)[0] = 0;
                }
                value6 = (Object3*)((uint8_t*)value6 + 0x18);
            } while (value7 != 0);
        }
    }
    else
    {
        (&apArg1->m5c)[0] = value3;
    }
    int value8 = apArg1->m5c;
    (&apArg1->m60)[0] = value8;
    (&apArg1->m64)[0] = value8;
    if (apArg1->ma8 != 0)
    {
        int value10 = apArg1->m8c;
        if (value10 != 0)
        {
            Object4* value9 = (Object4*)((uint8_t*)apArg1->ma8 + 0x10);
            do
            {
                value10--;
                if (((void**)value9)[0] != 0)
                {
                    FUN_141d10bc0(&DAT_1461e0900, ((void**)value9)[-1]);
                    ((void**)value9)[0] = 0;
                }
                value9 = (Object4*)((uint8_t*)value9 + 0x18);
            } while (value10 != 0);
        }
    }
    else
    {
        (&apArg1->m8c)[0] = value3;
    }
    int value11 = apArg1->m8c;
    (&apArg1->m90)[0] = value11;
    (&apArg1->m94)[0] = value11;
    if (apArg1->md8 != 0)
    {
        int value13 = apArg1->mbc;
        if (value13 != 0)
        {
            Object5* value12 = apArg1->md8;
            do
            {
                value13--;
                if (value12->m8 != 0)
                {
                    FUN_141d10f10(&DAT_1461e0900, value12->m0);
                    (&value12->m8)[0] = 0;
                }
                value12 = (Object5*)((uint8_t*)value12 + 0x10);
            } while (value13 != 0);
        }
    }
    else
    {
        (&apArg1->mbc)[0] = value3;
    }
    int value14 = apArg1->mbc;
    (&apArg1->mc0)[0] = value14;
    (&apArg1->mc4)[0] = value14;
    if (apArg1->m108 != 0)
    {
        int value16 = apArg1->mec;
        if (value16 != 0)
        {
            Object6* value15 = apArg1->m108;
            do
            {
                value16--;
                if (value15->m8 != 0)
                {
                    FUN_141d11140(&DAT_1461e0900, value15->m0);
                    (&value15->m8)[0] = 0;
                }
                value15 = (Object6*)((uint8_t*)value15 + 0x10);
            } while (value16 != 0);
        }
    }
    else
    {
        (&apArg1->mec)[0] = value3;
    }
    int value17 = apArg1->mec;
    (&apArg1->mf0)[0] = value17;
    (&apArg1->mf4)[0] = value17;
}
}   // namespace f4m_142891bf0

// @f4 0x142891db0
namespace f4m_142891db0 {
extern unsigned char DAT_1461e0900[];
extern unsigned char DAT_146732e10[];
extern unsigned char DAT_146732e18[];
extern unsigned char DAT_146732e20[];
extern unsigned char DAT_146732e28[];
unsigned char FUN_141d10400(__int64, __int64, __int64, __int64, __int64);

unsigned char FUN_142891db0(__int64 a0, int a1, int a2, int a3, int a4)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    unsigned char v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    unsigned int v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    unsigned char v1040;
    __int64 v1041;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    unsigned char v1051;
    unsigned char v1060;
    unsigned char v1062;
    __int64 t11;
    __int64 t12;
    __int64 t20;
    __int64 t21;
    uint64_t hsFound;
    uint64_t dsFound;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 72));
    v1006 = (unsigned int)((unsigned int)0);
    v1007 = (__int64)((__int64)(a0));
    v1008 = (unsigned int)((unsigned int)(a3));
    v1009 = (unsigned int)((unsigned int)(v1006));
    hsFound = v1006;
    dsFound = v1006;
    if (v1005 != (__int64)0) {
        v1010 = (unsigned int)(*(int*)((char*)(v1007) + 44));
        v1011 = (unsigned int)((unsigned int)(a1));
        v1012 = (unsigned int)(v1010 - (unsigned int)1);
        v1013 = (__int64)(v1012 & v1011);
        v1014 = (__int64)(v1013 << (unsigned char)4);
        v1015 = (__int64)(v1014 + v1005);
        if (v1015 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1015) + 8) != v1009) {
                L142891df3:;
                v1016 = (__int64)(*(__int64*)((char*)(v1015)));
                if ((int)*(int*)((char*)(v1016)) != (int)((unsigned int)(a1))) {
                    v1015 = (__int64)(*(__int64*)((char*)(v1015) + 8));
                    if (v1015 == (__int64)0) goto L142891e0e;
                    if (v1015 != (__int64)*(__int64*)((char*)(v1007) + 56)) goto L142891df3;
                    goto L142891e0e;
                }
                v1009 = (__int64)(v1015);
            }
        }
    }
    L142891e0e:;
    v1017 = (unsigned char)(v1009 != (__int64)0);
    if (v1017 != (unsigned char)0) {
        v1018 = (__int64)(*(__int64*)((char*)(v1009)));
        *(__int64*)DAT_146732e10 = (__int64)(v1018);
    } else {
        v1018 = (__int64)((__int64)(*(__int64*)DAT_146732e10));
    }
    if ((unsigned int)(a2) != (unsigned int)0) {
        v1019 = (__int64)(*(__int64*)((char*)(v1007) + 120));
        if (v1019 != (__int64)0) {
            v1020 = (unsigned int)(*(int*)((char*)(v1007) + 92));
            v1021 = (unsigned int)((unsigned int)(a2));
            v1022 = (unsigned int)(v1020 - (unsigned int)1);
            v1023 = (__int64)(v1022 & v1021);
            t11 = (__int64)(v1023 << (int)1);
            v1024 = (__int64)(v1023 + t11);
            t12 = (__int64)(v1024 << (int)3);
            v1009 = (__int64)(v1019 + t12);
            if (v1009 != (__int64)0) {
                if ((__int64)*(__int64*)((char*)(v1009) + 16) != v1006) {
                    L142891e60:;
                    if ((int)*(int*)((char*)(v1009)) == (int)((unsigned int)(a2))) {
                        hsFound = v1009;
                        goto L142891f1c;
                    }
                    v1009 = (__int64)(*(__int64*)((char*)(v1009) + 16));
                    if (v1009 != (__int64)0) {
                        if (v1009 != (__int64)*(__int64*)((char*)(v1007) + 104)) goto L142891e60;
                    }
                }
            }
        }
    }
    L142891e78:;
    v1025 = (__int64)((__int64)(*(__int64*)DAT_146732e18));
    L142891e7f:;
    if ((unsigned int)(v1008) != (unsigned int)0) {
        v1026 = (__int64)(*(__int64*)((char*)(v1007) + 168));
        if (v1026 != (__int64)0) {
            v1027 = (unsigned int)(*(int*)((char*)(v1007) + 140));
            v1028 = (unsigned int)(v1027 - (unsigned int)1);
            v1029 = (__int64)(v1028 & v1008);
            t20 = (__int64)(v1029 << (int)1);
            v1030 = (__int64)(v1029 + t20);
            t21 = (__int64)(v1030 << (int)3);
            v1009 = (__int64)(v1026 + t21);
            if (v1009 != (__int64)0) {
                if ((__int64)*(__int64*)((char*)(v1009) + 16) != v1006) {
                    L142891eb0:;
                    if ((int)*(int*)((char*)(v1009)) == (int)((unsigned int)(v1008))) {
                        dsFound = v1009;
                        goto L142891f35;
                    }
                    v1009 = (__int64)(*(__int64*)((char*)(v1009) + 16));
                    if (v1009 != (__int64)0) {
                        if (v1009 != (__int64)*(__int64*)((char*)(v1007) + 152)) goto L142891eb0;
                    }
                }
            }
        }
    }
    L142891eca:;
    v1031 = (__int64)((__int64)(*(__int64*)DAT_146732e20));
    L142891ed1:;
    v1032 = (__int64)(*(__int64*)((char*)(v1007) + 216));
    if (v1032 == (__int64)0) goto L142891f4a;
    v1034 = (unsigned int)(*(int*)((char*)(v1007) + 188));
    v1035 = (unsigned int)((int)(a4));
    v1036 = (unsigned int)(v1034 - (unsigned int)1);
    v1037 = (__int64)(v1036 & v1035);
    v1038 = (__int64)(v1037 << (unsigned char)4);
    v1009 = (__int64)(v1038 + v1032);
    if (v1009 == (__int64)0) goto L142891f4a;
    if ((__int64)*(__int64*)((char*)(v1009) + 8) == v1006) goto L142891f4a;
    do {
        v1039 = (__int64)(*(__int64*)((char*)(v1009)));
        if ((int)*(int*)((char*)(v1039)) == (int)((unsigned int)(v1035))) goto L142891f47;
        v1009 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        if (v1009 == (__int64)0) goto L142891f4a;
    } while (v1009 != (__int64)*(__int64*)((char*)(v1007) + 200));
    goto L142891f4a;
    L142891f1c:;
    if ((uint64_t)hsFound > (uint64_t)0) {
        goto L142891f1b;
    }
    goto L142891e78;
    L142891f1b:;
    v1025 = (__int64)(*(__int64*)((char*)(hsFound) + 8));
    *(__int64*)DAT_146732e18 = (__int64)(v1025);
    goto L142891e7f;
    L142891f35:;
    if ((uint64_t)dsFound > (uint64_t)0) {
        goto L142891f34;
    }
    goto L142891eca;
    L142891f34:;
    v1031 = (__int64)(*(__int64*)((char*)(dsFound) + 8));
    *(__int64*)DAT_146732e20 = (__int64)(v1031);
    goto L142891ed1;
    L142891f47:;
    v1006 = (__int64)(v1009);
    L142891f4a:;
    v1040 = (unsigned char)(v1006 != (__int64)0);
    if (v1040 != (unsigned char)0) {
        v1041 = (__int64)(*(__int64*)((char*)(v1006)));
        *(__int64*)DAT_146732e28 = (__int64)(v1041);
    } else {
        v1041 = (__int64)((__int64)(*(__int64*)DAT_146732e28));
    }
    if (v1017 != (unsigned char)0) {
        if (v1040 != (unsigned char)0) {
            v1044 = (__int64)((__int64)DAT_1461e0900);
            v1045 = (__int64)(v1025);
            v1046 = (__int64)(v1018);
            v1051 = (unsigned char)FUN_141d10400((__int64)(v1044), (__int64)(v1046), (__int64)(v1045), (__int64)(v1031), (__int64)(v1041));
            v1060 = (unsigned char)((unsigned char)1);
            return (unsigned char)(v1060);
        }
    }
    v1062 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1062);
}
}   // namespace f4m_142891db0

// @f4 0x142891fb0
namespace f4m_142891fb0 {
struct HashEntry_142891fb0 {
    uint32_t* key;                  
    HashEntry_142891fb0* next;      
};

struct HashTable_142891fb0 {
    uint8_t unk000[0xec];
    uint32_t bucketCount;           
    uint8_t unk0f0[0x08];
    HashEntry_142891fb0* end;       
    uint8_t unk100[0x08];
    HashEntry_142891fb0* buckets;   
};

extern uint32_t* DAT_146732e30;

bool FUN_142891fb0(HashTable_142891fb0* table, uint32_t key)
{
    HashEntry_142891fb0* found = 0;
    if (table->buckets != 0) {
        HashEntry_142891fb0* entry = &table->buckets[(table->bucketCount - 1) & key];
        if (entry != 0 && entry->next != 0) {
            do {
                if (*entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        DAT_146732e30 = found->key;
    return ok;
}
}   // namespace f4m_142891fb0
