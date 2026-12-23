// src/f4staging/f4blk_140390000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14039b240
namespace f4m_14039b240 {
struct Float2_14039b240
{
    float x;
    float y;
};

struct Self_14039b240
{
    uint8_t pad00[0x20];
    uint8_t b20;
    uint8_t pad21[3];
    float f24;
    uint8_t pad28[0xc0];
    uint8_t bE8;
    uint8_t padE9[3];
    Float2_14039b240 pair;
    uint8_t padF4[0xc];
    uint8_t b100;
    uint8_t b101;
    uint16_t pad102;
};

// addr: 0x14039b240
// src: reasoned; clears the state block and writes the default fields.
void FUN_14039b240(Self_14039b240* self)
{
    memset(&self->b20, 0, 0xfc);
    Float2_14039b240 half;
    half.x = 0.5f;
    half.y = 0.5f;
    self->b20 = 0;
    self->f24 = 1.0f;
    self->bE8 = 0;
    self->b100 = 0;
    self->b101 = 0;
    self->pair = half;
}
}   // namespace f4m_14039b240

// @f4 0x14039b2b0
namespace f4m_14039b2b0 {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    unsigned DecRefCount() {
        unsigned count = static_cast<unsigned>(_InterlockedDecrement(&refCount));
        if (count == 0) DeleteThis();
        return count;
    }
};
struct NiInterpolator : NiRefObject {};
struct NiFloatInterpolator : NiInterpolator {};
struct NiColorInterpolator : NiInterpolator {};

template<class T> struct InterpolatorRef {
    T* object;
    void reset() {
        T* old = object;
        if (old) {
            object = 0;
            old->DecRefCount();
        }
    }
};
struct ImageModifierFormBase {
    virtual ~ImageModifierFormBase();
    virtual unsigned GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(void*, void*);
    virtual void CopyComponent(void*);
    virtual void InitializeData();
    virtual void ClearData();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct TESImageSpaceModifier : ImageModifierFormBase {
    struct ModifierData {
        bool          animatable;
        float         duration;
        unsigned keySize[21][2];
        unsigned tintColorKeySize;
        unsigned blurKeySize;
        unsigned doubleKeySize;
        unsigned radialBlurStrengthKeySize;
        unsigned radialBlurRampupKeySize;
        unsigned radialBlurStartKeySize;
        bool          useTargetForRadialBlur;
        float         radialBlurCenter[2];
        unsigned depthOfFieldStrengthKeySize;
        unsigned depthOfFieldDistanceKeySize;
        unsigned depthOfFieldRangeKeySize;
        bool          useTargetForDepthOfField;
        signed char   depthOfFieldMode;
        unsigned radialBlurRampDownKeySize;
        unsigned radialBlurDownStartKeySize;
        unsigned fadeColorKeySize;
        unsigned motionBlurStrengthKeySize;
        unsigned depthOfFieldVignetteRadiusKeySize;
        unsigned depthOfFieldVignetteStrengthKeySize;
    } data;
    InterpolatorRef<NiFloatInterpolator> interpolator[21][2];
    InterpolatorRef<NiFloatInterpolator> blurInterpolator;
    InterpolatorRef<NiFloatInterpolator> doubleInterpolator;
    InterpolatorRef<NiColorInterpolator> tintColorInterpolator;
    InterpolatorRef<NiColorInterpolator> fadeColorInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurStrengthInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurRampupInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurStartInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurRampDownInterpolator;
    InterpolatorRef<NiFloatInterpolator> radialBlurDownStartInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldStrengthInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldDistanceInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldRangeInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldVignetteRadiusInterpolator;
    InterpolatorRef<NiFloatInterpolator> depthOfFieldVignetteStrengthInterpolator;
    InterpolatorRef<NiFloatInterpolator> motionBlurStrengthInterpolator;
    virtual void ClearData();
};
extern void FUN_140152220(ImageModifierFormBase*);

// src: RTTI TESImageSpaceModifier and TESForm virtual slot 8
void TESImageSpaceModifier::ClearData() {
    for (unsigned i = 0; i < 21; ++i) {
        for (unsigned j = 0; j < 2; ++j) interpolator[i][j].reset();
    }
    tintColorInterpolator.reset();
    fadeColorInterpolator.reset();
    blurInterpolator.reset();
    doubleInterpolator.reset();
    radialBlurStrengthInterpolator.reset();
    radialBlurRampupInterpolator.reset();
    radialBlurStartInterpolator.reset();
    radialBlurRampDownInterpolator.reset();
    radialBlurDownStartInterpolator.reset();
    depthOfFieldStrengthInterpolator.reset();
    depthOfFieldDistanceInterpolator.reset();
    depthOfFieldRangeInterpolator.reset();
    depthOfFieldVignetteRadiusInterpolator.reset();
    depthOfFieldVignetteStrengthInterpolator.reset();
    motionBlurStrengthInterpolator.reset();
    FUN_140152220(this);
}
}   // namespace f4m_14039b2b0

