// src/f4staging/f4blk_1428c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428c4290
namespace f4m_1428c4290 {
// Shader virtual function slot 3: render state setup for a technique,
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
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
    uint32_t& ModeC8() { return RenderField<uint32_t>(this, 0xc8); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void ClearView(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            View(slot) = 0;
        }
    }

    void SetBlendMode(uint32_t mode)
    {
        if (BlendMode() != mode) {
            Dirty() |= 4;
            BlendMode() = mode;
        }
    }

    void ClearViewAndSlot(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            Dirty() |= 1;
            View(slot) = 0;
            ViewSlotSet() = 0;
        }
    }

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

struct BSDFLightShader {
    uint32_t& Flags() { return RenderField<uint32_t>(this, 0x118); }
    void FUN_1428c4290();
};

void BSDFLightShader::FUN_1428c4290()
{
    if (!(Flags() & 0x100)) {
        StateOf(DAT_146a8cb20).ClearViewAndSlot(3);
        StateOf(DAT_146a8cb20).ClearViewAndSlot(4);
        StateOf(DAT_146a8cb20).ClearViewAndSlot(5);
        StateOf(DAT_146a8cb20).ClearView(8);
    }
}
}   // namespace f4m_1428c4290

// @f4 0x1428c43b0
namespace f4m_1428c43b0 {
int FUN_1428c43b0()
{
    return 0;
}
}   // namespace f4m_1428c43b0

// @f4 0x1428c43c0
namespace f4m_1428c43c0 {
extern const char DAT_14309c960[];
extern const char DAT_14309c96c[];
extern const char DAT_14309c970[];

int FormatTextBuffer(char* output, size_t size, const char* format, ...);

struct BSDFLightShader {
    void FUN_1428c43c0(uint32_t flags, char* output, uint32_t size) const;
};

void BSDFLightShader::FUN_1428c43c0(uint32_t flags, char* output, uint32_t size) const
{
    FormatTextBuffer(output, size, DAT_14309c960);
    if (flags & 1) {
        strcat_s(output, size, DAT_14309c96c);
    }
    if (flags & 4) {
        strcat_s(output, size, DAT_14309c970);
    }
}
}   // namespace f4m_1428c43c0

