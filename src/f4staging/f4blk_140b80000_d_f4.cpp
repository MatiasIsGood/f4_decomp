// src/f4staging/f4blk_140b80000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b8d5c0
namespace f4m_140b8d5c0 {
// PipboyInventoryMenu virtual slot 2: rebuilds the inventory Scaleform data from the Pipboy data
// store (item lists, sort mode, selection), each item as an object with its sub-entries.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSlot
{
    explicit ContextSlot(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t  old;
};

struct GFxValue;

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
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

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

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};

uint32_t ReadValue28(const ObjectWithValue28* object);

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

struct ObjectInterface
{
    void* vtable;
    void* movieRoot;             // 08
};

bool FUN_1420a8060(ObjectInterface* objInterface, void* data, const char* name, GFxValue* val, bool isDisplayObject);
bool FUN_1420d05e0(ObjectInterface* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void FUN_1420b9c80(ObjectInterface* objInterface, GFxValue* val, void* data);
bool FUN_1420c2970(ObjectInterface* objInterface, void* data, const GFxValue* val);
bool FUN_1420c74f0(ObjectInterface* objInterface, void* data, uint32_t index, int32_t count);
bool FUN_1420ce690(ObjectInterface* objInterface, void* data, uint32_t size);
void FUN_1420ff480(void* movie, GFxValue* out, const char* className, const GFxValue* args, uint32_t argCount);
void FUN_1420ff050(void* movie, GFxValue* out);
void FUN_14210ebf0(void* movie);
void FUN_142107210(void* movie);

struct GFxValue
{
    ObjectInterface* pObjectInterface;
    uint32_t         type;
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

    bool GetMember(const char* name, GFxValue* val)
    {
        return FUN_1420a8060(pObjectInterface, value.pData, name, val, IsDisplayObject());
    }
    bool SetMember(const char* name, const GFxValue& val)
    {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }
    bool PushBack(const GFxValue& val)
    {
        return FUN_1420c2970(pObjectInterface, value.pData, &val);
    }
    bool ClearElements()
    {
        return FUN_1420c74f0(pObjectInterface, value.pData, 0, -1);
    }
    bool SetArraySize(uint32_t size)
    {
        return FUN_1420ce690(pObjectInterface, value.pData, size);
    }
};

struct MoviePtr
{
    void* movie;

    MoviePtr(void* m) { if (m) FUN_14210ebf0(m); movie = m; }
    ~MoviePtr() { if (movie) FUN_142107210(movie); }
};

struct PipboyObjectIterator
{
    PipboyObject** ptr;

    PipboyObjectIterator(PipboyObject** p) : ptr(p) {}
    bool operator!=(const PipboyObjectIterator& other) const { return ptr != other.ptr; }
    PipboyObjectIterator& operator++() { ++ptr; return *this; }
    PipboyObject* operator*() const { return *ptr; }
};

struct PipboyObjectList
{
    PipboyObject** data;
    uint32_t       capacity;
    uint32_t       pad0c;
    uint32_t       size;

    PipboyObjectIterator begin() { return PipboyObjectIterator(size == 0 ? 0 : data); }
    PipboyObjectIterator end() { return PipboyObjectIterator(size == 0 ? 0 : data + size); }
};

struct PipboyDataManager
{
    uint8_t          pad000[0x440];
    PipboyObject*    inventory;  // 440
    uint8_t          pad448[0x60];
    PipboyObjectList itemLists;  // 4a8
};

extern PipboyDataManager* DAT_1458d0af0;

struct InventoryContext
{
    MoviePtr* movie;
    GFxValue* lists;
    uint32_t* count;
    GFxValue* root;
};

int FUN_140b90f10(InventoryContext* ctx, PipboyObject* list);

struct PipboyInventoryMenu
{
    void*     vtable;
    GFxValue* menuObj;           // 08

    void FUN_140b8d5c0();
};

extern FixedText DAT_145a680c8;
extern FixedText DAT_145a68200;
extern FixedText DAT_145a681c0;
extern FixedText DAT_145a681e0;
extern FixedText DAT_145a681c8;
extern FixedText DAT_145a680e8;
extern FixedText DAT_145a68118;
extern FixedText DAT_145a681d8;
extern FixedText DAT_145a68100;
extern FixedText DAT_145a681d0;
extern FixedText DAT_145a680e0;
extern FixedText DAT_145a69448;
extern FixedText DAT_145a69458;
extern FixedText DAT_145a69450;
extern FixedText DAT_145a69338;
extern FixedText DAT_145a69360;
extern FixedText DAT_145a69370;
extern FixedText DAT_145a69348;
extern FixedText DAT_145a693d8;
extern FixedText DAT_145a694c8;

template <class T>
static inline void SetMemberFrom(GFxValue* target, const FixedText& name, PipboyObject* source, const FixedText& key)
{
    target->SetMember(FUN_141b42900(&name), GFxValue(FindMember<T>(source, key)->value));
}

void PipboyInventoryMenu::FUN_140b8d5c0()
{
    ContextSlot context(0x42);
    {
    GFxValue root;
    menuObj->GetMember(FUN_141b42900(&DAT_145a680c8), &root);
    GFxValue lists;
    menuObj->GetMember(FUN_141b42900(&DAT_145a68200), &lists);
    MoviePtr movie(root.pObjectInterface->movieRoot);
    root.ClearElements();
    lists.ClearElements();
    lists.SetArraySize(12);
    uint32_t count = 0;
    {
        InventoryContext ctx = { &movie, &lists, &count, &root };
        PipboyObjectList& itemLists = DAT_1458d0af0->itemLists;
        PipboyObjectIterator it = itemLists.begin();
        PipboyObjectIterator last = itemLists.end();
        for (; it != last; ++it) {
            if (FUN_140b90f10(&ctx, *it) != 1)
                break;
        }
    }
    PipboyObject* inventory = DAT_1458d0af0->inventory;
    SetMemberFrom<uint32_t>(menuObj, DAT_145a681c0, inventory, DAT_145a69448);
    SetMemberFrom<bool>(menuObj, DAT_145a681e0, inventory, DAT_145a69458);
    ObjectWithValue28* items = (ObjectWithValue28*)inventory->Find(DAT_145a69450);
    if (items) {
        GFxValue list;
        menuObj->GetMember(FUN_141b42900(&DAT_145a681c8), &list);
        list.ClearElements();
        for (uint32_t i = 0; i < ReadValue28(items); ++i) {
            PipboyObject* item = items->items[i];
            GFxValue entry;
            FUN_1420ff480(movie.movie, &entry, 0, 0, 0);
            {
                TextCopy_FUN_141b42770 name = FindMember<TextCopy_FUN_141b42770>(item, DAT_145a69338)->value;
                entry.SetMember(FUN_141b42900(&DAT_145a680e8), GFxValue(TextRef_FUN_141b427c0(name).c_str()));
            }
            SetMemberFrom<bool>(&entry, DAT_145a68118, item, DAT_145a69360);
            SetMemberFrom<uint32_t>(&entry, DAT_145a681d8, item, DAT_145a69370);
            SetMemberFrom<uint32_t>(&entry, DAT_145a68100, item, DAT_145a69348);
            GFxValue subList;
            GFxValue sub;
            FUN_1420ff050(movie.movie, &subList);
            ObjectWithValue28* subs = (ObjectWithValue28*)item->Find(DAT_145a693d8);
            for (uint32_t j = 0; j < ReadValue28(subs); ++j) {
                PipboyObject* subItem = subs->items[j];
                FUN_1420ff480(movie.movie, &sub, 0, 0, 0);
                {
                    TextCopy_FUN_141b42770 name = FindMember<TextCopy_FUN_141b42770>(subItem, DAT_145a69338)->value;
                    sub.SetMember(FUN_141b42900(&DAT_145a680e8), GFxValue(TextRef_FUN_141b427c0(name).c_str()));
                }
                subList.PushBack(sub);
            }
            entry.SetMember(FUN_141b42900(&DAT_145a681d0), subList);
            list.PushBack(entry);
        }
    }
    SetMemberFrom<int32_t>(menuObj, DAT_145a680e0, inventory, DAT_145a694c8);
    }
    context.Restore();
}
}   // namespace f4m_140b8d5c0
