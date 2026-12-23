// src/f4staging/f4blk_140b80000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x140b8f140
namespace f4m_140b8f140 {
char* FUN_140152c90();
void FUN_1412704b0(char*, char*);
void FUN_1412be2b0(const char*);
extern char* DAT_145a5fc90;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b8f140()
{
    char* result1 = FUN_140152c90();
    if (result1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((result1 + 0x1A));
        if (value2 == 8) {
            char* value3 = DAT_145a5fc90;
            FUN_1412704b0(value3, result1);
            FUN_1412be2b0("UIPipBoyFavoriteMenuAssign");
        }
        return;
    }
}
}   // namespace f4m_140b8f140

// @f4 0x140b8f180
namespace f4m_140b8f180 {
class BSFixedStringCS { public: void* pData; };
namespace Scaleform { namespace GFx { class Value; } }

class PipboyValue
{
public:
    virtual ~PipboyValue();
    char pad[16];
};

template <typename T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T value;
};

class PipboyObject : public PipboyValue
{
public:
    template <typename T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& aKey) const;
};

class PipboySubMenu
{
public:
    template <typename T, typename U>
    static void UpdateSimpleDataEntry(PipboyObject* apDataSource, const BSFixedString& aKeyToUse,
                                      const BSFixedStringCS& aScaleformKeyToUse, Scaleform::GFx::Value& rValueToModify);
    static void UpdateCSStringDataEntryIfPresent(const PipboyObject* apDataSource, const BSFixedString& aKeyToUse,
                                                 const BSFixedStringCS& aScaleformKeyToUse, Scaleform::GFx::Value& rValueToModify);
};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    static void UpdateConditionalDataEntry(const PipboyObject* apDataSource, const BSFixedString& aKeyOfType,
                                           const BSFixedString& aKeyToUse, const BSFixedStringCS& aScaleformKeyToUse,
                                           Scaleform::GFx::Value& rValueToModify);
};

// src: PC_PDB_2019 0x140b8f180
void PipboyInventoryMenu::UpdateConditionalDataEntry(const PipboyObject* apDataSource, const BSFixedString& aKeyOfType,
                                                     const BSFixedString& aKeyToUse,
                                                     const BSFixedStringCS& aScaleformKeyToUse,
                                                     Scaleform::GFx::Value& rValueToModify)
{
    switch (apDataSource->GetPrimitiveMember<unsigned int>(aKeyOfType)->value) {
    case 0:
        UpdateSimpleDataEntry<long, int>(const_cast<PipboyObject*>(apDataSource), aKeyToUse, aScaleformKeyToUse, rValueToModify);
        break;
    case 1:
        UpdateCSStringDataEntryIfPresent(apDataSource, aKeyToUse, aScaleformKeyToUse, rValueToModify);
        break;
    case 2:
        UpdateSimpleDataEntry<double, float>(const_cast<PipboyObject*>(apDataSource), aKeyToUse, aScaleformKeyToUse, rValueToModify);
        break;
    }
}
}   // namespace f4m_140b8f180

// @f4 0x140b8f520
namespace f4m_140b8f520 {
extern "C" char* DAT_1458d0af0;
extern "C" char DAT_140000000[];

extern "C" int FUN_140c0c0f0(char* ctx);
extern "C" void FUN_140c0c100(char* ctx, int index);

void FUN_140b8f520(uint32_t arg)
{
    int result = FUN_140c0c0f0(DAT_1458d0af0 + 0x358);
    uint32_t bits = *(uint32_t*)(DAT_140000000 + (size_t)arg * 4 + 0x2d22928);
    int index = result;
    do {
        index = (index < 6) ? index + 1 : 0;
    } while ((bits & (1u << index)) == 0);
    FUN_140c0c100(DAT_1458d0af0 + 0x358, index);
    *(uint32_t*)(DAT_140000000 + (size_t)arg * 4 + 0x5a68080) = (uint32_t)index;
}
}   // namespace f4m_140b8f520

