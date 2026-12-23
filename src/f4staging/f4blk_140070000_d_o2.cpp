// src/f4staging/f4blk_140070000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14007d020
namespace f4m_14007d020 {
extern "C" void FUN_140169a50(void*);
extern "C" void FUN_14016a200(void*);
extern "C" void FUN_140146e10(void*);
extern "C" void FUN_140139580(void*);
extern "C" void FUN_140052c90(void*);
extern "C" void FUN_14007d490(void*);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);

struct S { char pad[0x200]; };

void* FUN_14007d020(S* self, uint32_t flags)
{
    FUN_140169a50((char*)self + 0x1a8);
    FUN_14016a200((char*)self + 0x198);
    FUN_140146e10((char*)self + 0x180);
    FUN_140139580((char*)self + 0x170);
    FUN_140052c90((char*)self + 0x130);
    FUN_14007d490(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14007d020

// @f4 0x14007d0c0
namespace f4m_14007d0c0 {
class MemoryManager;
class ScrollItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern ScrollItem* FUN_14007c770(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<ScrollItem, static_cast<ENUM_FORM_ID>(26)> {
public:
    virtual ScrollItem* FUN_14007d0c0();
};

// src: RTTI identifies the form factory specialization.
ScrollItem* ConcreteFormFactory<ScrollItem, static_cast<ENUM_FORM_ID>(26)>::FUN_14007d0c0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1b8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14007c770(storage);
    }
    return nullptr;
}
}   // namespace f4m_14007d0c0

// @f4 0x14007d110
namespace f4m_14007d110 {
class ScrollItem;

unsigned int FUN_14007d110(const ScrollItem*)
{
    return 0x54495053u;
}
}   // namespace f4m_14007d110

// @f4 0x14007d120
namespace f4m_14007d120 {
struct Obj { char m_pad[1]; };
Obj* FUN_14007d120(Obj* self) { return (Obj*)((char*)self + 0x108); }
}   // namespace f4m_14007d120

// @f4 0x14007d130
namespace f4m_14007d130 {
struct Obj { char m_pad[1]; };
Obj* FUN_14007d130(Obj* self) { return (Obj*)((char*)self + 0x108); }
}   // namespace f4m_14007d130

// @f4 0x14007d140
namespace f4m_14007d140 {
class ScrollItem;

unsigned int FUN_14007d140(const ScrollItem*)
{
    return 0x28u;
}
}   // namespace f4m_14007d140

// @f4 0x14007d150
namespace f4m_14007d150 {
struct Obj {
    char m_pad[0x11c];
    int m_value;
};

int FUN_14007d150(Obj* self) { return self->m_value; }
}   // namespace f4m_14007d150

// @f4 0x14007d160
namespace f4m_14007d160 {
struct S {
    virtual int f0();
    virtual int f1();
    virtual int f2();
    virtual int f3();
    virtual int f4();
    virtual int f5();
    virtual int f6();
    virtual int f7();
    virtual int f8();
    virtual int f9();
    virtual int f10();
    virtual int f11();
    virtual int f12();
    virtual int f13();
    virtual int f14();
    virtual int f15();
    virtual int f16();
    virtual int f17();
    virtual int f18();
    virtual int f19();
    virtual int f20();
    virtual int f21();
    virtual int f22();
    virtual int f23();
    virtual int f24();
    virtual int f25();
    virtual int f26();
    virtual int f27();
    virtual int f28();
    virtual int f29();
    virtual int f30();
    virtual int f31();
    virtual int f32();
    virtual int f33();
    virtual int f34();
    virtual int f35();
    virtual int f36();
    virtual int f37();
    virtual int f38();
    virtual int f39();
    virtual int f40();
    virtual int f41();
    virtual int f42();
    virtual int f43();
    virtual int f44();
    virtual int f45();
    virtual int f46();
    virtual int f47();
    virtual int f48();
    virtual int f49();
    virtual int f50();
    virtual int f51();
    virtual int f52();
    virtual int f53();
    virtual int f54();
    virtual int f55();
    virtual int f56();
    virtual int f57();
    virtual int f58();
    virtual int f59();
    virtual int f60();
    virtual int f61();
    virtual int f62();
    virtual int f63();
    virtual int f64();
    virtual int f65();
    virtual int f66();
    virtual int f67();
    virtual int f68();
    virtual int f69();
    virtual int f70();
    virtual int f71();
    virtual int f72();
    virtual int f73();
    virtual int f74();
    virtual int f75();
    virtual int f76();
    virtual int f77();
    virtual int f78();
    virtual int f79();
    virtual int f80();
    virtual int f81();
    virtual int f82();
    virtual int f83();
    virtual int f84();
    virtual int f85();
    virtual int f86();
    virtual int f87();
    virtual int f88();
    virtual int f89();
    virtual int f90();
    virtual int f91();
    virtual int f92();
    virtual int f93();
    virtual int f94();
    virtual int f95();
    virtual int f96();
    virtual int f97();
    virtual int f98();
    virtual int f99();
    virtual int f100();
    virtual int f101();
    virtual int f102();
    virtual int f103();
    virtual int f104();
    virtual int f105();
    char pad[0x120 - 8];
    float value;
};

float FUN_14007d160(S* self)
{
    if (self->f105() == 2)
        return self->value;
    return 0.0f;
}
}   // namespace f4m_14007d160

// @f4 0x14007d190
namespace f4m_14007d190 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: ScrollItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetScrollItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1a);
}
}   // namespace f4m_14007d190

