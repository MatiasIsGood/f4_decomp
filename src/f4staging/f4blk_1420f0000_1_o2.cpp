// src/f4staging/f4blk_1420f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1420f1210
namespace f4m_1420f1210 {
enum GFxValueType : unsigned int
{
    kUndefined = 0,
    kUInt = 4,
    kDisplayObject = 10,
    kManagedBit = 0x40,
    kTypeMask = 0x8F,
};

struct GFxValue
{
    void* pObjectInterface;  // 0x00
    unsigned int Type;       // 0x08
    unsigned int pad0C;      // 0x0C
    union
    {
        unsigned int UValue;
        void* pData;
    } mValue;                // 0x10
    size_t dataAux;          // 0x18
};

extern "C" void FUN_1420d05e0(void* pObjectInterface, void* pData, const char* pName, const GFxValue* pValue, bool bIsDisplayObject);
extern "C" void FUN_1420b9c80(void* pObjectInterface, GFxValue* pValue, void* pData);

// BSGFxObject::SetMemberUInt  // src: PDB 1.10.155
void FUN_1420f1210(GFxValue* thisPtr, const char* apMemberName, unsigned int aValue)
{
    GFxValue newValue;
    newValue.mValue.UValue = aValue;
    void* pData = thisPtr->mValue.pData;
    void* pObjectInterface = thisPtr->pObjectInterface;
    unsigned int type = thisPtr->Type;
    newValue.pObjectInterface = nullptr;
    newValue.Type = kUInt;
    FUN_1420d05e0(pObjectInterface, pData, apMemberName, &newValue, (type & kTypeMask) == kDisplayObject);
    unsigned int newValueType = newValue.Type;
    if ((unsigned char)(newValueType >> 6) & 1)
        FUN_1420b9c80(newValue.pObjectInterface, &newValue, newValue.mValue.pData);
}
}   // namespace f4m_1420f1210

// @f4 0x1420f13a0
namespace f4m_1420f13a0 {
struct Inner_1420f13a0
{
    uint8_t unk00[0x8];
    void* value; // 0x08
};

struct Object_1420f13a0
{
    void* FUN_1420f13a0() const;

    Inner_1420f13a0* inner; // 0x00
};

// Returns the inner object's value.
void* Object_1420f13a0::FUN_1420f13a0() const
{
    return inner->value;
}
}   // namespace f4m_1420f13a0

// @f4 0x1420f1540
namespace f4m_1420f1540 {
extern "C" {
    void FUN_142101df0(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
};

TargetObject* FUN_1420f1540(TargetObject* self, void* param_rdx) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    FUN_142101df0(param_rdx, self);
    return self;
}
}   // namespace f4m_1420f1540

// @f4 0x1420f1570
namespace f4m_1420f1570 {
struct Movie;
struct Invocation
{
    const char* name;
    const void* arguments;
    uint32_t argumentCount;
};

struct MovieValue
{
    void* object;
    uint32_t type;

    MovieValue() : object(0), type(0)
    {
    }
};

const char* FUN_141b42900(const Invocation* invocation);
bool FUN_1420ff480(Movie* movie, MovieValue* result, const char* name,
                  const void* arguments, uint32_t argumentCount);

MovieValue* FUN_1420f1570(MovieValue* result, Movie* movie, const Invocation* invocation)
{
    result->MovieValue::MovieValue();
    FUN_1420ff480(movie, result, FUN_141b42900(invocation),
                  invocation->arguments, invocation->argumentCount);
    return result;
}
}   // namespace f4m_1420f1570

// @f4 0x1420f15d0
namespace f4m_1420f15d0 {
struct ObjectInterface;
struct MovieValue;
void FUN_1420b9c80(ObjectInterface* interface, MovieValue* value, void* object);

struct MovieValue
{
    ObjectInterface* interface;
    uint32_t type;
    union
    {
        int32_t signedNumber;
        uint32_t unsignedNumber;
        void* object;
    } data;
    void* auxiliaryData;

