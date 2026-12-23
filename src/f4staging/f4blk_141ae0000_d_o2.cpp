// src/f4staging/f4blk_141ae0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141aed030
namespace f4m_141aed030 {
namespace BSAudioEffects
{
    class BSStateVariableFilterParams;
}
class BSIAudioEffectParameters;

template <class Derived, class Base>
struct BSTDerivedCreator {};

struct AudioEffectFactoryMap;
typedef BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> StateVariableFilterCreator;

template <class Key, class Product, int BucketCount>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory;

typedef AutoRegisterFactory<StateVariableFilterCreator, AudioEffectFactoryManager> StateVariableFilterFactory;

struct AudioEffectFactoryMap
{
    void FUN_141aedd90(const uint32_t& key, StateVariableFilterFactory* const& factory);
};

template <class Key, class Product, int BucketCount>
class BSTCreateFactoryManager
{
public:
    const void* dispatch;
    AudioEffectFactoryMap factories;

    static BSTCreateFactoryManager* FUN_1402cb120();
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::FUN_1402cb120()->factories.FUN_141aedd90(key, this);
    }

    AutoRegisterFactory* FUN_141aed030(const uint32_t& key);
};

template <>
StateVariableFilterFactory* StateVariableFilterFactory::FUN_141aed030(const uint32_t& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_141aed030

// @f4 0x141aed080
namespace f4m_141aed080 {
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
RecordArray* FUN_141aed080(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141aed080

// @f4 0x141aed190
namespace f4m_141aed190 {
class Registered;

extern BSTArrayHeapAllocator DAT_145b0d590;
extern BSTArrayBase DAT_145b0d5a0;

class Registered {
public:
    __forceinline Registered(void* newOwner, uint32_t newId) : owner(newOwner), id(newId) {
        uint32_t index = DAT_145b0d5a0.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&DAT_145b0d590), DAT_145b0d590.capacity, sizeof(Registered*));
        if (index != 0xffffffff) {
            new (&static_cast<Registered**>(DAT_145b0d590.data)[index]) Registered*(this);
        }
    }

    void* owner;
    uint32_t id;
};

// Constructs an entry and records it in the global registry.
Registered FUN_141aed190(void* owner, uint32_t id) {
    return Registered(owner, id);
}
}   // namespace f4m_141aed190

// @f4 0x141aed270
namespace f4m_141aed270 {
struct Anonymous_namespace_EffectIDData;  // `anonymous_namespace'::EffectIDData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::EffectIDData*, BSTArrayHeapAllocator>
struct Anonymous_namespace_EffectIDDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141aed270();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_EffectIDDataPtrArray::FUN_141aed270()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141aed270

// @f4 0x141aed3c0
namespace f4m_141aed3c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSDelayEffectParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBSDelayEffectParams@BSAudioEffects@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
struct AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed3c0

// @f4 0x141aed410
namespace f4m_141aed410 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSOverdriveParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBSOverdriveParams@BSAudioEffects@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
struct AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed410

// @f4 0x141aed460
namespace f4m_141aed460 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSStateVariableFilterParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBSStateVariableFilterParams@BSAudioEffects@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
struct AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed460

// @f4 0x141aed4b0
namespace f4m_141aed4b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSDelayEffectParams;
}

class BSIAudioEffectParameters;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed4b0

// @f4 0x141aed500
namespace f4m_141aed500 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSOverdriveParams;
}

class BSIAudioEffectParameters;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed500

// @f4 0x141aed550
namespace f4m_141aed550 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSStateVariableFilterParams;
}

class BSIAudioEffectParameters;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@V?$BSTCreateFactoryManager@IVBSIAudioEffectParameters@@$02@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>> : public BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>, BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed550

// @f4 0x141aed5a0
namespace f4m_141aed5a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSDelayEffectParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSDelayEffectParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BSAudioEffects::BSDelayEffectParams, BSIAudioEffectParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed5a0

// @f4 0x141aed5f0
namespace f4m_141aed5f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSOverdriveParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSOverdriveParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BSAudioEffects::BSOverdriveParams, BSIAudioEffectParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed5f0

// @f4 0x141aed640
namespace f4m_141aed640 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAudioEffects {
    class BSStateVariableFilterParams;
}

class BSIAudioEffectParameters;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSStateVariableFilterParams@BSAudioEffects@@VBSIAudioEffectParameters@@@@)
template <>
struct BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters> : public IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed640

