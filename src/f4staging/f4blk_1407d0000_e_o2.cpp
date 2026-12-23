// src/f4staging/f4blk_1407d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1407de210
namespace f4m_1407de210 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407de210Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Actor;
class TESWaterForm;
class TESWorldSpace;
class TESObjectCELL;

namespace BSGraphics {
    // How a render target is bound.  src: PC_PDB_2019 BSGraphics::SetRenderTargetMode
    enum SetRenderTargetMode {
        SRTM_CLEAR = 0,
        SRTM_RESTORE = 3
    };

    // The renderer.  src: f4decomp_symbols.json
    class Renderer {
    public:
        void SetClearColor(float afRed, float afGreen, float afBlue, float afAlpha);
        void Flush();
    };

    // The render target manager.  src: f4decomp_symbols.json
    class RenderTargetManager {
    public:
        void SetCurrentRenderTarget(int aiIndex, int aiTarget, SetRenderTargetMode aeMode);
        void SetCurrentViewportForceToRenderTargetDimensions();
    };
}

class ImageSpaceEffectParam;

// The image space manager.  src: f4decomp_symbols.json
class ImageSpaceManager {
public:
    // The image space effects.  src: PC_PDB_2019 ImageSpaceManager::ImageSpaceEffectEnum
    enum ImageSpaceEffectEnum {
        ISWaterDisplacementClearSimulation = 61
    };

    void RenderEffect(ImageSpaceEffectEnum aeEffect, int aiSource, int aiTarget, ImageSpaceEffectParam* apParam);
};

// The renderer, the render target manager and the image space manager.  src: f4decomp_symbols.json
extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern ImageSpaceManager* DAT_1467220e8;

// The frame time.
extern float DAT_146721b9c;

// A BSTArray of pointers.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1407de210Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(void* const& apItem)
    {
        Unknown1407de210Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(void*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            void** slot = static_cast<void**>(data) + index;
            if (slot) {
                *slot = apItem;
            }
        }
    }
};

// The state of the displacement simulation shader.
extern bool DAT_146732d68;
extern bool DAT_146732d6a;
extern int DAT_146732d74;
extern int DAT_146732d78;
extern Unknown1407de210Array DAT_146732d90;
extern Unknown1407de210Array DAT_146732da8;
extern float DAT_146732df0;
extern float DAT_146732df4;
extern float DAT_146732df8;
extern float DAT_146732dfc;

// A handle.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->iHandle = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->iHandle = other.iHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->iHandle = other.iHandle;
        return *this;
    }
};

// The displacement data of an actor wading in water.  src: PC_PDB_2019 WadingWaterData
struct WadingWaterData {
    void* pDisplacement;
    void* pWaterObject;
};

// A hash map of pointers.  src: PC_PDB_2019 NiTPointerMap (NiTMapBase layout)
template <class K, class V>
class NiTPointerMap {
public:
    // One entry of a bucket's chain.  src: PC_PDB_2019 NiTMapItem
    struct NiTMapItem {
        NiTMapItem* m_pkNext;
        K m_key;
        V m_val;
    };

    virtual ~NiTPointerMap();
    virtual uint32_t KeyToHashIndex(K key) const;

    NiTMapItem* GetFirstPos() const
    {
        for (uint32_t i = 0; i < m_uiHashSize; ++i) {
            if (m_ppkHashTable[i]) {
                return m_ppkHashTable[i];
            }
        }
        return nullptr;
    }

    void GetNext(NiTMapItem*& pos, K& key, V& val) const
    {
        NiTMapItem* item = pos;
        key = item->m_key;
        val = item->m_val;
        if (item->m_pkNext) {
            pos = item->m_pkNext;
            return;
        }
        uint32_t i = KeyToHashIndex(item->m_key);
        for (++i; i < m_uiHashSize; ++i) {
            item = m_ppkHashTable[i];
            if (item) {
                pos = item;
                return;
            }
        }
        pos = nullptr;
    }

    uint32_t m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    uint32_t m_uiCount;
};

// A BSTArray of references.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1407de210RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A 2-float point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

// The singleton base.  src: PC_PDB_2019 BSTSingletonSDM<TESWaterSystem,BSTSingletonSDMOpStaticBuffer>
struct Unknown1407de210Singleton {
    uint8_t unk00;
};

// The water system.  src: PC_PDB_2019 TESWaterSystem
class TESWaterSystem : public Unknown1407de210Singleton {
public:
    void UpdateWaterDisplacementSimulation();

