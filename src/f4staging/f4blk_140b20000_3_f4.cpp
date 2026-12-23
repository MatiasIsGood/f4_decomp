// src/f4staging/f4blk_140b20000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140b23180
#pragma push_macro("VSLOT")
namespace f4m_140b23180 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BGSKeyword
{
public:
    const char* GetDisplayName() const;
};

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A
    };

    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
        bool PushBack(void* pdata, const Value& value);
    };

    union ValueUnion
    {
        int IValue;
        unsigned UValue;
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    ~Value() { if (IsManagedValue()) ReleaseManagedValue(); Type = VT_Undefined; }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
    bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

class Movie
{
public:
    // CreateObject (no name in the map)
    void FUN_1420ff480(Value* pval, const char* className, const Value* pargs, unsigned nargs);
};
}
}

class BGSObjectInstanceExtra;

// Names of the members the examine menu sets on each slot object.
extern const char DAT_142d1bd28[];
extern const char DAT_142c9e610[];
extern const char DAT_142d1a3c0[];

#define VSLOT(n) virtual void VirtualSlot##n();

class ExamineMenu
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37)
    virtual BGSObjectInstanceExtra* VirtualSlot38();   // +0x130: the examined item's instance data
    VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68)
    virtual bool VirtualSlot69(BGSKeyword* apKeyword);   // +0x228

    char cPad08[0x40 - 0x08];
    Scaleform::GFx::Movie* uiMovie;   // 40
    char cPad48[0x5ed - 0x48];
    bool bFlag5ed;                    // 5ED
};

// The outer lambda's second by-reference capture; its type is not known (only its address is passed on).
struct ExamineModEntry;

// The captures of the per-mod lambda this function builds (all by reference, in order of first use).
struct ExamineSlotModLambda
{
    const BSTTuple<unsigned int, BGSKeyword*>& rtuple;
    ExamineModEntry*& rpEntry;
    ExamineMenu* const& rpMenu;
    Scaleform::GFx::Value& robj;
    Scaleform::GFx::Value& rslotList;
    bool& rbnameFound;
};

// The game builds this object on the stack around the per-mod lambda: a stop flag and the functor, both by
// reference; lambda_a687... (the type the callee is instantiated with) captures it by reference.
struct ExamineSlotModWrapper
{
    bool& rbStop;
    ExamineSlotModLambda& rfunc;
};

struct lambda_a687f2d4cab31158512ee36627f26c91
{
    ExamineSlotModWrapper& rwrapper;
};

class BGSObjectInstanceExtra
{
public:
    void FUN_140b2cd70(const lambda_a687f2d4cab31158512ee36627f26c91& arFunc) const;
};

// src: PC_PDB_2019 name <lambda_a26b14a33f77c792f6853fc038c6b042>::operator() (Game/Interface/Menus/ExamineMenu.cpp):
// the lambda ExamineMenu hands each mod slot to; captures this, one reference and the slot list.
struct ExamineSlotLambda
{
    BSContainer::ForEachResult operator()(const BSTTuple<unsigned int, BGSKeyword*>& atuple) const;

    ExamineMenu* pMenu;
    ExamineModEntry*& rpEntry;
    Scaleform::GFx::Value& rslotList;
};

