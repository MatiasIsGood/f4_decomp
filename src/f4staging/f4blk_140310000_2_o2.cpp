// src/f4staging/f4blk_140310000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>

// @f4 0x140312270
namespace f4m_140312270 {
// src: PC_PDB_2019 0x140312270
// Forwards fill-alpha envelope fields into AnimateValue with the min fade rate literal.

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESEffectShader {
public:
	float AnimateValue(
		float afCurrentValue,
		float afTimeDelta,
		float afTime,
		bool abFade,
		float afFadeIn,
		float afFadeOut,
		float afFullTime,
		float afFullValue,
		float afPersistentValue,
		float afMinFadeRate);

	float AnimateFillEffectAlpha(
		float afCurrentAlpha,
		float afTimeDelta,
		float afTime,
		bool abFade);

private:
	uint8_t _pad0[0x60];
	float fFillEffectFadeInTime;       // +0x60
	float fFillEffectFullTime;         // +0x64
	float fFillEffectFadeOutTime;      // +0x68
	float fFillEffectPersistentAlpha;  // +0x6c
	uint8_t _pad1[0x30];
	float fFillEffectFullAlpha;        // +0xa0
};

float TESEffectShader::AnimateFillEffectAlpha(
	float afCurrentAlpha,
	float afTimeDelta,
	float afTime,
	bool abFade)
{
	return AnimateValue(
		afCurrentAlpha,
		afTimeDelta,
		afTime,
		abFade,
		fFillEffectFadeInTime,
		fFillEffectFadeOutTime,
		fFillEffectFullTime,
		fFillEffectFullAlpha,
		fFillEffectPersistentAlpha,
		0.05f);
}
}   // namespace f4m_140312270

// @f4 0x1403122e0
namespace f4m_1403122e0 {
extern float DAT_1436e3118;

struct ObjectState_1403122e0 {
    uint8_t unk00[0x88];
    float unk88;
    float unk8c;
    float unk90;
    volatile float unk94;
    uint8_t unk98[0xc];
    float unka4;
    __forceinline ObjectState_1403122e0(const ObjectState_1403122e0& rhs_) { unk88 = rhs_.unk88; unk8c = rhs_.unk8c; unk90 = rhs_.unk90; unk94 = rhs_.unk94; unka4 = rhs_.unka4; memcpy(unk00, rhs_.unk00, sizeof(unk00)); memcpy(unk98, rhs_.unk98, sizeof(unk98)); }
    ObjectState_1403122e0() {}
};

void FUN_140312360(ObjectState_1403122e0* state, float f1, float f2, float f3,
                   uint8_t flag, float v1, float v2, float v3, float v4,
                   float v5, float v6);

void FUN_1403122e0(ObjectState_1403122e0* state, float f1, float f2, float f3, uint8_t flag)
{
    FUN_140312360(state, f1, f2, f3, flag,
                  state->unk88, state->unk90, state->unk8c, state->unka4,
                  state->unk94, DAT_1436e3118);
}
}   // namespace f4m_1403122e0

// @f4 0x140312450
namespace f4m_140312450 {
extern float DAT_1436e310c;
// src: reasoned — evaluates a sine wave from frequency and amplitude
// parameters.
float EvaluateObjectSineWave(const void *object, float phase) {
  const uint8_t *data = static_cast<const uint8_t *>(object);
  return sinf(DAT_1436e310c * phase *
              *reinterpret_cast<const float *>(data + 0x9C)) *
         *reinterpret_cast<const float *>(data + 0x98);
}
}   // namespace f4m_140312450

// @f4 0x140312490
namespace f4m_140312490 {
extern float DAT_1436e310c;
// src: reasoned — evaluates a sine wave from frequency and amplitude
// parameters.
float EvaluateSecondarySineWave(const void *object, float phase) {
  const uint8_t *data = static_cast<const uint8_t *>(object);
  return sinf(DAT_1436e310c * phase *
              *reinterpret_cast<const float *>(data + 0x74)) *
         *reinterpret_cast<const float *>(data + 0x70);
}
}   // namespace f4m_140312490

// @f4 0x1403124c0
namespace f4m_1403124c0 {
struct Bounds_1403124c0
{
    char pad00[0x60];
    float minX;      
    float minY;      
    float minZ;      
    char pad6c[0x1c];
    float maxX;      
    float maxY;      
    float maxZ;      
};

float FUN_1403124c0(const Bounds_1403124c0* bounds)
{
    float maxSum = bounds->maxY + bounds->maxX + bounds->maxZ;
    float minSum = bounds->minY + bounds->minX + bounds->minZ;
    if (maxSum > minSum)
        return maxSum;
    return minSum;
}
}   // namespace f4m_1403124c0

