// src/f4staging/f4blk_142700000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"
#include "BSScrapArray.h"

// @f4 0x14270d040
namespace f4m_14270d040 {
void FUN_14270d040(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_14270d040

// @f4 0x14270d0b0
namespace f4m_14270d0b0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14270cab0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14270d0b0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14270cab0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14270d0b0

// @f4 0x14270d200
namespace f4m_14270d200 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14270d200
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14270bc10(HashMap_14270d200* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14270cf30(HashMap_14270d200* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14270d200(HashMap_14270d200* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14270bc10(map, map->entries, hash, key, value, &existed))
    {
        FUN_14270cf30(map);
    }
}
}   // namespace f4m_14270d200

// @f4 0x14270d330
namespace f4m_14270d330 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_14270d330(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_14270d330

// @f4 0x14270d340
namespace f4m_14270d340 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_14270d340(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_14270d340

// @f4 0x14270d350
namespace f4m_14270d350 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_14270d350(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14270d350

// @f4 0x14270d360
namespace f4m_14270d360 {
struct Object_14270d360 {
    char pad00[0x28];
    void* value;  // 28
};

// Copies the pointer at +0x28 out to result.
void** FUN_14270d360(Object_14270d360* object, void** result)
{
    *result = object->value;
    return result;
}
}   // namespace f4m_14270d360

// @f4 0x14270d380
namespace f4m_14270d380 {
// A record whose word-sized counter sits at offset 0x3a.
struct WordCountedRecordA {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint16_t count;
};

// Returns the record's word-sized counter.
uint16_t FUN_14270d380(WordCountedRecordA* self)
{
    return self->count;
}
}   // namespace f4m_14270d380

// @f4 0x14270d390
namespace f4m_14270d390 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_14270de00(void*);

void FUN_14270d390(Object* apArg1)
{
    FUN_14270de00(&apArg1->m30);
}
}   // namespace f4m_14270d390

// @f4 0x14270d3a0
namespace f4m_14270d3a0 {
// A record whose word-sized counter sits at offset 0x3a.
struct WordCountedRecordB {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint16_t count;
};

// Returns the record's word-sized counter.
uint16_t FUN_14270d3a0(WordCountedRecordB* self)
{
    return self->count;
}
}   // namespace f4m_14270d3a0

// @f4 0x14270d3b0
namespace f4m_14270d3b0 {
namespace BSScript {
namespace NF_util {
class NativeFunctionBase;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const NativeFunctionBase*)
{
    return true;
}
}
}
}   // namespace f4m_14270d3b0

// @f4 0x14270d3c0
namespace f4m_14270d3c0 {
// A record whose byte-sized flag sits at offset 0x40.
struct FlaggedRecord {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flag;
};

// Returns the record's byte-sized flag.
uint8_t FUN_14270d3c0(FlaggedRecord* self)
{
    return self->flag;
}
}   // namespace f4m_14270d3c0

// @f4 0x14270d3d0
namespace f4m_14270d3d0 {
namespace BSScript {
namespace NF_util {
class NativeFunctionBase;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsEmpty(const NativeFunctionBase*)
{
    return false;
}
}
}
}   // namespace f4m_14270d3d0

// @f4 0x14270d3e0
namespace f4m_14270d3e0 {
namespace BSScript {
class IFunction {
public:
    enum class FunctionType { kNormal, kPropertyGetter, kPropertySetter };
};

namespace NF_util {
class NativeFunctionBase;

// src: RTTI and the modding community Papyrus function interface
IFunction::FunctionType GetFunctionType(const NativeFunctionBase*)
{
    return IFunction::FunctionType::kNormal;
}
}
}
}   // namespace f4m_14270d3e0

// @f4 0x14270d3f0
namespace f4m_14270d3f0 {
// Reads the 32-bit field at offset 0x44.
// src: reasoned name (field getter)

uint32_t FUN_14270d3f0(void* self)
{
    return *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x44);
}
}   // namespace f4m_14270d3f0

// @f4 0x14270d400
namespace f4m_14270d400 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* FUN_14270d400(UnkObject* self) {
    return &self->unk48;
}
}   // namespace f4m_14270d400

// @f4 0x14270d410
namespace f4m_14270d410 {
namespace BSScript {
class StackFrame;

namespace NF_util {
class NativeFunctionBase;

// src: RTTI and the modding community Papyrus function interface
void InsertLocals(const NativeFunctionBase*, StackFrame&)
{
}
}
}
}   // namespace f4m_14270d410

// @f4 0x14270d420
namespace f4m_14270d420 {
class BSFixedString;

extern BSFixedString DAT_14671e7f8;

// A native Papyrus function.  src: modding community (F4SE NativeFunctionBase)
class NativeFunctionBase {
public:
    BSFixedString* GetSourceFile();
};

// The script file a native function belongs to: one shared name for all of them.  src: modding community (F4SE 0.6.23)
BSFixedString* NativeFunctionBase::GetSourceFile()
{
    return &DAT_14671e7f8;
}
}   // namespace f4m_14270d420

// @f4 0x14270d430
namespace f4m_14270d430 {
// Clears the output count and answers false.
bool FUN_14270d430(void* object, void* argument, uint32_t* count)
{
    *count = 0;
    return false;
}
}   // namespace f4m_14270d430

// @f4 0x14270d530
namespace f4m_14270d530 {
// Owner of a one-byte flag at 0x41; the class is not identified yet.
class Unknown14270d530 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    unsigned char unk40;
    bool unk41;