// @f4 0x14007d1a0
namespace f4m_14007d1a0 {
// src: RTTI ?$ConcreteFormFactory@VScrollItem@@$0BK@, virtual slot 2 of the
// concrete form factory instantiated for ScrollItem; it hands back the form it
// created, held in the pointer at offset 8.
struct ConcreteFormFactoryScrollItem
{
    int32_t unk00;
    void *unk08;
};

void *FUN_14007d1a0(ConcreteFormFactoryScrollItem *self)
{
    return self->unk08;
}
}   // namespace f4m_14007d1a0

// @f4 0x14007d1b0
namespace f4m_14007d1b0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: ScrollItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetScrollItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace f4m_14007d1b0

// @f4 0x14007d1c0
namespace f4m_14007d1c0 {
struct StoredPointer {
    void* unk00;   // 0x00
    void* value;   // 0x08
};

void* FUN_14007d1c0(StoredPointer* self)
{
    return self->value;
}
}   // namespace f4m_14007d1c0

// @f4 0x14007d1d0
namespace f4m_14007d1d0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, ScrollItem factory object-type template argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_14007d1d0(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(100);
}
}   // namespace f4m_14007d1d0

// @f4 0x14007d1e0
namespace f4m_14007d1e0 {
// src: reasoned name (reads a float member). A small object that keeps a float
// at offset 0x18.
struct FloatValueAt18 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float value18;
};

// Returns the float at offset 0x18.
float FUN_14007d1e0(FloatValueAt18* self)
{
    return self->value18;
}
}   // namespace f4m_14007d1e0

// @f4 0x14007d1f0
namespace f4m_14007d1f0 {
// Returns the 32-bit field at offset 0x14 of the object.
int FUN_14007d1f0(int* object)
{
    return object[5];
}
}   // namespace f4m_14007d1f0

// @f4 0x14007d200
namespace f4m_14007d200 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14007d200(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14007d200

// @f4 0x14007d220
namespace f4m_14007d220 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14007d220(void **item);
};

