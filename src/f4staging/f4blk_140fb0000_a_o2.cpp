// src/f4staging/f4blk_140fb0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"

// @f4 0x140fba520
namespace f4m_140fba520 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fba520(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fba520

// @f4 0x140fba5a0
namespace f4m_140fba5a0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fba5a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fba5a0

// @f4 0x140fba630
namespace f4m_140fba630 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fba630(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fba630

// @f4 0x140fba680
namespace f4m_140fba680 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fba680(ManagedObject* const& object)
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
}   // namespace f4m_140fba680

// @f4 0x140fba700
namespace f4m_140fba700 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fba700(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fba700

// @f4 0x140fba720
namespace f4m_140fba720 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fba720(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fba720

// @f4 0x140fba7dc
namespace f4m_140fba7dc {
struct GrenadeProjectilePrimaryBase_140fba7dc {
    virtual ~GrenadeProjectilePrimaryBase_140fba7dc();
    char pad[0x18];
};

struct GrenadeProjectileSecondaryBase_140fba7dc {
    virtual ~GrenadeProjectileSecondaryBase_140fba7dc();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase_140fba7dc, public GrenadeProjectileSecondaryBase_140fba7dc {
public:
    // src: RTTI 0x140fba7dc
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable_140fba7dc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fba7dc<GrenadeProjectile>();
}   // namespace f4m_140fba7dc

// @f4 0x140fba7e8
namespace f4m_140fba7e8 {
// src: reasoned from the two subobjects preceding the active graph sink in TESObjectREFR
class ProjectileReferencePrefix : public TESForm
{
    BSHandleRefObject handle;
};

// src: RTTI GrenadeProjectile, active graph event sink slot zero
// src: PC_PDB_2019 0x140fba7e8 (the suggested getter conflicts with the deleting destructor)
// Only the prefix and the event sink participate in this destructor adjustment.
class GrenadeProjectile : public ProjectileReferencePrefix, public BSTEventSink<BSActiveGraphIfInactiveEvent>
{
public:
    GrenadeProjectile();
    virtual ~GrenadeProjectile();
};

// Q14: The constructor emits the secondary vtable and its destructor thunk.
GrenadeProjectile::GrenadeProjectile()
{
}
}   // namespace f4m_140fba7e8

// @f4 0x140fba7f4
namespace f4m_140fba7f4 {
struct GrenadeProjectilePrimaryBase_140fba7f4 {
    virtual ~GrenadeProjectilePrimaryBase_140fba7f4();
    char pad[0x30];
};

struct GrenadeProjectileSecondaryBase_140fba7f4 {
    virtual ~GrenadeProjectileSecondaryBase_140fba7f4();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase_140fba7f4, public GrenadeProjectileSecondaryBase_140fba7f4 {
public:
    // src: RTTI 0x140fba7f4
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable_140fba7f4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fba7f4<GrenadeProjectile>();
}   // namespace f4m_140fba7f4

// @f4 0x140fba800
namespace f4m_140fba800 {
struct GrenadeProjectilePrimaryBase_140fba800 {
    virtual ~GrenadeProjectilePrimaryBase_140fba800();
    char pad[0x38];
};

struct GrenadeProjectileSecondaryBase_140fba800 {
    virtual ~GrenadeProjectileSecondaryBase_140fba800();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase_140fba800, public GrenadeProjectileSecondaryBase_140fba800 {
public:
    // src: RTTI 0x140fba800
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable_140fba800() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fba800<GrenadeProjectile>();
}   // namespace f4m_140fba800

// @f4 0x140fba80c
namespace f4m_140fba80c {
struct GrenadeProjectilePrimaryBase_140fba80c {
    virtual ~GrenadeProjectilePrimaryBase_140fba80c();
    char pad[0x40];
};

struct GrenadeProjectileSecondaryBase_140fba80c {
    virtual ~GrenadeProjectileSecondaryBase_140fba80c();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase_140fba80c, public GrenadeProjectileSecondaryBase_140fba80c {
public:
    // src: RTTI 0x140fba80c
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable_140fba80c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fba80c<GrenadeProjectile>();
}   // namespace f4m_140fba80c

// @f4 0x140fba818
namespace f4m_140fba818 {
struct GrenadeProjectilePrimaryBase_140fba818 {
    virtual ~GrenadeProjectilePrimaryBase_140fba818();
    char pad[0x48];
};

struct GrenadeProjectileSecondaryBase_140fba818 {
    virtual ~GrenadeProjectileSecondaryBase_140fba818();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase_140fba818, public GrenadeProjectileSecondaryBase_140fba818 {
public:
    // src: RTTI 0x140fba818
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable_140fba818() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fba818<GrenadeProjectile>();
}   // namespace f4m_140fba818

// @f4 0x140fba824
namespace f4m_140fba824 {
struct GrenadeProjectilePrimaryBase_140fba824 {
    virtual ~GrenadeProjectilePrimaryBase_140fba824();
    char pad[0x50];
};

struct GrenadeProjectileSecondaryBase_140fba824 {
    virtual ~GrenadeProjectileSecondaryBase_140fba824();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase_140fba824, public GrenadeProjectileSecondaryBase_140fba824 {
public:
    // src: RTTI 0x140fba824
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable_140fba824() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fba824<GrenadeProjectile>();
}   // namespace f4m_140fba824

// @f4 0x140fba830
namespace f4m_140fba830 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class GrenadeProjectile;

void FUN_140fb8cb0(GrenadeProjectile* object);  // GrenadeProjectile's destructor

// src: RTTI (slot 0 of GrenadeProjectile's vtable, .?AVGrenadeProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GrenadeProjectile* object, unsigned int flags)
{
    FUN_140fb8cb0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fba830

// @f4 0x140fba890
namespace f4m_140fba890 {
class Object;

class Object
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
};



unsigned __int64 FUN_140fba890(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V65();
	return auiArg1;
}
}   // namespace f4m_140fba890

// @f4 0x140fba8f0
namespace f4m_140fba8f0 {
class Object;

class Object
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
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202();
	virtual void V203();
	virtual void V204();
	virtual void V205();
	virtual void V206();
	virtual void V207();
	virtual void V208();
	virtual void V209();
	virtual unsigned char V210();
	char pad08[0x1c0];
	unsigned __int64 u1c8;
};



unsigned char FUN_140fba8f0(Object* apThis)
{
	unsigned char r0 = apThis->V210();
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	if (apThis->u1c8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140fba8f0

// @f4 0x140fba9c0
namespace f4m_140fba9c0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fba9c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fba9c0

// @f4 0x140fbaa10
namespace f4m_140fbaa10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fbaa10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fbaa10

// @f4 0x140fbaa60
namespace f4m_140fbaa60 {
struct Info_140fbaa60 {
    uint8_t unk00[0x14];          
    uint32_t flags;               
};

struct Self_140fbaa60 {
    void* entry;                  
    uint8_t unk08[0x38];          
    float field40;                
    float field44;                
    float field48;                
};

struct Object_140fbaa60 {
    uint8_t unk00[0x70];          
    uint32_t flags;               
};

Info_140fbaa60* FUN_1402eea60(void* entry);
int FUN_1400791e0(void* arg);
int FUN_140079270(void* arg);

void FUN_140fbaa60(Self_140fbaa60* self, void* arg, Object_140fbaa60* mod, bool flag, float multiplier)
{
    if (self->entry != 0 && arg != 0)
    {
        void* entry = self->entry;
        Info_140fbaa60* info = FUN_1402eea60(entry);
        if (((uint8_t)(info->flags >> 1) & 1) != 0)
            self->field40 = (float)FUN_1400791e0(arg);

        info = FUN_1402eea60(self->entry);
        if (((uint8_t)(info->flags >> 3) & 1) != 0)
            self->field44 = (float)FUN_140079270(arg);

        if (flag && mod != 0)
        {
            if (((uint8_t)(mod->flags >> 0x16) & 1) != 0)
                self->field40 = multiplier * self->field40;
            if (((uint8_t)(mod->flags >> 0x15) & 1) != 0)
                self->field48 = multiplier * self->field48;
        }
    }
}
}   // namespace f4m_140fbaa60

// @f4 0x140fbab40
namespace f4m_140fbab40 {
// addr: 0x140fbab40
// src: PC_PDB_2019 0x140fbab40 (Hazard::Manager::Add)

// The engine's per-thread memory context, at offset 0x9c0 of the thread-local block.
// src: reasoned name
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

// The value a pointer handle holds when it names nothing.
extern const unsigned int DAT_1438cce04;

// A handle to one hazard: only the number the handle manager gave it.
// src: PC_PDB_2019 (BSPointerHandle<Hazard>)
class HazardHandle_140fbab40
{
public:
    HazardHandle_140fbab40();

    unsigned int handle;
};

// The engine's dynamic array of hazard handles over the heap allocator:
// the allocator's block comes first, then the count.
class HazardHandleArray_140fbab40
{
public:
    unsigned int Find(const HazardHandle_140fbab40& arItem) const
    {
        unsigned int uiIndex = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < base.size && uiIndex == static_cast<unsigned int>(-1); ++i)
        {
            if (static_cast<HazardHandle_140fbab40*>(allocator.data)[i].handle == arItem.handle)
                uiIndex = i;
        }
        return uiIndex;
    }

    void Push(const HazardHandle_140fbab40& arItem)
    {
        unsigned int uiAdded = base.AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&allocator), allocator.capacity,
            sizeof(HazardHandle_140fbab40));
        if (uiAdded != static_cast<unsigned int>(-1))
        {
            HazardHandle_140fbab40* pItem =
                &static_cast<HazardHandle_140fbab40*>(allocator.data)[uiAdded];
            if (pItem)
                pItem->handle = arItem.handle;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A hazard reference: the form part, then the handle-counted part.
// src: PC_PDB_2019 (Hazard)
class Hazard_140fbab40
{
public:
    unsigned char formData[0x20];    // 0x00
    void* pRefObjectVtable;          // 0x20
    unsigned int uiRefCount;         // 0x28
};

// The hazard manager.
// src: PC_PDB_2019 (Hazard::Manager)
class HazardManager_140fbab40
{
public:
    void FUN_140fbab40(Hazard_140fbab40* apHazard);

    void* pUnk00;                                // 0x00
    HazardHandleArray_140fbab40 listData;        // 0x08
};

// Creates a handle for a hazard through its handle manager.
// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Hazard>::CreateHandle)
HazardHandle_140fbab40 FUN_140c5ee30(Hazard_140fbab40* apHazard);

// Sets the thread's memory context until it is put back.
// src: reasoned name
class ThreadMemoryContextScope_140fbab40
{
public:
    explicit ThreadMemoryContextScope_140fbab40(unsigned int aContext)
        : m_savedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = aContext; }
    void Leave() { DAT_146a8c9c0 = m_savedContext; }

private:
    unsigned int m_savedContext;
};

// Registers a hazard with the manager: it takes a handle for the hazard and puts it in the list, once.
// src: PC_PDB_2019 0x140fbab40
void HazardManager_140fbab40::FUN_140fbab40(Hazard_140fbab40* apHazard)
{
    ThreadMemoryContextScope_140fbab40 contextScope(0x5B);
    if (apHazard && (apHazard->uiRefCount & 0x3FF) != 0)
    {
        HazardHandle_140fbab40 hHandle = FUN_140c5ee30(apHazard);
        const HazardHandle_140fbab40 hCopy = hHandle;
        if (hCopy.handle != DAT_1438cce04 &&
            listData.Find(hCopy) == static_cast<unsigned int>(-1))
            listData.Push(hCopy);
    }
    contextScope.Leave();
}
}   // namespace f4m_140fbab40

// @f4 0x140fbac50
namespace f4m_140fbac50 {
// src: RTTI and modding community
class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t GetRefCount() const { return NiRefObject::GetRefCount() & 0x3FF; }
};

// src: PC_PDB_2019 base of Hazard
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 0x140fbac50
class Hazard : public TESObjectREFR
{
public:
    class Manager;
};

// src: PC_PDB_2019 0x140c5ee30
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value; // src: reasoned name for the encoded handle
};

// src: PC_PDB_2019 0x140c5ee30
template <class T, class UntypedHandle>
class BSPointerHandle
{
public:
    explicit BSPointerHandle(uint32_t value) { handle.value = value; }
    bool operator==(const BSPointerHandle& other) const
    {
        return handle.value == other.handle.value;
    }

private:
    UntypedHandle handle; // src: reasoned name for handle storage
};

class HandleManager; // src: PC_PDB_2019 0x140c5ee30

// src: PC_PDB_2019 0x140c5ee30
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* object) throw(); // Q14: The scoped memory context has no exception cleanup.
};

extern const uint32_t DAT_1438cce04;

// src: PC_PDB_2019 0x140fbac50
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](size_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// src: PC_PDB_2019 0x140fbac50
struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Policy>
struct BSTSingletonSDM
{
    bool singletonInitialized; // src: reasoned name for singleton state
};

// src: PC_PDB_2019 0x140fbac50
class Hazard::Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void Remove(Hazard* apHazard);

private:
    // src: reasoned name for the bounds-checked array removal
    void RemoveAt(uint32_t index)
    {
        if (index < listData.size)
            RemoveAtChecked(index);
    }

    // src: PC_PDB_2019 0x140fbb120
    void RemoveAtChecked(uint32_t index) throw(); // Q14: The scoped memory context has no exception cleanup.
    BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> listData;
};

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext
{
public:
    explicit AutoMemContext(uint32_t context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    uint32_t previousContext;
};

// src: reasoned name for the handle lookup with a null-handle fallback
template <class T>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetPointerHandle(T* object)
{
    if (object->BSHandleRefObject::GetRefCount() == 0)
        return BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(DAT_1438cce04);
    return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
}

// src: PC_PDB_2019 0x140fbcce0
template <class Element, class Key>
struct ArrayEqualFunctor
{
    bool operator()(const Element& element, const Key& key) const
    {
        const Element listedHandle = element;
        const Element& keyHandle = GetPointerHandle(key);
        return keyHandle == listedHandle;
    }
};

// src: PC_PDB_2019 0x140fbcce0
template <class Element, class Equal, class Allocator, class Key>
inline uint32_t Find(const BSTArray<Element, Allocator>& array, const Key& key,
                     uint32_t start, const Equal& equal)
{
    const uint32_t count = array.size;
    uint32_t foundIndex = UINT32_MAX;
    for (uint32_t index = start; index < count && foundIndex == UINT32_MAX; ++index)
    {
        if (equal(array[index], key))
            foundIndex = index;
    }
    return foundIndex;
}

// src: PC_PDB_2019 0x140fbac50
void Hazard::Manager::Remove(Hazard* apHazard)
{
    AutoMemContext memoryContext(0x5B);
    if (apHazard)
    {
        typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;
        RemoveAt(Find(listData, apHazard, 0, ArrayEqualFunctor<HazardHandle, Hazard*>()));
    }
}
}   // namespace f4m_140fbac50

// @f4 0x140fbadc0
namespace f4m_140fbadc0 {
extern float DAT_145b5b6d0;
void FUN_140fbade0(void*, float);

void FUN_140fbadc0(void* apArg1)
{
    FUN_140fbade0(apArg1, DAT_145b5b6d0);
}
}   // namespace f4m_140fbadc0
