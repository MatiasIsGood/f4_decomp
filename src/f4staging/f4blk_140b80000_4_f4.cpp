// src/f4staging/f4blk_140b80000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140b84050
namespace f4m_140b84050 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140b83e30(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140b83f50(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140b84050(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140b83e30(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140b83f50(manager, &pair);
        }
    }
}
}   // namespace f4m_140b84050

// @f4 0x140b84960
namespace f4m_140b84960 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Allocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* Allocate(int size, int align) throw();
};

extern Allocator* DAT_146577eb0;
extern uint8_t DAT_142d21db8[];
extern uint8_t DAT_142d21e78[];
extern uint8_t DAT_142d21ec8[];

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x28];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x97];
    void* me0;
};

extern "C" void FUN_140b822a0(Object2*, void*) throw();
extern "C" void* FUN_14204c570() throw();
extern "C" void FUN_141b41ed0(void*, void*) throw();
extern "C" void FUN_140c8de10(int) throw();
extern "C" void FUN_140bcba60(void*) throw();

struct TLSGuard
{
    uint32_t old;
    TLSGuard(uint32_t v) throw() { old = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~TLSGuard() throw() { DAT_146a8c9c0 = old; }
};

Object2* FUN_140b84960(void* apArg1)
{
    TLSGuard guard(0x42);
    Object2* result = (Object2*)DAT_146577eb0->Allocate(0x108, 0);
    if (result != 0)
    {
        FUN_140b822a0(result, apArg1);
        result->m0 = DAT_142d21db8;
        result->m10 = DAT_142d21e78;
        result->me0 = DAT_142d21ec8;
        void* result3 = FUN_14204c570();
        FUN_141b41ed0(&result->m48, result3);
        FUN_140c8de10(0);
        FUN_140bcba60(result->m40);
    }
    return result;
}
}   // namespace f4m_140b84960

// @f4 0x140b84a20
namespace f4m_140b84a20 {
struct BSFixedString { ~BSFixedString(); void* data; };
struct StringPair_140b84a20 { BSFixedString key; BSFixedString value; };
struct StringPairArray_140b84a20 { StringPair_140b84a20* data; void DestroyRange(uint32_t index, uint32_t count); };
void StringPairArray_140b84a20::DestroyRange(uint32_t index, uint32_t count) { StringPair_140b84a20* p = data + index; for (uint32_t i = 0; i < count; i++) p[i].~StringPair_140b84a20(); }
}   // namespace f4m_140b84a20

// @f4 0x140b84b20
namespace f4m_140b84b20 {
namespace Scaleform {
namespace GFx {

class ObjectInterface;

class Value
{
public:
    enum { VT_Number = 5 };

    bool IsNumber() const { return (type & 0x8f) == VT_Number; }
    bool IsManaged() const { return (type >> 6) & 1; }
    const char* GetString() const
    {
        return IsManaged() ? *(const char**)data.object : (const char*)data.object;
    }
    double GetNumber() const { return data.number; }

    ObjectInterface* pObjectInterface;
    unsigned int type;
    union
    {
        void* object;
        double number;
    } data;
    void* pad18;
};

class Movie;

class FunctionHandler
{
public:
    struct Params
    {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}
}

enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_TERMINAL = 12 };

class BSFixedString
{
public:
    BSFixedString(const char* str);
    ~BSFixedString();
    const char* data;
};

namespace InterfaceStrings
{
const BSFixedString& QTerminalMenu();
}

class BSUIMessageData
{
public:
    static void SendUIStringMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type, const BSFixedString& str);
    static void SendUIStringFloatMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type, const BSFixedString& str, float value);
};

class HolotapeMenu
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params& arParams) const;
};

class TerminalHolotapeMenu : public HolotapeMenu
{
public:
    virtual void ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params& arParams) const;
    char pad[0x108 - 8];
};

// src: PC_PDB_2019 0x140b84b20
void TerminalHolotapeMenu::ProcessChatterImpl(const Scaleform::GFx::FunctionHandler::Params& arParams) const
{
    if (arParams.ArgCount == 1)
    {
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QTerminalMenu(), UI_MESSAGE_TYPE_TERMINAL, BSFixedString(arParams.pArgs[0].GetString()));
    }
    else if (arParams.ArgCount == 2 && arParams.pArgs[1].IsNumber())
    {
        const char* name = arParams.pArgs[0].GetString();
        float value = (float)arParams.pArgs[1].GetNumber();
        BSUIMessageData::SendUIStringFloatMessage(InterfaceStrings::QTerminalMenu(), UI_MESSAGE_TYPE_TERMINAL, BSFixedString(name), value);
    }
}
}   // namespace f4m_140b84b20