bool HolderStub::FUN_14007d220(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14007d220

// @f4 0x14007d260
namespace f4m_14007d260 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14007d260(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14007d260

// @f4 0x14007d270
namespace f4m_14007d270 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14007d270(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007d270

// @f4 0x14007d2c0
namespace f4m_14007d2c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14007d2c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14007d2c0

// @f4 0x14007d490
namespace f4m_14007d490 {
struct FormVTable;

struct SpellForm
{
    const FormVTable* spellVtable;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    const FormVTable* nameVtable;
    uint64_t unidentified70;
    const FormVTable* keywordVtable;
    const FormVTable* keywordInterfaceVtable;
    uint64_t unidentified88;
    uint64_t unidentified90;
    uint64_t unidentified98;
    uint64_t unidentifieda0;
    uint64_t unidentifieda8;
    uint64_t unidentifiedb0;
    uint64_t unidentifiedb8;
    uint64_t unidentifiedc0;
    uint64_t unidentifiedc8;
    const FormVTable* componentVtable;
    uint64_t unidentifiedd8;
    const FormVTable* equipSlotVtable;
    uint64_t unidentifiede8;
    const FormVTable* descriptionVtable;
};

extern const FormVTable DAT_142c512e8;
extern const FormVTable DAT_142c51718;
extern const FormVTable DAT_142c51768;
extern const FormVTable DAT_142c517b0;
extern const FormVTable DAT_142c517d8;
extern const FormVTable DAT_142c51828;
extern const FormVTable DAT_142c51878;
extern const FormVTable DAT_142c4bf38;

void FUN_140078cf0(SpellForm* spell);
void FUN_140142110(const FormVTable** equipSlot);
void FUN_140077740(SpellForm* spell);

void FUN_14007d490(SpellForm* spell)
{
    spell->spellVtable = &DAT_142c512e8;
    spell->nameVtable = &DAT_142c51718;
    spell->keywordVtable = &DAT_142c51768;
    spell->keywordInterfaceVtable = &DAT_142c517b0;
    spell->componentVtable = &DAT_142c517d8;
    spell->equipSlotVtable = &DAT_142c51828;
    spell->descriptionVtable = &DAT_142c51878;
    FUN_140078cf0(spell);
    spell->descriptionVtable = &DAT_142c4bf38;
    FUN_140142110(&spell->equipSlotVtable);
    spell->componentVtable = &DAT_142c4bf38;
    return FUN_140077740(spell);
}
}   // namespace f4m_14007d490

// @f4 0x14007d540
namespace f4m_14007d540 {
extern "C" void FUN_140077730(void*);
extern void* DAT_1458d0580;

struct S {
    char pad[0xd0];
    void** comp_vtbl;
    char pad2[0x38];
};

void* FUN_14007d540(S* self)
{
    *(uint32_t*)((char*)self + 0x108) = 0xffffffff;
    *(uint32_t*)((char*)self + 0x118) = 3;
    *(uint64_t*)((char*)self + 0x11c) = 5;
    *(uint64_t*)((char*)self + 0x10c) = 0;
    *(uint32_t*)((char*)self + 0x114) = 0;
    *(uint32_t*)((char*)self + 0x124) = 0;
    *(uint64_t*)((char*)self + 0x128) = 0;
    FUN_140077730(self);
    void** vt = self->comp_vtbl;
    return ((void* (*)(void*, void*))vt[8])((char*)self + 0xd0, DAT_1458d0580);
}
}   // namespace f4m_14007d540

// @f4 0x14007d5b0
namespace f4m_14007d5b0 {
extern "C" void FUN_140078cf0(void* self);
// src: PC_PDB_2019 0x14007d5b0
void FUN_14007d5b0(void* self) { FUN_140078cf0(self); }
}   // namespace f4m_14007d5b0

// @f4 0x14007d5c0
namespace f4m_14007d5c0 {
class MagicItem;
class SpellItem;
class TESFile;
class TESForm;
class MagicItem {
public:
    virtual void InitItemImpl();
};
class SpellItem {
public:
    virtual void InitItemImpl();
};
class TESForm {
public:
    static TESForm * GetFormByNumericID(unsigned int);
    TESFile * GetFile(int);
    static void AddCompileIndex(unsigned int &, TESFile *);
};

extern uint8_t DAT_1436cb140;
extern uint8_t DAT_1436cfbb0;
extern uint64_t DAT_1458d0580;

uint64_t FUN_142936c62(uint8_t *, uint64_t, uint8_t * *, uint8_t * *, uint32_t);
inline bool bit_3(uint32_t f) { return (f >> 3) & 1; }

// src: PC_PDB_2019 0x14007d5c0
void SpellItem::InitItemImpl()
{
    uint8_t *self = (uint8_t *)this;
    int64_t v1;
    uint8_t *v2;
    uint8_t *v3;
    uint64_t v4;
    uint32_t home_8;

    if (!bit_3(*(uint32_t *)(self + 0x10))) {
        ((MagicItem *)((uint8_t *)self))->MagicItem::InitItemImpl();
        v1 = (*(int64_t (**)(uint8_t *, uint32_t))(*(int64_t *)(self + 0xd0) + 0x38))(self + 0xd0,0);
        if (v1 == 0) {
            (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)(self + 0xd0) + 0x40))(self + 0xd0,DAT_1458d0580);
        }
        v4 = *(uint64_t *)(self + 0x128);
        home_8 = (uint32_t)v4;
        if (home_8 != 0) {
            v2 = ((uint8_t *)(((TESForm *)((uint8_t *)self))->GetFile(-1)));
            TESForm::AddCompileIndex(*(unsigned int *)(&home_8), (TESFile *)(v2));
            v3 = ((uint8_t *)(TESForm::GetFormByNumericID(home_8)));
            v4 = FUN_142936c62(v3,0,(uint8_t **)(&DAT_1436cb140), (uint8_t **)(&DAT_1436cfbb0),0);
        }
        *(uint64_t *)(self + 0x128) = v4;
    }
    return;
}
}   // namespace f4m_14007d5c0

// @f4 0x14007d680
namespace f4m_14007d680 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14007d680(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14007d680

// @f4 0x14007d690
namespace f4m_14007d690 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
};

uint32_t FUN_14007d690(I* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 20) & 1;
}
}   // namespace f4m_14007d690

// @f4 0x14007d6c0
namespace f4m_14007d6c0 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
};

uint32_t FUN_14007d6c0(I* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 19) & 1;
}
}   // namespace f4m_14007d6c0

// @f4 0x14007d6f0
namespace f4m_14007d6f0 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
};

uint32_t FUN_14007d6f0(I* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 21) & 1;
}
}   // namespace f4m_14007d6f0

// @f4 0x14007d720
namespace f4m_14007d720 {
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
};

uint32_t FUN_14007d720(I* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 23) & 1;
}
}   // namespace f4m_14007d720

// @f4 0x14007d750
namespace f4m_14007d750 {
// An object whose state value at +0x118 is set and then acted on (its earlier fields are not known here).
struct StatefulObject
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	void* unk100;
	void* unk108;
	void* unk110;
	int m_state;

	void FUN_140077820();
	void FUN_14007d750(int a_state);
};

// Sets the state, then lets the object react to it.
void StatefulObject::FUN_14007d750(int a_state)
{
	m_state = a_state;
	FUN_140077820();
}
}   // namespace f4m_14007d750

