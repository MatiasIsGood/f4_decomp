// src/f4staging/f4blk_1428e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>

// @f4 0x1428e1040
namespace f4m_1428e1040 {
class BSShaderResourceManager;

extern char DAT_1461e0900;  // the renderer the data is registered with

// src: reasoned layout from this function: a BSGeometry (its flags at +0x18, renderer data at +0x38, the bytes at +0x40/+0x42)
struct ShaderResourceCreateGeometry {
    uint8_t unk00[0x18];
    uint32_t flags;          // 18
    uint8_t unk1C[0x38 - 0x1c];
    void* rendererData;      // 38
    uint8_t unk40;           // 40
    uint8_t unk41;
    uint8_t option0 : 1;     // 42 bit 0
    uint8_t option1 : 1;     // 42 bit 1
    uint8_t unk42 : 6;

    bool HasFlag40() const
    {
        return ((flags >> 6) & 1) != 0;
    }
};

void FUN_141d35ac0(void* renderer, uint8_t state);  // switches the renderer's resource state
void* FUN_141d0ec90(void* renderer, void* vertices, bool option0, bool option1, void* indices, bool flag40);  // creates the renderer data

// src: RTTI (slot 27 of BSShaderResourceManager's vtable); the function's name is not known. Creates the geometry's
// renderer data from the two buffers it is given, under the geometry's resource state.
void FUN_1428e1040(BSShaderResourceManager* manager, ShaderResourceCreateGeometry* geometry, void* vertices, void* indices)
{
    FUN_141d35ac0(&DAT_1461e0900, geometry->unk40);
    geometry->rendererData = FUN_141d0ec90(&DAT_1461e0900, vertices, geometry->option0, geometry->option1, indices, geometry->HasFlag40());
    FUN_141d35ac0(&DAT_1461e0900, 0);
}
}   // namespace f4m_1428e1040

// @f4 0x1428e10d0
namespace f4m_1428e10d0 {
struct Object
{
    uint8_t unknown000[0x38];
    void* item;
};

extern unsigned char DAT_1461e0900[];

extern "C" bool FUN_141d35af0(void* data, void* item);

bool FUN_1428e10d0(void* context, Object* object)
{
    void* item = object->item;
    if (item != nullptr)
        return FUN_141d35af0(DAT_1461e0900, item);
    return false;
}
}   // namespace f4m_1428e10d0

// @f4 0x1428e10f0
namespace f4m_1428e10f0 {
class BSShaderResourceManager;
class BSRenderState;

// src: reasoned layout from this function: the geometry (its render data at +0x38, a mode byte at +0x40)
struct ShaderResourceGeometryView {
    uint8_t unk00[0x38];
    void* renderData;   // 38
    uint8_t mode;       // 40
};

extern BSRenderState DAT_1461e0900;   // the shared render state
void FUN_141d35ac0(BSRenderState* state, uint8_t mode);                                                   // sets the state's mode
bool FUN_141d0fef0(BSRenderState* state, void* renderData, void* a, void* b, uint32_t c);              // the work under that mode

// src: RTTI (slot 29 of BSShaderResourceManager's vtable); the function's name is not known. With render data, runs
// the work under the geometry's mode on the shared render state, then resets the mode; false without render data.
bool FUN_1428e10f0(BSShaderResourceManager* manager, ShaderResourceGeometryView* geometry, void* a, void* b, uint32_t c)
{
    void* renderData = geometry->renderData;
    if (renderData) {
        FUN_141d35ac0(&DAT_1461e0900, geometry->mode);
        bool result = FUN_141d0fef0(&DAT_1461e0900, renderData, a, b, c);
        FUN_141d35ac0(&DAT_1461e0900, 0);
        return result;
    }
    return false;
}
}   // namespace f4m_1428e10f0

// @f4 0x1428e1180
namespace f4m_1428e1180 {
extern uint8_t DAT_1461e0900[]; // the shared registry

bool FUN_141d36060(void* registry, void* key);

struct FUN_1428e1180_Item
{
    uint8_t unk00[0x38];
    void*   key; // 0x38
};

// Reasoned: looks the item's key up in the shared registry (the owner is not used).
struct FUN_1428e1180_Owner
{
    bool FUN_1428e1180(const FUN_1428e1180_Item* item) const;
};

bool FUN_1428e1180_Owner::FUN_1428e1180(const FUN_1428e1180_Item* item) const
{
    void* key = item->key;
    if (key)
        return FUN_141d36060(DAT_1461e0900, key);
    return false;
}
}   // namespace f4m_1428e1180

