// src/f4staging/f4blk_1406d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1406da010
namespace f4m_1406da010 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49808;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406da010(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49808;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406da010

// @f4 0x1406da060
namespace f4m_1406da060 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFlightGrab_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406da060

// @f4 0x1406da0b0
namespace f4m_1406da0b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureFlightGrab, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFlightGrab
{
public:
	virtual ~BGSProcedureFlightGrab() { FUN_140010cf0(this); }

	void* FUN_1406da0b0(unsigned int flags);
};

void* BGSProcedureFlightGrab::FUN_1406da0b0(unsigned int flags)
{
	this->BGSProcedureFlightGrab::~BGSProcedureFlightGrab();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406da0b0

// @f4 0x1406da110
namespace f4m_1406da110 {
extern "C" {
    extern uint64_t DAT_142cf45d8;
    extern uint64_t DAT_142c49808;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980;
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* self, void* ptr, bool flag);
}

struct RefCounted_1406da110 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct BGSProcedureFlightGrabExecState_1406da110 {
    void** vtable;
    uint64_t unk08;
    RefCounted_1406da110* unk10;
};

extern "C" BGSProcedureFlightGrabExecState_1406da110* FUN_1406da110(BGSProcedureFlightGrabExecState_1406da110* self, uint32_t flags)
{
    self->vtable = (void**)&DAT_142cf45d8;
    RefCounted_1406da110* obj = self->unk10;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*Dtor)(RefCounted_1406da110*, int);
            Dtor dtor = reinterpret_cast<Dtor>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    self->vtable = (void**)&DAT_142c49808;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1406da110

// @f4 0x1406da250
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406da250 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406da250(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406da250
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406da270
namespace f4m_1406da270 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373d778[];

uint8_t FUN_1406da270(const void*, uint32_t index)
{
    return DAT_14373d778[index].type;
}
}   // namespace f4m_1406da270

// @f4 0x1406da290
namespace f4m_1406da290 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373d778[];

const char* FUN_1406da290(const void*, uint32_t index)
{
    return DAT_14373d778[index].name;
}
}   // namespace f4m_1406da290

// @f4 0x1406da2b0
namespace f4m_1406da2b0 {
extern "C" {
    extern void* DAT_14373d780[];
}

extern "C" void* FUN_1406da2b0(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373d780[index];
}
}   // namespace f4m_1406da2b0

// @f4 0x1406da2d0
namespace f4m_1406da2d0 {
// FUN_1406da2d0: calls virtual function 1 of the object in entry a_index of the table DAT_14373d780.
// src: reasoned (name unknown)
class Inner_1406da2d0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406da2d0 {
    Inner_1406da2d0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406da2d0 DAT_14373d780[];

struct Object_1406da2d0 {
    uint64_t unk00;  // 00

    void FUN_1406da2d0(uint32_t a_index);
};

void Object_1406da2d0::FUN_1406da2d0(uint32_t a_index)
{
    DAT_14373d780[a_index].object->Unk01();
}
}   // namespace f4m_1406da2d0

// @f4 0x1406da2f0
namespace f4m_1406da2f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
    uint8_t unk1E;
    uint8_t unk1F;
};

unsigned int FUN_1406da2f0(UnkObject* self) {
    return self->unk1F;
}
}   // namespace f4m_1406da2f0

