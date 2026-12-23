// src/f4staging/f4blk_140390000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <float.h>

// @f4 0x140390020
namespace f4m_140390020 {
struct BSEffectShaderPropertyFloatController;  // BSEffectShaderPropertyFloatController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSEffectShaderPropertyFloatController*, BSTArrayHeapAllocator>
struct BSEffectShaderPropertyFloatControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140390020();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSEffectShaderPropertyFloatControllerPtrArray::FUN_140390020()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140390020

// @f4 0x140390060
namespace f4m_140390060 {
struct BSLightingShaderPropertyColorController;  // BSLightingShaderPropertyColorController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSLightingShaderPropertyColorController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyColorControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140390060();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSLightingShaderPropertyColorControllerPtrArray::FUN_140390060()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140390060

// @f4 0x1403900a0
namespace f4m_1403900a0 {
struct BSLightingShaderPropertyFloatController;  // BSLightingShaderPropertyFloatController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSLightingShaderPropertyFloatController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyFloatControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1403900a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSLightingShaderPropertyFloatControllerPtrArray::FUN_1403900a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1403900a0

// @f4 0x1403900e0
namespace f4m_1403900e0 {
struct BSLightingShaderPropertyUShortController;  // BSLightingShaderPropertyUShortController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSLightingShaderPropertyUShortController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyUShortControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1403900e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSLightingShaderPropertyUShortControllerPtrArray::FUN_1403900e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1403900e0

// @f4 0x140390120
namespace f4m_140390120 {
struct SETTING_VALUE;  // SETTING_VALUE
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>
struct SETTING_VALUEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140390120();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void SETTING_VALUEArray::FUN_140390120()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140390120

// @f4 0x140390160
namespace f4m_140390160 {
class TESForm;
class BGSShaderParticleGeometryData;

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
ConcreteFormFactory<BGSShaderParticleGeometryData, 59>::~ConcreteFormFactory()
{
    FUN_140151c30(59);
    FUN_140151af0(this);
}
}   // namespace f4m_140390160

// @f4 0x1403901f0
namespace f4m_1403901f0 {
struct BSShaderData;
struct Object2;

struct BSShaderData
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x17];
    unsigned char m70; // +0x70
    uint8_t pad71[0x57];
    void* mc8; // +0xc8
    uint8_t padd0[0x8];
    int md8; // +0xd8
    uint8_t paddc[0x4];
    void* me0; // +0xe0
    uint8_t pade8[0x8];
    int mf0; // +0xf0
    uint8_t padf4[0x4];
    void* mf8; // +0xf8
    uint8_t pad100[0x8];
    int m108; // +0x108
    uint8_t pad10c[0x4];
    void* m110; // +0x110
    uint8_t pad118[0x8];
    int m120; // +0x120
    uint8_t pad124[0x4];
    void* m128; // +0x128
    uint8_t pad130[0x8];
    int m138; // +0x138
    uint8_t pad13c[0x94];
    Object2* m1d0; // +0x1d0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);
void* FUN_141b41e60(void*);

void FUN_1403901f0(BSShaderData* apThis)
{
    if (apThis->m1d0 != 0)
    {
        Object2* value = apThis->m1d0;
        long count0 = _InterlockedDecrement((long*)&apThis->m1d0->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m128 != 0)
    {
        FUN_141b111f0(&apThis->m128);
        apThis->m138 = 0;
    }
    FUN_141b10fc0(&apThis->m138);
    FUN_141b11250(&apThis->m128);
    if (apThis->m110 != 0)
    {
        FUN_141b111f0(&apThis->m110);
        apThis->m120 = 0;
    }
    FUN_141b10fc0(&apThis->m120);
    FUN_141b11250(&apThis->m110);
    if (apThis->mf8 != 0)
    {
        FUN_141b111f0(&apThis->mf8);
        apThis->m108 = 0;
    }
    FUN_141b10fc0(&apThis->m108);
    FUN_141b11250(&apThis->mf8);
    if (apThis->me0 != 0)
    {
        FUN_141b111f0(&apThis->me0);
        apThis->mf0 = 0;
    }
    FUN_141b10fc0(&apThis->mf0);
    FUN_141b11250(&apThis->me0);
    if (apThis->mc8 != 0)
    {
        FUN_141b111f0(&apThis->mc8);
        apThis->md8 = 0;
    }
    FUN_141b10fc0(&apThis->md8);
    FUN_141b11250(&apThis->mc8);
    FUN_141b41e60(&apThis->m70);
    FUN_141b41e60(&apThis->m58);
}
}   // namespace f4m_1403901f0

// @f4 0x140390340
namespace f4m_140390340 {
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
RefCell42a* FUN_140390340(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140390340

// @f4 0x1403903d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403903d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSShaderParticleGeometryData;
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

ConcreteFormFactory<BGSShaderParticleGeometryData, 59>* FUN_1403903d0(ConcreteFormFactory<BGSShaderParticleGeometryData, 59>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSShaderParticleGeometryData, 59>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403903d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140390440
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140390440 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSShaderParticleGeometryData;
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

ConcreteFormFactory<BGSShaderParticleGeometryData, 59>* FUN_140390440(ConcreteFormFactory<BGSShaderParticleGeometryData, 59>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSShaderParticleGeometryData, 59>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140390440
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403904b0
namespace f4m_1403904b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14038e840(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1403904b0(void* object, uint32_t flags)
{
    FUN_14038e840(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403904b0

// @f4 0x140390510
namespace f4m_140390510 {
struct MemoryManager;
class BSParticleShaderCubeEmitter;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_14284a840(BSParticleShaderCubeEmitter* emitter);

class BSParticleShaderCubeEmitter
{
public:
    BSParticleShaderCubeEmitter* FUN_140390510(uint32_t destructionFlags);
};

BSParticleShaderCubeEmitter* BSParticleShaderCubeEmitter::FUN_140390510(uint32_t destructionFlags)
{
    FUN_14284a840(this);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140390510

// @f4 0x140390570
namespace f4m_140390570 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14284a840(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140390570(void* object, uint32_t flags)
{
    FUN_14284a840(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140390570

// @f4 0x1403905d0
namespace f4m_1403905d0 {
struct BSParticleShaderRainEmitter;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14284a840(BSParticleShaderRainEmitter* emitter);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

BSParticleShaderRainEmitter* FUN_1403905d0(BSParticleShaderRainEmitter* emitter, uint32_t deleteFlags)
{
    FUN_14284a840(emitter);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, emitter, false);
    }
    return emitter;
}
}   // namespace f4m_1403905d0

// @f4 0x140390630
namespace f4m_140390630 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14284a840(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140390630(void* object, uint32_t flags)
{
    FUN_14284a840(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140390630

// @f4 0x1403906a0
namespace f4m_1403906a0 {
struct BSEffectShaderPropertyColorController;  // BSEffectShaderPropertyColorController

// BSTArray<BSEffectShaderPropertyColorController*, BSTArrayHeapAllocator>
struct BSEffectShaderPropertyColorControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSEffectShaderPropertyColorControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403906a0

// @f4 0x1403906d0
namespace f4m_1403906d0 {
struct BSEffectShaderPropertyFloatController;  // BSEffectShaderPropertyFloatController

// BSTArray<BSEffectShaderPropertyFloatController*, BSTArrayHeapAllocator>
struct BSEffectShaderPropertyFloatControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSEffectShaderPropertyFloatControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1403906d0

// @f4 0x140390700
namespace f4m_140390700 {
struct BSLightingShaderPropertyColorController;  // BSLightingShaderPropertyColorController

// BSTArray<BSLightingShaderPropertyColorController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyColorControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLightingShaderPropertyColorControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140390700

// @f4 0x140390730
namespace f4m_140390730 {
struct BSLightingShaderPropertyFloatController;  // BSLightingShaderPropertyFloatController

// BSTArray<BSLightingShaderPropertyFloatController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyFloatControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLightingShaderPropertyFloatControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140390730

// @f4 0x140390760
namespace f4m_140390760 {
struct BSLightingShaderPropertyUShortController;  // BSLightingShaderPropertyUShortController

// BSTArray<BSLightingShaderPropertyUShortController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyUShortControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLightingShaderPropertyUShortControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140390760

// @f4 0x140390790
namespace f4m_140390790 {
struct SETTING_VALUE;  // SETTING_VALUE

// BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>
struct SETTING_VALUEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void SETTING_VALUEArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140390790

// @f4 0x1403907d0
namespace f4m_1403907d0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1403907d0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1403907d0() throw() {}
};

class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();
    const char* data;
};

void FUN_141b41ca0(BSFixedString_FUN_141b41e60* self) throw();

struct FixedStringDefault_1403907d0 : BSFixedString_FUN_141b41e60
{
    FixedStringDefault_1403907d0() throw() { FUN_141b41ca0(this); }
};

class Member_FUN_140169080
{
public:
    Member_FUN_140169080() throw();
    char pad[0x10];
};

// Stand-in for TESForm (src: RTTI); its constructor is FUN_140151e30.
class TESForm_FUN_140151e30
{
public:
    TESForm_FUN_140151e30() throw();
    virtual ~TESForm_FUN_140151e30();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void FUN_14038ebc0(void* self) throw();

// src: RTTI (class name)
class BGSShaderParticleGeometryData : public TESForm_FUN_140151e30
{
public:
    BGSShaderParticleGeometryData() throw()
    {
        formType = 0x3b;
        FUN_14038ebc0(this);
    }
    virtual ~BGSShaderParticleGeometryData();

    BSTArray_1403907d0<float> array;        // 0x20
    Member_FUN_140169080 member;            // 0x38
    FixedStringDefault_1403907d0 name;      // 0x48
};

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    virtual TESForm_FUN_140151e30* Create();
};

template <>
TESForm_FUN_140151e30* ConcreteFormFactory<BGSShaderParticleGeometryData, 0x3b>::Create()
{
    return new BGSShaderParticleGeometryData;
}
}   // namespace f4m_1403907d0

// @f4 0x1403908d0
namespace f4m_1403908d0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSShaderParticleGeometryData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSShaderParticleGeometryDataFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3b);
}
}   // namespace f4m_1403908d0

// @f4 0x1403908e0
namespace f4m_1403908e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1403908e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403908e0

// @f4 0x1403908f0
namespace f4m_1403908f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSShaderParticleGeometryData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSShaderParticleGeometryDataFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_1403908f0

// @f4 0x140390900
namespace f4m_140390900 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140390900(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140390900

// @f4 0x140390910
namespace f4m_140390910 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSShaderParticleGeometryData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSShaderParticleGeometryDataFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x58);
}
}   // namespace f4m_140390910

// @f4 0x140390920
namespace f4m_140390920 {
extern void FUN_140153d70(void* context, bool flag);
void FUN_140390920(void* context)
{
    FUN_140153d70(context, true);
}
}   // namespace f4m_140390920

// @f4 0x140390930
namespace f4m_140390930 {
// True for kinds 0 to 6 and for kind 11.
bool FUN_140390930(uint32_t kind)
{
    return kind <= 6 || kind == 11;
}
}   // namespace f4m_140390930

// @f4 0x140390940
namespace f4m_140390940 {
// Reasoned: whether a value is in 7..10.
bool FUN_140390940(int32_t value)
{
    bool result = false;
    if (value >= 7 && value <= 10)
        result = true;
    return result;
}
}   // namespace f4m_140390940

// @f4 0x140390960
namespace f4m_140390960 {
struct FUN_140390960_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: the value of entry i.
struct FUN_140390960_Table
{
    float FUN_140390960(uint32_t index) const;

    uint8_t              unk00[0x20];
    FUN_140390960_Entry* entries; // 0x20
};

float FUN_140390960_Table::FUN_140390960(uint32_t index) const
{
    return entries[index].value;
}
}   // namespace f4m_140390960

// @f4 0x140390970
namespace f4m_140390970 {
// src: REASONED reads the indexed field from the referenced array.
uint32_t ReadDwordInIndexedArrayAt20Stride8(const uint32_t* const* fields, uint32_t index) {
    return fields[4][static_cast<size_t>(index) * 2];
}
}   // namespace f4m_140390970

// @f4 0x140390980
namespace f4m_140390980 {
// src: reasoned — constant 0x1000
int FUN_140390980()
{
    return 0x1000;
}
}   // namespace f4m_140390980

// @f4 0x140390990
namespace f4m_140390990 {
float FUN_140390990(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xf60);
}
}   // namespace f4m_140390990

// @f4 0x1403909a0
namespace f4m_1403909a0 {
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
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void* FUN_1403909a0(UnkObject* self) {
    return self->unk70;
}
}   // namespace f4m_1403909a0

// @f4 0x1403909b0
namespace f4m_1403909b0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1403909b0(Obj* self) { return (Obj*)((char*)self + 0xf4c); }
}   // namespace f4m_1403909b0

// @f4 0x1403909c0
namespace f4m_1403909c0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1403909c0(Obj* self) { return (Obj*)((char*)self + 0xf1c); }
}   // namespace f4m_1403909c0

// @f4 0x1403909d0
namespace f4m_1403909d0 {
float FUN_1403909d0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xf58);
}
}   // namespace f4m_1403909d0

// @f4 0x1403909e0
namespace f4m_1403909e0 {
float FUN_1403909e0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xf5c);
}
}   // namespace f4m_1403909e0

// @f4 0x1403909f0
namespace f4m_1403909f0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1403909f0(Obj* self) { return (Obj*)((char*)self + 0xf40); }
}   // namespace f4m_1403909f0

// @f4 0x140390a00
namespace f4m_140390a00 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF10And4ToF14And8ToF18(uint32_t* dest, const uint32_t* src) {
    dest[964] = src[0];
    dest[965] = src[1];
    dest[966] = src[2];
}
}   // namespace f4m_140390a00

// @f4 0x140390a20
namespace f4m_140390a20 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF28And4ToF2CAnd8ToF30(uint32_t* dest, const uint32_t* src) {
    dest[970] = src[0];
    dest[971] = src[1];
    dest[972] = src[2];
}
}   // namespace f4m_140390a20

// @f4 0x140390a40
namespace f4m_140390a40 {
struct Entry {
  uint32_t value;
  uint32_t unk04;
};

void FUN_140390a40(void *object, uint32_t index, uint32_t value) {
  char *bytes = static_cast<char *>(object);
  Entry *entries = *reinterpret_cast<Entry **>(bytes + 0x20);
  entries[index].value = value;
}
}   // namespace f4m_140390a40

// @f4 0x140390a50
namespace f4m_140390a50 {
struct FUN_140390a50_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: sets the value of entry i.
struct FUN_140390a50_Table
{
    void FUN_140390a50(uint32_t index, float value);