// @f4 0x14007d770
namespace f4m_14007d770 {
extern void FUN_140077830(void*, uint32_t);

struct S {
    virtual bool f0();
    virtual bool f1();
    virtual bool f2();
    virtual bool f3();
    virtual bool f4();
    virtual bool f5();
    virtual bool f6();
    virtual bool f7();
    virtual bool f8();
    virtual bool f9();
    virtual bool f10();
    virtual bool f11();
    virtual bool f12();
    virtual bool f13();
    virtual bool f14();
    virtual bool f15();
    virtual bool f16();
    virtual bool f17();
    virtual bool f18();
    virtual bool f19();
    virtual bool f20();
    virtual bool f21();
    virtual bool f22();
    virtual bool f23();
    virtual bool f24();
    virtual bool f25();
    virtual bool f26();
    virtual bool f27();
    virtual bool f28();
    virtual bool f29();
    virtual bool f30();
    virtual bool f31();
    virtual bool f32();
    virtual bool f33();
    virtual bool f34();
    virtual bool f35();
    virtual bool f36();
    virtual bool f37();
    virtual bool f38();
    virtual bool f39();
    virtual bool f40();
    virtual bool f41();
    virtual bool f42();
    virtual bool f43();
    virtual bool f44();
    virtual bool f45();
    virtual bool f46();
    virtual bool f47();
    virtual bool f48();
    virtual bool f49();
    virtual bool f50();
    virtual bool f51();
    virtual bool f52();
    virtual bool f53();
    virtual bool f54();
    virtual bool f55();
    virtual bool f56();
    virtual bool f57();
    virtual bool f58();
    virtual bool f59();
    virtual bool f60();
    virtual bool f61();
    virtual bool f62();
    virtual bool f63();
    virtual bool f64();
    virtual bool f65();
    virtual bool f66();
    virtual bool f67();
    virtual bool f68();
    virtual bool f69();
    virtual bool f70();
    virtual bool f71();
    virtual bool f72();
    virtual bool f73();
    virtual bool f74();
    virtual bool f75();
    virtual bool f76();
    virtual bool f77();
    virtual bool f78();
    virtual bool f79();
    virtual bool f80();
    virtual bool f81();
    virtual bool f82();
    virtual bool f83();
    virtual bool f84();
    virtual bool f85();
    virtual bool f86();
    virtual bool f87();
    virtual bool f88();
    virtual bool f89();
    virtual bool f90();
    virtual bool f91();
    virtual bool f92();
    virtual bool f93();
    virtual bool f94();
    virtual bool f95();
    virtual bool f96();
    virtual bool f97();
    virtual bool f98();
    virtual bool f99();
    virtual bool f100();
    virtual bool f101();
    virtual bool f102();
    virtual bool f103();
    virtual bool f104();
    virtual bool f105();
    virtual bool f106();
    virtual bool f107();
    virtual bool f108();
    char pad[0x11c - 8];
    uint32_t field;
};

void FUN_14007d770(S* self, uint32_t value)
{
    if (self->f108()) {
        self->field = value;
        FUN_140077830(self, value);
    }
}
}   // namespace f4m_14007d770

// @f4 0x14007d7b0
namespace f4m_14007d7b0 {
extern uint8_t *FUN_140079080(const void *spell, uint32_t effectKind,
                              uint32_t flags);

// src: RTTI SpellItem; reasoned selection of an associated effect object.
void *GetSpellEffectAssociation(const void *spell) {
  uint32_t kind = *reinterpret_cast<const uint32_t *>(
      static_cast<const uint8_t *>(spell) + 0x110);
  void *association = 0;
  switch (kind) {
  case 2:
  case 3:
  case 11:
    break;
  default: {
    uint8_t *effect = FUN_140079080(spell, 5, 0);
    if (effect) {
      uint8_t *definition = *reinterpret_cast<uint8_t **>(effect + 0x10);
      association = *reinterpret_cast<void **>(definition + 0x80);
    }
    break;
  }
  }
  return association;
}
}   // namespace f4m_14007d7b0

// @f4 0x14007d830
namespace f4m_14007d830 {
extern float FUN_1406a1f70(void *component, const void *property);
extern float FUN_140665d50(void *component, float value, int32_t index);

// src: RTTI ScrollItem; reasoned adjustment using an actor property index.
void ApplyScrollPropertyAdjustment(void *scroll, float *value, void *actor) {
  typedef const uint8_t *(*Query)(void *);
  const uint8_t *property = reinterpret_cast<Query>(
      (*static_cast<void ***>(scroll))[122])(scroll);
  if (actor && property &&
      *reinterpret_cast<const uint32_t *>(property + 0x170) == 2) {
    void *component = static_cast<uint8_t *>(actor) + 0x58;
    int32_t index = static_cast<int32_t>(FUN_1406a1f70(component, property));
    *value = FUN_140665d50(component, *value, index);
  }
}
}   // namespace f4m_14007d830

