// src/f4staging/f4blk_140100000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x14010e030
namespace f4m_14010e030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14010e030(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14010e030

// @f4 0x14010e0a0
namespace f4m_14010e0a0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14010e0a0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14010e0a0

// @f4 0x14010e100
namespace f4m_14010e100 {
// FUN_14010e100: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14010e100;

class Checker_14010e100 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14010e100* a_item);  // 20
};

struct Callback_14010e100 {
    bool*              result;   // 00
    Checker_14010e100* checker;  // 08

    uint32_t FUN_14010e100(void* a_key, Item_14010e100* a_item);
};

uint32_t Callback_14010e100::FUN_14010e100(void* a_key, Item_14010e100* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14010e100

// @f4 0x14010e680
namespace f4m_14010e680 {
// Tests bit 0 of a flags word (named MaskDwordAt334By1 elsewhere); the caller uses its result as a bool.
bool FUN_140131f50(const uint32_t* value);
void SetDwordBitAt10Mask1(uint32_t* flags, bool set);
bool FUN_1401320c0(void* source);

struct Obj_FUN_14010e680 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void SetFlag(bool value);

    uint64_t unk08;
    uint32_t flags;  // +0x10
};

bool FUN_14010e680(Obj_FUN_14010e680* obj, uint32_t* source)
{
    bool wasSet = (obj->flags & 1) != 0;
    bool result = obj->Unk48();
    if (!wasSet) {
        SetDwordBitAt10Mask1((uint32_t*)obj, FUN_140131f50(source));
    } else {
        SetDwordBitAt10Mask1((uint32_t*)obj, true);
    }
    if (FUN_1401320c0(source)) {
        obj->SetFlag(true);
    }
    return result;
}
}   // namespace f4m_14010e680

// @f4 0x14010e700
namespace f4m_14010e700 {
class IFormFactory {
public:
    virtual ~IFormFactory();
    virtual void* CreateForm();
    virtual const char* GetName();
    static IFormFactory* GetFormFactory(unsigned char formType);
};

struct TESDataHandler {
    const char* FUN_14010e700(unsigned char formType);
};

const char* TESDataHandler::FUN_14010e700(unsigned char formType)
{
    const char* name = 0;
    if (IFormFactory* factory = IFormFactory::GetFormFactory(formType)) {
        name = factory->GetName();
    }
    return name;
}
}   // namespace f4m_14010e700

// @f4 0x14010e730
namespace f4m_14010e730 {
extern unsigned char DAT_1458d36c0;

struct HandleStub
{
    unsigned int value;
    HandleStub() {}
};

void FUN_141b15ee0(const char* a1, unsigned __int64 a2, unsigned __int64 a3, unsigned __int64 a4);
extern "C" void FUN_140127fd0(const HandleStub& handle);
extern "C" void FUN_14012ba60(void* list);

struct TLSValueScope
{
    __forceinline TLSValueScope(unsigned int value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    unsigned int previous;
};

struct TESObjectREFRStub
{
    HandleStub FUN_140411410();
};

struct TESFormStub
{
    virtual void FUN_v00(unsigned int) {}
    virtual void FUN_v01() {}
    virtual void FUN_v02() {}
    virtual void FUN_v03() {}
    virtual void FUN_v04() {}
    virtual void FUN_v05() {}
    virtual void FUN_v06() {}
    virtual void FUN_v07() {}
    virtual void FUN_v08() {}
    virtual void FUN_v09() {}
    virtual void FUN_v10() {}
    virtual void FUN_v11() {}
    virtual void FUN_v12() {}
    virtual void FUN_v13() {}
    virtual void FUN_v14() {}
    virtual void FUN_v15() {}
    virtual void FUN_v16() {}
    virtual void FUN_v17() {}
    virtual void FUN_v18() {}
    virtual void FUN_v19() {}
    virtual void FUN_v20() {}
    virtual void FUN_v21() {}
    virtual void FUN_v22() {}
    virtual void FUN_v23() {}
    virtual void FUN_v24() {}
    virtual void FUN_v25() {}
    virtual void FUN_v26() {}
    virtual void FUN_v27() {}
    virtual void FUN_v28() {}
    virtual void FUN_v29() {}
    virtual void FUN_v30() {}
    virtual void FUN_v31() {}
    virtual void FUN_v32() {}
    virtual void FUN_v33() {}
    virtual void FUN_v34() {}
    virtual void FUN_v35() {}
    virtual void FUN_v36() {}
    virtual void FUN_v37() {}
    virtual void FUN_v38() {}
    virtual void FUN_v39() {}
    virtual void FUN_v40() {}
    virtual void FUN_v41() {}
    virtual void FUN_v42() {}
    virtual void FUN_v43() {}
    virtual void FUN_v44() {}
    virtual void FUN_v45() {}
    virtual void FUN_v46() {}
    virtual void FUN_v47() {}
    virtual void FUN_v48() {}
    virtual void FUN_v49() {}
    virtual void FUN_v50() {}
    virtual TESObjectREFRStub* FUN_v51() {}