// @f4 0x1406da300
namespace f4m_1406da300 {
class BSFixedString;
extern BSFixedString DAT_145a03120;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes> {
public:
    virtual const BSFixedString& FUN_1406da300() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::FUN_1406da300() const
{
    return DAT_145a03120;
}
}   // namespace f4m_1406da300

// @f4 0x1406da310
namespace f4m_1406da310 {
class BSFixedString;
extern BSFixedString DAT_145a03128;

class BGSProcedureFlightGrabExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406da310() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>::FUN_1406da310() const
{
    return DAT_145a03128;
}
}   // namespace f4m_1406da310

// @f4 0x1406da320
namespace f4m_1406da320 {
// src: reasoned name

extern unsigned char DAT_145a03120[];

void* FUN_1406da320()
{
    return DAT_145a03120;
}
}   // namespace f4m_1406da320

// @f4 0x1406da330
namespace f4m_1406da330 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1406da330(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1406da330

// @f4 0x1406da350
namespace f4m_1406da350 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1406da350(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1406da350

// @f4 0x1406da370
namespace f4m_1406da370 {
struct Obj {
    char m_pad[0x160];
    int m_value;
};

void FUN_1406da370(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_1406da370

// @f4 0x1406da380
namespace f4m_1406da380 {
struct Object_1406da380
{
    uint8_t unk00[0x20];
    uint8_t value; // 0x20
};

// Sets the 8-bit field at offset 0x20.
void FUN_1406da380(Object_1406da380* object, uint8_t value)
{
    object->value = value;
}
}   // namespace f4m_1406da380

// @f4 0x1406da390
namespace f4m_1406da390 {
struct Obj {
    char m_pad[0x190];
    unsigned char m_value;
};

void FUN_1406da390(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_1406da390

// @f4 0x1406da3a0
namespace f4m_1406da3a0 {
struct Object_1406da3a0
{
    void FUN_1406da3a0(const uint32_t& value);

    uint8_t unk00[0x140];
    uint32_t value; // 0x140
};

// Sets the value.
void Object_1406da3a0::FUN_1406da3a0(const uint32_t& value)
{
    this->value = value;
}
}   // namespace f4m_1406da3a0

// @f4 0x1406da3b0
namespace f4m_1406da3b0 {
struct Object_1406da3b0
{
    void FUN_1406da3b0(const uint32_t& value);

    uint8_t unk00[0x164];
    uint32_t value; // 0x164
};

// Sets the value.
void Object_1406da3b0::FUN_1406da3b0(const uint32_t& value)
{
    this->value = value;
}
}   // namespace f4m_1406da3b0

// @f4 0x1406da3c0
namespace f4m_1406da3c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406da3c0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406da3c0

// @f4 0x1406da3e0
namespace f4m_1406da3e0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406da3e0(void **item);
};

bool HolderStub::FUN_1406da3e0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406da3e0

// @f4 0x1406da420
namespace f4m_1406da420 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406da420(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406da420

// @f4 0x1406da430
namespace f4m_1406da430 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406da430(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406da430

// @f4 0x1406da480
namespace f4m_1406da480 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406da480 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406da480 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406da480* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1406da480* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1406da480(void* context, Entry1406da480** item)
{
    EntryManager1406da480* manager = DAT_1458cd0a0;
    Entry1406da480* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406da480

// @f4 0x1406da4d0
namespace f4m_1406da4d0 {
// src: RTTI .?AVBGSProcedureFollow@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFollow {
public:
    virtual uint32_t FUN_1406da4d0();  // vtable slot 17
    virtual bool FUN_1406e0890();  // vtable slot 21
    virtual bool FUN_1406e0860();  // vtable slot 27
};

// Returns the constant 6 for this class.
uint32_t BGSProcedureFollow::FUN_1406da4d0()
{
    return 6;
}
}   // namespace f4m_1406da4d0

// @f4 0x1406da4e0
namespace f4m_1406da4e0 {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class BGSLoadGameBuffer_1406e8500;
class IProcedureTreeExecState_1406e8500;

// BSFixedString::BSFixedString
void FUN_141b41ca0(void* apString) throw();
// BSFixedString::~BSFixedString
void FUN_141b41e60(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void FUN_140d06e20(BGSLoadGameBuffer_1406e8500* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void FUN_140d06d40(BGSLoadGameBuffer_1406e8500* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void FUN_141b10830(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_1406e8500
{
public:
    BSFixedString_1406e8500() { FUN_141b41ca0(this); }
    ~BSFixedString_1406e8500() { FUN_141b41e60(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_1406e8500
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_1406e8500* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_1406e8500
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_1406e8500* Create() const throw();
};

struct FactoryEntry_1406e8500
{
    BSFixedString_1406e8500 key;
    IBSTCreator_1406e8500* value;
    FactoryEntry_1406e8500* next;
};

class BSTFactoryManager_1406e8500
{
public:
    const FactoryEntry_1406e8500* FindEntry(const BSFixedString_1406e8500& arKey, unsigned int& uiHash) const
    {
        FUN_141b10830(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_1406e8500* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry_1406e8500* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry_1406e8500* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_1406e8500& FUN_1406bf130() throw();

extern BSFixedString_1406e8500 DAT_145a03140;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* FUN_1406da4e0(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::FUN_1406da4e0()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = FUN_1406bf130().FindEntry(DAT_145a03140, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406da4e0

// @f4 0x1406da580
namespace f4m_1406da580 {
struct Result
{
    void* unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028();
};

extern void* DAT_145a03140;

bool FUN_1406da580(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == DAT_145a03140;
}
}   // namespace f4m_1406da580

// @f4 0x1406da5b0
namespace f4m_1406da5b0 {
extern "C" void* FUN_1406c09e0(void* self, uint64_t key, void* arg);
extern "C" void FUN_140716f70(void* self, void* arg);

extern "C" void FUN_1406da5b0(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = FUN_1406c09e0(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            FUN_140716f70(out, obj);
        }
    }
}
}   // namespace f4m_1406da5b0

// @f4 0x1406da7c0
namespace f4m_1406da7c0 {
class Actor {
public:
    bool CanUseMount() const;
    void FindHorsetoRideOnLoad();
};

class BGSPackageDataList;
class TESQuest;
class ActorPackage;
class IVisitProcedures;
class IProcedureTreeExecState;

class BGSProcessParams {
public:
    Actor& actor;
    TESQuest* quest;
    BGSPackageDataList& packageData;
    ActorPackage& actorPackage;
    IVisitProcedures& visitor;
};

class BGSProcessContext {
public:
    const BGSProcessParams& params;
    IProcedureTreeExecState* execState;
};

class IPackageData {
public:
    virtual ~IPackageData();
};

template <class Base>
class BGSNamedPackageData : public Base {
protected:
    uint64_t nameAndFlags;
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    bool GetValue() const { return (nameAndFlags >> 1) & 1; }
};

void* PackageDataArray_GetAt_1406c09e0(void* parameters, unsigned int index, void* packageData);

class IProcedure {
public:
    virtual ~IProcedure();
};

class BGSProcedureBase : public IProcedure {
protected:
    template <class T>
    T* GetParam(const BGSPackageDataList& packageData, unsigned int index) const
    {
        return static_cast<T*>(static_cast<IPackageData*>(PackageDataArray_GetAt_1406c09e0(
            const_cast<ParameterArray*>(&parameters), index, const_cast<BGSPackageDataList*>(&packageData))));
    }

private:
    class ParameterArray : private BSTArrayHeapAllocator, private BSTArrayBase {
        bool directlyStoresPackageData;
    };
    ParameterArray parameters;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFollowParamTypes[];

template <class Base, const BGSProcedureParamInfo* Parameters>
class BGSProcedureTyped : public Base {};

class BGSProcedureFollow : public BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes> {
public:
    virtual void InitActorAnimPose(BGSProcessContext& context) const;

private:
    enum { kUseMount = 4 };
};

// src: PC_PDB_2019 0x1406da7c0
void BGSProcedureFollow::InitActorAnimPose(BGSProcessContext& context) const
{
    const BGSProcessParams& params = context.params;
    const BGSPackageDataBool* useMount = GetParam<BGSPackageDataBool>(params.packageData, kUseMount);
    const bool shouldRide = useMount ? useMount->GetValue() : false;
    if (shouldRide) {
        Actor& actor = context.params.actor;
        if (actor.CanUseMount())
            actor.FindHorsetoRideOnLoad();
    }
}
}   // namespace f4m_1406da7c0

// @f4 0x1406da970
namespace f4m_1406da970 {
// addr: 0x1406da970
// src: reasoned name, follow target getter from PC_PDB_2019 0x1406da970

struct HandleObject_1406da970 {
    void* vtbl;
    unsigned int uiHandleBits;
};

struct HandleEntry_1406da970 {
    unsigned int uiBits;
    unsigned int uiPad;
    HandleObject_1406da970* pObject;
};

extern HandleEntry_1406da970 DAT_1438cd030[];

struct ObjectRefHandle_1406da970 {
    unsigned int uiHandle;
    ObjectRefHandle_1406da970(const ObjectRefHandle_1406da970& a) : uiHandle(a.uiHandle) {}
    bool IsValid() const {
        unsigned int idx = uiHandle & 0x1fffff;
        HandleEntry_1406da970& e = DAT_1438cd030[idx];
        unsigned int bits = e.uiBits;
        if ((bits & 0x4000000) && !((bits ^ uiHandle) & 0x3e00000)) {
            return (e.pObject->uiHandleBits >> 11) == idx;
        }
        return false;
    }
};

struct FollowData_1406da970 {
    void* vtbl;
    ObjectRefHandle_1406da970 hTarget;
};

struct ProcedureContext_1406da970 {
    void* vtbl;
    FollowData_1406da970* pData;
};

class BGSProcedureFollow_1406da970 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void UpdateTarget(ProcedureContext_1406da970& arContext);
    ObjectRefHandle_1406da970 FUN_1406da970(ProcedureContext_1406da970& arContext);
};

ObjectRefHandle_1406da970 BGSProcedureFollow_1406da970::FUN_1406da970(ProcedureContext_1406da970& arContext) {
    FollowData_1406da970* pData = arContext.pData;
    if (!pData->hTarget.IsValid()) {
        UpdateTarget(arContext);
    }
    return pData->hTarget;
}
}   // namespace f4m_1406da970

// @f4 0x1406da9f0
namespace f4m_1406da9f0 {
struct Data_1406da9f0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60;
    unsigned short field68;
    unsigned char field6a;
    unsigned char value;
};
struct Record_1406da9f0
{
    unsigned __int64 field00;
    Data_1406da9f0* data;
};

// src: reasoned - reads the byte value from the record's data object.
unsigned char GetDataByteValue(const void*, const Record_1406da9f0* record)
{
    return record->data->value;
}
}   // namespace f4m_1406da9f0

// @f4 0x1406daa00
namespace f4m_1406daa00 {
class BGSProcedureFollow; // src: RTTI
class IProcedure;         // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureFollow, IProcedure>       ProcedureFollowCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a03130;
extern "C" uint64_t      DAT_145a053c0;
extern "C" uint32_t      DAT_145a053c8;
extern "C" void          DAT_142bba2e0();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureFollowFactory() // src: RTTI
{
    DAT_145a03130.Assign( "Follow" );

    if ( ( DAT_145a053c8 & 1 ) == 0 )
    {
        DAT_145a053c8 |= 1;
        void* self = new ( &DAT_145a053c0 )
            AutoRegisterFactory<ProcedureFollowCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a03130.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a03130, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a053c0 ) AutoRegisterCreator<BGSProcedureFollow, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bba2e0 );
    }
}
}   // namespace f4m_1406daa00

// @f4 0x1406dab30
namespace f4m_1406dab30 {
// src: RTTI .?AVBGSProcedureFollowTo@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFollowTo {
public:
    virtual uint32_t FUN_1406dab30();  // vtable slot 17
};

// Returns the constant 7 for this class.
uint32_t BGSProcedureFollowTo::FUN_1406dab30()
{
    return 7;
}
}   // namespace f4m_1406dab30

// @f4 0x1406dab40
namespace f4m_1406dab40 {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class BGSLoadGameBuffer_1406e8500;
class IProcedureTreeExecState_1406e8500;

// BSFixedString::BSFixedString
void FUN_141b41ca0(void* apString) throw();
// BSFixedString::~BSFixedString
void FUN_141b41e60(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void FUN_140d06e20(BGSLoadGameBuffer_1406e8500* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void FUN_140d06d40(BGSLoadGameBuffer_1406e8500* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void FUN_141b10830(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_1406e8500
{
public:
    BSFixedString_1406e8500() { FUN_141b41ca0(this); }
    ~BSFixedString_1406e8500() { FUN_141b41e60(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_1406e8500
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_1406e8500* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_1406e8500
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_1406e8500* Create() const throw();
};

struct FactoryEntry_1406e8500
{
    BSFixedString_1406e8500 key;
    IBSTCreator_1406e8500* value;
    FactoryEntry_1406e8500* next;
};

class BSTFactoryManager_1406e8500
{
public:
    const FactoryEntry_1406e8500* FindEntry(const BSFixedString_1406e8500& arKey, unsigned int& uiHash) const
    {
        FUN_141b10830(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry_1406e8500* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry_1406e8500* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry_1406e8500* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_1406e8500& FUN_1406bf130() throw();

extern BSFixedString_1406e8500 DAT_145a03140;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* FUN_1406dab40(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::FUN_1406dab40()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = FUN_1406bf130().FindEntry(DAT_145a03140, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406dab40

// @f4 0x1406dabe0
namespace f4m_1406dabe0 {
struct Result
{
    void* unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028();
};

extern void* DAT_145a03140;

bool FUN_1406dabe0(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == DAT_145a03140;
}
}   // namespace f4m_1406dabe0

// @f4 0x1406dac10
namespace f4m_1406dac10 {
extern "C" void* FUN_1406c09e0(void* self, uint64_t key, void* arg);
extern "C" void FUN_140716f70(void* self, void* arg);

extern "C" void FUN_1406dac10(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = FUN_1406c09e0(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            FUN_140716f70(out, obj);
        }
    }
}
}   // namespace f4m_1406dac10

// @f4 0x1406daf80
namespace f4m_1406daf80 {
// addr: 0x1406da970
// src: reasoned name, follow target getter from PC_PDB_2019 0x1406da970

struct HandleObject_1406da970 {
    void* vtbl;
    unsigned int uiHandleBits;
};

struct HandleEntry_1406da970 {
    unsigned int uiBits;
    unsigned int uiPad;
    HandleObject_1406da970* pObject;
};

extern HandleEntry_1406da970 DAT_1438cd030[];

struct ObjectRefHandle_1406da970 {
    unsigned int uiHandle;
    ObjectRefHandle_1406da970(const ObjectRefHandle_1406da970& a) : uiHandle(a.uiHandle) {}
    bool IsValid() const {
        unsigned int idx = uiHandle & 0x1fffff;
        HandleEntry_1406da970& e = DAT_1438cd030[idx];
        unsigned int bits = e.uiBits;
        if ((bits & 0x4000000) && !((bits ^ uiHandle) & 0x3e00000)) {
            return (e.pObject->uiHandleBits >> 11) == idx;
        }
        return false;
    }
};

struct FollowData_1406da970 {
    void* vtbl;
    ObjectRefHandle_1406da970 hTarget;
};

struct ProcedureContext_1406da970 {
    void* vtbl;
    FollowData_1406da970* pData;
};

class BGSProcedureFollow_1406da970 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void UpdateTarget(ProcedureContext_1406da970& arContext);
    ObjectRefHandle_1406da970 FUN_1406daf80(ProcedureContext_1406da970& arContext);
};

ObjectRefHandle_1406da970 BGSProcedureFollow_1406da970::FUN_1406daf80(ProcedureContext_1406da970& arContext) {
    FollowData_1406da970* pData = arContext.pData;
    if (!pData->hTarget.IsValid()) {
        UpdateTarget(arContext);
    }
    return pData->hTarget;
}
}   // namespace f4m_1406daf80