// @f4 0x1428e11a0
namespace f4m_1428e11a0 {
class BSShaderResourceManager;

// src: reasoned layout from this function: the geometry's renderer data (a byte at +0x3D)
struct ShaderResourceRendererData {
    uint8_t unk00[0x3d];
    uint8_t unk3D;  // 3D
};

extern char DAT_1461e0900;  // the renderer the data is registered with

void FUN_141d0ed50(void* renderer, ShaderResourceRendererData* data);  // refreshes the renderer data
bool FUN_141d363a0(void* renderer, ShaderResourceRendererData* data);  // whether the data keeps the bit-6 state

// src: reasoned layout from this function: a BSGeometry (its flags at +0x18, renderer data at +0x38)
struct ShaderResourceGeometry {
    uint8_t unk00[0x18];
    uint32_t flags;                     // 18
    uint8_t unk1C[0x38 - 0x1c];
    ShaderResourceRendererData* data;   // 38
    uint8_t unk40;                      // 40

    bool HasFlag40() const
    {
        return ((flags >> 6) & 1) != 0;
    }
};

// src: RTTI (slot 31 of BSShaderResourceManager's vtable); the function's name is not known. Refreshes the geometry's
// renderer data and recomputes the geometry flags that follow from it.
void FUN_1428e11a0(BSShaderResourceManager* manager, ShaderResourceGeometry* geometry)
{
    ShaderResourceRendererData* data = geometry->data;
    if (data) {
        FUN_141d0ed50(&DAT_1461e0900, data);
        if (geometry->HasFlag40() && FUN_141d363a0(&DAT_1461e0900, data)) {
            geometry->flags |= 0x40;
        } else {
            geometry->flags &= ~0x40u;
        }
        uint8_t value = data->unk3D;
        geometry->flags &= ~0x400u;
        geometry->unk40 = value;
    }
}
}   // namespace f4m_1428e11a0

// @f4 0x1428e1210
namespace f4m_1428e1210 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0f4a0(void*);

void* FUN_1428e1210(void) {
    return FUN_141d0f4a0(&DAT_1461e0900);
}
}   // namespace f4m_1428e1210

// @f4 0x1428e1230
namespace f4m_1428e1230 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0f4b0(void*);

void* FUN_1428e1230(void) {
    return FUN_141d0f4b0(&DAT_1461e0900);
}
}   // namespace f4m_1428e1230

// @f4 0x1428e1250
namespace f4m_1428e1250 {
// name: vtable BSShaderResourceManager slot 34

extern char DAT_1461e0900;

void FUN_141d0f4d0(void* target, void* source);

// src: reasoned name (resolves a form from a reference; clears two out-params when the reference is null)
void BSShaderResourceManager_ForwardRendererData_1428e1250(void* unused, void* ref, uint32_t* outA, uint32_t* outB)
{
    void* form = *(void**)((char*)ref + 0x38);
    if (form) {
        FUN_141d0f4d0(&DAT_1461e0900, form);
        return;
    }
    *outA = 0;
    *outB = 0;
}
}   // namespace f4m_1428e1250

// @f4 0x1428e1280
namespace f4m_1428e1280 {
extern uint8_t DAT_1461e0900[]; // the shared registry

uint32_t FUN_141d0f620(void* registry, void* key);

struct FUN_1428e1280_Item
{
    uint8_t unk00[0x38];
    void*   key; // 0x38
};

// Reasoned: looks the item's key up in the shared registry (the owner is not used).
struct FUN_1428e1280_Owner
{
    uint32_t FUN_1428e1280(const FUN_1428e1280_Item* item) const;
};

uint32_t FUN_1428e1280_Owner::FUN_1428e1280(const FUN_1428e1280_Item* item) const
{
    void* key = item->key;
    if (key)
        return FUN_141d0f620(DAT_1461e0900, key);
    return 0;
}
}   // namespace f4m_1428e1280

// @f4 0x1428e12a0
namespace f4m_1428e12a0 {
// src: reasoned name; a virtual method of BSShaderResourceManager (RTTI). Its own name is not known yet.
struct BSShaderResourceManager;

// Holder object referenced by a resource entry. Only the level byte is named; the other fields are unnamed
// scalars that keep the members in place.
struct ShaderResourceHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t level;
};

// Resource entry passed by the caller. Its flags word carries a one-shot marker that is consumed here.
struct ShaderResourceEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t flags;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ShaderResourceHolder* holder;
    uint8_t requestedLevel;
};

// Global spin lock that guards the holder switch.
extern BSSpinLock DAT_1461e0900;

// Placeholder callees (names not known yet); their parameter types are inferred from the uses below.
bool FUN_141d363f0(BSSpinLock* lock, ShaderResourceHolder* holder, uint32_t wanted, bool keep,
                   ShaderResourceHolder** replacement);
void FUN_141d0f4b0(BSSpinLock* lock, ShaderResourceHolder* holder);
ShaderResourceHolder* FUN_141d36590(BSSpinLock* lock, ShaderResourceHolder* holder, uint32_t wanted, bool keep);