// @f4 0x140b8f5b0
namespace f4m_140b8f5b0 {
struct FixedString { const char* text; };
struct MovieValue;
struct MovieInterface { void* dispatch; void* movie; };
struct MovieValue {
    MovieInterface* objectInterface;
    enum Kind { Undefined, Boolean = 2, Int = 3, String = 6, UInt = 4, Number = 5, Display = 10, Managed = 0x40, Mask = 0x8f } type;
    union { void* object; bool boolean; const char* text; double number; uint32_t integer; } data;
    void* auxiliary;
    MovieValue() : objectInterface(0), type(Undefined) {}
    MovieValue(double number) : objectInterface(0), type(Number) { data.number = number; }
    MovieValue(uint32_t number) : objectInterface(0), type(UInt) { data.integer = number; }
    MovieValue(bool value) : objectInterface(0), type(Boolean) { data.boolean = value; }
    MovieValue(int value) : objectInterface(0), type(Int) { data.integer = value; }
    MovieValue(const char* value) : objectInterface(0), type(String) { data.text = value; }
    bool IsManaged() const { return (type & Managed) != 0; }
    bool IsDisplay() const { return (type & Mask) == Display; }
    void Release();
    void Set(FixedString& name, MovieValue& input);
    bool Read(const char* name, MovieValue& output);
    void ClearElements();
    void Append(MovieValue& item);
};
const char* FUN_141b42900(FixedString*);
void FUN_1420d05e0(MovieInterface*, void*, const char*, MovieValue*, bool);
bool FUN_1420a8060(MovieInterface*, void*, const char*, MovieValue*, bool);
void FUN_1420b9c80(MovieInterface*, MovieValue*, void*);
void FUN_1420c74f0(MovieInterface*, void*, unsigned, int);
void FUN_1420c2970(MovieInterface*, void*, MovieValue*);
void FUN_1420ff480(void*, MovieValue*, const char*, MovieValue*, unsigned);
void FUN_1420ff050(void*, MovieValue*);

inline void MovieValue::Release() {
    if (IsManaged()) {
        FUN_1420b9c80(objectInterface, this, data.object);
        objectInterface = 0;
    }
    type = Undefined;
}
inline void MovieValue::Set(FixedString& name, MovieValue& input) {
    const char* text = FUN_141b42900(&name);
    FUN_1420d05e0(objectInterface, data.object, text, &input, IsDisplay());
}
inline bool MovieValue::Read(const char* name, MovieValue& output) {
    return FUN_1420a8060(objectInterface, data.object, name, &output, IsDisplay());
}
inline void MovieValue::ClearElements() { FUN_1420c74f0(objectInterface, data.object, 0, -1); }
inline void MovieValue::Append(MovieValue& item) { FUN_1420c2970(objectInterface, data.object, &item); }

struct PipValue {
    void* dispatch;
    uint32_t id, flags;
    void* owner;
    union { float floating; uint32_t integer; bool boolean; int32_t signedInteger; FixedString string; } data;
};
struct PipCollection;
struct PipObject;
struct HashEntry { FixedString key; PipValue* value; HashEntry* next; };
void FUN_141b10830(uint32_t*, const char*, unsigned);
struct PipObject {
    PipValue base;
    uint32_t freeCount, capacity;
    uint32_t count, freeIndex;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;

    HashEntry* Find(const FixedString& key) const {
        uint32_t hash;
        FUN_141b10830(&hash, key.text, 0);
        HashEntry* found = 0;
        if (entries) {
            HashEntry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key.text == key.text) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry) break;
                } while (entry != sentinel);
            }
        }
        return found;
    }
    PipValue* Get(const FixedString& key) const {
        PipValue* value = 0;
        HashEntry* entry = Find(key);
        if (entry) value = entry->value;
        return value;
    }
};
struct PipCollection {
    void* dispatch;
    uint64_t id, owner;
    union { PipObject** objects; PipCollection** groups; } children;
};

void FUN_1420b9c30(MovieInterface*, MovieValue*, void*);
void FUN_14210ebf0(void*);
void FUN_142107210(void*);
bool FUN_1420afcb0(MovieInterface*, void*, const char*, bool);
PipCollection* FUN_140b85640(PipObject*, FixedString*);
unsigned FUN_140c04260(PipCollection*);
void FUN_140b92cf0(PipObject*, FixedString*, FixedString*, MovieValue*);
void FUN_140b92dd0(PipObject*, FixedString*, FixedString*, MovieValue*);
FixedString* FUN_141b42770(FixedString*, const FixedString*);
FixedString* FUN_141b427c0(FixedString*, const FixedString*);
void FUN_141b427e0(FixedString*);
extern FixedString DAT_145a680e8;
extern FixedString DAT_145a68100;
extern FixedString DAT_145a68118;
extern FixedString DAT_145a68120;
extern FixedString DAT_145a68128;
extern FixedString DAT_145a68130;
extern FixedString DAT_145a68138;
extern FixedString DAT_145a68140;
extern FixedString DAT_145a68148;
extern FixedString DAT_145a68158;
extern FixedString DAT_145a681f0;
extern FixedString DAT_145a681f8;
extern FixedString DAT_145a68220;
extern FixedString DAT_145a69338;
extern FixedString DAT_145a69348;
extern FixedString DAT_145a69360;
extern FixedString DAT_145a69388;
extern FixedString DAT_145a69390;
extern FixedString DAT_145a69398;
extern FixedString DAT_145a693a0;
extern FixedString DAT_145a693a8;
extern FixedString DAT_145a693b0;
extern FixedString DAT_145a693c0;
extern FixedString DAT_145a693d0;
extern FixedString DAT_145a69460;
extern FixedString DAT_145a69470;
extern FixedString DAT_145a69478;
extern FixedString DAT_145a69498;

