// src/f4staging/f4blk_142880000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142885030
namespace f4m_142885030 {
extern void* DAT_1459d96a0;
extern void* DAT_146732ca0;
void FUN_14285ffa0(void*, void*);

void FUN_142885030()
{
    FUN_14285ffa0(DAT_1459d96a0, DAT_146732ca0);
    DAT_146732ca0 = 0;
}
}   // namespace f4m_142885030

// @f4 0x142885200
namespace f4m_142885200 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_142885200(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_142885200

// @f4 0x142885210
namespace f4m_142885210 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_142885210(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142885210

// @f4 0x1428852a0
namespace f4m_1428852a0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428852a0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428852a0

// @f4 0x1428852c0
namespace f4m_1428852c0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428852c0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428852c0

// @f4 0x1428852f0
namespace f4m_1428852f0 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void FUN_141b10740(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-48 handle for the object and value.
uint32_t FUN_1428852f0(Object* object, uint32_t value)
{
    Handle handle;
    FUN_141b10740(&handle, object, 48, value);
    return handle.value;
}
}   // namespace f4m_1428852f0

// @f4 0x142885320
namespace f4m_142885320 {
void FUN_141b10740(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x30-byte object, continuing from seed.
uint32_t FUN_142885320(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    FUN_141b10740(&result, object, 0x30, seed);
    return result;
}
}   // namespace f4m_142885320

// @f4 0x142885350
namespace f4m_142885350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142884770(void*, int);

void* FUN_142885350(void* apArg1, int apArg2)
{
    FUN_142884770(apArg1, apArg2);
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
}   // namespace f4m_142885350

// @f4 0x142885410
namespace f4m_142885410 {
extern "C" void FUN_142890c10(void* self, const char* name);
extern "C" void* DAT_1430996c8;
extern "C" void* DAT_143099738;
extern "C" void* DAT_146732ca8;

extern "C" void* FUN_142885410(void* self)
{
    FUN_142890c10(self, "Effect");
    *reinterpret_cast<void**>(self) = &DAT_1430996c8;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = 0;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = &DAT_143099738;
    DAT_146732ca8 = self;
    return self;
}
}   // namespace f4m_142885410

// @f4 0x142885490
namespace f4m_142885490 {
// BSEffectShader, virtual function slot 3: resets the render states a technique needs,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(DAT_1461ddc68, stateOffset);
}

struct BSEffectShader {
    void FUN_142885490(uint32_t technique);
};

void FUN_142892020(BSEffectShader* shader);

void BSEffectShader::FUN_142885490(uint32_t technique)
{
    if (technique & 0x1000) {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.View(3)) {
            state.DirtyViews() |= 8;
            state.Dirty() |= 1;
            state.View(3) = 0;
            state.ViewSlotSet() = 0;
        }
    }
    {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.AlphaToCoverage() != 1) {
            state.Dirty() |= 0x20;
            state.AlphaToCoverage() = 1;
        }
    }
    if (technique & 0x10000000)
        StateOf(DAT_146a8cb20).SetDepthMode(1);
    else if (technique & 0x40000000)
        StateOf(DAT_146a8cb20).SetDepthMode(1);
    if (technique & 0x8000000) {
        RenderStateBlock& state = StateOf(DAT_146a8cb20);
        if (state.StencilMode() != 0) {
            state.Dirty() |= 8;
            state.StencilMode() = 0;
        }
    }
    FUN_142892020(this);
}
}   // namespace f4m_142885490
