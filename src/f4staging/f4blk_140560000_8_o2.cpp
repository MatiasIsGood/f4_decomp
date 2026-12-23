// src/f4staging/f4blk_140560000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x140568140
namespace f4m_140568140 {
void FUN_140323630();

void FUN_140568140(void)
{
    FUN_140323630();
    return;
}
}   // namespace f4m_140568140

// @f4 0x140568150
namespace f4m_140568150 {
class TESForm;
class BGSIdleMarker;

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
ConcreteFormFactory<BGSIdleMarker, 49>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(49, this);
}
}   // namespace f4m_140568150

// @f4 0x1405681c0
namespace f4m_1405681c0 {
class TESForm;
class BGSIdleMarker;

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
ConcreteFormFactory<BGSIdleMarker, 49>::~ConcreteFormFactory()
{
    FUN_140151c30(49);
    FUN_140151af0(this);
}
}   // namespace f4m_1405681c0

// @f4 0x1405682c0
namespace f4m_1405682c0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSIdleMarker (form type 0x31).
struct BGSIdleMarkerFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb50c8; // ConcreteFormFactory<BGSIdleMarker, 49> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSIdleMarkerFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSIdleMarker, 49, 30, 4> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSIdleMarkerFormFactory* ConcreteObjectFormFactory_BGSIdleMarker_ScalarDeletingDestructor(BGSIdleMarkerFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb50c8;
    FUN_140151c30(0x31);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1405682c0

// @f4 0x140568330
namespace f4m_140568330 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140567ab0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140568330(void* object, uint32_t flags)
{
    FUN_140567ab0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140568330

// @f4 0x1405683a0
namespace f4m_1405683a0 {
class MemoryManager;
class BGSIdleMarker;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSIdleMarker* FUN_140567a00(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSIdleMarker, static_cast<ENUM_FORM_ID>(49)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSIdleMarker* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSIdleMarker* ConcreteFormFactory<BGSIdleMarker, static_cast<ENUM_FORM_ID>(49)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xe8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140567a00(storage);
    }
    return nullptr;
}
}   // namespace f4m_1405683a0

// @f4 0x1405683f0
namespace f4m_1405683f0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSIdleMarker;

const ENUM_FORM_ID kIDLM = static_cast<ENUM_FORM_ID>(0x31);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSIdleMarker, kIDLM>*)
{
    return kIDLM;
}
}   // namespace f4m_1405683f0

// @f4 0x140568400
namespace f4m_140568400 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140568400(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140568400

// @f4 0x140568410
namespace f4m_140568410 {
// src: RTTI .?AVBGSIdleMarker@@; slot 39 of its vtable reads one bit of the marker's flags. Its real name is not known
// yet.
class BGSIdleMarker {
public:
    virtual uint32_t FUN_140568410();  // vtable slot 39

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint8_t flags;  // C0
};

// Returns flag bit 4 of the marker as 0 or 1.
uint32_t BGSIdleMarker::FUN_140568410()
{
    return (flags >> 4) & 1;
}
}   // namespace f4m_140568410

// @f4 0x140568420
namespace f4m_140568420 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned char u8;
};



unsigned int FUN_140568420(Object* apThis)
{

	return (apThis->u8 >> 4) & 1;
}
}   // namespace f4m_140568420

// @f4 0x140568430
namespace f4m_140568430 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSIdleMarker;

const OBJECT_CATEGORY_TYPE kBGSIdleMarkerObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(4);
typedef ConcreteObjectFormFactory<
    BGSIdleMarker, static_cast<ENUM_FORM_ID>(0x31),
    static_cast<OBJECT_TYPE>(30), kBGSIdleMarkerObjectCategory> BGSIdleMarkerObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSIdleMarkerObjectFactory*)
{
    return kBGSIdleMarkerObjectCategory;
}
}   // namespace f4m_140568430

// @f4 0x140568440
namespace f4m_140568440 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140568440(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140568440

// @f4 0x140568450
namespace f4m_140568450 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSIdleMarker;

const OBJECT_TYPE kBGSIdleMarkerObjectType = static_cast<OBJECT_TYPE>(30);
typedef ConcreteObjectFormFactory<
    BGSIdleMarker, static_cast<ENUM_FORM_ID>(0x31),
    kBGSIdleMarkerObjectType, static_cast<OBJECT_CATEGORY_TYPE>(4)> BGSIdleMarkerObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSIdleMarkerObjectFactory*)
{
    return kBGSIdleMarkerObjectType;
}
}   // namespace f4m_140568450

