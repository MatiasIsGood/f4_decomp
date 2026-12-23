// src/f4staging/f4blk_141cf0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x141cfff30
namespace f4m_141cfff30 {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    static void GlobalDeallocate(void* apMemory, bool abAligned);
};

// The engine heap and its initialization state.
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* MemoryManager::GlobalAllocate(size_t auiSize, uint32_t auiAlignment, bool abAligned)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(auiSize, auiAlignment, abAligned);
}

inline void MemoryManager::GlobalDeallocate(void* apMemory, bool abAligned)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(apMemory, abAligned);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141cfff30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The BSTArrayHeapAllocator and BSTArrayBase constructors and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown141cfff30Functor& functor, uint32_t count, uint32_t itemSize);

namespace BSGraphics {
class StructuredBuffer;
class Texture;

// The renderer.  src: f4decomp_symbols.json (BSGraphics::Renderer members)
class Renderer {
public:
    StructuredBuffer* CreateStructuredBuffer(uint32_t auiElementSize, uint32_t auiNumElements, bool abCPUWrite, bool abGPUWrite, const void* apInitialData, bool abAppend, bool abRaw);
    void ReadBackStructuredBuffer(StructuredBuffer* apBuffer, void* apData, uint32_t auiElementSize, uint32_t auiNumElements);
    void FUN_141d0b390();
    void FUN_141d0b3b0();
};
}

extern BSGraphics::Renderer DAT_1461e0900;

// src: PC_PDB_2019 NiPoint4
struct __declspec(align(16)) NiPoint4 {
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 NiMatrix3
struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 NiTransform
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 NiBound
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

namespace DirectX {
// src: PC_PDB_2019 DirectX::XMFLOAT4
struct XMFLOAT4 {
    float x;
    float y;
    float z;
    float w;
};
}

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiProperty;

// src: PC_PDB_2019 NiObject
class NiObject : public NiRefObject {
};

// src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject {
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

// src: PC_PDB_2019 BSGeometry
class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    NiProperty* spProperties[2];
    void* spSkinInstance;
    void* pRendererData;
    uint64_t uiVertexDesc;
    uint8_t ucType;
    bool Registered;
};

// src: PC_PDB_2019 BSTriShape, f4decomp_symbols.json (constructor)
class BSTriShape : public BSGeometry {
public:
    BSTriShape(void* apRendererData, uint64_t auiVertexDesc, uint32_t auiVertexCount, uint32_t auiTriangleCount);

    uint32_t TriangleCount;
    uint16_t VertexCount;
};

// A static texture of a texture array.  src: PC_PDB_2019 BSTextureArray::StaticTexture
class Unknown141cfff30StaticTexture;

// NiPointer<BSTextureArray::StaticTexture>.
class Unknown141cfff30StaticTexturePtr {
public:
    Unknown141cfff30StaticTexturePtr() : m_pObject(nullptr) {}

    Unknown141cfff30StaticTexture* m_pObject;
};

class BSCombinedTriShape : public BSTriShape {
public:
    // src: PC_PDB_2019 BSCombinedTriShape::WorldData
    struct WorldData {
        NiTransform NiLocalTransform;
        NiTransform CachedParentWorldTransform;
        NiTransform CachedParentPreviousWorldTransform;
        NiBound WorldBound;
        NiBound ModelBound;
        const NiNode* pParentNode;
    };

    // src: PC_PDB_2019 BSCombinedTriShape::CombinedData
    struct CombinedData {
        static void* operator new[](size_t auiSize) { return MemoryManager::GlobalAllocate(auiSize, 0, false); }

        float WorldData[24];
        float CubeMapIndex;
    };

    // src: PC_PDB_2019 BSCombinedTriShape::CombineObjectsMaterial
    struct CombineObjectsMaterial {
        DirectX::XMFLOAT4 SpecularParam;
        DirectX::XMFLOAT4 EmitColor;
        DirectX::XMFLOAT4 WetnessControlSpec;
        DirectX::XMFLOAT4 WetnessControlReflect;
        uint32_t TexIndex[5];
        float LookupScale;
        float EnvMapScale;
    };

    // src: PC_PDB_2019 BSCombinedTriShapeUtil::CombineObjectsMaterialHandle
    struct CombineObjectsMaterialHandle {
        uint32_t uiRefCount;
        CombineObjectsMaterial* Data;
    };

    // src: PC_PDB_2019 BSCombinedTriShape::TextureFileNameArray, f4decomp_symbols.json
    class TextureFileNameArray {
    public:
        static void* operator new(size_t auiSize) throw() { return MemoryManager::GlobalAllocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::GlobalDeallocate(apMemory, false); }

        TextureFileNameArray(uint32_t auiCount);
        ~TextureFileNameArray();

        void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
        uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

        uint32_t uiRefCount;
        const char** pData;
    };

