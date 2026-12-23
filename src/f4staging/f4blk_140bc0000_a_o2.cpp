// src/f4staging/f4blk_140bc0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140bca1e0
namespace f4m_140bca1e0 {
// addr: 0x140bca1e0
// src: PC_PDB_2019 0x140bca1e0
// src: public symbol name, PC_PDB_2019 0x140bca1e0
// TerminalMenu::SetResponseText(apText, auiHowLongMS)

struct GFxValue_140bca1e0 {
    void* pObjectInterface;
    uint32_t uiType;
    uint32_t uiPad0c;
    const char* pString;
};

struct TerminalMenu_140bca1e0 {
    uint8_t unk00[0x20];
    GFxValue_140bca1e0 kResponseRoot;
    uint64_t unk38;
    void* pMovie;
    uint8_t unk48[0x208];
    uint64_t uiResponseEndTime;
};

extern char DAT_142c4bb83;
extern char DAT_142d27170;
extern uint64_t DAT_145b5b6d8;

void FUN_1412c1230(void* apMovie, GFxValue_140bca1e0* apValue, const char* apText);
void FUN_1420d05e0(void* apObjectInterface, const char* apData, const char* apName, GFxValue_140bca1e0* apValue, bool abIsDisplayObject);
void FUN_1420b9c80(void* apObjectInterface, GFxValue_140bca1e0* apValue, const char* apData);

void FUN_140bca1e0(TerminalMenu_140bca1e0* apThis, const char* apText, uint32_t auiHowLongMS)
{
    const char* text = (apText != 0) ? apText : &DAT_142c4bb83;

    GFxValue_140bca1e0 value;
    value.pObjectInterface = 0;
    value.uiType = 0;
    FUN_1412c1230(apThis->pMovie, &value, text);

    FUN_1420d05e0(apThis->kResponseRoot.pObjectInterface, apThis->kResponseRoot.pString, &DAT_142d27170, &value, (apThis->kResponseRoot.uiType & 0x8F) == 0xA);
    if ((uint8_t)(value.uiType >> 6) & 1)
        FUN_1420b9c80(value.pObjectInterface, &value, value.pString);

    if (*text != 0)
        apThis->uiResponseEndTime = auiHowLongMS + DAT_145b5b6d8;
    else
        apThis->uiResponseEndTime = 0;
}
}   // namespace f4m_140bca1e0

// @f4 0x140bca4c0
namespace f4m_140bca4c0 {
namespace detail
{
    template <class T, bool B>
    class BSFixedString
    {
    public:
        const T* data;
    };
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& a_string);

struct TerminalOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

struct TerminalEntry
{
    uint64_t unk00;
    detail::BSFixedString<char, true> text;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

struct TerminalMenuItem
{
    TerminalEntry* entry;
    TerminalOwner* owner;
};

struct TerminalSoundState
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t time18;
};

struct TerminalTextMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct TerminalTextInserter
{
};

struct TerminalMenu
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    BSTArrayHeapAllocator items;  // 1a0
    BSTArrayBase itemCount;       // 1b0
    uint32_t unk1b4;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    TerminalTextMap textMap;      // 1f0
    uint64_t textMapKey;          // 210
    TerminalSoundState* soundState; // 218
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint32_t state;               // 240
    uint32_t unk244;
    uint64_t nextUpdateTime;      // 248
};

extern uint64_t DAT_145b5b6d8;
extern TerminalOwner* DAT_145a68c38;
extern uint64_t DAT_145a68e40;