bool FUN_1428e12a0(BSShaderResourceManager* self, ShaderResourceEntry* entry, uint32_t* outLevel) {
    uint32_t* out = outLevel;
    ShaderResourceHolder* holder = entry->holder;
    uint8_t wanted = entry->requestedLevel;
    uint32_t level = holder->level;
    bool result;
    if (level > wanted) {
        ShaderResourceHolder* replacement = nullptr;
        result = FUN_141d363f0(&DAT_1461e0900, holder, wanted, (entry->flags >> 7) & 1, &replacement);
        entry->flags &= ~0x80u;
        if (replacement != holder) {
            entry->holder = replacement;
            FUN_141d0f4b0(&DAT_1461e0900, holder);
        }
        if (!result) {
            entry->flags &= ~0x10u;
        }
    } else if (level < wanted) {
        ShaderResourceHolder* replacement = FUN_141d36590(&DAT_1461e0900, holder, wanted, false);
        if (replacement != holder) {
            entry->holder = replacement;
            FUN_141d0f4b0(&DAT_1461e0900, holder);
        }
        entry->flags &= ~0x10u;
        result = true;
    } else {
        result = false;
    }
    *out = level;
    return result;
}
}   // namespace f4m_1428e12a0

// @f4 0x1428e13a0
namespace f4m_1428e13a0 {
struct ResourceStream;
struct ShaderRegistry;
struct ShaderEntry;

struct StreamRef
{
    ResourceStream* stream;
};

struct ShaderResource
{
    std::aligned_storage<0x18, 8>::type header;
    uint32_t flags;
    std::aligned_storage<0x14, 4>::type resourceSettings;
    StreamRef backingStream;
    ShaderEntry* registryEntry;
};

struct ResourceBinaryStream
{
    std::aligned_storage<0x30, 8>::type streamState;
};

extern ShaderRegistry DAT_1461e0900;

void FUN_141b93840(ResourceBinaryStream* stream, const StreamRef& source, bool read, bool buffered);
void FUN_141d35f40(ShaderRegistry* registry, ShaderEntry* entry, ResourceBinaryStream* stream);
void FUN_141b93a00(ResourceBinaryStream* stream);

struct ShaderResourceManager;

void FUN_1428e13a0(ShaderResourceManager*, ShaderResource* resource)
{
    const StreamRef& source = resource->backingStream;
    if (source.stream)
    {
        ResourceBinaryStream stream;
        FUN_141b93840(&stream, source, true, false);
        FUN_141d35f40(&DAT_1461e0900, resource->registryEntry, &stream);
        FUN_141b93a00(&stream);
    }
    resource->flags &= ~0x10u;
}
}   // namespace f4m_1428e13a0

// @f4 0x1428e1400
namespace f4m_1428e1400 {
class NiObject : public NiRefObject {};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { T* pPtr; };
namespace BSResource { class Stream; }

namespace BSTextureStreamer {
    struct ChunkDesc;
    struct ChunkReadDesc;
}

namespace BSGraphics {
    class Texture {
    public:
        unsigned __int64 uiUnknown00;  // meaning unknown
        unsigned __int64 uiUnknown08;  // meaning unknown
        unsigned __int64 uiUnknown10;  // meaning unknown
        unsigned __int64 uiUnknown18;  // meaning unknown
        unsigned __int64 uiUnknown20;  // meaning unknown
        unsigned __int64 uiUnknown28;  // meaning unknown
        unsigned __int64 uiUnknown30;  // meaning unknown
        unsigned int uiUnknown38;      // meaning unknown
        unsigned char ucUnknown3C;     // meaning unknown
        unsigned char ucDegradeLevel;  // guess: current mip degrade level
    };