    bool FUN_14270d530();
};

// Returns the flag stored at 0x41.
bool Unknown14270d530::FUN_14270d530()
{
    return unk41;
}
}   // namespace f4m_14270d530

// @f4 0x14270d540
namespace f4m_14270d540 {
// Writes the byte field at offset 0x41.
// src: reasoned name (field setter)

void FUN_14270d540(void* self, char value)
{
    *reinterpret_cast<char*>(static_cast<char*>(self) + 0x41) = value;
}
}   // namespace f4m_14270d540

// @f4 0x14270d970
namespace f4m_14270d970 {
class Object_14270d970 {
public:
    void* data;
};

void FUN_141b41d40(Object_14270d970* self, const char* text);
void FUN_141b41d70(Object_14270d970* self, const Object_14270d970* source);

extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_142b57d10;
extern Object_14270d970 DAT_1458d4170;
extern const void* DAT_14307b878[];

struct Unknown30_14270d970 {
    uint64_t unk00;                     
    uint64_t unk08;                     
};

struct NativeFunctionState_14270d970 {
    const void* vtable;                 
    uint32_t flags;                     
    uint32_t unk0c;                     
    Object_14270d970 name;                 
    Object_14270d970 displayName;          
    Object_14270d970 description;          
    union {
        void* pointer28;                
        uint32_t dword28;               
    };
    Unknown30_14270d970 unk30;          
    uint8_t flag40;                     
    uint8_t unk41;                      
    uint8_t unk42;                      
    uint8_t unk43;                      
    uint32_t dword44;                   
    Object_14270d970 globalName;           
};

void FUN_142793fb0(Unknown30_14270d970* object, uint32_t value, int zero);
void FUN_142936bcc(void*);
void FUN_14270db30(NativeFunctionState_14270d970* object, uint32_t value);

NativeFunctionState_14270d970* FUN_14270d970(NativeFunctionState_14270d970* function,
                                              const char* nameText,
                                              const char* displayText,
                                              const char* descriptionText,
                                              uint8_t flagValue,
                                              uint32_t value)
{
    function->flags = 0;
    (&function->vtable)[0] = DAT_14307b878;
    FUN_141b41d40(&function->name, nameText);
    FUN_141b41d40(&function->displayName, displayText);
    FUN_141b41d40(&function->description, descriptionText);
    uint32_t storedValue = value;
    function->pointer28 = 0;
    function->dword28 = 0;
    FUN_142793fb0(&function->unk30, storedValue, 0);
    function->flag40 = flagValue;
    *(uint16_t*)&function->unk41 = 0;
    function->dword44 = 0;
    if ((DAT_1458d4178 & 1u) == 0) {
        DAT_1458d4178 |= 1u;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc((void*)&DAT_142b57d10);
    }
    FUN_141b41d70(&function->globalName, &DAT_1458d4170);
    FUN_14270db30(function, storedValue);
    return function;
}
}   // namespace f4m_14270d970