uint32_t FUN_140bca440(TerminalMenu* a_menu);
uint32_t FUN_1403070c0(TerminalEntry* a_entry, uint32_t a_arg);
uint32_t FUN_140bcb580(uint32_t a_value);
void FUN_1404348a0(uint32_t a_formID, uint16_t a_value, uint64_t a_arg, TerminalSoundState** a_out);
void FUN_1412be320(const char* a_sound);
bool FUN_1401b2f10(const detail::BSFixedString<char, true>& a_string);
void FUN_140bca1e0(TerminalMenu* a_menu, const char* a_text, uint32_t a_time);
void FUN_141b10830(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);
bool FUN_140bd0820(TerminalTextMap* a_map, uint64_t a_key, uint32_t a_hash, TerminalOwner** a_owner, uint32_t* a_index, TerminalTextInserter* a_out);
void FUN_140bd2f10(TerminalTextMap* a_map);
void FUN_140bc9e00(TerminalMenu* a_menu, uint32_t a_arg);
void FUN_140bc9a10(TerminalMenu* a_menu);

void FUN_140bca4c0(TerminalMenu* a_menu)
{
    TerminalTextInserter result;
    uint32_t index;
    uint32_t hash;
    TerminalOwner* key;
    index = FUN_140bca440(a_menu);
    if (index < a_menu->itemCount.size) {
        uint64_t selected = index;
        TerminalSoundState* sound = a_menu->soundState;
        TerminalEntry* entry = static_cast<TerminalMenuItem*>(a_menu->items.data)[selected].entry;
        sound->unk10 = FUN_140bcb580(FUN_1403070c0(entry, 0));
        sound->time18 = DAT_145b5b6d8 + 5000;
        TerminalOwner* owner = static_cast<TerminalMenuItem*>(a_menu->items.data)[selected].owner;
        FUN_1404348a0(owner ? owner->formID : DAT_145a68c38->formID, entry->unk20, DAT_145a68e40, &a_menu->soundState);
        FUN_1412be320("UITerminalCharEnter");
        FUN_1412be320("UITerminalHardDriveA");
        FUN_1412be320("UITerminalHardDriveB");
        a_menu->nextUpdateTime = DAT_145b5b6d8 + 500;
        if (!FUN_1401b2f10(entry->text)) {
            FUN_140bca1e0(a_menu, GetTextAfterLocalizationId_1401b2e10(entry->text), 5000);
        }
        key = DAT_145a68c38;
        FUN_141b10830(&hash, reinterpret_cast<uint64_t>(key), 0);
        uint32_t keyHash = hash;
        while (!FUN_140bd0820(&a_menu->textMap, a_menu->textMapKey, keyHash, &key, &index, &result)) {
            FUN_140bd2f10(&a_menu->textMap);
        }
        FUN_140bc9e00(a_menu, 0);
        a_menu->state = 7;
        FUN_140bc9a10(a_menu);
    }
}
}   // namespace f4m_140bca4c0

// @f4 0x140bca6a0
namespace f4m_140bca6a0 {
class BSFixedString;

// src: modding community (UI: the menu manager; FUN_142042160 is UI::GetMenuOpen)
class UI {
public:
    bool FUN_142042160(const BSFixedString& menu);
};

extern UI* DAT_1458d0898;  // the UI singleton (modding community: UI::GetSingleton)

// src: reasoned layout from this function: the Pipboy manager (flags at +0x1C6, +0x1C7, a count at +0x1A8)
struct TerminalPipboyState {
    uint8_t unk000[0x1a8];
    uint32_t unk1A8;         // 1A8
    uint8_t unk1AC[0x1a];
    bool unk1C6;             // 1C6
    bool unk1C7;             // 1C7
};

// src: modding community (InputEvent: a device-specific code at +0x10)
struct TerminalInputEvent {
    uint8_t unk00[0x10];
    uint32_t unk10;   // 10
};

class TerminalMenu;
extern TerminalPipboyState* DAT_1459d9dd0;                                      // the Pipboy manager
const BSFixedString& FUN_14204c510();                                          // the menu that blocks input
bool FUN_14210f6f0(TerminalMenu* menu, TerminalInputEvent* event);             // the base menu's check
bool FUN_140bd2c60(TerminalInputEvent* event);                                 // the terminal's own check

// src: RTTI (slot 1 of TerminalMenu's vtable for its input handler); the function's name is not known. Takes the
// event only while the Pipboy manager is idle and the blocking menu is closed, by the base check or (for code 0) the
// terminal's own check.
bool FUN_140bca6a0(TerminalMenu* menu, TerminalInputEvent* event)
{
    TerminalPipboyState* state = DAT_1459d9dd0;
    if (state->unk1C6 || state->unk1C7 || state->unk1A8) {
        return false;
    }
    UI* ui = DAT_1458d0898;
    if (ui->FUN_142042160(FUN_14204c510())) {
        return false;
    }
    if (!FUN_14210f6f0(menu, event) && (event->unk10 != 0 || !FUN_140bd2c60(event))) {
        return false;
    }
    return true;
}
}   // namespace f4m_140bca6a0

