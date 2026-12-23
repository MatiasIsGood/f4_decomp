// src/f4staging/f4blk_140f20000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140f22c70
namespace f4m_140f22c70 {
void FUN_140011500(void *object);

int FUN_140f22c70(void *object) {
  FUN_140011500(*reinterpret_cast<void **>(object));
  return 1;
}
}   // namespace f4m_140f22c70

// @f4 0x140f22ca0
namespace f4m_140f22ca0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f22ca0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140f22ca0

// @f4 0x140f22cd0
namespace f4m_140f22cd0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140f22cd0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f22cd0

// @f4 0x140f22d50
namespace f4m_140f22d50 {
struct Manager140f22d50 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager140f22d50* DAT_1438ccfd0;
// Register (id, object) in the manager's handle table.
void FUN_140006a20(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor140f22d50 {
    uint32_t id;

    bool FUN_140f22d50(void* const* object);
};

bool Visitor140f22d50::FUN_140f22d50(void* const* object)
{
    if (*object != NULL)
    {
        FUN_140006a20(DAT_1438ccfd0->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_140f22d50

// @f4 0x140f22de0
namespace f4m_140f22de0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f22de0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f22de0

// @f4 0x140f22e00
namespace f4m_140f22e00 {
// Callee declarations
extern void __fastcall FUN_140004050(void* a1, void* a2);
extern void* DAT_1438ccfd8;

// Lambda helper: forces the handle through the global singleton, always succeeds // src: PDB 1.10.155
char __cdecl FUN_140f22e00(void* aHandle) {
    FUN_140004050(DAT_1438ccfd8, aHandle);
    return 1;
}
}   // namespace f4m_140f22e00

// @f4 0x140f22e50
namespace f4m_140f22e50 {
// Singleton holding the animation entry database; the entry database base is at +0x100.
extern unsigned __int64 DAT_1438ccfd0;

// Ctrl is a volatile atomic word in the resource entry.
struct AnimationDBCtrl
{
	volatile unsigned int Value;
};

struct AnimationDBEntry
{
	char NameID[0xc];
	AnimationDBCtrl Ctrl;
};

// BSResource::EntryDBBase<BShkbHkxDB::DBTraits>::ForceLoadEntry // src: PDB 1.10.155
extern void FUN_1400041b0(void *aDBBase, AnimationDBEntry *aEntry);

// <lambda_d7ad0377756a91a7a8c24900977bf5a2>::operator() // src: PDB 1.10.155
bool FUN_140f22e50(void *aHandle, AnimationDBEntry **aEntries)
{
	AnimationDBEntry *entry = *aEntries;
	unsigned __int64 instance = DAT_1438ccfd0;

	unsigned int state = entry->Ctrl.Value & 0x70000000u;
	state += 0xF0000000u;
	if ((state & 0xEFFFFFFFu) == 0)
	{
		FUN_1400041b0((void *)(instance + 0x100), entry);
		(void)entry->Ctrl.Value;
	}
	return true;
}
}   // namespace f4m_140f22e50

// @f4 0x140f22ea0
namespace f4m_140f22ea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f22ea0(ManagedObject* const& object)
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
}   // namespace f4m_140f22ea0

// @f4 0x140f22f40
namespace f4m_140f22f40 {
struct EntryFilter140f22f40 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_140f22f40(const EntryFilter140f22f40* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_140f22f40

// @f4 0x140f22f80
namespace f4m_140f22f80 {
void FUN_1400115b0(void* apArg1);

int FUN_140f22f80(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f22f80

// @f4 0x140f22fc0
namespace f4m_140f22fc0 {
struct Form_140f22fc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f22fc0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f22fc0** form);

struct Functor_140f22fc0
{
    const uint8_t* formType;
    Collector_140f22fc0** collector;

    uint32_t operator()(Form_140f22fc0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f22fc0(Functor_140f22fc0* self, Form_140f22fc0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f22fc0