    explicit MovieValue(int32_t number) : interface(0), type(3)
    {
        data.signedNumber = number;
    }

    explicit MovieValue(uint32_t number) : interface(0), type(4)
    {
        data.unsignedNumber = number;
    }

    bool IsManaged() const { return (type >> 6) & 1; }

    void Clear()
    {
        if (IsManaged())
        {
            FUN_1420b9c80(interface, this, data.object);
            interface = 0;
        }
        type = 0;
    }
};

bool FUN_1420b1d20(ObjectInterface* interface, void* object,
    MovieValue* result, const char* name, const MovieValue* args,
    size_t count, bool displayObject);

void FUN_1420f15d0(MovieValue* receiver, const char* name, int32_t first, uint32_t second)
{
    MovieValue args[] = {MovieValue(first), MovieValue(second)};
    FUN_1420b1d20(receiver->interface, receiver->data.object, 0, name,
        args, 2, (receiver->type & 0x8f) == 10);

    MovieValue* cursor = args + 2;
    int32_t remaining = 1;
    do
    {
        (--cursor)->Clear();
    }
    while (--remaining >= 0);
}
}   // namespace f4m_1420f15d0

// @f4 0x1420f1690
namespace f4m_1420f1690 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1420f1690(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1420f1690

// @f4 0x1420f16b0
namespace f4m_1420f16b0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1420f16b0: construct the array allocator and base, then return it.
void* FUN_1420f16b0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1420f16b0

// @f4 0x1420f16d0
namespace f4m_1420f16d0 {
struct ApplyColorUpdateEvent;

template <class T>
class BSTEventSource;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
};

template <class T>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
};

struct ApplyColorUpdateEventSource {
    void* unk00;
    void* unk08;
    BSTEventSource<ApplyColorUpdateEvent> source;
};

extern ApplyColorUpdateEventSource* DAT_146577df0;

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject() throw();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
};

extern void FUN_141b10fc0(BSTArrayBase* apBase);
extern void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

struct ShaderFXObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~ShaderFXObjectArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};


class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget() throw();

    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    ShaderFXObjectArray shaderFXObjects;
};

// src: PC_PDB_2019 0x1420f16d0
BSGFxShaderFXTarget::~BSGFxShaderFXTarget() throw()
{
    if (DAT_146577df0)
        DAT_146577df0->source.UnregisterSink(this);

}
}   // namespace f4m_1420f16d0

// @f4 0x1420f1bf0
namespace f4m_1420f1bf0 {
template <class T> class BSTArray;
struct UIShaderFXInfo;
class BSGFxShaderFXTarget;

void FUN_1420f2360(BSGFxShaderFXTarget* target, BSTArray<UIShaderFXInfo>* colorFX);
void FUN_1420f2720(BSGFxShaderFXTarget* target, BSTArray<UIShaderFXInfo>* backgroundFX);

// A Scaleform display object that takes shader effects.  src: modding community (F4SE BSGFxShaderFXTarget)
class BSGFxShaderFXTarget {
public:
    void AppendShaderFXInfos(BSTArray<UIShaderFXInfo>* colorFX, BSTArray<UIShaderFXInfo>* backgroundFX);
};

// Adds this object's color effects and its background effects to the two lists.  src: modding community (F4SE 0.6.23)
void BSGFxShaderFXTarget::AppendShaderFXInfos(BSTArray<UIShaderFXInfo>* colorFX, BSTArray<UIShaderFXInfo>* backgroundFX)
{
    FUN_1420f2360(this, colorFX);
    FUN_1420f2720(this, backgroundFX);
}
}   // namespace f4m_1420f1bf0

