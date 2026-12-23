// src/f4staging/f4blk_142820000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSTArray.h"

// @f4 0x14282f020
namespace f4m_14282f020 {
// src: PC_PDB_2019 (BSBatchRenderer)
class BSBatchRenderer {
public:
    void RenderBatchesInOrder(int aiShader, bool abAlphaPass);
    static void EndPass();

    uint8_t m_pad000[0x2e0];

    struct Entry {
        uint32_t m_uiFirst;    // +0x00
        uint32_t m_uiSecond;   // +0x04
    };
    Entry m_entries[1];        // +0x2e0
};

// src: PC_PDB_2019 (NiAlphaAccumulator)
class NiAlphaAccumulator {
public:
    virtual void Unk00();
    uint8_t m_pad008[0xc0];   // to +0xc8
};

// src: PC_PDB_2019 0x14282f020 (BSShaderAccumulator)
class BSShaderAccumulator : public NiAlphaAccumulator {
public:
    void RenderBatchesInOrder(int aiShader, bool abAlphaPass);

    BSBatchRenderer BatchRenderer;   // +0xc8
};

// Remembers the active accumulator.  src: traced callee 0x1427d7000
extern "C" void FUN_1427d7000(void* apAccumulator);

// Renders the shader's batches for one pass and ends the pass.
//
// The unsigned cast on the index is load-bearing: with a plain `int` index cl
// sign-extends it (`movsxd rdi,edx`), while the game zero-extends
// (`mov edi,edx`) — so the array element is reached with an unsigned index.
// The pointer local keeps cl's `test rcx,rcx` null check on the batch renderer.
void BSShaderAccumulator::RenderBatchesInOrder(int aiShader, bool abAlphaPass)
{
    FUN_1427d7000(this);

    BSBatchRenderer* pRenderer = &BatchRenderer;
    if (pRenderer && pRenderer->m_entries[(unsigned int)aiShader].m_uiFirst != 0xffff)
        pRenderer->RenderBatchesInOrder(aiShader, abAlphaPass);

    BSBatchRenderer::EndPass();
}
}   // namespace f4m_14282f020

// @f4 0x14282f080
namespace f4m_14282f080 {
struct SlotRange {
    uint32_t first;
    uint32_t last;
};

struct Cache;
void FUN_14287ed20(Cache* cache);

struct Channel;
void FUN_1428806f0(Channel* channel, uint32_t flags);

struct ChannelSet {
    void FUN_14282f080(bool force);

    uint8_t unk000[0xc8];
    uint8_t cache[0x2e0];
    SlotRange ranges[13];
    uint64_t unk410;
    bool dirty;
    uint8_t unk419[7];
    Channel* channels[23];
};

// Resets the slot ranges (when dirty or forced), clears the cache and flushes every channel.
void ChannelSet::FUN_14282f080(bool force) {
    if (force || dirty) {
        for (int i = 0; i < 13; ++i) {
            ranges[i].last = 0xffff;
            ranges[i].first = 0xffff;
        }
    }
    FUN_14287ed20(reinterpret_cast<Cache*>(cache));
    for (int i = 0; i < 23; ++i) {
        if (channels[i]) {
            FUN_1428806f0(channels[i], 0xd);
        }
    }
}
}   // namespace f4m_14282f080

// @f4 0x14282f110
namespace f4m_14282f110 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace BSBatchRenderer
{
class GeometryGroup
{
public:
    uint8_t unknown000[0x20];
    uint8_t unknown020;
    void Render(bool flag);
};
}

class BSShaderAccumulator
{
public:
    uint8_t unknown000[0x420];
    BSBatchRenderer::GeometryGroup* groups[13];
    void RenderBatches(int pass, bool flag, int index);
};

