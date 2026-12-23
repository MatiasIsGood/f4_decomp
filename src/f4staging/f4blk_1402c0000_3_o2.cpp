// src/f4staging/f4blk_1402c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1402c36c0
namespace f4m_1402c36c0 {
void FUN_1405977c0();

void FUN_1402c36c0(void)
{
    FUN_1405977c0();
    return;
}
}   // namespace f4m_1402c36c0

// @f4 0x1402c36d0
namespace f4m_1402c36d0 {
void FUN_140597830();

void FUN_1402c36d0(void)
{
    FUN_140597830();
    return;
}
}   // namespace f4m_1402c36d0

// @f4 0x1402c36e0
namespace f4m_1402c36e0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x74];
	unsigned __int64 u88;
};

void FUN_1405978d0();

void FUN_1402c36e0(Object* apThis)
{
	apThis->u10 = apThis->u10 & 0xffffbfff;
	apThis->u88 = 0;
	FUN_1405978d0();
}
}   // namespace f4m_1402c36e0

// @f4 0x1402c3ac0
namespace f4m_1402c3ac0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1402c3ac0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1402c3ac0

// @f4 0x1402c3af0
namespace f4m_1402c3af0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1402c3af0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1402c3af0

// @f4 0x1402c3b30
namespace f4m_1402c3b30 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1402c3b30(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1402c3b30

// @f4 0x1402c3b60
namespace f4m_1402c3b60 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1402c3b60(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1402c3b60

// @f4 0x1402c3b90
namespace f4m_1402c3b90 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c3b90(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c3b90

// @f4 0x1402c3c10
namespace f4m_1402c3c10 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402c3c10(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c3c10

// @f4 0x1402c3ca0
namespace f4m_1402c3ca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c3ca0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402c3ca0

// @f4 0x1402c3cf0
namespace f4m_1402c3cf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402c3cf0(ManagedObject* const& object)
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
}   // namespace f4m_1402c3cf0

// @f4 0x1402c3d70
namespace f4m_1402c3d70 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402c3d70(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402c3d70

// @f4 0x1402c3d90
namespace f4m_1402c3d90 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1402c3d90(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1402c3d90

// @f4 0x1402c3e00
namespace f4m_1402c3e00 {
class TESForm;
class FormEntryArray;

struct FormEntry1402c3e00 {
    TESForm* form;
};

struct FormTypeCollector1402c3e00 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1402c3e00* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1402c3e00(FormTypeCollector1402c3e00* collector, const FormEntry1402c3e00& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1402c3e00

// @f4 0x1402c3e40
namespace f4m_1402c3e40 {
void FUN_1400115b0(void* apArg1);

int FUN_1402c3e40(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1402c3e40

// @f4 0x1402c3e80
namespace f4m_1402c3e80 {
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
int FUN_1402c3e80(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1402c3e80

// @f4 0x1402c3fc0
namespace f4m_1402c3fc0 {
class FlaggedObject_1402c3fc0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual bool unk30();

    uint8_t field08[0x0C];
    uint8_t flags;
};

void FUN_1402c3fc0(FlaggedObject_1402c3fc0* object, bool enable)
{
    if (enable && object->unk30())
        return;

    object->flags &= 0xFD;
    object->flags |= (uint8_t)((enable & 1) * 2);
}
}   // namespace f4m_1402c3fc0
