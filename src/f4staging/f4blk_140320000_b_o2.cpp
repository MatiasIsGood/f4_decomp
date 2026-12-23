// src/f4staging/f4blk_140320000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "IKeywordFormBase.h"

// @f4 0x14032b160
namespace f4m_14032b160 {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void FUN_141b42770(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* FUN_14032b160(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    FUN_141b42770((unsigned char*)self + 8, other);
    return self;
}
}   // namespace f4m_14032b160

// @f4 0x14032b1d0
namespace f4m_14032b1d0 {
struct Arg2;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned __int64 u10;
};

void FUN_141b42770(void*, unsigned __int64);

Object* FUN_14032b1d0(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	apThis->u0 = apArg2->u0;
	FUN_141b42770(&apThis->k8, auiArg3);
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace f4m_14032b1d0

// @f4 0x14032b2d0
namespace f4m_14032b2d0 {
class TESForm;
class TESObjectACTI;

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
ConcreteFormFactory<TESObjectACTI, 27>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(27, this);
}
}   // namespace f4m_14032b2d0

// @f4 0x14032b470
namespace f4m_14032b470 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14032c6d0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14032b470(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14032c6d0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14032b470

// @f4 0x14032b530
namespace f4m_14032b530 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14032c6e0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14032b530(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14032c6e0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14032b530

// @f4 0x14032b5f0
namespace f4m_14032b5f0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14032c6f0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14032b5f0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14032c6f0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14032b5f0

// @f4 0x14032b6b0
namespace f4m_14032b6b0 {
struct PoolEntry2;
struct PoolTable2;

void FUN_14032c700(void*, void*);
void FUN_141b427e0(void*);
void FUN_141b0f2e0(uint64_t*, void*, int);
void FUN_141b0f450(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void FUN_14032b6b0(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    FUN_14032c700(entry, &entry->unk08);
                    entry->unk10 = 0;
                    FUN_141b427e0(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace f4m_14032b6b0

// @f4 0x14032b870
namespace f4m_14032b870 {
class TESForm;
class TESObjectACTI;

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
ConcreteFormFactory<TESObjectACTI, 27>::~ConcreteFormFactory()
{
    FUN_140151c30(27);
    FUN_140151af0(this);
}
}   // namespace f4m_14032b870

// @f4 0x14032b8a0
namespace f4m_14032b8a0 {
uint64_t FUN_140151c30(uint8_t);
uint64_t FUN_140151af0(uint64_t);

extern unsigned char DAT_142c7acd8[];

uint64_t FUN_14032b8a0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7acd8);
    FUN_140151c30(0x1b);
    return FUN_140151af0(arg1);
}
}   // namespace f4m_14032b8a0

// @f4 0x14032b920
namespace f4m_14032b920 {
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436d1368[];
extern unsigned char DAT_1436cb140[];

uint64_t FUN_14032b920(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = FUN_140152c90(value1);
    const uint64_t callResult2 = FUN_142936c62(callResult1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d1368), 0);
    return callResult2;
}
}   // namespace f4m_14032b920

// @f4 0x14032b950
namespace f4m_14032b950 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*, void*);

int FUN_14032b950(void* apArg1, void* apArg2, void* apArg3)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00, apArg3);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    return 1;
}
}   // namespace f4m_14032b950