// @f4 0x140568460
namespace f4m_140568460 {
struct FUN_140568460_Form
{
    uint8_t unk00[0x1f];
    int8_t  level; // 0x1f
};

// Reasoned: a reference to a form with a count, caching the form's level.
struct FUN_140568460_Entry
{
    FUN_140568460_Entry* FUN_140568460(FUN_140568460_Form* form, uint32_t count);

    FUN_140568460_Form* form;  // 0x00
    uint32_t            count; // 0x08
    int32_t             level; // 0x0c
};

FUN_140568460_Entry* FUN_140568460_Entry::FUN_140568460(FUN_140568460_Form* f, uint32_t c)
{
    form = f;
    count = c;
    level = f->level;
    return this;
}
}   // namespace f4m_140568460

// @f4 0x140568480
namespace f4m_140568480 {
struct Value
{
    uint64_t component1;
    uint32_t component2;
};

bool FUN_140568480(const Value& left, const Value& right)
{
    return (left.component1 == right.component1)
        && (left.component2 == right.component2);
}
}   // namespace f4m_140568480

// @f4 0x1405684a0
namespace f4m_1405684a0 {
// Reasoned: whether two (a, b) pairs differ.
struct FUN_1405684a0_Pair
{
    bool FUN_1405684a0(const FUN_1405684a0_Pair& other) const;
    bool operator==(const FUN_1405684a0_Pair& other) const { return a == other.a && b == other.b; }

    uint64_t a;
    uint32_t b;
};

bool FUN_1405684a0_Pair::FUN_1405684a0(const FUN_1405684a0_Pair& other) const
{
    return !(*this == other);
}
}   // namespace f4m_1405684a0

// @f4 0x1405684d0
namespace f4m_1405684d0 {
struct Inner579 {
    char unk00[0x1f];
    signed char val1f;
};

struct Outer579 {
    Inner579* ptr00;
    char unk08[4];
    int field0c;
};

void FUN_1405684d0(Outer579* p)
{
    p->field0c = p->ptr00->val1f;
}
}   // namespace f4m_1405684d0

// @f4 0x1405684f0
namespace f4m_1405684f0 {
uint64_t FUN_1401b2e10(uint64_t);
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);
uint64_t FUN_140575430(uint64_t, uint64_t, uint32_t);

void FUN_1405684f0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = FUN_1401b2e10(value1);
    FUN_140044040(arg2, callResult1, 0);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4 + 0x8);
    FUN_140575430(arg2, value6, value5);
    return;
}
}   // namespace f4m_1405684f0

// @f4 0x140568540
namespace f4m_140568540 {
// src: PC_PDB_2019 0x140568540 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, bases, layouts, the save helpers'
// layering)

class TESForm;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overload
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PDB 1.10.155 (base)
class TESQuest : public TESForm
{
};

// src: PDB 1.10.155 (the enumeration's name; its enumerators are not needed here)
enum QUEST_OBJECTIVE_STATE
{
};

// src: PDB 1.10.155 (members; the size, 0x28)
class BGSQuestObjective
{
public:
    uint8_t unknown000[0x8];
    TESQuest* pOwnerQuest;
    uint8_t unknown010[0xC];
    unsigned short usIndex;
    uint8_t unknown01e[0xA];
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x10)
class BGSInstancedQuestObjective
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;
};

// Saves the objective as its quest and its index in the quest, then the instance's id and state. The quest is read
// first, as the game's code reads it. The state, an enumeration, goes through SaveDataEndian with its own size, as the
// game's code calls it. The metadata argument is unused by these writes and the game's code shows no value for it:
// written 0.
void BGSInstancedQuestObjective::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    TESQuest* quest = pObjective->pOwnerQuest;
    unsigned int iindex = pObjective->usIndex;
    unsigned int uiinstanceID = uiInstanceID;
    QUEST_OBJECTIVE_STATE estate = eInstanceState;
    apSaveGameBuffer->SaveFormID(quest, 0);
    apSaveGameBuffer->SaveData(&iindex, sizeof(iindex), 0);
    apSaveGameBuffer->SaveData(&uiinstanceID, sizeof(uiinstanceID), 0);
    apSaveGameBuffer->SaveDataEndian(&estate, sizeof(estate), sizeof(estate), 0);
}
}   // namespace f4m_140568540