// @f4 0x140b84d60
namespace f4m_140b84d60 {
// Rebuilds the Pipboy "GeneralStatsList" Scaleform array: one object per
// stat category (text, statArray) holding one object per shown stat
// (text, value).

struct GFxValue;
void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

struct FixedText
{
    const char* data;
};

struct MemberValue
{
    void*    vtable;
    uint64_t unk08[2];
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18

    T GetValue() const { return value; }
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    MemberValue* Find(const FixedText& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        FUN_141b10830(&hash, name.data, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.data, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};

const char* FUN_141b42900(const FixedText* text);
extern FixedText DAT_145a69500;
extern FixedText DAT_145a69508;
extern FixedText DAT_145a69510;
extern FixedText DAT_145a69518;
extern FixedText DAT_145a69520;

struct TextBase_FUN_141b427e0 : FixedText
{
    ~TextBase_FUN_141b427e0();
};

struct TextCopy_FUN_141b42770 : TextBase_FUN_141b427e0
{
    TextCopy_FUN_141b42770(const TextCopy_FUN_141b42770& source);
};

struct TextRef_FUN_141b427c0 : TextBase_FUN_141b427e0
{
    TextRef_FUN_141b427c0(const FixedText& source);
    const char* c_str() const { return FUN_141b42900(this); }
};

void FUN_1420ff050(void* movie, GFxValue* out);
void FUN_1420ff480(void* movie, GFxValue* out, const char* className, const GFxValue* args, uint32_t argCount);
bool FUN_1420d05e0(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
bool FUN_1420a8060(void* objInterface, void* data, const char* name, GFxValue* val, bool isDisplayObject);
void FUN_1420b9c80(void* objInterface, GFxValue* val, void* data);
bool FUN_1420c2970(void* objInterface, void* data, const GFxValue* val);
bool FUN_1420c74f0(void* objInterface, void* data, uint32_t index, int32_t count);
void FUN_14210ebf0(void* movie);
void FUN_142107210(void* movie);
uint32_t ReadValue28(const ObjectWithValue28* object);

struct ObjectInterface
{
    void* vtable;
    void* movie;                 // 08
};

struct GFxValue
{
    ObjectInterface* pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            FUN_1420b9c80(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }
    bool IsArray() const { return (type & 0x8f) == 9; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool GetMember(const char* name, GFxValue* val) const
    {
        return FUN_1420a8060(pObjectInterface, value.pData, name, val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val)
    {
        return FUN_1420c2970(pObjectInterface, value.pData, &val);
    }

    bool ClearElements()
    {
        return FUN_1420c74f0(pObjectInterface, value.pData, 0, -1);
    }
};

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct StatsData
{
    uint8_t            pad000[0x7b8];
    ObjectWithValue28* categories;   // 7B8
};

extern StatsData* DAT_1458d0af0;

struct StatsPage
{
    void*     unk00;
    GFxValue* root;              // 08

    void FUN_140b84d60();
};

void StatsPage::FUN_140b84d60()
{
    GFxValue list;
    root->GetMember("GeneralStatsList", &list);
    if (list.IsArray()) {
        list.ClearElements();
        void* movie = list.pObjectInterface->movie;
        if (movie)
            FUN_14210ebf0(movie);
        ObjectWithValue28* categories = DAT_1458d0af0->categories;
        for (uint32_t i = 0; i < ReadValue28(categories); ++i) {
            GFxValue entry;
            FUN_1420ff480(movie, &entry, 0, 0, 0);
            GFxValue stats;
            FUN_1420ff050(movie, &stats);
            PipboyObject* category = categories->items[i];
            ObjectWithValue28* statList = (ObjectWithValue28*)category->Find(DAT_145a69508);
            entry.SetMember("text", TextRef_FUN_141b427c0(FindMember<TextCopy_FUN_141b42770>(category, DAT_145a69500)->GetValue()).c_str());
            entry.SetMember("statArray", stats);
            for (uint32_t j = 0; j < ReadValue28(statList); ++j) {
                PipboyObject* stat = statList->items[j];
                uint32_t value = FindMember<uint32_t>(stat, DAT_145a69520)->value;
                bool show = FindMember<bool>(stat, DAT_145a69518)->value;
                if (show || value) {
                    GFxValue statEntry;
                    FUN_1420ff480(movie, &statEntry, 0, 0, 0);
                    statEntry.SetMember("text", TextRef_FUN_141b427c0(FindMember<TextCopy_FUN_141b42770>(stat, DAT_145a69510)->GetValue()).c_str());
                    statEntry.SetMember("value", (int32_t)value);
                    stats.PushBack(statEntry);
                }
            }
            list.PushBack(entry);
        }
        if (movie)
            FUN_142107210(movie);
    }
}
}   // namespace f4m_140b84d60