    class Renderer {
    public:
        bool StreamingTextureUpgrade(Texture* apTexture, unsigned int auiLevel, bool abSRGB,  // guess: parameter names
            Texture*& arpNewTexture, BSTextureStreamer::ChunkDesc* apChunkDesc,
            BSTextureStreamer::ChunkReadDesc& arChunkReadDesc);
        Texture* TextureDegrade(Texture* apTexture, unsigned int auiLevel, bool abFlag);  // meaning unknown
        void DecRef(Texture* apTexture);
    };
}

// The renderer singleton (not bound in the symbol map).
extern BSGraphics::Renderer DAT_1461e0900;

class NiTexture : public NiObject {
public:
    enum {
        STREAMING_PENDING = 0x10   // guess: texture still needs a level change
    };

    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    BSTSmartPointer<BSResource::Stream> spStream;
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
};

class IRendererResourceManager {
public:
    virtual ~IRendererResourceManager();
};

class BSShaderResourceManager : public IRendererResourceManager {
    virtual bool UpdateStreamingTextureToDesiredMipLevel(NiTexture* apTexture,
        unsigned int& aruiOldLevel, void* apUserData0, void* apUserData1);
};

// src: PC_PDB_2019 0x1428e1400
bool BSShaderResourceManager::UpdateStreamingTextureToDesiredMipLevel(NiTexture* apTexture,
    unsigned int& aruiOldLevel, void* apUserData0, void* apUserData1)
{
    BSGraphics::Texture* pOldTexture = apTexture->pRendererTexture;
    unsigned int uiDesiredLevel = apTexture->DesiredDegradeLevel;
    unsigned int uiOldLevel = pOldTexture->ucDegradeLevel;
    bool bDone = false;

    if (uiOldLevel > uiDesiredLevel) {
        BSGraphics::Texture* pnewbsgtex = NULL;
        bDone = DAT_1461e0900.StreamingTextureUpgrade(pOldTexture, uiDesiredLevel,
            ((apTexture->uiFlags >> 7) & 1) != 0, pnewbsgtex,
            (BSTextureStreamer::ChunkDesc*)apUserData0,
            *(BSTextureStreamer::ChunkReadDesc*)apUserData1);
        apTexture->uiFlags &= ~0x80;  // meaning unknown
        if (pnewbsgtex != pOldTexture) {
            apTexture->pRendererTexture = pnewbsgtex;
            DAT_1461e0900.DecRef(pOldTexture);
        }
        if (!bDone)
            apTexture->uiFlags &= ~NiTexture::STREAMING_PENDING;
    } else if (uiOldLevel < uiDesiredLevel) {
        BSGraphics::Texture* pnewbsgtex = DAT_1461e0900.TextureDegrade(pOldTexture, uiDesiredLevel, false);
        if (pnewbsgtex != pOldTexture) {
            apTexture->pRendererTexture = pnewbsgtex;
            DAT_1461e0900.DecRef(pOldTexture);
        }
        bDone = pOldTexture->ucDegradeLevel == uiDesiredLevel;
        if (!bDone)
            apTexture->uiFlags |= NiTexture::STREAMING_PENDING;
        else
            apTexture->uiFlags &= ~NiTexture::STREAMING_PENDING;
    }

    aruiOldLevel = uiOldLevel;
    return bDone;
}
}   // namespace f4m_1428e1400

// @f4 0x1428e1510
namespace f4m_1428e1510 {
uint64_t FUN_141d36580(uint64_t, uint64_t);

extern unsigned char DAT_1461e0900[];

void FUN_1428e1510(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    if (value1 == 0) {
        *reinterpret_cast<uint32_t*>(arg2 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x18) & 0xffffffefu);
        return;
    }
    FUN_141d36580(reinterpret_cast<uintptr_t>(DAT_1461e0900), value1);
    *reinterpret_cast<uint32_t*>(arg2 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x18) & 0xffffffefu);
    return;
}
}   // namespace f4m_1428e1510

// @f4 0x1428e1540
namespace f4m_1428e1540 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0d530(void*);

void* FUN_1428e1540(void) {
    return FUN_141d0d530(&DAT_1461e0900);
}
}   // namespace f4m_1428e1540

// @f4 0x1428e1560
namespace f4m_1428e1560 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0d8a0(void*);

void* FUN_1428e1560(void) {
    return FUN_141d0d8a0(&DAT_1461e0900);
}
}   // namespace f4m_1428e1560

// @f4 0x1428e1580
namespace f4m_1428e1580 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, bool a, bool b);
extern "C" void* FUN_1427caac0(void* self);
extern "C" void FUN_1427bc3e0(void* self, uint32_t flag, uint8_t value);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* FUN_1428e1580(void* self, uint8_t a, uint8_t b)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x88, false, false);
    void* obj;
    if (mem != nullptr) {
        obj = FUN_1427caac0(mem);
    } else {
        obj = nullptr;
    }
    FUN_1427bc3e0(obj, 0x1f, 1);
    FUN_1427bc3e0(obj, 0x20, 1);
    FUN_1427bc3e0(obj, 0x25, a);
    FUN_1427bc3e0(obj, 1, b);
    return obj;
}
}   // namespace f4m_1428e1580

// @f4 0x1428e1640
namespace f4m_1428e1640 {
namespace BSGraphics
{
class TriShape;

class Renderer
{
public:
    void IncRef(TriShape* shape); // src: PC_PDB_2019 0x141d0c5c0
};
}

class NiTimeController;
class NiExtraData;
class NiNode;
class NiCollisionObject;
class NiShadeProperty;
class BSShaderProperty;
class NiSkinInstance;

struct NiBound
{
    NiPoint3 center;
    float radius;
};

struct NiTransform
{
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
private:
    const char* name;
    NiTimeController* controller;
    NiExtraData** extraData;
    unsigned short extraDataSize;
    unsigned short extraDataCapacity;
};

class __declspec(align(16)) NiAVObject : public NiObjectNET
{
private:
    NiTransform localTransform;
    NiTransform worldTransform;
    NiTransform previousWorldTransform;
    NiBound worldBound;
    NiNode* parent;
    NiCollisionObject* collisionObject;
    unsigned int flags;
    void* userData;
};

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiShadeProperty* alphaProperty;
    BSShaderProperty* shaderProperty;
    NiSkinInstance* skinInstance;
    BSGraphics::TriShape* rendererData;
    uint64_t vertexDesc;
    unsigned char geometryType;
};

