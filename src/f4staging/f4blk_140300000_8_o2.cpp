// src/f4staging/f4blk_140300000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140308050
namespace f4m_140308050 {
extern "C" void* FUN_140411410(void* self, void* out);
extern "C" void* FUN_14204c570();
extern "C" void FUN_1412b9970(void* self, int flag, void* ptr);
extern "C" void FUN_1412b9a70(void* self, int flag, void* ptr);

extern "C" void FUN_140308050(void* self, void* arg)
{
    if (arg != nullptr) {
        void* out;
        void* result = FUN_140411410(arg, &out);
        void* mgr = FUN_14204c570();
        FUN_1412b9970(mgr, 1, result);
        return;
    }
    void* mgr = FUN_14204c570();
    FUN_1412b9a70(mgr, 1, self);
}
}   // namespace f4m_140308050

// @f4 0x1403080b0
namespace f4m_1403080b0 {
// src: PDB 1.10.155
enum LOCK_LEVEL
{
    kLockLevel_Unlocked = -1,
    kLockLevel_Easy = 0,
    kLockLevel_Average = 1,
    kLockLevel_Hard = 2,
    kLockLevel_VeryHard = 3,
    kLockLevel_RequiresKey = 4,
    kLockLevel_Inaccessible = 5,
    kLockLevel_Terminal = 6,
    kLockLevel_Barred = 7,
    kLockLevel_Chained = 8
};

class TESObjectREFR;
class TESKey;

// src: PDB 1.10.155
struct REFR_LOCK
{
    unsigned char cBaseLevel;
    TESKey* pKey;
    char cFlags;

    // src: reasoned from the level adjustment
    bool IsLeveled() const
    {
        const unsigned int leveledFlagShift = 2;
        // Q14: Narrow the shifted flags before testing the leveled bit.
        const unsigned char difficultyFlags = static_cast<unsigned char>(
            static_cast<unsigned int>(cFlags) >> leveledFlagShift);
        return (difficultyFlags & 1) != 0;
    }

    unsigned int uiNumTries;

    LOCK_LEVEL GetLockLevel(TESObjectREFR* apRef) const; // src: PC_PDB_2019 0x1400b7d40
};

class TESObjectREFR
{
public:
    REFR_LOCK* GetLock() const; // src: PC_PDB_2019 0x14047fee0
    unsigned short GetCalcLevel(bool abAdjustLevel) const; // src: PC_PDB_2019 0x14047f570
};

class Actor
{
public:
    unsigned short GetLevel() const; // src: PC_PDB_2019 0x140d79e90
};

extern SettingT<GameSettingCollection> fHackLevelMult; // src: PC_PDB_2019 0x1436e29f8
extern Actor* DAT_145aa4388; // src: PDB 1.10.155 pPlayer

// src: PC_PDB_2019 0x1403080b0
class BGSTerminal
{
public:
    LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1403080b0
LOCK_LEVEL BGSTerminal::GetHackDifficultyLockLevel(TESObjectREFR* apRef)
{
    REFR_LOCK* lock = apRef->GetLock();
    int difficulty = kLockLevel_Unlocked;
    if (lock != nullptr)
    {
        difficulty = lock->GetLockLevel(apRef);
        if (lock->IsLeveled())
        {
            const unsigned short level = apRef ? apRef->GetCalcLevel(false) : DAT_145aa4388->GetLevel();
            const int maxDifficulty = kLockLevel_VeryHard;
            const int adjustment = static_cast<int>(static_cast<unsigned int>(
                fHackLevelMult.uValue.f * level));
            difficulty += adjustment;
            if (difficulty > maxDifficulty)
                difficulty = maxDifficulty;
        }
    }
    return static_cast<LOCK_LEVEL>(difficulty);
}
}   // namespace f4m_1403080b0

// @f4 0x140308150
namespace f4m_140308150 {
// src: BGSTerminal virtual slot 64 (Activate).

extern "C" const char DAT_142c4bb83[];

class FixedStringBuffer260
{
public:
    char buffer[0x108];
    const char* text;
    uint32_t length;