// @f4 0x1405685f0
namespace f4m_1405685f0 {
uint64_t FUN_140d06bc0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_1405d5fc0(uint64_t, uint32_t);

extern unsigned char DAT_1436d1598[];
extern unsigned char DAT_1436cb140[];

uint64_t FUN_1405685f0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    uint32_t outputValue2;
    outputValue2 = 0;
    outputValue1 = 0;
    FUN_140d06bc0(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value441 = outputValue1;
    const uint64_t callResult481 = FUN_140152c90(value441);
    const uint64_t callResult761 = FUN_142936c62(callResult481, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d1598), 0);
    FUN_140d06e20(arg2, reinterpret_cast<uintptr_t>(&outputValue2), 4, 4);
    if (!(callResult761 == 0)) {
        const uint32_t value1111 = outputValue2;
        const uint64_t callResult1181 = FUN_1405d5fc0(callResult761, value1111);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1181;
    }
    FUN_140d06e20(arg2, arg1 + 0x8, 4, 4);
    const uint64_t callResult1631 = FUN_140d06e20(arg2, arg1 + 0xc, 4, 4);
    return callResult1631;
}
}   // namespace f4m_1405685f0

// @f4 0x1405686b0
namespace f4m_1405686b0 {
bool FUN_1405686b0(void* const* block)
{
    return block[0] != NULL;
}
}   // namespace f4m_1405686b0

// @f4 0x1405686c0
namespace f4m_1405686c0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1405686c0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405686c0

// @f4 0x1405686f0
namespace f4m_1405686f0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1405686f0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405686f0

// @f4 0x140568740
namespace f4m_140568740 {
uint64_t FUN_140151e30();
uint64_t FUN_141b41ca0(uint64_t);
uint64_t FUN_140152130(uint64_t);
uint64_t FUN_140153d70(uint64_t, uint8_t);

extern unsigned char DAT_142cb5188[];

uint64_t FUN_140568740(uint64_t arg1)
{
    FUN_140151e30();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb5188);
    FUN_141b41ca0(arg1 + 0x20);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 4;
    FUN_140152130(arg1);
    FUN_140153d70(arg1, 1);
    return arg1;
}
}   // namespace f4m_140568740

// @f4 0x140568790
namespace f4m_140568790 {
uint64_t FUN_140568830();
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_140152030(uint64_t);

extern unsigned char DAT_142cb5188[];

uint64_t FUN_140568790(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb5188);
    FUN_140568830();
    FUN_141b41e60(arg1 + 0x20);
    return FUN_140152030(arg1);
}
}   // namespace f4m_140568790

// @f4 0x1405687d0
namespace f4m_1405687d0 {
// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // Frees the block and empties the array.
    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

extern HeapArray DAT_1459da3c0[19];

// Empties all nineteen global lists.
void FUN_1405687d0()
{
    HeapArray* list = DAT_1459da3c0;
    for (size_t i = 19; i != 0; --i)
    {
        list->Clear();
        ++list;
    }
}
}   // namespace f4m_1405687d0

// @f4 0x140568820
namespace f4m_140568820 {
void FUN_140152130();

void FUN_140568820(void)
{
    FUN_140152130();
    return;
}
}   // namespace f4m_140568820

// @f4 0x140568830
namespace f4m_140568830 {
// src: PC_PDB_2019 0x140568830
namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

class BGSAttractionRule;

class BGSKeyword : public TESForm {
public:
    virtual void ClearData();

