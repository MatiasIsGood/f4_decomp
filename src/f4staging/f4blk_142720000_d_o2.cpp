// src/f4staging/f4blk_142720000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14272d000
namespace f4m_14272d000 {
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
void FUN_142724e10(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14272d000(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_142724e10(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14272d000

// @f4 0x14272d080
namespace f4m_14272d080 {
struct InternedName
{
    const char* entry;
};

struct NameSource;

extern InternedName DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void FUN_141b41d40(InternedName* name, const char* text);
InternedName& FUN_141b41ed0(InternedName* name, const InternedName& source);
void FUN_142724c70(NameSource* source, InternedName& name);
int FUN_142936bcc(void (*cleanup)());
void FUN_142b57d10();

struct NamedObject
{
    const void* vtable;
    NameSource* source;
    InternedName name;

    InternedName& FUN_14272d080(InternedName& output);
};

InternedName& NamedObject::FUN_14272d080(InternedName& output)
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(FUN_142b57d10);
    }

    if (name.entry == DAT_1458d4170.entry)
        FUN_142724c70(source, name);

    return FUN_141b41ed0(&output, name);
}
}   // namespace f4m_14272d080

// @f4 0x14272d100
namespace f4m_14272d100 {
// BSScript::Internal::CachedErrorMessageImpl<...>::GetErrorMsg  // src: PDB 1.10.155

extern const unsigned char DAT_142c4bb83[];
extern unsigned __int64 DAT_1458d4170;
extern unsigned DAT_1458d4178;

extern "C" void FUN_141b41d40(unsigned __int64* aDest, const char* apSrc);
extern "C" void FUN_141b41ed0(unsigned __int64* aDest, const unsigned __int64* apSrc);
extern "C" void FUN_142724b30(void* apFunctor, unsigned __int64* apCached);
extern "C" void FUN_142936bcc(void (*apFunc)());
extern "C" void FUN_142b57d10();

struct CachedErrorMessageImpl {
  void* vtable;                  // 0x00
  void* functor;                 // 0x08
  unsigned __int64 cachedData;   // 0x10
};

void FUN_14272d100(CachedErrorMessageImpl* apThis, unsigned __int64* arMessage)
{
  unsigned guard = DAT_1458d4178;
  if ((guard & 1) == 0) {
    DAT_1458d4178 = guard | 1;
    FUN_141b41d40(&DAT_1458d4170, (const char*)DAT_142c4bb83);
    FUN_142936bcc(FUN_142b57d10);
  }
  if (apThis->cachedData == DAT_1458d4170) {
    FUN_142724b30(apThis->functor, &apThis->cachedData);
  }
  FUN_141b41ed0(arMessage, &apThis->cachedData);
}
}   // namespace f4m_14272d100

// @f4 0x14272d180
namespace f4m_14272d180 {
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
void FUN_142725070(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14272d180(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_142725070(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14272d180

// @f4 0x14272d200
namespace f4m_14272d200 {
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
void FUN_142724d10(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14272d200(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_142724d10(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14272d200

// @f4 0x14272d280
namespace f4m_14272d280 {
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
void FUN_142724990(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14272d280(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_142724990(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14272d280

// @f4 0x14272d3b0
namespace f4m_14272d3b0 {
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
};

struct Object3
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    unsigned char m31; // +0x31
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_1400431d0(void*, int, const char*, int, int);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_14272d3b0(Object* apArg1, void* apArg2)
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
            FUN_1400431d0(tmp, 0x400, "Version number is too old. Expected 3.0 or higher, found %u.%u", apArg1->m8->m0->m30, apArg1->m8->m0->m31);
            FUN_141b41e70(&apArg1->m10, tmp);
        }
    }
    FUN_141b41ed0(apArg2, &apArg1->m10);
}
}   // namespace f4m_14272d3b0

// @f4 0x14272d460
namespace f4m_14272d460 {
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
void FUN_142724850(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14272d460(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_142724850(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14272d460

// @f4 0x14272d4e0
namespace f4m_14272d4e0 {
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
};

struct Object3
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_1400431d0(void*, int, const char*, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_141b41fe0(void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_14272d4e0(Object* apArg1, void* apArg2)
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
            void* result3 = FUN_141b41fe0(&apArg1->m8->m0->mc0);
            FUN_1400431d0(tmp, 0x400, "Duplicate empty state in object \"%s\"", result3);
            FUN_141b41e70(&apArg1->m10, tmp);
        }
    }
    FUN_141b41ed0(apArg2, &apArg1->m10);
}
}   // namespace f4m_14272d4e0

// @f4 0x14272d5a0
namespace f4m_14272d5a0 {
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
};

struct Object3
{
    unsigned short m0; // +0x0
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458d4170;
void* FUN_1400431d0(void*, int, const char*, int, int);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41e70(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_14272d5a0(Object* apArg1, void* apArg2)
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
            FUN_1400431d0(tmp, 0x400, "Game ID number doesn't match. Expected 0x%Xh found 0x%Xh", 2, apArg1->m8->m0->m0);
            FUN_141b41e70(&apArg1->m10, tmp);
        }
    }
    FUN_141b41ed0(apArg2, &apArg1->m10);
}
}   // namespace f4m_14272d5a0

// @f4 0x14272d650
namespace f4m_14272d650 {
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
void FUN_142724f10(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14272d650(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_142724f10(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14272d650

// @f4 0x14272d6d0
namespace f4m_14272d6d0 {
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
extern const char DAT_14307c1b0[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_de202769c8cb78fbd5d5b701638899ab>
class CachedErrorMessage_14272d6d0 {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_de202769...>; format "Cannot load class '%s' without a store")
void CachedErrorMessage_14272d6d0::GetMessage(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.BSFixedString::BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    if (message == DAT_1458d4170) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, DAT_14307c1b0, **capture);
        message = buffer;
    }
    FUN_141b41ed0(out, &message);
}
}   // namespace f4m_14272d6d0

// @f4 0x14272d780
namespace f4m_14272d780 {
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
void FUN_142724fc0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14272d780(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_142724fc0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14272d780

// @f4 0x14272d800
namespace f4m_14272d800 {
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
void FUN_142725230(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14272d800(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_142725230(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14272d800

// @f4 0x14272d880
namespace f4m_14272d880 {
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
void FUN_1427248f0(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_14272d880(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1427248f0(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_14272d880

// @f4 0x14272d960
namespace f4m_14272d960 {
// BSTScatterTableEntry<BSFixedString, uchar>: one slot of the hash table.
struct BSFixedStringUcharEntry {
    void* key;
    uint8_t value;
    BSFixedStringUcharEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values uchar: the counts of a hash table.
struct BSFixedStringUcharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringUcharEntry* GetNewEntry(BSFixedStringUcharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringUcharEntry* BSFixedStringUcharEntryKernel::GetNewEntry(BSFixedStringUcharEntry* entries)
{
    BSFixedStringUcharEntry* entry = nullptr;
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
}   // namespace f4m_14272d960

// @f4 0x14272d9c0
namespace f4m_14272d9c0 {
// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjStruct*>: one slot of the hash table.
struct BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::UnlinkedTypes::ObjStruct*: the counts of a hash table.
struct BSFixedStringBSScript_UnlinkedTypes_ObjStructEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* BSFixedStringBSScript_UnlinkedTypes_ObjStructEntryKernel::GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* entries)
{
    BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* entry = nullptr;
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
}   // namespace f4m_14272d9c0

// @f4 0x14272da20
namespace f4m_14272da20 {
// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Property*>: one slot of the hash table.
struct BSFixedStringBSScript_UnlinkedTypes_PropertyEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::UnlinkedTypes::Property*: the counts of a hash table.
struct BSFixedStringBSScript_UnlinkedTypes_PropertyEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* BSFixedStringBSScript_UnlinkedTypes_PropertyEntryKernel::GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* entries)
{
    BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* entry = nullptr;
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
}   // namespace f4m_14272da20

// @f4 0x14272da80
namespace f4m_14272da80 {
// BSTScatterTableEntry<BSFixedString, BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function*>*>: one slot of the hash table.
struct BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry {
    void* key;
    void* value;
    BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function*>*: the counts of a hash table.
struct BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* GetNewEntry(BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel::GetNewEntry(BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries)
{
    BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entry = nullptr;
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
}   // namespace f4m_14272da80

// @f4 0x14272dae0
namespace f4m_14272dae0 {
// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Function*>: one slot of the hash table.
struct BSFixedStringBSScript_UnlinkedTypes_FunctionEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::UnlinkedTypes::Function*: the counts of a hash table.
struct BSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* BSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel::GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries)
{
    BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entry = nullptr;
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
}   // namespace f4m_14272dae0

// @f4 0x14272db40
namespace f4m_14272db40 {
struct HashSlot
{
    unsigned __int64 key;
    unsigned __int64 value;
    unsigned __int64 hash;
    void* occupied;
};

struct HashSlotPool
{
    unsigned int state;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeSearchIndex;
};

// src: reasoned name; scans backward through a power-of-two table for an unused slot.
HashSlot* AcquireUnusedHashSlot(HashSlotPool* pool, HashSlot* slots)
{
    HashSlot* result = 0;
    if (pool->freeCount) {
        unsigned int mask = pool->capacity - 1;
        do {
            pool->freeSearchIndex = (pool->freeSearchIndex - 1) & mask;
            HashSlot* candidate = &slots[pool->freeSearchIndex];
            if (!candidate->occupied)
                result = candidate;
        } while (!result);
        --pool->freeCount;
    }
    return result;
}
}   // namespace f4m_14272db40

// @f4 0x14272db90
namespace f4m_14272db90 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_14272db90(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_14272db90

// @f4 0x14272dbe0
namespace f4m_14272dbe0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_14272dbe0(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14272dbe0

// @f4 0x14272dc00
namespace f4m_14272dc00 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_14272dc00(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14272dc00

// @f4 0x14272dc20
namespace f4m_14272dc20 {
extern "C" uint64_t FUN_14272dc20(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dc20

// @f4 0x14272dc40
namespace f4m_14272dc40 {
extern "C" uint64_t FUN_14272dc40(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dc40

// @f4 0x14272dc60
namespace f4m_14272dc60 {
extern "C" uint64_t FUN_14272dc60(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dc60

// @f4 0x14272dc80
namespace f4m_14272dc80 {
extern "C" uint64_t FUN_14272dc80(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dc80

// @f4 0x14272dca0
namespace f4m_14272dca0 {
extern "C" uint64_t FUN_14272dca0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dca0

// @f4 0x14272dcc0
namespace f4m_14272dcc0 {
extern "C" uint64_t FUN_14272dcc0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dcc0

// @f4 0x14272dce0
namespace f4m_14272dce0 {
extern "C" uint64_t FUN_14272dce0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_14272dce0

// @f4 0x14272dd00
namespace f4m_14272dd00 {
namespace BSScript
{
    struct ScatterBucketState
    {
        uint32_t reserved;
        uint32_t capacity;
    };

    struct ScatterBucket
    {
        unsigned char valueStorage[24];
        ScatterBucket* next;
    };

    // src: Reasoned from the capacity mask, entry size, and adjacent scatter-table lookup routines.
    ScatterBucket* GetBucketForHash(const ScatterBucketState& state, ScatterBucket* buckets, uint32_t hash)
    {
        const size_t mask = state.capacity - 1;
        return buckets + (mask & hash);
    }
}
}   // namespace f4m_14272dd00

// @f4 0x14272dd20
namespace f4m_14272dd20 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_14272dd20(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_14272dd20

// @f4 0x14272dd40
namespace f4m_14272dd40 {
// BSTScatterTableKernel<...> layout: uiSize at offset +4.  // src: PDB 1.10.155
struct ScatterTableKernel
{
    unsigned char reserved;
    unsigned int uiSize;
};

// BSTScatterTableKernel<...>::HashToIndex  // src: PDB 1.10.155
unsigned int FUN_14272dd40(ScatterTableKernel* kernel, unsigned int auiHashValue)
{
    return (kernel->uiSize - 1) & auiHashValue;
}
}   // namespace f4m_14272dd40

// @f4 0x14272dd50
namespace f4m_14272dd50 {
uint32_t FUN_14272dd50(const void *object, uint32_t mask) {
  const char *bytes = static_cast<const char *>(object);
  return (*reinterpret_cast<const uint32_t *>(bytes + 4) - 1) & mask;
}
}   // namespace f4m_14272dd50

// @f4 0x14272dd60
namespace f4m_14272dd60 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14272dd60(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14272dd60

// @f4 0x14272dd70
namespace f4m_14272dd70 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14272dd70(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14272dd70

// @f4 0x14272dd80
namespace f4m_14272dd80 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14272dd80(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14272dd80

// @f4 0x14272dd90
namespace f4m_14272dd90 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14272dd90(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14272dd90

// @f4 0x14272dda0
namespace f4m_14272dda0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14272dda0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14272dda0

// @f4 0x14272ddb0
namespace f4m_14272ddb0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_14272ddb0(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_14272ddb0

// @f4 0x14272ddd0
namespace f4m_14272ddd0 {
// FUN_14272ddd0: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14272ddd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14272ddd0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_14272ddd0(Entry_14272ddd0* a_entries);
};

void Table_14272ddd0::FUN_14272ddd0(Entry_14272ddd0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14272ddd0

// @f4 0x14272ddf0
namespace f4m_14272ddf0 {
// FUN_14272ddf0: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14272ddf0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14272ddf0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_14272ddf0(Entry_14272ddf0* a_entries);
};

void Table_14272ddf0::FUN_14272ddf0(Entry_14272ddf0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14272ddf0

// @f4 0x14272de10
namespace f4m_14272de10 {
// FUN_14272de10: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14272de10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14272de10 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_14272de10(Entry_14272de10* a_entries);
};

void Table_14272de10::FUN_14272de10(Entry_14272de10* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14272de10

// @f4 0x14272de30
namespace f4m_14272de30 {
// FUN_14272de30: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_14272de30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_14272de30 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_14272de30(Entry_14272de30* a_entries);
};

void Table_14272de30::FUN_14272de30(Entry_14272de30* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_14272de30

// @f4 0x14272de50
namespace f4m_14272de50 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void FUN_14272de50(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_14272de50

// @f4 0x14272de70
namespace f4m_14272de70 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void FUN_14272de70(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_14272de70

// @f4 0x14272de90
namespace f4m_14272de90 {
// Does nothing (an empty override or callback).
void FUN_14272de90()
{
}
}   // namespace f4m_14272de90

// @f4 0x14272dea0
namespace f4m_14272dea0 {
// Does nothing (an empty override or callback).
void FUN_14272dea0()
{
}
}   // namespace f4m_14272dea0

// @f4 0x14272deb0
namespace f4m_14272deb0 {
// Does nothing (an empty override or callback).
void FUN_14272deb0()
{
}
}   // namespace f4m_14272deb0

// @f4 0x14272dec0
namespace f4m_14272dec0 {
// Does nothing (an empty override or callback).
void FUN_14272dec0()
{
}
}   // namespace f4m_14272dec0

// @f4 0x14272ded0
namespace f4m_14272ded0 {
// Does nothing (an empty override or callback).
void FUN_14272ded0()
{
}
}   // namespace f4m_14272ded0

// @f4 0x14272dee0
namespace f4m_14272dee0 {
// Does nothing (an empty override or callback).
void FUN_14272dee0()
{
}
}   // namespace f4m_14272dee0

// @f4 0x14272def0
namespace f4m_14272def0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14272e030(void*);

void FUN_14272def0(Object* apArg1)
{
    FUN_14272e030(&apArg1->m8);
}
}   // namespace f4m_14272def0

// @f4 0x14272df00
namespace f4m_14272df00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14272e0c0(void*);

void FUN_14272df00(Object* apArg1)
{
    FUN_14272e0c0(&apArg1->m8);
}
}   // namespace f4m_14272df00

// @f4 0x14272df10
namespace f4m_14272df10 {
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const void* entry;
};
struct BSTObjectArenaScrapAlloc;

template <class Key>
class BSTScrapSet {
public:
    struct Entry;
};

template <class Object, class Allocator, unsigned int BlockSize>
class BSTObjectArena {
    struct Block;
    Block* blocks;
    Object* freeList;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy {
public:
    bool QContainsKeyImpl(const Key& key) const {
        if (root) {
            NoOpFunctor visit;
            return Search(root, key, visit);
        }
        return false;
    }

private:
    struct Node {
        Key keys[6];
        Node* children[7];
        unsigned int size;
    };

    struct NoOpFunctor {
        void operator()(const Node&, unsigned int) const {}
    };

    template <class Visitor>
    static bool Search(const Node* node, const Key& key, Visitor& visit) {
        do {
            const unsigned int size = node->size;
            unsigned int first = 0;
            unsigned int last = size;
            if (size) {
                do {
                    const unsigned int middle = (first + last) / 2;
                    if (key.QString() <= node->keys[middle].QString()) {
                        last = middle;
                    } else {
                        first = middle + 1;
                    }
                } while (first < last);
                if (last < size && node->keys[last] == key) {
                    visit(*node, last);
                    return true;
                }
            }
            node = node->children[last];
        } while (node);
        return false;
    }

    BSTObjectArena<Node, Allocator, BlockSize> arena;
    Node* root;
};

template <class Key, class Value, class Policy>
struct BSTHashMapTraits {
    typedef Key KeyType;
    typedef Policy PolicyType;
};

template <class Traits>
class BSTHashMapBase : public Traits::PolicyType {
public:
    bool QContainsKey(const typename Traits::KeyType& key) const;
};

typedef BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> ScrapSetPolicy;
typedef BSTHashMapTraits<BSFixedString, BSFixedString, ScrapSetPolicy> ScrapSetTraits;

// src: PC_PDB_2019 0x14272df10
template <>
bool BSTHashMapBase<ScrapSetTraits>::QContainsKey(const BSFixedString& key) const {
    return QContainsKeyImpl(key);
}
}   // namespace f4m_14272df10

// @f4 0x14272df30
namespace f4m_14272df30 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14272df30
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_14272df30(HashTableHeader_14272df30* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14272df30

// @f4 0x14272dfa0
namespace f4m_14272dfa0 {
struct ResourceEntry {
    uint64_t key;
    void* value;
    ResourceEntry* next;
};

struct ResourceTable {
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ResourceEntry* chainEnd;

    bool FUN_14272dfa0(ResourceEntry* buckets, uint32_t hash, const uint64_t& key) const;
};

bool ResourceTable::FUN_14272dfa0(ResourceEntry* buckets, uint32_t hash, const uint64_t& key) const
{
    ResourceEntry* found = 0;
    if (buckets) {
        ResourceEntry* entry = buckets + (static_cast<size_t>(capacity - 1) & hash);
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14272dfa0
