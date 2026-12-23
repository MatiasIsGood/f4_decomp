// src/f4staging/f4blk_140bd0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140bdf2d0
namespace f4m_140bdf2d0 {
struct Target {
    void FUN_1401e7f50();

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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    void* unk88;
    void* unk90;
};

struct Request {
    void FUN_140be6b00();

    uint64_t unk00;
    uint64_t unk08;
    Target* target;
};

struct Manager {
    void FUN_140d5e1f0(Target** target);
};

extern Manager* DAT_145ac64f0;

struct Handler {
    uint32_t FUN_140bdf2d0(Request* request);
};

// Handles a request: a target with nothing attached at 0x88 and 0x90 is first prepared and handed to the manager;
// the request is then finished. Always returns 1.
uint32_t Handler::FUN_140bdf2d0(Request* request)
{
    Target* target = request->target;
    if (!target->unk88 && !target->unk90) {
        target->FUN_1401e7f50();
        DAT_145ac64f0->FUN_140d5e1f0(&request->target);
    }
    request->FUN_140be6b00();
    return 1;
}
}   // namespace f4m_140bdf2d0

// @f4 0x140bdf330
namespace f4m_140bdf330 {
void FUN_1401e7f50(char*);
void FUN_140d5e1f0(char*, char*);
void FUN_140be6b00(char*);
extern char* DAT_145ac64f0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bdf330(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x88));
    if (value2 == 0) {
        char* value3 = *reinterpret_cast<char**>((value1 + 0x90));
        if (value3 == 0) {
            FUN_1401e7f50(value1);
            char* value5 = DAT_145ac64f0;
            FUN_140d5e1f0(value5, (arg0 + 0x10));
        }
    }
    FUN_140be6b00(arg0);
    return 1;
}
}   // namespace f4m_140bdf330

// @f4 0x140bdf3c0
namespace f4m_140bdf3c0 {
class BGSPerk;
class ActorValueInfo;
class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray {
public:
    void* pScrapHeap;
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;

    T& operator[](uint32_t auiIndex) { return pData[auiIndex]; }
};

struct ResistanceValue {
    float fValue;
    bool bFlag;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(ActorValueInfo* apInfo);
};

class Actor {
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    ActorValueOwner kValueOwner;
    uint8_t GetPerkRank(const BGSPerk* apPerk);
};

struct PerkHolder {   // name guessed: only the perk pointer at +0x20 is used
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    BGSPerk* pPerk;
};

struct ResistanceInfo {
    ActorValueInfo* pActorValue;
    PerkHolder* pPerkHolder;
    uint32_t uiIndex;
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& akArray, const T& akValue);

struct lambda_dee02a397cf3aad6ed936790e55f2f43 {
    BSTArray<unsigned int, BSScrapArrayAllocator>& rkIndices;
    BSTArray<ResistanceValue, BSScrapArrayAllocator>& rkValues;
    Actor*& rpActor;

    void operator()(ResistanceInfo& arResistanceMap) const;
};

// src: PC_PDB_2019 0x140bdf3c0
void lambda_dee02a397cf3aad6ed936790e55f2f43::operator()(ResistanceInfo& arResistanceMap) const
{
    if (arResistanceMap.pActorValue) {
        AddUnique(rkIndices, arResistanceMap.uiIndex);
        rkValues[arResistanceMap.uiIndex].fValue += rpActor->kValueOwner.GetValue(arResistanceMap.pActorValue);
        if (arResistanceMap.pPerkHolder && arResistanceMap.pPerkHolder->pPerk) {
            rkValues[arResistanceMap.uiIndex].bFlag = rpActor->GetPerkRank(arResistanceMap.pPerkHolder->pPerk) != 0;
        }
    }
}
}   // namespace f4m_140bdf3c0

// @f4 0x140bdf490
namespace f4m_140bdf490 {
struct Object;
struct Object3;

extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];
extern "C" void* DAT_1458e2a30;