// src: PC_PDB_2019 0x1428e1640
class BSTriShape : public BSGeometry
{
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
};

class BSMeshLODTriShape : public BSTriShape
{
public:
    explicit BSMeshLODTriShape(BSTriShape* shape) throw(); // src: PC_PDB_2019 0x1428e1b40

    unsigned int uiNumPrimitivesA[3];
};

extern BSGraphics::Renderer DAT_1461e0900;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned); // src: PC_PDB_2019 0x141b0efd0

    static MemoryManager* GetSingleton() // src: reasoned from the initialization fence
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence); // src: PC_PDB_2019 0x141b0f450
};

// src: PC_PDB_2019 0x1428e1640
class __declspec(novtable) IRendererResourceManager
{
};

class __declspec(novtable) BSShaderResourceManager : public IRendererResourceManager
{
private:
    virtual BSMeshLODTriShape* CreateMeshLODTriShape(
        BSTriShape* apTriShape, unsigned int* apLevels, unsigned int auiNumLevels);
};

// src: PC_PDB_2019 0x1428e1640
BSMeshLODTriShape* BSShaderResourceManager::CreateMeshLODTriShape(
    BSTriShape* apTriShape, unsigned int* apLevels, unsigned int auiNumLevels)
{
    DAT_1461e0900.IncRef(apTriShape->rendererData);

    MemoryManager* memoryManager = MemoryManager::GetSingleton();
    void* storage = memoryManager->Allocate(sizeof(BSMeshLODTriShape), 16, true);
    BSMeshLODTriShape* mesh = storage ? new (storage) BSMeshLODTriShape(apTriShape) : nullptr;

    for (unsigned int level = 0; level < auiNumLevels; ++level)
        mesh->uiNumPrimitivesA[level] = apLevels[level];

    float radius = apTriShape->modelBound.radius;
    mesh->modelBound.center = apTriShape->modelBound.center;
    mesh->modelBound.radius = radius;
    return mesh;
}
}   // namespace f4m_1428e1640

// @f4 0x1428e1740
namespace f4m_1428e1740 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager& GetSingleton() // src: reasoned name for the shared allocator
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence); // src: PC_PDB_2019 0x141b0f450
};

class NiObject;
class NiCloningProcess;

// src: RTTI
class NiAVObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& cloning);

protected:
    // src: reasoned names for the scene object state and flags
    std::aligned_storage<0x100, 8>::type sceneObjectState;
    unsigned __int64 flags;
    std::aligned_storage<0x10, 8>::type updateState;
};

// src: RTTI
class BSGeometry : public NiAVObject
{
protected:
    enum GeometryType : unsigned char // src: reasoned name for the geometry discriminator
    {
        kMeshLOD = 5
    };

    std::aligned_storage<0x38, 8>::type geometryState; // src: reasoned name for the geometry data
    GeometryType geometryType;
};

// src: PC_PDB_2019 0x141bb65f0
class BSTriShape : public BSGeometry
{
public:
    BSTriShape(void* rendererData, unsigned __int64 vertexDesc, unsigned int vertexCount, unsigned int triangleCount)
        throw();
    NiObject* CreateClone(NiCloningProcess& cloning); // src: PC_PDB_2019 0x141bb5fa0

protected:
    std::aligned_storage<0x10, 8>::type triangleState; // src: reasoned name for the triangle data
};

// src: PC_PDB_2019 0x1428e1bd0
class BSMeshLODTriShape : public BSTriShape
{
public:
    BSMeshLODTriShape(void* rendererData, unsigned __int64 vertexDesc, unsigned int vertexCount,
                      unsigned int triangleCount) throw()
        : BSTriShape(rendererData, vertexDesc, vertexCount, triangleCount)
    {
        geometryType = kMeshLOD;
    }

    void InitializeLOD() // src: reasoned name for the LOD count initialization
    {
        flags |= kHasLOD;
        memset(uiNumPrimitivesA, 0, sizeof(uiNumPrimitivesA));
    }

    NiObject* CreateClone(NiCloningProcess& cloning); // src: PC_PDB_2019 0x1428bcdf0

    unsigned int uiNumPrimitivesA[3]; // src: PC_PDB_2019 0x1428e1740

private:
    enum // src: reasoned names for the mesh LOD type and flag
    {
        kHasLOD = 0x1000
    };
};