// @f4 0x141aed690
namespace f4m_141aed690 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSIAudioEffectParameters;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSIAudioEffectParameters@@@@)
template <>
struct IBSTCreator<BSIAudioEffectParameters> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<BSIAudioEffectParameters>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<BSIAudioEffectParameters>* object, unsigned int flags)
{
    object->IBSTCreator<BSIAudioEffectParameters>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed690

// @f4 0x141aed6e0
namespace f4m_141aed6e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSIAudioEffectParameters@@)
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters() {}
};

// src: RTTI (.?AVBSDelayEffectParams@BSAudioEffects@@)
namespace BSAudioEffects {
    class BSDelayEffectParams : public BSIAudioEffectParameters {
    public:
        virtual ~BSDelayEffectParams() {}
    };
}

// src: RTTI (slot 0 of BSAudioEffects::BSDelayEffectParams's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioEffects::BSDelayEffectParams* object, unsigned int flags)
{
    object->BSAudioEffects::BSDelayEffectParams::~BSDelayEffectParams();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed6e0

// @f4 0x141aed730
namespace f4m_141aed730 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSIAudioEffectParameters@@)
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters() {}
};

// src: RTTI (slot 0 of BSIAudioEffectParameters's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSIAudioEffectParameters* object, unsigned int flags)
{
    object->BSIAudioEffectParameters::~BSIAudioEffectParameters();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed730

// @f4 0x141aed780
namespace f4m_141aed780 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSIAudioEffectParameters@@)
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters() {}
};

// src: RTTI (.?AVBSOverdriveParams@BSAudioEffects@@)
namespace BSAudioEffects {
    class BSOverdriveParams : public BSIAudioEffectParameters {
    public:
        virtual ~BSOverdriveParams() {}
    };
}

// src: RTTI (slot 0 of BSAudioEffects::BSOverdriveParams's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioEffects::BSOverdriveParams* object, unsigned int flags)
{
    object->BSAudioEffects::BSOverdriveParams::~BSOverdriveParams();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed780

// @f4 0x141aed7d0
namespace f4m_141aed7d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSIAudioEffectParameters@@)
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters() {}
};

// src: RTTI (.?AVBSStateVariableFilterParams@BSAudioEffects@@)
namespace BSAudioEffects {
    class BSStateVariableFilterParams : public BSIAudioEffectParameters {
    public:
        virtual ~BSStateVariableFilterParams() {}
    };
}

// src: RTTI (slot 0 of BSAudioEffects::BSStateVariableFilterParams's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioEffects::BSStateVariableFilterParams* object, unsigned int flags)
{
    object->BSAudioEffects::BSStateVariableFilterParams::~BSStateVariableFilterParams();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141aed7d0

// @f4 0x141aed820
namespace f4m_141aed820 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141aed820(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_141aed820(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141aed820

// @f4 0x141aed880
namespace f4m_141aed880 {
struct Anonymous_namespace_EffectIDData;  // `anonymous_namespace'::EffectIDData

// BSTArray<`anonymous_namespace'::EffectIDData*, BSTArrayHeapAllocator>
struct Anonymous_namespace_EffectIDDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_EffectIDDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_EffectIDData*));
}
}   // namespace f4m_141aed880

// @f4 0x141aed8d0
namespace f4m_141aed8d0 {
struct Anonymous_namespace_EffectIDData;  // `anonymous_namespace'::EffectIDData

// BSTArray<`anonymous_namespace'::EffectIDData*, BSTArrayHeapAllocator>
struct Anonymous_namespace_EffectIDDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_EffectIDDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141aed8d0

// @f4 0x141aed920
namespace f4m_141aed920 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
};

namespace BSAudioEffects {
class BSDelayEffectParams : public BSIAudioEffectParameters {
public:
    BSDelayEffectParams() : feedback(0.0f), wetMix(0.0f), delayMS(0) {}
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    virtual ~BSDelayEffectParams();
private:
    float feedback;
    float wetMix;
    unsigned delayMS;
};
}

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

typedef BSAudioEffects::BSDelayEffectParams DelayParams;

template <>
// src: PC_PDB_2019 0x141aed920
BSIAudioEffectParameters* BSTDerivedCreator<DelayParams, BSIAudioEffectParameters>::Create() const {
    return new DelayParams;
}
}   // namespace f4m_141aed920

