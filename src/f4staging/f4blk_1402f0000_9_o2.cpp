// src/f4staging/f4blk_1402f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1402f9020
namespace f4m_1402f9020 {
class BGSPackIn;

void FUN_140153d70(BGSPackIn* form, bool enabled);

// src: BGSPackIn vtable and CommonLibF4 TESForm::InitItemImpl.
void InitializePackInItem(BGSPackIn* form)
{
    FUN_140153d70(form, true);
}
}   // namespace f4m_1402f9020

// @f4 0x1402f9030
namespace f4m_1402f9030 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1402f9030(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402f9030

// @f4 0x1402f9040
namespace f4m_1402f9040 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402f9040(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f9040

// @f4 0x1402f90c0
namespace f4m_1402f90c0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402f90c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f90c0

// @f4 0x1402f9150
namespace f4m_1402f9150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402f9150(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402f9150

// @f4 0x1402f91a0
namespace f4m_1402f91a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402f91a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402f91a0

// @f4 0x1402f9220
namespace f4m_1402f9220 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402f9220(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402f9220

// @f4 0x1402f9240
namespace f4m_1402f9240 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402f9240(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402f9240

// @f4 0x1402f92b0
namespace f4m_1402f92b0 {
class TESForm;
class BGSPackIn;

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
ConcreteFormFactory<BGSPackIn, 139>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(139, this);
}
}   // namespace f4m_1402f92b0

// @f4 0x1402f9320
namespace f4m_1402f9320 {
class TESForm;
class BGSPackIn;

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
ConcreteFormFactory<BGSPackIn, 139>::~ConcreteFormFactory()
{
    FUN_140151c30(139);
    FUN_140151af0(this);
}
}   // namespace f4m_1402f9320

// @f4 0x1402f9380
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402f9380 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSPackIn;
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

ConcreteFormFactory<BGSPackIn, 139>* FUN_1402f9380(ConcreteFormFactory<BGSPackIn, 139>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSPackIn, 139>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402f9380
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f93f0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402f93f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSPackIn;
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

ConcreteFormFactory<BGSPackIn, 139>* FUN_1402f93f0(ConcreteFormFactory<BGSPackIn, 139>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSPackIn, 139>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402f93f0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f9460
namespace f4m_1402f9460 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140152030(void* object);

// src: RTTI (BGSPackIn, vtable slot 0 is its scalar deleting destructor)
class BGSPackIn
{
public:
	virtual ~BGSPackIn() { FUN_140152030(this); }

	void* FUN_1402f9460(unsigned int flags);
};

void* BGSPackIn::FUN_1402f9460(unsigned int flags)
{
	this->BGSPackIn::~BGSPackIn();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1402f9460

// @f4 0x1402f94c0
namespace f4m_1402f94c0 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c72268[];
void FUN_141b0f450(void*, void*);
void FUN_140151e30(Result1*);

Result1* FUN_1402f94c0()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	if (r1)
	{
	FUN_140151e30(r1);
	r1->u1a = 0x8b;
	r1->pVtable = DAT_142c72268;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1402f94c0

// @f4 0x1402f9530
namespace f4m_1402f9530 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSPackIn factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetPackInFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8b);
}
}   // namespace f4m_1402f9530

// @f4 0x1402f9540
namespace f4m_1402f9540 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402f9540(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f9540

// @f4 0x1402f9550
namespace f4m_1402f9550 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSPackIn factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetPackInFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(4);
}
}   // namespace f4m_1402f9550

// @f4 0x1402f9560
namespace f4m_1402f9560 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402f9560(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f9560

// @f4 0x1402f9570
namespace f4m_1402f9570 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSPackIn factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_1402f9570(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(103);
}
}   // namespace f4m_1402f9570

// @f4 0x1402f9580
namespace f4m_1402f9580 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1402f9580(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1402f9580

// @f4 0x1402f95a0
namespace f4m_1402f95a0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1402f95a0(void **item);
};

bool HolderStub::FUN_1402f95a0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1402f95a0

// @f4 0x1402f95e0
namespace f4m_1402f95e0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1402f95e0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1402f95e0

// @f4 0x1402f95f0
namespace f4m_1402f95f0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402f95f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402f95f0

// @f4 0x1402f9640
namespace f4m_1402f9640 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402f9640(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402f9640

// @f4 0x1402f96b0
namespace f4m_1402f96b0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1402f96b0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1402f96b0

// @f4 0x1402f9710
namespace f4m_1402f9710 {
// FUN_1402f9710: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1402f9710;

class Checker_1402f9710 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1402f9710* a_item);  // 20
};

struct Callback_1402f9710 {
    bool*              result;   // 00
    Checker_1402f9710* checker;  // 08

    uint32_t FUN_1402f9710(void* a_key, Item_1402f9710* a_item);
};

uint32_t Callback_1402f9710::FUN_1402f9710(void* a_key, Item_1402f9710* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1402f9710

// @f4 0x1402f9850
namespace f4m_1402f9850 {
struct SavedRecordReader {
    const unsigned char* bufferStart;
    const unsigned char* bufferEnd;
    const unsigned char* cursor;
    uint16_t version;

    void ReadBytes(void* buffer, uint32_t size) {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *cursor;
            ++cursor;
        }
    }
};

struct SavedRecord {
    uint32_t headerWords[4];
    uint64_t headerForms[2];
    uint32_t typeWords[2];
    uint64_t typeForms[2];
    uint32_t attributeWords[3];
    uint64_t attributeForms[3];
    uint32_t stateWords[4];
    uint64_t stateForms[3];
    unsigned char flags;

    void FUN_1402f9850(SavedRecordReader* reader);
};

void SavedRecord::FUN_1402f9850(SavedRecordReader* reader) {
    uint32_t headerFormID1 = 0;
    uint32_t headerFormID2 = 0;
    uint32_t typeFormID1 = 0;
    uint32_t typeFormID2 = 0;
    uint32_t attributeFormID1 = 0;
    uint32_t attributeFormID2 = 0;
    uint32_t attributeFormID3 = 0;
    uint32_t stateFormID1 = 0;
    uint32_t stateFormID2 = 0;
    uint32_t stateFormID3 = 0;

    reader->ReadBytes(&headerWords[0], 4);
    reader->ReadBytes(&headerWords[1], 4);
    reader->ReadBytes(&headerWords[2], 4);
    reader->ReadBytes(&headerWords[3], 4);
    reader->ReadBytes(&headerFormID1, 4);
    reader->ReadBytes(&headerFormID2, 4);
    reader->ReadBytes(&typeWords[0], 4);
    reader->ReadBytes(&typeWords[1], 4);
    reader->ReadBytes(&typeFormID1, 4);
    reader->ReadBytes(&typeFormID2, 4);
    reader->ReadBytes(&attributeWords[0], 4);
    reader->ReadBytes(&attributeWords[1], 4);
    reader->ReadBytes(&attributeWords[2], 4);
    reader->ReadBytes(&attributeFormID1, 4);
    reader->ReadBytes(&attributeFormID2, 4);
    reader->ReadBytes(&attributeFormID3, 4);
    reader->ReadBytes(&stateWords[0], 4);
    reader->ReadBytes(&stateWords[1], 4);
    reader->ReadBytes(&stateWords[2], 4);
    reader->ReadBytes(&stateWords[3], 4);
    reader->ReadBytes(&stateFormID1, 4);
    reader->ReadBytes(&stateFormID2, 4);
    reader->ReadBytes(&flags, 1);
    if (reader->version >= 64)
        reader->ReadBytes(&stateFormID3, 4);

    headerForms[0] = headerFormID1;
    headerForms[1] = headerFormID2;
    typeForms[0] = typeFormID1;
    typeForms[1] = typeFormID2;
    attributeForms[0] = attributeFormID1;
    attributeForms[1] = attributeFormID2;
    attributeForms[2] = attributeFormID3;
    stateForms[0] = stateFormID1;
    stateForms[1] = stateFormID2;
    stateForms[2] = stateFormID3;
}
}   // namespace f4m_1402f9850

// @f4 0x1402f9f80
namespace f4m_1402f9f80 {
class DispatchInterface1402f9f80_68 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14015fd60(uint64_t);
uint64_t FUN_140139580(uint64_t);
uint64_t FUN_141b427e0(uint64_t);
uint64_t FUN_140324400(uint64_t);

extern unsigned char DAT_142c72688[];
extern unsigned char DAT_142c729c8[];
extern unsigned char DAT_142c72a18[];
extern unsigned char DAT_142c72a78[];
extern unsigned char DAT_142c72ac8[];
extern unsigned char DAT_142c4bf38[];

uint64_t FUN_1402f9f80(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x150) - 0x150) = reinterpret_cast<uintptr_t>(DAT_142c72688);
    *reinterpret_cast<uint64_t*>((arg1 + 0x150) - 0xe8) = reinterpret_cast<uintptr_t>(DAT_142c729c8);
    *reinterpret_cast<uint64_t*>((arg1 + 0x150) - 0xd8) = reinterpret_cast<uintptr_t>(DAT_142c72a18);
    *reinterpret_cast<uint64_t*>((arg1 + 0x150) - 0xa8) = reinterpret_cast<uintptr_t>(DAT_142c72a78);
    *reinterpret_cast<uint64_t*>((arg1 + 0x150) - 0xa0) = reinterpret_cast<uintptr_t>(DAT_142c72ac8);
    reinterpret_cast<DispatchInterface1402f9f80_68*>((arg1 + 0x150))->Invoke();
    FUN_14015fd60(arg1 + 0x150);
    FUN_140139580(arg1 + 0xb0);
    *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = reinterpret_cast<uintptr_t>(DAT_142c4bf38);
    FUN_14015fd60(arg1 + 0x78);
    FUN_141b427e0(arg1 + 0x70);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c4bf38);
    return FUN_140324400(arg1);
}
}   // namespace f4m_1402f9f80