extern "C" void FUN_141b0f450(void*, void*);
extern "C" void* FUN_141b0efd0(void*, int, int, int);
extern "C" Object* FUN_140fdf800(void*);
extern "C" void FUN_140bd5bf0(Object*, void*);
extern "C" bool FUN_140699520(int);
extern "C" void FUN_140fbe050(Object3*, void*);
extern "C" void FUN_1402bfcd0(void*);
extern "C" void FUN_140fe2070(void*, Object*);

struct Object3
{
    uint8_t pad0[0xc4];
    int flags;
};

struct Object
{
    long refCount;
    uint8_t pad4[0x1c];
    Object3 hitData;
};

struct ActionInfo
{
    uint8_t pad0[0x18];
    int action;
};

int FUN_140bdf490(void* apThis, ActionInfo* apAction)
{
    void* allocation;
    Object* command;

    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }

    allocation = FUN_141b0efd0(DAT_1438cc980, 0x130, 0, 0);
    if (allocation != 0)
    {
        command = FUN_140fdf800(allocation);
        if (command != 0)
        {
            _InterlockedIncrement(&command->refCount);
        }
    }
    else
    {
        command = 0;
    }

    FUN_140bd5bf0(command, apAction);

    if (FUN_140699520(apAction->action))
    {
        Object3* hitData = &command->hitData;
        apThis = command;
        hitData->flags |= 0x3000;
        if (command != 0)
        {
            _InterlockedIncrement(&command->refCount);
        }
        FUN_140fbe050(hitData, &apThis);
        FUN_1402bfcd0(apThis);
    }

    FUN_140fe2070(DAT_1458e2a30, command);
    FUN_1402bfcd0(command);
    return 1;
}
}   // namespace f4m_140bdf490

// @f4 0x140bdf570
namespace f4m_140bdf570 {
extern void* DAT_1458e2a30;
void FUN_140fe3f00(void*);

int FUN_140bdf570()
{
    FUN_140fe3f00(DAT_1458e2a30);
    return 1;
}
}   // namespace f4m_140bdf570

// @f4 0x140bdf590
namespace f4m_140bdf590 {
extern void* DAT_1458e2a30;
void FUN_140fe3f00(void*);

int FUN_140bdf590()
{
    FUN_140fe3f00(DAT_1458e2a30);
    return 1;
}
}   // namespace f4m_140bdf590

// @f4 0x140bdf5f0
namespace f4m_140bdf5f0 {
// The handle lookup.  src: traced callee
extern "C" bool FUN_140023870(const void* ahActor, void* apOut);

// The actor teardown.  src: traced callee
extern "C" void FUN_140d6e250(void* p);

// The handle-refcount base's v-table; slot 1 releases it.  src: reasoned name
struct BaseVTable {
    void* m_pad000;
    void (*m_pMethod1)(void* self);   // +0x08
};

// The intrusive handle-refcount base.  src: reasoned name
struct Base {
    BaseVTable* m_pVTable;      // +0x00
    volatile long m_refCount;   // +0x08
};

// The actor: the handle-refcount base is at +0x20.  src: reasoned name
class Actor {
public:
    uint8_t m_pad000[0x20];
    Base m_handleRef;   // +0x20
};

// The closure.  src: PC_PDB_2019 0x140bdf5f0 (lambda_ad3e34fb)
struct Lambda {
    bool operator()(const void* ahActor) const;
};

// Looks the actor up, stops its looping fire sounds and releases it.
bool Lambda::operator()(const void* ahActor) const
{
    Actor* spactor = 0;
    FUN_140023870(ahActor, &spactor);

    Actor* p = spactor;
    if (p)
    {
        FUN_140d6e250(p);

        Base* b = (Base*)((char*)p + 0x20);
        if ((_InterlockedDecrement(&b->m_refCount) & 0x3ff) == 0)
            b->m_pVTable->m_pMethod1(b);
    }

    return true;
}
}   // namespace f4m_140bdf5f0