// @f4 0x14270da50
namespace f4m_14270da50 {
struct String_14270da50 {
    void* unk00;                                   
};

struct AuxObject_14270da50 {
    uint64_t unk00;                                
    uint64_t unk08;                                
};

struct NativeFunction_14270da50 {
    const void* vtable;                            
    uint32_t index;                                
    uint32_t unk0c;                                
    String_14270da50 name;                         
    String_14270da50 typeName;                     
    String_14270da50 defaultName;                  
    union {
        uint64_t unk28;                            
        uint32_t unk28Low;                         
    };
    AuxObject_14270da50 aux;                       
    uint8_t flag;                                  
    uint8_t unk41[2];                              
    uint8_t unk43;                                 
    uint32_t unk44;                                
    String_14270da50 displayName;                  
};

extern "C" {
extern const void* const DAT_14307b878[];
extern String_14270da50 DAT_14671e778;
extern uint32_t DAT_1458d4178;
extern String_14270da50 DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern char DAT_142b57d10[];

void FUN_141b41d40(String_14270da50* s, const char* text);
void FUN_141b41d70(String_14270da50* s, const String_14270da50& other);
void FUN_142793fb0(void* obj, uint32_t arg, void* unused);
void FUN_14270db30(NativeFunction_14270da50* state, uint32_t arg);
}

// src: PC_PDB_2019 0x14270da50 - BSScript::NF_util::NativeFunctionBase::NativeFunctionBase
NativeFunction_14270da50* FUN_14270da50(
    NativeFunction_14270da50* state,
    const char* name,
    const char* typeName,
    uint8_t flag,
    uint32_t arg9)
{
    state->index = 0;
    (&state->vtable)[0] = DAT_14307b878;
    FUN_141b41d40(&state->name, name);
    FUN_141b41d40(&state->typeName, typeName);
    FUN_141b41d70(&state->defaultName, DAT_14671e778);
    state->unk28 = 0;
    state->unk28Low = 0;
    FUN_142793fb0(&state->aux, arg9, 0);
    state->flag = flag;
    state->unk41[0] = 0;
    state->unk41[1] = 0;
    state->unk44 = 0;
    uint32_t bits = DAT_1458d4178;
    if ((bits & 1) == 0) {
        DAT_1458d4178 = bits | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        void (*cleanup)() = (void (*)())&DAT_142b57d10; atexit(cleanup);
    }
    FUN_141b41d70(&state->displayName, DAT_1458d4170);
    FUN_14270db30(state, arg9);
    return state;
}
}   // namespace f4m_14270da50

// @f4 0x14270db30
namespace f4m_14270db30 {
// src: PC_PDB_2019 0x14270db30 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_14671e7a0[];
extern uint8_t DAT_14671e7a8[];
extern uint8_t DAT_14671e7b0[];
extern uint8_t DAT_14671e7b8[];
extern uint8_t DAT_14671e7c0[];
extern uint8_t DAT_14671e7c8[];
extern uint8_t DAT_14671e7d0[];
extern uint8_t DAT_14671e7d8[];
extern uint8_t DAT_14671e7e0[];
extern uint8_t DAT_14671e7e8[];
extern uint8_t DAT_14671e7f0[];
uint8_t* FUN_141b41ed0(uint8_t*, uint8_t*);

void FUN_14270db30(uint8_t* self, uint32_t a1)
{
    if ((a1 >= 1)) {
        FUN_141b41ed0((uint8_t*)*(uint64_t*)(self + 0x30), DAT_14671e7a0);
    }
    if ((a1 >= 2)) {
        FUN_141b41ed0((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x10), DAT_14671e7a8);
    }
    if ((a1 >= 3)) {
        FUN_141b41ed0((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x20), DAT_14671e7b0);
    }
    if ((a1 >= 4)) {
        FUN_141b41ed0((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x30), DAT_14671e7b8);
    }
    if ((a1 >= 5)) {
        FUN_141b41ed0((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x40), DAT_14671e7c0);
    }
    if ((a1 >= 6)) {
        FUN_141b41ed0((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x50), DAT_14671e7c8);
    }
    if ((a1 >= 7)) {
        FUN_141b41ed0((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x60), DAT_14671e7d0);
    }
    if ((a1 >= 8)) {
        FUN_141b41ed0((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x70), DAT_14671e7d8);
    }
    if ((a1 >= 9)) {
        FUN_141b41ed0((uint8_t*)(*(uint64_t*)(self + 0x30) - 0xffffffffffffff80ull), DAT_14671e7e0);
    }
    if ((a1 >= 0xa)) {
        FUN_141b41ed0((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x90), DAT_14671e7e8);
    }
    if ((a1 >= 0xb)) {
        FUN_141b41ed0((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0xa0), DAT_14671e7f0);
        return;
    } else {
        return;
    }
}
}   // namespace f4m_14270db30