// @f4 0x140312500
namespace f4m_140312500 {
struct Bounds140312500 {
    uint8_t unk00[0x60];
    float x60;
    float y64;
    uint8_t unk68[0x20];
    float x88;
    float y8C;
};

// The larger of the two sums.
float FUN_140312500(Bounds140312500* bounds)
{
    float second = bounds->y8C + bounds->x88;
    float first = bounds->y64 + bounds->x60;
    return second > first ? second : first;
}
}   // namespace f4m_140312500

// @f4 0x140312530
namespace f4m_140312530 {
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    NiColorA() {}

    NiColorA(float afR, float afG, float afB, float afA)
        : r(afR), g(afG), b(afB), a(afA)
    {
    }

    NiColorA& operator*=(float afScalar)
    {
        r *= afScalar;
        g *= afScalar;
        b *= afScalar;
        a *= afScalar;
        return *this;
    }
};

// src: PC_PDB_2019 0x140312530
NiColorA CreateNiColorA(unsigned int auiPackedRGB)
{
    NiColorA color;
    color = NiColorA(
        static_cast<float>(static_cast<unsigned char>(auiPackedRGB)),
        static_cast<float>(static_cast<unsigned char>(static_cast<unsigned short>(auiPackedRGB) >> 8)),
        static_cast<float>(static_cast<unsigned char>(auiPackedRGB >> 16)),
        0.0f);
    color *= (1.0f / 255.0f);
    return color;
}
}   // namespace f4m_140312530

// @f4 0x1403125c0
namespace f4m_1403125c0 {
// src: PC_PDB_2019 0x1403125c0
unsigned int fn_1403125c0(int flag) {
    unsigned int res = 1;
    switch (flag) {
    case 1:
        res = 1;
        break;
    case 2:
        res = 2;
        break;
    case 4:
        res = 4;
        break;
    case 8:
        res = 8;
        break;
    case 16:
        res = 16;
        break;
    case 32:
        res = 32;
        break;
    case 64:
        res = 64;
        break;
    case 128:
        res = 128;
        break;
    default:
        break;
    }
    return res;
}
}   // namespace f4m_1403125c0

// @f4 0x1403126d0
namespace f4m_1403126d0 {
struct FUN_1403126d0_Object
{
    uint8_t unk00[0x08];
    void* func;
};

extern "C" uint8_t FUN_1403126d0(FUN_1403126d0_Object* rcx, void* rdx)
{
    if (rcx != nullptr)
    {
        void* func = rcx->func;
        if (func != nullptr)
        {
            typedef uint8_t (*FuncPtr)(void*);
            return ((FuncPtr)func)(rdx);
        }
    }

    return 0;
}
}   // namespace f4m_1403126d0

// @f4 0x1403126f0
namespace f4m_1403126f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1403126f0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1403126f0

// @f4 0x140312700
namespace f4m_140312700 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140312700(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140312700

// @f4 0x140312780
namespace f4m_140312780 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140312780(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140312780

// @f4 0x140312810
namespace f4m_140312810 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140312810(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140312810

// @f4 0x140312860
namespace f4m_140312860 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140312860(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140312860

// @f4 0x1403128e0
namespace f4m_1403128e0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1403128e0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403128e0

// @f4 0x140312900
namespace f4m_140312900 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140312900(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140312900

// @f4 0x140312d90
namespace f4m_140312d90 {
class TESForm;
class TESEffectShader;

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
ConcreteFormFactory<TESEffectShader, 88>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(88, this);
}
}   // namespace f4m_140312d90

// @f4 0x140312e10
namespace f4m_140312e10 {
class TESForm;
class TESEffectShader;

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
ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory()
{
    FUN_140151c30(88);
    FUN_140151af0(this);
}
}   // namespace f4m_140312e10

// @f4 0x140312ec8
namespace f4m_140312ec8 {
struct TESEffectShaderPrimaryBase_140312ec8 {
    virtual ~TESEffectShaderPrimaryBase_140312ec8();
    char pad[0x18];
};

struct TESEffectShaderSecondaryBase_140312ec8 {
    virtual ~TESEffectShaderSecondaryBase_140312ec8();
};

class TESEffectShader : public TESEffectShaderPrimaryBase_140312ec8, public TESEffectShaderSecondaryBase_140312ec8 {
public:
    // src: RTTI 0x140312ec8
    virtual ~TESEffectShader();
};


template <class T>
void InstantiateVtable_140312ec8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140312ec8<TESEffectShader>();
}   // namespace f4m_140312ec8

// @f4 0x140312ee0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140312ee0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESEffectShader;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESEffectShader, 88>* FUN_140312ee0(ConcreteFormFactory<TESEffectShader, 88>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140312ee0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140312f50
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140312f50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESEffectShader;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESEffectShader, 88>* FUN_140312f50(ConcreteFormFactory<TESEffectShader, 88>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140312f50
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140312fc0
namespace f4m_140312fc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140311170(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140312fc0(void* object, uint32_t flags)
{
    FUN_140311170(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140312fc0