    BSFixedString cFormEditorID; // 0x20
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class StoragePolicy>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    void* pAllocator;
    Entry* pEntries;
};

template <class Key, class Value, class StoragePolicy, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {};

template <class Traits>
struct BSTScatterTableKernel;

template <class Key, class Value, class StoragePolicy, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, StoragePolicy, HashPolicy, Allocator, MinSize> > {
    typedef BSTScatterTableEntry<Key, Value, StoragePolicy> Entry;

    __forceinline bool RemoveAt(Entry* apEntries, unsigned int auiHash, const Key& arKey)
    {
        if (apEntries) {
            Entry* pEntry = apEntries + ((uiSize - 1) & auiHash);
            if (pEntry->pNext) {
                Entry* pPrev = 0;
                do {
                    if (pEntry->key == arKey) {
                        Entry* pNext = pEntry->pNext;
                        if (pNext == pSentinel) {
                            if (pPrev)
                                pPrev->pNext = pSentinel;
                            pEntry->pNext = 0;
                        } else {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                            pNext->pNext = 0;
                        }
                        ++uiFreeCount;
                        return true;
                    }
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);
            }
        }
        return false;
    }

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIndex;
    Entry* pSentinel;
};

template <class Key, class Value>
struct BSTDefaultScatterTable {
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<
        Key,
        Value,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<Entry>,
        8
    > Traits;
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void RemoveAt(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey), 0);
        kKernel.RemoveAt(kAllocator.pEntries, uiHash, arKey);
    }

    Kernel kKernel;
    BSTScatterTableHeapAllocator<Entry> kAllocator;
};

template <class Key, class Value, template<class, class> class Table>
class BSTHashMap : public Table<Key, Value> {
};

extern BSTHashMap<BGSKeyword*, BGSAttractionRule*, BSTDefaultScatterTable> DAT_143713b70;

void BGSKeyword::ClearData()
{
    TESForm::ClearData();
    DAT_143713b70.RemoveAt(this);
}
}   // namespace f4m_140568830

// @f4 0x140568cd0
namespace f4m_140568cd0 {
uint16_t FUN_140568ff0();

bool FUN_140568cd0()
{
    return FUN_140568ff0() != 0xffff;
}
}   // namespace f4m_140568cd0

// @f4 0x140568cf0
namespace f4m_140568cf0 {
class TESFile;

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: PC_PDB_2019 (layout); virtual functions: modding community
class TESForm
{
public:
    virtual ~TESForm();
    virtual void InitItemImpl();

    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    void* pSourceFiles;         // 08
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t cFormType;          // 1a
};

// src: PC_PDB_2019
class BGSAttractionRule : public TESForm
{
};

class BGSKeyword;

// src: PC_PDB_2019 (BSTScatterTableEntry<const BGSKeyword*, BGSAttractionRule*, BSTScatterTableDefaultKVStorage>)
struct AttractionRuleEntry
{
    const BGSKeyword* key;          // 00
    BGSAttractionRule* value;       // 08
    AttractionRuleEntry* next;      // 10
};

// src: PC_PDB_2019 (BSTScatterTableKernel<...>::NoOpPreviousValueFunctor)
struct NoOpPreviousValueFunctor
{
};

// src: PC_PDB_2019 (BSTHashMap<const BGSKeyword*, BGSAttractionRule*>; layout from the code)
struct AttractionRuleMap
{
    bool FUN_1405695f0(AttractionRuleEntry* apEntries, uint32_t auiHash, const BGSKeyword* const& arKey,
                       BGSAttractionRule* const& arValue, NoOpPreviousValueFunctor& arFunctor);  // SetAt
    void FUN_14056a270();                                                                       // Rehash