    FixedStringBuffer260() : text(0), length(0) {}
    const char* c_str() const { return text ? text : DAT_142c4bb83; }
};

int FormatFixedString260(FixedStringBuffer260* out, const char* format, ...);

class ObjectRefHandle
{
public:
    uint32_t handle;
    ObjectRefHandle() {}
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;

    void DecRef()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    uint8_t pad00[0x20];
    BSHandleRefObject handleRef;
};

class ProcessLists_FUN_140e753a0
{
public:
    ObjectRefHandle GetHandle_FUN_140e753a0();
};

class NameHolder
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual const char* GetName();
};

class NamedForm
{
public:
    uint8_t pad00[0x68];
    NameHolder name;
};

class TerminalEntry
{
public:
    uint8_t pad00[8];
    NamedForm* form;
    uint8_t flags;
};

class MenuHolder
{
public:
    uint8_t pad00[0x18];
    void* menu;
};

class Actor_FUN_140308150
{
public:
    void* vtbl;
    uint8_t pad08[0x12c];
    uint32_t flags134;
    uint8_t pad138[0x300 - 0x138];
    void* process;

    void Notify() { typedef void (*Fn)(Actor_FUN_140308150*); ((Fn*)vtbl)[0x7c8 / 8](this); }
};

class PlayerData_FUN_140308150
{
public:
    uint8_t pad00[0x300];
    ProcessLists_FUN_140e753a0* lists;
    uint8_t pad308[0xbc0 - 0x308];
    uint32_t state;