// @f4 0x14270dc70
namespace f4m_14270dc70 {
void FUN_141b41e60(void* string) throw();
void FUN_1427940a0(void* params) throw();

// A pooled string (one pointer), released when it goes away.  src: Fallout 3 twin (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString() { FUN_141b41e60(this); }

    void* data;
};

namespace BSScript {

// The parameter list of a script function.  src: modding community (F4SE ParameterInfo)
class ParameterInfo {
public:
    ~ParameterInfo() { FUN_1427940a0(this); }

    void* data;
    uint64_t unk08;
};

// A callable script function (reference counted).  src: RTTI (BSScript::IFunction)
class IFunction {
public:
    virtual ~IFunction() {}
    virtual void Unk01() = 0;

    volatile long refCount;
};

namespace NF_util {

// The base of the engine's native script functions: names, return type, parameters, flags and a doc string.  src: RTTI (BSScript::NF_util::NativeFunctionBase), modding community (F4SE NativeFunctionBase)
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
    virtual void Unk01();

    BSFixedString name;
    BSFixedString objectName;
    BSFixedString stateName;
    uint64_t returnType;
    ParameterInfo params;
    bool isStatic;
    uint8_t unk41;
    bool isLatent;
    uint8_t pad43;
    uint32_t unk44;
    BSFixedString docString;
};

// Releases the function's strings and parameter list.  src: modding community (F4SE 0.6.23, NativeFunction::Impl_dtor)
NativeFunctionBase::~NativeFunctionBase()
{
}

}
}
}   // namespace f4m_14270dc70

// @f4 0x14270dd00
namespace f4m_14270dd00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307b7c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14270dd00(void** self, uint32_t flags) {
    *self = DAT_14307b7c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14270dd00

// @f4 0x14270dd50
namespace f4m_14270dd50 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
};

