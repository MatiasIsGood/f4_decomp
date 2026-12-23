// src/f4staging/f4blk_141d00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141d004f0
namespace f4m_141d004f0 {
struct Element_141d004f0
{
    void* data;
};

struct Bucket_141d004f0
{
    uint64_t pad;
    Element_141d004f0* items;   // 0x08
};

struct Owner_141d004f0
{
    char pad[0x170];
    Bucket_141d004f0* buckets[1];   // 0x170
};

void FUN_141b41ed0(Element_141d004f0* self, const Element_141d004f0* source) throw();

void FUN_141d004f0(Owner_141d004f0* self, uint32_t bucket, uint32_t index, const Element_141d004f0* source)
{
    FUN_141b41ed0(&self->buckets[bucket]->items[index], source);
}
}   // namespace f4m_141d004f0

// @f4 0x141d00680
namespace f4m_141d00680 {
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();  // MemoryManager::UpdateInitState
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& aRhs) throw();
    const char* pString;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pNew)
    {
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

namespace BSGraphics
{
    class StructuredBuffer;
    class Texture;
    class Renderer
    {
    public:
        void WriteToStructuredBuffer(StructuredBuffer* apBuffer, void* apSource, unsigned int auiElementSize, unsigned int auiElementCount) throw();
    };
}
extern BSGraphics::Renderer DAT_1461e0900;
extern void FUN_141d0b390(BSGraphics::Renderer* self) throw();  // Renderer lock
extern void FUN_141d0b3b0(BSGraphics::Renderer* self) throw();  // Renderer unlock

namespace BSTextureArray
{
    class StaticTexture : public NiRefObject
    {
    public:
        StaticTexture(unsigned int auiWidth, unsigned int auiHeight, bool abFlag) throw();
        static void* operator new(size_t aSize)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(aSize, 0, false);
        }
        static void operator delete(void*) throw();
        virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
        virtual void SetData(void* apData, unsigned int auiSize);
        BSFixedString Name;
        char pad18[0x48];
    };
}

namespace BSCombinedTriShapeUtil
{
    struct MaterialData
    {
        char pad00[0x40];
        unsigned int TextureIndex[5];
        char pad54[0x8];
    };
    struct CombineObjectsMaterialHandle
    {
        volatile long iRefCount;
        MaterialData* pData;
    };
}

class BSTriShape
{
public:
    virtual ~BSTriShape();
    char pad08[0x168];
};

class BSCombinedTriShape : public BSTriShape
{
public:
    struct TextureArrayInfo
    {
        unsigned int* pIndices;
        void* pad08;
        void* pData;
        unsigned int uiWidth;
        unsigned int uiHeight;
        bool bFlag;
    };

    void UpdateMaterialData(TextureArrayInfo& arInfos);

    void* pTextureFileNames[5];
    NiPointer<BSTextureArray::StaticTexture> pStaticTextures[5];
    char WorldDatas[0x18];
    void* pCombinedData;
    BSGraphics::StructuredBuffer* pDynamicData;
    BSGraphics::StructuredBuffer* pMaterialData;
    BSCombinedTriShapeUtil::CombineObjectsMaterialHandle* pLocalMaterialData;
    unsigned int uiNumObjects;
    unsigned int uiMaterialSize;
};

// src: PC_PDB_2019 0x141d00680
void BSCombinedTriShape::UpdateMaterialData(TextureArrayInfo& arInfos)
{
    for (unsigned int i = 0; i < 5; ++i) {
        TextureArrayInfo& info = (&arInfos)[i];
        if (info.uiWidth) {
            BSTextureArray::StaticTexture* pTexture = new BSTextureArray::StaticTexture(info.uiWidth, info.uiHeight, info.bFlag);
            pTexture->Name = BSFixedString("[BSCombinedTriShape]");
            if (info.pData && pTexture) {
                pTexture->SetData(info.pData, info.uiWidth);
                pStaticTextures[i] = pTexture;
            }
        }
        for (unsigned int j = 0; j < uiNumObjects; ++j)
            pLocalMaterialData->pData[j].TextureIndex[i] = info.pIndices[j];
    }
    FUN_141d0b390(&DAT_1461e0900);
    DAT_1461e0900.WriteToStructuredBuffer(pMaterialData, pLocalMaterialData->pData, uiMaterialSize, uiNumObjects);
    FUN_141d0b3b0(&DAT_1461e0900);
}
}   // namespace f4m_141d00680

// @f4 0x141d00810
namespace f4m_141d00810 {
// One row of the block: a 32-bit value and three floats.
struct FUN_141d00810_Row
{
    FUN_141d00810_Row& operator=(const FUN_141d00810_Row& o)
    {
        uint32_t v = o.value;
        float    c = o.z;
        float    b = o.y;
        float    a = o.x;
        value = v;
        x = a;
        y = b;
        z = c;
        return *this;
    }