// src: PC_PDB_2019 0x140b23180
BSContainer::ForEachResult ExamineSlotLambda::operator()(const BSTTuple<unsigned int, BGSKeyword*>& atuple) const
{
    Scaleform::GFx::Value obj;
    pMenu->uiMovie->FUN_1420ff480(&obj, 0, 0, 0);
    bool bnameFound = false;
    Scaleform::GFx::Value slotName(atuple.second->GetDisplayName());
    obj.SetMember(DAT_142d1bd28, slotName);
    obj.SetMember(DAT_142c9e610, Scaleform::GFx::Value(true));
    BGSObjectInstanceExtra* pExtra = pMenu->VirtualSlot38();
    if (pExtra)
    {
        ExamineSlotModLambda kModFunc = { atuple, rpEntry, pMenu, obj, rslotList, bnameFound };
        bool bStop = false;
        ExamineSlotModWrapper kWrapper = { bStop, kModFunc };
        lambda_a687f2d4cab31158512ee36627f26c91 kFunc = { kWrapper };
        pExtra->FUN_140b2cd70(kFunc);
    }
    if (!pMenu->bFlag5ed && !bnameFound && atuple.second->GetDisplayName() && strlen(atuple.second->GetDisplayName()))
    {
        obj.SetMember(DAT_142d1a3c0, Scaleform::GFx::Value(pMenu->VirtualSlot69(atuple.second) ? 1 : 2));
        obj.SetMember("text", Scaleform::GFx::Value(atuple.second->GetDisplayName()));
        rslotList.PushBack(obj);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140b23180
#pragma pop_macro("VSLOT")

// @f4 0x140b23ea0
namespace f4m_140b23ea0 {
// Builds one perk entry object for the perk list of a menu and pushes it into the list array.
// src: reasoned name (member names such as nullMod, text, rank, description, hasRequired and perkData in the executable)

struct MovieInterface;
struct MovieValue;
void FUN_1420d05e0(MovieInterface*, void*, const char*, const MovieValue*, bool);
void FUN_1420b9c80(MovieInterface*, MovieValue*, void*);
void FUN_1420c2970(MovieInterface*, void*, const MovieValue*);

struct MovieValue
{
    MovieInterface* objectInterface;
    enum Type { Undefined, Boolean = 2, UInt = 4, String = 6, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; void* object; bool boolean; const char* text; } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit MovieValue(uint32_t v) : objectInterface(0), type(UInt) { data.integer = v; }
    explicit MovieValue(const char* v) : objectInterface(0), type(String) { data.text = v; }
    ~MovieValue() { Clear(); }
    void Clear()
    {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
        {
            FUN_1420b9c80(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void SetBoolean(bool v)
    {
        Clear();
        type = Boolean;
        data.boolean = v;
    }
    bool GetBool() const { return data.boolean; }
    void Set(const char* name, const MovieValue& value)
    {
        FUN_1420d05e0(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
    void PushBack(const MovieValue& value) { FUN_1420c2970(objectInterface, data.object, &value); }
};

struct MovieView;
void FUN_1420ff480(MovieView* movie, MovieValue* out, const char* className, const MovieValue* args, uint32_t count);
void FUN_1420ff050(MovieView* movie, MovieValue* out);
void FUN_1412c1230(MovieView* movie, MovieValue* out, const char* text);

class TESForm;

extern "C" const char DAT_142c4bb83[];

class BSString
{
public:
    BSString() : data(0), size(0), capacity(0) {}
    ~BSString();
    const char* c_str() const { return data ? data : DAT_142c4bb83; }
    char* data;
    uint16_t size;
    uint16_t capacity;
};

class TESDescription
{
public:
    void Get(BSString* out, TESForm* owner);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline void HeapFree(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
}

inline BSString::~BSString()
{
    if (data)
    {
        HeapFree(data);
        data = 0;
    }
}

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct TESFullName
{
    virtual void V00();
    // slot 8
    const char* GetFullName() { return ((const char*(*)(TESFullName*))(*(void***)this)[8])(this); }
};

struct PerkKeywordData
{
    bool FUN_1402f6810(void* keyword);
};

struct Globals
{
    uint8_t pad000[0xB18];
    void* nullModKeyword;
};
Globals* FUN_14006b2a0();

class BGSPerk
{
public:
    void* vtable;
    uint8_t pad08[0x20 - 0x08];
    TESFullName fullName;
    uint8_t pad28[0x30 - 0x28];
    TESDescription description;
    uint8_t pad31[0xB0 - 0x31];
    PerkKeywordData keywords;

    // slot 58
    const char* GetEditorName() { return ((const char*(*)(BGSPerk*))((void**)vtable)[58])(this); }
};

struct ConditionList
{
    bool FUN_14072af80(void* subject, void* target);
};

struct PerkLink
{
    uint8_t pad00[0x58];
    void* conditions;
};

struct PerkEntry
{
    BGSPerk* perk;
    PerkLink* link;
    void* owner;
    uint8_t pad18[0x30 - 0x18];
    uint8_t rank;
};

bool FUN_1402e81e0(void* owner, void* list, void* a, void* b);
extern void* DAT_145aa4388;

// One rank of the visible list.
struct RankElement
{
    void* data[2];
};

struct RankIterator
{
    RankIterator(RankElement* e) : element(e) {}
    bool operator!=(const RankIterator& other) const { return element != other.element; }
    void operator++() { ++element; }
    RankElement* element;
};

struct RankArray : BSTArrayHeapAllocator, BSTArrayBase
{
    RankElement* Data() const { return (RankElement*)data; }
    RankIterator begin() const { return RankIterator(size == 0 ? 0 : Data()); }
    RankIterator end() const { return RankIterator(size == 0 ? 0 : Data() + size); }
};

struct RankLock
{
    void FUN_141b10930();
    void FUN_141b10bf0();
};

// Holds the read lock of the rank list; released by hand.
struct RankLockGuard
{
    RankLockGuard(RankLock* l) : lock(l) { lock->FUN_141b10930(); }
    void Release()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }
    RankLock* lock;
};

struct RankList
{
    uint8_t pad00[0x58];
    RankArray ranks;
    uint8_t pad70[0x78 - 0x70];
    RankLock lock;
};

struct MenuData
{
    uint8_t pad00[0xF8];
    RankList* rankList;
};

class PerkMenu
{
public:
    void* vtable;
    uint8_t pad08[0x40 - 0x08];
    MovieView* movie;
    uint8_t pad48[0xE0 - 0x48];
    MenuData* data;
    uint8_t padE8[0x250 - 0xE8];
    uint8_t requirementList[8];

    // slot 64
    const char* GetRankText(uint8_t rank) { return ((const char*(*)(PerkMenu*, uint8_t))((void**)vtable)[64])(this, rank); }
    // slot 67
    void Refresh() { ((void(*)(PerkMenu*))((void**)vtable)[67])(this); }
};

void FUN_140b21660(PerkMenu* menu, PerkEntry* entry, MovieValue* out);

struct PerkSearch
{
    bool FUN_141270670(PerkLink* link);
};
extern PerkSearch* DAT_145a5fc90;
extern void* DAT_145adc630;
extern void* DAT_145adc638;
extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142d1ccc0[];  // "nullMod"
extern "C" const char DAT_142c7cb48[];  // "%s %s"
extern "C" const char DAT_142d1cbc0[];  // "rank"
extern "C" const char DAT_142d1bd00[];  // "modTaggedForSearch"
extern "C" const char DAT_142d1bd18[];  // "perkData"
extern "C" const char DAT_142d1a378[];  // "text"
extern "C" const char DAT_142d1bcd0[];  // "noScroll"
extern "C" const char DAT_142d1bce0[];  // "description"
extern "C" const char DAT_142d1bcf0[];  // "hasRequired"


struct PerkListBuilder;

// Context for the rank visitor.
struct RankVisitor
{
    PerkEntry* entry;
    PerkListBuilder* builder;
    MovieValue* object;
    bool* found;
};
int FUN_140b24e70(RankVisitor* visitor, RankElement* element);

struct RankSource
{
    void FUN_140b2b440(void* arg);
};
RankSource* FUN_1404011f0();
void* FUN_1401a5f80();

struct RankSourceArg
{
    void* key;
    RankVisitor* visitor;
};

// Context for the follow-up visitor.
struct LinkVisitor
{
    BGSPerk** perk;
    uint8_t* rank;
    PerkEntry* entry;
    int32_t* selectIndex;
    int32_t* count;
    void* extra;
};

struct LinkVisitorArg
{
    bool* done;
    LinkVisitor* visitor;
};

struct LinkSource
{
    void FUN_140b2c890(LinkVisitorArg* arg);
};

struct PerkListBuilder
{
    PerkMenu* menu;
    MovieValue* list;
    LinkSource** source;
    int32_t* selectIndex;
    int32_t* count;
    void* extra;

    int FUN_140b23ea0(PerkEntry* entry);
};

int PerkListBuilder::FUN_140b23ea0(PerkEntry* entry)
{
    BGSPerk* perk = entry->perk;
    MovieValue object;
    MovieValue nullModValue;
    FUN_1420ff480(menu->movie, &object, 0, 0, 0);
    nullModValue.SetBoolean(perk->keywords.FUN_1402f6810(FUN_14006b2a0()->nullModKeyword));
    object.Set(DAT_142d1ccc0, nullModValue);
    uint8_t rank = entry->rank;
    char buffer[260];
    memset(buffer, 0, sizeof(buffer));
    if (rank > 1 && !nullModValue.GetBool())
    {
        BGSPerk* form = perk;
        const char* rankText = menu->GetRankText(rank);
        FormatTextBuffer(buffer, sizeof(buffer), DAT_142c7cb48, form->fullName.GetFullName(), rankText);
    }
    else
        strcpy_s(buffer, sizeof(buffer), perk->fullName.GetFullName());
    MovieValue textValue;
    FUN_1412c1230(menu->movie, &textValue, strlen(buffer) ? buffer : perk->GetEditorName());
    object.Set(DAT_142d1a378, textValue);
    {
        MovieValue noScroll(true);
        object.Set(DAT_142d1bcd0, noScroll);
    }
    bool found = false;
    {
    RankVisitor visitor;
    visitor.entry = entry;
    visitor.builder = this;
    visitor.object = &object;
    visitor.found = &found;
    RankList* rankList = menu->data->rankList;
    if (rankList)
    {
        RankLockGuard guard(&rankList->lock);
        for (RankIterator it = rankList->ranks.begin(), end = rankList->ranks.end(); it != end; ++it)
        {
            if (FUN_140b24e70(&visitor, it.element) != 1)
                break;
        }
        guard.Release();
    }
    else
    {
        RankSource* source = FUN_1404011f0();
        if (source)
        {
            RankSourceArg arg;
            arg.key = FUN_1401a5f80();
            arg.visitor = &visitor;
            source->FUN_140b2b440(&arg);
        }
    }
    }
    {
        MovieValue rankValue((uint32_t)rank);
        object.Set(DAT_142d1cbc0, rankValue);
    }
    BSString description;
    perk->description.Get(&description, 0);
    {
        MovieValue descriptionValue(description.c_str());
        object.Set(DAT_142d1bce0, descriptionValue);
    }
    menu->Refresh();
    bool hasRequired = (FUN_1402e81e0(entry->owner, menu->requirementList, 0, 0)
        && (!entry->link || !entry->link->conditions
            || ((ConditionList*)&entry->link->conditions)->FUN_14072af80(DAT_145aa4388, DAT_145aa4388)))
        || found;
    {
        MovieValue hasRequiredValue(hasRequired);
        object.Set(DAT_142d1bcf0, hasRequiredValue);
    }
    PerkSearch* search = DAT_145a5fc90;
    DAT_145adc630 = 0;
    DAT_145adc638 = 0;
    MovieValue taggedValue;
    taggedValue.SetBoolean(search->FUN_141270670(entry->link));
    object.Set(DAT_142d1bd00, taggedValue);
    MovieValue perkData;
    FUN_1420ff050(menu->movie, &perkData);
    if (entry->link)
        FUN_140b21660(menu, entry, &perkData);
    object.Set(DAT_142d1bd18, perkData);
    list->PushBack(object);
    if (*source && *selectIndex == -1)
    {
        LinkVisitor linkVisitor;
        linkVisitor.perk = &perk;
        linkVisitor.rank = &rank;
        linkVisitor.entry = entry;
        linkVisitor.selectIndex = selectIndex;
        linkVisitor.count = count;
        linkVisitor.extra = extra;
        bool done = false;
        LinkVisitorArg arg;
        arg.done = &done;
        arg.visitor = &linkVisitor;
        (*source)->FUN_140b2c890(&arg);
    }
    ++*count;
    return 1;
}
}   // namespace f4m_140b23ea0