// @f4 0x14032b9a0
namespace f4m_14032b9a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14072aa20(void*, void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_14032b9a0(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_14072aa20(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_14032b9a0

// @f4 0x14032ba14
namespace f4m_14032ba14 {
struct TESObjectACTIPrimaryBase_14032ba14 {
    virtual ~TESObjectACTIPrimaryBase_14032ba14();
    char pad[0xf8];
};

struct TESObjectACTISecondaryBase_14032ba14 {
    virtual ~TESObjectACTISecondaryBase_14032ba14();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase_14032ba14, public TESObjectACTISecondaryBase_14032ba14 {
public:
    // src: RTTI 0x14032ba14
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable_14032ba14() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14032ba14<TESObjectACTI>();
}   // namespace f4m_14032ba14

// @f4 0x14032ba20
namespace f4m_14032ba20 {
// src: RTTI TESObjectACTI component names, modding community form layouts
namespace BGSMod { namespace Template { class Item; } }
class BGSKeyword;
class BGSLocationRefType;
class BGSMaterialSwap;

struct ActivatorComponents : TESForm
{
    // Bound object
    short boundMin[3];
    short boundMax[3];
    BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator> templateItems;
    BaseFormComponent previewTransform;
    TESForm* transform;
    BaseFormComponent soundTag;
    BSFixedString soundTagName;

    // Name and model
    BaseFormComponent fullNameComponent;
    BSFixedString fullName;
    BaseFormComponent modelComponent;
    BSFixedString model;
    void* textures;
    void* materials;
    void* addons;
    unsigned int textureCount;
    unsigned short materialCount;
    unsigned short addonCount;
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;

    BaseFormComponent destructible;
    void* destructibleData;
    BaseFormComponent openClose;
    BaseFormComponent keywordForm;
    IKeywordFormBase keywordInterface;
    BGSKeyword** keywords;
    unsigned int keywordCount;
    BaseFormComponent propertySheet;
    void* properties;
    BaseFormComponent forcedLocRefType;
    BGSLocationRefType* locationRefType;
};

class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    TESForm* terminal;
};

// src: RTTI TESObjectACTI, secondary deleting destructor
class TESObjectACTI : public ActivatorComponents, public BGSNativeTerminalForm
{
public:
    TESObjectACTI();
    virtual ~TESObjectACTI();
};

static_assert(sizeof(ActivatorComponents) == 0x110, "Native terminal base offset");

TESObjectACTI::TESObjectACTI()
{}
}   // namespace f4m_14032ba20

// @f4 0x14032ba44
namespace f4m_14032ba44 {
struct TESObjectACTIPrimaryBase_14032ba44 {
    virtual ~TESObjectACTIPrimaryBase_14032ba44();
    char pad[0xb0];
};

struct TESObjectACTISecondaryBase_14032ba44 {
    virtual ~TESObjectACTISecondaryBase_14032ba44();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase_14032ba44, public TESObjectACTISecondaryBase_14032ba44 {
public:
    // src: RTTI 0x14032ba44
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable_14032ba44() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14032ba44<TESObjectACTI>();
}   // namespace f4m_14032ba44

// @f4 0x14032ba50
namespace f4m_14032ba50 {
struct TESObjectACTIPrimaryBase_14032ba50 {
    virtual ~TESObjectACTIPrimaryBase_14032ba50();
    char pad[0xc0];
};

struct TESObjectACTISecondaryBase_14032ba50 {
    virtual ~TESObjectACTISecondaryBase_14032ba50();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase_14032ba50, public TESObjectACTISecondaryBase_14032ba50 {
public:
    // src: RTTI 0x14032ba50
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable_14032ba50() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14032ba50<TESObjectACTI>();
}   // namespace f4m_14032ba50

// @f4 0x14032ba5c
namespace f4m_14032ba5c {
struct TESObjectACTIPrimaryBase_14032ba5c {
    virtual ~TESObjectACTIPrimaryBase_14032ba5c();
    char pad[0xc8];
};

struct TESObjectACTISecondaryBase_14032ba5c {
    virtual ~TESObjectACTISecondaryBase_14032ba5c();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase_14032ba5c, public TESObjectACTISecondaryBase_14032ba5c {
public:
    // src: RTTI 0x14032ba5c
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable_14032ba5c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14032ba5c<TESObjectACTI>();
}   // namespace f4m_14032ba5c

// @f4 0x14032ba68
namespace f4m_14032ba68 {
struct TESObjectACTIPrimaryBase_14032ba68 {
    virtual ~TESObjectACTIPrimaryBase_14032ba68();
    char pad[0xd0];
};

struct TESObjectACTISecondaryBase_14032ba68 {
    virtual ~TESObjectACTISecondaryBase_14032ba68();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase_14032ba68, public TESObjectACTISecondaryBase_14032ba68 {
public:
    // src: RTTI 0x14032ba68
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable_14032ba68() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14032ba68<TESObjectACTI>();
}   // namespace f4m_14032ba68

// @f4 0x14032ba74
namespace f4m_14032ba74 {
struct TESObjectACTIPrimaryBase_14032ba74 {
    virtual ~TESObjectACTIPrimaryBase_14032ba74();
    char pad[0xe8];
};

struct TESObjectACTISecondaryBase_14032ba74 {
    virtual ~TESObjectACTISecondaryBase_14032ba74();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase_14032ba74, public TESObjectACTISecondaryBase_14032ba74 {
public:
    // src: RTTI 0x14032ba74
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable_14032ba74() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14032ba74<TESObjectACTI>();
}   // namespace f4m_14032ba74

// @f4 0x14032ba80
namespace f4m_14032ba80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ObjectLink
{
    void* vtable;
    void* owner;
    void* target;
};

ObjectLink* FUN_14032ba80(ObjectLink* link, unsigned int flags)
{
    link->target = 0;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, link, false);
    }
    return link;
}
}   // namespace f4m_14032ba80

// @f4 0x14032bad0
namespace f4m_14032bad0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSKeyword*>: one slot of the hash table.
struct UintBGSKeywordEntry {
    uint32_t key;
    void* value;
    UintBGSKeywordEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSKeywordEntry* FUN_14032bad0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSKeywordEntry* UintBGSKeywordEntry::FUN_14032bad0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14032bad0

// @f4 0x14032bb20
namespace f4m_14032bb20 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, TESCondition*>: one slot of the hash table.
struct UintTESConditionEntry {
    uint32_t key;
    void* value;
    UintTESConditionEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintTESConditionEntry* FUN_14032bb20(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintTESConditionEntry* UintTESConditionEntry::FUN_14032bb20(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14032bb20

// @f4 0x14032bb70
namespace f4m_14032bb70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b427e0(void*, int);

void* FUN_14032bb70(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b427e0((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_14032bb70

// @f4 0x14032bbe0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14032bbe0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectACTI;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESObjectACTI, 27>* FUN_14032bbe0(ConcreteFormFactory<TESObjectACTI, 27>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectACTI, 27>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14032bbe0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14032bc50
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14032bc50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectACTI;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<TESObjectACTI, 27>* FUN_14032bc50(ConcreteFormFactory<TESObjectACTI, 27>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectACTI, 27>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14032bc50
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14032bcc0
namespace f4m_14032bcc0 {
struct ManagedObject;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14072aa20(ManagedObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ManagedObject* FUN_14032bcc0(ManagedObject* object, uint32_t flags)
{
    FUN_14072aa20(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14032bcc0

// @f4 0x14032bd20
namespace f4m_14032bd20 {
class TESObjectACTI;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140327cd0(TESObjectACTI*);
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

TESObjectACTI* FUN_14032bd20(TESObjectACTI* activator, uint32_t deleteFlags)
{
    FUN_140327cd0(activator);
    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, activator, false);
    }
    return activator;
}
}   // namespace f4m_14032bd20

// @f4 0x14032bd80
namespace f4m_14032bd80 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, TESObjectACTIDefs::RadioReceiverData*>: one slot of the hash table.
struct UintTESObjectACTIDefs_RadioReceiverDataEntry {
    uint32_t key;
    void* value;
    UintTESObjectACTIDefs_RadioReceiverDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, TESObjectACTIDefs::RadioReceiverData*>>
struct UintTESObjectACTIDefs_RadioReceiverDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14032bd80(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintTESObjectACTIDefs_RadioReceiverDataEntryAllocator::FUN_14032bd80(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintTESObjectACTIDefs_RadioReceiverDataEntry), 0, false);
}
}   // namespace f4m_14032bd80

// @f4 0x14032bdd0
namespace f4m_14032bdd0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, TESCondition*>: one slot of the hash table.
struct UintTESConditionEntry {
    uint32_t key;
    void* value;
    UintTESConditionEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, TESCondition*>>
struct UintTESConditionEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14032bdd0(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintTESConditionEntryAllocator::FUN_14032bdd0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintTESConditionEntry), 0, false);
}
}   // namespace f4m_14032bdd0

// @f4 0x14032be20
namespace f4m_14032be20 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BGSLocalizedString>: one slot of the hash table.
struct UintBGSLocalizedStringEntry {
    uint32_t key;
    void* value;
    UintBGSLocalizedStringEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSLocalizedString>>
struct UintBGSLocalizedStringEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14032be20(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSLocalizedStringEntryAllocator::FUN_14032be20(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBGSLocalizedStringEntry), 0, false);
}
}   // namespace f4m_14032be20

// @f4 0x14032bf10
namespace f4m_14032bf10 {
uint64_t FUN_141b42770(uint64_t, uint64_t);

void FUN_14032bf10(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg3);
        *reinterpret_cast<uint32_t*>(arg1) = value151;
        FUN_141b42770((arg1 + 8), arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    }
}
}   // namespace f4m_14032bf10

// @f4 0x14032bf50
namespace f4m_14032bf50 {
class MemoryManager;
class TESObjectACTI;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectACTI* FUN_140327b50(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectACTI, static_cast<ENUM_FORM_ID>(27)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectACTI* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectACTI* ConcreteFormFactory<TESObjectACTI, static_cast<ENUM_FORM_ID>(27)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x148;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_140327b50(storage);
    }
    return nullptr;
}
}   // namespace f4m_14032bf50

// @f4 0x14032bfa0
namespace f4m_14032bfa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14032bfa0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14032bfa0

// @f4 0x14032bfe0
namespace f4m_14032bfe0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14032bfe0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14032bfe0
