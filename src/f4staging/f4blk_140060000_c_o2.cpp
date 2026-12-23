// src/f4staging/f4blk_140060000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <cstring>

// @f4 0x14006c010
namespace f4m_14006c010 {
class BGSDualCastData;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        FUN_140151c30(static_cast<uint8_t>(Type));
        FUN_140151af0(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the alchemy-item object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<BGSDualCastData, 133, 95, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_14006c010

// @f4 0x14006c040
namespace f4m_14006c040 {
class BGSArtObject : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and BGSArtObject; looks up a form and checks the requested type.
BGSArtObject* LookupArtObject(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSArtObject*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14006c040

// @f4 0x14006c070
namespace f4m_14006c070 {
class BGSExplosion : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and BGSExplosion; looks up a form and checks the requested type.
BGSExplosion* LookupExplosionForm(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSExplosion*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14006c070

// @f4 0x14006c0a0
namespace f4m_14006c0a0 {
class BGSImpactDataSet : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and BGSImpactDataSet; looks up a form and checks the requested type.
BGSImpactDataSet* LookupImpactDataSet(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSImpactDataSet*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14006c0a0

// @f4 0x14006c0d0
namespace f4m_14006c0d0 {
class BGSProjectile : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and BGSProjectile; looks up a form and checks the requested type.
BGSProjectile* LookupProjectileForm(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSProjectile*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14006c0d0

// @f4 0x14006c100
namespace f4m_14006c100 {
class TESEffectShader : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and TESEffectShader; looks up a form and checks the requested type.
TESEffectShader* LookupEffectShader(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<TESEffectShader*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14006c100

// @f4 0x14006c130
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14006c130 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSDualCastData;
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

ConcreteFormFactory<BGSDualCastData, 133>* FUN_14006c130(ConcreteFormFactory<BGSDualCastData, 133>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDualCastData, 133>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14006c130
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14006c1a0
namespace f4m_14006c1a0 {
extern void FUN_140151c30(unsigned char formType);  // IFormFactory::UnregisterFormFactory
extern void FUN_140151af0(void *thisPtr);  // IFormFactory::~IFormFactory
extern void FUN_141b0f450(void *cbuffer, void *initFence);  // MemoryManager::UpdateInitState
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, int zero);  // MemoryManager::Deallocate

extern void *DAT_142c4dbe8;  // ConcreteFormFactory vtable
extern void *DAT_1438cc980;  // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;  // MemoryManager initFence

// Deleting destructor for ConcreteObjectFormFactory<BGSDualCastData,133,95,2>
// src: PDB 1.10.155
void *FUN_14006c1a0(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<void **>(thisPtr) = &DAT_142c4dbe8;

    FUN_140151c30(0x85);

    FUN_140151af0(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, thisPtr, 0);
    }

    return thisPtr;
}
}   // namespace f4m_14006c1a0

// @f4 0x14006c210
namespace f4m_14006c210 {
extern "C" char DAT_142c4d8a8[];
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void FUN_140152220(void*);
extern "C" void FUN_140324400(void*);
extern "C" void FUN_141b0f450(void*, void*);
extern "C" void FUN_141b0f2e0(void*, void*, void*);
struct S { void* vtbl; };
S* FUN_14006c210(S* self, uint32_t flags)
{
    self->vtbl = DAT_142c4d8a8;
    FUN_140152220(self);
    FUN_140324400(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, nullptr);
    }
    return self;
}
}   // namespace f4m_14006c210

// @f4 0x14006c310
namespace f4m_14006c310 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSDualCastData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSDualCastDataFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x85);
}
}   // namespace f4m_14006c310

// @f4 0x14006c320
namespace f4m_14006c320 {
struct Object_14006c320
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_14006c320(const Object_14006c320* object)
{
    return object->value;
}
}   // namespace f4m_14006c320

// @f4 0x14006c330
namespace f4m_14006c330 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSDualCastData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSDualCastDataFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_14006c330

// @f4 0x14006c340
namespace f4m_14006c340 {
struct Object_14006c340
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_14006c340(const Object_14006c340* object)
{
    return object->value;
}
}   // namespace f4m_14006c340

// @f4 0x14006c350
namespace f4m_14006c350 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSDualCastData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSDualCastDataFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x5f);
}
}   // namespace f4m_14006c350

// @f4 0x14006c360
namespace f4m_14006c360 {
// Always false (a trivial override).
bool FUN_14006c360()
{
    return false;
}
}   // namespace f4m_14006c360

// @f4 0x14006c370
namespace f4m_14006c370 {
// Always false (a trivial override).
bool FUN_14006c370()
{
    return false;
}
}   // namespace f4m_14006c370

// @f4 0x14006c380
namespace f4m_14006c380 {
struct E {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" E DAT_1436cf0b0[];

void* FUN_14006c380(int idx)
{
    return DAT_1436cf0b0[idx].ptr;
}
}   // namespace f4m_14006c380

// @f4 0x14006c3a0
namespace f4m_14006c3a0 {
struct E {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" E DAT_1436cf0c8[];

void* FUN_14006c3a0(int idx)
{
    return DAT_1436cf0c8[idx].ptr;
}
}   // namespace f4m_14006c3a0

// @f4 0x14006c3c0
namespace f4m_14006c3c0 {
// One 0x28-byte entry of a static type table; the first dword holds flag bits.
struct TypeTableEntry {
    uint32_t flags;
    uint8_t pad04[0x24];
};

extern TypeTableEntry DAT_1436cf0b8[];

// Tests whether any of the given flag bits are set for the entry at index.
bool FUN_14006c3c0(uint32_t index, uint32_t mask)
{
    return (DAT_1436cf0b8[index].flags & mask) != 0;
}
}   // namespace f4m_14006c3c0

// @f4 0x14006c3e0
namespace f4m_14006c3e0 {
struct E {
    void* ptr;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" E DAT_1436cf0b0[];

void FUN_14006c3e0(int idx, uint32_t* out1, uint32_t* out2)
{
    *out1 = DAT_1436cf0b0[idx].unk0c;
    *out2 = DAT_1436cf0b0[idx].unk10;
}
}   // namespace f4m_14006c3e0

// @f4 0x14006c410
namespace f4m_14006c410 {
struct Entry40 {
    int value;
    char pad[36];
};

extern "C" Entry40 DAT_1436cf0d0[];

int FUN_14006c410(int a1)
{
    return DAT_1436cf0d0[a1].value;
}
}   // namespace f4m_14006c410

// @f4 0x14006c430
namespace f4m_14006c430 {
void* FUN_14006b1f0();
extern void* DAT_1436cf1b8;
extern void* DAT_1436cf1e0;
extern void* DAT_1436cf208;
extern void* DAT_1436cf280;
extern void* DAT_1436cf2f8;
extern void* DAT_1436cf410;
extern void* DAT_1436cf488;
extern void* DAT_1436cf5a0;
extern void* DAT_1436cf6b8;
extern void* DAT_1436cf6e0;
extern void* DAT_1436cf758;
extern void* DAT_1436cf870;

void FUN_14006c430()
{
    DAT_1436cf1b8 = *(void**)((char*)FUN_14006b1f0() + 0x10);
    DAT_1436cf1e0 = *(void**)((char*)FUN_14006b1f0() + 0x98);
    DAT_1436cf208 = *(void**)((char*)FUN_14006b1f0() + 0x10);
    DAT_1436cf280 = *(void**)((char*)FUN_14006b1f0() + 0x108);
    DAT_1436cf2f8 = *(void**)((char*)FUN_14006b1f0() + 0x168);
    DAT_1436cf410 = *(void**)((char*)FUN_14006b1f0() + 0x320);
    DAT_1436cf488 = *(void**)((char*)FUN_14006b1f0() + 0x98);
    DAT_1436cf5a0 = *(void**)((char*)FUN_14006b1f0() + 0xd8);
    DAT_1436cf6b8 = *(void**)((char*)FUN_14006b1f0() + 0x98);
    DAT_1436cf6e0 = *(void**)((char*)FUN_14006b1f0() + 0x290);
    DAT_1436cf758 = *(void**)((char*)FUN_14006b1f0() + 0x98);
    DAT_1436cf870 = *(void**)((char*)FUN_14006b1f0() + 0x108);
}
}   // namespace f4m_14006c430

// @f4 0x14006c530
namespace f4m_14006c530 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14006c530(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006c530

// @f4 0x14006c5b0
namespace f4m_14006c5b0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14006c5b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006c5b0

// @f4 0x14006c640
namespace f4m_14006c640 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14006c640(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14006c640

// @f4 0x14006c660
namespace f4m_14006c660 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14006c660(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14006c660

// @f4 0x14006c690
namespace f4m_14006c690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14006c690(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14006c690

// @f4 0x14006c6e0
namespace f4m_14006c6e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14006c6e0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14006c6e0

// @f4 0x14006c750
namespace f4m_14006c750 {
namespace EffectArchetypes
{
    class MainStatusHandler;
}

void FUN_140d3e560(EffectArchetypes::MainStatusHandler* handler);

namespace EffectArchetypes
{
    class MainStatusHandler
    {
    public:
        virtual ~MainStatusHandler();

        MainStatusHandler() { FUN_140d3e560(this); }
        MainStatusHandler* FUN_14006c750();
    };

    MainStatusHandler* MainStatusHandler::FUN_14006c750()
    {
        this->MainStatusHandler::MainStatusHandler();
        return this;
    }
}
}   // namespace f4m_14006c750

// @f4 0x14006c790
namespace f4m_14006c790 {
namespace EffectArchetypes { class MainStatusHandler { public: virtual ~MainStatusHandler() {} }; }
namespace MainStatus { struct StageEvent {}; }
template<class T> class BSTEventSink { public: virtual ~BSTEventSink() {} };
void FUN_140d3e590(void*);

typedef BSTEventSink<MainStatus::StageEvent> Sink;

void FUN_14006c790(EffectArchetypes::MainStatusHandler* self)
{
    self->EffectArchetypes::MainStatusHandler::MainStatusHandler();
    FUN_140d3e590(self);
    ((Sink*)self)->BSTEventSink<MainStatus::StageEvent>::BSTEventSink();
}
}   // namespace f4m_14006c790

// @f4 0x14006c7c0
namespace f4m_14006c7c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4df38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14006c7c0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4df38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14006c7c0

// @f4 0x14006c810
namespace f4m_14006c810 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c4df50[];
    extern char DAT_142c4df38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_140d3e590(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_14006c810 {
    void* vptr;

    FUN_14006c810(int flag);
};

FUN_14006c810::FUN_14006c810(int flag)
{
    vptr = DAT_142c4df50;
    FUN_140d3e590(this);
    vptr = DAT_142c4df38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_14006c810

// @f4 0x14006c880
namespace f4m_14006c880 {
namespace MainStatus {
struct StageEvent {
    uint32_t stage;
};
}
template<class Event> class BSTEventSource;
template<class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual uint32_t ProcessEvent(const Event* event, BSTEventSource<Event>* source) = 0;
};
namespace EffectArchetypes {
class MainStatusHandler : public BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~MainStatusHandler();
    virtual uint32_t ProcessEvent(const MainStatus::StageEvent* event,
                                 BSTEventSource<MainStatus::StageEvent>* source);
};
}
extern void FUN_14006c430(EffectArchetypes::MainStatusHandler* handler,
                          const MainStatus::StageEvent* event,
                          BSTEventSource<MainStatus::StageEvent>* source);

// src: RTTI for MainStatusHandler; handles the first main-status stage and continues event delivery.
uint32_t EffectArchetypes::MainStatusHandler::ProcessEvent(
    const MainStatus::StageEvent* event, BSTEventSource<MainStatus::StageEvent>* source)
{
    if (event->stage == 1)
        FUN_14006c430(this, event, source);
    return 0;
}
}   // namespace f4m_14006c880

// @f4 0x14006c8a0
namespace f4m_14006c8a0 {
struct SharedEffectResources;
extern SharedEffectResources* FUN_14006b1f0();

void* FUN_14006c8a0()
{
    SharedEffectResources* resources = FUN_14006b1f0();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x10);
}
}   // namespace f4m_14006c8a0

// @f4 0x14006c8c0
namespace f4m_14006c8c0 {
struct SharedEffectResources;
extern SharedEffectResources* FUN_14006b1f0();

void* FUN_14006c8c0()
{
    SharedEffectResources* resources = FUN_14006b1f0();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x98);
}
}   // namespace f4m_14006c8c0

// @f4 0x14006c8e0
namespace f4m_14006c8e0 {
struct SharedEffectResources;
extern SharedEffectResources* FUN_14006b1f0();

void* FUN_14006c8e0()
{
    SharedEffectResources* resources = FUN_14006b1f0();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0xd8);
}
}   // namespace f4m_14006c8e0

// @f4 0x14006c900
namespace f4m_14006c900 {
struct SharedEffectResources;
extern SharedEffectResources* FUN_14006b1f0();

void* FUN_14006c900()
{
    SharedEffectResources* resources = FUN_14006b1f0();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x108);
}
}   // namespace f4m_14006c900

// @f4 0x14006c920
namespace f4m_14006c920 {
struct SharedEffectResources;
extern SharedEffectResources* FUN_14006b1f0();

void* FUN_14006c920()
{
    SharedEffectResources* resources = FUN_14006b1f0();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x168);
}
}   // namespace f4m_14006c920

// @f4 0x14006c940
namespace f4m_14006c940 {
struct SharedEffectResources;
extern SharedEffectResources* FUN_14006b1f0();

void* FUN_14006c940()
{
    SharedEffectResources* resources = FUN_14006b1f0();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x320);
}
}   // namespace f4m_14006c940

// @f4 0x14006c970
namespace f4m_14006c970 {
struct SharedEffectResources;
extern SharedEffectResources* FUN_14006b1f0();

void* FUN_14006c970()
{
    SharedEffectResources* resources = FUN_14006b1f0();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x290);
}
}   // namespace f4m_14006c970

// @f4 0x14006ca00
namespace f4m_14006ca00 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14006ca00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14006ca00

// @f4 0x14006ca50
namespace f4m_14006ca50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14006ca50(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14006ca50

// @f4 0x14006cac0
namespace f4m_14006cac0 {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateFirstObjectStatus(ObjectStatusAccumulator* context, const void* key, const void* object)
{
    (void)key;
    if (object)
        *context->result &= context->processor->ProcessFirst(object);
    return 1;
}
}   // namespace f4m_14006cac0

// @f4 0x14006cb20
namespace f4m_14006cb20 {
class ObjectStatusProcessor {
public:
    virtual ~ObjectStatusProcessor();
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual uint8_t ProcessFirst(const void* object) = 0;
    virtual uint8_t ProcessSecond(const void* object) = 0;
};

struct ObjectStatusAccumulator {
    uint8_t* result;
    ObjectStatusProcessor* processor;
};

// src: reasoned name; accumulates the corresponding processor status for each non-null object.
int AccumulateSecondObjectStatus(ObjectStatusAccumulator* context, const void* key, const void* object)
{
    (void)key;
    if (object)
        *context->result &= context->processor->ProcessSecond(object);
    return 1;
}
}   // namespace f4m_14006cb20

// @f4 0x14006cb60
namespace f4m_14006cb60 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Src_14006cb60 {
    float f00;
    uint32_t u04;
    uint32_t u08;
};

struct Dst_14006cb60 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_14006cb60(Src_14006cb60* src, Dst_14006cb60* dst)
{
    uint32_t idx = dst->size + 4;
    float f = src->f00;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint32_t v1 = src->u08;
    idx += 4;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v1;
    dst->size = idx;

    uint32_t v2 = src->u04;
    idx += 4;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v2;
    dst->size = idx;
}
}   // namespace f4m_14006cb60

// @f4 0x14006cc10
namespace f4m_14006cc10 {
extern "C" void FUN_140d06e20(void* stream, void* field, uint32_t size, uint32_t elementSize);

// src: reasoned name; serializes three 32-bit fields in first, third, second order.
void SerializeThreeFields(uint32_t* fields, void* stream)
{
    FUN_140d06e20(stream, &fields[0], 4, 4);
    FUN_140d06e20(stream, &fields[2], 4, 4);
    FUN_140d06e20(stream, &fields[1], 4, 4);
}
}   // namespace f4m_14006cc10

// @f4 0x14006cc70
namespace f4m_14006cc70 {
struct BlendDefinition;
struct BlendController;

struct BlendState
{
    float blend;
    int32_t firstIndex;
    int32_t secondIndex;
    BlendDefinition* definition;
    float cachedWeight;
    BlendController* controller;
};

void FUN_14072aa00(BlendController** controller);
void FUN_14006d570(BlendState* state);
void FUN_14006cea0(BlendState* state, const BlendState* source);

BlendState* FUN_14006cc70(BlendState* state, const BlendState* source)
{
    state->blend = 0.0f;
    state->firstIndex = 0;
    state->secondIndex = 0;
    state->definition = 0;
    state->cachedWeight = 0.0f;
    FUN_14072aa00(&state->controller);

    state->definition = source->definition;
    FUN_14006d570(state);

    state->firstIndex = 0;
    state->secondIndex = 0;
    state->blend = 0.0f;
    FUN_14006d570(state);

    FUN_14006cea0(state, source);
    return state;
}
}   // namespace f4m_14006cc70

// @f4 0x14006cce0
namespace f4m_14006cce0 {
extern "C" {
void FUN_14072aa00(void* state);
void FUN_14006d570(void* object);
}

// src: reasoned name
void* InitializeStateWithParameters(void* object, void* owner, float value,
                                    uint32_t flags, uint32_t parameter)
{
    uint8_t* state = static_cast<uint8_t*>(object);
    *reinterpret_cast<uint64_t*>(state) = 0;
    *reinterpret_cast<uint32_t*>(state + 0x08) = 0;
    *reinterpret_cast<void**>(state + 0x10) = 0;
    *reinterpret_cast<uint32_t*>(state + 0x18) = 0;
    FUN_14072aa00(state + 0x20);

    *reinterpret_cast<void**>(state + 0x10) = owner;
    FUN_14006d570(object);

    *reinterpret_cast<float*>(state) = value;
    *reinterpret_cast<uint32_t*>(state + 0x04) = parameter;
    *reinterpret_cast<uint32_t*>(state + 0x08) = flags;
    FUN_14006d570(object);
    return object;
}
}   // namespace f4m_14006cce0

// @f4 0x14006cd60
namespace f4m_14006cd60 {
class EffectSetting;
class TESConditionItem;

class TESCondition {
    TESConditionItem* head;

public:
    TESCondition();
};

struct EffectItem {
    struct Data {
        float magnitude;
        int area;
        int duration;
    };

    Data effectData;
    EffectSetting* baseEffect;
    float cost;
    TESCondition conditions;

    EffectItem();
};

// src: PC_PDB_2019 0x14006cd60
EffectItem::EffectItem()
    : effectData(), baseEffect(nullptr), cost(0.0f), conditions()
{
    std::memset(&effectData, 0, sizeof(effectData));
}
}   // namespace f4m_14006cd60

// @f4 0x14006cda0
namespace f4m_14006cda0 {
struct ObjectBufferRange {
    void* data;
    uint32_t size;
};
struct OwnedObjectNodes {
    void* head;
};
struct DualBufferContext {
    ObjectBufferRange primary;
    ObjectBufferRange secondary;
    OwnedObjectNodes nodes;
};

extern void FUN_14072aec0(OwnedObjectNodes* nodes);
extern void FUN_14072aa20(OwnedObjectNodes* nodes);

// src: reasoned name; clears the owned nodes before destroying their list storage.
void DestroyDualBufferContext(DualBufferContext* context)
{
    OwnedObjectNodes* nodes = &context->nodes;
    FUN_14072aec0(nodes);
    FUN_14072aa20(nodes);
}
}   // namespace f4m_14006cda0

// @f4 0x14006cdd0
namespace f4m_14006cdd0 {
struct PluginFile
{
    uint16_t FormatVersion() const
    {
        const size_t versionOffset = 0x2b0;
        return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + versionOffset);
    }
};

struct EffectSetting;
struct Condition;
struct EffectParameters
{
    float magnitude;
    uint32_t area;
    uint32_t duration;
};

struct LegacyEffectParameters
{
    int32_t magnitude;
    uint32_t area;
    uint32_t duration;
};

struct EffectItem
{
    EffectParameters parameters;
    EffectSetting* setting;
    float cost;
    Condition* conditions;

    bool FUN_14006cdd0(PluginFile* file);
};

uint32_t FUN_1401316e0(PluginFile* file);
bool FUN_1401317f0(PluginFile* file, void* data, uint32_t size);
void FUN_14072aa30(Condition** conditions, PluginFile* file);
void FUN_14006d570(EffectItem* effect);

bool EffectItem::FUN_14006cdd0(PluginFile* file)
{
    const uint32_t tag = FUN_1401316e0(file);
    switch (tag)
    {
    case 0x54494645: // EFIT
    {
        parameters.magnitude = 0.0f;
        parameters.area = 0;
        parameters.duration = 0;
        if (file->FormatVersion() < 22)
        {
            LegacyEffectParameters legacy = {};
            FUN_1401317f0(file, &legacy, sizeof(legacy));
            parameters.area = legacy.area;
            parameters.magnitude = static_cast<float>(legacy.magnitude);
            parameters.duration = legacy.duration;
            FUN_14006d570(this);
            return true;
        }
        FUN_1401317f0(file, &parameters, sizeof(parameters));
        FUN_14006d570(this);
        return true;
    }
    case 0x41445443: // CTDA
        FUN_14072aa30(&conditions, file);
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_14006cdd0

// @f4 0x14006cfc0
namespace f4m_14006cfc0 {
extern "C" void FUN_14072aae0(void* a, void* b);

struct B {
    char pad[0x10];
    unsigned int flags;
};

void FUN_14006cfc0(char* a1, B* a2)
{
    unsigned int f = a2->flags;
    unsigned char bit = (unsigned char)(f >> 3);
    if (bit & 1)
        return;
    char* p = a1 + 0x20;
    if (p)
        FUN_14072aae0(p, a2);
}
}   // namespace f4m_14006cfc0
