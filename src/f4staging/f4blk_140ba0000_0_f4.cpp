// src/f4staging/f4blk_140ba0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ba0570
namespace f4m_140ba0570 {
// Copies one Pipboy entry (a few named values plus an array of sub-entries)
// into a new Scaleform object and appends it to a Scaleform array.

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

extern FixedText DAT_145a69dd0;
extern FixedText DAT_145a69da0;
extern FixedText DAT_145a69dc0;
extern FixedText DAT_145a69db0;
extern FixedText DAT_145a69db8;
extern FixedText DAT_145a69da8;
extern FixedText DAT_145a69dc8;
extern FixedText DAT_145a685e8;
extern FixedText DAT_145a68610;
extern FixedText DAT_145a68600;
extern FixedText DAT_145a68608;
extern FixedText DAT_145a685f0;
extern FixedText DAT_145a685f8;

void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);
const char* FUN_141b42900(const FixedText* text);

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
void FUN_1420ff480(void* movie, GFxValue* out, const char* className, const GFxValue* args, uint32_t argCount);
void FUN_1420ff050(void* movie, GFxValue* out);
bool FUN_1420d05e0(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void FUN_1420b9c80(void* objInterface, GFxValue* val, void* data);
bool FUN_1420c2970(void* objInterface, void* data, const GFxValue* val);
ObjectWithValue28* FUN_140b85640(PipboyObject* object, FixedText* name);
uint32_t ReadValue28(const ObjectWithValue28* object);

struct GFxValue
{
    void*    pObjectInterface;
    uint32_t type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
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

    bool SetMember(const char* name, const GFxValue& val)
    {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val)
    {
        return FUN_1420c2970(pObjectInterface, value.pData, &val);
    }
};

struct EntryContext
{
    void**    movie;             // 00
    GFxValue* list;              // 08
};

inline MemberEntry* FindEntry(PipboyObject* object, const char* key, uint32_t hash)
{
    MemberEntry* entry = &object->entries[hash & (object->capacity - 1)];
    if (entry && entry->next) {
        while (entry->key != key) {
            entry = entry->next;
            if (!entry || entry == object->sentinel) {
                entry = 0;
                break;
            }
        }
    } else {
        entry = 0;
    }
    return entry;
}

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

int FUN_140ba0570(EntryContext* ctx, PipboyObject* object)
{
    if (FindMember<bool>(object, DAT_145a69dd0)->value) {
        GFxValue entry;
        FUN_1420ff480(*ctx->movie, &entry, 0, 0, 0);

        entry.SetMember(FUN_141b42900(&DAT_145a685e8), TextRef_FUN_141b427c0(FindMember<TextCopy_FUN_141b42770>(object, DAT_145a69da0)->GetValue()).c_str());
        entry.SetMember(FUN_141b42900(&DAT_145a68610), FindMember<uint32_t>(object, DAT_145a69dc0)->value);
        entry.SetMember(FUN_141b42900(&DAT_145a68600), FindMember<int32_t>(object, DAT_145a69db0)->value);
        entry.SetMember(FUN_141b42900(&DAT_145a68608), FindMember<bool>(object, DAT_145a69db8)->value);

        ObjectWithValue28* items = FUN_140b85640(object, &DAT_145a69dc8);
        GFxValue list;
        FUN_1420ff050(*ctx->movie, &list);
        for (uint32_t i = 0; i < ReadValue28(items); ++i) {
            GFxValue item;
            FUN_1420ff480(*ctx->movie, &item, 0, 0, 0);
            PipboyObject* sub = items->items[i];
            item.SetMember(FUN_141b42900(&DAT_145a685f0), FindMember<uint32_t>(sub, DAT_145a69da8)->value);
            item.SetMember(FUN_141b42900(&DAT_145a685e8), TextRef_FUN_141b427c0(FindMember<TextCopy_FUN_141b42770>(sub, DAT_145a69da0)->GetValue()).c_str());
            item.SetMember(FUN_141b42900(&DAT_145a68600), FindMember<int32_t>(sub, DAT_145a69db0)->value);
            entry.SetMember(FUN_141b42900(&DAT_145a68608), FindMember<bool>(object, DAT_145a69db8)->value);
            list.PushBack(item);
        }
        entry.SetMember(FUN_141b42900(&DAT_145a685f8), list);
        ctx->list->PushBack(entry);
    }
    return 1;
}
}   // namespace f4m_140ba0570