// @f4 0x14007d890
namespace f4m_14007d890 {
namespace MagicSystem
{
enum SpellType
{
    DISEASE      = 1,
    POWER        = 2,
    LESSER_POWER = 3,
    ADDICTION    = 10
};

enum Delivery
{
    DELIVERY_SELF     = 0,
    DELIVERY_TOUCH    = 1,
    DELIVERY_AIMED    = 2,
    DELIVERY_TARGET_ACTOR    = 3,
    DELIVERY_TARGET_LOCATION = 4,
    DELIVERY_COUNT    = 5
};
} // namespace MagicSystem

namespace ActorValue
{
enum AVType
{
    DERIVED_ATTRIBUTE = 0,
    ATTRIBUTE         = 1,
    SKILL             = 2,
    AI_ATTRIBUTE      = 3,
    RESISTANCE        = 4,
    CONDITION         = 5,
    INT_VALUE         = 7,
    VARIABLE          = 8,
    RESOURCE          = 9
};
} // namespace ActorValue

namespace EffectArchetypes
{
enum ArchetypeID
{
    ARCHETYPE_NONE = 0
};

bool IsFlagSet(ArchetypeID aeArchetype, unsigned int auiFlags);
} // namespace EffectArchetypes

class Actor;
struct ActorValueInfo;

// ActorValueInfo, the tail this function reads // src: CommonLibF4
struct ActorValueInfo
{
    char _pad000[0x170];
    ActorValue::AVType eAVType;             // 0x170
};

// EffectItem // src: PDB 1.10.155
class EffectItem
{
public:
    char _pad00[0x10];
    struct EffectSetting* pEffectSetting;   // 0x10

    float GetCost(Actor* apActor) const;
};

// EffectSetting::EffectSettingData // src: CommonLibF4
struct EffectSettingData
{
    char _pad00[0x10];
    ActorValueInfo* pAssociatedSkill;                  // 0x10
    char _pad18[0x48];
    EffectArchetypes::ArchetypeID eArchetype;          // 0x60
    char _pad64[0x44];
    float fSkillUsageMult;                             // 0xA8
};

// EffectSetting // src: CommonLibF4
struct EffectSetting
{
    char _pad00[0x70];
    EffectSettingData data;                 // 0x70
};

// MagicItem : TESBoundObject, TESFullName, BGSKeywordForm // src: PDB 1.10.155
class MagicItem
{
public:
    // MagicItem::SkillUsageData // src: PDB 1.10.155
    struct SkillUsageData
    {
        EffectItem* pEffect;                // 0x00
        const ActorValueInfo* pSkill;       // 0x08
        float fMagnitude;                   // 0x10
        bool bCustom;                       // 0x14
    };

    // MagicItem::Data // src: PDB 1.10.155
    struct Data
    {
        int iCostOverride;                  // 0x00
        unsigned int iFlags;                // 0x04
    };

    virtual void pad_00();   virtual void pad_01();   virtual void pad_02();   virtual void pad_03();
    virtual void pad_04();   virtual void pad_05();   virtual void pad_06();   virtual void pad_07();
    virtual void pad_08();   virtual void pad_09();   virtual void pad_10();   virtual void pad_11();
    virtual void pad_12();   virtual void pad_13();   virtual void pad_14();   virtual void pad_15();
    virtual void pad_16();   virtual void pad_17();   virtual void pad_18();   virtual void pad_19();
    virtual void pad_20();   virtual void pad_21();   virtual void pad_22();   virtual void pad_23();
    virtual void pad_24();   virtual void pad_25();   virtual void pad_26();   virtual void pad_27();
    virtual void pad_28();   virtual void pad_29();   virtual void pad_30();   virtual void pad_31();
    virtual void pad_32();   virtual void pad_33();   virtual void pad_34();   virtual void pad_35();
    virtual void pad_36();   virtual void pad_37();   virtual void pad_38();   virtual void pad_39();
    virtual void pad_40();   virtual void pad_41();   virtual void pad_42();   virtual void pad_43();
    virtual void pad_44();   virtual void pad_45();   virtual void pad_46();   virtual void pad_47();
    virtual void pad_48();   virtual void pad_49();   virtual void pad_50();   virtual void pad_51();
    virtual void pad_52();   virtual void pad_53();   virtual void pad_54();   virtual void pad_55();
    virtual void pad_56();   virtual void pad_57();   virtual void pad_58();   virtual void pad_59();
    virtual void pad_60();   virtual void pad_61();   virtual void pad_62();   virtual void pad_63();
    virtual void pad_64();   virtual void pad_65();   virtual void pad_66();   virtual void pad_67();
    virtual void pad_68();   virtual void pad_69();   virtual void pad_70();   virtual void pad_71();
    virtual void pad_72();   virtual void pad_73();   virtual void pad_74();   virtual void pad_75();
    virtual bool IsAutoCalc() const;                          // slot 76 (+0x260)
    virtual void pad_77();   virtual void pad_78();   virtual void pad_79();   virtual void pad_80();
    virtual void pad_81();   virtual void pad_82();   virtual void pad_83();   virtual void pad_84();
    virtual void pad_85();   virtual void pad_86();   virtual void pad_87();   virtual void pad_88();
    virtual void pad_89();   virtual void pad_90();   virtual void pad_91();   virtual void pad_92();
    virtual void pad_93();   virtual void pad_94();   virtual void pad_95();   virtual void pad_96();
    virtual void pad_97();   virtual void pad_98();   virtual void pad_99();   virtual void pad_100();
    virtual void pad_101();  virtual void pad_102();  virtual void pad_103();  virtual void pad_104();
    virtual void pad_105();  virtual void pad_106();  virtual void pad_107();  virtual void pad_108();
    virtual void pad_109();  virtual void pad_110();  virtual void pad_111();  virtual void pad_112();
    virtual void pad_113();  virtual void pad_114();  virtual void pad_115();  virtual void pad_116();
    virtual void pad_117();  virtual void pad_118();  virtual void pad_119();  virtual void pad_120();
    virtual void pad_121();  virtual void pad_122();  virtual void pad_123();  virtual void pad_124();
    virtual void pad_125();  virtual void pad_126();  virtual void pad_127();
    virtual Data* GetData() const;                            // slot 128 (+0x400)

