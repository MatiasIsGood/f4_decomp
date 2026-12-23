// src/f4staging/f4blk_140820000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <atomic>

// @f4 0x140821070
namespace f4m_140821070 {
// src: reasoned name. An object tested through virtual slot 1.
class SlotOneTested {
public:
    virtual void Unk00();
    virtual bool Test();  // 01 (reasoned name)
};

// src: reasoned name. A visitor remembering whether an object passed.
struct FirstPassedVisitor {
    bool found;  // 00
};

// src: reasoned name (one instance of a visitor template). Remembers whether an object passes the test; asks for the
// next one until one has.
uint32_t FUN_140821070(FirstPassedVisitor* visitor, SlotOneTested** object)
{
    if (*object) {
        visitor->found = visitor->found || (*object)->Test();
    }
    return visitor->found == false;
}
}   // namespace f4m_140821070

// @f4 0x1408210c0
namespace f4m_1408210c0 {
struct Object_1408210c0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual bool Check();
};

struct Visitor_1408210c0
{
    bool found;

    int FUN_1408210c0(Object_1408210c0** entry);
};

int Visitor_1408210c0::FUN_1408210c0(Object_1408210c0** entry)
{
    Object_1408210c0* object = *entry;
    if (object)
        found = found || object->Check();
    return 1;
}
}   // namespace f4m_1408210c0

// @f4 0x140821110
namespace f4m_140821110 {
// src: reasoned name. An object tested through virtual slot 3.
class SlotThreeTested {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool Test();  // 03 (reasoned name)
};

// src: reasoned name. A visitor remembering whether any object passed.
struct AnyPassedVisitor {
    bool any;  // 00
};

// src: reasoned name (one instance of a visitor template). Remembers whether any object passes the test; always
// asks for the next one.
uint32_t FUN_140821110(AnyPassedVisitor* visitor, SlotThreeTested** object)
{
    if (*object) {
        visitor->any = visitor->any || (*object)->Test();
    }
    return 1;
}
}   // namespace f4m_140821110