static_assert(sizeof(BSMeshLODTriShape) == 0x180, "BSMeshLODTriShape size");

// src: PC_PDB_2019 0x1428e1740
class BSShaderResourceManager
{
    virtual BSMeshLODTriShape* CreateMeshLODTriShape(unsigned int* apLevels, unsigned int auiNumLevels,
                                                   unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
                                                   unsigned int auiTriangleCount, void* apRendererData);
};

// src: PC_PDB_2019 0x1428e1740
BSMeshLODTriShape* BSShaderResourceManager::CreateMeshLODTriShape(
    unsigned int* apLevels, unsigned int auiNumLevels, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
    unsigned int auiTriangleCount, void* apRendererData)
{
    void* storage = MemoryManager::GetSingleton().Allocate(sizeof(BSMeshLODTriShape), 16, true);
    BSMeshLODTriShape* shape;
    if (storage)
    {
        shape = new (storage) BSMeshLODTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount);
        shape->InitializeLOD();
    }
    else
    {
        shape = nullptr;
    }
    for (unsigned int level = 0; level < auiNumLevels;)
    {
        unsigned int primitiveCount = apLevels[level];
        shape->uiNumPrimitivesA[level++] = primitiveCount;
    }
    return shape;
}
}   // namespace f4m_1428e1740

// @f4 0x1428e1830
namespace f4m_1428e1830 {
// BSShaderResourceManager virtual function slot 47: forwards to the renderer's implementation FUN_141d287c0.
// src: RTTI (owner class)

void* FUN_141d287c0(uint32_t a_first, void* a_second, uint32_t a_third, void* a_fourth, void* a_fifth, void* a_sixth,
                    void* a_seventh, void* a_eighth);

class BSShaderResourceManager  // src: RTTI
{
public:
	void* FUN_1428e1830(uint32_t a_first, void* a_second, uint32_t a_third, void* a_fourth, void* a_fifth,
	                    void* a_sixth, void* a_seventh, void* a_eighth);
};

void* BSShaderResourceManager::FUN_1428e1830(uint32_t a_first, void* a_second, uint32_t a_third, void* a_fourth,
                                             void* a_fifth, void* a_sixth, void* a_seventh, void* a_eighth)
{
	return FUN_141d287c0(a_first, a_second, a_third, a_fourth, a_fifth, a_sixth, a_seventh, a_eighth);
}
}   // namespace f4m_1428e1830

// @f4 0x1428e1890
namespace f4m_1428e1890 {
extern uint8_t DAT_1461e0900;
void* FUN_141d0e000(void*);

void* FUN_1428e1890(void) {
    return FUN_141d0e000(&DAT_1461e0900);
}
}   // namespace f4m_1428e1890

// @f4 0x1428e18b0
namespace f4m_1428e18b0 {
void* FUN_141d28ca0(void* a, void* b, void* c, void* d);

// Calls FUN_141d28ca0 with the arguments rotated (the first one dropped).
void* FUN_1428e18b0(void* unused, void* a, void* b, void* c, void* d)
{
    return FUN_141d28ca0(a, b, c, d);
}
}   // namespace f4m_1428e18b0

// @f4 0x1428e18d0
namespace f4m_1428e18d0 {
extern float DAT_146721ba8;

float FUN_1428e18d0()
{
    return DAT_146721ba8;
}
}   // namespace f4m_1428e18d0

// @f4 0x1428e18e0
namespace f4m_1428e18e0 {
extern float DAT_146721b9c;

float FUN_1428e18e0()
{
    return DAT_146721b9c;
}
}   // namespace f4m_1428e18e0