    // BSTSmartPointer<BSCombinedTriShape::TextureFileNameArray, BSTSmartPointerIntrusiveRefCount>.
    class TextureFileNameArrayPtr {
    public:
        TextureFileNameArrayPtr() : pObject(nullptr) {}
        TextureFileNameArrayPtr& operator=(TextureFileNameArray* apObject)
        {
            TextureFileNameArray* pold = pObject;
            if (apObject != pold) {
                if (apObject) {
                    apObject->IncRef();
                }
                pObject = apObject;
                if (pold && pold->DecRef() == 0) {
                    delete pold;
                }
            }
            return *this;
        }

        TextureFileNameArray* pObject;
    };

    // BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>.
    class WorldDataArray {
    public:
        explicit WorldDataArray(uint32_t auiCount);

        WorldData& operator[](uint32_t auiIndex) { return static_cast<WorldData*>(allocator.data)[auiIndex]; }

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    // BSTArray<BSGraphics::Texture*, BSTArrayHeapAllocator>.
    class TextureArray {
    public:
        TextureArray()
        {
            FUN_141b10fd0(&allocator);
            FUN_141b10d00(&base);
        }
        void Reserve(uint32_t auiCount)
        {
            Unknown141cfff30Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &allocator;
            FUN_141b10d50(&base, functor, auiCount, sizeof(BSGraphics::Texture*));
        }
        void Add(BSGraphics::Texture* const& apTexture)
        {
            Unknown141cfff30Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &allocator;
            uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSGraphics::Texture*));
            functor.vtable = DAT_142c496c8;
            if (index != 0xffffffff) {
                BSGraphics::Texture** item = static_cast<BSGraphics::Texture**>(allocator.data) + index;
                if (item) {
                    *item = apTexture;
                }
            }
        }

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    BSCombinedTriShape(void* apRendererData, uint64_t auiVertexDesc, uint32_t auiVertexCount, uint32_t auiTriangleCount, uint32_t auiNumObjects, uint32_t auiMaterialSize, void* apMaterialData, BSGraphics::Texture** apEnvMapTextures);
    virtual ~BSCombinedTriShape();

    TextureFileNameArrayPtr pTextureFileNames[5];
    Unknown141cfff30StaticTexturePtr pStaticTextures[5];
    WorldDataArray WorldDatas;
    CombinedData* pCombinedData;
    BSGraphics::StructuredBuffer* pDynamicData;
    BSGraphics::StructuredBuffer* pMaterialData;
    CombineObjectsMaterialHandle* pLocalMaterialData;
    uint32_t uiNumObjects;
    uint32_t uiMaterialSize;
    TextureArray EnvMapArray;
};

// BSTArray<BSCombinedTriShape::WorldData, BSTArrayHeapAllocator>::InitialSetup.  src: f4decomp_symbols.json
bool FUN_141d022a0(BSCombinedTriShape::WorldDataArray* apArray, uint32_t auiCount, uint32_t auiReserve);

inline BSCombinedTriShape::WorldDataArray::WorldDataArray(uint32_t auiCount)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    FUN_141d022a0(this, auiCount, auiCount);
}

// src: PC_PDB_2019 0x141cfff30
BSCombinedTriShape::BSCombinedTriShape(void* apRendererData, uint64_t auiVertexDesc, uint32_t auiVertexCount, uint32_t auiTriangleCount, uint32_t auiNumObjects, uint32_t auiMaterialSize, void* apMaterialData, BSGraphics::Texture** apEnvMapTextures)
    : BSTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount),
      WorldDatas(auiNumObjects),
      uiNumObjects(auiNumObjects),
      uiMaterialSize(auiMaterialSize)
{
    EnvMapArray.Reserve(auiNumObjects);
    pDynamicData = DAT_1461e0900.CreateStructuredBuffer(100, auiNumObjects, true, true, nullptr, false, false);
    pMaterialData = DAT_1461e0900.CreateStructuredBuffer(auiMaterialSize, auiNumObjects, true, true, apMaterialData, false, false);
    CombineObjectsMaterial* pmaterials = static_cast<CombineObjectsMaterial*>(MemoryManager::GlobalAllocate(auiNumObjects * sizeof(CombineObjectsMaterial) + sizeof(CombineObjectsMaterialHandle), 16, true));
    CombineObjectsMaterialHandle* phandle = reinterpret_cast<CombineObjectsMaterialHandle*>(pmaterials + auiNumObjects);
    phandle->uiRefCount = 1;
    phandle->Data = pmaterials;
    pLocalMaterialData = phandle;
    DAT_1461e0900.FUN_141d0b390();
    DAT_1461e0900.ReadBackStructuredBuffer(pMaterialData, pLocalMaterialData->Data, uiMaterialSize, uiNumObjects);
    DAT_1461e0900.FUN_141d0b3b0();
    for (uint32_t i = 0; i < auiNumObjects; ++i) {
        EnvMapArray.Add(apEnvMapTextures[i]);
    }
    for (uint32_t i = 0; i < 5; ++i) {
        pTextureFileNames[i] = new TextureFileNameArray(auiNumObjects);
    }
    for (uint32_t i = 0; i < uiNumObjects; ++i) {
        WorldDatas[i].pParentNode = nullptr;
    }
    ucType = 15;
    pCombinedData = new CombinedData[uiNumObjects];
}
}   // namespace f4m_141cfff30