void FUN_14282f110(BSShaderAccumulator* object, unsigned int groupIndex, bool flag)
{
    int index = static_cast<int>(groupIndex);
    BSBatchRenderer::GeometryGroup* group = object->groups[index];
    if (group)
    {
        if ((group->unknown020 & 1u) > 0u)
        {
            group->Render(flag);
        }
        else
        {
            for (uint32_t pass = 0; pass < 13; ++pass)
                object->RenderBatches(static_cast<int>(pass), flag, index);
        }
    }
}
}   // namespace f4m_14282f110

// @f4 0x14282f1a0
namespace f4m_14282f1a0 {
struct Object_14282f1a0 {
    char pad00[0x10];
    void* source;   // 10
    char pad18[0x39];
    bool flag;      // 51
    char pad52[0x76];
    char member[1]; // C8
};
void FUN_1428813d0(void* member, void* source, bool flag);

// Calls FUN_1428813d0 on the member at +0xc8 with the source (+0x10) and the flag (+0x51).
void FUN_14282f1a0(Object_14282f1a0* object)
{
    FUN_1428813d0(object->member, object->source, object->flag);
}
}   // namespace f4m_14282f1a0

// @f4 0x14282f1c0
namespace f4m_14282f1c0 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void FUN_14287fc10(void*);

void FUN_14282f1c0(Object* apArg1)
{
    FUN_14287fc10(&apArg1->mc8);
}
}   // namespace f4m_14282f1c0

// @f4 0x14282f1e0
namespace f4m_14282f1e0 {
struct Entry_14282f1e0 {
    char pad00[0x1c];
    int32_t count;  // 1C
};
struct Object_14282f1e0 {
    char pad00[0x420];
    Entry_14282f1e0* entries[1];  // 420
};

// True when entry index (+0x420) has a positive count.
bool FUN_14282f1e0(Object_14282f1e0* object, int32_t index)
{
    return object->entries[index]->count > 0;
}
}   // namespace f4m_14282f1e0