// @f4 0x1428e18f0
namespace f4m_1428e18f0 {
extern char DAT_1438c4e18;   // the start of the first block handed out
extern char DAT_146721948;
extern char DAT_146721978;
extern float DAT_1438c4e48;
extern float DAT_1438c4e4c;
extern float DAT_1438c4e50;
extern float DAT_1438c4e54;
extern float DAT_1438c4e58;
extern float DAT_1438c4e5c;
extern float DAT_1438c4e60;
extern float DAT_1438c4e64;
extern float DAT_1438c4e68;
extern float DAT_146721a04;
extern uint32_t DAT_1438c4e6c;
extern bool DAT_1438c4e44;
extern bool DAT_1438c4e45;

// src: reasoned layout. The settings record the renderer asks the shader resource manager for.
struct ShaderManagerSettings {
    void* block0;        // 00
    void* block1;        // 08
    void* block2;        // 10
    float value18;      // 18
    float value1c;      // 1C
    float value20;      // 20
    float value24;      // 24
    float value28;      // 28
    float value2c;      // 2C
    float value30;      // 30
    float value34;      // 34
    float value38;      // 38
    float value3c;      // 3C
    uint32_t value40;    // 40
    uint32_t flag44;     // 44
    uint32_t flag48;     // 48
};

class BSShaderResourceManager;

// src: RTTI (slot 50 of BSShaderResourceManager's vtable) and a reasoned name. Copies the current renderer settings,
// three of the manager's tables and its global parameters, into settings.
void GetSettings(BSShaderResourceManager* manager, ShaderManagerSettings* settings)
{
    settings->block0 = &DAT_1438c4e18;
    settings->block1 = &DAT_146721948;
    settings->block2 = &DAT_146721978;
    settings->value18 = DAT_1438c4e64;
    settings->value1c = DAT_1438c4e60;
    settings->value20 = DAT_1438c4e58;
    settings->value24 = DAT_1438c4e54;
    settings->value28 = DAT_1438c4e50;
    settings->value2c = DAT_1438c4e68;
    settings->value30 = DAT_146721a04;
    settings->value34 = DAT_1438c4e48;
    settings->value38 = DAT_1438c4e4c;
    settings->value3c = DAT_1438c4e5c;
    settings->value40 = DAT_1438c4e6c;
    settings->flag44 = DAT_1438c4e44;
    settings->flag48 = DAT_1438c4e45;
}
}   // namespace f4m_1428e18f0

// @f4 0x1428e19c0
namespace f4m_1428e19c0 {
// src: modding community (NiPoint3)
struct NiPoint3 {
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

// src: reasoned layout. Part of the renderer's shared state: three direction vectors, 16 bytes apart.
struct ShaderRendererState {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
    float unk6C;
    float vector70[4];  // 70
    float vector80[4];  // 80
    float vector90[4];  // 90
};

extern ShaderRendererState* DAT_146721fc8;  // the renderer state

class BSShaderResourceManager;

// src: RTTI (slot 51 of BSShaderResourceManager's vtable) and a reasoned name. Copies three of the renderer's vectors
// out to the caller.
void GetRendererVectors(BSShaderResourceManager* manager, NiPoint3& first, NiPoint3& second, NiPoint3& third)
{
    first = NiPoint3(DAT_146721fc8->vector80[0], DAT_146721fc8->vector80[1], DAT_146721fc8->vector80[2]);
    second = NiPoint3(DAT_146721fc8->vector90[0], DAT_146721fc8->vector90[1], DAT_146721fc8->vector90[2]);
    third = NiPoint3(DAT_146721fc8->vector70[0], DAT_146721fc8->vector70[1], DAT_146721fc8->vector70[2]);
}
}   // namespace f4m_1428e19c0

// @f4 0x1428e1a50
namespace f4m_1428e1a50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1428e1a50(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428e1a50

// @f4 0x1428e1a60
namespace f4m_1428e1a60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1428e1a60(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1428e1a60

// @f4 0x1428e1af0
namespace f4m_1428e1af0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428e1af0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428e1af0

// @f4 0x1428e1b10
namespace f4m_1428e1b10 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428e1b10(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428e1b10

// @f4 0x1428e1b40
namespace f4m_1428e1b40 {
// src: RTTI (vftable ??_7BSMeshLODTriShape@@6B@) plus the executable's symbol map:
// the copy constructor of BSMeshLODTriShape, built on the engine's base copy helper.
class BSMeshLODTriShape;

// The base copy constructor and the mesh-lookup helper, bound by address.
extern "C" void* FUN_141bb1620(const void* obj);
extern "C" void* FUN_141bb65f0(void* self, void* mesh, void* meshData, uint32_t state, uint32_t count);

// Inline base initializer: copies the geometry fields through the engine's
// BSTriShape copy constructor and installs the derived render state.
struct CopyHelper {
    CopyHelper(BSMeshLODTriShape* self, void* helper, void* mesh, uint32_t aux, uint32_t count);
};

// src: RTTI plus the class layout shared with BSTriShape/BSGeometry.
// The eight leading bytes hold the vftable pointer, so declared offsets are
// eight less than their positions in the complete object.
class BSMeshLODTriShape : public CopyHelper {
public:
    BSMeshLODTriShape(const BSMeshLODTriShape& other);
    virtual void Unk00();

    char pad0[0x100];
    volatile uint64_t flags;          // 0x108
    char pad1[0x140 - 0x108];
    void* mesh;              // 0x148
    void* meshData;          // 0x150
    uint8_t renderState;     // 0x158
    char pad3[0x158 - 0x151];
    uint32_t count;          // 0x160
    uint16_t aux;            // 0x164
    char pad4[0x168 - 0x15e];
    volatile uint64_t field170;       // 0x170
    volatile uint32_t field178;       // 0x178
};

inline CopyHelper::CopyHelper(BSMeshLODTriShape* self, void* helper, void* mesh, uint32_t aux, uint32_t count)
{
    FUN_141bb65f0(self, mesh, helper, aux, count);
}

BSMeshLODTriShape::BSMeshLODTriShape(const BSMeshLODTriShape& other)
    : CopyHelper(this, FUN_141bb1620(&other), other.mesh, other.aux, other.count)
{
    renderState = 5;
    flags |= 0x1000;
    field170 = 0;
    field178 = 0;
}
}   // namespace f4m_1428e1b40

// @f4 0x1428e1bd0
namespace f4m_1428e1bd0 {
template <class T, class C>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    T m_uFlags;
};

class NiAVObject;

class BSTriShape
{
public:
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);
    virtual ~BSTriShape();

    char pad008[0x108 - 8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 0x108
    char pad110[0x158 - 0x110];
    unsigned char ucType;                             // 0x158
    char pad159[0x170 - 0x159];
};

// src: RTTI (class name)
class BSMeshLODTriShape : public BSTriShape
{
public:
    BSMeshLODTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);
    virtual ~BSMeshLODTriShape();

    unsigned int uiNumPrimitivesA[3];  // 0x170
};

// src: PC_PDB_2019 0x1428e1bd0
BSMeshLODTriShape::BSMeshLODTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount)
    : BSTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount)
{
    ucType = 5;
    m_uFlags.SetBit(true, 0x1000);
    memset(uiNumPrimitivesA, 0, sizeof(uiNumPrimitivesA));
}
}   // namespace f4m_1428e1bd0

