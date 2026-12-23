// src/f4staging/f4blk_1428c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428c6000
namespace f4m_1428c6000 {
extern unsigned char DAT_1467332a0[];

uint32_t FUN_1428c6000(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x50);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(reinterpret_cast<uintptr_t>(DAT_1467332a0) + (static_cast<uint64_t>(value1) * 4));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x58);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4 + (static_cast<uint64_t>(value2) * 4));
    *reinterpret_cast<uint32_t*>(arg2) = value5;
    return value5;
}
}   // namespace f4m_1428c6000

// @f4 0x1428c6030
namespace f4m_1428c6030 {
// src: PC_PDB_2019 0x1428c6030
class NiObject;

class BSEffectShaderPropertyFloatController
{
public:
    static NiObject* CreateObject();
};

namespace CreateNS_BSEffectShaderPropertyFloatController
{
    // src: PC_PDB_2019 0x1428c6030
    NiObject* Create()
    {
        return BSEffectShaderPropertyFloatController::CreateObject();
    }
}
}   // namespace f4m_1428c6030

// @f4 0x1428c6040
namespace f4m_1428c6040 {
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

void FUN_1428c6040(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	FUN_141ba6950(container);
}
}   // namespace f4m_1428c6040

// @f4 0x1428c6070
namespace f4m_1428c6070 {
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

void* FUN_1428c6070(void** self, uint32_t flags) {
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
}   // namespace f4m_1428c6070

// @f4 0x1428c60e0
namespace f4m_1428c60e0 {
extern void* DAT_1438cb230[];
struct Object_1428c60e0 {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb230.
void* FUN_1428c60e0(Object_1428c60e0* object)
{
    return DAT_1438cb230[object->kind];
}
}   // namespace f4m_1428c60e0

// @f4 0x1428c60f0
namespace f4m_1428c60f0 {
class NiRTTI;
class BSEffectShaderPropertyFloatController;
extern const NiRTTI DAT_1467332c8;

// src: RTTI identifies the receiver of FUN_1428c60f0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSEffectShaderPropertyFloatController_GetRTTI(const BSEffectShaderPropertyFloatController*)
{
    return &DAT_1467332c8;
}
}   // namespace f4m_1428c60f0

// @f4 0x1428c6100
namespace f4m_1428c6100 {
extern uint32_t DAT_1467332a0[];
struct Inner_1428c6100 {
    char pad00[0x58];
    uint32_t* base;  // 58
};
struct Object_1428c6100 {
    char pad00[0x38];
    Inner_1428c6100* inner;  // 38
    char pad40[0x10];
    uint32_t kind;           // 50
};

// The inner object's 32-bit element the table at 0x1467332a0 gives for the kind.
uint32_t* FUN_1428c6100(Object_1428c6100* object)
{
    uint32_t index = DAT_1467332a0[object->kind];
    return &object->inner->base[index];
}
}   // namespace f4m_1428c6100

// @f4 0x1428c6120
namespace f4m_1428c6120 {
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

int FUN_1428c6120(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1428c6120

// @f4 0x1428c6130
namespace f4m_1428c6130 {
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

void FUN_1428c6130(UnkObject* self, int value) {
    self->unk50 = value;
}
}   // namespace f4m_1428c6130

// @f4 0x1428c6140
namespace f4m_1428c6140 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(void* pool, int* initFlag) throw();
extern void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void FUN_141b0f2e0(void* pool, void* block, int flags) throw();
extern const void* const DAT_14309d268[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class BSEffectShaderPropertyColorController;
extern void FUN_141c56350(BSEffectShaderPropertyColorController* controller) throw();
extern void FUN_141c56140(BSEffectShaderPropertyColorController* source, BSEffectShaderPropertyColorController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSEffectShaderPropertyColorController {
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
    BSEffectShaderPropertyColorController()
    {
        FUN_141c56350(this);
        controlledVariable = 0;
        vtable = DAT_14309d268;
    }
    BSEffectShaderPropertyColorController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSEffectShaderPropertyColorController, NiObject clone)
BSEffectShaderPropertyColorController* BSEffectShaderPropertyColorController::CreateClone(void* cloning)
{
    ScopedMemoryContext context(0x3b);
    BSEffectShaderPropertyColorController* clone = new BSEffectShaderPropertyColorController;
    FUN_141c56140(this, clone, cloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace f4m_1428c6140

// @f4 0x1428c6220
namespace f4m_1428c6220 {
extern "C" {
    void FUN_141c56140(void* param);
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

void FUN_1428c6220(TargetObject* self, TargetObject* target) {
    FUN_141c56140(self);
    target->unk_field_50 = self->unk_field_50;
}
}   // namespace f4m_1428c6220

// @f4 0x1428c6250
namespace f4m_1428c6250 {
extern "C" void FUN_141c56150(void* self, void* arg);

// The output stream: a virtual write at vtable +0x28 and a byte counter at +0x08.
// src: reasoned name
struct OutputStream
{
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual uint64_t Write(void* data, uint32_t size);  // 0x28

    uint64_t m_uiOffset;  // 0x08
};

// The argument: the stream pointer sits at 0x398.  src: reasoned name
struct WriteArg
{
    uint8_t m_auGap00[0x398];
    OutputStream* m_pStream;  // 0x398
};

// The writer: the bytes at 0x50 are appended to the stream.  src: reasoned name
struct WrittenObject
{
    uint8_t m_auGap00[0x50];
    uint32_t m_uiField50;  // 0x50
};

// src: reasoned name — writes the object's 4-byte field to the argument's stream.
void FUN_1428c6250(WrittenObject* self, WriteArg* arg)
{
    FUN_141c56150(self, arg);

    OutputStream* stream = arg->m_pStream;
    stream->m_uiOffset += stream->Write(&self->m_uiField50, 4);
}
}   // namespace f4m_1428c6250

// @f4 0x1428c62a0
namespace f4m_1428c62a0 {
void FUN_141c56160();

void FUN_1428c62a0(void)
{
    FUN_141c56160();
    return;
}
}   // namespace f4m_1428c62a0

// @f4 0x1428c62b0
namespace f4m_1428c62b0 {
void FUN_141c56170();

void FUN_1428c62b0(void)
{
    FUN_141c56170();
    return;
}
}   // namespace f4m_1428c62b0

// @f4 0x1428c62c0
namespace f4m_1428c62c0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void FUN_1428c62c0(File* file);
};

void FUN_141c56180(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_1428c62c0(File* file)
{
    FUN_141c56180(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_1428c62c0

// @f4 0x1428c6310
namespace f4m_1428c6310 {
void FUN_141c56190();

void FUN_1428c6310(void)
{
    FUN_141c56190();
    return;
}
}   // namespace f4m_1428c6310

// @f4 0x1428c6320
namespace f4m_1428c6320 {
// BSEffectShaderPropertyColorController::CreateObject  // src: PDB 1.10.155
// Creates a color controller through the game's memory manager.

extern unsigned DAT_1467347b4;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;    // thread-local memory-manager marker  // src: PDB 1.10.155

extern const unsigned char DAT_14309d268[];     // BSEffectShaderPropertyColorController vftable  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];           // MemoryManager instance buffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;                  // MemoryManager init fence  // src: PDB 1.10.155

void FUN_141b0f450(unsigned char* buffer, unsigned* fence);              // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(unsigned char* buffer, unsigned size, unsigned alignment, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
void FUN_141c56350(void* object);                                        // NiPoint3InterpController constructor  // src: PDB 1.10.155

struct BSEffectShaderPropertyColorController // src: PDB 1.10.155
{
    const void* vftable;        // 0x00
    char pad[0x48];             // 0x08
    unsigned int uiType;        // 0x50
};

// Saves the thread-local memory-manager marker on construction.
struct Marker
{
    int saved;
    Marker() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x3b; }
};

void* FUN_1428c6320()
{
    Marker marker;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    BSEffectShaderPropertyColorController* object = (BSEffectShaderPropertyColorController*)FUN_141b0efd0(DAT_1438cc980, 0x58, 0, false);
    if (object != nullptr)
    {
        FUN_141c56350(object);
        object->uiType = 0;
        object->vftable = DAT_14309d268;
        DAT_146a8c9c0 = marker.saved;
        return object;
    }

    DAT_146a8c9c0 = marker.saved;
    return object;
}
}   // namespace f4m_1428c6320

// @f4 0x1428c63e0
namespace f4m_1428c63e0 {
// The constructor of BSEffectShaderPropertyColorController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c56350, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_1428c63e0 {
public:
    Base_1428c63e0() { FUN_141c56350(); }
    virtual ~Base_1428c63e0();

    void FUN_141c56350();  // the base part's constructor body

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
class BSEffectShaderPropertyColorController : public Base_1428c63e0 {
public:
    BSEffectShaderPropertyColorController();
    virtual ~BSEffectShaderPropertyColorController();

    uint32_t value;  // 50
};

BSEffectShaderPropertyColorController::BSEffectShaderPropertyColorController() : value(0)
{
}
}   // namespace f4m_1428c63e0

// @f4 0x1428c6410
namespace f4m_1428c6410 {
// src: RTTI (BSEffectShaderPropertyColorController, virtual slot 42 = Update).
// Samples the color interpolator, clamps negative channels to zero and writes
// the color to the effect material's base color or to the property at the
// variable's offset.

struct NiColor
{
    float r, g, b;
    NiColor() : r(0), g(0), b(0) {}
};

struct NiInterpolator;
struct BSEffectShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[42];
    bool (*Update)(NiInterpolator* self, float time, BSEffectShaderProperty* target, NiColor* value); // +0x150
    void* slots43[14];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSEffectShaderMaterial
{
    uint8_t pad0[0x48];
    float baseColorR;   // +0x48
    float baseColorG;   // +0x4c
    float baseColorB;   // +0x50
};

struct BSEffectShaderProperty
{
    void* vtbl;
    uint8_t pad8[0x50];
    BSEffectShaderMaterial* material;   // +0x58
};

struct NiUpdateData
{
    float time;
};

struct BSEffectShaderPropertyColorController
{
    void* vtbl;
    uint8_t pad8[8];
    uint16_t flags;             // +0x10
    uint8_t pad12[0x1e];
    float scaledTime;           // +0x30
    uint8_t pad34[4];
    BSEffectShaderProperty* target; // +0x38
    uint8_t pad40[8];
    NiInterpolator* interp;     // +0x48
    uint32_t variable;          // +0x50

    void Update(NiUpdateData& data);
};

extern float DAT_142e1cc08;
extern uint32_t DAT_1467332d8[];
bool FUN_141c25c70(BSEffectShaderPropertyColorController* self, float time);

void BSEffectShaderPropertyColorController::Update(NiUpdateData& data)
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
    if (!interp)
        return;
    NiColor color;
    if (interp->vtbl->Update(interp, scaledTime, target, &color))
    {
        if (!(color.r >= 0.0f))
            color.r = 0.0f;
        if (!(color.g >= 0.0f))
            color.g = 0.0f;
        if (!(color.b >= 0.0f))
            color.b = 0.0f;
        uint32_t var = variable;
        if (var == 0)
        {
            BSEffectShaderProperty* prop = target;
            prop->material->baseColorR = color.r;
            prop->material->baseColorG = color.g;
            prop->material->baseColorB = color.b;
        }
        else
        {
            uint32_t offset = DAT_1467332d8[var];
            *(NiColor*)((uint8_t*)target + offset) = color;
        }
    }
}
}   // namespace f4m_1428c6410

// @f4 0x1428c6560
namespace f4m_1428c6560 {
extern unsigned int DAT_1467332d8;

void FUN_1428c6560()
{
    DAT_1467332d8 = 0xffffffff;
}
}   // namespace f4m_1428c6560

// @f4 0x1428c6580
namespace f4m_1428c6580 {
struct TypeInfo { const char* name; const TypeInfo* base; };
extern TypeInfo DAT_1467218f8;
struct Object
{
    virtual void slot0();
    virtual void slot1();
    virtual TypeInfo* GetType();
};
struct Controller
{
    bool FUN_1428c6580(Object* target) const;
};
bool Controller::FUN_1428c6580(Object* target) const
{
    if (target)
    {
        const TypeInfo* type = target->GetType();
        if (type)
        {
            do
            {
                if (type == &DAT_1467218f8)
                    return true;
                type = type->base;
            } while (type);
        }
    }
    return false;
}
}   // namespace f4m_1428c6580

// @f4 0x1428c65d0
namespace f4m_1428c65d0 {
struct ShaderColor_1428c65d0 {
    float red;
    float green;
    float blue;
};

extern const uint32_t DAT_1467332d8[];

struct BSEffectShaderPropertyColorController {
    char unknown0[0x38];
    const unsigned char* property;
    char unknown1[0x10];
    uint32_t colorIndex;

    void FUN_1428c65d0(ShaderColor_1428c65d0& color) const;
};

void BSEffectShaderPropertyColorController::FUN_1428c65d0(ShaderColor_1428c65d0& color) const
{
    const uint32_t offset = DAT_1467332d8[colorIndex];
    const ShaderColor_1428c65d0& source = *reinterpret_cast<const ShaderColor_1428c65d0*>(property + offset);
    color.red = source.red;
    color.green = source.green;
    color.blue = source.blue;
}
}   // namespace f4m_1428c65d0

// @f4 0x1428c6600
namespace f4m_1428c6600 {
void FUN_1428c6320();

void FUN_1428c6600(void)
{
    FUN_1428c6320();
    return;
}
}   // namespace f4m_1428c6600

// @f4 0x1428c6610
namespace f4m_1428c6610 {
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

void FUN_1428c6610(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	FUN_141ba6950(container);
}
}   // namespace f4m_1428c6610

// @f4 0x1428c6640
namespace f4m_1428c6640 {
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

void* FUN_1428c6640(void** self, uint32_t flags) {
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
}   // namespace f4m_1428c6640

// @f4 0x1428c66b0
namespace f4m_1428c66b0 {
extern void* DAT_1438cb2c0[];
struct Object_1428c66b0 {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb2c0.
void* FUN_1428c66b0(Object_1428c66b0* object)
{
    return DAT_1438cb2c0[object->kind];
}
}   // namespace f4m_1428c66b0

// @f4 0x1428c66c0
namespace f4m_1428c66c0 {
class NiRTTI;
class BSEffectShaderPropertyColorController;
extern const NiRTTI DAT_1467332e0;

// src: RTTI identifies the receiver of FUN_1428c66c0. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSEffectShaderPropertyColorController_GetRTTI(const BSEffectShaderPropertyColorController*)
{
    return &DAT_1467332e0;
}
}   // namespace f4m_1428c66c0

// @f4 0x1428c66d0
namespace f4m_1428c66d0 {
extern uint32_t DAT_1467332d8[];
struct Object_1428c66d0 {
    char pad00[0x38];
    char* base;     // 38
    char pad40[0x10];
    uint32_t kind;  // 50
};

// base (+0x38) plus the offset the table at 0x1467332d8 gives for the kind (+0x50).
char* FUN_1428c66d0(Object_1428c66d0* object)
{
    return object->base + DAT_1467332d8[object->kind];
}
}   // namespace f4m_1428c66d0

// @f4 0x1428c66f0
namespace f4m_1428c66f0 {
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

int FUN_1428c66f0(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1428c66f0

// @f4 0x1428c6700
namespace f4m_1428c6700 {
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

void FUN_1428c6700(UnkObject* self, int value) {
    self->unk50 = value;
}
}   // namespace f4m_1428c6700

// @f4 0x1428c6710
namespace f4m_1428c6710 {
extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void* DAT_14309d478[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void FUN_141c565e0(void* mem);
void FUN_141c56410(void* self, void* prop, void* arg);
}

struct _1428c6710_Tls {
    uint32_t prev;
    _1428c6710_Tls(uint32_t v) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = v;
    }
    ~_1428c6710_Tls() {
        DAT_146a8c9c0 = prev;
    }
};

struct _1428c6710_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty_1428c6710(void* self, void* arg) {
    _1428c6710_Tls guard(0x3b);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _1428c6710_Obj* obj = (_1428c6710_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x50, 0, false);
    if (obj) {
        FUN_141c565e0(obj);
        obj->vtbl = DAT_14309d478;
    } else {
        obj = 0;
    }
    FUN_141c56410(self, obj, arg);
    return obj;
}
}   // namespace f4m_1428c6710

// @f4 0x1428c67f0
namespace f4m_1428c67f0 {
void FUN_141c56420();

void FUN_1428c67f0(void)
{
    FUN_141c56420();
    return;
}
}   // namespace f4m_1428c67f0

// @f4 0x1428c6800
namespace f4m_1428c6800 {
// src: PC_PDB_2019 0x1428c6800
class NiStream;

class NiFloatInterpController
{
public:
    virtual void SaveBinary(NiStream& arStream);
};

class BSNiAlphaPropertyTestRefController : public NiFloatInterpController
{
public:
    virtual void LinkObject(NiStream& arStream);
};

// src: PC_PDB_2019 0x1428c6800
void BSNiAlphaPropertyTestRefController::LinkObject(NiStream& arStream)
{
    NiFloatInterpController::SaveBinary(arStream);
}
}   // namespace f4m_1428c6800

// @f4 0x1428c6810
namespace f4m_1428c6810 {
void FUN_141c56440();

void FUN_1428c6810(void)
{
    FUN_141c56440();
    return;
}
}   // namespace f4m_1428c6810

// @f4 0x1428c6820
namespace f4m_1428c6820 {
void FUN_141c56450();

void FUN_1428c6820(void)
{
    FUN_141c56450();
    return;
}
}   // namespace f4m_1428c6820

// @f4 0x1428c6830
namespace f4m_1428c6830 {
void FUN_141c56460();

void FUN_1428c6830(void)
{
    FUN_141c56460();
    return;
}
}   // namespace f4m_1428c6830

// @f4 0x1428c6840
namespace f4m_1428c6840 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_14309d478[];
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141c565e0(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoTag_1428c6840 {
    uint32_t prev;
    AutoTag_1428c6840(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_1428c6840() {
        DAT_146a8c9c0 = prev;
    }
};

struct CreatedObj_1428c6840 {
    void* vtbl;
};

static inline void* GetMemMgr_1428c6840() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and initializes a BSNiAlphaPropertyTestRefController instance under TLS tag 0x3b.
// src: reasoned name
void* Create_BSNiAlphaPropertyTestRefController_1428c6840()
{
    AutoTag_1428c6840 guard(0x3b);
    CreatedObj_1428c6840* obj = (CreatedObj_1428c6840*)FUN_141b0efd0(GetMemMgr_1428c6840(), 0x50, 0, false);
    if (obj) {
        FUN_141c565e0(obj);
        obj->vtbl = DAT_14309d478;
        return obj;
    }
    return 0;
}
}   // namespace f4m_1428c6840

// @f4 0x1428c68f0
namespace f4m_1428c68f0 {
extern float DAT_142e1cc08;extern float DAT_142c75d78;struct Target{void* field0;void* field8;void* field10;void* field18;void* field20;unsigned short field28;unsigned char value;};struct Interpolator{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual bool Update(float,Target*,float&);virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual bool AlwaysUpdate();};struct Controller{void* vtable;void* field08;unsigned short flags;unsigned short field12;unsigned field14;void* field18;void* field20;void* field28;float time;unsigned field34;Target* target;void* field40;Interpolator* interpolator;bool FUN_141c25c70(float);void FUN_1428c68f0(float&);};void Controller::FUN_1428c68f0(float& input){bool b=(flags&0x20)!=0;if((unsigned char)b&1)time=DAT_142e1cc08;else if(FUN_141c25c70(input)){if(!interpolator || !interpolator->AlwaysUpdate())return;}if(interpolator){float value;if(interpolator->Update(time,target,value)){if(target){float limit=255.0f;if(value>limit)value=limit;else if(!(value>=0))value=0;target->value=(unsigned char)value;}}}}
}   // namespace f4m_1428c68f0

// @f4 0x1428c69a0
namespace f4m_1428c69a0 {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo DAT_145c0a0a0;
struct Object { virtual void slot0(); virtual void slot1(); virtual TypeInfo* getType(); };
struct Controller { bool FUN_1428c69a0(Object* object) const; };
// Checks the object's runtime type and its ancestors.
bool Controller::FUN_1428c69a0(Object* object) const {
 if(object) {
  TypeInfo* type=object->getType();
  if(type) { do { if(type==&DAT_145c0a0a0) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace f4m_1428c69a0

// @f4 0x1428c69f0
namespace f4m_1428c69f0 {
// Stand-in for the alpha property read by this controller.  src: RTTI / layout from the access at +0x2a
struct NiAlphaPropertyStub {
    uint8_t unk00[0x2a];
    uint8_t alpha;
};

// BSNiAlphaPropertyTestRefController, virtual function slot 64.  src: RTTI
class BSNiAlphaPropertyTestRefController {
    uint8_t unk00[0x38];
    NiAlphaPropertyStub* alphaProperty;
public:
    void FUN_1428c69f0(float* out);
};

void BSNiAlphaPropertyTestRefController::FUN_1428c69f0(float* out) {
    NiAlphaPropertyStub* prop = alphaProperty;
    if (prop) {
        *out = (float)prop->alpha;
    } else {
        *out = 0.0f;
    }
}
}   // namespace f4m_1428c69f0

// @f4 0x1428c6a20
namespace f4m_1428c6a20 {
void FUN_1428c6840();

void FUN_1428c6a20(void)
{
    FUN_1428c6840();
    return;
}
}   // namespace f4m_1428c6a20

// @f4 0x1428c6a30
namespace f4m_1428c6a30 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141c565e0(ConstructedObject* object);

extern const char DAT_14309d478;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1428c6a30(ConstructedObject* object)
{
    FUN_141c565e0(object);
    object->vtable = &DAT_14309d478;
    return object;
}
}   // namespace f4m_1428c6a30

// @f4 0x1428c6a60
namespace f4m_1428c6a60 {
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

void FUN_1428c6a60(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	FUN_141ba6950(container);
}
}   // namespace f4m_1428c6a60

// @f4 0x1428c6a90
namespace f4m_1428c6a90 {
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

void* FUN_1428c6a90(void** self, uint32_t flags) {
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
}   // namespace f4m_1428c6a90

// @f4 0x1428c6b00
namespace f4m_1428c6b00 {
class NiRTTI;
class BSNiAlphaPropertyTestRefController;
extern const NiRTTI DAT_1467332f0;

// src: RTTI identifies the receiver of FUN_1428c6b00. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSNiAlphaPropertyTestRefController_GetRTTI(const BSNiAlphaPropertyTestRefController*)
{
    return &DAT_1467332f0;
}
}   // namespace f4m_1428c6b00

// @f4 0x1428c6c10
namespace f4m_1428c6c10 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
	unsigned int u6c;
	unsigned int u70;
	unsigned int u74;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
	unsigned int u60;
	unsigned int u64;
	unsigned int u68;
	unsigned int u6c;
	unsigned int u70;
	unsigned int u74;
};

void FUN_141c64e00();

void FUN_1428c6c10(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	apArg1->u54 = apThis->u54;
	apArg1->u58 = apThis->u58;
	apArg1->u5c = apThis->u5c;
	apArg1->u60 = apThis->u60;
	apArg1->u64 = apThis->u64;
	apArg1->u68 = apThis->u68;
	apArg1->u6c = apThis->u6c;
	apArg1->u70 = apThis->u70;
	unsigned int v0 = apThis->u74;
	apArg1->u74 = v0;
}
}   // namespace f4m_1428c6c10

// @f4 0x1428c6cb0
namespace f4m_1428c6cb0 {
// BSPSysSimpleColorModifier::LoadBinary  // src: RTTI (owner class, virtual slot 27) and the NiObject stream layout
// Reads six floats and three colours after the base modifier data.

struct NiBinaryStream
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual size_t DoRead(void* buffer, size_t bytes);
    size_t absolutePos;
};

struct NiStream
{
    char pad000[0x398];
    NiBinaryStream* istr;
};

struct NiColorA
{
    float r, g, b, a;
};

struct BSPSysSimpleColorModifier
{
    char pad00[0x30];
    NiColorA colors[3];
    float fadeInPercent;
    float fadeOutPercent;
    float color1EndPercent;
    float color1StartPercent;
    float color2EndPercent;
    float color2StartPercent;
};

void FUN_141c64e40(BSPSysSimpleColorModifier* self, NiStream* stream);
void FUN_141ba9bc0(NiColorA* color, NiStream* stream);

inline void StreamRead(NiStream* stream, float* value)
{
    NiBinaryStream* s = stream->istr;
    s->absolutePos += s->DoRead(value, 4);
}

void FUN_1428c6cb0(BSPSysSimpleColorModifier* self, NiStream* stream)
{
    FUN_141c64e40(self, stream);
    StreamRead(stream, &self->fadeInPercent);
    StreamRead(stream, &self->fadeOutPercent);
    StreamRead(stream, &self->color1EndPercent);
    StreamRead(stream, &self->color1StartPercent);
    StreamRead(stream, &self->color2EndPercent);
    StreamRead(stream, &self->color2StartPercent);
    FUN_141ba9bc0(&self->colors[0], stream);
    FUN_141ba9bc0(&self->colors[1], stream);
    FUN_141ba9bc0(&self->colors[2], stream);
}
}   // namespace f4m_1428c6cb0

// @f4 0x1428c6dc0
namespace f4m_1428c6dc0 {
void FUN_141c64ee0();

void FUN_1428c6dc0(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_1428c6dc0

// @f4 0x1428c6dd0
namespace f4m_1428c6dd0 {
void FUN_141c64f10();

void FUN_1428c6dd0(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_1428c6dd0

// @f4 0x1428c6de0
namespace f4m_1428c6de0 {
struct NiBinaryStream
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t position; // 08

    void Write(const void* buffer, uint64_t bytes) { position += DoWrite(buffer, bytes); }
};

struct NiStream
{
    char pad000[0x398];
    NiBinaryStream* input;  // 398
    NiBinaryStream* output; // 3A0
};

struct NiColorA
{
    float r, g, b, a;
};

void FUN_141c64f60(void* modifier, NiStream* stream);
void FUN_141ba9c70(NiColorA* color, NiStream* stream);

struct BSPSysSimpleColorModifier
{
    char pad00[0x30];
    NiColorA colors[3];  // 30
    float fadeInPercent;   // 60
    float fadeOutPercent;  // 64
    float color1EndPercent;   // 68
    float color1StartPercent; // 6C
    float color2EndPercent;   // 70
    float color2StartPercent; // 74

    void SaveBinary(NiStream* stream);
};

// src: RTTI BSPSysSimpleColorModifier, virtual slot 30 (stream save)
void BSPSysSimpleColorModifier::SaveBinary(NiStream* stream)
{
    FUN_141c64f60(this, stream);
    stream->output->Write(&fadeInPercent, 4);
    stream->output->Write(&fadeOutPercent, 4);
    stream->output->Write(&color1EndPercent, 4);
    stream->output->Write(&color1StartPercent, 4);
    stream->output->Write(&color2EndPercent, 4);
    stream->output->Write(&color2StartPercent, 4);
    FUN_141ba9c70(&colors[0], stream);
    FUN_141ba9c70(&colors[1], stream);
    FUN_141ba9c70(&colors[2], stream);
}
}   // namespace f4m_1428c6de0

// @f4 0x1428c6fb0
namespace f4m_1428c6fb0 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return (MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* manager, unsigned int* state);
};

struct Saved { unsigned int value; };

class NiObject;
class NiPSysModifier;

extern const void* const DAT_14309d6a8[];
void FUN_141c65180(NiPSysModifier* modifier);

class BSPSysSimpleColorModifier {
public:
    static NiObject* CreateObject();

    const void* const* vtable;
    uint64_t unk08, unk10, unk18, unk20, unk28;
    float kColor1[4];
    float kColor2[4];
    float kColor3[4];
    float fFadeInPct;
    float fFadeOutPct;
    float fColor1EndPct;
    float fColor2StartPct;
    float fColor2EndPct;
    float fColor3StartPct;
    bool bSetupSystem;
};

// src: PC_PDB_2019 0x1428c6fb0
NiObject* BSPSysSimpleColorModifier::CreateObject()
{
    Saved previous = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x3b;

    BSPSysSimpleColorModifier* obj = (BSPSysSimpleColorModifier*)MemoryManager::GetInstance()->Allocate(0x80, 0, false);
    if (obj) {
        FUN_141c65180((NiPSysModifier*)obj);
        obj->vtable = DAT_14309d6a8;
        obj->kColor1[0] = 0.0f;
        obj->kColor1[1] = 0.0f;
        obj->kColor1[2] = 0.0f;
        obj->kColor1[3] = 0.0f;
        obj->kColor2[0] = 0.0f;
        obj->kColor2[1] = 0.0f;
        obj->kColor2[2] = 0.0f;
        obj->kColor2[3] = 0.0f;
        obj->kColor3[0] = 0.0f;
        obj->kColor3[1] = 0.0f;
        obj->kColor3[2] = 0.0f;
        obj->kColor3[3] = 0.0f;
        obj->fFadeInPct = 0.0f;
        obj->fFadeOutPct = 0.0f;
        obj->fColor1EndPct = 0.0f;
        obj->fColor2StartPct = 0.0f;
        obj->fColor2EndPct = 0.0f;
        obj->fColor3StartPct = 0.0f;
        obj->bSetupSystem = false;
    }
    DAT_146a8c9c0 = previous.value;
    return (NiObject*)obj;
}
}   // namespace f4m_1428c6fb0