// @f4 0x14282f200
namespace f4m_14282f200 {
class RefObject_14282f200 {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Owner_14282f200 {
    char pad00[0x568];
    RefObject_14282f200* object;  // 568
};

// Sets the reference-counted object at +0x568.
void FUN_14282f200(Owner_14282f200* owner, RefObject_14282f200* object)
{
    RefObject_14282f200* old = owner->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        owner->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_14282f200

// @f4 0x14282f240
namespace f4m_14282f240 {
// FUN_14282f240: polls one of three pending requests; when it finishes, stores the
// result code and a weight that falls with the code (1.0 for a zero code).

extern char DAT_1461e0900;
extern const float DAT_142c48d60;
extern const float DAT_143096a7c;

int32_t FUN_141d11cd0(void* manager, void* handle, uint32_t flags, bool wait);

struct PendingRequest
{
	void* handle;
	float weight;
	uint32_t result;
	uint32_t unk10;
	bool pending;
};

struct RequestOwner
{
	uint8_t pad00[0x68];
	PendingRequest requests[3];

	void FUN_14282f240(uint32_t a_index);
};

void RequestOwner::FUN_14282f240(uint32_t a_index)
{
	if (a_index < 3) {
		PendingRequest& request = requests[a_index];
		if (request.pending && request.handle) {
			uint32_t code = FUN_141d11cd0(&DAT_1461e0900, request.handle, 0, true);
			if (code != (uint32_t)-1) {
				if (code == 0)
					request.weight = 1.0f;
				else
					request.weight = DAT_142c48d60 - (float)(code > 1500 ? 1500 : code) * DAT_143096a7c;
				request.result = code;
				request.pending = false;
			}
		}
	}
}
}   // namespace f4m_14282f240

// @f4 0x14282f2e0
namespace f4m_14282f2e0 {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

class BSBatchRenderer
{
public:
    static void __cdecl EndPass();
    void SortGroupingAlphaGroups();
    float GetNextAlphaDepth(const NiPoint3& arCameraPos, float afBias);
    void RenderNextAlpha(const NiPoint3& arCameraPos, float afBias, float afDepth);
    void ClearAlphaLists();
};

namespace BSGraphics
{
    enum DepthStencilDepthMode
    {
        DEPTH_STENCIL_DEPTH_MODE_DISABLED,
        DEPTH_STENCIL_DEPTH_MODE_TEST,
        DEPTH_STENCIL_DEPTH_MODE_WRITE,
        DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE
    };

    // The renderer's pending pipeline state; changes are marked dirty and applied before the next draw.
    class RendererShadowState
    {
    public:
        void SetDepthStencilDepthMode(DepthStencilDepthMode aeMode)
        {
            DepthStencilDepthMode& eCurrent = *reinterpret_cast<DepthStencilDepthMode*>(reinterpret_cast<char*>(this) + 0xbc);
            if (eCurrent != aeMode)
            {
                uiStateUpdateFlags |= 8;
                eCurrent = aeMode;
            }
        }

        void SetDepthStencilStencilMode(unsigned int auiMode)
        {
            unsigned int& uiCurrent = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0xc8);
            if (uiCurrent != auiMode)
            {
                uiStateUpdateFlags |= 0x10;
                uiCurrent = auiMode;
            }
        }

        unsigned int uiStateUpdateFlags;
    };

    // The renderer context of a thread; its shadow state sits inside it.
    class RendererContext
    {
    public:
        RendererShadowState* GetShadowState() { return reinterpret_cast<RendererShadowState*>(reinterpret_cast<char*>(this) + 0x1b70); }
    };
}

extern __declspec(thread) BSGraphics::RendererContext* DAT_146a8cb20;   // the calling thread's renderer context
extern BSGraphics::RendererContext* DAT_1461ddc68;                      // the main renderer context

inline BSGraphics::RendererShadowState* GetRendererShadowState()
{
    return DAT_146a8cb20 ? DAT_146a8cb20->GetShadowState() : DAT_1461ddc68->GetShadowState();
}

class BSShaderAccumulator
{
public:
    void RenderAlphaGeometry();
};

// src: PC_PDB_2019 0x14282f2e0
void BSShaderAccumulator::RenderAlphaGeometry()
{
    BSBatchRenderer::EndPass();
    GetRendererShadowState()->SetDepthStencilDepthMode(BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST);

    char* pThis = reinterpret_cast<char*>(this);
    BSBatchRenderer* pBatchRenderer = reinterpret_cast<BSBatchRenderer*>(pThis + 0xc8);
    pBatchRenderer->SortGroupingAlphaGroups();

    {
        // Draw the sorted alpha geometry back to front from the camera.
        const char* pCamera = *reinterpret_cast<char**>(pThis + 0x10);
        NiPoint3 kCameraPos = *reinterpret_cast<const NiPoint3*>(pCamera + 0x70);
        float fBias = *reinterpret_cast<bool*>(pThis + 0x51) ? 1.0f : 0.0f;

        float fDepth = pBatchRenderer->GetNextAlphaDepth(kCameraPos, fBias);
        while (fDepth > -FLT_MAX)
        {
            pBatchRenderer->RenderNextAlpha(kCameraPos, fBias, fDepth);
            fDepth = pBatchRenderer->GetNextAlphaDepth(kCameraPos, fBias);
        }
    }
    pBatchRenderer->ClearAlphaLists();

    GetRendererShadowState()->SetDepthStencilDepthMode(BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST);
    GetRendererShadowState()->SetDepthStencilStencilMode(0);
    BSBatchRenderer::EndPass();
}
}   // namespace f4m_14282f2e0

// @f4 0x14282f550
namespace f4m_14282f550 {
class Obj_14282f550
{
public:
    virtual void* v0();
    virtual void* v1();
    virtual void* v2();
    virtual void* v3();
    virtual void* v4();
    virtual void* v5();
    virtual void* v6();
    virtual void* v7();
    virtual void* v8();
    virtual void* v9();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
    virtual void* v19();
    virtual void* v20();
    virtual void* v21();
    virtual void* v22();
    virtual void* v23();
    virtual void* v24();
    virtual void* v25();
    virtual void* v26();
    virtual void* v27();
    virtual void* v28();
    virtual void* v29();
    virtual void* v30();
    virtual void* v31();
    virtual void* v32();
    virtual void* v33();
    virtual void* v34();
    virtual void* v35();
    virtual void* v36();
    virtual void* v37();
    virtual void* v38();
    virtual void* v39();
    virtual void* v40();
    virtual void* v41();
    virtual void* v42();
    virtual void* v43();
    virtual void* v44();
    virtual void* v45();
    virtual void* v46();
    virtual void* v47();
    virtual void* v48();
    virtual void* v49();
    virtual void* v50();
    virtual void* v51();
    virtual void* v52();
    virtual void* v53();
    virtual void* v54();
    virtual void* v55();
    virtual void* v56();
    virtual void* v57();
    virtual void* v58();
    virtual void* V59();
};

bool FUN_14282f550(Obj_14282f550* p)
{
    return p ? p->V59() != 0 : false;
}
}   // namespace f4m_14282f550

// @f4 0x14282f580
namespace f4m_14282f580 {
extern uint32_t DAT_146721bb0;
extern uint64_t DAT_1461ddc68;

struct Accumulator_14282f580 {
    uint8_t unk00[0x560]; 
    uint32_t field560; 
};

struct Pass_14282f580 {
    uint8_t unk00[0x48]; 
    uint32_t field48; 
};

struct Wrapper_14282f580 {
    Pass_14282f580* pass; 
};

struct Extra_14282f580 {
    uint8_t unk00[0x28]; 
    uint8_t flag28; 
};

struct RenderState_14282f580 {
    uint32_t flags; 
    uint8_t unk04[0xa4]; 
    uint32_t mode; 
};

struct Renderer_14282f580 {
    uint8_t unk00[0x1b70]; 
    RenderState_14282f580 state; 
};

__declspec(thread) uint8_t DAT_pad14282f580[0xb20];
extern __declspec(thread) Renderer_14282f580* DAT_146a8cb20;

static inline RenderState_14282f580* GetState_14282f580(Renderer_14282f580* renderer)
{
    if (renderer)
        return &renderer->state;
    return &((Renderer_14282f580*)DAT_1461ddc68)->state;
}

struct Geo_14282f580 {
    uint8_t unk00[0x130]; 
    Extra_14282f580* extra130; 
    bool HasExtraFlag() const { return extra130 ? (bool)(extra130->flag28 & 1) : false; }
    void* source138; 
};

struct Node_14282f580;

struct Target_14282f580 {
    virtual void unk00() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void unk18() {}
    virtual Node_14282f580* unk20() = 0;
    virtual void unk28() {}
    virtual void unk30() {}
    virtual void unk38() {}
    virtual Geo_14282f580* unk40() = 0;
};

struct Node_14282f580 : Target_14282f580 {
    uint8_t nodePad08[0x100]; 
    uint8_t flag108; 
    uint8_t nodePad109[0x1f]; 
    Node_14282f580** children128; 
    uint16_t nodePad130; 
    uint16_t count132; 
};

struct Source_14282f580 {
    virtual void unk00() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void unk18() {}
    virtual void unk20() {}
    virtual void unk28() {}
    virtual void unk30() {}
    virtual void unk38() {}
    virtual void unk40() {}
    virtual void unk48() {}
    virtual void unk50() {}
    virtual void unk58() {}
    virtual void unk60() {}
    virtual void unk68() {}
    virtual void unk70() {}
    virtual void unk78() {}
    virtual void unk80() {}
    virtual void unk88() {}
    virtual void unk90() {}
    virtual void unk98() {}
    virtual void unka0() {}
    virtual void unka8() {}
    virtual void unkb0() {}
    virtual void unkb8() {}
    virtual void unkc0() {}
    virtual void unkc8() {}
    virtual void unkd0() {}
    virtual void unkd8() {}
    virtual void unke0() {}
    virtual void unke8() {}
    virtual void unkf0() {}
    virtual void unkf8() {}
    virtual void unk100() {}
    virtual void unk108() {}
    virtual void unk110() {}
    virtual void unk118() {}
    virtual void unk120() {}
    virtual void unk128() {}
    virtual void unk130() {}
    virtual void unk138() {}
    virtual void unk140() {}
    virtual void unk148() {}
    virtual void unk150() {}
    virtual Wrapper_14282f580* unk158(Geo_14282f580* geo, uint32_t flags, Accumulator_14282f580* accumulator) = 0;