    bool IsKnown_FUN_140eba4e0(void* p);
};

class BGSTerminal;

extern Actor_FUN_140308150* DAT_1459d6fd0;
extern PlayerData_FUN_140308150* DAT_145aa4388;
extern ObjectRefHandle DAT_1438cce04;
extern void* DAT_1458ceb28;
extern void* DAT_1458cee98;
extern const char* DAT_14372ef48;
extern const char* DAT_143731a98;
extern const char* DAT_143731a80;
extern const char* DAT_143730b20;
extern const char* DAT_143731a68;

TerminalEntry* FUN_14047fee0(TESObjectREFR* ref);
MenuHolder* FUN_140480060(TESObjectREFR* ref);
void FUN_1412b02c0();
void FUN_14000ac90(const ObjectRefHandle& handle, TESObjectREFR*& out);
void FUN_14124b180(void* manager, TESObjectREFR* ref);
bool FUN_140308580(TESObjectREFR* ref);
void FUN_140ae1e90(const char* text, const char* sound, bool a, bool b);
void FUN_140e3a4d0(void* process, Actor_FUN_140308150* actor, int a, int b, TESObjectREFR* target, void* c, bool d, bool e, bool f, bool g);
bool FUN_14047f770(TESObjectREFR* ref, Actor_FUN_140308150* actor, bool a, void* b);
int FUN_1403080b0(BGSTerminal* terminal, TESObjectREFR* ref);
void* FUN_140411410(TESObjectREFR* ref, uint32_t* out);
bool FUN_140d90410(Actor_FUN_140308150* actor, NamedForm* form, void* a, int b, int c, uint32_t* out);
void FUN_1400b7e10(void* menu, void* a);
void FUN_1403edba0(TESObjectREFR* ref);
void FUN_14003b0a0(FixedStringBuffer260* out, const char* text, void* a);
bool FUN_1406648f0(int state);
bool FUN_14047f0b0(TESObjectREFR* ref);
int FUN_140f0f190(void* a, PlayerData_FUN_140308150* b, uint32_t* out);
void* FUN_14047ed20(TESObjectREFR* ref);
void FUN_140d84a60(Actor_FUN_140308150* actor, TESObjectREFR* target, void* a, int b);
void FUN_140315610(BGSTerminal* terminal, TESObjectREFR* target, Actor_FUN_140308150* actor, void* object, int count);

class BGSTerminal
{
public:
    bool Activate(TESObjectREFR* target, Actor_FUN_140308150* activator, void* object, int count);
};

bool BGSTerminal::Activate(TESObjectREFR* target, Actor_FUN_140308150* activator, void* object, int count)
{
    if (!activator)
        return false;

    bool result = true;
    TerminalEntry* entry = FUN_14047fee0(target);
    MenuHolder* holder = FUN_140480060(target);
    uint32_t unused = 0;
    bool isPlayer = activator == DAT_1459d6fd0;

    if (activator->flags134 & 0xc0000)
    {
        if (isPlayer)
        {
            DAT_145aa4388->state = 0;
            FUN_1412b02c0();
            ProcessLists_FUN_140e753a0* lists = DAT_145aa4388->lists;
            ObjectRefHandle handle(lists ? ObjectRefHandle(lists->GetHandle_FUN_140e753a0()) : ObjectRefHandle(DAT_1438cce04));
            TESObjectREFR* refOut = 0;
            FUN_14000ac90(handle, refOut);
            TESObjectREFR* ref = refOut;
            if (ref)
            {
                FUN_14124b180(DAT_1458ceb28, ref);
                ref->handleRef.DecRef();
            }
        }
        activator->Notify();
    }
    else if (FUN_140308580(target))
    {
        if (isPlayer)
            FUN_140ae1e90(DAT_14372ef48, 0, true, true);
        result = false;
    }
    else
    {
        if (isPlayer)
            FUN_140e3a4d0(activator->process, activator, 7, 0x78, target, 0, false, false, false, false);

        if (entry && (entry->flags & 1) && (isPlayer || !FUN_14047f770(target, activator, true, 0)))
        {
            int state = FUN_1403080b0(this, target);
            bool known;
            uint32_t tmp;
            PlayerData_FUN_140308150* data;
            if (isPlayer && (data = DAT_145aa4388)->IsKnown_FUN_140eba4e0(FUN_140411410(target, &tmp)))
                known = true;
            else
                known = false;
            bool blocked = (unsigned)(state - 4) <= 1 || known;

            if (state != 5 && entry->form && FUN_140d90410(activator, entry->form, 0, 1, 0, &unused))
            {
                if (holder)
                {
                    FUN_1400b7e10(holder->menu, 0);
                    FUN_1403edba0(target);
                }
            }
            else if (blocked)
            {
                if (isPlayer)
                {
                    if (state != 5)
                    {
                        FixedStringBuffer260 text;
                        if (known)
                            FUN_14003b0a0(&text, DAT_143731a98, 0);
                        else if (entry->form)
                        {
                            const char* format = DAT_143731a80;
                            FormatFixedString260(&text, format, entry->form->name.GetName());
                        }
                        else if (state == 4)
                            FUN_14003b0a0(&text, DAT_143730b20, 0);
                        FUN_140ae1e90(text.c_str(), 0, true, true);
                    }
                    result = false;
                }
            }
            else if (isPlayer && !FUN_1406648f0(state))
            {
                FUN_140ae1e90(DAT_143731a68, 0, true, true);
                result = false;
            }
        }

        uint32_t mode = 1;
        if (isPlayer && target && FUN_14047f0b0(target) && !FUN_14047f770(target, activator, true, 0) &&
            FUN_140f0f190(DAT_1458cee98, DAT_145aa4388, &mode) > 0)
        {
            FUN_140d84a60(activator, target, FUN_14047ed20(target), -1);
        }

        if (result)
            FUN_140315610(this, target, activator, object, count);
    }
    return result;
}
}   // namespace f4m_140308150