template<class T>
inline void SetProperty(MovieValue& object, FixedString& key, T input) {
    MovieValue value(input);
    object.Set(key, value);
    value.Release();
}

struct ItemView;
void FUN_140b8f5b0(ItemView* view, PipObject* info, MovieValue* output) {
    void* movie = output->objectInterface->movie;
    if (movie) FUN_14210ebf0(movie);
    MovieValue array;
    array.type = output->type;
    array.data = output->data;
    array.auxiliary = output->auxiliary;
    if (array.IsManaged()) {
        array.objectInterface = output->objectInterface;
        FUN_1420b9c30(array.objectInterface, &array, array.data.object);
    }
    array.ClearElements();
    if (info) {
        PipCollection* entries = FUN_140b85640(info, &DAT_145a69388);
        PipCollection* components = FUN_140b85640(info, &DAT_145a693d0);
        if (components) {
            MovieValue group;
            if (output->Read(FUN_141b42900(&DAT_145a68158), group))
                group.ClearElements();
            else
                FUN_1420ff050(movie, &group);
            for (unsigned i = 0; i < FUN_140c04260(components); ++i) {
                PipObject* record = components->children.objects[i];
                MovieValue item;
                FUN_1420ff480(movie, &item, 0, 0, 0);
                {
                    FixedString label, copy;
                    FUN_141b42770(&label, &record->Get(DAT_145a69338)->data.string);
                    const char* text = FUN_141b42900(FUN_141b427c0(&copy, &label));
                    MovieValue labelValue(text);
                    item.Set(DAT_145a680e8, labelValue);
                    labelValue.Release();
                    FUN_141b427e0(&copy);
                    FUN_141b427e0(&label);
                }
                if (PipValue* property = record->Get(DAT_145a69348))
                    SetProperty(item, DAT_145a68100, property->data.integer);
                if (PipValue* property = record->Get(DAT_145a69360))
                    SetProperty(item, DAT_145a68118, property->data.boolean);

                group.Append(item);
                item.Release();
            }
            const char* groupName = FUN_141b42900(&DAT_145a68158);
            if (FUN_1420afcb0(output->objectInterface, output->data.object, groupName, output->IsDisplay()))
                output->Set(DAT_145a68158, group);
            else {
                MovieValue item;
                FUN_1420ff480(movie, &item, 0, 0, 0);
                SetProperty(item, DAT_145a68120, 0.0);
                SetProperty(item, DAT_145a680e8, "");
                SetProperty(item, DAT_145a68138, "");
                array.Append(item);
                item.Set(DAT_145a68158, group);
                item.Release();
            }
            group.Release();
        }
        for (unsigned i = 0; i < FUN_140c04260(entries); ++i) {
            PipObject* record = entries->children.objects[i];
            MovieValue item;
            FUN_1420ff480(movie, &item, 0, 0, 0);
            if (PipValue* property = record->Get(DAT_145a693c0))
                SetProperty(item, DAT_145a68148, property->data.integer);
            if (PipValue* property = record->Get(DAT_145a693b0))
                SetProperty(item, DAT_145a68140, property->data.integer);
            if (PipValue* property = record->Get(DAT_145a693a0))
                SetProperty(item, DAT_145a68130, property->data.floating);
            if (PipValue* property = record->Get(DAT_145a69470))
                SetProperty(item, DAT_145a681f0, property->data.boolean);
            if (PipValue* property = record->Get(DAT_145a69478))
                SetProperty(item, DAT_145a681f8, property->data.boolean);
            if (PipValue* property = record->Get(DAT_145a69498))
                SetProperty(item, DAT_145a68220, property->data.boolean);

            SetProperty(item, DAT_145a68120, record->Get(DAT_145a69390)->data.floating);
            SetProperty(item, DAT_145a68128, record->Get(DAT_145a69398)->data.signedInteger);
            switch (record->Get(DAT_145a69460)->data.signedInteger) {
            case 0: SetProperty(item, DAT_145a68138, record->Get(DAT_145a693a8)->data.signedInteger); break;
            case 1: FUN_140b92dd0(record, &DAT_145a693a8, &DAT_145a68138, &item); break;
            case 2: SetProperty(item, DAT_145a68138, record->Get(DAT_145a693a8)->data.floating); break;
            }
            FUN_140b92cf0(record, &DAT_145a69338, &DAT_145a680e8, &item);
            array.Append(item);
            item.Release();
        }
    }
    array.Release();
    if (movie) FUN_142107210(movie);
}
}   // namespace f4m_140b8f5b0