    uint8_t              unk00[0x20];
    FUN_140390a50_Entry* entries; // 0x20
};

void FUN_140390a50_Table::FUN_140390a50(uint32_t index, float value)
{
    entries[index].value = value;
}
}   // namespace f4m_140390a50

// @f4 0x140390a80
namespace f4m_140390a80 {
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
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void FUN_140390a80(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace f4m_140390a80

// @f4 0x140390a90
namespace f4m_140390a90 {
void FUN_140390a90(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xf64) = value;
}
}   // namespace f4m_140390a90

// @f4 0x140390aa0
namespace f4m_140390aa0 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF34And4ToF38And8ToF3C(uint32_t* dest, const uint32_t* src) {
    dest[973] = src[0];
    dest[974] = src[1];
    dest[975] = src[2];
}
}   // namespace f4m_140390aa0

// @f4 0x140390ac0
namespace f4m_140390ac0 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF4CAnd4ToF50And8ToF54(uint32_t* dest, const uint32_t* src) {
    dest[979] = src[0];
    dest[980] = src[1];
    dest[981] = src[2];
}
}   // namespace f4m_140390ac0

// @f4 0x140390ae0
namespace f4m_140390ae0 {
// src: reasoned name
struct Triple {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct Object {
    char unknown000[0xf68];
    Triple slots[1];