// @f4 0x14039b510
namespace f4m_14039b510 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct ObjectSlots
{
    void* vtable;
    void* owner;
    void* parent;
    void* context;
    void* allocator;
    void* slots[21];
    void* firstObject;
    void* lastObject;
    void* currentObject;
    void* source;
    uint32_t state;
    Vector3 origin;
    uint32_t flags;
    uint32_t count;
    void* activeObject;
    Vector3 direction;
};

void FUN_14039b510(ObjectSlots* object)
{
    for (size_t index = 0; index < sizeof(object->slots) / sizeof(object->slots[0]); ++index)
    {
        object->slots[index] = 0;
    }
    object->firstObject = 0;
    object->activeObject = 0;
    object->lastObject = 0;
    object->currentObject = 0;
    object->count = 0;
    object->origin.x = 0.0f;
    object->origin.y = 0.0f;
    object->origin.z = 0.0f;
    object->direction.y = 0.0f;
    object->direction.z = 0.0f;
    object->direction.x = 0.0f;
}
}   // namespace f4m_14039b510

// @f4 0x14039b5b0
namespace f4m_14039b5b0 {
// src: reasoned — invokes the virtual initialization hook and marks the object
// ready.
void InitializeAndMarkObjectReady(void *object) {
  typedef void (*Initialize)(void *);
  Initialize *methods = *static_cast<Initialize **>(object);
  methods[7](object);
  *(static_cast<uint8_t *>(object) + 0x20) = 1;
}
}   // namespace f4m_14039b5b0

// @f4 0x14039b5d0
namespace f4m_14039b5d0 {
extern bool DAT_1436e95e9;
extern void* DAT_1459d66f8;
extern void* DAT_1459d6738;

void* FUN_14039b5d0()
{
    if (DAT_1436e95e9)
    {
        void* value = DAT_1459d66f8;
        if (value == 0)
        {
            value = DAT_1459d6738;
            DAT_1459d66f8 = value;
        }
        return value;
    }

    DAT_1459d66f8 = 0;
    return 0;
}
}   // namespace f4m_14039b5d0

// @f4 0x14039b610
namespace f4m_14039b610 {
extern "C" {
    extern void* DAT_1459d6700;
    extern void* DAT_1459d6770;
}

void FUN_14039b610()
{
    void* result = DAT_1459d6700;

    if (result == nullptr)
    {
        result = DAT_1459d6770;
    }

    DAT_1459d6700 = result;
}
}   // namespace f4m_14039b610

// @f4 0x14039b630
namespace f4m_14039b630 {
uint64_t FUN_14006b2a0();
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern uint8_t DAT_1436e95f8;
extern uint64_t DAT_1459d6710;
extern unsigned char DAT_1436cfb18[];
extern unsigned char DAT_1436cb140[];

uint64_t FUN_14039b630()
{
    const uint8_t value1 = DAT_1436e95f8;
    const uint64_t value2 = DAT_1459d6710;
    if (value1 == 0) {
        return value2;
    }
    if (value2 != 0) {
        return value2;
    }
    const uint64_t callResult1 = FUN_14006b2a0();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xb48);
    const uint64_t callResult2 = FUN_142936c62(value4, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cfb18), 0);
    DAT_1459d6710 = callResult2;
    return callResult2;
}
}   // namespace f4m_14039b630

// @f4 0x14039b690
namespace f4m_14039b690 {
extern "C" void* FUN_14204beb0(void* self);
extern "C" bool FUN_141b42120(void* self, void* arg);
extern "C" void* DAT_1459d67a8;
extern "C" void* DAT_1459d6ad8;

extern "C" void* FUN_14039b690(void* self)
{
    void* r = FUN_14204beb0(self);
    bool b = FUN_141b42120(self, r);
    void* result = DAT_1459d67a8;
    if (b) {
        result = DAT_1459d6ad8;
    }
    return result;
}
}   // namespace f4m_14039b690