// @f4 0x1428e1c50
namespace f4m_1428e1c50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141ba0750(void*, int);

void* FUN_1428e1c50(void* apArg1, int apArg2)
{
    FUN_141ba0750(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1428e1c50

// @f4 0x1428e1da0
namespace f4m_1428e1da0 {
struct RankTable {
    const unsigned* counts;
    unsigned layout;
};
extern int FUN_1428e32d0(const RankTable& table, int index);

struct TreePoint {
    float coord[3];
};

struct NodeBounds {
    TreePoint lower;
    int node;
    TreePoint upper;
    unsigned char depth, axis, faceMask, flags;
};
struct TraversalEntry {
    NodeBounds bounds;
    int branch;
    unsigned char payload;
};
struct TreeTraversal {
    unsigned rankLayout;
    const unsigned* nodes;
    const unsigned* counts;
    const void* treeData;
    unsigned splitOffset, splitStride;
    int splitCount, nodeCount;
    int top;
    TraversalEntry stack[40];

    unsigned word(int index) const {
        return nodes[static_cast<__int64>(index * 2) >> 5];
    }
    unsigned char axis(int index) const {
        return static_cast<unsigned char>((word(index) >> ((index & 15) * 2)) & 3);
    }
};

static int leafCount(unsigned pairs) {
    // Leaves have both bits set. Count one low bit for each such pair.
    pairs &= (pairs >> 1) & 0x55555555;
    pairs = (pairs & 0x33333333) + ((pairs >> 2) & 0x33333333);
    pairs = (pairs + (pairs >> 4)) & 0x0f0f0f0f;
    pairs += pairs >> 8;
    return (pairs + (pairs >> 16)) & 255;
}

void FUN_1428e1da0(TreeTraversal& tree, int branches, float split,
                   unsigned char reverse, unsigned char, unsigned char) {
    const int both = branches == 3;
    if (both)
        memcpy(&tree.stack[tree.top + 1].bounds, &tree.stack[tree.top].bounds, 
               sizeof(NodeBounds));
    const int order = both & (reverse != 0);
    RankTable ranks = {tree.counts, tree.rankLayout};
    const NodeBounds& current = tree.stack[tree.top].bounds;
    int index = current.node + 1;
    int within = index & 15;
    unsigned pairs = tree.word(index) & ((1u << (within * 2)) - 1);
    int child = 2 * (FUN_1428e32d0(ranks, index) + (within - leafCount(pairs)));
    const int axis = current.axis;

    if (branches & 2) {
        TraversalEntry& entry = tree.stack[tree.top + (both & (order ^ 1))];
        entry.bounds.node = child;
        entry.bounds.axis = tree.axis(child);
        entry.branch = 2;
        entry.bounds.lower.coord[axis] = split;
        ++entry.bounds.depth;
        entry.bounds.faceMask &= ~(1 << (axis * 2));
    }
    if (branches & 1) {
        TraversalEntry& entry = tree.stack[tree.top + order];
        entry.bounds.node = child - 1;
        entry.bounds.axis = tree.axis(child - 1);
        entry.branch = 1;
        entry.bounds.upper.coord[axis] = split;
        ++entry.bounds.depth;
        entry.bounds.faceMask &= ~(2 << (axis * 2));
    }
    tree.top += both;
}
}   // namespace f4m_1428e1da0