// @f4 0x140bdf650
namespace f4m_140bdf650 {
// The object lookup.  src: traced callee
extern "C" void FUN_140023870(void* a1, void* out);

// The object teardown.  src: traced callee
extern "C" void FUN_140d6e250(void* p);

// The refcounted base's virtual table; slot 1 releases it.  src: reasoned name
struct BaseVTable {
    void* m_pad000;
    void (*m_pMethod1)(void* self);   // +0x08
};

// The refcounted base.  src: reasoned name
struct Base {
    BaseVTable* m_pVTable;      // +0x00
    volatile long m_refCount;   // +0x08
};

// The looked-up object.  src: reasoned name
struct Local {
    uint8_t m_pad000[0x20];
    Base m_base;   // +0x20
};

// Looks the object up and releases it.  src: reasoned name
bool FUN_140bdf650(void* a1)
{
    Local* local = 0;
    FUN_140023870(a1, &local);

    if (local)
    {
        Local* p = local;
        FUN_140d6e250(p);

        Base* b = &p->m_base;
        if ((_InterlockedDecrement(&b->m_refCount) & 0x3ff) == 0)
            b->m_pVTable->m_pMethod1(b);
    }

    return true;
}
}   // namespace f4m_140bdf650

// @f4 0x140bdf6d0
namespace f4m_140bdf6d0 {
uint64_t FUN_140bd4740(uint64_t, uint8_t);

bool FUN_140bdf6d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_140bd4740(arg2, 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(callResult1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
    return value5 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140bdf6d0

// @f4 0x140bdf720
namespace f4m_140bdf720 {
struct Object;
struct Arg1;
class Type2_0;
struct Local8;
struct Type4_0;

struct Object
{
	Type4_0* p0;
};

struct Arg1
{
	Type2_0* p0;
};

class Type2_0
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
	virtual unsigned char V199();
};

struct Local8
{
	char pad00[0x8];
};

struct Type4_0
{
	unsigned char u0;
};

unsigned __int64 FUN_140411410(Type2_0*, void*);
unsigned char FUN_140bd48b0(unsigned __int64, unsigned char);

unsigned int FUN_140bdf720(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	Type2_0* v0 = apArg1->p0;
	if (v0)
	{
	unsigned char r0 = v0->V199();
	unsigned __int64 v1;
	v1 = r0;
	if ((unsigned char)r0)
	{
	unsigned __int64 r1 = FUN_140411410(apArg1->p0, &kLocal8);
	unsigned char r2 = FUN_140bd48b0(r1, 1);
	apThis->p0->u0 = (unsigned char)r2;
	v1 = r2;
	}
	}
	return !apThis->p0->u0;
}
}   // namespace f4m_140bdf720

// @f4 0x140bdf790
namespace f4m_140bdf790 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bdf790(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bdf790

// @f4 0x140bdf810
namespace f4m_140bdf810 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bdf810(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bdf810

// @f4 0x140bdf890
namespace f4m_140bdf890 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bdf890(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bdf890

// @f4 0x140bdf910
namespace f4m_140bdf910 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bdf910(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bdf910

// @f4 0x140bdf990
namespace f4m_140bdf990 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bdf990(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bdf990

// @f4 0x140bdfa20
namespace f4m_140bdfa20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bdfa20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bdfa20

// @f4 0x140bdfa70
namespace f4m_140bdfa70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bdfa70(ManagedObject* const& object)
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
}   // namespace f4m_140bdfa70

// @f4 0x140bdfaf0
namespace f4m_140bdfaf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140bdfaf0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bdfaf0

// @f4 0x140bdfb10
namespace f4m_140bdfb10 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bdfb10(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bdfb10

// @f4 0x140bdfb40
namespace f4m_140bdfb40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bdfb40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bdfb40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bdfb40* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140bdfb40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140bdfb40(void* context, Entry140bdfb40** item)
{
    EntryManager140bdfb40* manager = DAT_1458cd0a0;
    Entry140bdfb40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bdfb40

// @f4 0x140bdfb90
namespace f4m_140bdfb90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bdfb90(ManagedObject* const& object)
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
}   // namespace f4m_140bdfb90

// @f4 0x140bdfbf0
namespace f4m_140bdfbf0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140bdfbf0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140bdfbf0

// @f4 0x140bdfc10
namespace f4m_140bdfc10 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bdfc10(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140bdfc10

// @f4 0x140bdfc40
namespace f4m_140bdfc40 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140bdfc40(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140bdfc40

// @f4 0x140bdfc60
namespace f4m_140bdfc60 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bdfc60(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140bdfc60

// @f4 0x140bdfd10
namespace f4m_140bdfd10 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140bdfd10(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140bdfd10

// @f4 0x140bdfd50
namespace f4m_140bdfd50 {
void FUN_1400115b0(void* apArg1);

int FUN_140bdfd50(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140bdfd50

// @f4 0x140bdfd80
namespace f4m_140bdfd80 {
uint8_t FUN_140fc91c0(char*);
uint32_t FUN_140bd5230(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bdfd80(char* arg0, char* arg1)
{
    uint8_t result1 = FUN_140fc91c0(arg1);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        return FUN_140bd5230(value2, arg1);
    }
    return 1;
}
}   // namespace f4m_140bdfd80

// @f4 0x140bdfde0
namespace f4m_140bdfde0 {
struct Object;
struct Arg1;
class Type2_0;
struct Type3_0;
struct Local18;
struct Type5_0;

struct Object
{
	Type3_0* p0;
};

struct Arg1
{
	Type2_0* p0;
};

class Type2_0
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
	virtual unsigned char V199();
};

struct Type3_0
{
	Type5_0* p0;
};

struct Local18
{
	char pad00[0x8];
};

struct Type5_0
{
	unsigned char u0;
};

unsigned char FUN_140fc91c0(Arg1*);
unsigned __int64 FUN_140411410(Type2_0*, void*);
unsigned char FUN_140bd48b0(unsigned __int64, unsigned char);

unsigned int FUN_140bdfde0(Object* apThis, Arg1* apArg1)
{
	Local18 kLocal18;
	unsigned char r0 = FUN_140fc91c0(apArg1);
	if ((unsigned char)r0)
	{
	Type3_0* v0 = apThis->p0;
	Type2_0* v1 = apArg1->p0;
	unsigned __int64 v3;
	v3 = r0;
	if (v1)
	{
	unsigned char r1 = v1->V199();
	unsigned __int64 v2;
	v2 = r1;
	if ((unsigned char)r1)
	{
	unsigned __int64 r2 = FUN_140411410(apArg1->p0, &kLocal18);
	unsigned char r3 = FUN_140bd48b0(r2, 1);
	v0->p0->u0 = (unsigned char)r3;
	v2 = r3;
	}
	v3 = v2;
	}
	return !v0->p0->u0;
	}
	return 1;
}
}   // namespace f4m_140bdfde0

// @f4 0x140bdfe80
namespace f4m_140bdfe80 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140bdfe80(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140bdfe80

// @f4 0x140bdff30
namespace f4m_140bdff30 {
struct Object;
class Type1_80;

struct Object
{
	char pad00[0x80];
	Type1_80* p80;
};

class Type1_80
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
};

unsigned __int64 FUN_14083e170(Object*);
void FUN_14083f930(unsigned __int64, unsigned __int64);
void FUN_14083ddf0(Object*, unsigned __int64, float);

void FUN_140bdff30(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	Type1_80* v0 = apThis->p80;
	if (v0)
	{
	v0->V3();
	}
	unsigned __int64 r1 = FUN_14083e170(apThis);
	unsigned __int64 v1 = r1;
	FUN_14083f930(v1, auiArg1);
	FUN_14083ddf0(apThis, v1, afArg2);
}
}   // namespace f4m_140bdff30

// @f4 0x140bdffa0
namespace f4m_140bdffa0 {
struct Object;
class Type1_80;

struct Object
{
	char pad00[0x80];
	Type1_80* p80;
};

class Type1_80
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
};

unsigned __int64 FUN_14083e140(Object*);
void FUN_14083f390(unsigned __int64, unsigned __int64);
void FUN_14083ddf0(Object*, unsigned __int64, float);

void FUN_140bdffa0(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	Type1_80* v0 = apThis->p80;
	if (v0)
	{
	v0->V3();
	}
	unsigned __int64 r1 = FUN_14083e140(apThis);
	unsigned __int64 v1 = r1;
	FUN_14083f390(v1, auiArg1);
	FUN_14083ddf0(apThis, v1, afArg2);
}
}   // namespace f4m_140bdffa0