// @f4 0x141aed980
namespace f4m_141aed980 {
// 107 B: once-init + Allocate(0x18) + BSOverdriveParams vftable factory with
// four float constants.
namespace BSAudioEffects {
    class BSOverdriveParams {
    public:
        virtual void v00();
    };
}

struct O {
    void* vptr;
    float f8;
    float fc;
    float f10;
    float f14;
};

extern unsigned char DAT_1438cc980;               // MemoryManager object
extern int DAT_1438cce00;                         // heap once-init state
extern void FUN_141b0f450(void* a, void* b);
extern void* FUN_141b0efd0(void* heap, unsigned long long size, unsigned int align, bool zero);

// src: reasoned name (audio effect params factory)
void* FUN_141aed980()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0);
    if (mem)
    {
        O* p = (O*)mem;
        p->f8 = 1.0f;
        p->fc = 1.0f;
        p->f10 = 0.25f;
        p->f14 = 0.75f;
        ((BSAudioEffects::BSOverdriveParams*)mem)
            ->BSAudioEffects::BSOverdriveParams::BSOverdriveParams();
        return mem;
    }
    return 0;
}
}   // namespace f4m_141aed980

// @f4 0x141aed9f0
namespace f4m_141aed9f0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

class BSIAudioEffectParameters
{
public:
    virtual ~BSIAudioEffectParameters() {}
};

namespace BSAudioEffects
{
    // src: RTTI
    class BSStateVariableFilterParams : public BSIAudioEffectParameters
    {
    public:
        BSStateVariableFilterParams() : frequency(1000.0f), gain(1.0f), q(0.0f) {}
        virtual ~BSStateVariableFilterParams() {}

        float frequency;    // 0x08
        float gain;         // 0x0c
        float q;            // 0x10
    };
}

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* FUN_141aed9f0();
};

template <>
BSIAudioEffectParameters* BSTDerivedCreator<BSAudioEffects::BSStateVariableFilterParams, BSIAudioEffectParameters>::FUN_141aed9f0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x18, 0, false);
    return memory ? new (memory) BSAudioEffects::BSStateVariableFilterParams() : 0;
}
}   // namespace f4m_141aed9f0

// @f4 0x141aeda50
#pragma push_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")
namespace f4m_141aeda50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIAudioEffectParameters_DESTRUCTOR_DECLARED
#define BSIAudioEffectParameters_DESTRUCTOR_DECLARED
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
};
#endif

void FUN_141aeda50(void*, BSIAudioEffectParameters* product)
{
    delete product;
}
}   // namespace f4m_141aeda50
#pragma pop_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")

// @f4 0x141aeda70
#pragma push_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")
namespace f4m_141aeda70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIAudioEffectParameters_DESTRUCTOR_DECLARED
#define BSIAudioEffectParameters_DESTRUCTOR_DECLARED
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
};
#endif

void FUN_141aeda70(void*, BSIAudioEffectParameters* product)
{
    delete product;
}
}   // namespace f4m_141aeda70
#pragma pop_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")

// @f4 0x141aeda90
#pragma push_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")
namespace f4m_141aeda90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIAudioEffectParameters_DESTRUCTOR_DECLARED
#define BSIAudioEffectParameters_DESTRUCTOR_DECLARED
class BSIAudioEffectParameters {
public:
    virtual ~BSIAudioEffectParameters();
};
#endif

void FUN_141aeda90(void*, BSIAudioEffectParameters* product)
{
    delete product;
}
}   // namespace f4m_141aeda90
#pragma pop_macro("BSIAudioEffectParameters_DESTRUCTOR_DECLARED")

// @f4 0x141aedab0
namespace f4m_141aedab0 {
// Does nothing (an empty override or callback).
void FUN_141aedab0()
{
}
}   // namespace f4m_141aedab0