// @f4 0x140821160
namespace f4m_140821160 {
// src: reasoned name. The items visited (virtual slot 5).
class VisitedSlot5_140821160 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Visit(void* argument);  // 05 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor_140821160 {
    void* argument;  // 00
    bool visited;  // 08
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t FUN_140821160(VisitFunctor_140821160* functor, VisitedSlot5_140821160* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821160

// @f4 0x140821190
namespace f4m_140821190 {
// src: reasoned name. An item whose virtual slot 6 is run by the visitor.
class FlaggedVisitItem {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Run();  // 06 (reasoned name)
};

// src: reasoned name. A visitor that runs each item and records that it saw one.
struct FlaggedRunVisitor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a visitor template). Runs the item when there is one, marks the visitor as
// having seen an item, and asks for the next.
uint32_t FUN_140821190(FlaggedRunVisitor* visitor, FlaggedVisitItem** item)
{
    if (*item) {
        (*item)->Run();
        visitor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821190

// @f4 0x1408211c0
namespace f4m_1408211c0 {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 7.
class VisitedObjectSlot7 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Visit();  // 07 (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t FUN_1408211c0(VisitAnyFunctor* functor, VisitedObjectSlot7** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_1408211c0

// @f4 0x1408211f0
namespace f4m_1408211f0 {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 8.
class VisitedObjectSlot8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Visit();  // 08 (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t FUN_1408211f0(VisitAnyFunctor* functor, VisitedObjectSlot8** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_1408211f0

// @f4 0x140821220
namespace f4m_140821220 {
// src: reasoned name. An object whose virtual at slot 0xc (+0x60) takes a mode byte.
class ModeTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void SetMode(uint8_t mode);  // slot 0xc
};

// src: reasoned name. A visitor that applies its mode to each object and remembers that it did.
struct ApplyModeVisitor {
    uint32_t FUN_140821220(ModeTarget* const& target);

    bool applied;  // 00
    uint8_t mode;  // 01
};

// Applies the mode to a non-null object, notes it, and asks for the next one.
uint32_t ApplyModeVisitor::FUN_140821220(ModeTarget* const& target)
{
    ModeTarget* object = target;
    if (object) {
        object->SetMode(mode);
        applied = true;
    }
    return 1;
}
}   // namespace f4m_140821220

// @f4 0x140821250
namespace f4m_140821250 {
// src: reasoned name. The items visited (virtual slot 9).
class VisitedSlot9_140821250 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Visit(uint32_t argument);  // 09 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor_140821250 {
    uint32_t argument;  // 00
    bool visited;  // 04
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t FUN_140821250(VisitFunctor_140821250* functor, VisitedSlot9_140821250* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821250

// @f4 0x140821280
namespace f4m_140821280 {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 10.
class VisitedObjectSlot10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Visit();  // 0A (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t FUN_140821280(VisitAnyFunctor* functor, VisitedObjectSlot10** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821280

// @f4 0x1408212b0
namespace f4m_1408212b0 {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 11.
class VisitedObjectSlot11 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Visit();  // 0B (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t FUN_1408212b0(VisitAnyFunctor* functor, VisitedObjectSlot11** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_1408212b0

// @f4 0x1408212e0
namespace f4m_1408212e0 {
// src: reasoned name. The items visited (virtual slot 13).
class VisitedSlot13_1408212e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Visit(float argument);  // 0D (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor_1408212e0 {
    float argument;  // 00
    bool visited;  // 04
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t FUN_1408212e0(VisitFunctor_1408212e0* functor, VisitedSlot13_1408212e0* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_1408212e0

// @f4 0x140821310
namespace f4m_140821310 {
// src: reasoned name. The items visited (virtual slot 14).
class VisitedSlot14_140821310 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Visit(uint8_t argument);  // 0E (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor_140821310 {
    bool visited;     // 00
    uint8_t argument; // 01
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t FUN_140821310(VisitFunctor_140821310* functor, VisitedSlot14_140821310* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821310

// @f4 0x140821340
namespace f4m_140821340 {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 15.
class VisitedObjectSlot15 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Visit();  // 0F (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t FUN_140821340(VisitAnyFunctor* functor, VisitedObjectSlot15** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821340

// @f4 0x140821370
namespace f4m_140821370 {
// src: reasoned name. The items visited (virtual slot 16).
class VisitedSlot16_140821370 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Visit(void* argument);  // 10 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor_140821370 {
    void* argument;  // 00
    bool visited;   // 08
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t FUN_140821370(VisitFunctor_140821370* functor, VisitedSlot16_140821370* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821370

// @f4 0x1408213b0
namespace f4m_1408213b0 {
class QueryVisitor;

// src: reasoned name. An object asked through its virtual at slot 0x11 (+0x88) to fill in the visitor's result.
class QueriedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Fill(QueryVisitor* visitor, void** extra);  // slot 0x11
};

// src: reasoned name. A visitor that asks each object to fill in a result and stops once it has one.
class QueryVisitor {
public:
    bool FUN_1408213b0(QueriedObject* const& object);

    void* result;  // 00
    void* extra;   // 08
    bool asked;    // 10
};

// Lets a non-null object fill in the result and the extra field, notes that it asked, and returns whether there is
// still no result.
bool QueryVisitor::FUN_1408213b0(QueriedObject* const& object)
{
    QueriedObject* target = object;
    if (target) {
        target->Fill(this, &extra);
        asked = true;
    }
    return result == 0;
}
}   // namespace f4m_1408213b0

// @f4 0x1408213f0
namespace f4m_1408213f0 {
class OfferedValue;

// src: reasoned name. An object whose virtual at slot 0x12 (+0x90) is offered the visitor's value.
class OfferTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Offer(OfferedValue* value);  // slot 0x12
};

// src: reasoned name. A visitor that offers its value to each object and remembers that it did.
struct OfferVisitor {
    uint32_t FUN_1408213f0(OfferTarget* const& target);

    OfferedValue* value;  // 00
    bool offered;         // 08
};

// Offers the value to a non-null object, notes it, and asks for the next one.
uint32_t OfferVisitor::FUN_1408213f0(OfferTarget* const& target)
{
    OfferTarget* object = target;
    if (object) {
        object->Offer(value);
        offered = true;
    }
    return 1;
}
}   // namespace f4m_1408213f0

// @f4 0x140821430
namespace f4m_140821430 {
// src: reasoned name. The items visited (virtual slot 21).
class VisitedSlot21_140821430 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Visit(uint8_t argument);  // 15 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor_140821430 {
    uint8_t argument;  // 00
    bool visited;   // 01
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t FUN_140821430(VisitFunctor_140821430* functor, VisitedSlot21_140821430* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821430

// @f4 0x140821480
namespace f4m_140821480 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140821480(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140821480

// @f4 0x140821510
namespace f4m_140821510 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140821510 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140821510 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140821510* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140821510* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140821510(void* context, Entry140821510** item)
{
    EntryManager140821510* manager = DAT_1438ccfd0;
    Entry140821510* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140821510

// @f4 0x140821560
namespace f4m_140821560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140821560(ManagedObject* const& object)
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
}   // namespace f4m_140821560

// @f4 0x1408216e0
namespace f4m_1408216e0 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
};
extern void* DAT_142d05f38[];
void FUN_14081d460(Object* apThis);

Object* FUN_1408216e0(Object* apThis)
{
	FUN_14081d460(apThis);
	apThis->pVtable = DAT_142d05f38;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_1408216e0

// @f4 0x140821720
namespace f4m_140821720 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char DAT_142d05f38[];
void FUN_14081d480(void*);
void FUN_140821c20(Object*);

void FUN_140821720(Object* apArg1)
{
    apArg1->m0 = DAT_142d05f38;
    FUN_140821c20(apArg1);
    if (apArg1->m8 != 0)
    {
        Object2* value2 = apArg1->m8;
        apArg1->m8 = 0;
        long count0 = _InterlockedDecrement((long*)&value2->m8);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (apArg1->m10 != 0)
    {
        Object3* value4 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m30) == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object2* value6 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value6->vf0(1);
        }
    }
    FUN_14081d480(apArg1);
}
}   // namespace f4m_140821720

// @f4 0x140821a80
namespace f4m_140821a80 {
// FUN_140821a80: whether the pointer at +0x10 is set.
// src: reasoned (name unknown)
struct Object_140821a80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10

    bool FUN_140821a80();
};

bool Object_140821a80::FUN_140821a80()
{
    return value != 0;
}
}   // namespace f4m_140821a80

// @f4 0x140821a90
namespace f4m_140821a90 {
// src: reasoned name. The fields this function touches.
struct Record_140821a90 {
    char unk0[0x310];
    uint32_t state;  // 310
};

// src: reasoned name. An object holding the record at +0x10.
struct StateHolder {
    char unk00[0x10];
    Record_140821a90* record;  // 10
};

// src: reasoned name. True when there is no record or its state is 3.
bool FUN_140821a90(const StateHolder* holder)
{
    Record_140821a90* record = holder->record;
    if (!record || record->state == 3) {
        return true;
    }
    return false;
}
}   // namespace f4m_140821a90

// @f4 0x140821ab0
namespace f4m_140821ab0 {
void FUN_140821c20();

void FUN_140821ab0(void)
{
    FUN_140821c20();
    return;
}
}   // namespace f4m_140821ab0

// @f4 0x140821ac0
namespace f4m_140821ac0 {
struct RefCounted_140821ac0 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

extern "C" bool FUN_140821ac0(RefCounted_140821ac0* self, RefCounted_140821ac0** other)
{
    RefCounted_140821ac0* incoming = *(RefCounted_140821ac0**)((uint8_t*)self + 8);
    RefCounted_140821ac0* cur = *other;
    if (incoming != cur) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *other = incoming;
        if (cur != nullptr) {
            if (_InterlockedDecrement(&cur->refCount) == 0) {
                typedef void (*Dtor)(RefCounted_140821ac0*, int);
                Dtor dtor = reinterpret_cast<Dtor>(cur->vtable[0]);
                dtor(cur, 1);
            }
        }
    }
    return *other != nullptr;
}
}   // namespace f4m_140821ac0

// @f4 0x140821b10
namespace f4m_140821b10 {
// Reference-counted object base: the count sits at +0x08 and the virtual
// destructor is the first vtable slot.
struct NiRefObject
{
    virtual void DeleteThis(int freeMemory);  // 0x00
    long refCount;                             // 0x08
};

// Smart pointer that keeps a reference on the object it holds.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (object != old)
        {
            if (object)
                _InterlockedIncrement(&object->refCount);
            m_pObject = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return *this;
    }

    T* m_pObject;  // 0x00
};

// Preloads the animation graph of a loaded object.
// src: RTTI ExtraAnimGraphPreload
class ExtraAnimGraphPreload
{
public:
    virtual bool FUN_140821b10(NiPointer<NiRefObject>* graph);  // slot 5

    NiPointer<NiRefObject> m_spGraph;  // 0x08
};

void FUN_140821c20(ExtraAnimGraphPreload* self);

bool ExtraAnimGraphPreload::FUN_140821b10(NiPointer<NiRefObject>* graph)
{
    m_spGraph = graph->m_pObject;
    if (!m_spGraph.m_pObject)
        FUN_140821c20(this);
    return true;
}
}   // namespace f4m_140821b10

// @f4 0x140821b70
namespace f4m_140821b70 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

class Graph_140821b70
{
public:
    virtual void* Delete(uint32_t flags);

    uint32_t pad08;
    char body[0x3c4];
};

Graph_140821b70* FUN_14161b790(Graph_140821b70* self, int a, int b);

class Holder_140821b70
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool FUN_140821b70(Graph_140821b70** out);
};

bool Holder_140821b70::FUN_140821b70(Graph_140821b70** out)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Graph_140821b70* graph = (Graph_140821b70*)((MemoryManager*)&DAT_1438cc980)->Allocate(0x3d0, 0x10, true);
    Graph_140821b70* created = graph ? FUN_14161b790(graph, 0, 0) : 0;
    Graph_140821b70* old = *out;
    if (created != old)
    {
        if (created)
            _InterlockedIncrement((long*)&created->pad08);
        *out = created;
        if (old && _InterlockedDecrement((long*)&old->pad08) == 0)
            old->Delete(1);
    }
    return *out != 0;
}
}   // namespace f4m_140821b70

// @f4 0x140821c10
namespace f4m_140821c10 {
// Does nothing (an empty override or callback).
void FUN_140821c10()
{
}
}   // namespace f4m_140821c10

// @f4 0x140821c20
namespace f4m_140821c20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
    uint8_t pad34[0x2dc];
    int m310; // +0x310
};


void FUN_14081e770(void*);
extern "C" __declspec(dllimport) void __stdcall Sleep(int);

void FUN_140821c20(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        if (apArg1->m10->m310 != 3)
        {
            FUN_14081e770(apArg1->m10);
        }
        if (apArg1->m10->m310 != 4)
        {
            int cur = 0;
            while (apArg1->m10->m310 != 3)
            {
                int value4;
                int value5;
                if ((unsigned int)cur < 0x2710)
                {
                    value4 = cur + 1;
                    value5 = 0;
                }
                else
                {
                    value4 = cur;
                    value5 = 1;
                }
                Sleep(value5);
                cur = value4;
            }
        }
    }
    if (apArg1->m10 != 0)
    {
        Object2* value6 = apArg1->m10;
        apArg1->m10 = 0;
        long count0 = _InterlockedDecrement((long*)&value6->m30);
        if (count0 == 0)
        {
            value6->vf0(1);
            return;
        }
    }
}
}   // namespace f4m_140821c20

// @f4 0x140821cd0
namespace f4m_140821cd0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140821cd0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140821cd0

// @f4 0x140821d60
namespace f4m_140821d60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140821d60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140821d60

// @f4 0x140821db0
namespace f4m_140821db0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140821db0(ManagedObject* const& object)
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
}   // namespace f4m_140821db0

// @f4 0x140821e10
namespace f4m_140821e10 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1438ccfd0;
void FUN_1400041b0(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int FUN_140821e10(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1438ccfd0;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        FUN_1400041b0(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_140821e10

// @f4 0x140821f10
namespace f4m_140821f10 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void FUN_140006a20(void*, void*, uint32_t);
}
extern void* DAT_1438ccfd0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t FUN_140821f10(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_140821f10