    unsigned __int64 field08;
    unsigned int flags;
};

struct Node
{
    Node* next;
    unsigned __int64 field08;
    TESFormStub* item;
};

struct FormList
{
    Node* head;
    Node* tail;
};

struct TESDataHandler
{
    char pad00[0xf88];
    FormList badForms;
    unsigned int badFormCount;
    char padf9c[0x100d - 0xf9c];
    unsigned char flag100d;

    void CleanUpBadForms();
};

// src: PC_PDB_2019 0x14010e730
void TESDataHandler::CleanUpBadForms()
{
    if (badFormCount != 0 && DAT_1458d36c0 != 0) {
        FUN_141b15ee0("ShowNext", 0, 0, 0);
        return;
    }

    TLSValueScope scope(0x62);

    Node* node = badForms.head;
    const unsigned char previousFlag = flag100d;
    flag100d = 1;
    if (node) {
        do {
            TESFormStub* form = node->item;
            TESFormStub** pp = &node->item;
            if (pp) form = *pp;
            node = node->next;
            form->flags &= 0xffdfffff;
            if (TESObjectREFRStub* ref = form->FUN_v51()) {
                FUN_140127fd0(ref->FUN_140411410());
            } else {
                form->FUN_v00(1);
            }
        } while (node);
    }
    FUN_14012ba60(&badForms);
    flag100d = previousFlag;
    DAT_146a8c9c0 = scope.previous;
}
}   // namespace f4m_14010e730

// @f4 0x14010eeb0
namespace f4m_14010eeb0 {
struct Form_14010eeb0 { char pad[0x1a]; uint8_t type; };

void FUN_141b0ecc0(char**, size_t, unsigned int);
void FUN_141b0ed40(char**);
Form_14010eeb0* FUN_140152eb0(const char*);

uint8_t FUN_14010eeb0(void* unused, const char* name)
{
    size_t size = strlen(name) + 1;
    char* buffer;
    FUN_141b0ecc0(&buffer, size, 8);
    char* text = buffer;
    strcpy_s(text, size, name);
    Form_14010eeb0* form = FUN_140152eb0(text);
    uint8_t result = form ? form->type : 0;
    FUN_141b0ed40(&buffer);
    return result;
}
}   // namespace f4m_14010eeb0

// @f4 0x14010ef40
namespace f4m_14010ef40 {
class TESForm;

// src: PC_PDB_2019 (IFormFactory: one per form type; the factories are looked up by type)
class IFormFactory
{
public:
    virtual ~IFormFactory();                         // slot 0
    virtual TESForm* DoCreate() = 0;                 // slot 1
    virtual const char* GetFormName() const = 0;     // slot 2
    virtual unsigned int GetFormID() const = 0;      // slot 3
    virtual const char* GetObjectName() const;       // slot 4
    virtual unsigned int GetObjectCategory() const;  // slot 5; reasoned name: the base returns the category count (0x7e)

    static IFormFactory* GetFormFactory(unsigned char eType);
};

// One form array per form type: BSTArray<TESForm*, BSTArrayHeapAllocator> in the PDB, built here from the shared bases.
struct TESFormArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (TESDataHandler; only the form arrays are needed here)
class TESDataHandler
{
public:
    void GetObjectCounts();

    unsigned char pad_0000[0x68];
    TESFormArray pFormArrayA[0x9f];   // +0x68
};

// TESDataHandler::GetObjectCounts: tallies the loaded forms per object category. Nothing reads the tally in this
// build, so only the walk over the factories and their category calls remain in the code.
// src: PC_PDB_2019 0x14010ef40
void TESDataHandler::GetObjectCounts()
{
    unsigned int count[128];
    for (unsigned char eType = 0; eType < 0x9f; eType++)
    {
        TESFormArray* pArray = &pFormArrayA[eType];
        if (pArray && pArray->size > 0)
        {
            IFormFactory* pFactory = IFormFactory::GetFormFactory(eType);
            if (pFactory)
                count[pFactory->GetObjectCategory()] = pArray->size;
        }
    }
}
}   // namespace f4m_14010ef40

// @f4 0x14010efa0
namespace f4m_14010efa0 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// The flags of an actor base.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ACTOR_BASE_DATA_FLAGS {
    ACTOR_BASE_DATA_FLAG_AUTO_CALC = 0x80
};

// An actor base.  src: RTTI
class TESNPC {
public:
    // TESNPC::InitValues  // src: modding community (Buffout 4 PDB)
    void FUN_1405b8d30(bool reset);

    bool IsAutoCalc() const { return (flags & ACTOR_BASE_DATA_FLAG_AUTO_CALC) != 0; }

    uint8_t pad000[0x70];
    uint32_t flags;  // src: reasoned (+0x70; bit 7: values are calculated)
};

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB)
class TESDataHandler {
public:
    // TESDataHandler::UpdateAutoCalcNPCs  // src: modding community (Buffout 4 PDB)
    void UpdateAutoCalcNPCs();

    uint8_t pad000[0x4a0];  // src: reasoned (the actor bases start at +0x4a0)
    PointerArray<TESNPC> npcs;
};

// Recalculates the values of every actor base whose values are calculated.
void TESDataHandler::UpdateAutoCalcNPCs()
{
    for (TESNPC* npc : npcs) {
        if (npc && npc->IsAutoCalc()) {
            npc->FUN_1405b8d30(false);
        }
    }
}
}   // namespace f4m_14010efa0