// @f4 0x1428c4450
namespace f4m_1428c4450 {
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
bool FUN_1428c4450(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1428c4450

// @f4 0x1428c44e0
namespace f4m_1428c44e0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428c44e0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428c44e0

// @f4 0x1428c4500
namespace f4m_1428c4500 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1428c4500(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428c4500

// @f4 0x1428c4590
namespace f4m_1428c4590 {
struct Matrix_1428c4590 {
    __m128 rows[4];
};
Matrix_1428c4590* FUN_140189d30(Matrix_1428c4590* result, const Matrix_1428c4590* a, const void* b);

// Replaces the matrix with FUN_140189d30's product of it and b.
Matrix_1428c4590* FUN_1428c4590(Matrix_1428c4590* matrix, const void* b)
{
    Matrix_1428c4590 product;
    *matrix = *FUN_140189d30(&product, matrix, b);
    return matrix;
}
}   // namespace f4m_1428c4590

// @f4 0x1428c45d0
namespace f4m_1428c45d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1428c0430(void*, int);

void* FUN_1428c45d0(void* apArg1, int apArg2)
{
    FUN_1428c0430(apArg1, apArg2);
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
}   // namespace f4m_1428c45d0

// @f4 0x1428c4710
namespace f4m_1428c4710 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(void* pool, int* initFlag) throw();
extern void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void FUN_141b0f2e0(void* pool, void* block, int flags) throw();
extern const void* const DAT_14309c9a8[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSLightingShaderPropertyFloatController;
extern void FUN_141c565e0(BSLightingShaderPropertyFloatController* controller) throw();
extern void FUN_141c56410(BSLightingShaderPropertyFloatController* source, BSLightingShaderPropertyFloatController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSLightingShaderPropertyFloatController {
public: // members
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, block, 0);
    }
    BSLightingShaderPropertyFloatController()
    {
        FUN_141c565e0(this);
        controlledVariable = 0;
        vtable = DAT_14309c9a8;
    }
    BSLightingShaderPropertyFloatController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSLightingShaderPropertyFloatController, NiObject clone)
BSLightingShaderPropertyFloatController* BSLightingShaderPropertyFloatController::CreateClone(void* cloning)
{
    ScopedMemoryContext context(0x3b);
    BSLightingShaderPropertyFloatController* clone = new BSLightingShaderPropertyFloatController;
    FUN_141c56410(this, clone, cloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace f4m_1428c4710

// @f4 0x1428c47f0
namespace f4m_1428c47f0 {
extern "C" {
    void FUN_141c56410(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint32_t unk_field_50;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42; 
};

void FUN_1428c47f0(TargetObject* self, TargetObject* target) {
    FUN_141c56410(self);
    target->unk_field_50 = self->unk_field_50;
}
}   // namespace f4m_1428c47f0

// @f4 0x1428c4820
namespace f4m_1428c4820 {
struct Source {
    uint8_t unknown000[0x50];
    uint8_t unknown050;
};

struct VirtualObjectBase {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(void* source, int count);
};

struct VirtualObject : VirtualObjectBase {
    uint64_t unknown008;
};

struct Container {
    uint8_t unknown000[0x398];
    VirtualObject* unknown398;
};

void FUN_141c56420(void* source, void* container);

void FUN_1428c4820(Source* source, Container* container)
{
    FUN_141c56420(source, container);
    VirtualObject* object = container->unknown398;
    object->unknown008 += object->unknown028(&source->unknown050, 4);
}
}   // namespace f4m_1428c4820

// @f4 0x1428c4870
namespace f4m_1428c4870 {
struct BSLightingShaderPropertyFloatController;
struct NiStream;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_141c56430(BSLightingShaderPropertyFloatController* controller, NiStream* stream) throw();

void FUN_1428c4870(BSLightingShaderPropertyFloatController* controller, NiStream* stream) {
    const unsigned int kShaderControllerContext = 0x1C;
    const unsigned int previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = kShaderControllerContext;
    FUN_141c56430(controller, stream);
    DAT_146a8c9c0 = previousContext;
}
}   // namespace f4m_1428c4870

// @f4 0x1428c48c0
namespace f4m_1428c48c0 {
void FUN_141c56440();

void FUN_1428c48c0(void)
{
    FUN_141c56440();
    return;
}
}   // namespace f4m_1428c48c0

// @f4 0x1428c48d0
namespace f4m_1428c48d0 {
struct AccumulatorBase {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* buffer, int count);
};

struct Accumulator : AccumulatorBase {
    uint64_t unknown008;
};

struct Source {
    uint8_t unknown000[0x50];
    uint8_t unknown050;
};

struct Holder {
    uint8_t unknown000[0x3a0];
    Accumulator* unknown3a0;
};

void FUN_141c56450(Source* object, Holder* holder);

void FUN_1428c48d0(Source* object, Holder* holder)
{
    FUN_141c56450(object, holder);
    Accumulator* accumulator = holder->unknown3a0;
    void* buffer = &object->unknown050;
    uint64_t amount = accumulator->unknown030(buffer, 4);
    accumulator->unknown008 += amount;
}
}   // namespace f4m_1428c48d0

// @f4 0x1428c4920
namespace f4m_1428c4920 {
void FUN_141c56460();

void FUN_1428c4920(void)
{
    FUN_141c56460();
    return;
}
}   // namespace f4m_1428c4920

// @f4 0x1428c4930
namespace f4m_1428c4930 {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The base part of the object; its constructor is the shared one.  src: reasoned name
struct ObjectBase141c565e0 {
    void** vtable;
    char unknown008[0x48];
};

void FUN_141c565e0(ObjectBase141c565e0* base) throw();

// src: RTTI BSLightingShaderPropertyFloatController
extern void* DAT_14309c9a8[];

// src: RTTI BSLightingShaderPropertyFloatController
struct BSLightingShaderPropertyFloatController : ObjectBase141c565e0 {
    BSLightingShaderPropertyFloatController()
    {
        FUN_141c565e0(this);
        vtable = DAT_14309c9a8;
        value = 0;
    }

    uint32_t value;
};

// Sets the thread's allocation context for a scope.  src: reasoned name
struct ContextScope {
    uint32_t saved;
    explicit ContextScope(uint32_t id) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
    ~ContextScope() { DAT_146a8c9c0 = saved; }
};

// Creates a BSLightingShaderPropertyFloatController with the thread context set to 0x3b.
BSLightingShaderPropertyFloatController* FUN_1428c4930()
{
    ContextScope scope(0x3b);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(BSLightingShaderPropertyFloatController), 0, false);
    if (memory)
        return new (memory) BSLightingShaderPropertyFloatController();
    return nullptr;
}
}   // namespace f4m_1428c4930

// @f4 0x1428c49f0
namespace f4m_1428c49f0 {
// The constructor of BSLightingShaderPropertyFloatController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c565e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_1428c49f0 {
public:
    Base_1428c49f0() { FUN_141c565e0(); }
    virtual ~Base_1428c49f0();

    void FUN_141c565e0();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
};

// src: RTTI
class BSLightingShaderPropertyFloatController : public Base_1428c49f0 {
public:
    BSLightingShaderPropertyFloatController();
    virtual ~BSLightingShaderPropertyFloatController();

    uint32_t value;  // 50
};

BSLightingShaderPropertyFloatController::BSLightingShaderPropertyFloatController() : value(0)
{
}
}   // namespace f4m_1428c49f0

// @f4 0x1428c4a20
namespace f4m_1428c4a20 {
// src: RTTI (BSLightingShaderPropertyFloatController, virtual slot 42 = Update).
// Samples the float interpolator and writes the value into the lighting shader
// material's float slot picked by the controlled variable. Some variables only
// apply to one material feature type.

struct NiInterpolator;
struct BSLightingShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[44];
    bool (*Update)(NiInterpolator* self, float time, BSLightingShaderProperty* target, float* value); // +0x160
    void* slots45[12];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSLightingShaderMaterial;

struct BSLightingShaderMaterialVtbl
{
    void* slots0[5];
    uint32_t (*GetFeature)(BSLightingShaderMaterial* self); // +0x28
};

struct BSLightingShaderMaterial
{
    BSLightingShaderMaterialVtbl* vtbl;
};

struct BSLightingShaderProperty
{
    void* vtbl;
    uint8_t pad8[0x50];
    BSLightingShaderMaterial* material;   // +0x58
    uint8_t pad60[0x68];
    float alpha;                          // +0xc8
};

struct NiUpdateData
{
    float time;
};

struct BSLightingShaderPropertyFloatController
{
    void* vtbl;
    uint8_t pad8[8];
    uint16_t flags;             // +0x10
    uint8_t pad12[0x1e];
    float scaledTime;           // +0x30
    uint8_t pad34[4];
    BSLightingShaderProperty* target; // +0x38
    uint8_t pad40[8];
    NiInterpolator* interp;     // +0x48
    uint32_t variable;          // +0x50

    void Update(NiUpdateData& data);
};

extern float DAT_142e1cc08;
extern uint32_t DAT_146721cc4;
extern uint32_t DAT_146721cc8;
extern uint32_t DAT_146733200[];
bool FUN_141c25c70(BSLightingShaderPropertyFloatController* self, float time);

void BSLightingShaderPropertyFloatController::Update(NiUpdateData& data)
{
    if ((bool)((flags >> 5) & 1))
    {
        scaledTime = DAT_142e1cc08;
    }
    else if (FUN_141c25c70(this, data.time))
    {
        if (!interp || !interp->vtbl->AlwaysUpdate(interp))
            return;
    }
    float value;
    if (interp && interp->vtbl->Update(interp, scaledTime, target, &value))
    {
        uint32_t var = variable;
        if (var == 11)
        {
            target->alpha = value;
            return;
        }
        size_t slot;
        if (var >= 20)
        {
            slot = (size_t)DAT_146733200[var] + (size_t)((DAT_146721cc8 ^ DAT_146721cc4) * 2);
        }
        else
        {
            uint32_t feature = target->material->vtbl->GetFeature(target->material);
            if (variable == 3 && feature != 7)
                return;
            if (variable - 4 <= 3 && feature != 11)
                return;
            if (variable == 8 && feature != 1)
                return;
            if (variable - 16 <= 3 && feature != 10)
                return;
            slot = DAT_146733200[variable];
        }
        ((float*)target->material)[slot] = value;
    }
}
}   // namespace f4m_1428c4a20

// @f4 0x1428c4b50
namespace f4m_1428c4b50 {
// Static table of field offsets, set up at start-up then turned from byte
// offsets into dword indices.
extern uint32_t DAT_146733200[24];

void FUN_1428c4b50()
{
    DAT_146733200[0] = 0x84;
    DAT_146733200[1] = 0xac;
    DAT_146733200[2] = 0xb0;
    DAT_146733200[3] = 0xcc;
    DAT_146733200[4] = 0xd8;
    DAT_146733200[5] = 0xdc;
    DAT_146733200[6] = 0xe0;
    DAT_146733200[7] = 0xe4;
    DAT_146733200[8] = 0xd0;
    DAT_146733200[9] = 0x88;
    DAT_146733200[10] = 0x8c;
    DAT_146733200[11] = 0xffffffff;
    DAT_146733200[12] = 0x80;
    DAT_146733200[13] = 0xffffffff;
    DAT_146733200[14] = 0xffffffff;
    DAT_146733200[15] = 0xffffffff;
    DAT_146733200[16] = 0xc0;
    DAT_146733200[17] = 0xc4;
    DAT_146733200[18] = 0xc8;
    DAT_146733200[19] = 0xcc;
    DAT_146733200[20] = 0xc;
    DAT_146733200[21] = 0x1c;
    DAT_146733200[22] = 0x10;
    DAT_146733200[23] = 0x20;
    uint32_t* p = DAT_146733200;
    for (size_t n = 24; n; --n)
        *p++ >>= 2;
}
}   // namespace f4m_1428c4b50

// @f4 0x1428c4c60
namespace f4m_1428c4c60 {
struct TypeInfo { const char* name; const TypeInfo* base; };
extern TypeInfo DAT_146721908;
struct Object
{
    virtual void slot0();
    virtual void slot1();
    virtual TypeInfo* GetType();
};
struct Controller
{
    bool FUN_1428c4c60(Object* target) const;
};
bool Controller::FUN_1428c4c60(Object* target) const
{
    if (target)
    {
        const TypeInfo* type = target->GetType();
        if (type)
        {
            do
            {
                if (type == &DAT_146721908)
                    return true;
                type = type->base;
            } while (type);
        }
    }
    return false;
}
}   // namespace f4m_1428c4c60

// @f4 0x1428c4cb0
namespace f4m_1428c4cb0 {
// Reads the value a lighting shader property's float controller drives: the controlled variable's float in the
// target property's material, found through the table of each variable's place there.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern uint32_t DAT_146733200[];   // the index of each controlled float variable among a lighting material's floats

// Private stand-ins until include/ has the types; target after CommonLibF4 NiTimeController.h, the controlled
// variable as the NIF format names it (NifTools nif.xml).
class BSShaderMaterial;

// src: RTTI (BSShaderProperty)
class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();

    unsigned char unknown008[0x50];
    BSShaderMaterial* material;
};

// src: RTTI (BSLightingShaderPropertyFloatController)
class BSLightingShaderPropertyFloatController
{
public:
    virtual ~BSLightingShaderPropertyFloatController();
    void FUN_1428c4cb0(float& value) const;

    unsigned char unknown008[0x30];
    BSShaderProperty* target;
    unsigned char unknown040[0x10];
    uint32_t controlledVariable;
};

void BSLightingShaderPropertyFloatController::FUN_1428c4cb0(float& value) const
{
    uint32_t index = DAT_146733200[controlledVariable];
    const float* floats = reinterpret_cast<const float*>(target->material);
    value = floats[index];
}
}   // namespace f4m_1428c4cb0

// @f4 0x1428c4ce0
namespace f4m_1428c4ce0 {
void FUN_1428c4930();

void FUN_1428c4ce0(void)
{
    FUN_1428c4930();
    return;
}
}   // namespace f4m_1428c4ce0

// @f4 0x1428c4cf0
namespace f4m_1428c4cf0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1428c4cf0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428c4cf0

// @f4 0x1428c4d00
namespace f4m_1428c4d00 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428c4d00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428c4d00

// @f4 0x1428c4d90
namespace f4m_1428c4d90 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1428c4d90(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428c4d90

// @f4 0x1428c4db0
namespace f4m_1428c4db0 {
struct ResourceRegistry;
struct ResourceEntry;

extern ResourceRegistry* DAT_1458d0800;
void FUN_1400ee6d0(ResourceRegistry*, ResourceEntry* const&);

bool FUN_1428c4db0(ResourceEntry* const& entry)
{
    FUN_1400ee6d0(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_1428c4db0

// @f4 0x1428c4de0
namespace f4m_1428c4de0 {
struct RefCounted
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct Container
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t unk_field_8;
	uint64_t unk_field_9;
	RefCounted* refCountedPtr;
};

extern "C" void FUN_141ba6950(void* param);

void FUN_1428c4de0(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	FUN_141ba6950(container);
}
}   // namespace f4m_1428c4de0

// @f4 0x1428c4e10
namespace f4m_1428c4e10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141ba6950(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1428c4e10(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[9]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    FUN_141ba6950(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1428c4e10

// @f4 0x1428c4e80
namespace f4m_1428c4e80 {
// The controller ID of a lighting shader property's float controller: the name of the variable it controls.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern const char* DAT_1438cb000[];   // the controller ID of each controlled float variable

// Private stand-in until include/ has the type; the field as the NIF format names it (NifTools nif.xml).
// src: RTTI (BSLightingShaderPropertyFloatController)
class BSLightingShaderPropertyFloatController
{
public:
    virtual ~BSLightingShaderPropertyFloatController();
    const char* FUN_1428c4e80();

    unsigned char unknown008[0x48];
    uint32_t controlledVariable;
};

const char* BSLightingShaderPropertyFloatController::FUN_1428c4e80()
{
    return DAT_1438cb000[controlledVariable];
}
}   // namespace f4m_1428c4e80

// @f4 0x1428c4e90
namespace f4m_1428c4e90 {
class NiRTTI;
class BSLightingShaderPropertyFloatController;
extern const NiRTTI DAT_146733260;

// src: RTTI identifies the receiver of FUN_1428c4e90. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSLightingShaderPropertyFloatController_GetRTTI(const BSLightingShaderPropertyFloatController*)
{
    return &DAT_146733260;
}
}   // namespace f4m_1428c4e90

// @f4 0x1428c4ea0
namespace f4m_1428c4ea0 {
// A block of float values; the values start at offset 0x58.
struct FloatBlock {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    float* values;
};

// The controller that names a block and a value type inside it.
struct FloatController {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    FloatBlock* target;
    void* unk40;
    void* unk48;
    uint32_t type;
};

extern uint32_t DAT_146733200[];

// The value of this controller's type inside its target's value block.
float* FUN_1428c4ea0(FloatController* self)
{
    return self->target->values + DAT_146733200[self->type];
}
}   // namespace f4m_1428c4ea0

// @f4 0x1428c4ec0
namespace f4m_1428c4ec0 {
// mov eax, dword ptr [rip -> DAT_146721cc8]. // src: reasoned name

extern "C" { extern int DAT_146721cc8; }

int FUN_1428c4ec0(void)
{
    return DAT_146721cc8;
}
}   // namespace f4m_1428c4ec0

// @f4 0x1428c4ed0
namespace f4m_1428c4ed0 {
struct Holder
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
};

// Returns the integer held at offset 0x50.
int FUN_1428c4ed0(Holder* self)
{
    return self->unk50;
}
}   // namespace f4m_1428c4ed0

// @f4 0x1428c4ee0
namespace f4m_1428c4ee0 {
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
    int unk50;
};

void FUN_1428c4ee0(UnkObject* self, int value) {
    self->unk50 = value;
}
}   // namespace f4m_1428c4ee0

// @f4 0x1428c4ef0
namespace f4m_1428c4ef0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(void* pool, int* initFlag) throw();
extern void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void FUN_141b0f2e0(void* pool, void* block, int flags) throw();
extern const void* const DAT_14309cbf8[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSLightingShaderPropertyUShortController;
extern void FUN_141c565e0(BSLightingShaderPropertyUShortController* controller) throw();
extern void FUN_141c56410(BSLightingShaderPropertyUShortController* source, BSLightingShaderPropertyUShortController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSLightingShaderPropertyUShortController {
public: // members
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, block, 0);
    }
    BSLightingShaderPropertyUShortController()
    {
        FUN_141c565e0(this);
        controlledVariable = 0;
        vtable = DAT_14309cbf8;
    }
    BSLightingShaderPropertyUShortController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSLightingShaderPropertyUShortController, NiObject clone)
BSLightingShaderPropertyUShortController* BSLightingShaderPropertyUShortController::CreateClone(void* cloning)
{
    ScopedMemoryContext context(0x3b);
    BSLightingShaderPropertyUShortController* clone = new BSLightingShaderPropertyUShortController;
    FUN_141c56410(this, clone, cloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace f4m_1428c4ef0

// @f4 0x1428c4fd0
namespace f4m_1428c4fd0 {
extern "C" {
    void FUN_141c56410(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint32_t unk_field_50;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42; 
};

void FUN_1428c4fd0(TargetObject* self, TargetObject* target) {
    FUN_141c56410(self);
    target->unk_field_50 = self->unk_field_50;
}
}   // namespace f4m_1428c4fd0