// @f4 0x140bcac00
namespace f4m_140bcac00 {
void FUN_141b41d40(char**, const char*);
void FUN_142936bcc(char*);
extern char DAT_142bcaa20[];
extern char* DAT_145a65830;
extern uint32_t DAT_145a65838;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140bcac00(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145a65838;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a65838 = value2;
        FUN_141b41d40(&DAT_145a65830, "Activate");
        FUN_142936bcc(DAT_142bcaa20);
    }
    char* value6 = DAT_145a65830;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x28));
    bool value8 = value7 == value6;
    return value8;
}
}   // namespace f4m_140bcac00

// @f4 0x140bcac60
namespace f4m_140bcac60 {
class MemoryManager;
class MessageMenuManager;
class BGSNote;
class TESObjectREFR;

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void* FUN_141b0efd0(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
extern void FUN_141b10d00(BSTArrayBase* self) throw();
extern void FUN_141b10fd0(BSTArrayHeapAllocator* self) throw();

struct ObjectRefHandle
{
    ObjectRefHandle() throw() : iBits(0) {}
    uint32_t iBits;
};

extern BGSNote* FUN_140bcb820(ObjectRefHandle& arhHolotapeOriginalRef, unsigned int& aruiCurrentHolotapeBaseID, unsigned short& arusCurrentHolotapeRefID) throw();

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apcMessageA, const char* apcSoundA, bool abThrottle, bool abWarning) throw();
}

struct BSScrapArrayAllocator
{
    BSScrapArrayAllocator() throw() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

struct ButtonArray : BSScrapArrayAllocator
{
    BSTArrayBase base;

    ButtonArray() throw() { FUN_141b10d00(&base); }
    ~ButtonArray() throw();
};
extern void FUN_140af75a0(ButtonArray* self) throw();
inline ButtonArray::~ButtonArray() throw() { FUN_140af75a0(this); }

class IMessageBoxCallback;
extern void FUN_1412ad4e0(MessageMenuManager* self, const char* apHeaderText, const char* apBodyText, IMessageBoxCallback* apCallback, int aWarningContext, const ButtonArray& arButtonNamesA, bool abModal, bool aEnsureUnique) throw();
extern const char DAT_142c4bb83[];

class __declspec(novtable) IMessageBoxCallback
{
public:
    IMessageBoxCallback() throw() : uiRefCount(0) {}
    virtual ~IMessageBoxCallback();
    long uiRefCount;
};

namespace TerminalMenuUtils
{
class HolotapeSelectionCallback : public IMessageBoxCallback
{
public:
    HolotapeSelectionCallback() throw()
    {
        FUN_141b10fd0(&HolotapeAllocator);
        FUN_141b10d00(&HolotapeBase);
    }
    virtual ~HolotapeSelectionCallback();

    BSTArrayHeapAllocator HolotapeAllocator;
    BSTArrayBase HolotapeBase;

    static void* operator new(size_t aSize) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), aSize, 0, false);
    }
    static void operator delete(void*) throw() {}
};
}

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) throw() : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer() throw()
    {
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pObject;
};

