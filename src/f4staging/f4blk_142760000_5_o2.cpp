// src/f4staging/f4blk_142760000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x142765050
namespace f4m_142765050 {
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
void FUN_14275d240(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_142765050(HashTable* table, uint64_t* key, void* destination)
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
        FUN_14275d240(destination, &found->value);
    return result;
}
}   // namespace f4m_142765050

// @f4 0x1427650f0
namespace f4m_1427650f0 {
// FUN_1427650f0: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1427650f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_142752880(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_1427650f0(void* const& a_key, void* a_value);
};

void Table_1427650f0::FUN_1427650f0(void* const& a_key, void* a_value)
{
	Table_1427650f0* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_142752880(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1427650f0

// @f4 0x142765150
namespace f4m_142765150 {
extern "C" void FUN_141b41ed0(void* self, void* ptr);
extern "C" void FUN_1426f0fb0(void* self, void* ptr);

extern "C" void FUN_142765150(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        FUN_141b41ed0(r8, ptr);
        FUN_1426f0fb0(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace f4m_142765150

// @f4 0x142765190
namespace f4m_142765190 {
// FUN_142765190: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_142765190
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1427524b0(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_142765190(void* const& a_key, void* a_value);
};

void Table_142765190::FUN_142765190(void* const& a_key, void* a_value)
{
	Table_142765190* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_1427524b0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_142765190

// @f4 0x142765210
namespace f4m_142765210 {
extern "C" void FUN_141b10830(void* out, void* data, uint32_t len);
extern "C" void FUN_14275cef0(void* self, void* value);

struct Cls_1426ea5a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x8];
    void* unk10;
    uint8_t unk18[0x8];
    void* unk20;
};

struct Node_1426ea5a0 {
    void* key;
    uint8_t unk08[0x10];
    Node_1426ea5a0* next;
};

extern "C" bool FUN_142765210(Cls_1426ea5a0* self, void** keyPtr, void* out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    Node_1426ea5a0* found = nullptr;
    void* table = self->unk20;
    if (table != nullptr) {
        uint32_t mask = self->unk04 - 1;
        Node_1426ea5a0* node = reinterpret_cast<Node_1426ea5a0*>(
            reinterpret_cast<uint8_t*>(table) + (static_cast<uint64_t>(mask & hash) << 5));
        if (node != nullptr && node->next != nullptr) {
            void* key = *keyPtr;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
            } while (node != self->unk10);
        }
    }
    bool result = found != nullptr;
    if (result) {
        FUN_14275cef0(out, reinterpret_cast<uint8_t*>(found) + 8);
    }
    return result;
}
}   // namespace f4m_142765210

// @f4 0x1427652b0
namespace f4m_1427652b0 {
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
void FUN_14275d0e0(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_1427652b0(HashTable* table, uint64_t* key, void* destination)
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
        FUN_14275d0e0(destination, &found->value);
    return result;
}
}   // namespace f4m_1427652b0

// @f4 0x142765350
namespace f4m_142765350 {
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
void FUN_1412d07d0(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_142765350(HashTable* table, uint64_t* key, void* destination)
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
        FUN_1412d07d0(destination, &found->value);
    return result;
}
}   // namespace f4m_142765350

// @f4 0x1427653f0
namespace f4m_1427653f0 {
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
void FUN_14275d3b0(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_1427653f0(HashTable* table, uint64_t* key, void* destination)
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
        FUN_14275d3b0(destination, &found->value);
    return result;
}
}   // namespace f4m_1427653f0

// @f4 0x142765490
namespace f4m_142765490 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_142765490(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_142765490

// @f4 0x142765530
namespace f4m_142765530 {
struct ScriptString
{
    void* data;
};

struct MessageSource
{
    void* unk00;
    void*** context;
    ScriptString message;

    void FUN_142765530(void* output);
};

extern ScriptString DAT_1458d4170; // empty-message sentinel
extern uint32_t DAT_1458d4178;     // initialisation guard of the sentinel
extern const char DAT_142c4bb83[];
extern const char DAT_14307e820[];

void FUN_141b41d40(ScriptString* string, const char* text);
void FUN_141b41e70(ScriptString* string, const char* text);
void FUN_141b41ed0(void* output, ScriptString* string);
void FUN_14270ac20(void* sink, const char* format, int32_t level, char* buffer, uint32_t size);
int FUN_142936bcc(void (*callback)());
void FUN_142b57d10();

// Returns the cached message, formatting it on first use.
void MessageSource::FUN_142765530(void* output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message.data == DAT_1458d4170.data)
    {
        char buffer[0x400];
        FUN_14270ac20(**context, DAT_14307e820, 2, buffer, sizeof(buffer));
        FUN_141b41e70(&message, buffer);
    }
    return FUN_141b41ed0(output, &message);
}
}   // namespace f4m_142765530

// @f4 0x1427655e0
namespace f4m_1427655e0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_14307f1e0[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_03937cd3aeb16f62e8fdf01fb07b776b>
class CachedErrorMessage_1427655e0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_03937cd3...>; format "Duplicate array handle 0x%016I64X loaded from array handl...")
void CachedErrorMessage_1427655e0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307f1e0, **capture);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_1427655e0

// @f4 0x142765690
namespace f4m_142765690 {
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
void FUN_14274c550(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142765690(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14274c550(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142765690

// @f4 0x142765710
namespace f4m_142765710 {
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
void FUN_14274d370(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142765710(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14274d370(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142765710

// @f4 0x142765790
namespace f4m_142765790 {
struct BSFixedString_142765790 {
    const char* data;
    bool operator==(const BSFixedString_142765790& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_142765790 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_14307e1c8[];
    void FUN_142b57d10();
    int atexit(void (*fn)());
    BSFixedString_142765790* FUN_141b41d40(BSFixedString_142765790* self, const char* s);
    void FUN_140550b00(void* buf, const char* fmt, const char* arg);
    BSFixedString_142765790* FUN_141b41e70(BSFixedString_142765790* self, const char* s);
    BSFixedString_142765790* FUN_141b41ed0(BSFixedString_142765790* self, const BSFixedString_142765790& rhs);
}

struct BSStringT_142765790 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_142765790() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_142765790 {
    void* vtbl;
    const char** pStr;
    BSFixedString_142765790 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x142765790
    void GetErrorMsg(BSFixedString_142765790* arMessage) const;
};

void CachedErrorMessageImpl_142765790::GetErrorMsg(BSFixedString_142765790* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_142765790 b;
            FUN_140550b00(&b, DAT_14307e1c8, s);
            const char* c = b.CStr();
            FUN_141b41e70(const_cast<BSFixedString_142765790*>(&cachedMsg), c);
        }
    }
    FUN_141b41ed0(arMessage, cachedMsg);
}
}   // namespace f4m_142765790

// @f4 0x142765860
namespace f4m_142765860 {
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
void FUN_14274c950(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142765860(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14274c950(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142765860

// @f4 0x1427658e0
namespace f4m_1427658e0 {
// The interned string this unit builds and returns.  src: reasoned name (BSFixedString)
struct BSFixedString {
    const char* data;  // +0x00
};

// The script struct reference the message names.  src: reasoned name
struct StructReference {
    uint64_t m_uFormId;     // +0x00
};

// The reporter: the object that owns the diagnostic message.  src: reasoned name
struct ErrorContext {
    char pad00[0x08];
    StructReference** provider;  // +0x08
    BSFixedString message;       // +0x10
};

// The empty text an unset message is compared against.  src: string in the executable
extern "C" char DAT_142c4bb83[];

// The "Unable to re-create struct" format text.  src: string in the executable
extern "C" char DAT_14307f120[];

// The interned message the whole program shares, and the flag that guards its
// one-time construction.  src: reasoned name (function-local static)
extern "C" char* DAT_1458d4170;
extern "C" int DAT_1458d4178;

// The runtime's exit-handler table.  src: CRT
extern "C" char DAT_142b57d10[];

// Constructs an interned string from text.  src: reasoned name
extern "C" void FUN_141b41d40(void* self, const char* text);

// Registers the message's destructor with the runtime.  src: CRT
extern "C" int FUN_142936bcc(void* table);

// Assigns text to an interned string.  src: reasoned name
extern "C" void FUN_141b41e70(void* self, const char* text);

// Assigns one interned string to another.  src: reasoned name
extern "C" void FUN_141b41ed0(void* dest, const void* source);

// Formats text into a buffer.  src: reasoned name
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds the "Unable to re-create struct" diagnostic and hands the caller the
// message.  src: reasoned name
void FUN_1427658e0(ErrorContext* self, void* out)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }

    if (self->message.data == DAT_1458d4170)
    {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307f120,
                         (*self->provider)->m_uFormId);
        FUN_141b41e70(&self->message, buffer);
    }

    FUN_141b41ed0(out, &self->message);
}
}   // namespace f4m_1427658e0

// @f4 0x142765990
namespace f4m_142765990 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void FUN_141b41ed0(BSFixedString* out, const BSFixedString* source);
extern "C" int FUN_142936bcc(void (*function)());
void FUN_142b57d10();
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern const char DAT_14307f0c0[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_313bb6085fdf73625826a32c5e4089ed>
class CachedErrorMessage_142765990 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_313bb608...>; format "Duplicate struct handle 0x%016I64X loaded from struct han...")
void CachedErrorMessage_142765990::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307f0c0, **capture);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_142765990

// @f4 0x142765a40
namespace f4m_142765a40 {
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
void FUN_14274cc70(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142765a40(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14274cc70(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142765a40

// @f4 0x142765ac0
namespace f4m_142765ac0 {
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
void FUN_14274cd50(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142765ac0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14274cd50(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142765ac0

// @f4 0x142765b40
namespace f4m_142765b40 {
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
void FUN_14274c4a0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142765b40(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14274c4a0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142765b40

// @f4 0x142765bc0
namespace f4m_142765bc0 {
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
void FUN_14274cad0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142765bc0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14274cad0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142765bc0

// @f4 0x142765c40
namespace f4m_142765c40 {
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
void FUN_14274cfd0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142765c40(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14274cfd0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142765c40

// @f4 0x142765cc0
namespace f4m_142765cc0 {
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
void FUN_14274d640(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142765cc0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14274d640(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142765cc0

// @f4 0x142765d40
namespace f4m_142765d40 {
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
void FUN_14274c370(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142765d40(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_14274c370(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142765d40

// @f4 0x142765dc0
namespace f4m_142765dc0 {
struct BSFixedString_142765dc0 {
    const char* data;
    bool operator==(const BSFixedString_142765dc0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_142765dc0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_14307e1e0[];
    void FUN_142b57d10();
    int atexit(void (*fn)());
    BSFixedString_142765dc0* FUN_141b41d40(BSFixedString_142765dc0* self, const char* s);
    void FUN_140550b00(void* buf, const char* fmt, const char* arg);
    BSFixedString_142765dc0* FUN_141b41e70(BSFixedString_142765dc0* self, const char* s);
    BSFixedString_142765dc0* FUN_141b41ed0(BSFixedString_142765dc0* self, const BSFixedString_142765dc0& rhs);
}

struct BSStringT_142765dc0 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_142765dc0() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_142765dc0 {
    void* vtbl;
    const char** pStr;
    BSFixedString_142765dc0 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x142765dc0
    void GetErrorMsg(BSFixedString_142765dc0* arMessage) const;
};

void CachedErrorMessageImpl_142765dc0::GetErrorMsg(BSFixedString_142765dc0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_142765dc0 b;
            FUN_140550b00(&b, DAT_14307e1e0, s);
            const char* c = b.CStr();
            FUN_141b41e70(const_cast<BSFixedString_142765dc0*>(&cachedMsg), c);
        }
    }
    FUN_141b41ed0(arMessage, cachedMsg);
}
}   // namespace f4m_142765dc0

// @f4 0x142765e90
namespace f4m_142765e90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_14270ac20(void*, void*, int, void*, int);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_142765e90(Object* apArg1, void* apArg2)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)DAT_1458d4170)
        {
            FUN_14270ac20(apArg1->m8->m0->m0, apArg1->m8->m8, 1, tmp, 0x400);
            FUN_141b41e70(&apArg1->m10, tmp);
        }
    }
    FUN_141b41ed0(apArg2, &apArg1->m10);
}
}   // namespace f4m_142765e90

// @f4 0x142765f40
namespace f4m_142765f40 {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void FUN_141b41d40(BSFixedString* dest, const void* src);
extern "C" void FUN_141b41e70(BSFixedString* dest, const char* src);
extern "C" void FUN_141b41ed0(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* FUN_141b41fe0(BSStringPool::Entry* str);
extern "C" void FUN_140550b00(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 FUN_142936bcc(void (*func)(void));
extern "C" void FUN_142b57d10(void);

// Globals (from DECLS.txt)
extern const unsigned char DAT_142c4bb83[];
extern const char DAT_14307efd0[];
extern unsigned __int64 DAT_1458d4170;
extern unsigned int DAT_1458d4178;

// FUN_142765f40: GetErrorMsg // src: PDB 1.10.155
void FUN_142765f40(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&DAT_142c4bb83;

    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1u;
        FUN_141b41d40((BSFixedString*)&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }

    if (self->sCachedValue.pData == (void*)DAT_1458d4170) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* v5 = FUN_141b41fe0(pTypeName);
        FUN_140550b00(&v6, DAT_14307efd0, v5);

        if (v6.pString != nullptr)
            pString = v6.pString;

        FUN_141b41e70(&self->sCachedValue, pString);
    }

    FUN_141b41ed0(arMessage, &self->sCachedValue);
}
}   // namespace f4m_142765f40
