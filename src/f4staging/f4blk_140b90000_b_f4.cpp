// src/f4staging/f4blk_140b90000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b9b180
namespace f4m_140b9b180 {
namespace Scaleform {
namespace GFx {

// A value exchanged with ActionScript.  src: Scaleform GFx 4 SDK (public headers)
class Value {
public:
    enum ValueType {
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    class ObjectInterface;

    Value() : objectInterface(0), type(0) {}
    ~Value();

    bool IsArray() const { return (type & VTC_TypeMask) == VT_Array; }
    bool IsDisplayObject() const { return (type & VTC_TypeMask) == VT_DisplayObject; }
    bool IsManagedValue() const { return (type & VTC_ManagedBit) != 0; }

    bool GetMember(const char* name, Value* member) const;
    bool ClearElements();

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
};

class Value::ObjectInterface {
public:
    virtual ~ObjectInterface();

    void* movieRoot;
};

} // namespace GFx
} // namespace Scaleform

using Scaleform::GFx::Value;

bool FUN_1420a8060(Value::ObjectInterface* objectInterface, void* data, const char* name, Value* member, bool isDisplayObject);
bool FUN_1420c74f0(Value::ObjectInterface* objectInterface, void* data, uint32_t index, int32_t count);
void FUN_1420b9c80(Value::ObjectInterface* objectInterface, Value* value, void* data);

inline Value::~Value()
{
    if (IsManagedValue()) {
        FUN_1420b9c80(objectInterface, this, data);
    }
}

inline bool Value::GetMember(const char* name, Value* member) const
{
    return FUN_1420a8060(objectInterface, data, name, member, IsDisplayObject());
}

inline bool Value::ClearElements()
{
    return FUN_1420c74f0(objectInterface, data, 0, -1);
}

// Adds one radio station's entry to the menu's list.
struct RadioListBuilder {
    void** movieRoot;
    Value* list;
};

extern char* DAT_1458d0af0;
void FUN_140b9bb60(void* stations, RadioListBuilder& builder);

// One page of the Pip-Boy.  src: RTTI
class PipboySubMenu {
public:
    virtual ~PipboySubMenu();
    virtual void Unk01();
    virtual void UpdateData() = 0;

    Value* dataObject;
};

// The Pip-Boy's radio page.  src: RTTI
class PipboyRadioMenu : public PipboySubMenu {
public:
    void UpdateData();
};

// src: reasoned name (the pure virtual slot 2 of PipboySubMenu that every page overrides to refill its data object)
// Rebuilds the RadioList array of the page's data object from the known radio stations.
void PipboyRadioMenu::UpdateData()
{
    Value list;
    dataObject->GetMember("RadioList", &list);
    if (list.IsArray()) {
        list.ClearElements();
        void* movieRoot = dataObject->objectInterface->movieRoot;
        RadioListBuilder builder = {&movieRoot, &list};
        FUN_140b9bb60(DAT_1458d0af0 + 0xA28, builder);
    }
}
}   // namespace f4m_140b9b180

// @f4 0x140b9b390
namespace f4m_140b9b390 {
// Builds a Scaleform object (text, frequency, active, enabled) for one Pipboy
// entry that has a non-empty text and appends it to a Scaleform array.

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
uint32_t FUN_141b42a90(const FixedText* text);

extern FixedText DAT_145a69e00;
extern FixedText DAT_145a69e08;
extern FixedText DAT_145a69e10;
extern FixedText DAT_145a69e18;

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

PrimitiveValue<float>* FUN_140b9bf90(PipboyObject* object, FixedText* name);
PrimitiveValue<bool>* FUN_140b99330(PipboyObject* object, FixedText* name);

int FUN_140b9b390(EntryContext* ctx, PipboyObject* object)
{
    TextRef_FUN_141b427c0 text(FindMember<TextCopy_FUN_141b42770>(object, DAT_145a69e00)->GetValue());
    if (FUN_141b42a90(&text) != 0) {
        GFxValue entry;
        FUN_1420ff480(*ctx->movie, &entry, 0, 0, 0);
        entry.SetMember("text", text.c_str());
        entry.SetMember("frequency", (double)FUN_140b9bf90(object, &DAT_145a69e08)->value);
        entry.SetMember("active", FUN_140b99330(object, &DAT_145a69e10)->value);
        entry.SetMember("enabled", FUN_140b99330(object, &DAT_145a69e18)->value);
        ctx->list->PushBack(entry);
    }
    return 1;
}
}   // namespace f4m_140b9b390

// @f4 0x140b9bb60
namespace f4m_140b9bb60 {
// For each Pipboy sub-entry that has a non-empty text, builds a Scaleform
// object (text, frequency, active, enabled) and appends it to a Scaleform array.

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
uint32_t FUN_141b42a90(const FixedText* text);

extern FixedText DAT_145a69e00;
extern FixedText DAT_145a69e08;
extern FixedText DAT_145a69e10;
extern FixedText DAT_145a69e18;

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

struct EntryOwner
{
    uint8_t            pad00[0xa8];
    ObjectWithValue28* entries;  // A8
};

void FUN_140b9bb60(EntryOwner* self, EntryContext* ctx)
{
    for (uint32_t i = 0; i < ReadValue28(self->entries); ++i) {
        PipboyObject* sub = self->entries->items[i];
        TextRef_FUN_141b427c0 text(FindMember<TextCopy_FUN_141b42770>(sub, DAT_145a69e00)->GetValue());
        if (FUN_141b42a90(&text) != 0) {
            GFxValue entry;
            FUN_1420ff480(*ctx->movie, &entry, 0, 0, 0);
            entry.SetMember("text", text.c_str());
            entry.SetMember("frequency", (double)FindMember<float>(sub, DAT_145a69e08)->value);
            entry.SetMember("active", FindMember<bool>(sub, DAT_145a69e10)->value);
            entry.SetMember("enabled", FindMember<bool>(sub, DAT_145a69e18)->value);
            ctx->list->PushBack(entry);
        }
    }
}
}   // namespace f4m_140b9bb60