struct HolotapeFunctor
{
    ButtonArray& ButtonA;
    TerminalMenuUtils::HolotapeSelectionCallback*& pholotapeSelectionPostProcessor;
};
extern int FUN_140bce840(HolotapeFunctor* self, BGSNote* apNote) throw();

template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
    explicit BSTArrayIterator(T* p) throw() : pCurrent(p) {}
    T& operator*() const throw() { return *pCurrent; }
    BSTArrayIterator& operator++() throw()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const throw() { return pCurrent != arOther.pCurrent; }
};

template <class T>
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() throw() { return Iterator(!size ? 0 : static_cast<T*>(data)); }
    Iterator end() throw() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

struct NoteOwner
{
    uint8_t pad00[0x4a8];
    PtrArray<BGSNote*> NoteA;
};

extern NoteOwner* DAT_1458d0af0;
extern MessageMenuManager* DAT_1458d0ae8;
extern const char* DAT_143731c30;
extern const char* DAT_143731c18;

class TerminalMenu
{
public:
    bool OnHolotapeActivate();
    void RemoveHolotape() throw();
    void PopulateList() throw();
};

// src: PC_PDB_2019 0x140bcac60
bool TerminalMenu::OnHolotapeActivate()
{
    unsigned short usRefID;
    ObjectRefHandle hHolotape;
    unsigned int uiBaseID;
    if (FUN_140bcb820(hHolotape, uiBaseID, usRefID)) {
        RemoveHolotape();
        PopulateList();
        return true;
    }

    ButtonArray ButtonA;
    TerminalMenuUtils::HolotapeSelectionCallback* pholotapeSelectionPostProcessor = new TerminalMenuUtils::HolotapeSelectionCallback;
    BSTSmartPointer<IMessageBoxCallback> spCallback(pholotapeSelectionPostProcessor);
    HolotapeFunctor functor = { ButtonA, pholotapeSelectionPostProcessor };
    for (BGSNote* pNote : DAT_1458d0af0->NoteA) {
        if (FUN_140bce840(&functor, pNote) != 1)
            break;
    }
    if (!ButtonA.base.size)
        SendHUDMessage::ShowHUDMessage(DAT_143731c30, 0, true, true);
    else
        FUN_1412ad4e0(DAT_1458d0ae8, DAT_142c4bb83, DAT_143731c18, pholotapeSelectionPostProcessor, 0x1a, ButtonA, false, false);
    return true;
}
}   // namespace f4m_140bcac60

// @f4 0x140bcaff0
namespace f4m_140bcaff0 {
extern "C" void* FUN_140ae5ca0(void* member);
extern "C" void FUN_140ae6c80(void* found, void* job, void* data);

// A constant two-float value passed to the callback.  src: reasoned name
extern "C" uint8_t DAT_143782988[];

// The job object whose virtual slot 9 is toggled.  src: reasoned name
class Job {
public:
    virtual void unknown00();  // 0x00
    virtual void unknown08();  // 0x08
    virtual void unknown10();  // 0x10
    virtual void unknown18();  // 0x18
    virtual void unknown20();  // 0x20
    virtual void unknown28();  // 0x28
    virtual void unknown30();  // 0x30
    virtual void unknown38();  // 0x38
    virtual void unknown40();  // 0x40
    virtual void SetFlag(bool enabled);  // 0x48
};

// The owner carrying the lookup member at 0x48.  src: reasoned name
struct JobOwner {
    char pad00[0x48];
    char lookup[1];  // 0x48
};

// Toggles both jobs around the owner lookup, feeding the found entry to the callback.  src: reasoned name
void JobOwner_Sync(JobOwner* self, Job* job, Job* other)
{
    job->SetFlag(true);

    void* found = FUN_140ae5ca0(self->lookup);
    if (found != NULL)
        FUN_140ae6c80(found, job, DAT_143782988);

    other->SetFlag(false);
}
}   // namespace f4m_140bcaff0
