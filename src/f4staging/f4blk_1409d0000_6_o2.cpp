// src/f4staging/f4blk_1409d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409d6080
namespace f4m_1409d6080 {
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

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409d6080(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409d6080

// @f4 0x1409d6100
namespace f4m_1409d6100 {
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
bool FUN_1409d6100(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409d6100

// @f4 0x1409d6180
namespace f4m_1409d6180 {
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

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409d6180(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409d6180

// @f4 0x1409d6230
namespace f4m_1409d6230 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409d6230(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409d6230

// @f4 0x1409d6250
namespace f4m_1409d6250 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409d6250(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409d6250

// @f4 0x1409d62a0
namespace f4m_1409d62a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409d62a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409d62a0

// @f4 0x1409d62f0
namespace f4m_1409d62f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409d62f0(ManagedObject* const& object)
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
}   // namespace f4m_1409d62f0

// @f4 0x1409d6350
namespace f4m_1409d6350 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409d6350 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409d6350 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409d6350* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1409d6350* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409d6350(void* context, Entry1409d6350** item)
{
    EntryManager1409d6350* manager = DAT_1458cd0a0;
    Entry1409d6350* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409d6350

// @f4 0x1409d63a0
namespace f4m_1409d63a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409d63a0(ManagedObject* const& object)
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
}   // namespace f4m_1409d63a0

// @f4 0x1409d6460
namespace f4m_1409d6460 {
struct SlotRecord {
    uint8_t unknown_00[0x1A];
    uint8_t kind;              // +0x1A
};

struct NodeRecord {
    void*      payload;        // +0x00
    void**     slot;           // +0x08
};

extern void FUN_140011500(void* value, void* item);

// the second parameter is forwarded to the notification call
int FUN_1409d6460(NodeRecord* node, SlotRecord** recordPtr)
{
    unsigned char value = *(unsigned char*)node->payload;
    if ((*recordPtr)->kind == value)
        FUN_140011500(*node->slot, recordPtr);
    return 1;
}
}   // namespace f4m_1409d6460

// @f4 0x1409d64a0
namespace f4m_1409d64a0 {
class VisitedItem;

void FUN_1400115b0(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t FUN_1409d64a0(VisitedItem* const* const& holder)
{
    FUN_1400115b0(*holder);
    return 1;
}
}   // namespace f4m_1409d64a0

// @f4 0x1409d64d0
namespace f4m_1409d64d0 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_1409d0ae0(void*, void*);
int FUN_1409d64d0(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_1409d0ae0(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_1409d64d0

// @f4 0x1409d6530
namespace f4m_1409d6530 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_1409d1130(void*, void*);
int FUN_1409d6530(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_1409d1130(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_1409d6530

// @f4 0x1409d65a0
namespace f4m_1409d65a0 {
struct InventoryForm
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
};

struct QuantityDisplay
{
    uint8_t displayState[0x20];
    uint32_t quantity;
};

struct Selection
{
    InventoryForm* form;
    QuantityDisplay* display;

    void Set(InventoryForm* selected, uint32_t count)
    {
        form = selected;
        if (display)
            display->quantity = count < 1 ? 1 : count;
    }
};

struct Entry
{
    uint32_t count;
    InventoryForm* form;
};

struct SelectionArray;
void FUN_1409dcab0(SelectionArray* array, const Selection* selection);

struct SelectionVisitor
{
    Selection* selection;
    SelectionArray** output;

    uint32_t FUN_1409d65a0(const Entry* entry);
};

uint32_t SelectionVisitor::FUN_1409d65a0(const Entry* entry)
{
    if (entry)
    {
        selection->Set(entry->form, entry->count);
        const Selection* selected = selection;
        if (selected->form->formType == 0x1d)
            FUN_1409dcab0(*output, selected);
    }
    return 1;
}
}   // namespace f4m_1409d65a0

// @f4 0x1409d6620
namespace f4m_1409d6620 {
struct BGSInventoryItem; // src: PDB 1.10.155

signed char __fastcall FUN_1401a6c20(BGSInventoryItem* item, __int64 a2); // BGSInventoryItem::IsEquipped // src: PDB 1.10.155
__int64 __fastcall FUN_1409d2d80(const BGSInventoryItem* obj, __int64 a2); // src: PDB 1.10.155

struct BGSInventoryItem // src: PDB 1.10.155
{
    const BGSInventoryItem* pObject; // offset 0x0
};

__int64 __fastcall FUN_1409d6620(const BGSInventoryItem* arItem, BGSInventoryItem* a2) // src: PDB 1.10.155
{
    if (FUN_1401a6c20(a2, 0LL)) {
        return FUN_1409d2d80(arItem->pObject, (__int64)a2);
    }
    return 1LL;
}
}   // namespace f4m_1409d6620

// @f4 0x1409d6890
namespace f4m_1409d6890 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_1409dc5a0(void*, void*);
int FUN_1409d6890(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_1409dc5a0(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_1409d6890

// @f4 0x1409d68f0
namespace f4m_1409d68f0 {
extern "C" void FUN_1409db610(void* self, void* out);

struct Node_1409d68f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

extern "C" int32_t FUN_1409d68f0(void* self, Node_1409d68f0** nodePtr)
{
    Node_1409d68f0* node = *nodePtr;
    if (node != nullptr && node->unk1a == 0x1D) {
        Node_1409d68f0* local = node;
        void* out[2];
        out[0] = &local;
        out[1] = *reinterpret_cast<void**>(self);
        FUN_1409db610(nodePtr, out);
    }
    return 1;
}
}   // namespace f4m_1409d68f0

// @f4 0x1409d6c00
namespace f4m_1409d6c00 {
struct Arg2;
struct Object;
struct Type2_0;
struct Arg1;
struct Type4_8;
struct Type5_8;
struct Type6_0;
struct Type7_10;

struct Arg2
{
	char pad00[0x6];
	unsigned char u6;
};

struct Object
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Type2_0
{
	unsigned char u0;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Type4_8
{
	Type6_0* p0;
	Type5_8* p8;
	Type7_10* p10;
};

struct Type5_8
{
	unsigned __int64 u0;
};

struct Type6_0
{
	unsigned __int64 u0;
};

struct Type7_10
{
	unsigned __int64 u0;
};

unsigned char FUN_1402f3360(Arg1*, unsigned __int64, unsigned int, unsigned __int64);
void FUN_14003bf70(unsigned __int64, Arg1*, unsigned int, unsigned char, unsigned char);

unsigned int FUN_1409d6c00(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	if (!apArg2->u6)
	{
	if (!apThis->p0->u0 || !((unsigned char)(apArg1->u10 >> 7) & 1))
	{
	Type4_8* v0 = apThis->p8;
	unsigned char r0 = FUN_1402f3360(apArg1, v0->p0->u0, 0, v0->p8->u0);
	if ((unsigned char)r0)
	{
	FUN_14003bf70(v0->p10->u0, apArg1, 0, 1, 1);
	}
	}
	}
	return 1;
}
}   // namespace f4m_1409d6c00

// @f4 0x1409d6d70
namespace f4m_1409d6d70 {
extern "C" void FUN_1409dbb30(void* self, void* out);

struct Node_1409d68f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

extern "C" int32_t FUN_1409d6d70(void* self, Node_1409d68f0** nodePtr)
{
    Node_1409d68f0* node = *nodePtr;
    if (node != nullptr && node->unk1a == 0x1D) {
        Node_1409d68f0* local = node;
        void* out[2];
        out[0] = &local;
        out[1] = *reinterpret_cast<void**>(self);
        FUN_1409dbb30(nodePtr, out);
    }
    return 1;
}
}   // namespace f4m_1409d6d70

// @f4 0x1409d6de0
namespace f4m_1409d6de0 {
// addr: 0x1409d6e90
// src: reasoned, PC_PDB_2019 0x1409d6e90
// PowerArmor lambda operator(), checks a stack entry and forwards it


struct Stack_1409d6e90
{
    bool IsBit4Set() const { return ((uiFlags >> 4) & 1) != 0; }
    bool HasLowBits() const { return (uiFlags & 7) != 0; }

    char pad00[0x24];
    uint16_t uiFlags;    // 0x24
};

extern "C" void* FUN_1401e2a10();

struct Checker_1409d6e90
{
    virtual void Unk00();
    virtual bool Check(void* apItem, int aiArg);
};

struct Handler_1409d6e90
{
    void FUN_1409d76c0(void* apArg);
};

struct Owner_1409d6e90
{
    char pad000[0x210];
    Checker_1409d6e90 checker;     // 0x210
    char pad218[0x2A8 - 0x218];
    Handler_1409d6e90 handler;     // 0x2A8
};

struct Lambda_1409d6e90
{
    Owner_1409d6e90** ppOwner;
    void* pArg;

    unsigned int FUN_1409d6de0(const Stack_1409d6e90& arStack) const;
};

unsigned int Lambda_1409d6e90::FUN_1409d6de0(const Stack_1409d6e90& arStack) const
{
    if (!arStack.IsBit4Set())
    {
        if (!arStack.HasLowBits())
            return 1;
        if (!*ppOwner)
            return 1;
        if ((*ppOwner)->checker.Check(FUN_1401e2a10(), 0))
            return 1;
    }
    if (*ppOwner)
    {
        Handler_1409d6e90* handler = &(*ppOwner)->handler;
        if (handler)
            handler->FUN_1409d76c0(pArg);
    }
    return 1;
}
}   // namespace f4m_1409d6de0

// @f4 0x1409d6e90
namespace f4m_1409d6e90 {
// addr: 0x1409d6e90
// src: reasoned, PC_PDB_2019 0x1409d6e90
// PowerArmor lambda operator(), checks a stack entry and forwards it


struct Stack_1409d6e90
{
    bool IsBit4Set() const { return ((uiFlags >> 4) & 1) != 0; }
    bool HasLowBits() const { return (uiFlags & 7) != 0; }

    char pad00[0x24];
    uint16_t uiFlags;    // 0x24
};

extern "C" void* FUN_1401e2a10();

struct Checker_1409d6e90
{
    virtual void Unk00();
    virtual bool Check(void* apItem, int aiArg);
};

struct Handler_1409d6e90
{
    void FUN_1409d7730(void* apArg);
};

struct Owner_1409d6e90
{
    char pad000[0x210];
    Checker_1409d6e90 checker;     // 0x210
    char pad218[0x2A8 - 0x218];
    Handler_1409d6e90 handler;     // 0x2A8
};

struct Lambda_1409d6e90
{
    Owner_1409d6e90** ppOwner;
    void* pArg;

    unsigned int FUN_1409d6e90(const Stack_1409d6e90& arStack) const;
};

unsigned int Lambda_1409d6e90::FUN_1409d6e90(const Stack_1409d6e90& arStack) const
{
    if (!arStack.IsBit4Set())
    {
        if (!arStack.HasLowBits())
            return 1;
        if (!*ppOwner)
            return 1;
        if ((*ppOwner)->checker.Check(FUN_1401e2a10(), 0))
            return 1;
    }
    if (*ppOwner)
    {
        Handler_1409d6e90* handler = &(*ppOwner)->handler;
        if (handler)
            handler->FUN_1409d7730(pArg);
    }
    return 1;
}
}   // namespace f4m_1409d6e90

// @f4 0x1409d6f40
namespace f4m_1409d6f40 {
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
int FUN_1409d6f40(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409d6f40

// @f4 0x1409d6f90
namespace f4m_1409d6f90 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* FUN_14003ca20(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t FUN_1409d3d10(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = FUN_1409d3d10(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t FUN_1409d6f90(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::FUN_1409d6f90(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = FUN_14003ca20(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409d6f90
