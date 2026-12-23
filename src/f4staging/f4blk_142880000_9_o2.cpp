// src/f4staging/f4blk_142880000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <DirectXMath.h>
#include "NiPoint3A.h"

// @f4 0x1428890b0
namespace f4m_1428890b0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7BSDistantTreeShaderProperty@@6B@ at DAT_143099868, the vtable this teardown installs).
extern const void* DAT_143099868;

// A BSDistantTreeShaderProperty: the shader-property base part (torn down by FUN_1427bb9d0) up to +0x78, then a
// reference-counted pointer of its own.
struct BSDistantTreeShaderProperty
{
	const void* m_vtable;  // 00
	uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;  // 08-3F
	uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;  // 40-77
	NiPointer<NiRefObject> m_object78;  // 78

	void* FUN_1428890b0();
	void* FUN_1427bb9d0();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0x78 to null (releasing what it
// held), the member's own release (now of null), then the base part's teardown.
void* BSDistantTreeShaderProperty::FUN_1428890b0()
{
	m_vtable = &DAT_143099868;
	NiRefObject* old = m_object78.m_object;
	if (old) {
		m_object78.m_object = 0;
		old->DecRefCount();
	}
	m_object78.Release();
	return FUN_1427bb9d0();
}
}   // namespace f4m_1428890b0

// @f4 0x142889120
namespace f4m_142889120 {
class BSDistantTreeShaderProperty;

unsigned int FUN_142889120(const BSDistantTreeShaderProperty*)
{
    return 2u;
}
}   // namespace f4m_142889120

// @f4 0x142889130
namespace f4m_142889130 {
class BSDistantTreeShaderProperty;

bool FUN_142889130(const BSDistantTreeShaderProperty*)
{
    return true;
}
}   // namespace f4m_142889130

// @f4 0x142889140
namespace f4m_142889140 {
struct BSRenderPass {
    uint8_t unk00[0x4c];
    uint8_t unk4C;
};

struct RenderPassList {
    BSRenderPass* head;

    BSRenderPass* FUN_1427bbb70(void* technique, void* property, void* geometry, uint32_t passEnum, bool flag,
                                void* lightA, void* lightB, void* lightC, void* lightD);
};

extern void* DAT_146732cc8;

struct BSDistantTreeShaderProperty {
    const void* const* vtable;
    uint8_t unk08[0x30];
    RenderPassList renderPasses;  // 38

    RenderPassList* FUN_1427bc2c0(void* geometry);
    RenderPassList* FUN_142889140(void* geometry, uint32_t renderMode);
};

// Builds the render pass list for the given render mode.
RenderPassList* BSDistantTreeShaderProperty::FUN_142889140(void* geometry, uint32_t renderMode)
{
    if (renderMode - 13 <= 4)
        return 0;
    if (renderMode - 22 <= 1)
        return FUN_1427bc2c0(geometry);
    if (renderPasses.head == 0)
        renderPasses.FUN_1427bbb70(DAT_146732cc8, this, geometry, 0, false, 0, 0, 0, 0)->unk4C = 8;
    return &renderPasses;
}
}   // namespace f4m_142889140

// @f4 0x1428891c0
namespace f4m_1428891c0 {
extern void* DAT_146732cc8;

extern void* FUN_14287d5b0(int size);
extern void* FUN_14287d2e0(void* object, void* data, void* owner, void* param, int a5, bool a6, void* a7);

class BSDistantTreeShaderProperty {
public:
    void* FUN_1428891c0(void* param);