    static uint32_t CalcHash(const BGSKeyword* apKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)apKey, 0);
        return hash;
    }

    AttractionRuleEntry* Find(const BGSKeyword* apKey) const
    {
        const uint32_t hash = CalcHash(apKey);
        AttractionRuleEntry* result = 0;
        if (m_entries) {
            AttractionRuleEntry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == apKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    bool GetAt(const BGSKeyword* const& arKey, BGSAttractionRule*& arValue) const
    {
        AttractionRuleEntry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    void SetAt(const BGSKeyword* apKey, BGSAttractionRule* const& arValue)
    {
        const uint32_t hash = CalcHash(apKey);
        NoOpPreviousValueFunctor functor;
        while (!FUN_1405695f0(m_entries, hash, apKey, arValue, functor))
            FUN_14056a270();
    }

    __forceinline void Remove(const BGSKeyword* apKey)
    {
        const uint32_t hash = CalcHash(apKey);
        AttractionRuleEntry* entries = m_entries;
        if (!entries)
            return;
        AttractionRuleEntry* entry = &entries[hash & (m_capacity - 1)];
        if (!entry->next)
            return;
        AttractionRuleEntry* prev = 0;
        do {
            if (entry->key == apKey) {
                AttractionRuleEntry* next = entry->next;
                if (next == m_sentinel) {
                    if (prev)
                        prev->next = m_sentinel;
                    entry->next = 0;
                    ++m_freeCount;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(AttractionRuleEntry), next, sizeof(AttractionRuleEntry));
                    next->next = 0;
                    ++m_freeCount;
                }
                return;
            }
            prev = entry;
            entry = entry->next;
        } while (entry != m_sentinel);
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;                // 04
    uint32_t m_freeCount;               // 08
    uint32_t m_freeIndex;               // 0c
    AttractionRuleEntry* m_sentinel;    // 10
    uint8_t pad18[0x20 - 0x18];
    AttractionRuleEntry* m_entries;     // 20
};

extern AttractionRuleMap DAT_143713b70;     // the attraction rule of each keyword

// src: PC_PDB_2019
class BGSKeyword : public TESForm
{
public:
    virtual void InitItemImpl();

    const char* cFormEditorID;      // 20 (a BSFixedString)
};

// src: PC_PDB_2019 (BGSKeyword::InitItemImpl)
void BGSKeyword::InitItemImpl()
{
    BGSAttractionRule* pattractionRule;
    if (DAT_143713b70.GetAt(this, pattractionRule) && pattractionRule && !IsInitialized()) {
        do {
            uint32_t uitempint = (uint32_t)(uintptr_t)pattractionRule;
            if (uitempint) {
                TESForm::AddCompileIndex(uitempint, GetFile(-1));
                pattractionRule = dynamic_cast<BGSAttractionRule*>(TESForm::GetFormByNumericID(uitempint));
                if (!pattractionRule)
                    break;
            }
            if (pattractionRule->cFormType == 0x97) {
                DAT_143713b70.SetAt(this, pattractionRule);
                return;
            }
        } while (false);
        DAT_143713b70.Remove(this);
    }
}
}   // namespace f4m_140568cf0

// @f4 0x140568f60
namespace f4m_140568f60 {
void FUN_1401599b0();

void FUN_140568f60(void)
{
    FUN_1401599b0();
    return;
}
}   // namespace f4m_140568f60

// @f4 0x140568f70
namespace f4m_140568f70 {
// src: RTTI (class key)
class BGSAttractionRule;

// src: RTTI (class key)
class BGSKeyword;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the keyword to its attraction rule hash table.  src: reasoned (key, value, next: 24 bytes)
struct AttractionRuleEntry {
    const BGSKeyword* key;
    BGSAttractionRule* value;
    AttractionRuleEntry* next;
};

// A hash table from keyword to its attraction rule.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct AttractionRuleMap {
    AttractionRuleEntry* Find(const BGSKeyword* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        AttractionRuleEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    AttractionRuleEntry* sentinel;
    uint64_t pad20;
    AttractionRuleEntry* entries;
};

// The keyword to its attraction rule table.  src: reasoned (read by the getter below)
extern AttractionRuleMap DAT_143713b68;

// src: RTTI
class BGSKeyword {
public:
    static BGSAttractionRule* GetAttractionRuleForKeyword(const BGSKeyword* keyword);
};

// The attraction rule of a keyword, or none.  src: modding community (Buffout 4 PDB)
BGSAttractionRule* BGSKeyword::GetAttractionRuleForKeyword(const BGSKeyword* keyword)
{
    BGSAttractionRule* result = 0;
    AttractionRuleEntry* entry = DAT_143713b68.Find(keyword);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140568f70

// @f4 0x140568ff0
namespace f4m_140568ff0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class K>
    uint32_t GetItemIndex(const K& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < this->size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(this->data)[i] == item) {
                index = i;
            }
        }
        return index;
    }
};

class BGSKeyword
{
public:
    enum KeywordType
    {
        KT_NONE = 0,
        KT_COUNT = 19
    };

    static unsigned short GetIndexForTypedKeyword(const BGSKeyword* keyword, KeywordType type);
};

extern BSTArray<BGSKeyword*> DAT_1459da3c0[BGSKeyword::KT_COUNT];

// src: PC_PDB_2019 0x140568ff0
unsigned short BGSKeyword::GetIndexForTypedKeyword(const BGSKeyword* keyword, KeywordType type)
{
    unsigned short index = 0xFFFF;
    if (type > KT_NONE && type < KT_COUNT) {
        uint32_t found = DAT_1459da3c0[type].GetItemIndex(keyword);
        if (found != (uint32_t)-1 && found < 0xFFFF) {
            index = (unsigned short)found;
        }
    }
    return index;
}
}   // namespace f4m_140568ff0