    EffectItem* GetCostliestEffect(MagicSystem::Delivery aeDelivery, bool abNoOverrides) const;
};

// SpellItem::Data : MagicItem::Data // src: PDB 1.10.155
struct SpellItemData : MagicItem::Data
{
    MagicSystem::SpellType eSpellType;      // 0x08
    char _pad0C[0x1C];
};

// SpellItem : MagicItem, BGSEquipType, BGSMenuDisplayObject, TESDescription // src: PDB 1.10.155
class SpellItem : public MagicItem
{
public:
    char _pad0[0x100];
    SpellItemData data;                     // 0x108

    virtual bool GetSkillUsageData(MagicItem::SkillUsageData& arData) const;  // src: PC_PDB_2019 0x14007d890
};

bool SpellItem::GetSkillUsageData(MagicItem::SkillUsageData& arData) const
{
    bool bHasSkillUsage = false;

    // Power, lesser power and voice power spells carry no skill usage; addictions never do.
    MagicSystem::SpellType eSpellType = this->data.eSpellType;
    if (((eSpellType - 2) & 0xFFFFFFF6) != 0 || eSpellType == MagicSystem::ADDICTION)
    {
        if (arData.pEffect == nullptr)
            arData.pEffect = GetCostliestEffect(MagicSystem::DELIVERY_COUNT, false);

        if (arData.pEffect != nullptr)
        {
            EffectSetting* pEffectSetting = arData.pEffect->pEffectSetting;
            float fCost = arData.pEffect->GetCost(nullptr);

            if (!this->IsAutoCalc())
            {
                float fCostOverride = (float)this->GetData()->iCostOverride;
                if (fCost >= fCostOverride)
                    fCost = fCostOverride;
            }

            arData.fMagnitude = fCost * pEffectSetting->data.fSkillUsageMult;
            arData.pSkill = pEffectSetting->data.pAssociatedSkill;
            arData.bCustom = EffectArchetypes::IsFlagSet(pEffectSetting->data.eArchetype, 0x80);

            const ActorValueInfo* pSkill = arData.pSkill;
            bHasSkillUsage = pSkill != nullptr && pSkill->eAVType == ActorValue::SKILL;
        }
    }
    return bHasSkillUsage;
}
}   // namespace f4m_14007d890

// @f4 0x14007d990
namespace f4m_14007d990 {
// src: PC_PDB_2019 0x14007d990

class SpellItem;
class EffectSetting;

class EffectItem
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    EffectSetting* m_pSetting;   // +0x10
};

class EffectSetting
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint8_t m_unk70;
    uint8_t m_unk71;
    uint8_t m_unk72;
    uint8_t m_uiFlags73;          // +0x73
    uint32_t m_unk74;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    uint64_t m_unk98;
    uint64_t m_unkA0;
    uint64_t m_unkA8;
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    float m_fC0;                  // +0xc0
};

