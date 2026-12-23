// src/f4staging/f4blk_140320000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14032d120
namespace f4m_14032d120 {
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

extern ScatterEntry* FUN_14032c4f0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14032d120(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_14032c4f0(table, entries);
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
}   // namespace f4m_14032d120

// @f4 0x14032d270
namespace f4m_14032d270 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14032d270
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14032a8c0(HashMap_14032d270* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14032c870(HashMap_14032d270* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14032d270(HashMap_14032d270* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14032a8c0(map, map->entries, hash, key, value, &existed))
    {
        FUN_14032c870(map);
    }
}
}   // namespace f4m_14032d270

// @f4 0x14032d300
namespace f4m_14032d300 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14032d300
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14032aa30(HashMap_14032d300* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14032c980(HashMap_14032d300* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14032d300(HashMap_14032d300* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14032aa30(map, map->entries, hash, key, value, &existed))
    {
        FUN_14032c980(map);
    }
}
}   // namespace f4m_14032d300

// @f4 0x14032d390
namespace f4m_14032d390 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14032d390
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14032aba0(HashMap_14032d390* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14032ca90(HashMap_14032d390* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14032d390(HashMap_14032d390* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_14032aba0(map, map->entries, hash, key, value, &existed))
    {
        FUN_14032ca90(map);
    }
}
}   // namespace f4m_14032d390

// @f4 0x14032d4d0
namespace f4m_14032d4d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x12];
    unsigned char m1a; // +0x1a
    uint8_t pad1b[0x5];
    void* m20; // +0x20
    uint8_t pad28[0x38];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    unsigned char m68; // +0x68
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142c7ade8[];
extern unsigned char DAT_142c7b048[];
extern unsigned char DAT_1458d4170[];
void* FUN_140052c50(void*);
void* FUN_140151e30(void*);
void* FUN_141b41ca0(void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_14032d4d0(Object* apArg1)
{
    FUN_140151e30(apArg1);
    FUN_140052c50(&apArg1->m20);
    apArg1->m0 = DAT_142c7ade8;
    apArg1->m20 = DAT_142c7b048;
    FUN_141b41ca0(&apArg1->m60);
    FUN_141b41ca0(&apArg1->m68);
    apArg1->m1a = 0x56;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(&apArg1->m68, DAT_1458d4170);
    return apArg1;
}
}   // namespace f4m_14032d4d0

// @f4 0x14032d570
namespace f4m_14032d570 {
uint64_t FUN_140152220();
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_140052c90(uint64_t);
uint64_t FUN_140152030(uint64_t);

extern unsigned char DAT_142c7ade8[];
extern unsigned char DAT_142c7b048[];

uint64_t FUN_14032d570(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7ade8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142c7b048);
    FUN_140152220();
    FUN_141b41e60(arg1 + 0x68);
    FUN_141b41e60(arg1 + 0x60);
    FUN_140052c90(arg1 + 0x20);
    return FUN_140152030(arg1);
}
}   // namespace f4m_14032d570

// @f4 0x14032d900
namespace f4m_14032d900 {
// Initializes the animated object's form once: when it is not yet initialized, FUN_140153d70 is called with true.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm), members after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    bool IsInitialized() const { return (formFlags & (1u << 3)) != 0; }   // src: CommonLibF4 TESForms.h
    void FUN_140153d70(bool value);

    void* sourceFiles;      // 08 (TESFileContainer)
    uint32_t formFlags;     // 10
    uint32_t formID;        // 14
};

// src: RTTI (TESObjectANIO; TESForm first)
class TESObjectANIO : public TESForm
{
public:
    void InitItemImpl();   // src: CommonLibF4 TESForms.h (TESForm slot 16; vtable from the f4decomp symbol map)
};

void TESObjectANIO::InitItemImpl()
{
    if (!IsInitialized())
        FUN_140153d70(true);
}
}   // namespace f4m_14032d900

// @f4 0x14032d9c0
namespace f4m_14032d9c0 {
class TESForm;
class TESObjectANIO;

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
ConcreteFormFactory<TESObjectANIO, 86>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(86, this);
}
}   // namespace f4m_14032d9c0

// @f4 0x14032da30
namespace f4m_14032da30 {
class TESForm;
class TESObjectANIO;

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
ConcreteFormFactory<TESObjectANIO, 86>::~ConcreteFormFactory()
{
    FUN_140151c30(86);
    FUN_140151af0(this);
}
}   // namespace f4m_14032da30

// @f4 0x14032daa0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14032daa0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectANIO;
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