extern int DAT_1438cce00;
extern unsigned char DAT_14307b7c8[];
extern unsigned char DAT_14307b878[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_1427940a0(void*);

void* FUN_14270dd50(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14307b878;
    FUN_141b41e60(&apArg1->m48);
    FUN_1427940a0(&apArg1->m30);
    FUN_141b41e60(&apArg1->m20);
    FUN_141b41e60(&apArg1->m18);
    FUN_141b41e60(&apArg1->m10);
    apArg1->m0 = DAT_14307b7c8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14270dd50

// @f4 0x14270de00
namespace f4m_14270de00 {
struct Element_14270de00
{
    uint64_t unk00;     
    uint64_t value;     
};

struct Container_14270de00
{
    Element_14270de00* elements;   
    uint16_t count;                
};

union InitData_14270de00
{
    uint64_t qword;    
    uint32_t dword;    
};

extern Element_14270de00 DAT_14671e6e8;
extern uint32_t DAT_14671e6f8;
extern InitData_14270de00 DAT_14671e6f0;
extern uint8_t DAT_142c074e0;

void FUN_141b41ca0(Element_14270de00* element);
void FUN_141b41ed0(void* context, Element_14270de00* element);
void FUN_142936bcc(void* data);

uint64_t FUN_14270de00(Container_14270de00* container, uint32_t index, void* context, uint64_t* out)
{
    Element_14270de00* element;
    if (index < container->count)
    {
        element = &container->elements[index];
    }
    else
    {
        element = &DAT_14671e6e8;
        if ((DAT_14671e6f8 & 1) == 0)
        {
            DAT_14671e6f8 |= 1;
            FUN_141b41ca0(element);
            DAT_14671e6f0.qword = 0;
            DAT_14671e6f0.dword = 0;
            FUN_142936bcc(&DAT_142c074e0);
        }
    }
    FUN_141b41ed0(context, element);
    uint64_t result = element->value;
    *out = result;
    return result;
}
}   // namespace f4m_14270de00

// @f4 0x14270deb0
namespace f4m_14270deb0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" TargetStruct* FUN_14270deb0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_14270deb0

// @f4 0x14270ded0
namespace f4m_14270ded0 {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};
}

// Stand-in: only the virtual read slot is used here.
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    T& operator[](unsigned int auiIndex) { return ((T*)this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned int PageCount>
class BSTObjectArena
{
public:
    T* Allocate() { return new (Reserve()) T; }

private:
    void* Reserve();
};

namespace BSScript
{
namespace Internal
{

enum StringIndexSize
{
    SIS_SMALL = 0,
    SIS_LARGE = 1,
    SIS_NONE = 2
};

class ReadableStringTable
{
public:
    class StringEntry
    {
    public:
        const char* pOriginalData;
        BSFixedString ConvertedString;
    };

    class StringTableScrapPage
    {
    public:
        StringTableScrapPage() { pEnd = (const char*)&pCurr; pCurr = Buffer; }
        bool ReadStringIntoBuffer(const BSStorage& aInput, unsigned int auiLength, StringEntry& arEntry);

        char Buffer[0x1000];
        char* pCurr;
        const char* pEnd;
    };

    void Clear();
    bool Init(const BSStorage& aInput, StringIndexSize aIndexSize);

private:
    BSTObjectArena<StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>& GetScrapPageArena();
    BSScrapArray<StringEntry>& GetEntryArray();

    void* spScrapPages;
    void* spEntries;
    StringIndexSize IndexSize;
};

}
}

extern const char DAT_14307bac7[];
extern const char DAT_142c4bb83[];
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;

void FUN_141b41d40(BSFixedString* apString, const char* apText);
void FUN_141b41ed0(BSFixedString* apDest, const BSFixedString* apSource);
int FUN_142936bcc(void (*apFunc)());
void FUN_142b57d10();

using namespace BSScript::Internal;

// src: PC_PDB_2019 0x14270ded0
bool ReadableStringTable::Init(const BSStorage& aInput, StringIndexSize aIndexSize)
{
    Clear();

    IndexSize = aIndexSize;
    unsigned int count = 0;
    bool success = true;
    bool ok = true;
    unsigned short stringLength;

    switch (aIndexSize)
    {
    case SIS_SMALL:
        {
            int result = aInput.Read(sizeof(unsigned short), &stringLength);
            unsigned short count16 = 0;
            if (result == 0)
                count16 = stringLength;
            count = count16;
            ok = result == 0;
        }
        break;
    case SIS_LARGE:
        {
            unsigned int storedCount;
            int result = aInput.Read(sizeof(unsigned int), &storedCount);
            if (result == 0)
                count = storedCount;
            ok = result == 0;
        }
        break;
    default:
        break;
    }
    success = ok;

    if (count == 0)
        return success;

    BSScrapArray<StringEntry>& entries = GetEntryArray();
    BSTObjectArena<StringTableScrapPage, BSTObjectArenaScrapAlloc, 1>& arena = GetScrapPageArena();
    entries.SetSize(count);

    unsigned int index = 0;
    StringTableScrapPage* page = arena.Allocate();

    do
    {
        if (aInput.Read(2, &stringLength) == 0)
        {
            struct StringLength
            {
                unsigned short length;
                size_t StorageSize() const { return size_t(length) + 1; } // Include the terminator.
            };
            const StringLength text = { stringLength };
            if (text.length != 0)
            {
                if (&page->pCurr[text.StorageSize()] > page->pEnd)
                    page = arena.Allocate();
                success = page->ReadStringIntoBuffer(aInput, text.length, entries[index]);
            }
            else
            {
                StringEntry& entry = entries[index];
                entry.pOriginalData = DAT_14307bac7;
                if ((DAT_1458d4178 & 1) == 0)
                {
                    DAT_1458d4178 |= 1;
                    FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
                    FUN_142936bcc(FUN_142b57d10);
                }
                FUN_141b41ed0(&entry.ConvertedString, &DAT_1458d4170);
            }
        }
        if (!success)
            break;
        ++index;
    } while (index < count);

    return success;
}
}   // namespace f4m_14270ded0