struct SpellItemVTable
{
    void* m_slot00;
    void* m_slot01;
    void* m_slot02;
    void* m_slot03;
    void* m_slot04;
    void* m_slot05;
    void* m_slot06;
    void* m_slot07;
    void* m_slot08;
    void* m_slot09;
    void* m_slot0A;
    void* m_slot0B;
    void* m_slot0C;
    void* m_slot0D;
    void* m_slot0E;
    void* m_slot0F;
    void* m_slot10;
    void* m_slot11;
    void* m_slot12;
    void* m_slot13;
    void* m_slot14;
    void* m_slot15;
    void* m_slot16;
    void* m_slot17;
    void* m_slot18;
    void* m_slot19;
    void* m_slot1A;
    void* m_slot1B;
    void* m_slot1C;
    void* m_slot1D;
    void* m_slot1E;
    void* m_slot1F;
    void* m_slot20;
    void* m_slot21;
    void* m_slot22;
    void* m_slot23;
    void* m_slot24;
    void* m_slot25;
    void* m_slot26;
    void* m_slot27;
    void* m_slot28;
    void* m_slot29;
    void* m_slot2A;
    void* m_slot2B;
    void* m_slot2C;
    void* m_slot2D;
    void* m_slot2E;
    void* m_slot2F;
    void* m_slot30;
    void* m_slot31;
    void* m_slot32;
    void* m_slot33;
    void* m_slot34;
    void* m_slot35;
    void* m_slot36;
    void* m_slot37;
    void* m_slot38;
    void* m_slot39;
    void* m_slot3A;
    void* m_slot3B;
    void* m_slot3C;
    void* m_slot3D;
    void* m_slot3E;
    void* m_slot3F;
    void* m_slot40;
    void* m_slot41;
    void* m_slot42;
    void* m_slot43;
    void* m_slot44;
    void* m_slot45;
    void* m_slot46;
    void* m_slot47;
    void* m_slot48;
    void* m_slot49;
    void* m_slot4A;
    void* m_slot4B;
    bool (*m_pfn260)(const SpellItem*);   // +0x260
};

class SpellItem
{
public:
    float GetChargeTime() const;

    const SpellItemVTable* m_pVTable;   // +0x00
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    EffectItem** m_pEffects;      // +0x98
    uint64_t m_unkA0;             // +0xa0
    uint32_t m_uiEffectCount;     // +0xa8
    uint32_t m_unkAC;             // +0xac
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    uint64_t m_unkC0;
    uint64_t m_unkC8;
    uint64_t m_unkD0;
    uint64_t m_unkD8;
    uint64_t m_unkE0;
    uint64_t m_unkE8;
    uint64_t m_unkF0;
    uint64_t m_unkF8;
    uint64_t m_unk100;
    uint64_t m_unk108;
    uint32_t m_unk110;            // +0x110
    float m_fChargeTime;          // +0x114
};

// src: PC_PDB_2019 0x14007d990
float SpellItem::GetChargeTime() const
{
    float chargeTime = m_fChargeTime;
    if (m_pVTable->m_pfn260(this))
    {
        float maxMagnitude = 0.0f;
        for (uint32_t i = 0; i < m_uiEffectCount; ++i)
        {
            EffectSetting* pSetting = m_pEffects[i]->m_pSetting;
            if (!(pSetting->m_uiFlags73 & 1))
            {
                if (pSetting->m_fC0 > maxMagnitude)
                    maxMagnitude = pSetting->m_fC0;
            }
        }
        return maxMagnitude;
    }
    return chargeTime;
}
}   // namespace f4m_14007d990

// @f4 0x14007dae0
namespace f4m_14007dae0 {
struct Obj {
    char m_pad_0x0[0x124];
    float m_value;
};

float FUN_14007dae0(Obj* self) { return self->m_value; }
}   // namespace f4m_14007dae0

// @f4 0x14007daf0
namespace f4m_14007daf0 {
struct VT { char pad[0x38]; void* (*fn)(void*, uint32_t); };
bool FUN_14007daf0(char* self)
{
    void* o = (char*)self + 0xd0;
    VT* vt = *(VT**)o;
    void* r = vt->fn(o, 0);
    return r && (*(uint8_t*)((char*)r + 0x38) & 1);
}
}   // namespace f4m_14007daf0

// @f4 0x14007db30
namespace f4m_14007db30 {
extern "C" void FUN_14007e450(void* a, void* b);
struct SDB30 { char pad[0x108]; };

void FUN_14007db30(void* a, SDB30* b)
{
    FUN_14007e450(b, (char*)a + 0x108);
}
}   // namespace f4m_14007db30

// @f4 0x14007db50
namespace f4m_14007db50 {
// src: PC_PDB_2019 0x14007db50

// Chunk IDs hold the four header bytes as the little-endian 32-bit value the
// file reader gets.
enum CHUNK_ID
{
    CHUNK_ID_ETYP = 0x50595445,
    CHUNK_ID_DESC = 0x43534544,
    CHUNK_ID_MDOB = 0x424f444d
};

class TESFile
{
public:
    bool GetChunkData(void* apData, unsigned int auiSize);
};

class TESForm;
class BaseFormComponent;

class BGSEquipType
{
public:
    virtual ~BGSEquipType();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void CopyComponent(BaseFormComponent* apComponent);
    virtual void* GetEquipType();
    virtual void SetEquipTypeID(unsigned int auiEquipType);

    void* equipType; // 0x08
};

class BGSMenuDisplayObject
{
public:
    virtual ~BGSMenuDisplayObject();