    void* unk00; void* unk08; void* unk10; void* unk18;
    void* unk20; void* unk28; void* unk30; void* unk38;
    void* unk40; void* unk48; void* unk50; void* unk58;
    void* unk60; void* unk68; void* unk70; void* unk78;
    void* property;
};

void* BSDistantTreeShaderProperty::FUN_1428891c0(void* param)
{
    if (property == nullptr)
    {
        void* object = FUN_14287d5b0(0x58);
        property = object ? FUN_14287d2e0(object, DAT_146732cc8, this, param, 1, false, nullptr) : object;
    }
    return property;
}
}   // namespace f4m_1428891c0

// @f4 0x142889250
namespace f4m_142889250 {
struct TextureResource;

class TextureVisitor {
public:
    virtual void UnusedSlot0();
    virtual int Visit(TextureResource* texture);
};

struct BSDistantTreeShaderProperty {
    char reserved[0x78];
    TextureResource* textures[1];
};

void FUN_142889250(BSDistantTreeShaderProperty* property, TextureVisitor* visitor) {
    for (int index = 0; index < 1; ++index) {
        if (visitor->Visit(property->textures[index]) <= 0) {
            break;
        }
    }
}
}   // namespace f4m_142889250

// @f4 0x1428892a0
namespace f4m_1428892a0 {
extern const void* const DAT_143099868[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, void* object, int mode);
void FUN_1427bb9d0(void* object);

struct RefCountedHandle_1428892a0
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                                      
};

struct PropertyObject_1428892a0
{
    const void* const* vtable;                          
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
    uint64_t unk60;                                     
    uint64_t unk68;                                     
    uint64_t unk70;                                     
    RefCountedHandle_1428892a0* handle;                 
};

void* FUN_1428892a0(PropertyObject_1428892a0* object, uint32_t flags)
{
    object->vtable = DAT_143099868;

    RefCountedHandle_1428892a0* first = object->handle;
    if (first)
    {
        object->handle = 0;
        long count0 = _InterlockedDecrement(&first->refCount);
        if (count0 == 0)
            first->unk08();
    }

    RefCountedHandle_1428892a0* second = object->handle;
    if (second && _InterlockedDecrement(&second->refCount) == 0)
        second->unk08();

    FUN_1427bb9d0(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1428892a0

// @f4 0x142889340
namespace f4m_142889340 {
class BSDistantTreeShaderProperty;

void *FUN_142889340(const BSDistantTreeShaderProperty *property)
{
    return *reinterpret_cast<void *const *>(reinterpret_cast<const char *>(property) + 0x78);
}
}   // namespace f4m_142889340

// @f4 0x142889350
namespace f4m_142889350 {
class NiRTTI;
class BSDistantTreeShaderProperty;
extern const NiRTTI DAT_146732cb8;

// src: RTTI identifies the receiver of FUN_142889350. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSDistantTreeShaderProperty_GetRTTI(const BSDistantTreeShaderProperty*)
{
    return &DAT_146732cb8;
}
}   // namespace f4m_142889350

// @f4 0x142889360
namespace f4m_142889360 {
struct Object_142889360
{
    void* FUN_142889360(uint32_t index) const;

    uint8_t unk00[0x78];
    void* items[1]; // 0x78
};

// Returns the item at the index.
void* Object_142889360::FUN_142889360(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_142889360

// @f4 0x142889370
namespace f4m_142889370 {
// True for the values 22 and 23.
bool FUN_142889370(uint32_t value)
{
    return value - 22 <= 1;
}
}   // namespace f4m_142889370

// @f4 0x142889380
namespace f4m_142889380 {
extern "C" void FUN_142890c10(void* self, const char* name);
extern "C" void* DAT_143099aa8;
extern "C" void* DAT_143099b18;
extern "C" void* DAT_146732cc8;

struct BSDistantTreeShader_142889380 {
    void* vtable;
    void* unk08;
    void* vtable10;
    uint32_t unk18;
    uint8_t unk1c[0x100];
    uint32_t unk11c;
};

extern "C" BSDistantTreeShader_142889380* FUN_142889380(BSDistantTreeShader_142889380* self)
{
    FUN_142890c10(self, "DistantTree");
    self->unk11c = 0;
    self->vtable = &DAT_143099aa8;
    self->unk18 = 2;
    self->vtable10 = &DAT_143099b18;
    DAT_146732cc8 = self;
    return self;
}
}   // namespace f4m_142889380

// @f4 0x1428893e0
namespace f4m_1428893e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
};

extern unsigned __int64 DAT_146732cc8;
extern void* DAT_143099aa8[];
extern void* DAT_143099b18[];
void FUN_142891bf0();
void FUN_142890d10(Object*);

void FUN_1428893e0(Object* apThis)
{
	apThis->pVtable = DAT_143099aa8;
	apThis->pVtable10 = DAT_143099b18;
	DAT_146732cc8 = 0;
	FUN_142891bf0();
	FUN_142890d10(apThis);
}
}   // namespace f4m_1428893e0

// @f4 0x142889430
namespace f4m_142889430 {
void FUN_142892020();

void FUN_142889430(void)
{
    FUN_142892020();
    return;
}
}   // namespace f4m_142889430

// @f4 0x1428899a0
namespace f4m_1428899a0 {
class BSShader;
class BSShaderProperty;

// src: reasoned (NiAVObject world transform at 0x70: rotation rows, then translate with scale in w)
class BSGeometry {
public:
    uint8_t pad_0000[0x70];
    DirectX::XMVECTOR kWorldRotate[3];
    DirectX::XMVECTOR kWorldTranslateScale;
};

class BSRenderPass {
public:
    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
};

namespace BSGraphics {

enum ConstantGroupLevel {
    CONSTANT_GROUP_LEVEL_GEOMETRY = 2
};

class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
};

class VertexShader {
public:
    uint8_t pad_0000[0x58];
    uint8_t ucConstantOffsets[20];
};

struct RendererShadowState {
    uint8_t pad_0000[0x620];
    ID3D11Buffer* pVSConstantBuffers[3];
    uint8_t pad_0638[0x6b0 - 0x638];
    NiPoint3A kPosAdjust;
    uint8_t pad_06c0[0x7a0 - 0x6c0];
    DirectX::XMMATRIX kViewProj;
};

class Context {
public:
    ConstantGroup& GetConstantBuffer(VertexShader* apShader, ConstantGroupLevel aeLevel);

    uint8_t pad_0000[0x1b70];
    RendererShadowState kCurrentState;
};

void CheckCurrentThread();

extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;
extern __declspec(thread) Context* DAT_146a8cb20;
extern Context* DAT_1461ddc68;

class Renderer {
public:
    const NiPoint3A& QPosAdjust() const;
};

// @f4-second-body 0x141c95a70
inline const NiPoint3A& Renderer::QPosAdjust() const {
    Context* pContext = DAT_146a8cb20;
    RendererShadowState* pState = pContext ? &pContext->kCurrentState : &DAT_1461ddc68->kCurrentState;
    return pState->kPosAdjust;
}

} // namespace BSGraphics

extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::VertexShader* DAT_146732e10;
extern float DAT_146722200[];

class BSDistantTreeShader {
public:
    virtual void SetupGeometry(BSRenderPass* apCurrentPass);
};

// src: PC_PDB_2019 0x1428899a0
void BSDistantTreeShader::SetupGeometry(BSRenderPass* apCurrentPass) {
    using namespace DirectX;
    BSGeometry* pGeometry = apCurrentPass->pGeometry;

    XMMATRIX kobjmat;
    XMVECTOR kTranslateScale = pGeometry->kWorldTranslateScale;
    const NiPoint3A& kPosAdjust = DAT_1461e0900.QPosAdjust();
    XMVECTOR kScale = XMVectorSplatW(kTranslateScale);
    XMVECTOR kPos = XMVectorSubtract(kTranslateScale, _mm_load_ps(&kPosAdjust.x));
    kPos = XM_PERMUTE_PS(kPos, _MM_SHUFFLE(0, 2, 1, 3));
    kPos = _mm_move_ss(kPos, g_XMOne);
    kobjmat.r[1] = XMVectorMultiply(pGeometry->kWorldRotate[1], kScale);
    kobjmat.r[0] = XMVectorMultiply(pGeometry->kWorldRotate[0], kScale);
    kobjmat.r[3] = XM_PERMUTE_PS(kPos, _MM_SHUFFLE(0, 2, 1, 3));
    kobjmat.r[2] = XMVectorMultiply(pGeometry->kWorldRotate[2], kScale);

    BSGraphics::VertexShader* pShader = DAT_146732e10;
    BSGraphics::CheckCurrentThread();
    BSGraphics::ConstantGroup& kGroup = BSGraphics::DAT_146a8cb20->GetConstantBuffer(pShader, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
    if (kGroup.pBuffer) {
        D3D11_MAPPED_SUBRESOURCE kMapped;
        BSGraphics::DAT_146a8cb18->Map(kGroup.pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &kMapped);
        kGroup.pData = static_cast<float*>(kMapped.pData);
    }

    uint8_t ucOffset = DAT_146732e10->ucConstantOffsets[17];
    XMMATRIX* pDest = reinterpret_cast<XMMATRIX*>((ucOffset != 0xff) ? (kGroup.pData + ucOffset) : DAT_146722200);
    BSGraphics::Context* pContext = BSGraphics::DAT_146a8cb20;
    BSGraphics::RendererShadowState* pState = pContext ? &pContext->kCurrentState : &BSGraphics::DAT_1461ddc68->kCurrentState;
    *pDest = XMMatrixMultiplyTranspose(kobjmat, pState->kViewProj);

    BSGraphics::CheckCurrentThread();
    if (kGroup.pBuffer)
        BSGraphics::DAT_146a8cb18->Unmap(kGroup.pBuffer, 0);

    BSGraphics::CheckCurrentThread();
    pContext = BSGraphics::DAT_146a8cb20;
    BSGraphics::RendererShadowState* pCurrent = pContext ? &pContext->kCurrentState : &BSGraphics::DAT_1461ddc68->kCurrentState;
    if (kGroup.pBuffer != pCurrent->pVSConstantBuffers[BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY]) {
        BSGraphics::DAT_146a8cb18->VSSetConstantBuffers(BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY, 1, &kGroup.pBuffer);
        pCurrent->pVSConstantBuffers[BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY] = kGroup.pBuffer;
    }
}
}   // namespace f4m_1428899a0

// @f4 0x142889bb0
namespace f4m_142889bb0 {
class BSRenderPass;

class BSDistantTreeShader {
public:
    virtual void RestoreGeometry(BSRenderPass* currentPass);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDistantTreeShader::RestoreGeometry(BSRenderPass* currentPass)
{
}
}   // namespace f4m_142889bb0

// @f4 0x142889bc0
namespace f4m_142889bc0 {
void FUN_1400431d0(void* buffer, uint32_t size, const char* text);

// Writes the name of distant-tree pass index into the buffer.
void FUN_142889bc0(void* unused, uint32_t index, void* buffer, uint32_t size)
{
    switch (index) {
    case 0:
        FUN_1400431d0(buffer, size, "BSDistantTree");
        break;
    case 1:
        FUN_1400431d0(buffer, size, "BSDistantTreeDepth");
        break;
    }
}
}   // namespace f4m_142889bc0

// @f4 0x142889c00
namespace f4m_142889c00 {
// Returns argument 1 unchanged.
int FUN_142889c00(int value) { return value; }
}   // namespace f4m_142889c00

// @f4 0x142889c10
namespace f4m_142889c10 {
void FUN_142891bf0();

void FUN_142889c10(void)
{
    FUN_142891bf0();
    return;
}
}   // namespace f4m_142889c10

// @f4 0x142889c20
namespace f4m_142889c20 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_142889c20(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142889c20

// @f4 0x142889c30
namespace f4m_142889c30 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_142889c30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142889c30

// @f4 0x142889cc0
namespace f4m_142889cc0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142889cc0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142889cc0

// @f4 0x142889ce0
namespace f4m_142889ce0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142889ce0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142889ce0

// @f4 0x142889d10
namespace f4m_142889d10 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BSDistantTreeShader (src: RTTI)
struct BSDistantTreeShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSDistantTreeShader@@6B@
extern const void* const DAT_143099aa8[];
// src: RTTI vtable ??_7BSDistantTreeShader@@6BBSReloadShaderI@@@
extern const void* const DAT_143099b18[];
extern void* DAT_146732cc8;
void FUN_142891bf0(void* object);
void FUN_142890d10(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSDistantTreeShader vtable)
BSDistantTreeShader* BSDistantTreeShader_ScalarDeletingDestructor(BSDistantTreeShader* object, uint32_t flags)
{
    object->vtable = DAT_143099aa8;
    object->vtableBSReloadShaderI = DAT_143099b18;
    DAT_146732cc8 = 0;
    FUN_142891bf0(object);
    FUN_142890d10(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142889d10

// @f4 0x142889dc0
namespace f4m_142889dc0 {
// BSWaterShaderMaterial constructor (real name from the 1.10.155 program database).
// src: PDB 1.10.155

extern "C" {
extern const unsigned char DAT_143099b68[];
void FUN_14283ab50(void* self);
void FUN_141baac60(void* plane);
}

struct VftableWriter
{
    const unsigned char** slot;
    explicit VftableWriter(const unsigned char** s) : slot(s) { *slot = DAT_143099b68; }
};

struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

struct NiPlane
{
    float nx;
    float ny;
    float nz;
    float constant;
};

struct NiPointer
{
    void* m_pObject;
};

struct BSWaterShaderMaterial
{
    const unsigned char* vftable;   // 0x00
    unsigned char pad0[0x30];       // 0x08 .. 0x37
    NiPointer spStaticReflectionMap; // 0x38
    NiPointer spNormalMap01;         // 0x40
    NiPointer spNormalMap02;         // 0x48
    NiPointer spNormalMap03;         // 0x50
    NiColorA kShallowColor;          // 0x58
    NiColorA kDeepColor;             // 0x68
    NiColorA kReflectionColor;       // 0x78
    NiColorA kUnderwaterFogColor;    // 0x88
    NiColorA kLightSiltColor;        // 0x98
    NiColorA kDarkSiltColor;         // 0xa8
    NiColorA kVarAmounts;            // 0xb8
    NiColorA kWaterParams;           // 0xc8
    NiColorA kWaterParams2;          // 0xd8
    NiColorA kWaterParams3;          // 0xe8
    NiColorA kWaterParams4;          // 0xf8
    NiColorA kNormalsScroll1;        // 0x108
    NiColorA kNormalsScroll2;        // 0x118
    NiColorA kNormalsScale;          // 0x128
    NiColorA kNormalsAmplitude;      // 0x138
    NiPlane kReflectPlane;           // 0x148
    int uwTexOffsetX;                // 0x158
    int uwTexOffsetY;                // 0x15c
    bool bUpdateConstants;           // 0x160
    bool bUseDefaultReflectionTexture; // 0x161
    bool bUseSSR;                    // 0x162
};

BSWaterShaderMaterial* FUN_142889dc0(BSWaterShaderMaterial* self)
{
    FUN_14283ab50(self);
    NiPlane* plane = &self->kReflectPlane;
    VftableWriter writer(&self->vftable);
    (void)writer;

    self->kShallowColor.r = 0.0f; self->kShallowColor.g = 0.0f; self->kShallowColor.b = 0.0f; self->kShallowColor.a = 0.0f;
    self->kDeepColor.r = 0.0f; self->kDeepColor.g = 0.0f; self->kDeepColor.b = 0.0f; self->kDeepColor.a = 0.0f;
    self->kReflectionColor.r = 0.0f; self->kReflectionColor.g = 0.0f; self->kReflectionColor.b = 0.0f; self->kReflectionColor.a = 0.0f;
    self->kUnderwaterFogColor.r = 0.0f; self->kUnderwaterFogColor.g = 0.0f; self->kUnderwaterFogColor.b = 0.0f; self->kUnderwaterFogColor.a = 0.0f;
    self->kLightSiltColor.r = 0.0f; self->kLightSiltColor.g = 0.0f; self->kLightSiltColor.b = 0.0f; self->kLightSiltColor.a = 0.0f;
    self->kDarkSiltColor.r = 0.0f; self->kDarkSiltColor.g = 0.0f; self->kDarkSiltColor.b = 0.0f; self->kDarkSiltColor.a = 0.0f;
    self->kVarAmounts.r = 0.0f; self->kVarAmounts.g = 0.0f; self->kVarAmounts.b = 0.0f; self->kVarAmounts.a = 0.0f;
    self->kWaterParams.r = 0.0f; self->kWaterParams.g = 0.0f; self->kWaterParams.b = 0.0f; self->kWaterParams.a = 0.0f;
    self->kWaterParams2.r = 0.0f; self->kWaterParams2.g = 0.0f; self->kWaterParams2.b = 0.0f; self->kWaterParams2.a = 0.0f;
    self->kWaterParams3.r = 0.0f; self->kWaterParams3.g = 0.0f; self->kWaterParams3.b = 0.0f; self->kWaterParams3.a = 0.0f;
    self->kWaterParams4.r = 0.0f; self->kWaterParams4.g = 0.0f; self->kWaterParams4.b = 0.0f; self->kWaterParams4.a = 0.0f;
    self->kNormalsScroll1.r = 0.0f; self->kNormalsScroll1.g = 0.0f; self->kNormalsScroll1.b = 0.0f; self->kNormalsScroll1.a = 0.0f;
    self->kNormalsScroll2.r = 0.0f; self->kNormalsScroll2.g = 0.0f; self->kNormalsScroll2.b = 0.0f; self->kNormalsScroll2.a = 0.0f;
    self->spStaticReflectionMap.m_pObject = nullptr;
    self->spNormalMap01.m_pObject = nullptr;
    self->kNormalsScale.r = 0.0f; self->kNormalsScale.g = 0.0f; self->kNormalsScale.b = 0.0f; self->kNormalsScale.a = 0.0f;
    self->spNormalMap02.m_pObject = nullptr;
    self->kNormalsAmplitude.r = 0.0f; self->kNormalsAmplitude.g = 0.0f; self->kNormalsAmplitude.b = 0.0f; self->kNormalsAmplitude.a = 0.0f;
    self->spNormalMap03.m_pObject = nullptr;

    FUN_141baac60(plane);

    self->uwTexOffsetX = 0;
    self->uwTexOffsetY = 0;
    self->bUseDefaultReflectionTexture = false;
    self->bUseSSR = true;
    return self;
}
}   // namespace f4m_142889dc0

// @f4 0x142889ff0
namespace f4m_142889ff0 {
struct NiTexture {
    virtual ~NiTexture();
    virtual void DeleteThis();
    long references;

    void IncRefCount() { _InterlockedIncrement(&references); }
    void DecRefCount()
    {
        unsigned newRefCount = _InterlockedDecrement(&references);
        if (newRefCount == 0)
            DeleteThis();
    }
};
struct TexturePointer {
    NiTexture* texture;
    TexturePointer& operator=(const TexturePointer& other) {
        NiTexture* previous = texture;
        NiTexture* replacement = other.texture;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            texture = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
};
struct WaterColor {
    float r, g, b, a;
    WaterColor& operator=(const WaterColor& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }
};
struct BSShaderMaterial {
    unsigned char baseState[0x38];
};
extern void FUN_14283ad60(BSShaderMaterial*, const BSShaderMaterial*);
struct BSWaterShaderMaterial : BSShaderMaterial {
    TexturePointer textures[4];
    WaterColor shallow, deep, reflection, alternateShallow, refraction, specular;
    WaterColor surface, waveParameters[4], textureParameters[3], depthParameters, extraParameters;
    float parameters[2];
    unsigned char options[3];

    void CopyMembers(const BSShaderMaterial* other);
};

// src: RTTI BSWaterShaderMaterial and BSShaderMaterial virtual slot 2
void BSWaterShaderMaterial::CopyMembers(const BSShaderMaterial* other) {
    FUN_14283ad60(this, other);
    const BSWaterShaderMaterial* water = static_cast<const BSWaterShaderMaterial*>(other);
    shallow = water->shallow;
    deep = water->deep;
    reflection = water->reflection;
    alternateShallow = water->alternateShallow;
    refraction = water->refraction;
    specular = water->specular;
    surface = water->surface;
    waveParameters[0] = water->waveParameters[0];
    waveParameters[1] = water->waveParameters[1];
    waveParameters[2] = water->waveParameters[2];
    waveParameters[3] = water->waveParameters[3];
    textureParameters[0] = water->textureParameters[0];
    textureParameters[1] = water->textureParameters[1];
    textureParameters[2] = water->textureParameters[2];
    depthParameters = water->depthParameters;
    extraParameters = water->extraParameters;
    parameters[0] = water->parameters[0];
    parameters[1] = water->parameters[1];
    options[0] = water->options[0];
    options[1] = water->options[1];
    textures[0] = water->textures[0];
    textures[1] = water->textures[1];
    textures[2] = water->textures[2];
    textures[3] = water->textures[3];
    options[2] = water->options[2];
}
}   // namespace f4m_142889ff0
