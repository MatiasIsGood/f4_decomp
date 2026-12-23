// src/f4staging/f4blk_142860000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142867750
namespace f4m_142867750 {
struct RenderPassState {
    unsigned int dirty;
    unsigned char renderBindings[0xa4];
    unsigned int depthMode;
    unsigned int stencilMode;
    unsigned int stencilState;
    unsigned int stencilReference;
    unsigned int rasterState;
    unsigned int cullMode;
    unsigned int depthBias;
    unsigned int rasterOptions;
    unsigned int blendMode;
    unsigned int blendOptions;
    unsigned int writeMode;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* DAT_146a8cb20;
extern RenderPassContext* DAT_1461ddc68;

inline RenderPassState& CurrentPassState()
{
    return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}

namespace BSGraphics {
class StructuredBuffer;
class IndexBuffer;
class ByteBuffer;
class Renderer {
public:
    void VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
    void PSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
    void VSSetBufferSR(unsigned int aSlot, ByteBuffer* apBuffer);
};
}
extern BSGraphics::Renderer DAT_1461e0900;
extern void FUN_141d0d9c0(BSGraphics::Renderer* self, unsigned int aSlot, BSGraphics::IndexBuffer* apBuffer);
extern void FUN_141d0da00(BSGraphics::Renderer* self, unsigned int aSlot, BSGraphics::IndexBuffer* apBuffer);

class BSShaderProperty {
public:
    unsigned char propertyData[0x30];
    unsigned __int64 Flags;
};

class BSRenderPass {
public:
    void* pCommandBuffer;
    void* pShader;
    BSShaderProperty* pShaderProperty;
    void* pGeometry;
    void* pInstanceData;
    unsigned char passState[0x24];
    unsigned char ucPassType;
};

class BSShader {
public:
    virtual ~BSShader();
    unsigned char shaderData[0x110];
};

class BSDFPrePassShader : public BSShader {
public:
    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
    virtual void RestoreGeometry(BSRenderPass* apCurrentPass);
};

// src: PC_PDB_2019 0x142867750
void BSDFPrePassShader::RestoreGeometry(BSRenderPass* apCurrentPass)
{
    if ((apCurrentPass->pShaderProperty->Flags & 0x2000000000000ull) > 0) {
        RenderPassState& state = CurrentPassState();
        if (state.blendMode != 0) {
            state.dirty |= 16;
            state.blendMode = 0;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.blendMode != 0) {
            state.dirty |= 16;
            state.blendMode = 0;
        }
    }
    if (apCurrentPass->ucPassType == 10) {
        RenderPassState& state = CurrentPassState();
        if (state.stencilMode != 0 || state.stencilReference != 255) {
            state.dirty |= 4;
            state.stencilMode = 0;
            state.stencilReference = 255;
        }
    }
    if ((apCurrentPass->pShaderProperty->Flags & 0x1000000000ull) > 0) {
        RenderPassState& state = CurrentPassState();
        if (state.cullMode != 1) {
            state.dirty |= 8;
            state.cullMode = 1;
        }
    }
    if (apCurrentPass->pInstanceData && (uiCurrentTechniqueID & 0x20)) {
        DAT_1461e0900.VSSetStructuredBufferSR(6, 0);
        DAT_1461e0900.VSSetStructuredBufferSR(5, 0);
        DAT_1461e0900.PSSetStructuredBufferSR(6, 0);
        DAT_1461e0900.PSSetStructuredBufferSR(5, 0);
    }
    if ((uiCurrentTechniqueID & (1u << 28)) && (uiCurrentTechniqueID & (1u << 27))) {
        FUN_141d0d9c0(&DAT_1461e0900, 4, 0);
        FUN_141d0da00(&DAT_1461e0900, 6, 0);
        DAT_1461e0900.VSSetBufferSR(7, 0);
        DAT_1461e0900.VSSetStructuredBufferSR(8, 0);
    }
}
}   // namespace f4m_142867750

// @f4 0x142867950
namespace f4m_142867950 {
void FUN_142867950(const void* shader, unsigned int flags, char* name, unsigned int capacity)
{
    strcpy_s(name, capacity, "PP");
    if (flags & (1u << 0))
        strcat_s(name, capacity, "Vc");
    if (flags & (1u << 1))
        strcat_s(name, capacity, "T");
    if (flags & (1u << 2))
        strcat_s(name, capacity, "Sk");
    if (flags & (1u << 3))
        strcat_s(name, capacity, "N");
    if (flags & (1u << 4))
        strcat_s(name, capacity, "BT");
    if (flags & (1u << 5))
        strcat_s(name, capacity, "L");
    if (flags & (1u << 6))
        strcat_s(name, capacity, "E");
    if (flags & (1u << 7))
        strcat_s(name, capacity, "G");
    if (flags & (1u << 8))
        strcat_s(name, capacity, "At");
    if (flags & (1u << 9))
        strcat_s(name, capacity, "Lodl");
    if (flags & (1u << 10))
        strcat_s(name, capacity, "Tree");
    if (flags & (1u << 11))
        strcat_s(name, capacity, "Lodi");
    if (flags & (1u << 12))
        strcat_s(name, capacity, "Clm");
    if (flags & (1u << 13))
        strcat_s(name, capacity, "Msn");
    if (flags & (1u << 14))
        strcat_s(name, capacity, "Glow");
    if (flags & (1u << 15))
        strcat_s(name, capacity, "Blnd");
    if (flags & (1u << 16))
        strcat_s(name, capacity, "Ms");
    if (flags & (1u << 17))
        strcat_s(name, capacity, "H");
    if (flags & (1u << 18))
        strcat_s(name, capacity, "St");
    if (flags & (1u << 19))
        strcat_s(name, capacity, "Th");
    if (flags & (1u << 20))
        strcat_s(name, capacity, "Tn");
    if (flags & (1u << 21))
        strcat_s(name, capacity, "D");
    if (flags & (1u << 22))
        strcat_s(name, capacity, "Dm");
    if (flags & (1u << 23))
        strcat_s(name, capacity, "Ps");
    if (flags & (1u << 24))
        strcat_s(name, capacity, "Aam");
    if (flags & (1u << 25))
        strcat_s(name, capacity, "Llodb");
    if (flags & (1u << 26))
        strcat_s(name, capacity, "Gr");
    if (flags & (1u << 27))
        strcat_s(name, capacity, "I");
    if (flags & (1u << 28))
        strcat_s(name, capacity, "C");
    if (flags & (1u << 29))
        strcat_s(name, capacity, "Cv");
    if (flags & (1u << 30))
        strcat_s(name, capacity, "Bt");
    if (flags & (1u << 31))
        strcat_s(name, capacity, "Face");
}
}   // namespace f4m_142867950

// @f4 0x142867cc0
namespace f4m_142867cc0 {
// FUN_142867cc0: stores the given 32-bit value in the global DAT_1438c9560.
// src: reasoned (name unknown)
extern uint32_t DAT_1438c9560;

void FUN_142867cc0(uint32_t a_value)
{
    DAT_1438c9560 = a_value;
}
}   // namespace f4m_142867cc0

// @f4 0x142867cd0
namespace f4m_142867cd0 {
class BSDFPrePassShader;

unsigned int FUN_142867cd0(const BSDFPrePassShader*)
{
    return 26u;
}
}   // namespace f4m_142867cd0

// @f4 0x142867ce0
namespace f4m_142867ce0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_142867ce0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142867ce0

// @f4 0x142867cf0
namespace f4m_142867cf0 {
struct BSResource_Entry;

struct BSResource_RHandleType
{
    unsigned int pEntry; // src: PDB 1.10.155
};

extern void *DAT_1458d0800;
extern void FUN_14010d0b0(void *streamer, BSResource_Entry *entry, unsigned int pEntry);

bool __fastcall FUN_142867cf0(  // src: PDB 1.10.155
    const BSResource_RHandleType *handle,
    BSResource_Entry **a2)
{
    BSResource_Entry *v2 = *a2;
    if (v2 != nullptr)
    {
        FUN_14010d0b0((void *)((uintptr_t)DAT_1458d0800 + 0x200), v2, handle->pEntry);
    }
    return false;
}
}   // namespace f4m_142867cf0

// @f4 0x142867d80
namespace f4m_142867d80 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142867d80(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142867d80

// @f4 0x142867da0
namespace f4m_142867da0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142867da0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142867da0

// @f4 0x142867ec0
namespace f4m_142867ec0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// BSDFPrePassShader (src: RTTI)
struct BSDFPrePassShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSDFPrePassShader@@6B@
extern const void* const DAT_143098328[];
// src: RTTI vtable ??_7BSDFPrePassShader@@6BBSReloadShaderI@@@
extern const void* const DAT_143098398[];
extern void* DAT_146723b88;
void FUN_142890d10(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSDFPrePassShader vtable)
BSDFPrePassShader* BSDFPrePassShader_ScalarDeletingDestructor(BSDFPrePassShader* object, uint32_t flags)
{
    object->vtable = DAT_143098328;
    object->vtableBSReloadShaderI = DAT_143098398;
    DAT_146723b88 = 0;
    FUN_142890d10(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142867ec0

// @f4 0x142867f40
namespace f4m_142867f40 {
class Type_146a8cb18;

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66(unsigned int, unsigned int, unsigned __int64);
};

extern __declspec(thread) Type_146a8cb18* DAT_146a8cb18;
void FUN_141d1ebb0();

void FUN_142867f40(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	FUN_141d1ebb0();
	DAT_146a8cb18->V66((unsigned int)auiArg2, 1, auiArg1);
}
}   // namespace f4m_142867f40

// @f4 0x142867f90
namespace f4m_142867f90 {
class Type_146a8cb18;

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62(unsigned int, unsigned int, unsigned __int64);
};

extern __declspec(thread) Type_146a8cb18* DAT_146a8cb18;
void FUN_141d1ebb0();

void FUN_142867f90(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	FUN_141d1ebb0();
	DAT_146a8cb18->V62((unsigned int)auiArg2, 1, auiArg1);
}
}   // namespace f4m_142867f90