// @f4 0x140308580
namespace f4m_140308580 {
struct Object_140308580;
struct Object2_140308580;

Object_140308580* FUN_140481000(Object_140308580* reference, Object2_140308580* keyword);
bool FUN_14047c9a0(Object_140308580* reference);
bool FUN_14047c3f0(Object_140308580* reference, bool flag);

bool FUN_140308580(Object_140308580* reference)
{
    bool result = false;
    if (reference != 0)
    {
        Object_140308580* linked = FUN_140481000(reference, 0);
        if (linked != 0 && FUN_14047c9a0(linked))
        {
            bool keep = FUN_14047c3f0(linked, true);
            if (!keep)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_140308580

// @f4 0x140308600
namespace f4m_140308600 {
extern "C" void FUN_1403292b0(void* self, void* buffer);
// src: PC_PDB_2019 0x140308600
void FUN_140308600(void* self, void* buffer) { FUN_1403292b0(self, buffer); }
}   // namespace f4m_140308600

// @f4 0x140308610
namespace f4m_140308610 {
void FUN_140329300();

void FUN_140308610(void)
{
    FUN_140329300();
    return;
}
}   // namespace f4m_140308610

// @f4 0x140308620
namespace f4m_140308620 {
void FUN_140152bb0();

void FUN_140308620(void)
{
    FUN_140152bb0();
    return;
}
}   // namespace f4m_140308620

// @f4 0x140308630
namespace f4m_140308630 {
void* FUN_140308630(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140308630

// @f4 0x140308640
namespace f4m_140308640 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140308640(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140308640

// @f4 0x140308670
namespace f4m_140308670 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140308670(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140308670

// @f4 0x140308690
namespace f4m_140308690 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_140308690;

struct Object_140308690
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

int FUN_140152370(Object_140308690*, int, int);

int FUN_140308690(Object_140308690* apArg1, int apArg2)
{
    if ((apArg1 != 0 && apArg1->m1a == 0x37) && apArg2 != 0x43534443)
    {
        return FUN_140152370(apArg1, 0x2a, apArg2);
    }
    return 0;
}
}   // namespace f4m_140308690

// @f4 0x1403086d0
namespace f4m_1403086d0 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x08.  src: reasoned name
struct Holder {
    char unknown000[8];
    Member member;
};

void FUN_14072aae0(Member* member, Item* item);

// Hands the captured item to the holder's member; always continues.
int FUN_1403086d0(Item* const* item, Holder* holder)
{
    FUN_14072aae0(&holder->member, *item);
    return 1;
}
}   // namespace f4m_1403086d0

// @f4 0x140308720
namespace f4m_140308720 {
uint64_t FUN_1400548c0(uint64_t, uint64_t, uint64_t);
void FUN_140308cd0(uint64_t, uint64_t, uint64_t);
void FUN_14072aae0(uint64_t, uint64_t);

uint64_t FUN_140308720(uint64_t *argument1,int64_t argument2)

{
  char value1;
  
  if ((*(uint8_t *)(argument2 + 0x22) & 4) != 0) {
    value1 = (char)(FUN_1400548c0((uint64_t)(argument2 + 0x10),(uint64_t)(argument1[1]),(uint64_t)(*argument1)));
    if (value1 == '\0') goto finish;
  }
  if ((*(uint8_t *)(argument2 + 0x22) & 0x20) != 0) {
    FUN_140308cd0((uint64_t)(argument2 + 0x10),(uint64_t)(argument1[1]),(uint64_t)(*argument1));
  }
finish:
  FUN_14072aae0((uint64_t)(argument2 + 0x18),(uint64_t)(*argument1));
  *(int *)argument1[2] = *(int *)argument1[2] + 1;
  return 1;
}
}   // namespace f4m_140308720

// @f4 0x1403087a0
namespace f4m_1403087a0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403087a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403087a0

// @f4 0x140308820
namespace f4m_140308820 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140308820(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140308820

// @f4 0x1403088d0
namespace f4m_1403088d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403088d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1403088d0

// @f4 0x140308920
namespace f4m_140308920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140308920(ManagedObject* const& object)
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
}   // namespace f4m_140308920

// @f4 0x1403089a0
namespace f4m_1403089a0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1403089a0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403089a0

// @f4 0x1403089c0
namespace f4m_1403089c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1403089c0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1403089c0

// @f4 0x140308a10
namespace f4m_140308a10 {
class TESForm;
class FormEntryArray;

struct FormEntry140308a10 {
    TESForm* form;
};

struct FormTypeCollector140308a10 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140308a10* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140308a10(FormTypeCollector140308a10* collector, const FormEntry140308a10& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140308a10

// @f4 0x140308a50
namespace f4m_140308a50 {
void FUN_1400115b0(void* apArg1);

int FUN_140308a50(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140308a50

// @f4 0x140308a90
namespace f4m_140308a90 {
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
int FUN_140308a90(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140308a90

// @f4 0x140308ac0
namespace f4m_140308ac0 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int aFormID);

    // Turns a form ID read from a file into a form pointer.  src: PC_PDB_2019 0x1400a6430 (template argument)
    template <class T>
    struct DefaultFormIDResolver
    {
        static T* Resolve(unsigned int aFormID)  // src: reasoned name
        {
            return dynamic_cast<T*>(GetFormByNumericID(aFormID));
        }
    };

    // Replaces the form ID stored in arpForm with the form it names; false when that form does not exist.
    // src: PC_PDB_2019 0x1400a6430 (TESObjectREFR instance)
    template <class T, class Resolver>
    static bool InitItemTT(T*& arpForm, unsigned int& aFormID, TESForm* apOwner)
    {
        aFormID = *reinterpret_cast<unsigned int*>(&arpForm);
        if (!aFormID || !apOwner) {
            return true;
        }
        AddCompileIndex(aFormID, apOwner->GetFile(-1));
        arpForm = Resolver::Resolve(aFormID);
        return arpForm != 0;
    }

    // src: PC_PDB_2019 0x1400a6390 (TESObjectREFR instance)
    template <class T>
    static bool InitItemT(T*& arpForm, unsigned int& aFormID, TESForm* apOwner)
    {
        return InitItemTT<T, DefaultFormIDResolver<T> >(arpForm, aFormID, apOwner);
    }
};

class BGSNote : public TESForm
{
public:
    virtual ~BGSNote();
};

class TESCondition
{
public:
    void InitItem(TESForm* apForm);

    void* head;
};

class BGSTerminal : public TESForm
{
public:
    virtual ~BGSTerminal();

    // One entry of a terminal menu (0x28 bytes).  src: PC_PDB_2019 0x140306f60 (copy constructor)
    class MenuItem
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
        union {
            unsigned int formID;           // src: reasoned name
            BGSTerminal* submenu;          // src: reasoned name
            BGSNote* note;                 // src: reasoned name
        };
        TESCondition conditions;           // src: reasoned name
        uint16_t unk20;
        uint8_t flags;                     // src: reasoned name
        uint8_t unk23;
    };
};

// The values every menu item is resolved against.  src: reasoned name
struct MenuItemInitContext
{
    TESForm* owner;
    unsigned int* formID;
    unsigned int* count;
};

// The menu items of a terminal.  src: PC_PDB_2019 0x140309500 (AddUninitialized)
struct BGSTerminal_MenuItemArray
{
    // src: reasoned name
    BGSTerminal::MenuItem* begin() { return base.size == 0 ? 0 : static_cast<BGSTerminal::MenuItem*>(allocator.data); }
    // src: reasoned name
    BGSTerminal::MenuItem* end() { return base.size == 0 ? 0 : static_cast<BGSTerminal::MenuItem*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Resolves the submenu or note form ID of every menu item, then the item's conditions, counting the items.
uint32_t FUN_140308ac0(BGSTerminal_MenuItemArray& aItems, MenuItemInitContext& aContext)
{
    BGSTerminal::MenuItem* item = aItems.begin();
    BGSTerminal::MenuItem* last = aItems.end();
    for (; item != last; ++item) {
        if (!(item->flags & 4) || TESForm::InitItemT(item->submenu, *aContext.formID, aContext.owner)) {
            if (item->flags & 0x20) {
                TESForm::InitItemT(item->note, *aContext.formID, aContext.owner);
            }
        }
        item->conditions.InitItem(aContext.owner);
        ++*aContext.count;
    }
    return 1;
}
}   // namespace f4m_140308ac0

// @f4 0x140308c10
namespace f4m_140308c10 {
struct Element
{
    uint8_t unknown000[0x8];
    uint8_t unknown008[0x8];
};

struct ElementArray
{
    Element* begin;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void FUN_14072aae0(void* field, void* value);

uint32_t FUN_140308c10(ElementArray* array, void* const* source)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        FUN_14072aae0(element->unknown008, *source);
    return 1;
}
}   // namespace f4m_140308c10

// @f4 0x140308cd0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSNote_DEFINED")
namespace f4m_140308cd0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSNote_DEFINED
#define F4_FORM_REFERENCE_BGSNote_DEFINED
class BGSNote : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140308cd0(FormReference<BGSNote>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSNote*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140308cd0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSNote_DEFINED")

// @f4 0x140308d50
namespace f4m_140308d50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140308d50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140308d50

// @f4 0x140308d70
namespace f4m_140308d70 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140308d70(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140308d70

// @f4 0x140308dd0
namespace f4m_140308dd0 {
class TESForm;
class BGSTerminal;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSTerminal, 55>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(55, this);
}
}   // namespace f4m_140308dd0

// @f4 0x140308e40
namespace f4m_140308e40 {
// FUN_140308e40: runs FUN_1401b2cf0 on itself and FUN_14072aa00 on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_140308e40 {
    uint64_t unk00;  // 00

    void FUN_14072aa00();
};

struct Object_140308e40 {
    uint64_t unk00;  // 00
    Part_140308e40 part;  // 08

    void FUN_1401b2cf0();
    Object_140308e40* FUN_140308e40();
};

Object_140308e40* Object_140308e40::FUN_140308e40()
{
    FUN_1401b2cf0();
    part.FUN_14072aa00();
    return this;
}
}   // namespace f4m_140308e40

// @f4 0x140308e60
namespace f4m_140308e60 {
void FUN_14072aa20(uint64_t);
void FUN_141b427e0(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_140308e60(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_14072aa20((uint64_t)(value1 + 8));
        FUN_141b427e0((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140308e60

// @f4 0x140308ed0
namespace f4m_140308ed0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

void FUN_140307100(void* element) throw();
void FUN_14072aa20(void* member) throw();
void FUN_141b427e0(void* member) throw();

struct Element_140308ed0
{
    ~Element_140308ed0() throw()
    {
        FUN_140307100(this);
        FUN_14072aa20(&member18);
        FUN_141b427e0(&member08);
        FUN_141b427e0(&member00);
    }

    void* member00;         // 0x00
    void* member08;         // 0x08
    char pad10[8];
    char member18[0x10];    // 0x18
};

class Outer_FUN_140308ed0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Outer_FUN_140308ed0() throw();
};

Outer_FUN_140308ed0::~Outer_FUN_140308ed0() throw()
{
    Element_140308ed0* items = (Element_140308ed0*)data;
    if (items)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t n = count;
            do
            {
                items->~Element_140308ed0();
                ++items;
                --n;
            } while (n != 0);
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140308ed0

// @f4 0x140308f90
namespace f4m_140308f90 {
class TESForm;
class BGSTerminal;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSTerminal, 55>::~ConcreteFormFactory()
{
    FUN_140151c30(55);
    FUN_140151af0(this);
}
}   // namespace f4m_140308f90

// @f4 0x140308ff0
namespace f4m_140308ff0 {
struct FixedString140308ff0 {
    const char* data;
};
// BSFixedString destructor.
void FUN_141b427e0(FixedString140308ff0* string);
// Destructor of the member at +8.
void FUN_14072aa20(void* member);

// A named entry: the name, then its data.
struct NamedEntry140308ff0 {
    FixedString140308ff0 name;  // 00
    char data[8];               // 08

    void FUN_140308ff0();
};

// Destructor: destroy the data, then the name.
void NamedEntry140308ff0::FUN_140308ff0()
{
    FUN_14072aa20(data);
    FUN_141b427e0(&name);
}
}   // namespace f4m_140308ff0
