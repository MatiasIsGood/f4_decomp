// src/f4staging/f4blk_140ec0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"

// @f4 0x140ec8730
namespace f4m_140ec8730 {
extern uint8_t DAT_145ac7c58[];   // handled first and last
extern uint8_t DAT_143796298[];   // the list taken from

void FUN_141b109b0(void* value);                              // the first step
void FUN_140eca730(void* list, void** removed, void* extra);  // takes from the list
void FUN_141b10c00(void* value);                              // the last step

// src: the function's name is not known. Runs FUN_141b109b0 on DAT_145ac7c58, takes from the DAT_143796298 list into a local, then
// runs FUN_141b10c00 on DAT_145ac7c58.
void FUN_140ec8730()
{
    FUN_141b109b0(DAT_145ac7c58);
    {
        void* removed;
        FUN_140eca730(DAT_143796298, &removed, 0);
    }
    FUN_141b10c00(DAT_145ac7c58);
}
}   // namespace f4m_140ec8730

// @f4 0x140ec8770
namespace f4m_140ec8770 {
// src: PC_PDB_2019 0x140ec8770

class MemoryManager;
class PlayerCharacter;

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern const char* DAT_14372f098;
extern const char* DAT_14372ee88;
extern const char DAT_142c4bb83[];
extern PlayerCharacter* DAT_145aa4388;

class MagicItem;

class TESFullName
{
public:
    static const char* GetFullName(TESForm const* apForm);
};

class MagicItem : public TESForm
{
};

class MagicTarget
{
public:
    bool IsSpellTarget(MagicItem* apItem);
};

class MemoryManager
{
public:
    void Deallocate(void* apData, bool abFree);

protected:
    static void UpdateInitState(char* apState, unsigned int* apValue);
};

struct StringBufferReleaser : public MemoryManager
{
    static void Release(char* apData)
    {
        if (apData)
        {
            if (DAT_1438cce00 != 2)
                UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);

            DAT_1438cc980.Deallocate(apData, false);
        }
    }
};

class BSString
{
public:
    BSString() : m_data(nullptr), m_size(0), m_capacity(0) {}

    char* m_data;
    unsigned short m_size;
    unsigned short m_capacity;
};

class PlayerCharacter
{
public:
    unsigned char m_reserved[0x110];
    MagicTarget m_magicTarget;
};

int FormatBSString(BSString* apString, const char* apFormat, ...);

namespace UIUtils
{
    void PlayMenuSound(const char* apSound);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apText, const char* apSound, bool abFlag, bool abPriority);
}


class WornOffChemNotifier
{
public:
    int operator()(MagicItem* apItem, bool* apOut) const;
};

int WornOffChemNotifier::operator()(MagicItem* apItem, bool* apOut) const
{
    if (!DAT_145aa4388->m_magicTarget.IsSpellTarget(apItem))
    {
        UIUtils::PlayMenuSound("UIHealthChemsWearOff");

        BSString message;

        const char* pName = TESFullName::GetFullName(apItem);
        if (!pName || !*pName)
            pName = DAT_14372f098;

        FormatBSString(&message, DAT_14372ee88, pName);

        char* pText = message.m_data;
        SendHUDMessage::ShowHUDMessage(pText ? pText : DAT_142c4bb83, nullptr, true, true);

        *apOut = true;

        StringBufferReleaser::Release(pText);
    }

    return 1;
}
}   // namespace f4m_140ec8770

// @f4 0x140ec8890
namespace f4m_140ec8890 {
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
bool FUN_140ec8890(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140ec8890

// @f4 0x140ec8910
namespace f4m_140ec8910 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ec8910(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ec8910

// @f4 0x140ec8990
namespace f4m_140ec8990 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ec8990(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ec8990

// @f4 0x140ec8a10
namespace f4m_140ec8a10 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ec8a10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ec8a10

// @f4 0x140ec8a90
namespace f4m_140ec8a90 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ec8a90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ec8a90

// @f4 0x140ec8b20
namespace f4m_140ec8b20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ec8b20(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ec8b20

// @f4 0x140ec8b40
namespace f4m_140ec8b40 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140ec8b40(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ec8b40

// @f4 0x140ec8b90
namespace f4m_140ec8b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ec8b90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ec8b90

// @f4 0x140ec8be0
namespace f4m_140ec8be0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ec8be0(ManagedObject* const& object)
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
}   // namespace f4m_140ec8be0

// @f4 0x140ec8c60
namespace f4m_140ec8c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ec8c60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ec8c60

// @f4 0x140ec8cb0
namespace f4m_140ec8cb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ec8cb0(ManagedObject* const& object)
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
}   // namespace f4m_140ec8cb0

// @f4 0x140ec8d10
namespace f4m_140ec8d10 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140ec8d10(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140ec8d10

// @f4 0x140ec8d30
namespace f4m_140ec8d30 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_140ec8d30(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140ec8d30

// @f4 0x140ec8d60
namespace f4m_140ec8d60 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140ec8d60(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140ec8d60

// @f4 0x140ec8d80
namespace f4m_140ec8d80 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* apManager, void* apArg);

bool FUN_140ec8d80(void* apArg)
{
	FUN_140109b50(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140ec8d80

// @f4 0x140ec8e10
namespace f4m_140ec8e10 {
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
int FUN_140ec8e10(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140ec8e10

// @f4 0x140ec8e50
namespace f4m_140ec8e50 {
void FUN_1400115b0(void* apArg1);

int FUN_140ec8e50(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140ec8e50

// @f4 0x140ec8f60
namespace f4m_140ec8f60 {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor (its arguments first)
struct FloatTargetFunctor {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void FUN_140fc7320(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the functor's float and pointer to FUN_140fc7320 for the event's target
// when there is one; returns 1.
uint32_t FUN_140ec8f60(FloatTargetFunctor* functor, FloatTargetEvent* event)
{
    void* target = event->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->arguments;
        FUN_140fc7320(target, *arguments->value, arguments->other);
    }
    return 1;
}
}   // namespace f4m_140ec8f60

// @f4 0x140ec8fb0
namespace f4m_140ec8fb0 {
// src: reasoned layout from this function: the functor's arguments (a float by address, then a pointer)
struct FloatTargetArguments {
    const float* value;   // 00
    void* other;          // 08
};

// src: reasoned layout from this function: the functor (its arguments first)
struct FloatTargetFunctor {
    FloatTargetArguments* arguments;   // 00
};

// src: reasoned layout from this function: the holder (the target at +0x28)
struct FloatTargetHolder {
    uint8_t unk00[0x28];
    void* target;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct FloatTargetEvent {
    uint8_t unk00[0x20];
    FloatTargetHolder* holder;   // 20
};

void FUN_140fc7320(void* target, float value, void* other);   // the handling

// src: the function's name is not known. Passes the functor's float and pointer to FUN_140fc7320 for the event's target
// when there is one; returns 1.
uint32_t FUN_140ec8fb0(FloatTargetFunctor* functor, FloatTargetEvent* event)
{
    void* target = event->holder->target;
    if (target) {
        FloatTargetArguments* arguments = functor->arguments;
        FUN_140fc7320(target, *arguments->value, arguments->other);
    }
    return 1;
}
}   // namespace f4m_140ec8fb0