    TESForm* menuDisplayObject; // 0x08
};

class TESDescription
{
public:
    static void LoadDescriptionData(TESDescription* apDescription, TESFile* apFile);
};

class SpellItem
{
public:
    // 0x00 vtable

protected:
    virtual void LoadMagicItemChunk(TESFile* apFile, CHUNK_ID apChunkID);

public:
    unsigned long long unk008; // 0x008
    unsigned long long unk010; // 0x010
    unsigned long long unk018; // 0x018
    unsigned long long unk020; // 0x020
    unsigned long long unk028; // 0x028
    unsigned long long unk030; // 0x030
    unsigned long long unk038; // 0x038
    unsigned long long unk040; // 0x040
    unsigned long long unk048; // 0x048
    unsigned long long unk050; // 0x050
    unsigned long long unk058; // 0x058
    unsigned long long unk060; // 0x060
    unsigned long long unk068; // 0x068
    unsigned long long unk070; // 0x070
    unsigned long long unk078; // 0x078
    unsigned long long unk080; // 0x080
    unsigned long long unk088; // 0x088
    unsigned long long unk090; // 0x090
    unsigned long long unk098; // 0x098
    unsigned long long unk0A0; // 0x0A0
    unsigned long long unk0A8; // 0x0A8
    unsigned long long unk0B0; // 0x0B0
    unsigned long long unk0B8; // 0x0B8
    unsigned long long unk0C0; // 0x0C0
    unsigned long long unk0C8; // 0x0C8
    BGSEquipType equipType;                 // 0x0D0
    BGSMenuDisplayObject menuDisplayObject; // 0x0E0
    TESDescription description;             // 0x0F0
};

void SpellItem::LoadMagicItemChunk(TESFile* apFile, CHUNK_ID apChunkID)
{
    switch (apChunkID)
    {
    case CHUNK_ID_ETYP:
        {
            unsigned int uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            equipType.SetEquipTypeID(uitempint);
        }
        break;
    case CHUNK_ID_DESC:
        {
            TESDescription* pDescription = this ? &this->description : 0;
            TESDescription::LoadDescriptionData(pDescription, apFile);
        }
        break;
    case CHUNK_ID_MDOB:
        {
            unsigned int uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            menuDisplayObject.menuDisplayObject =
                reinterpret_cast<TESForm*>(static_cast<uintptr_t>(uitempint));
        }
        break;
    }
}
}   // namespace f4m_14007db50

// @f4 0x14007dc00
namespace f4m_14007dc00 {
struct SDC00 { char pad[0x128]; void* field; };
struct DDC00 { char pad[0x2b0]; uint16_t code; };

void FUN_14007dc00(SDC00* a, DDC00* b)
{
    if (b->code < 0x22) a->field = 0;
}
}   // namespace f4m_14007dc00

// @f4 0x14007dc20
namespace f4m_14007dc20 {
struct SDC20 {
    char pad0[0x1a];
    unsigned char tag;
    char pad1[0xed];
    int f108, f10c, f110, f114, f118, f11c, f120, f124;
    void* p128;
};

void FUN_14007dc20(SDC20* dst, SDC20* src)
{
    if (!src) return;
    if (src->tag != dst->tag) return;
    dst->f108 = src->f108;
    dst->f10c = src->f10c;
    dst->f110 = src->f110;
    dst->f118 = src->f118;
    dst->f114 = src->f114;
    dst->f11c = src->f11c;
    dst->f120 = src->f120;
    dst->f124 = src->f124;
    dst->p128 = src->p128;
}
}   // namespace f4m_14007dc20

// @f4 0x14007dcb0
namespace f4m_14007dcb0 {
namespace packed_record {
struct Reader {
    uintptr_t unknown00;
    uintptr_t unknown08;
    const uint8_t* cursor;

    void ReadWord(void* value) {
        uint8_t* output = static_cast<uint8_t*>(value);
        for (unsigned i = 0; i < sizeof(uint32_t); ++i) {
            *output++ = *cursor;
            ++cursor;
        }
    }
};

struct Record {
    uint32_t first;
    uint32_t second;
    uint32_t words[6];
    uint64_t last;
};
}

// src: reasoned from nine sequential four-byte reads and the widened final field.
void ReadWidenedRecord(packed_record::Record* output, packed_record::Reader* reader) {
    uint32_t first = 0;
    uint32_t second = 0;
    uint32_t last = 0;
    reader->ReadWord(&first);
    reader->ReadWord(&second);
    reader->ReadWord(&output->words[0]);
    reader->ReadWord(&output->words[1]);
    reader->ReadWord(&output->words[2]);
    reader->ReadWord(&output->words[3]);
    reader->ReadWord(&output->words[4]);
    reader->ReadWord(&output->words[5]);
    reader->ReadWord(&last);
    output->first = first;
    output->second = second;
    output->last = last;
}
}   // namespace f4m_14007dcb0

// @f4 0x14007df00
namespace f4m_14007df00 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14007df00(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14007df00

// @f4 0x14007df10
namespace f4m_14007df10 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14007df10(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007df10

// @f4 0x14007df90
namespace f4m_14007df90 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14007df90(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007df90