// @f4 0x141aedac0
namespace f4m_141aedac0 {
// BSTScatterTableEntry<uint, IBSTCreator<BSIAudioEffectParameters>*>: one slot of the hash table.
struct UintIBSTCreatorBSIAudioEffectParametersEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSIAudioEffectParametersEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BSIAudioEffectParameters>*: the counts of a hash table.
struct UintIBSTCreatorBSIAudioEffectParametersEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSIAudioEffectParametersEntry* GetNewEntry(UintIBSTCreatorBSIAudioEffectParametersEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBSIAudioEffectParametersEntry* UintIBSTCreatorBSIAudioEffectParametersEntryKernel::GetNewEntry(UintIBSTCreatorBSIAudioEffectParametersEntry* entries)
{
    UintIBSTCreatorBSIAudioEffectParametersEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141aedac0

// @f4 0x141aedb60
namespace f4m_141aedb60 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_141aedb60(Arg* first, Arg* second);
};

void FUN_141aedd90(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_141aedb60(Arg* first, Arg* second)
{
    FUN_141aedd90(&member, first, &second);
    return true;
}
}   // namespace f4m_141aedb60

// @f4 0x141aedb80
namespace f4m_141aedb80 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_141aedc40(void* table, void* entries, uint32_t hash, void* entry);

void FUN_141aedb80(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                FUN_141aedc40(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_141aedb80

// @f4 0x141aedc40
namespace f4m_141aedc40 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141aedac0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141aedc40(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141aedac0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141aedc40

// @f4 0x141aedd90
namespace f4m_141aedd90 {
// Retry helper: builds a key from a value, then asks the owner object to
// accept the key, advancing it once per attempt until it is accepted.

struct Unk1402cd100 {
    uint8_t pad[0xd8];
    void* field_d8;
};

extern void FUN_141b107a0(uint32_t* out, uint32_t value, uint32_t arg);
extern bool FUN_141aecc90(Unk1402cd100* self, void* field, uint32_t key, uint32_t* value, void* extra,
                          void* result);
extern void FUN_141aedb80(Unk1402cd100* self);

void FUN_141aedd90(Unk1402cd100* self, uint32_t* value, void* extra)
{
    uint32_t key;
    uint8_t result;

    FUN_141b107a0(&key, *value, 0);
    uint32_t id = key;
    if (!FUN_141aecc90(self, self->field_d8, id, value, extra, &result)) {
        do {
            FUN_141aedb80(self);
        } while (!FUN_141aecc90(self, self->field_d8, id, value, extra, &result));
    }
}
}   // namespace f4m_141aedd90

// @f4 0x141aedea0
namespace f4m_141aedea0 {
// src: reasoned; scales the float by 1000.0 and truncates it to an int. Name unknown.
int FUN_141aedea0(float value)
{
    return (int)(value * 1000.0f);
}
}   // namespace f4m_141aedea0

// @f4 0x141aedec0
namespace f4m_141aedec0 {
// src: reasoned; clamps the value to 16 bits. Name unknown.
unsigned short FUN_141aedec0(unsigned int value)
{
    return (unsigned short)(value > 0xffff ? 0xffff : value);
}
}   // namespace f4m_141aedec0

// @f4 0x141aedee0
namespace f4m_141aedee0 {
// src: reasoned; scales the float by 1000.0, truncates and clamps it to 0xffff. Name unknown.
unsigned int FUN_141aedee0(float value)
{
    unsigned int v = (int)(value * 1000.0f);
    return v > 0xffff ? 0xffff : v;
}
}   // namespace f4m_141aedee0

// @f4 0x141aedf00
namespace f4m_141aedf00 {
extern const float DAT_1438423e4;

// src: reasoned; the 16-bit value times the global factor. Name unknown.
float FUN_141aedf00(const unsigned short* value)
{
    return (float)*value * DAT_1438423e4;
}
}   // namespace f4m_141aedf00

// @f4 0x141aedf20
namespace f4m_141aedf20 {
// src: reasoned; scales the float by 100.0 and truncates it to an unsigned value. Name unknown.
unsigned int FUN_141aedf20(float value)
{
    return (unsigned int)(value * 100.0f);
}
}   // namespace f4m_141aedf20

// @f4 0x141aedf40
namespace f4m_141aedf40 {
uint16_t FUN_141aedf40(float value)
{
    int64_t scaled = (int64_t)(value * 100.0f);
    uint16_t result = (uint16_t)scaled;
    if (result > 10000) {
        return 10000;
    }
    return result;
}
}   // namespace f4m_141aedf40

// @f4 0x141aedf70
namespace f4m_141aedf70 {
extern float DAT_142c48d60;
extern float DAT_142c89518;
extern float DAT_142d3e32c;

extern "C" float log10f(float x);

short FUN_141aedf70(float x)
{
    if (x > DAT_142c48d60) {
        x = DAT_142c48d60;
    } else if (!(x >= DAT_142c89518)) {
        x = DAT_142c89518;
    }
    short r = (short)(int)(log10f(x) * DAT_142d3e32c);
    if (r > 0) {
        return 0;
    }
    if (r < -10000) {
        r = -10000;
    }
    return r;
}
}   // namespace f4m_141aedf70

// @f4 0x141aedfd0
namespace f4m_141aedfd0 {
extern "C" float __cdecl powf(float base, float exponent);

// src: reasoned; 10 to the power of value / 20 (decibels to a linear gain). Name unknown.
float FUN_141aedfd0(float value)
{
    return powf(10.0f, value * 0.05f);
}
}   // namespace f4m_141aedfd0