// @f4 0x14039bb40
namespace f4m_14039bb40 {
class TESForm;
class TESImageSpaceModifier;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESImageSpaceModifier, 93>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(93, this);
}
}   // namespace f4m_14039bb40

// @f4 0x14039bbf0
namespace f4m_14039bbf0 {
struct Base_FUN_141b94ee0
{
    virtual void slot0();
    virtual void slot1();
    long referenceCount;
    Base_FUN_141b94ee0() throw();
};
struct NiColorData : Base_FUN_141b94ee0
{
    unsigned int count;
    void* keys;
    int type;
    unsigned char typeByte;
    NiColorData() throw();
};
// src: RTTI vtable.
NiColorData::NiColorData() throw()
{
    count = 0;
    keys = 0;
    type = 0;
    typeByte = 0;
}
}   // namespace f4m_14039bbf0

// @f4 0x14039bc40
namespace f4m_14039bc40 {
extern void* DAT_142c85658[];
struct BaseData {
 void* vtable; long references;
 void FUN_141b94ee0();
};
struct Data : BaseData {
 int count; void* keys; int type; unsigned char typeByte;
 Data* FUN_14039bc40();
};
// Initializes the base and clears the key-data fields.
Data* Data::FUN_14039bc40() {
 FUN_141b94ee0(); vtable=DAT_142c85658;
 count=0; keys=0; type=0; typeByte=0; return this;
}
}   // namespace f4m_14039bc40

// @f4 0x14039bcb0
namespace f4m_14039bcb0 {
class TESForm;
class TESImageSpaceModifier;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESImageSpaceModifier, 93>::~ConcreteFormFactory()
{
    FUN_140151c30(93);
    FUN_140151af0(this);
}
}   // namespace f4m_14039bcb0

// @f4 0x14039bda0
namespace f4m_14039bda0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_14039bda0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14039bda0

// @f4 0x14039bde0
namespace f4m_14039bde0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_14039bde0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14039bde0

// @f4 0x14039be50
namespace f4m_14039be50 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14039be50 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14039be50(Owner_14039be50* p) { return p->value; }
}   // namespace f4m_14039be50

// @f4 0x14039be60
namespace f4m_14039be60 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14039be60 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14039be60(Owner_14039be60* p) { return p->value; }
}   // namespace f4m_14039be60

// @f4 0x14039be70
namespace f4m_14039be70 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14039be70 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14039be70(Owner_14039be70* p) { return p->value; }
}   // namespace f4m_14039be70

// @f4 0x14039be80
namespace f4m_14039be80 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14039be80 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14039be80(Owner_14039be80* p) { return p->value; }
}   // namespace f4m_14039be80

// @f4 0x14039be90
namespace f4m_14039be90 {
struct MemoryManager;
struct Element;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, uint32_t options);

inline void ReleaseAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, allocation, 0);
}

void* FUN_14039be90(Element* object, uint8_t deleteFlags)
{
    if (deleteFlags & 2)
    {
        uint32_t* arrayHeader = reinterpret_cast<uint32_t*>(object) - 1;
        if (deleteFlags & 1)
        {
            ReleaseAllocation(arrayHeader);
        }
        return arrayHeader;
    }
    if (deleteFlags & 1)
    {
        ReleaseAllocation(object);
    }
    return object;
}
}   // namespace f4m_14039be90

// @f4 0x14039bf20
namespace f4m_14039bf20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14039bf20(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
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
}   // namespace f4m_14039bf20

// @f4 0x14039bfb0
namespace f4m_14039bfb0 {
struct MemoryManager;
struct ImageSpaceModifierFactory
{
    const void* vtable;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* DAT_142c85b78[];

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(ImageSpaceModifierFactory* factory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

ImageSpaceModifierFactory* FUN_14039bfb0(ImageSpaceModifierFactory* factory, uint32_t flags)
{
    const uint8_t imageSpaceModifierType = 0x5d;
    factory->vtable = DAT_142c85b78;
    FUN_140151c30(imageSpaceModifierType);
    FUN_140151af0(factory);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_14039bfb0