    uint8_t srcPad08[0x28]; 
    uint64_t flags30; 
    uint8_t srcPad38[0x28]; 
    uint32_t field60; 
};

bool FUN_14287f770(Pass_14282f580* pass, uint32_t flags, bool extraFlag);

// src: PC_PDB_2019 0x14282f580
void RenderDebugGeo_Recursive(Target_14282f580* object, Accumulator_14282f580* accumulator)
{
    Geo_14282f580* geo = object->unk40();
    if (geo)
    {
        Source_14282f580* source = (Source_14282f580*)geo->source138;
        uint32_t passFlags = accumulator->field560;
        Wrapper_14282f580* wrapper = source->unk158(geo, passFlags, accumulator);
        source->field60 = DAT_146721bb0;
        if (wrapper)
        {
            uint64_t flags = source->flags30;
            if ((flags & 0x80000000) > 0)
            {
                if ((flags & 0x100000000) > 0)
                {
                    RenderState_14282f580* state = GetState_14282f580(DAT_146a8cb20);
                    if (state->mode != 3)
                    {
                        state->mode = 3;
                        state->flags |= 4;
                    }
                }
                else
                {
                    RenderState_14282f580* state = GetState_14282f580(DAT_146a8cb20);
                    if (state->mode != 1)
                    {
                        state->mode = 1;
                        state->flags |= 4;
                    }
                }
            }
            else
            {
                RenderState_14282f580* state = GetState_14282f580(DAT_146a8cb20);
                if (state->mode != 0)
                {
                    (&state->mode)[0] = 0;
                    state->flags |= 4;
                }
            }

            FUN_14287f770(wrapper->pass, wrapper->pass->field48, geo->HasExtraFlag());

            RenderState_14282f580* state = GetState_14282f580(DAT_146a8cb20);
            if (state->mode != 3)
            {
                state->flags |= 4;
                state->mode = 3;
            }
        }
    }
    else
    {
        Node_14282f580* node = object->unk20();
        if (node)
        {
            int count = node->count132;
            for (int index = 0; index < count; ++index)
            {
                Node_14282f580* child = node->children128[index];
                if (child && !(child->flag108 & 1))
                    RenderDebugGeo_Recursive(child, accumulator);
            }
        }
    }
}
}   // namespace f4m_14282f580

// @f4 0x14282f790
namespace f4m_14282f790 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14282f790(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14282f790

// @f4 0x14282f820
namespace f4m_14282f820 {
extern void* DAT_1458d0800;

void FUN_1400ee6d0(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14282f820(void* context, void* const& item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_14282f820

// @f4 0x14282f840
namespace f4m_14282f840 {
struct ResourceRegistry;
struct ResourceEntry;

extern ResourceRegistry* DAT_1458d0800;

void FUN_1400ee6d0(ResourceRegistry* registry, ResourceEntry* const& entry);

bool FUN_14282f840(ResourceEntry* const& entry)
{
    FUN_1400ee6d0(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_14282f840

// @f4 0x14282f8a0
namespace f4m_14282f8a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14282cdd0(void*, int);

void* FUN_14282f8a0(void* apArg1, int apArg2)
{
    FUN_14282cdd0(apArg1, apArg2);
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
}   // namespace f4m_14282f8a0

// @f4 0x14282f920
namespace f4m_14282f920 {
// BSBatchRenderer::ClearAlphaLists  // src: PDB 1.10.155

// The renderer's per-thread scratch slot that ClearAlphaLists resets.
// src: PDB 1.10.155 (thread-local, .tls + 0x1568)
extern __declspec(thread) void* DAT_146a8d568;

class BSBatchRenderer {
public:
    // One 40-byte geometry group; ClearPasses is defined elsewhere.
    class GeometryGroup {
    public:
        void ClearPasses(int pass);

        uint8_t unk00[0x28];
    };

    void ClearAlphaLists();

    uint8_t unk0000[0x410];
    GeometryGroup* m_pGeometryGroup;   // +0x410
    uint32_t m_uAlphaListCount;        // +0x418
    uint8_t unk041c[4];
    GeometryGroup* m_pAlphaLists;      // +0x420
};

void BSBatchRenderer::ClearAlphaLists()
{
    m_pGeometryGroup->ClearPasses(13);

    while (m_uAlphaListCount > 0) {
        m_pAlphaLists[m_uAlphaListCount - 1].ClearPasses(13);
        --m_uAlphaListCount;
    }

    DAT_146a8d568 = 0;
}
}   // namespace f4m_14282f920

// @f4 0x14282f9e0
namespace f4m_14282f9e0 {
struct NiRTTI;
extern const NiRTTI DAT_146723040;

class BSShaderAccumulator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSShaderAccumulator::GetRTTI() const
{
    return &DAT_146723040;
}
}   // namespace f4m_14282f9e0

// @f4 0x14282f9f0
namespace f4m_14282f9f0 {
// FUN_14282f9f0: byte getter at offset 0x51.
// src: reasoned â€” movzx of a byte field.
struct Self14282f9f0 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
    char pad50;
    unsigned char value51;
};

unsigned char FUN_14282f9f0(Self14282f9f0* self) {
    return self->value51;
}
}   // namespace f4m_14282f9f0

// @f4 0x14282fa00
namespace f4m_14282fa00 {
extern __declspec(thread) bool DAT_146a8d560;  // a per-thread flag in .tls (offset 0x1560)

// Returns this thread's flag at .tls offset 0x1560.
bool FUN_14282fa00()
{
    return DAT_146a8d560;
}
}   // namespace f4m_14282fa00

// @f4 0x14282fa20
namespace f4m_14282fa20 {
extern __declspec(thread) int32_t DAT_146a8d564;  // a per-thread counter in .tls (offset 0x1564)

// True when this thread's counter at .tls offset 0x1564 is positive.
bool FUN_14282fa20()
{
    return DAT_146a8d564 > 0;
}
}   // namespace f4m_14282fa20

// @f4 0x14282fa50
namespace f4m_14282fa50 {
struct Obj { char m_pad[1]; };
Obj* FUN_14282fa50(Obj* self) { return (Obj*)((char*)self + 0x1c0); }
}   // namespace f4m_14282fa50

// @f4 0x14282fa60
namespace f4m_14282fa60 {
// FUN_14282fa60: returns the byte at +0x350.
// src: reasoned (name unknown)
struct Object_14282fa60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint8_t  value;  // 350

    uint8_t FUN_14282fa60();
};

uint8_t Object_14282fa60::FUN_14282fa60()
{
    return value;
}
}   // namespace f4m_14282fa60

// @f4 0x14282fa70
namespace f4m_14282fa70 {
struct Slot_14282fa70 {
    uint32_t id;
    uint32_t extra;
};
struct Object_14282fa70 {
    char pad00[0x2e0];
    Slot_14282fa70 slots[1];  // 2E0
};

// True when slot index (+0x2e0, 8 bytes each) is in use (id not 0xffff).
bool FUN_14282fa70(Object_14282fa70* object, uint32_t index)
{
    return object->slots[index].id != 0xFFFF;
}
}   // namespace f4m_14282fa70

// @f4 0x14282fa90
namespace f4m_14282fa90 {
struct Object_14282fa90 {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Bit 35 of the flags at +0x108.
uint32_t FUN_14282fa90(Object_14282fa90* object)
{
    return (object->flags >> 35) & 1;
}
}   // namespace f4m_14282fa90

// @f4 0x14282faa0
namespace f4m_14282faa0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_14282faa0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14282faa0

// @f4 0x14282fab0
namespace f4m_14282fab0 {
struct Object_14282fab0 {
    char pad00[0x358];
    void* entries[1];  // 358
};
void FUN_1428808f0(void* entry, bool flag);

// Calls FUN_1428808f0 on entry index of the array at +0x358.
void FUN_14282fab0(Object_14282fab0* object, int32_t index, bool flag)
{
    FUN_1428808f0(object->entries[index], flag);
}
}   // namespace f4m_14282fab0

// @f4 0x14282fad0
namespace f4m_14282fad0 {
extern unsigned char DAT_146733409;

void FUN_14282fad0()
{
    DAT_146733409 = 1;
}
}   // namespace f4m_14282fad0

// @f4 0x14282fae0
namespace f4m_14282fae0 {
struct UnkObject {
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
    int unk60;
};

void FUN_14282fae0(UnkObject* self, int value) {
    self->unk60 = value;
}
}   // namespace f4m_14282fae0

// @f4 0x14282faf0
namespace f4m_14282faf0 {
struct UnkObject {
    uint64_t unk00;
    int unk08;
};

void FUN_14282faf0(UnkObject* self, int value) {
    self->unk08 = value;
}
}   // namespace f4m_14282faf0

// @f4 0x14282fb00
namespace f4m_14282fb00 {
extern "C" uint32_t _tls_index;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;
extern const __m128 DAT_143848810;
extern const __m128 DAT_143848820;
extern const __m128 DAT_143848830;
extern const void* const DAT_143084598[];

extern void FUN_141b10fd0(void* allocator) throw();
extern void FUN_141b10d00(void* arrayBase) throw();
extern void FUN_142830a60(void* renderer) throw();
extern void FUN_142825a00(void* material) throw();
extern void FUN_141b0f450(char* pool, uint32_t* initFlag) throw();
extern void* FUN_141b0efd0(char* pool, uint64_t size, uint32_t alignment, bool aligned) throw();

struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSDistantObjectInstanceRenderer {
public:
    BSDistantObjectInstanceRenderer();

    unsigned char ObjectTypes[0x18];
    uint32_t uiNextHandle;
    void* pPass;
    void* pMaterial;
    uint32_t uiGeomCount;
    float WorldOffset[3];
    __m128 WorldRotate[3];
    bool bEnabled;
};

// src: PC_PDB_2019 0x14282fb00
BSDistantObjectInstanceRenderer::BSDistantObjectInstanceRenderer()
{
    FUN_141b10fd0(this);
    FUN_141b10d00((uint8_t*)this + 0x10);

    uiNextHandle = 0;
    uiGeomCount = 0;
    WorldOffset[0] = DAT_145c08da0;
    WorldOffset[1] = DAT_145c08da4;
    WorldOffset[2] = DAT_145c08da8;
    WorldRotate[0] = DAT_143848810;
    WorldRotate[1] = DAT_143848820;
    WorldRotate[2] = DAT_143848830;
    bEnabled = true;

    ScopedMemoryContext context(0x54);

    FUN_142830a60(this);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* material = FUN_141b0efd0(DAT_1438cc980, 0xc0, 0, false);
    if (material) {
        FUN_142825a00(material);
        *(const void***)material = (const void **)(DAT_143084598);
    } else {
        material = nullptr;
    }

    pMaterial = material;
}
}   // namespace f4m_14282fb00

// @f4 0x14282fc30
namespace f4m_14282fc30 {
struct Resource;

struct Listener
{
    void** dispatch;
};

struct ResourceOwner
{
    void* dispatch;
    void* context;
    void* allocator;
    void* owner;
    Resource* resource;
    Listener* listener;
};

void FUN_14287d350(Resource* resource);
void FUN_14287d600(Resource* resource, size_t size);
void FUN_142830f50(ResourceOwner* owner);

void FUN_14282fc30(ResourceOwner* owner)
{
    const size_t resourceAllocationSize = 0x58;
    Resource* resource = owner->resource;
    if (resource)
    {
        FUN_14287d350(resource);
        FUN_14287d600(resource, resourceAllocationSize);
    }
    Listener* listener = owner->listener;
    if (listener)
    {
        typedef void (*Destroy)(Listener*, uint32_t);
        reinterpret_cast<Destroy>(listener->dispatch[0])(listener, 1);
    }
    FUN_142830f50(owner);
}
}   // namespace f4m_14282fc30

// @f4 0x14282fc90
namespace f4m_14282fc90 {
class BSDistantObjectInstanceRenderer;
class NiTexture;
class BSDistantObjectInstanceRenderer {
public:
    void SetTextures(NiTexture * apDiffuse, NiTexture * apNormal, NiTexture * apSpecular);
};

extern uint8_t * DAT_146541fa8;
extern uint8_t * DAT_146541ff8;
extern uint8_t * DAT_146542000;

inline uint32_t decref_17(int64_t v1, uint8_t * v2, uint8_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v2);
    if (count == 0) {
        (*(void (**)(uint8_t *, int64_t))(*(int64_t *)v3 + 8))(v3,v1);
    }
    return count;
}

// src: PC_PDB_2019 0x14282fc90
void BSDistantObjectInstanceRenderer::SetTextures(NiTexture * apDiffuse, NiTexture * apNormal, NiTexture * apSpecular)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apDiffuse;
    uint8_t * a2 = (uint8_t *)apNormal;
    uint8_t * a3 = (uint8_t *)apSpecular;
    int64_t v1;
    uint8_t *v2;
    uint8_t *v3;

    v2 = DAT_146542000;
    if (a1 != (uint8_t *)0x0) {
        v2 = a1;
    }
    v1 = *(int64_t *)(self + 0x28);
    v3 = *(uint8_t **)(v1 + 0x48);
    if (v3 != v2) {
        if (v2 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 8));
        }
        *(uint8_t **)(v1 + 0x48) = v2;
        if (v3 != (uint8_t *)0x0) {
            v2 = v3 + 8;
            decref_17(v1, v2, v3);
        }
    }
    v1 = *(int64_t *)(self + 0x28);
    v2 = *(uint8_t **)(v1 + 0x50);
    v3 = DAT_146541ff8;
    if (a2 != (uint8_t *)0x0) {
        v3 = a2;
    }
    if (v2 != v3) {
        if (v3 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v3 + 8));
        }
        *(uint8_t **)(v1 + 0x50) = v3;
        if (v2 != (uint8_t *)0x0) {
            v3 = v2 + 8;
            if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
                (*(void (**)(uint8_t *, int64_t))(*(int64_t *)v2 + 8))(v2,v1);
            }
        }
    }
    v1 = *(int64_t *)(self + 0x28);
    v2 = *(uint8_t **)(v1 + 0x60);
    v3 = DAT_146541fa8;
    if (a3 != (uint8_t *)0x0) {
        v3 = a3;
    }
    if (v2 != v3) {
        if (v3 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v3 + 8));
        }
        *(uint8_t **)(v1 + 0x60) = v3;
        if (v2 != (uint8_t *)0x0) {
            v3 = v2 + 8;
            if (_InterlockedDecrement((long *)&*(int *)v3) == 0) {
                (*(void (**)(uint8_t *, int64_t))(*(int64_t *)v2 + 8))(v2,v1);
            }
        }
    }
    return;
}
}   // namespace f4m_14282fc90