// @f4 0x1420f1c20
namespace f4m_1420f1c20 {
extern const float DAT_142c48d60;
extern const float DAT_142c4b1a0;

struct Pair_1420f1c20
{
    float x, y;
    void Set(float t, float one) { x = t; y = one - t; }
};

struct Obj_1420f1c20;
void FUN_1420f2be0(Obj_1420f1c20* self) throw();

struct Obj_1420f1c20
{
    char pad00[0x58];
    Pair_1420f1c20 p1;  // 0x58
    Pair_1420f1c20 p2;  // 0x60
    char pad68[0x24];
    uint32_t flags;     // 0x8c
    char pad90[0x1c];
    int mode;           // 0xac

    void FUN_1420f1c20(int mode, float f);
};

void Obj_1420f1c20::FUN_1420f1c20(int m, float f)
{
    mode = m;
    FUN_1420f2be0(this);
    float one = DAT_142c48d60;
    float t = (one - f) * DAT_142c4b1a0;
    p1.Set(t, one);
    p2.Set(t, one);
    flags |= 1;
}
}   // namespace f4m_1420f1c20

// @f4 0x1420f1c90
namespace f4m_1420f1c90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    float m58; // +0x58
    float m5c; // +0x5c
    float m60; // +0x60
    float m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
    int m74; // +0x74
    uint8_t pad78[0x14];
    int m8c; // +0x8c
    uint8_t pad90[0x1c];
    int mac; // +0xac
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};


int FUN_1420f1c90(Object* apArg1, Object2* apArg2, float apArg3)
{
    apArg1->mac = 4;
    apArg1->m68 = apArg2->m0;
    apArg1->m6c = apArg2->m4;
    int value = apArg2->m8;
    apArg1->m74 = 0;
    apArg1->m70 = value;
    (&apArg1->m58)[0] = (1.0f - apArg3) * 0.5f;
    apArg1->m5c = 1.0f - ((1.0f - apArg3) * 0.5f);
    apArg1->m60 = (1.0f - apArg3) * 0.5f;
    (&apArg1->m64)[0] = 1.0f - ((1.0f - apArg3) * 0.5f);
    apArg1->m8c |= 1;
    return value;
}
}   // namespace f4m_1420f1c90

// @f4 0x1420f1cf0
namespace f4m_1420f1cf0 {
// Reasoned: sets flag 4 (0x8c); outside state 4 (0xac) also runs FUN_1420f2be0.
struct FUN_1420f1cf0_Object
{
    void FUN_1420f2be0();
    void FUN_1420f1cf0();

    uint8_t  unk00[0x8c];
    uint32_t flags; // 0x8c
    uint8_t  unk90[0x1c];
    int32_t  state; // 0xac
};

void FUN_1420f1cf0_Object::FUN_1420f1cf0()
{
    flags |= 4;
    if (state != 4)
        FUN_1420f2be0();
}
}   // namespace f4m_1420f1cf0

// @f4 0x1420f1d10
namespace f4m_1420f1d10 {
uint64_t FUN_1420f2be0();

void FUN_1420f1d10(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x8c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8c) | 1);
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0xac);
        if (!(value2 == 4)) {
            FUN_1420f2be0();
            return;
        }
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x8c) & 0xfffffffeu);
    return;
}
}   // namespace f4m_1420f1d10

// @f4 0x1420f1d40
namespace f4m_1420f1d40 {
// A position or direction.
struct Vector3
{
    float x;
    float y;
    float z;
};

extern const float DAT_142c48d60;

struct MotionController;

void FUN_1420f2c90(MotionController* controller, Vector3* target);
void FUN_1420f2990(MotionController* controller, const Vector3* target, float blend);

// Motion state holder.
struct MotionController
{
    uint8_t unk00[0xa8];
    uint32_t mode;  // 0xa8

    void FUN_1420f1d40(bool active);
};

// Switches between the active (5) and idle (2) modes, then re-applies the current target.
void MotionController::FUN_1420f1d40(bool active)
{
    mode = active ? 5 : 2;
    Vector3 target;
    FUN_1420f2c90(this, &target);
    FUN_1420f2990(this, &target, DAT_142c48d60);
}
}   // namespace f4m_1420f1d40