    void FUN_140390ae0(uint32_t index, const Triple* value);
};

// Stores the value in the slot.
void Object::FUN_140390ae0(uint32_t index, const Triple* value)
{
    slots[index] = *value;
}
}   // namespace f4m_140390ae0

// @f4 0x140390b10
namespace f4m_140390b10 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF1CAnd4ToF20And8ToF24(uint32_t* dest, const uint32_t* src) {
    dest[967] = src[0];
    dest[968] = src[1];
    dest[969] = src[2];
}
}   // namespace f4m_140390b10

// @f4 0x140390b30
namespace f4m_140390b30 {
void FUN_140390b30(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xf58) = value;
}
}   // namespace f4m_140390b30

// @f4 0x140390b40
namespace f4m_140390b40 {
void FUN_140390b40(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xf5c) = value;
}
}   // namespace f4m_140390b40

// @f4 0x140390b50
namespace f4m_140390b50 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140390b50 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140390b50(PointerArray_140390b50* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140390b50

// @f4 0x140390c00
namespace f4m_140390c00 {
uint64_t FUN_142489a50(uint64_t);
uint64_t FUN_140776410(uint64_t);

uint64_t FUN_140390c00(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value5;
    const uint64_t callResult1 = FUN_142489a50(arg2);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(callResult1);
    if (!(value8 == 0)) {
        const uint64_t callResult2 = FUN_142489a50(arg2);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(callResult2);
        const uint64_t callResult3 = FUN_140776410(value10);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult3;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
    return arg1;
}
}   // namespace f4m_140390c00

// @f4 0x140390c70
namespace f4m_140390c70 {
// addr: 0x140390c70
// src: PC_PDB_2019 0x140390c70
// src: public symbol name, PC_PDB_2019 0x140390c70

// BGSWorldLocation::GetCell

class TESObjectCELL_140390c70;

class TESForm_140390c70
{
public:
    unsigned char pad00[0x1a];
    unsigned char cFormType;  // +0x1a

    int GetFormType() const { return cFormType; }
};

class TESWorldSpace_140390c70 : public TESForm_140390c70
{
public:
    TESObjectCELL_140390c70* FUN_140066950(unsigned int auiKey) const;
};

struct NiPoint3_140390c70
{
    float x;
    float y;
    float z;
};

inline int FastFloor(float afValue)
{
    float fWhole = static_cast<float>(static_cast<int>(afValue));
    if (!(afValue - fWhole >= 0.0f))
        fWhole -= 1.0f;
    return static_cast<int>(fWhole);
}

class BGSWorldLocation_140390c70
{
public:
    NiPoint3_140390c70 Point;   // +0x00
    TESForm_140390c70* pSpace;  // +0x10

    TESObjectCELL_140390c70* FUN_140390c70() const;
};

TESObjectCELL_140390c70* BGSWorldLocation_140390c70::FUN_140390c70() const
{
    if (pSpace != nullptr)
    {
        int iType = pSpace->GetFormType();
        if (iType == 0x3f)
            return reinterpret_cast<TESObjectCELL_140390c70*>(pSpace);
        if (iType == 0x4a)
        {
            int iX = FastFloor(Point.x) >> 12;
            int iY = FastFloor(Point.y) >> 12;
            return static_cast<TESWorldSpace_140390c70*>(pSpace)->FUN_140066950((iX << 16) | (iY & 0xffff));
        }
    }
    return nullptr;
}
}   // namespace f4m_140390c70

// @f4 0x140390d00
namespace f4m_140390d00 {
struct Node_140390d00 {
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Holder_140390d00 {
    uint8_t unk00[0x10];
    Node_140390d00* node;
};

extern "C" bool FUN_140390d00(Holder_140390d00* self, Node_140390d00** outA, Node_140390d00** outB)
{
    Node_140390d00* node = self->node;
    if (node == nullptr) {
        return false;
    }
    uint32_t type = node->type;
    if (type == 0x4A) {
        *outB = node;
        *outA = nullptr;
        return true;
    }
    if (type == 0x3F) {
        *outA = node;
        *outB = nullptr;
        return true;
    }
    return false;
}
}   // namespace f4m_140390d00

// @f4 0x140390d40
namespace f4m_140390d40 {
uint64_t FUN_140390c70();
uint64_t FUN_1400f73a0(uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_145aa4288;

uint64_t FUN_140390d40()
{
    const uint64_t callResult1 = FUN_140390c70();
    if (!(callResult1 != 0)) {
        return callResult1;
    }
    const uint64_t value2 = DAT_145aa4288;
    return FUN_1400f73a0(value2, callResult1, 0);
}
}   // namespace f4m_140390d40

// @f4 0x140390d70
namespace f4m_140390d70 {
uint64_t FUN_140390c70();
uint64_t FUN_1400f73a0(uint64_t, uint64_t, uint8_t);

extern uint64_t DAT_145aa4288;

uint64_t FUN_140390d70()
{
    const uint64_t callResult1 = FUN_140390c70();
    if (!(callResult1 != 0)) {
        return callResult1;
    }
    const uint64_t value2 = DAT_145aa4288;
    return FUN_1400f73a0(value2, callResult1, 1);
}
}   // namespace f4m_140390d70

// @f4 0x140390da0
namespace f4m_140390da0 {
struct SpacePosition
{
    float x;
    float y;
    float z;
    uint32_t unk0C;
    void* space;

    float FUN_140390da0(const SpacePosition& other) const;
};

// Squared distance to another position in the same space; FLT_MAX across spaces.
float SpacePosition::FUN_140390da0(const SpacePosition& other) const
{
    if (space != other.space)
        return FLT_MAX;
    float dx = other.x - x;
    float dy = other.y - y;
    float dz = other.z - z;
    return dx * dx + dy * dy + dz * dz;
}
}   // namespace f4m_140390da0

// @f4 0x140390e40
namespace f4m_140390e40 {
struct Vec3_140390e40
{
    float x, y, z;
};

struct Position_140390e40
{
    float x, y, z;
    float pad0c;
    void* cell;             // 0x10
};

extern float DAT_142c48d68;

float FUN_140390e40(const Position_140390e40* a, const Position_140390e40* b, const Vec3_140390e40* scale)
{
    if (a->cell != b->cell)
        return DAT_142c48d68;
    float dx = (b->x - a->x) * scale->x;
    float dy = (b->y - a->y) * scale->y;
    float dz = (b->z - a->z) * scale->z;
    return dx * dx + dy * dy + dz * dz;
}
}   // namespace f4m_140390e40

// @f4 0x140390f00
namespace f4m_140390f00 {
struct Buffer {
    uint8_t pad0[0x8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct Vec3Holder {
    float x;
    float y;
    float z;
    uint32_t unused;
    void* next;
};

void FUN_140d0a110(Buffer*, uint32_t);
void FUN_140d09aa0(Buffer*, void*, int);

void FUN_140390f00(Vec3Holder* src, Buffer* buf)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;
    uint32_t newSize = buf->size + 12;
    if (newSize > buf->capacity) {
        FUN_140d0a110(buf, newSize);
    }
    float* dst = (float*)(buf->data + buf->size);
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
    buf->size = newSize;
    FUN_140d09aa0(buf, src->next, 0);
}
}   // namespace f4m_140390f00

// @f4 0x140390fa0
namespace f4m_140390fa0 {
// FUN_140390fa0: loads the record from a save buffer: reads its first 12 bytes, then a form
// id; keeps the form only when it is of type 0x4A, or of type 0x3F with bit 0 of its flags
// set.

struct SavedForm
{
    unsigned char pad00[0x1a];
    unsigned char formType;
    unsigned char pad1b[0x25];
    unsigned char flags;
};

struct SaveBuffer
{
    void FUN_140d06e20(void* a_data, unsigned int a_size, unsigned int a_elementSize);
    void FUN_140d06bc0(unsigned int* a_formID);
};

SavedForm* FUN_140152c90(unsigned int a_formID);

struct SavedFormRecord
{
    void FUN_140390fa0(SaveBuffer* a_buffer);

    unsigned char data[0x10];
    SavedForm* form;
};

void SavedFormRecord::FUN_140390fa0(SaveBuffer* a_buffer)
{
    a_buffer->FUN_140d06e20(this, 12, 4);
    unsigned int formID = 0;
    a_buffer->FUN_140d06bc0(&formID);
    SavedForm* loaded = FUN_140152c90(formID);
    form = loaded;
    if (loaded) {
        unsigned int type = loaded->formType;
        switch (type) {
        case 0x3f:
            if (loaded->flags & 1) {
                return;
            }
            break;
        case 0x4a:
            return;
        }
        form = 0;
    }
}
}   // namespace f4m_140390fa0
