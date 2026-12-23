// src/f4staging/f4blk_140c60000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x140c620b0
namespace f4m_140c620b0 {
extern "C" void* DAT_142d2fe98;
extern "C" void FUN_140c4fe80(void* self, void* visitor);

struct AttachLightHitEffectVisitor_140c620b0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" void* FUN_140c620b0(void* self, void* arg)
{
    AttachLightHitEffectVisitor_140c620b0 visitor;
    visitor.vtable = &DAT_142d2fe98;
    visitor.unk08 = reinterpret_cast<uint64_t>(arg);
    visitor.unk18 = 1;
    visitor.unk10 = 0;
    FUN_140c4fe80(self, &visitor);
    void* result = 0;
    if (visitor.unk18 != 0) {
        result = reinterpret_cast<void*>(visitor.unk10);
    }
    return result;
}
}   // namespace f4m_140c620b0

// @f4 0x140c62110
namespace f4m_140c62110 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c62110(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c62110

// @f4 0x140c62190
namespace f4m_140c62190 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c62190(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c62190

// @f4 0x140c62210
namespace f4m_140c62210 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c62210(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c62210

// @f4 0x140c622a0
namespace f4m_140c622a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c622a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c622a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c622a0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c622a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c622a0(void* context, Entry140c622a0** item)
{
    EntryManager140c622a0* manager = DAT_1438ccfd0;
    Entry140c622a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c622a0

// @f4 0x140c622f0
namespace f4m_140c622f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c622f0(ManagedObject* const& object)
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
}   // namespace f4m_140c622f0

// @f4 0x140c62370
namespace f4m_140c62370 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c62370(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c62370

// @f4 0x140c62390
namespace f4m_140c62390 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c62390(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c62390

// @f4 0x140c623c0
namespace f4m_140c623c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c623c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c623c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c623c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c623c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c623c0(void* context, Entry140c623c0** item)
{
    EntryManager140c623c0* manager = DAT_1458cd0a0;
    Entry140c623c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c623c0

// @f4 0x140c62410
namespace f4m_140c62410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c62410(ManagedObject* const& object)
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
}   // namespace f4m_140c62410

// @f4 0x140c62470
namespace f4m_140c62470 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c61aa0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c62470(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c61aa0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c62470

// @f4 0x140c624e0
namespace f4m_140c624e0 {
class TESObjectREFR;

void FUN_140c62470(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c624e0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c624e0()
{
    unk18++;
    FUN_140c62470(this);
    unk18--;
}
}   // namespace f4m_140c624e0

// @f4 0x140c62500
namespace f4m_140c62500 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c62470(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c62500(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c62470(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c62500

// @f4 0x140c62580
namespace f4m_140c62580 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x98];
	NiRefObject* p98;
};
void FUN_140c4e550(Object* apThis);

void FUN_140c62580(Object* apThis)
{
	if (NiRefObject* p98 = apThis->p98)
	{
		if (_InterlockedDecrement(&p98->m_uiRefCount) == 0)
			p98->DeleteThis();
	}
	FUN_140c4e550(apThis);
}
}   // namespace f4m_140c62580

// @f4 0x140c625b0
namespace f4m_140c625b0 {
// src: PC_PDB_2019 0x140c625b0

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class NiAVObject {
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot40();
    virtual void ReservedSlot41();
    virtual void ReservedSlot42();
    virtual void ReservedSlot43();
    virtual void ReservedSlot44();
    virtual void ReservedSlot45();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
};

class ReferenceEffect {
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot40();
    virtual void ReservedSlot41();
    virtual void ReservedSlot42();
    virtual void ReservedSlot43();
    virtual void ReservedSlot44();
    virtual void ReservedSlot45();
    virtual void ReservedSlot46();
    virtual void ReservedSlot47();
    virtual void ReservedSlot48();
    virtual void ReservedSlot49();
    virtual void ReservedSlot50();
    virtual void ReservedSlot51();
    virtual void ReservedSlot52();
    virtual void ReservedSlot53();
    virtual void ReservedSlot54();
    virtual void ReservedSlot55();
    virtual void ReservedSlot56();
    virtual void ReservedSlot57();
    virtual void ReservedSlot58();
    virtual void ReservedSlot59();
    virtual void ReservedSlot60();
    virtual void ReservedSlot61();
    virtual void ReservedSlot62();
    virtual void ReservedSlot63();
    virtual void ReservedSlot64();
    virtual NiAVObject* GetAttachRoot();
    virtual bool IsAttached();
};

extern BSFixedString DAT_1458d4f30;
namespace {
class AttachLightHitEffectVisitor {
public:
    virtual BSContainer::ForEachResult operator()(ReferenceEffect& effect);
    NiAVObject* excludedObject;
    NiAVObject* attachObject;
    bool allAttached;
};

BSContainer::ForEachResult AttachLightHitEffectVisitor::operator()(ReferenceEffect& effect)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (effect.IsAttached()) {
        NiAVObject* object = effect.GetAttachRoot();
        NiAVObject* found = object->GetObjectByName(DAT_1458d4f30);
        if (found)
            object = found;
        if (object && object != excludedObject)
            attachObject = object;
        if (attachObject)
            result = BSContainer::kStop;
    } else {
        allAttached = false;
    }
    return result;
}
}
}   // namespace f4m_140c625b0

// @f4 0x140c62630
namespace f4m_140c62630 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachHitEffectVisitor@ActiveEffect@@)
class ActiveEffect {
public:
    class ForEachHitEffectVisitor {
    public:
        virtual ~ForEachHitEffectVisitor() {}
    };
};

// src: RTTI (.?AVAttachLightHitEffectVisitor@?A0xe65fc748@@; in an anonymous namespace in the original)
class AttachLightHitEffectVisitor : public ActiveEffect::ForEachHitEffectVisitor {
public:
    virtual ~AttachLightHitEffectVisitor() {}
};

// src: RTTI (slot 0 of AttachLightHitEffectVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AttachLightHitEffectVisitor* object, unsigned int flags)
{
    object->AttachLightHitEffectVisitor::~AttachLightHitEffectVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c62630

// @f4 0x140c62680
namespace f4m_140c62680 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_140c4e550(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140c62680(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[19]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    FUN_140c4e550(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140c62680

// @f4 0x140c62790
namespace f4m_140c62790 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d2fed8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_140c62790();
};
// Base class constructor.
void FUN_140c4e360(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_140c62790()
{
    FUN_140c4e360(this);
    vftable = DAT_142d2fed8;
    return this;
}
}   // namespace f4m_140c62790

// @f4 0x140c627c0
namespace f4m_140c627c0 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d2fed8[];
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* FUN_140c4e360(void* mem, void* a, void* b, void* c);
}

struct _140c627c0_Tls {
    uint32_t prev;
    _140c627c0_Tls(uint32_t v) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    ~_140c627c0_Tls() { DAT_146a8c9c0 = prev; }
};

struct _140c627c0_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c627c0(void* a, void* b, void* c) {
    _140c627c0_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c627c0_Obj* obj = (_140c627c0_Obj*)FUN_141b0efd0(DAT_1438cc980, 0x98, 0, false);
    if (obj) {
        FUN_140c4e360(obj, a, b, c);
        obj->vtbl = DAT_142d2fed8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c627c0

// @f4 0x140c62880
namespace f4m_140c62880 {
struct Lock{char level;unsigned char field01;unsigned short field02;unsigned field04;void* field08;unsigned char flags;void FUN_1400b7e10(bool);};struct Parent{Lock* FUN_14047fee0();Lock* FUN_14047fd20();void FUN_1403edba0();};struct Target{virtual void v0();virtual void v1();virtual Parent* GetParent();virtual bool IsActor();};struct Effect{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Target* target;void FUN_140c4ede0(bool);float FUN_140c4eb90();void FUN_140c62880();};void Effect::FUN_140c62880(){Parent* parent=target->GetParent();if(!parent || target->IsActor())return;Lock* lock=parent->FUN_14047fee0();if(lock && (!(lock->flags&2)||(lock->flags&1))){FUN_140c4ede0(false);return;}lock=parent->FUN_14047fd20();lock->level=(char)FUN_140c4eb90();lock->field08=0;lock->flags=2;lock->FUN_1400b7e10(true);parent->FUN_1403edba0();}
}   // namespace f4m_140c62880

// @f4 0x140c62930
namespace f4m_140c62930 {
class MagicTarget
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void* Unknown02();
    virtual bool Unknown03();
};

struct CheckTargetArgs
{
    MagicTarget* pTarget;   // 0x00
    char pad008[0x28];
};

extern "C" bool FUN_1403f3850(int a1);

// src: PC_PDB_2019 0x140c62930
bool FUN_140c62930(CheckTargetArgs& arArgs)
{
    if (arArgs.pTarget->Unknown02() != NULL && !arArgs.pTarget->Unknown03())
    {
        if (FUN_1403f3850(0x20) || FUN_1403f3850(0x1f))
            return true;
    }
    return false;
}
}   // namespace f4m_140c62930

// @f4 0x140c629a0
namespace f4m_140c629a0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c629a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c629a0

// @f4 0x140c62a20
namespace f4m_140c62a20 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c62a20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c62a20

// @f4 0x140c62ab0
namespace f4m_140c62ab0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c62ab0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c62ab0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c62ab0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c62ab0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c62ab0(void* context, Entry140c62ab0** item)
{
    EntryManager140c62ab0* manager = DAT_1438ccfd0;
    Entry140c62ab0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c62ab0

// @f4 0x140c62b00
namespace f4m_140c62b00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c62b00(ManagedObject* const& object)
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
}   // namespace f4m_140c62b00

// @f4 0x140c62b80
namespace f4m_140c62b80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c62b80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c62b80

// @f4 0x140c62ba0
namespace f4m_140c62ba0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c62ba0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c62ba0

// @f4 0x140c62c00
namespace f4m_140c62c00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class LockEffect;

void FUN_140c4e550(LockEffect* object);  // LockEffect's destructor

// src: RTTI (slot 0 of LockEffect's vtable, .?AVLockEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LockEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c62c00

// @f4 0x140c62cf0
namespace f4m_140c62cf0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c62cf0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c62cf0

// @f4 0x140c62d40
namespace f4m_140c62d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c62d40(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c62d40

// @f4 0x140c62d90
namespace f4m_140c62d90 {
// addr: 0x140c62d90
// src: reasoned from PC_PDB_2019 0x140c62d90

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext_140c62d90 {
public:
    explicit ScopedMemoryContext_140c62d90(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext_140c62d90() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

void FUN_141b10fd0(void* apAllocator) throw();
void FUN_141b10d00(void* apBase) throw();

class MagicCaster_140c62d90;

// The virtual function table of MagicCaster.
extern void (*DAT_142d30108[])(MagicCaster_140c62d90* apCaster) throw();

// Holds the virtual function table pointer, set before the members are built.
struct MagicCasterBase_140c62d90 {
    MagicCasterBase_140c62d90() { pVirtuals = DAT_142d30108; }

    void (**pVirtuals)(MagicCaster_140c62d90* apCaster) throw();
};

struct SoundArrayAllocator_140c62d90 {
    SoundArrayAllocator_140c62d90() { FUN_141b10fd0(this); }

    BSTArrayHeapAllocator allocator;
};

struct SoundArrayBase_140c62d90 {
    SoundArrayBase_140c62d90() { FUN_141b10d00(this); }

    BSTArrayBase base;
};

// BSTArray of sound handles.
struct SoundArray_140c62d90 : SoundArrayAllocator_140c62d90, SoundArrayBase_140c62d90 {};

bool FUN_140c69ed0(SoundArray_140c62d90* apArray, uint32_t auiSize) throw();

struct ObjectRefHandle_140c62d90 {
    ObjectRefHandle_140c62d90() : uiHandle(0) {}

    uint32_t uiHandle;
};

class MagicItem_140c62d90;

class MagicCaster_140c62d90 : public MagicCasterBase_140c62d90 {
public:
    MagicCaster_140c62d90();

    void ClearCurrentSpell() throw() {
        pCurrentSpell = 0;
        fNextTargetUpdate = 0.0f;
        fCastingTimer = 0.0f;
        fCurrentSpellCost = 1.0f;
        eState = 0;
        pVirtuals[17](this);
    }

    SoundArray_140c62d90 hSounds;
    ObjectRefHandle_140c62d90 hDesiredTarget;
    MagicItem_140c62d90* pCurrentSpell;
    int eState;
    float fCastingTimer;
    float fCurrentSpellCost;
    float fMagnitudeOverride;
    float fNextTargetUpdate;
    float fProjectileTimer;
};

MagicCaster_140c62d90::MagicCaster_140c62d90() : eState(0), fMagnitudeOverride(0.0f), fNextTargetUpdate(0.0f), fProjectileTimer(0.0f) {
    ScopedMemoryContext_140c62d90 memoryContext(0x5c);
    ClearCurrentSpell();
    fCurrentSpellCost = 1.0f;
    FUN_140c69ed0(&hSounds, 5);
}
}   // namespace f4m_140c62d90

// @f4 0x140c62e60
namespace f4m_140c62e60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char DAT_142d30108[];
unsigned char FUN_141ac81f0(void*);
void FUN_141ac88c0(void*, unsigned char);
void FUN_141b10fc0(void*);
void FUN_141b111f0(Object3*);
void FUN_141b11250(Object3*);

void FUN_140c62e60(Object* apArg1)
{
    apArg1->m0 = DAT_142d30108;
    int cur = 0;
    do
    {
        Object2* sub = (Object2*)&apArg1->m8;
        if ((FUN_141ac81f0((uint8_t*)sub->m0 + (((unsigned __int64)(unsigned int)cur) * 8))) != 0)
        {
            FUN_141ac88c0((uint8_t*)sub->m0 + (((unsigned __int64)(unsigned int)cur) * 8), 1);
        }
        cur = cur + 1;
    } while ((cur) <= 4);
    Object3* sub2 = (Object3*)&apArg1->m8;
    if (sub2->m0 != 0)
    {
        FUN_141b111f0(sub2);
        sub2->m10 = 0;
    }
    FUN_141b10fc0(&sub2->m10);
    FUN_141b11250(sub2);
}
}   // namespace f4m_140c62e60