// @f4 0x1420f1d90
namespace f4m_1420f1d90 {
struct Object;
struct Localm28;

struct Object
{
	char pad00[0xa8];
	unsigned int ua8;
};

struct Localm28
{
	char pad00[0x10];
};

void FUN_1420f2c90(Object*, void*);
void FUN_1420f2990(Object*, void*, float);

void FUN_1420f1d90(Object* apThis, unsigned int auiArg1, float afArg2)
{
	Localm28 kLocalm28;
	apThis->ua8 = (unsigned int)auiArg1;
	FUN_1420f2c90(apThis, &kLocalm28);
	FUN_1420f2990(apThis, &kLocalm28, afArg2);
}
}   // namespace f4m_1420f1d90

// @f4 0x1420f1de0
namespace f4m_1420f1de0 {
struct Object
{
	char pad00[0xa8];
	unsigned int ua8;
};
void FUN_1420f2990(Object* apThis);

void FUN_1420f1de0(Object* apThis)
{
	apThis->ua8 = 7;
	FUN_1420f2990(apThis);
}
}   // namespace f4m_1420f1de0

// @f4 0x1420f1e00
namespace f4m_1420f1e00 {
extern float DAT_142c5b73c;

struct Color4f_1420f1e00 {
    float r;
    float g;
    float b;
    float a;
};

void FUN_1420f2990(void* target, Color4f_1420f1e00* color, float alpha);

struct ColorTarget_1420f1e00 {
    uint8_t unk00[0xa8];
    int mode;
};

void FUN_1420f1e00(ColorTarget_1420f1e00* target, uint8_t r, uint8_t g, uint8_t b, float alpha)
{
    float scale = DAT_142c5b73c;
    Color4f_1420f1e00 color;
    color.r = (float)r * scale;
    target->mode = 7;
    color.g = (float)g * scale;
    color.b = (float)b * scale;
    FUN_1420f2990(target, &color, alpha);
}
}   // namespace f4m_1420f1e00

// @f4 0x1420f1e70
namespace f4m_1420f1e70 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt8CMask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[35] |= 0x8;
    } else {
        fields[35] &= ~0x8;
    }
}
}   // namespace f4m_1420f1e70

// @f4 0x1420f1fd0
namespace f4m_1420f1fd0 {
class NiColor
{
public:
    NiColor() {}
    float r, g, b;
};

class BSTEventSource;
struct ShaderFXEvent;

class FXTargetBase
{
public:
    virtual ~FXTargetBase();
    char pad8[0x48];
};

class ShaderFXEventSink
{
public:
    virtual ~ShaderFXEventSink();
    virtual int ProcessEvent(const ShaderFXEvent& __formal, BSTEventSource* apSource);
};

class BSGFxShaderFXTarget : public FXTargetBase, public ShaderFXEventSink
{
public:
    virtual int ProcessEvent(const ShaderFXEvent& __formal, BSTEventSource* apSource);
    NiColor FUN_1420f2c90();
private:
    void EnableColorMultipliers(const NiColor& arColor, float afStrength);
    void ApplyBackgroundColorFromType();
public:
    char pad58[0x88 - 0x58];
    float fColorStrength;
    uint32_t uiFlags;
    char pad90[0xa8 - 0x90];
    uint32_t eColorType;
    uint32_t eBackgroundType;

    bool IsColorEnabled() const { return (uiFlags >> 1) & 1; }
};

// src: PC_PDB_2019 0x1420f1fd0
int BSGFxShaderFXTarget::ProcessEvent(const ShaderFXEvent&, BSTEventSource*)
{
    if (IsColorEnabled() && eColorType != 7)
        EnableColorMultipliers(FUN_1420f2c90(), fColorStrength);
    if ((uiFlags & 1) && eBackgroundType != 4)
        ApplyBackgroundColorFromType();
    return 0;
}
}   // namespace f4m_1420f1fd0
