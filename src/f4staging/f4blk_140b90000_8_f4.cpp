// src/f4staging/f4blk_140b90000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140b98930
namespace f4m_140b98930 {
// Builds a Scaleform object for one Pipboy perk entry that is shown and has
// a rank (clip, file, ranks, text, per-rank descriptions) and appends it to
// a Scaleform array.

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


void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);
const char* FUN_141b42900(const FixedText* text);
extern const char DAT_142c4bb83[];
extern char DAT_1438cc980[];
extern int DAT_1438cce00;

struct TextBuffer;
void FUN_141b0f450(void* heap, int* state);
bool FUN_140044040(TextBuffer* buffer, const char* text, uint32_t length);
extern FixedText DAT_145a69880;
extern FixedText DAT_145a69858;
extern FixedText DAT_145a69878;
extern FixedText DAT_145a69860;
extern FixedText DAT_145a69868;
extern FixedText DAT_145a69870;
extern FixedText DAT_145a69850;
extern FixedText DAT_145a69888;

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)DAT_1438cc980)->Deallocate(memory, false);
}

struct TextBuffer
{
    char*    data;               // 00
    uint16_t length;             // 08
    uint16_t capacity;           // 0A

    const char* c_str() const { return data ? data : DAT_142c4bb83; }

    void Copy(const TextBuffer& source)
    {
        const char* text = source.c_str();
        data = 0;
        length = 0;
        capacity = 0;
        FUN_140044040(this, text, 0);
    }
};

struct OwnedText
{
    char*       data;
    const char* text;

    OwnedText(TextBuffer& buffer)
    {
        text = buffer.data ? buffer.data : "";
        data = buffer.data;
        buffer.data = 0;
        buffer.length = 0;
        buffer.capacity = 0;
    }

    ~OwnedText()
    {
        if (data)
            HeapFree(data);
    }

    const char* c_str() const { return text; }
};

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
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    GFxValue(double v) : pObjectInterface(0), type(5) { value.nValue = v; }
    GFxValue(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            FUN_1420b9c80(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    void SetUndefined()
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

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct Movie
{
    void FUN_1412c1230(GFxValue* out, const char* text);

    void MakeText(GFxValue* out, TextBuffer& buffer)
    {
        OwnedText text(buffer);
        FUN_1412c1230(out, text.c_str());
    }
};

struct MoviePtr
{
    Movie* object;

    Movie* operator->() const { return object; }
};

struct EntryContext
{
    MoviePtr* movie;             // 00
    GFxValue* list;              // 08
};

ObjectWithValue28* FUN_140b99210(PipboyObject* object, FixedText* name);
PrimitiveValue<uint32_t>* FUN_140b8acf0(PipboyObject* object, FixedText* name);
PrimitiveValue<TextCopy_FUN_141b42770>* FUN_140b992a0(PipboyObject* object, FixedText* name);

int FUN_140b98930(EntryContext* ctx, PipboyObject* object)
{
    bool shown = FindMember<bool>(object, DAT_145a69880)->value;
    uint32_t rank = FindMember<uint32_t>(object, DAT_145a69858)->value;
    if (shown && rank) {
        GFxValue entry;
        FUN_1420ff480(ctx->movie->object, &entry, 0, 0, 0);
        ObjectWithValue28* descriptions = FUN_140b99210(object, &DAT_145a69878);
        uint32_t maxRank = FUN_140b8acf0(object, &DAT_145a69860)->value;
        entry.SetMember("clipName", FUN_140b8acf0(object, &DAT_145a69868)->value);
        entry.SetMember("SWFFile", TextRef_FUN_141b427c0(FUN_140b992a0(object, &DAT_145a69870)->GetValue()).c_str());
        entry.SetMember("rank", rank);
        entry.SetMember("maxRank", maxRank);
        entry.SetMember("text", TextRef_FUN_141b427c0(FUN_140b992a0(object, &DAT_145a69850)->GetValue()).c_str());
        entry.SetMember("available", rank < maxRank);
        GFxValue list;
        GFxValue description;
        FUN_1420ff050(ctx->movie->object, &list);
        for (uint32_t i = 0; i < maxRank; ++i) {
            PipboyObject* sub = descriptions->items[i];
            {
                TextBuffer buffer;
                buffer.Copy(FindMember<TextBuffer>(sub, DAT_145a69888)->value);
                MoviePtr movie = *ctx->movie;
                OwnedText text(buffer);
                movie->FUN_1412c1230(&description, text.c_str());
            }
            list.PushBack(description);
            description.SetUndefined();
        }
        entry.SetMember("descriptions", list);
        ctx->list->PushBack(entry);
    }
    return 1;
}
}   // namespace f4m_140b98930