    void* pTag;
    int iAccumulationCount;
    int iGlobalGetWaterGeometryCount;
    Unknown1407de210RefArray WaterObjects;
    Unknown1407de210RefArray WaterReflections;
    Unknown1407de210RefArray WaterNormals;
    Unknown1407de210RefArray WaterDisplacements;
    float fBlendTimer;
    NiPoint2 fLastDisplaceOffset;
    void* spWaterRoot;
    TESWaterForm* pCurrentWaterType;
    uint32_t uiNumExteriorReflectionsAllowed;
    uint32_t uiNumInteriorReflectionsAllowed;
    TESWorldSpace* pCustomWorldSpace;
    bool bWaterEnabled;
    int iLODWaterObjects;
    bool bUnderWater;
    bool bPartiallyUnderWater;
    bool bWaterVisible;
    uint32_t iLastFrameCounter;
    float fCameraWaterHeight;
    bool bForceWaterUpdate;
    bool bDisplayWaterSoundPlacement;
    bool bForceWaterSettings;
    bool bWaterRipplesEnabled;
    bool bClearDisplacementSimulation;
    int iMaxActorDisplacement;
    int iActiveWaterGroups;
    float fTimeSinceLastRipplePlaced;
    NiTPointerMap<BSPointerHandle<Actor>, WadingWaterData*> WadingWaterMap;
};

// Runs the water displacement simulation for this frame: clears it when asked and adds the wading actors.
// src: PC_PDB_2019 0x1407de210
void TESWaterSystem::UpdateWaterDisplacementSimulation()
{
    if (fTimeSinceLastRipplePlaced < 10.0f) {
        if (bClearDisplacementSimulation) {
            DAT_1461e0900.SetClearColor(0.5f, 0.5f, 0.5f, 0.5f);
            DAT_14384fd30.SetCurrentRenderTarget(0, 10, BSGraphics::SRTM_CLEAR);
            DAT_14384fd30.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_RESTORE);
            DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
            DAT_1461e0900.Flush();
            DAT_146732d74 = 10;
            DAT_146732d78 = 11;
            bClearDisplacementSimulation = false;
        }
        DAT_146732d68 = true;
        DAT_146732df0 = 0.2f;
        DAT_146732df4 = 1.7f;
        DAT_146732df8 = 0.99f;
        DAT_146732dfc = 0.01f;
        NiTPointerMap<BSPointerHandle<Actor>, WadingWaterData*>::NiTMapItem* pos = WadingWaterMap.GetFirstPos();
        while (pos) {
            BSPointerHandle<Actor> key;
            WadingWaterData* data;
            WadingWaterMap.GetNext(pos, key, data);
            if (data) {
                DAT_146732d90.Add(data->pDisplacement);
                DAT_146732da8.Add(data->pWaterObject);
            }
        }
        if (DAT_146732d90.size) {
            fTimeSinceLastRipplePlaced = 0.0f;
        } else {
            fTimeSinceLastRipplePlaced += DAT_146721b9c;
        }
        DAT_1467220e8->RenderEffect(ImageSpaceManager::ISWaterDisplacementClearSimulation, DAT_146732d74, DAT_146732d74, nullptr);
        DAT_146732d68 = false;
    } else {
        DAT_146732d6a = false;
        bClearDisplacementSimulation = true;
    }
}
}   // namespace f4m_1407de210

// @f4 0x1407de530
namespace f4m_1407de530 {
struct Object;

struct Memberd0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xcc];
	unsigned int ucc;
	Memberd0_Object kd0;
};

void FUN_1407e5aa0(void*);

void FUN_1407de530(Object* apThis)
{
	apThis->ucc = 0x41200000;
	FUN_1407e5aa0(&apThis->kd0);
}
}   // namespace f4m_1407de530

// @f4 0x1407de550
namespace f4m_1407de550 {
extern "C" void FUN_1407e3320(void* a, void* b);

struct Stack_1407de550 {
    void* unk00;
    float unk08;
    uint32_t unk0c;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk_field_1[6];
};

extern "C" void FUN_1407de550(void* a, void* b, void* c, float d, void* e, uint8_t f, uint8_t g)
{
    Stack_1407de550 s;
    s.unk00 = c;
    s.unk08 = d;
    s.unk10 = e;
    s.unk18 = f;
    s.unk19 = g;
    FUN_1407e3320(b, &s);
}
}   // namespace f4m_1407de550
