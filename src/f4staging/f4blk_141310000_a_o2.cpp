// src/f4staging/f4blk_141310000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14131a030
namespace f4m_14131a030 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14131a030(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14131a030(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14131a030

// @f4 0x14131a090
namespace f4m_14131a090 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1413191d0(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_14131a090(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_1413191d0(destination, &found->value);
    return result;
}
}   // namespace f4m_14131a090

// @f4 0x14131a130
namespace f4m_14131a130 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141319270(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_14131a130(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_141319270(destination, &found->value);
    return result;
}
}   // namespace f4m_14131a130

// @f4 0x14131a1f0
namespace f4m_14131a1f0 {
struct BSFixedString_14131a1f0 {
    const char* data;
    bool operator==(const BSFixedString_14131a1f0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_14131a1f0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142d8f660[];
    void FUN_142b57d10();
    int atexit(void (*fn)());
    BSFixedString_14131a1f0* FUN_141b41d40(BSFixedString_14131a1f0* self, const char* s);
    void FUN_140550b00(void* buf, const char* fmt, const char* arg);
    BSFixedString_14131a1f0* FUN_141b41e70(BSFixedString_14131a1f0* self, const char* s);
    BSFixedString_14131a1f0* FUN_141b41ed0(BSFixedString_14131a1f0* self, const BSFixedString_14131a1f0& rhs);
}

struct BSStringT_14131a1f0 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_14131a1f0() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_14131a1f0 {
    void* vtbl;
    const char** pStr;
    BSFixedString_14131a1f0 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x14131a1f0
    void GetErrorMsg(BSFixedString_14131a1f0* arMessage) const;
};

void CachedErrorMessageImpl_14131a1f0::GetErrorMsg(BSFixedString_14131a1f0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_14131a1f0 b;
            FUN_140550b00(&b, DAT_142d8f660, s);
            const char* c = b.CStr();
            FUN_141b41e70(const_cast<BSFixedString_14131a1f0*>(&cachedMsg), c);
        }
    }
    FUN_141b41ed0(arMessage, cachedMsg);
}
}   // namespace f4m_14131a1f0

// @f4 0x14131a2c0
namespace f4m_14131a2c0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141315f20(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14131a2c0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141315f20(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14131a2c0

// @f4 0x14131a340
namespace f4m_14131a340 {
// BSScript interned text: one pointer to the shared characters.  src: RTTI / matched twin
struct BSFixedString {
    void* entry;

    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
};

// The error whose parts are formatted into the message.  src: RTTI (class key)
struct ErrorSource;

// Stand-in for ?$CachedErrorMessageImpl@V<lambda_a57a479d66a0a79461bdfe3100fb0f41>@@@Internal@BSScript.
// src: RTTI, virtual function slot 1 (GetErrorMessage).
class CachedErrorMessageImpl_a57a479d {
public:
    BSFixedString& GetErrorMessage(BSFixedString& out);

    void* vtable;           // +0x00
    void*** source;         // +0x08
    BSFixedString message;  // +0x10
};

extern BSFixedString DAT_1458d4170;   // shared empty name
extern uint32_t DAT_1458d4178;        // set once the shared empty name exists
extern const char DAT_142c4bb83;      // the empty name text
void DAT_142b57d10();                 // release of the shared name at exit
extern char DAT_142d8f570;            // formatting input

void FUN_141b41d40(BSFixedString* text, const char* chars);
int FUN_142936bcc(void (*release)());
void FUN_140550b00(void* buffer, const char* input, void* value);
void FUN_141b41e70(BSFixedString* text, const char* chars);
BSFixedString& FUN_141b41ed0(BSFixedString& dst, BSFixedString& src);

// Scratch used while formatting, with the produced text tagged on the end.
struct FormatScratch {
    char buffer[0x400];
    const char* text;
    int length;

    FormatScratch() : text(nullptr), length(0) {}
};

BSFixedString& CachedErrorMessageImpl_a57a479d::GetErrorMessage(BSFixedString& out)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }

    if (message == DAT_1458d4170) {
        FormatScratch scratch;
        FUN_140550b00(&scratch, &DAT_142d8f570, **source);
        FUN_141b41e70(&message, scratch.text ? scratch.text : &DAT_142c4bb83);
    }

    return FUN_141b41ed0(out, message);
}
}   // namespace f4m_14131a340

// @f4 0x14131a410
namespace f4m_14131a410 {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
extern char DAT_142d8f610[];

void FUN_141b41d40(BSFixedString* message, const char* text);
void FUN_141b41e70(BSFixedString* message, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_142b57d10();
void* FUN_140550b00(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* FUN_141b41ed0(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* FUN_14131a410(CachedErrorMessageStandIn* self, void* name) {
    const char* text = DAT_142c4bb83;
    uint32_t guard = DAT_1458d4178;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_1458d4178 = guard;
        FUN_141b41d40(&DAT_1458d4170, text);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (self->name.handle == DAT_1458d4170.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        FUN_140550b00(&buffer, DAT_142d8f610, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        FUN_141b41e70(&self->name, text);
    }
    return FUN_141b41ed0(name, &self->name);
}
}   // namespace f4m_14131a410

// @f4 0x14131a4e0
namespace f4m_14131a4e0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_1413156a0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14131a4e0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1413156a0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14131a4e0

// @f4 0x14131a560
namespace f4m_14131a560 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_1413159a0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14131a560(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1413159a0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14131a560

// @f4 0x14131a5e0
namespace f4m_14131a5e0 {
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> and values BSTSmartPointer<GameScript::Internal::CustomEventRelay,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_CustomEventRelayBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14131a5e0

// @f4 0x14131a640
namespace f4m_14131a640 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<`anonymous_namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<`anonymous_namespace'::CustomEventTargets,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerAnonymous_namespace_CustomEventTargetsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14131a640

// @f4 0x14131a7c0
namespace f4m_14131a7c0 {
// Does nothing (an empty override or callback).
void FUN_14131a7c0()
{
}
}   // namespace f4m_14131a7c0

// @f4 0x14131a7d0
namespace f4m_14131a7d0 {
// Does nothing (an empty override or callback).
void FUN_14131a7d0()
{
}
}   // namespace f4m_14131a7d0

// @f4 0x14131a7e0
namespace f4m_14131a7e0 {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter_14131a7e0
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool FUN_14131a7e0() const;
};

// True when the two values differ (their difference is not zero).
bool Counter_14131a7e0::FUN_14131a7e0() const
{
	return m_first - m_second != 0;
}
}   // namespace f4m_14131a7e0

// @f4 0x14131a7f0
namespace f4m_14131a7f0 {
extern char DAT_145adccc0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14131a7f0() const;
};

const void* BGSProcedureRangeExecState::FUN_14131a7f0() const
{
    return &DAT_145adccc0;
}
}   // namespace f4m_14131a7f0

// @f4 0x14131a800
namespace f4m_14131a800 {
void* FUN_14131a800(void* value)
{
    return value;
}
}   // namespace f4m_14131a800

// @f4 0x14131a810
namespace f4m_14131a810 {
void* FUN_14131a810(void* value)
{
    return value;
}
}   // namespace f4m_14131a810

// @f4 0x14131a820
namespace f4m_14131a820 {
void* FUN_14131a820(void* value)
{
    return value;
}
}   // namespace f4m_14131a820

// @f4 0x14131a830
namespace f4m_14131a830 {
void* FUN_14131a830(void* value)
{
    return value;
}
}   // namespace f4m_14131a830

// @f4 0x14131a840
namespace f4m_14131a840 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_14131a840(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_14131a840

// @f4 0x14131a850
namespace f4m_14131a850 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_14131a850(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_14131a850

// @f4 0x14131a860
namespace f4m_14131a860 {
struct Record_14131a860
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_14131a860(const Record_14131a860* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14131a860

// @f4 0x14131a870
namespace f4m_14131a870 {
struct Record_14131a870
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_14131a870(const Record_14131a870* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14131a870

// @f4 0x14131a880
namespace f4m_14131a880 {
extern char DAT_14380db20;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14131a880() const;
};

const void* BGSProcedureRangeExecState::FUN_14131a880() const
{
    return &DAT_14380db20;
}
}   // namespace f4m_14131a880

// @f4 0x14131a890
namespace f4m_14131a890 {
extern char DAT_14380db24;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14131a890() const;
};

const void* BGSProcedureRangeExecState::FUN_14131a890() const
{
    return &DAT_14380db24;
}
}   // namespace f4m_14131a890

// @f4 0x14131a8a0
namespace f4m_14131a8a0 {
namespace BSScript {
class IVirtualMachine;
class Variable;

class TypeInfo {
public:
    enum RawType : unsigned int {
        kNone, kObject, kString, kInt, kFloat, kBool, kVar, kStruct,
        kObjectArray = 11, kStructArray = 17, kArrayEnd
    };

    explicit TypeInfo(RawType type) : bits(0) { rawType = type; }

    bool IsArray() const
    {
        return (rawType >= kObjectArray && rawType <= kStructArray) ||
               (rawType >= kArrayEnd && (bits & 1) != 0);
    }

    void SetArray()
    {
        if (!IsArray()) {
            if (rawType >= kArrayEnd)
                bits |= 1;
            else
                rawType = ArrayRawType(rawType);
        }
    }

private:
    static RawType ArrayRawType(RawType type)
    {
        return type >= kObjectArray && type <= kStructArray ? type : static_cast<RawType>(type + 10);
    }

    union {
        RawType rawType;
        uintptr_t bits;
    };
};

template <class T>
class ArrayWrapper {
public:
    static TypeInfo QTypeInfo(IVirtualMachine& vm);
};

// src: PC_PDB_2019 0x14131a8a0
template <>
TypeInfo ArrayWrapper<Variable>::QTypeInfo(IVirtualMachine&)
{
    const TypeInfo elementType(TypeInfo::kVar);
    TypeInfo arrayType(elementType);
    arrayType.SetArray();
    return arrayType;
}
}
}   // namespace f4m_14131a8a0

// @f4 0x14131a8f0
namespace f4m_14131a8f0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_14131a8f0(char* p0)
{
    *reinterpret_cast<char**>(p0) = 0;
    *reinterpret_cast<uint32_t*>(p0) = 0x6;
    return p0;
}
}   // namespace f4m_14131a8f0

// @f4 0x14131a910
namespace f4m_14131a910 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14131a910(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14131a910

// @f4 0x14131a920
namespace f4m_14131a920 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14131a920(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14131a920

// @f4 0x14131a930
namespace f4m_14131a930 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14131a930(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14131a930

// @f4 0x14131a940
namespace f4m_14131a940 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14131a940(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14131a940

// @f4 0x14131a950
namespace f4m_14131a950 {
void FUN_1426f0fb0(void* a, void* b);

struct Entry
{
    uint64_t unk00;   
    uint64_t unk08;   
};

Entry* FUN_14131a950(void* self, Entry* entry)
{
    entry->unk00 = 0;
    *(uint32_t*)&entry->unk00 = 0;
    entry->unk08 = 0;
    FUN_1426f0fb0(entry, self);
    return entry;
}
}   // namespace f4m_14131a950

// @f4 0x14131a980
namespace f4m_14131a980 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_14131b270(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_14131a980(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_14131b270(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14131a980

// @f4 0x14131aa90
namespace f4m_14131aa90 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_14131b3c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_14131aa90(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_14131b3c0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14131aa90

// @f4 0x14131aba0
namespace f4m_14131aba0 {
class MemoryManager;

struct ReferencedResourceStorag14131aba0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_142718050(ReferencedResourceStorag14131aba0* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_14131aba0(ReferencedResourceStorag14131aba0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_142718050(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_14131aba0

// @f4 0x14131abf0
namespace f4m_14131abf0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void FUN_141317470(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void DAT_14131a7d0(void* item);

// A BSIntrusiveRefCounted container.
struct Shared14131abf0 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void FUN_14131abf0(Shared14131abf0* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        FUN_141317470(shared->contents, DAT_14131a7d0, true);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_14131abf0

// @f4 0x14131ac50
namespace f4m_14131ac50 {
struct MemoryManager;
struct ReleaseEntries;
struct ReleaseEntry;
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_1413033a0(ReleaseEntry* entry);
void FUN_1412f9a60(ReleaseEntries* entries, void (*release)(ReleaseEntry*), bool releaseStorage);

struct ReferenceBlock
{
    long references;
    uint32_t flags;
    void* owner;
    ReleaseEntries* entries;
};

void FUN_14131ac50(ReferenceBlock* block)
{
    if (block && _InterlockedDecrement(&block->references) == 0)
    {
        FUN_1412f9a60(reinterpret_cast<ReleaseEntries*>(&block->entries), FUN_1413033a0, true);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
}
}   // namespace f4m_14131ac50

// @f4 0x14131acb0
namespace f4m_14131acb0 {
struct UnkTable_14131acb0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14131acb0
{
    uint64_t unk00;
    UnkTable_14131acb0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1413162b0(UnkTable_14131acb0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14131acb0(UnkOwner_14131acb0* owner, uint64_t* key)
{
    UnkTable_14131acb0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1413162b0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14131acb0

// @f4 0x14131ad00
namespace f4m_14131ad00 {
struct Entry;
struct RemovalPolicy {};

struct Table
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool Remove(const uint64_t& key);
};

struct ScriptRegistry
{
    void* owner;
    Table table;

    bool FUN_14131ad00(const uint64_t& key);
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_1413163b0(Table* table, Entry* entries, uint32_t hash,
                   const uint64_t& key, const RemovalPolicy& policy);

inline bool Table::Remove(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    const RemovalPolicy policy;
    return FUN_1413163b0(this, entries, hash, key, policy);
}

bool ScriptRegistry::FUN_14131ad00(const uint64_t& key)
{
    return table.Remove(key);
}
}   // namespace f4m_14131ad00

// @f4 0x14131ad50
namespace f4m_14131ad50 {
uintptr_t FUN_1413162b0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14131ad50(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1413162b0(self, a, b, c, scratch);
}
}   // namespace f4m_14131ad50

// @f4 0x14131ad70
namespace f4m_14131ad70 {
uintptr_t FUN_1413163b0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14131ad70(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1413163b0(self, a, b, c, scratch);
}
}   // namespace f4m_14131ad70

// @f4 0x14131ad90
namespace f4m_14131ad90 {
extern "C" {
    void FUN_141b10830(uint32_t* outHash, uint64_t key, int seed);
    void FUN_1412d07d0(void* dst, const void* src);
    void FUN_1413191d0(void* dst, const void* src);
    void FUN_141318cf0(void* slot);
}

struct Entry_14131ad90 {
    uint64_t key;
    uint64_t val;
    Entry_14131ad90* next;
};

struct Iter_14131ad90 {
    Entry_14131ad90* cur;
    Entry_14131ad90* end;
};


struct Table_14131ad90 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_14131ad90* sentinel;
    uint64_t pad18;
    Entry_14131ad90* entries;

    // src: reasoned name
    Iter_14131ad90 ScatterTable_Erase_14131ad90(Iter_14131ad90 pos);
};


// Erases an occupied entry from a 24-byte scatter-table and returns the next valid iterator.
Iter_14131ad90 Table_14131ad90::ScatterTable_Erase_14131ad90(Iter_14131ad90 pos)
{
    Entry_14131ad90* cur = pos.cur;
    if (cur) {
        Entry_14131ad90* next = cur->next;
        if (next) {
            Entry_14131ad90* toFree;
            if (next == sentinel) {
                uint32_t h;
                FUN_141b10830(&h, cur->key, 0);
                Entry_14131ad90* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                FUN_1412d07d0(cur, next);
                FUN_1413191d0(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = NULL;
            FUN_141318cf0(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry_14131ad90* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_14131ad90 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_14131ad90

// @f4 0x14131ae90
namespace f4m_14131ae90 {
extern "C" {
    void FUN_141b10830(uint32_t* outHash, uint64_t key, int seed);
    void FUN_141b41ed0(void* dst, const void* src);
    void FUN_141319270(void* dst, const void* src);
    void FUN_141318db0(void* slot);
}

struct Entry_14131ae90 {
    uint64_t key;
    uint64_t val;
    Entry_14131ae90* next;
};

struct Iter_14131ae90 {
    Entry_14131ae90* cur;
    Entry_14131ae90* end;
};


struct Table_14131ae90 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_14131ae90* sentinel;
    uint64_t pad18;
    Entry_14131ae90* entries;

    // src: reasoned name
    Iter_14131ae90 ScatterTable_Erase_14131ae90(Iter_14131ae90 pos);
};


// Erases an occupied entry from a 24-byte scatter-table and returns the next valid iterator.
Iter_14131ae90 Table_14131ae90::ScatterTable_Erase_14131ae90(Iter_14131ae90 pos)
{
    Entry_14131ae90* cur = pos.cur;
    if (cur) {
        Entry_14131ae90* next = cur->next;
        if (next) {
            Entry_14131ae90* toFree;
            if (next == sentinel) {
                uint32_t h;
                FUN_141b10830(&h, cur->key, 0);
                Entry_14131ae90* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                FUN_141b41ed0(cur, next);
                FUN_141319270(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = NULL;
            FUN_141318db0(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry_14131ae90* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_14131ae90 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_14131ae90

// @f4 0x14131af90
namespace f4m_14131af90 {
struct HashMap_14131af90
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1413162b0(HashMap_14131af90* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14131af90(HashMap_14131af90* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1413162b0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14131af90

// @f4 0x14131afe0
namespace f4m_14131afe0 {
struct HashMap_14131afe0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1413163b0(HashMap_14131afe0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14131afe0(HashMap_14131afe0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1413163b0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14131afe0
