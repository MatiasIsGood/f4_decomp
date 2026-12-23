// src/f4staging/f4blk_140600000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x14060d070
namespace f4m_14060d070 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_14060fbe0(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_14060d070(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_14060fbe0(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14060d070

// @f4 0x14060d140
namespace f4m_14060d140 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_14060fbf0(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_14060d140(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_14060fbf0(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14060d140

// @f4 0x14060d360
namespace f4m_14060d360 {
class TESForm;
class TESRace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESRace, 17>::~ConcreteFormFactory()
{
    FUN_140151c30(17);
    FUN_140151af0(this);
}
}   // namespace f4m_14060d360

// @f4 0x14060d420
namespace f4m_14060d420 {
struct Allocator_14060d420
{
    void* unk00;                     
    void* data;                      
    uint32_t capacity;               
    uint32_t unk14;                  
};

struct Base_14060d420
{
    uint32_t size;                   
};

struct Object_14060d420
{
    Allocator_14060d420 allocator;   
    Base_14060d420 base;             
};

struct String_14060d420
{
    void* unk00;                     
};

struct Owner_14060d420
{
    Object_14060d420 first;           
    Object_14060d420 second;          
    String_14060d420 string;         
    uint64_t unk48;                  
};

void FUN_1400390c0(void* field);
void FUN_141b41e60(String_14060d420* str);
void FUN_141b114b0(Object_14060d420* array);
void FUN_141b10fc0(Base_14060d420* base);

static inline void ClearArray_14060d420(Object_14060d420* array)
{
    if (array->allocator.data)
    {
        FUN_141b114b0(array);
        array->base.size = 0;
    }
}

void FUN_14060d420(Owner_14060d420* owner)
{
    FUN_1400390c0(&owner->unk48);
    FUN_141b41e60(&owner->string);
    ClearArray_14060d420(&owner->second);
    FUN_141b10fc0(&owner->second.base);
    ClearArray_14060d420(&owner->first);
    FUN_141b10fc0(&owner->first.base);
}
}   // namespace f4m_14060d420

// @f4 0x14060d490
namespace f4m_14060d490 {
struct FixedString14060d490 {
    const char* data;
};
// BSFixedString destructor.
void FUN_141b427e0(FixedString14060d490* string);
// Destructor of the member at +8.
void FUN_141b41e60(void* member);

// A named entry: the name, then its data.
struct NamedEntry14060d490 {
    FixedString14060d490 name;  // 00
    char data[8];               // 08

    void FUN_14060d490();
};

// Destructor: destroy the data, then the name.
void NamedEntry14060d490::FUN_14060d490()
{
    FUN_141b41e60(data);
    FUN_141b427e0(&name);
}
}   // namespace f4m_14060d490

// @f4 0x14060d690
namespace f4m_14060d690 {
// src: RTTI
class BGSDebris : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSDebris.
BGSDebris* FUN_14060d690(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSDebris*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14060d690

// @f4 0x14060d6c0
namespace f4m_14060d6c0 {
// src: RTTI
class BGSMovementType : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMovementType.
BGSMovementType* FUN_14060d6c0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSMovementType*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14060d6c0

// @f4 0x14060d6f0
namespace f4m_14060d6f0 {
// src: RTTI
class TESRace : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESRace.
TESRace* FUN_14060d6f0(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESRace*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14060d6f0

// @f4 0x14060d730
namespace f4m_14060d730 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*, void*);

int FUN_14060d730(void* apArg1, void* apArg2, void* apArg3)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00, apArg3);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    return 1;
}
}   // namespace f4m_14060d730

// @f4 0x14060d780
namespace f4m_14060d780 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*, void*);

int FUN_14060d780(void* apArg1, void* apArg2, void* apArg3)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00, apArg3);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    return 1;
}
}   // namespace f4m_14060d780

// @f4 0x14060d7d4
namespace f4m_14060d7d4 {
struct TESRacePrimaryBase_14060d7d4 {
    virtual ~TESRacePrimaryBase_14060d7d4();
    char pad[0x18];
};

struct TESRaceSecondaryBase_14060d7d4 {
    virtual ~TESRaceSecondaryBase_14060d7d4();
};

class TESRace : public TESRacePrimaryBase_14060d7d4, public TESRaceSecondaryBase_14060d7d4 {
public:
    // src: RTTI 0x14060d7d4
    virtual ~TESRace();
};


template <class T>
void InstantiateVtable_14060d7d4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14060d7d4<TESRace>();
}   // namespace f4m_14060d7d4

// @f4 0x14060d7e0
namespace f4m_14060d7e0 {
// src: RTTI, TESRace base classes in vtable order
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString fullName;
};

class TESDescription : public BaseFormComponent
{
};

// src: reasoned layout of the components preceding TESDescription
class RaceFormWithName : public TESForm
{
public:
    TESFullName name;
};

class TESRace : public RaceFormWithName, public TESDescription
{
public:
    virtual ~TESRace();
};

// src: RTTI, TESRace slot zero through TESDescription
TESRace::~TESRace()
{
}
}   // namespace f4m_14060d7e0

// @f4 0x14060d7ec
namespace f4m_14060d7ec {
struct TESRacePrimaryBase_14060d7ec {
    virtual ~TESRacePrimaryBase_14060d7ec();
    char pad[0x40];
};

struct TESRaceSecondaryBase_14060d7ec {
    virtual ~TESRaceSecondaryBase_14060d7ec();
};

class TESRace : public TESRacePrimaryBase_14060d7ec, public TESRaceSecondaryBase_14060d7ec {
public:
    // src: RTTI 0x14060d7ec
    virtual ~TESRace();
};

template <class T>
void InstantiateVtable_14060d7ec() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14060d7ec<TESRace>();
}   // namespace f4m_14060d7ec

// @f4 0x14060d7f8
namespace f4m_14060d7f8 {
struct TESRacePrimaryBase_14060d7f8 {
    virtual ~TESRacePrimaryBase_14060d7f8();
    char pad[0x50];
};

struct TESRaceSecondaryBase_14060d7f8 {
    virtual ~TESRaceSecondaryBase_14060d7f8();
};

class TESRace : public TESRacePrimaryBase_14060d7f8, public TESRaceSecondaryBase_14060d7f8 {
public:
    // src: RTTI 0x14060d7f8
    virtual ~TESRace();
};


template <class T>
void InstantiateVtable_14060d7f8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14060d7f8<TESRace>();
}   // namespace f4m_14060d7f8

// @f4 0x14060d804
namespace f4m_14060d804 {
struct TESRacePrimaryBase_14060d804 {
    virtual ~TESRacePrimaryBase_14060d804();
    char pad[0x60];
};

struct TESRaceSecondaryBase_14060d804 {
    virtual ~TESRaceSecondaryBase_14060d804();
};

class TESRace : public TESRacePrimaryBase_14060d804, public TESRaceSecondaryBase_14060d804 {
public:
    // src: RTTI 0x14060d804
    virtual ~TESRace();
};


template <class T>
void InstantiateVtable_14060d804() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14060d804<TESRace>();
}   // namespace f4m_14060d804

// @f4 0x14060d810
namespace f4m_14060d810 {
struct TESRacePrimaryBase_14060d810 {
    virtual ~TESRacePrimaryBase_14060d810();
    char pad[0x70];
};

struct TESRaceSecondaryBase_14060d810 {
    virtual ~TESRaceSecondaryBase_14060d810();
};

class TESRace : public TESRacePrimaryBase_14060d810, public TESRaceSecondaryBase_14060d810 {
public:
    // src: RTTI 0x14060d810
    virtual ~TESRace();
};


template <class T>
void InstantiateVtable_14060d810() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14060d810<TESRace>();
}   // namespace f4m_14060d810

// @f4 0x14060d850
namespace f4m_14060d850 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_14060d850(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060d850

// @f4 0x14060d8d0
namespace f4m_14060d8d0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_14060d8d0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060d8d0

// @f4 0x14060d950
namespace f4m_14060d950 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_14060d950(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060d950

// @f4 0x14060d9d0
namespace f4m_14060d9d0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_14060d9d0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060d9d0

// @f4 0x14060da50
namespace f4m_14060da50 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_14060da50(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060da50

// @f4 0x14060dad0
namespace f4m_14060dad0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14060dad0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14060dad0

// @f4 0x14060db20
namespace f4m_14060db20 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_14060db20(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060db20

// @f4 0x14060db70
namespace f4m_14060db70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14060db70(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14060db70

// @f4 0x14060dbd0
namespace f4m_14060dbd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14060dbd0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14060dbd0

// @f4 0x14060dc30
namespace f4m_14060dc30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14060dc30(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14060dc30

// @f4 0x14060dc90
namespace f4m_14060dc90 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member4
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4 k4;
};
void FUN_1416afed0(void* apThis);

Object* FUN_14060dc90(Object* apThis, unsigned int auiFlags)
{
	FUN_1416afed0(&apThis->k4);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_14060dc90

// @f4 0x14060dcf0
namespace f4m_14060dcf0 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cbc6b8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESRace; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESRace(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbc6b8;
    FUN_140151c30(17);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14060dcf0

// @f4 0x14060dd60
namespace f4m_14060dd60 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142cbc6b8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESRace; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESRace(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbc6b8;
    FUN_140151c30(17);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14060dd60

// @f4 0x14060ddd0
namespace f4m_14060ddd0 {
class BGSBehaviorGraphModel;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_14015fd60(BGSBehaviorGraphModel* model);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

class BGSBehaviorGraphModel
{
public:
    // Releases the base-class state and, when the delete flag is set, the object's memory. Returns this.
    BGSBehaviorGraphModel* FUN_14060ddd0(uint32_t deleteFlags);
};

BGSBehaviorGraphModel* BGSBehaviorGraphModel::FUN_14060ddd0(uint32_t deleteFlags)
{
    FUN_14015fd60(this);
    if (deleteFlags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace f4m_14060ddd0

// @f4 0x14060de30
namespace f4m_14060de30 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14015fd60(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14060de30(void* object, uint32_t flags)
{
    FUN_14015fd60(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060de30

// @f4 0x14060de90
namespace f4m_14060de90 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140607b20(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14060de90(void* object, uint32_t flags)
{
    FUN_140607b20(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060de90

// @f4 0x14060def0
namespace f4m_14060def0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14060def0(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_14060def0

// @f4 0x14060df50
namespace f4m_14060df50 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140607030(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14060df50(void* object, uint32_t flags)
{
    FUN_140607030(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14060df50

// @f4 0x14060dfb0
namespace f4m_14060dfb0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

struct RecordArray;
void FUN_1402a5be0(RecordArray* array);

RecordArray* FUN_14060dfb0(RecordArray* array, uint32_t deleteFlags)
{
    FUN_1402a5be0(array);
    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, array, false);
    }
    return array;
}
}   // namespace f4m_14060dfb0
