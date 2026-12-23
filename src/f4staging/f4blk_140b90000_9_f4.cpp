// src/f4staging/f4blk_140b90000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b99a10
namespace f4m_140b99a10 {
struct GFxValue;

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

struct LocalString;
void FUN_141b42770(LocalString* self, const LocalString* other);
void FUN_141b427e0(LocalString* self);

struct LocalString {
    void* data;

    LocalString(const LocalString& other) {
        FUN_141b42770(this, &other);
    }

    ~LocalString() {
        FUN_141b427e0(this);
    }
};

extern BSFixedString DAT_145a698d0;
extern BSFixedString DAT_145a698d8;
extern BSFixedString DAT_145a698e0;
extern BSFixedString DAT_145a698e8;
extern BSFixedString DAT_145a698f0;
extern BSFixedString DAT_145a698f8;
extern BSFixedString DAT_145a69908;
extern BSFixedString DAT_145a69920;
extern BSFixedString DAT_145a69928;

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_1420ff480(void* movie, GFxValue* result, const char* className, const GFxValue* args, uint32_t argCount);
void FUN_1420b9c80(void* objInterface, GFxValue* val, void* data);
bool FUN_1420d05e0(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
bool FUN_1420c2970(void* objInterface, void* data, const GFxValue* val);
LocalString FUN_141b427c0(const LocalString& source);
const char* FUN_141b42900(const LocalString& self);
BSFixedString FUN_141b41e40(const BSFixedString& source);
const char* FUN_141b41fe0(const BSFixedString& self);

struct GFxValue {
    void* pObjectInterface;
    uint32_t type;
    union {
        const char* pString;
        void* pData;
        uint32_t uValue;
        bool bValue;
    } value;
    void* dataAux;

    GFxValue() : pObjectInterface(0), type(0) {}

    GFxValue(const char* str) : pObjectInterface(0), type(6) {
        value.pString = str;
    }

    GFxValue(uint32_t v) : pObjectInterface(0), type(4) {
        value.uValue = v;
    }

    GFxValue(bool v) : pObjectInterface(0), type(2) {
        value.bValue = v;
    }

    ~GFxValue() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        type = 0;
    }

    bool IsManagedValue() const {
        return (bool)((type >> 6) & 1);
    }

    void ReleaseManagedValue() {
        FUN_1420b9c80(pObjectInterface, this, value.pData);
        pObjectInterface = 0;
    }

    bool IsDisplayObject() const {
        return (type & 0x8F) == 0x0A;
    }

    bool SetMember(const char* name, const GFxValue& val) {
        return FUN_1420d05e0(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val) {
        return FUN_1420c2970(pObjectInterface, value.pData, &val);
    }
};

struct LocalStringValue {
    uint8_t pad00[0x18];
    LocalString value;
};

struct FixedStringValue {
    uint8_t pad00[0x18];
    BSFixedString value;

    BSFixedString GetValue() const {
        return value;
    }
};

struct UIntValue {
    uint8_t pad00[0x18];
    uint32_t value;
};

struct BoolValue {
    uint8_t pad00[0x18];
    bool value;
};

struct ValueEntry {
    void* key;
    void* value;
    ValueEntry* next;
};

struct ValueMap {
    uint8_t pad00[0x24];
    uint32_t capacity;
    uint8_t pad28[8];
    ValueEntry* sentinel;
    uint8_t pad38[8];
    ValueEntry* entries;

    template <class T>
    bool Lookup(const BSFixedString& key, T*& value) const {
        uint32_t hash;
        FUN_141b10830(&hash, key.data, 0);
        ValueEntry* result = 0;
        if (entries) {
            ValueEntry* e = &entries[(size_t)hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key.data) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        ValueEntry* e = result;
        bool ok = e != 0;
        if (ok) {
            value = (T*)e->value;
        }
        return ok;
    }

    template <class T>
    T* Get(const BSFixedString& key) const {
        T* value = 0;
        Lookup(key, value);
        return value;
    }
};

struct GFxMovie {
    void FUN_1420ff480(GFxValue* result, const char* className, const GFxValue* args, uint32_t argCount);
};

struct MovieHolder {
    GFxMovie* movie;

    void CreateObject(GFxValue* result) {
        movie->FUN_1420ff480(result, 0, 0, 0);
    }
};

struct EntryBuilder {
    MovieHolder* holder;
    GFxValue* list;
};
// src: STRING "swfFile"
uint32_t FUN_140b99a10(EntryBuilder* self, ValueMap* map) {
    GFxValue entry;
    self->holder->CreateObject(&entry);

    {
        LocalStringValue* v = map->Get<LocalStringValue>(DAT_145a698d0);
        entry.SetMember("text", GFxValue(FUN_141b42900(FUN_141b427c0(LocalString(v->value)))));
    }
    {
        FixedStringValue* v = map->Get<FixedStringValue>(DAT_145a698d8);
        entry.SetMember("swfFile", GFxValue(FUN_141b41fe0(FUN_141b41e40(v->GetValue()))));
    }
    {
        UIntValue* v = map->Get<UIntValue>(DAT_145a698e0);
        entry.SetMember("formID", GFxValue(v->value));
    }
    {
        UIntValue* v = map->Get<UIntValue>(DAT_145a698e8);
        entry.SetMember("instance", GFxValue(v->value));
    }
    {
        BoolValue* v = map->Get<BoolValue>(DAT_145a698f0);
        entry.SetMember("active", GFxValue(v->value));
    }
    {
        BoolValue* v = map->Get<BoolValue>(DAT_145a698f8);
        entry.SetMember("enabled", GFxValue(v->value));
    }
    {
        UIntValue* v = map->Get<UIntValue>(DAT_145a69908);
        entry.SetMember("type", GFxValue(v->value));
    }
    {
        UIntValue* v = map->Get<UIntValue>(DAT_145a69920);
        entry.SetMember("sortval", GFxValue(v->value));
    }
    {
        LocalStringValue* v = map->Get<LocalStringValue>(DAT_145a69928);
        if (v) {
            entry.SetMember("description", GFxValue(FUN_141b42900(FUN_141b427c0(LocalString(v->value)))));
        }
    }

    self->list->PushBack(entry);
    return 1;
}
}   // namespace f4m_140b99a10