    uint32_t value;
    float    x, y, z;
};

// Reasoned: a 64-byte block (three rows and four 32-bit values).
struct FUN_141d00810_Block
{
    FUN_141d00810_Row rows[3];
    uint32_t          extra[4];
};

// An entry of the owner's table (240 bytes, the block first).
struct FUN_141d00810_Entry
{
    FUN_141d00810_Block block;
    uint8_t             unk40[0xb0];
};

struct FUN_141d00810_Owner
{
    void FUN_141d00810(const FUN_141d00810_Block& block, uint32_t index);

    uint8_t              unk000[0x1c0];
    FUN_141d00810_Entry* entries; // 0x1c0
};

// Stores the block in the entry at the index.
void FUN_141d00810_Owner::FUN_141d00810(const FUN_141d00810_Block& block, uint32_t index)
{
    entries[index].block = block;
}
}   // namespace f4m_141d00810

// @f4 0x141d00cf0
namespace f4m_141d00cf0 {
extern "C" {
void FUN_141d008c0(void* self);
void FUN_141d0e5d0(void* a, void* b, void* c, int d, int e);
}

extern char DAT_1461e0900[];

struct Target {
    char pad0[0x1d8];
    void* field1;   // +0x1d8
    void* field2;   // +0x1e0
    char pad1[0x10];
    int field3;     // +0x1f8
};

// FUN_141d00cf0
void FUN_141d00cf0(Target* self) {
    FUN_141d008c0(self);
    FUN_141d0e5d0(DAT_1461e0900, self->field2, self->field1, 100, self->field3);
}
}   // namespace f4m_141d00cf0

// @f4 0x141d00d40
namespace f4m_141d00d40 {
struct NiTransform
{
    float rot[9];
    float translate[3];
    float scale;
    float pad;
};

struct NiBound
{
    uint32_t centerX;
    uint32_t centerY;
    uint32_t centerZ;
    float radius;

    NiBound& operator=(const NiBound& other)
    {
        uint32_t x = other.centerX;
        float r = other.radius;
        centerX = x;
        centerY = other.centerY;
        centerZ = other.centerZ;
        radius = r;
        return *this;
    }
};

extern "C" void FUN_141bb19a0(NiBound& self, const NiBound& local, const NiTransform& transform);
extern "C" void FUN_141bc67a0(NiBound& self, const NiBound* other);

struct NiAVObject
{
    uint8_t pad[0x70];
    NiTransform worldTransform;
};

struct WorldData
{
    uint8_t pad[0xc0];
    NiBound worldBound;
    NiBound localBound;
    NiAVObject* pObject;
    uint8_t pad2[0x8];
};

struct WorldDataArray
{
    WorldData* data;
    uint32_t size;
    uint32_t capacity;
    uint64_t stats;
};

struct BSCombinedTriShape
{
    uint8_t pad[0xb0];
    NiBound worldBound;
    uint8_t pad2[0x100];
    WorldDataArray worldDatas;
    uint8_t pad3[0x20];
    uint32_t uiNumObjects;

    void FUN_141d00d40();
};

void BSCombinedTriShape::FUN_141d00d40()
{
    for (uint32_t i = 0; i < uiNumObjects; i++)
    {
        NiBound& bound = worldDatas.data[i].worldBound;
        FUN_141bb19a0(bound, worldDatas.data[i].localBound, worldDatas.data[i].pObject->worldTransform);
        if (i == 0)
        {
            worldBound = bound;
        }
        else
        {
            FUN_141bc67a0(worldBound, &bound);
        }
    }
}
}   // namespace f4m_141d00d40

// @f4 0x141d00f60
namespace f4m_141d00f60 {
// FUN_141d00f60: allocates a 16-byte-aligned pool block for a_count 0x5c-byte records followed
// by a small trailer, initialises the trailer (count 1 and a pointer back to the block start)
// and returns the trailer.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void* FUN_141b0efd0(InstancePool* a_pool, uint64_t a_size, uint32_t a_alignment, bool a_aligned);

struct Record5C
{
    unsigned char pad00[0x5c];
};

struct BlockTrailer
{
    uint32_t count;
    uint32_t pad04;
    void* blockStart;
};

BlockTrailer* FUN_141d00f60(uint32_t a_count)
{
    if (DAT_1438cce00.state != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    uint64_t count = a_count;
    Record5C* records = static_cast<Record5C*>(
        FUN_141b0efd0(&DAT_1438cc980, count * sizeof(Record5C) + sizeof(BlockTrailer), 0x10, true));
    BlockTrailer* trailer = reinterpret_cast<BlockTrailer*>(&records[count]);
    trailer->count = 1;
    trailer->blockStart = records;
    return trailer;
}
}   // namespace f4m_141d00f60

// @f4 0x141d00fd0
namespace f4m_141d00fd0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);

struct Shared_141d00fd0
{
    volatile long refCount;
    uint32_t pad;
    void* data;
};

void FUN_141d00fd0(Shared_141d00fd0* self)
{
    if (_InterlockedDecrement(&self->refCount) == 0)
    {
        void* data = self->data;
        if (data)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, data, true);
        }
    }
}
}   // namespace f4m_141d00fd0
