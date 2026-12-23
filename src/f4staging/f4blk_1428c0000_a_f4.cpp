// src/f4staging/f4blk_1428c0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1428ca090
namespace f4m_1428ca090 {
// The engine's reference-counted base (layout inferred from the matched Clear sibling).
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
		if (uiNewRefCount == 0) {
			DeleteThis();
		}
	}

	uint32_t m_uiRefCount;
};

template <class T>
class NiPointer {
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

class BSShadowLight {
public:
	// Same layout as the matched Clear at 0x1428c9e00 (inferred from that function).
	struct ShadowMapData {
		uint8_t header[0x40];
		NiPointer<NiRefObject> spFirst;
		NiPointer<NiRefObject> spSecond;
		uint8_t trailer[0xA0];
	};
};

bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// src: PC_PDB_2019 0x1428ca090
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);
};

typedef BSTArray<BSShadowLight::ShadowMapData, BSTArrayHeapAllocator> ShadowMapDataArray;

void FUN_1428c9e90(ShadowMapDataArray* apSelf, uint32_t aiStartIndex, uint32_t aiCount);
void FUN_1428c9f70(ShadowMapDataArray* apSelf, uint32_t aiStartIndex, uint32_t aiCount);

// Resizes the array to aiNewSize elements. Returns false only when the block could not grow.
// src: PC_PDB_2019 0x1428ca090
template <>
bool ShadowMapDataArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		// Zero path inlines element destruction (same release order as Clear); does not free the block.
		BSShadowLight::ShadowMapData* pItems = static_cast<BSShadowLight::ShadowMapData*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~ShadowMapData();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = FUN_141b10ff0(this, aiNewSize, sizeof(BSShadowLight::ShadowMapData));
		} else {
			bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(BSShadowLight::ShadowMapData));
		}
		if (bResult) {
			FUN_1428c9e90(this, size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		FUN_1428c9f70(this, aiNewSize, size - aiNewSize);
	} else {
		FUN_1428c9e90(this, size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace f4m_1428ca090

// @f4 0x1428ca7d0
namespace f4m_1428ca7d0 {
struct NiCamera;
struct NiPlane_FUN_141baac60 {
    float normal[3];
    float constant;
    NiPlane_FUN_141baac60();
};

struct NiFrustumPlanes {
    NiPlane_FUN_141baac60 planes[6];
    uint32_t activePlanes;
    uint32_t basePlanes;

    NiFrustumPlanes() : activePlanes(0x3f), basePlanes(0x3f) {}
    void FUN_141bab570(const void* frustum, const void* transform);
};

struct GeometryList_FUN_14064ac70 {
    void* head;
    void** tail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t count;

    GeometryList_FUN_14064ac70() : head(0), tail(&head), unk10(0), unk18(0), unk20(0), unk28(0), count(0) {}
    ~GeometryList_FUN_14064ac70();
};

struct PassList_FUN_14064ad60 {
    void* head;
    void** tail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t count;
    void* unk38;

    PassList_FUN_14064ad60() : head(0), tail(&head), unk10(0), unk18(0), unk20(0), unk28(0), count(0), unk38(0) {}
    ~PassList_FUN_14064ad60();
};

struct ShadowSceneState;

struct BSShaderAccumulator {
    uint64_t header[12];
    GeometryList_FUN_14064ac70 geometry;
    PassList_FUN_14064ad60 firstPasses;
    PassList_FUN_14064ad60 secondPasses;
    PassList_FUN_14064ad60 thirdPasses;
    void* unk158;
    NiCamera* camera;
    bool renderingShadows;
    bool unk169;
    bool unk16a;

    BSShaderAccumulator() : unk158(0), camera(0), renderingShadows(false), unk169(false), unk16a(false) {}
    ~BSShaderAccumulator() { FUN_141ccd6b0(true, true); }

    void FUN_14064b980(NiCamera* camera);
    void FUN_14064b710(NiCamera* camera);
    void FUN_141ccc7e0(const void* planes);
    void FUN_141ccce70(bool start);
    void FUN_141ccd520(ShadowSceneState* state);
    void FUN_141ccd6b0(bool flush, bool sort);
    void FUN_141ccb8c0(bool first, bool reuse, ShadowSceneState* state, NiCamera* camera, const void* planes);
};

struct ShadowSceneState {
    uint8_t data00[0x10];
    NiCamera* camera;
};

struct ShadowMapData {
    uint8_t data00[0x18];
    NiCamera* camera;
    uint8_t data20[0x8c];
    uint8_t clipPlanes[0x70];
    bool unk11c;
    uint8_t data11d[2];
    bool hasClipPlanes;
    uint8_t data120[0x30];
    void* unk150;
    uint32_t mode;
    uint8_t data15c[0x2c];
    void* unk188;
};

struct ShadowEntry {
    uint8_t data00[0x40];
    NiCamera* camera;
    ShadowSceneState* state;
    uint8_t data50[0x90];
    ShadowMapData* data;
    uint8_t datae8[8];
};

void FUN_142977e80(ShadowMapData* renderer);
bool FUN_142809e30();
void FUN_142809eb0(bool begin, bool flag);
void FUN_14280a160(BSShaderAccumulator* accumulator);
void FUN_142859b60(BSShaderAccumulator* accumulator, void* value);
void FUN_14282e790(ShadowSceneState* state);
bool FUN_141ccb850();
void FUN_141ccb860();
void FUN_141ccb880();

static inline uint8_t* NiCameraField(NiCamera* camera, size_t offset)
{
    return reinterpret_cast<uint8_t*>(camera) + offset;
}

struct ShadowLightState {
    uint8_t data00[0x173];
    bool unk173;
    uint8_t data174[0x1c];
    uint32_t entryCount;
    ShadowEntry* entries;
    uint8_t data1a0[0x120];
    NiCamera* camera;
    ShadowMapData* renderer;

    void FUN_1428ca7d0(BSShaderAccumulator* accumulator);
};

void ShadowLightState::FUN_1428ca7d0(BSShaderAccumulator* accumulator)
{
    FUN_142977e80(renderer);
    renderer->mode = unk173 ? 4 : 3;
    renderer->unk11c = false;
    renderer->unk150 = entries->data->unk150;
    renderer->unk188 = entries->data->unk188;
    renderer->camera = camera;
    if (FUN_142809e30()) {
        BSShaderAccumulator local;
        local.FUN_14064b980(camera);
        FUN_142859b60(&local, renderer->unk188);
        ShadowMapData* state = renderer;
        if (state->hasClipPlanes)
            local.FUN_141ccc7e0(state->clipPlanes);
        FUN_142809eb0(true, false);
        FUN_14280a160(&local);
        for (uint32_t i = 0; i < entryCount; ++i) {
            FUN_14282e790(entries[i].state);
            NiCamera* entryCamera = entries[i].camera;
            local.camera = entryCamera;
            NiFrustumPlanes planes;
            planes.FUN_141bab570(NiCameraField(entryCamera, 0x160), NiCameraField(entryCamera, 0x70));
            local.FUN_141ccc7e0(&planes);
            ShadowMapData* data = entries[i].data;
            if (data->hasClipPlanes)
                local.FUN_141ccc7e0(data->clipPlanes);
            local.FUN_141ccce70(false);
            local.FUN_141ccd520(entries[i].state);
        }
        FUN_142809eb0(false, false);
    } else {
        accumulator->FUN_14064b710(camera);
        FUN_142859b60(accumulator, renderer->unk188);
        ShadowMapData* state = renderer;
        if (state->hasClipPlanes)
            accumulator->FUN_141ccc7e0(state->clipPlanes);
        if (FUN_141ccb850()) {
            FUN_141ccb860();
            accumulator->FUN_141ccb8c0(true, false, 0, 0, 0);
            for (uint32_t i = 0; i < entryCount; ++i) {
                FUN_14282e790(entries[i].state);
                ShadowMapData* data = entries[i].data;
                accumulator->FUN_141ccb8c0(false, true, entries[i].state, entries[i].camera, data->hasClipPlanes ? data->clipPlanes : 0);
            }
            FUN_141ccb880();
        } else {
            accumulator->FUN_141ccce70(true);
            accumulator->renderingShadows = true;
            for (uint32_t i = 0; i < entryCount; ++i) {
                FUN_14282e790(entries[i].state);
                accumulator->FUN_14064b710(entries[i].camera);
                entries[i].state->camera = entries[i].camera;
                ShadowMapData* data = entries[i].data;
                if (data->hasClipPlanes)
                    accumulator->FUN_141ccc7e0(data->clipPlanes);
                accumulator->FUN_141ccce70(false);
                accumulator->FUN_141ccd520(entries[i].state);
            }
            accumulator->renderingShadows = false;
        }
    }
}
}   // namespace f4m_1428ca7d0