ConcreteFormFactory<TESObjectANIO, 86>* FUN_14032daa0(ConcreteFormFactory<TESObjectANIO, 86>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectANIO, 86>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14032daa0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14032db10
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14032db10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectANIO;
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

ConcreteFormFactory<TESObjectANIO, 86>* FUN_14032db10(ConcreteFormFactory<TESObjectANIO, 86>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectANIO, 86>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14032db10
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14032db80
namespace f4m_14032db80 {
struct MemoryManager;
struct StringEntry;
struct MaterialSwap;
class TESObjectANIO;

struct ModelComponent
{
    const void* dispatchTable;
    StringEntry* meshPath;
    void* textureData;
    void* modelData;
    void* textureSwaps;
    uint32_t textureSwapCount;
    uint32_t modelFlags;
    MaterialSwap* materialSwap;
    void* modelCache;
};

extern const void* DAT_142c7b048;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140152220(TESObjectANIO* object);
void FUN_141b41e60(StringEntry** string);
void FUN_140052c90(ModelComponent* model);
void FUN_140152030(TESObjectANIO* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

class TESObjectANIO
{
public:
    virtual ~TESObjectANIO()
    {
        model.dispatchTable = &DAT_142c7b048;
        FUN_140152220(this);
        FUN_141b41e60(&animationName);
        FUN_141b41e60(&attachmentName);
        FUN_140052c90(&model);
        FUN_140152030(this);
    }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formState;
    ModelComponent model;
    StringEntry* attachmentName;
    StringEntry* animationName;
};

TESObjectANIO* FUN_14032db80(TESObjectANIO* object, uint32_t flags)
{
    object->TESObjectANIO::~TESObjectANIO();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14032db80

// @f4 0x14032dc20
namespace f4m_14032dc20 {
class MemoryManager;
class TESObjectANIO;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectANIO* FUN_14032d4d0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectANIO, static_cast<ENUM_FORM_ID>(86)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectANIO* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectANIO* ConcreteFormFactory<TESObjectANIO, static_cast<ENUM_FORM_ID>(86)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x70;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14032d4d0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14032dc20

// @f4 0x14032dc70
namespace f4m_14032dc70 {
extern const char DAT_142c4bb83[]; // the shared empty string ""

// src: modding community (BSFixedString-style string holder)
const char* FUN_141b41fe0(void* str);

// src: RTTI
class TESObjectANIO
{
public:
    const char* FUN_14032dc70();

    uint8_t unk00[0x60];
    uint8_t animFile[0x10]; // 0x60
};

// Virtual slot 58: the animation file name, or "" when none is set.
const char* TESObjectANIO::FUN_14032dc70()
{
    if (FUN_141b41fe0(animFile))
    {
        return FUN_141b41fe0(animFile);
    }
    return DAT_142c4bb83;
}
}   // namespace f4m_14032dc70

// @f4 0x14032dcb0
namespace f4m_14032dcb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

int FUN_141b42170(void*);

void FUN_14032dcb0(Object* apArg1)
{
    FUN_141b42170(&apArg1->m60);
}
}   // namespace f4m_14032dcb0

// @f4 0x14032dcc0
namespace f4m_14032dcc0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectANIO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectANIOFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x56);
}
}   // namespace f4m_14032dcc0

// @f4 0x14032dcd0
namespace f4m_14032dcd0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14032dcd0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14032dcd0

// @f4 0x14032dce0
namespace f4m_14032dce0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectANIO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectANIOFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_14032dce0

// @f4 0x14032dcf0
namespace f4m_14032dcf0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14032dcf0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14032dcf0

// @f4 0x14032dd00
namespace f4m_14032dd00 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectANIO factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_14032dd00(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(28);
}
}   // namespace f4m_14032dd00

// @f4 0x14032dd10
namespace f4m_14032dd10 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14032dd10(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14032dd10

// @f4 0x14032dd30
namespace f4m_14032dd30 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_14032dd30(void **item);
};

bool HolderStub::FUN_14032dd30(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_14032dd30

// @f4 0x14032dd70
namespace f4m_14032dd70 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14032dd70(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14032dd70

// @f4 0x14032dd80
namespace f4m_14032dd80 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14032dd80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14032dd80

// @f4 0x14032ddd0
namespace f4m_14032ddd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14032ddd0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14032ddd0

// @f4 0x14032de20
namespace f4m_14032de20 {
class BGSTextureSet;
class BGSListForm;
class BGSFootstepSet;
class BGSArtObject;
class TESRace;

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* base);

class TESObject {
public:
    TESObject();
    virtual void InitializeData();

    uint64_t formFlags;
    uint64_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t pad1b;
    uint32_t pad1c;
};

class TESRaceForm {
public:
    TESRaceForm();
    virtual void ClearRace();

    TESRace* formRace;
};

class BGSBipedObjectForm {
public:
    BGSBipedObjectForm();
    virtual void ClearBiped();

    uint64_t bipedObjectData;
};

struct OBJ_ARMA {
    OBJ_ARMA()
        : malePriority(0)
        , femalePriority(0)
        , weightSliderMale(0)
        , weightSliderFemale(0)
        , unknown04(0)
        , detectionSoundValue(0)
        , pad06(0)
        , weaponAdjust(0.0f)
    {
    }

    int8_t malePriority;
    int8_t femalePriority;
    uint8_t weightSliderMale;
    uint8_t weightSliderFemale;
    uint8_t unknown04;
    uint8_t detectionSoundValue;
    uint8_t pad06;
    uint8_t pad07;
    float weaponAdjust;
    uint32_t pad0c;
};

class BGSModelMaterialSwap {
public:
    BGSModelMaterialSwap();

    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
};

class TESObjectARMA : public TESObject, public TESRaceForm, public BGSBipedObjectForm {
public:
    TESObjectARMA();
    virtual void InitializeData();

    OBJ_ARMA data;
    BGSModelMaterialSwap bipedModel[2];
    BGSModelMaterialSwap bipedModelFacebones[2];
    BGSModelMaterialSwap bipedModel1stPerson[2];
    BGSTextureSet* pSkinTexturesA[2];
    BGSListForm* pSkinTextureSwapListsA[2];
    BSTArrayHeapAllocator additionalRacesAlloc;
    BSTArrayBase additionalRacesBase;
    BGSFootstepSet* pFootstepSet;
    BGSArtObject* pArtObject;
    void* pScaleModifiers[2];
};

// src: PC_PDB_2019 0x14032de20
TESObjectARMA::TESObjectARMA()
{
    FUN_141b10fd0(&additionalRacesAlloc);
    FUN_141b10d00(&additionalRacesBase);
    formType = 0x69;
    InitializeData();
}
}   // namespace f4m_14032de20
