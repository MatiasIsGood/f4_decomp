// src/f4staging/f4blk_1406e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1406e01a0
namespace f4m_1406e01a0 {
// src: PC_PDB_2019 0x1406e01a0

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class NiRefObject
{
public:
	virtual ~NiRefObject();       // 0x00
	virtual void DeleteThis();    // 0x08
	long m_uiRefCount;            // 0x08

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

class BSHandleRefObject : public NiRefObject
{
};

// The handle-carrying base subobject sits at 0x20.
class ActorBaseObject
{
public:
	virtual void Unk_00();
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
};

class Actor : public ActorBaseObject, public BSHandleRefObject
{
public:
	bool IsInCombatantFaction() const;
	bool AreCombatTargetsInCombatantFaction() const;
};

template <class T> class NiPointer
{
public:
	T* m_pObject;
};

template <unsigned int Index, unsigned int Age> class BSUntypedPointerHandle
{
public:
	unsigned int iBits;
};

template <class T, class Untyped> class BSPointerHandle
{
public:
	unsigned int iBits;
};

class HandleManager;

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
	static bool __declspec(noalias) GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class AIProcess
{
public:
	bool EnterCombat(Actor* apTarget, Actor* apCombatant, Actor* apOther);
};

struct CombatMember
{
	BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle;   // 0x00
	unsigned int unk04;                                              // 0x04
	unsigned long long unk08;                                        // 0x08
	unsigned long long unk10;                                        // 0x10
};

class CombatMemberArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class CombatGroup
{
public:
	unsigned int uiGroupID;                                          // 0x00
	unsigned int uiGroupNum;                                         // 0x04
	unsigned long long unk08;                                        // 0x08
	unsigned long long unk10;                                        // 0x10
	unsigned long long unk18;                                        // 0x18
	CombatMemberArray MemberArray;                                   // 0x20
};

// PROCESS_TYPE_HIGH is the low value.
int FUN_140db8920(Actor* apActor);

namespace
{
	class EnterIntoCombatToProtectLeaderFunctor
	{
	public:
		BSContainer::ForEachResult operator()(CombatGroup* apGroup);

		Actor* pActor;        // 0x00
		AIProcess* pProc;     // 0x08
		bool bEntered;        // 0x10
	};
}

BSContainer::ForEachResult EnterIntoCombatToProtectLeaderFunctor::operator()(CombatGroup* apGroup)
{
	for (unsigned int i = 0; i < apGroup->MemberArray.size; ++i)
	{
		NiPointer<Actor> spActor;
		spActor.m_pObject = nullptr;
		BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle =
			static_cast<CombatMember*>(apGroup->MemberArray.data)[i].handle;
		BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spActor);
		Actor* pActor = spActor.m_pObject;
		if (pActor != nullptr)
		{
			if (FUN_140db8920(pActor) == 0
				&& (!pActor->IsInCombatantFaction() || !pActor->AreCombatTargetsInCombatantFaction())
				&& pProc->EnterCombat(this->pActor, pActor, nullptr))
			{
				bEntered = true;
				i = apGroup->MemberArray.size;
			}
			pActor->DecRefCount();
		}
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_1406e01a0

// @f4 0x1406e0280
namespace f4m_1406e0280 {
struct ProcedureCreator
{
    const void* dispatch;

    ProcedureCreator* FUN_1406e0280(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c49d38[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

ProcedureCreator* ProcedureCreator::FUN_1406e0280(uint32_t flags)
{
    dispatch = DAT_142c49d38;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406e0280

// @f4 0x1406e02d0
namespace f4m_1406e02d0 {
class IProcedure;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<BGSProcedureFollowTo, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureFollowTo_BSTCreateFactoryManager_BSFixedString_IProcedure_256_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406e02d0

// @f4 0x1406e0320
namespace f4m_1406e0320 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406e0320(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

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
}   // namespace f4m_1406e0320

// @f4 0x1406e0370
namespace f4m_1406e0370 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406e0370(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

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
}   // namespace f4m_1406e0370

// @f4 0x1406e03c0
namespace f4m_1406e03c0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406e03c0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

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
}   // namespace f4m_1406e03c0

// @f4 0x1406e0410
namespace f4m_1406e0410 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406e0410(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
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
}   // namespace f4m_1406e0410

// @f4 0x1406e0470
namespace f4m_1406e0470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406e0470(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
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
}   // namespace f4m_1406e0470

// @f4 0x1406e04d0
namespace f4m_1406e04d0 {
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
void* FUN_1406e04d0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1406e04d0

// @f4 0x1406e0520
namespace f4m_1406e0520 {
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
//   BSTDerivedCreator<BGSProcedureFollow, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFollow_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e0520

// @f4 0x1406e0570
namespace f4m_1406e0570 {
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
//   BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureFollowTo_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace f4m_1406e0570

// @f4 0x1406e05c0
namespace f4m_1406e05c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureFollow, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFollow
{
public:
	virtual ~BGSProcedureFollow() { FUN_140010cf0(this); }

	void* FUN_1406e05c0(unsigned int flags);
};

void* BGSProcedureFollow::FUN_1406e05c0(unsigned int flags)
{
	this->BGSProcedureFollow::~BGSProcedureFollow();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e05c0

// @f4 0x1406e0620
namespace f4m_1406e0620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406db1e0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406e0620(void* apArg1, int apArg2)
{
    FUN_1406db1e0(apArg1, apArg2);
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
}   // namespace f4m_1406e0620

// @f4 0x1406e0680
namespace f4m_1406e0680 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_140010cf0(void* object);

// src: RTTI (BGSProcedureFollowTo, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureFollowTo
{
public:
	virtual ~BGSProcedureFollowTo() { FUN_140010cf0(this); }

	void* FUN_1406e0680(unsigned int flags);
};

void* BGSProcedureFollowTo::FUN_1406e0680(unsigned int flags)
{
	this->BGSProcedureFollowTo::~BGSProcedureFollowTo();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1406e0680

// @f4 0x1406e0820
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e0820 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406e0820(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406e0820
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e0840
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406e0840 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406e0840(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406e0840
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e0860
namespace f4m_1406e0860 {
// src: RTTI .?AVBGSProcedureFollow@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFollow {
public:
    virtual uint32_t FUN_1406da4d0();  // vtable slot 17
    virtual bool FUN_1406e0890();  // vtable slot 21
    virtual bool FUN_1406e0860();  // vtable slot 27
};

// Always answers false for this class.
bool BGSProcedureFollow::FUN_1406e0860()
{
    return false;
}
}   // namespace f4m_1406e0860

// @f4 0x1406e0870
namespace f4m_1406e0870 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt0Stride18(const uint64_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_1406e0870

// @f4 0x1406e0880
namespace f4m_1406e0880 {
struct Object_1406e0880
{
    uint64_t* FUN_1406e0880(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_1406e0880::FUN_1406e0880(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1406e0880

// @f4 0x1406e0890
namespace f4m_1406e0890 {
// src: RTTI .?AVBGSProcedureFollow@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureFollow {
public:
    virtual uint32_t FUN_1406da4d0();  // vtable slot 17
    virtual bool FUN_1406e0890();  // vtable slot 21
    virtual bool FUN_1406e0860();  // vtable slot 27
};

// Always answers false for this class.
bool BGSProcedureFollow::FUN_1406e0890()
{
    return false;
}
}   // namespace f4m_1406e0890

// @f4 0x1406e08a0
namespace f4m_1406e08a0 {
// src: reasoned name

extern unsigned char DAT_145a03020[];

void* FUN_1406e08a0()
{
    return DAT_145a03020;
}
}   // namespace f4m_1406e08a0

// @f4 0x1406e08b0
namespace f4m_1406e08b0 {
bool FUN_1406e08b0(const void* self)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x83) & 0xcu) != 0;
}
}   // namespace f4m_1406e08b0

// @f4 0x1406e08c0
namespace f4m_1406e08c0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void FUN_142503660(Object*, void*, float);

void FUN_1406e08c0(Object* apThis, float afArg1)
{
	FUN_142503660(apThis, &apThis->k10, afArg1);
}
}   // namespace f4m_1406e08c0

// @f4 0x1406e08d0
namespace f4m_1406e08d0 {
struct FUN_1406e08d0_Target
{
    uint8_t data[0x10];
};

struct FUN_1406e08d0_Part
{
    void FUN_142503660(FUN_1406e08d0_Target* target, float amount);
    void Update(float amount) { FUN_142503660(&target, amount); }
    uint8_t              data[0x10];
    FUN_1406e08d0_Target target; // 0x10
};

// Reasoned: updates the part at 0x48 toward the target at 0x58.
struct FUN_1406e08d0_Owner
{
    void FUN_1406e08d0(float amount);

    uint8_t              unk00[0x48];
    FUN_1406e08d0_Part   part;   // 0x48 (its target at 0x58)
};

void FUN_1406e08d0_Owner::FUN_1406e08d0(float amount)
{
    part.Update(amount);
}
}   // namespace f4m_1406e08d0

// @f4 0x1406e08e0
namespace f4m_1406e08e0 {
// A 32-bit id (copied by its own constructor, so it is returned through memory).
struct FUN_1406e08e0_Id
{
    FUN_1406e08e0_Id(const FUN_1406e08e0_Id& o) : value(o.value) {}
    uint32_t value;
};

struct FUN_1406e08e0_Entry
{
    FUN_1406e08e0_Id id;
    uint8_t          unk04[0x14];
};

// Reasoned: the id of entry i (24-byte entries at 0x20).
struct FUN_1406e08e0_Table
{
    FUN_1406e08e0_Id FUN_1406e08e0(uint32_t index) const;

    uint8_t              unk00[0x20];
    FUN_1406e08e0_Entry* entries; // 0x20
};

FUN_1406e08e0_Id FUN_1406e08e0_Table::FUN_1406e08e0(uint32_t index) const
{
    return entries[index].id;
}
}   // namespace f4m_1406e08e0

// @f4 0x1406e0900
namespace f4m_1406e0900 {
void FUN_140e23040();

void FUN_1406e0900(void)
{
    FUN_140e23040();
    return;
}
}   // namespace f4m_1406e0900

// @f4 0x1406e0910
namespace f4m_1406e0910 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373daf0[];

uint8_t FUN_1406e0910(const void*, uint32_t index)
{
    return DAT_14373daf0[index].type;
}
}   // namespace f4m_1406e0910

// @f4 0x1406e0930
namespace f4m_1406e0930 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373db80[];

uint8_t FUN_1406e0930(const void*, uint32_t index)
{
    return DAT_14373db80[index].type;
}
}   // namespace f4m_1406e0930

// @f4 0x1406e0950
namespace f4m_1406e0950 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int FUN_1406e0950(UnkObject* self) {
    return self->unk12;
}
}   // namespace f4m_1406e0950

// @f4 0x1406e0960
namespace f4m_1406e0960 {
extern "C" uint8_t FUN_1406e0960(void* param_rcx);

uint8_t FUN_1406e0960(void* param_rcx) {
    struct UnkStruct {
        uint8_t unk00[0x83];
        uint8_t field_83;
    };

    UnkStruct* self = (UnkStruct*)param_rcx;
    uint8_t val = self->field_83;
    bool result = ((val & 0x3) == 1);

    return (uint8_t)result;
}
}   // namespace f4m_1406e0960

// @f4 0x1406e0980
namespace f4m_1406e0980 {
extern int DAT_145a05118;
extern unsigned char DAT_145a05110[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb9880();

void* FUN_1406e0980()
{
    if ((DAT_145a05118 & 1) == 0)
    {
        DAT_145a05118 = DAT_145a05118 | 1;
        FUN_141b41d40(DAT_145a05110, "Location");
        FUN_142936bcc(FUN_142bb9880);
    }
    return DAT_145a05110;
}
}   // namespace f4m_1406e0980

// @f4 0x1406e0a30
namespace f4m_1406e0a30 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373daf0[];

const char* FUN_1406e0a30(const void*, uint32_t index)
{
    return DAT_14373daf0[index].name;
}
}   // namespace f4m_1406e0a30

// @f4 0x1406e0a50
namespace f4m_1406e0a50 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373db80[];

const char* FUN_1406e0a50(const void*, uint32_t index)
{
    return DAT_14373db80[index].name;
}
}   // namespace f4m_1406e0a50

// @f4 0x1406e0a70
namespace f4m_1406e0a70 {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo DAT_14373daf8[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* FUN_1406e0a70(const void* object, uint32_t index)
{
    return DAT_14373daf8[index].name;
}
}   // namespace f4m_1406e0a70

// @f4 0x1406e0a90
namespace f4m_1406e0a90 {
extern "C" {
    extern void* DAT_14373db88[];
}

extern "C" void* FUN_1406e0a90(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373db88[index];
}
}   // namespace f4m_1406e0a90

// @f4 0x1406e0ab0
namespace f4m_1406e0ab0 {
// FUN_1406e0ab0: calls virtual function 1 of the object in entry a_index of the table DAT_14373daf8.
// src: reasoned (name unknown)
class Inner_1406e0ab0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e0ab0 {
    Inner_1406e0ab0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e0ab0 DAT_14373daf8[];

struct Object_1406e0ab0 {
    uint64_t unk00;  // 00

    void FUN_1406e0ab0(uint32_t a_index);
};

void Object_1406e0ab0::FUN_1406e0ab0(uint32_t a_index)
{
    DAT_14373daf8[a_index].object->Unk01();
}
}   // namespace f4m_1406e0ab0

// @f4 0x1406e0ad0
namespace f4m_1406e0ad0 {
// FUN_1406e0ad0: calls virtual function 1 of the object in entry a_index of the table DAT_14373db88.
// src: reasoned (name unknown)
class Inner_1406e0ad0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406e0ad0 {
    Inner_1406e0ad0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406e0ad0 DAT_14373db88[];

struct Object_1406e0ad0 {
    uint64_t unk00;  // 00

    void FUN_1406e0ad0(uint32_t a_index);
};

void Object_1406e0ad0::FUN_1406e0ad0(uint32_t a_index)
{
    DAT_14373db88[a_index].object->Unk01();
}
}   // namespace f4m_1406e0ad0

// @f4 0x1406e0af0
namespace f4m_1406e0af0 {
class IPackageDataAIWorldLocationHandle;
class BGSPackageDataRef;

// src: RTTI
class IPackageDataTypeCheck
{
public:
    virtual ~IPackageDataTypeCheck();
};

// src: RTTI
template <class Interface, class Data>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck
{
public:
    BGSPackageDataTypeCheck() {}
    virtual ~BGSPackageDataTypeCheck();
};

typedef BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef> LocationRefCheck;

// The function's static checker and its "initialised" flag, written out because a static local cannot be
// bound to these addresses by name.
extern LocationRefCheck DAT_145a053e0;
extern uint32_t         DAT_145a053e8;

void DAT_142bba2d0();                       // destroys the checker at exit
int  FUN_142936bcc(void (*function)());     // atexit

// Returns the type check for world-location packages given a reference (built on first use).
IPackageDataTypeCheck* FUN_1406e0af0()
{
    if (!(DAT_145a053e8 & 1))
    {
        DAT_145a053e8 |= 1;
        DAT_145a053e0.BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataRef>::BGSPackageDataTypeCheck();
        FUN_142936bcc(DAT_142bba2d0);
    }
    return &DAT_145a053e0;
}
}   // namespace f4m_1406e0af0

// @f4 0x1406e0b60
namespace f4m_1406e0b60 {
class BSFixedString;
extern BSFixedString DAT_145a03130;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFollowParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes> {
public:
    virtual const BSFixedString& FUN_1406e0b60() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>::FUN_1406e0b60() const
{
    return DAT_145a03130;
}
}   // namespace f4m_1406e0b60

// @f4 0x1406e0b70
namespace f4m_1406e0b70 {
class BSFixedString;
extern BSFixedString DAT_145a03138;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureFollowToParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes> {
public:
    virtual const BSFixedString& FUN_1406e0b70() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>::FUN_1406e0b70() const
{
    return DAT_145a03138;
}
}   // namespace f4m_1406e0b70

// @f4 0x1406e0b80
namespace f4m_1406e0b80 {
class BSFixedString;
extern BSFixedString DAT_145a03140;

class BGSProcedureFollowExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406e0b80() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState>::FUN_1406e0b80() const
{
    return DAT_145a03140;
}
}   // namespace f4m_1406e0b80

// @f4 0x1406e0b90
namespace f4m_1406e0b90 {
// src: reasoned name

extern unsigned char DAT_145a03130[];

void* FUN_1406e0b90()
{
    return DAT_145a03130;
}
}   // namespace f4m_1406e0b90

// @f4 0x1406e0ba0
namespace f4m_1406e0ba0 {
// src: reasoned name

extern unsigned char DAT_145a03138[];

void* FUN_1406e0ba0()
{
    return DAT_145a03138;
}
}   // namespace f4m_1406e0ba0

// @f4 0x1406e0bb0
namespace f4m_1406e0bb0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
};


void FUN_1406e0bb0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s14();
    return;
}
}   // namespace f4m_1406e0bb0

// @f4 0x1406e0bc0
namespace f4m_1406e0bc0 {
struct Point3_1406e0bc0
{
    float x;
    float y;
    float z;
};

struct Transform_1406e0bc0
{
    char pad00[0x10];
    Point3_1406e0bc0 position;
    float rotationX;
    float rotationY;
    float rotationZ;
    float scale;
};

void FUN_1406e0bc0(Transform_1406e0bc0* transform, float rotX, float rotY, float rotZ, const Point3_1406e0bc0* position, float scale)
{
    transform->rotationX = rotX;
    transform->rotationY = rotY;
    transform->rotationZ = rotZ;
    transform->position = *position;
    transform->scale = scale;
}
}   // namespace f4m_1406e0bc0

// @f4 0x1406e0c00
namespace f4m_1406e0c00 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void FUN_1406e0c00(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s13();
    return;
}
}   // namespace f4m_1406e0c00

// @f4 0x1406e0c10
namespace f4m_1406e0c10 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406e0c10(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406e0c10

// @f4 0x1406e0c30
namespace f4m_1406e0c30 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406e0c30(void **item);
};

bool HolderStub::FUN_1406e0c30(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406e0c30

// @f4 0x1406e0c70
namespace f4m_1406e0c70 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406e0c70(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406e0c70

// @f4 0x1406e0c80
namespace f4m_1406e0c80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406e0c80(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406e0c80

// @f4 0x1406e0cd0
namespace f4m_1406e0cd0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1406e0cd0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1406e0cd0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1406e0cd0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1406e0cd0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1406e0cd0(void* context, Entry1406e0cd0** item)
{
    EntryManager1406e0cd0* manager = DAT_1458cd0a0;
    Entry1406e0cd0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1406e0cd0

// @f4 0x1406e0d20
namespace f4m_1406e0d20 {
// src: RTTI .?AVBGSProcedureForceGreet@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureForceGreet {
public:
    virtual uint32_t FUN_1406e0d20();  // vtable slot 17
    virtual bool FUN_1406e19d0();  // vtable slot 26
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureForceGreet::FUN_1406e0d20()
{
    return 3;
}
}   // namespace f4m_1406e0d20

// @f4 0x1406e0d30
namespace f4m_1406e0d30 {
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

extern BSFixedString_1406e8500 DAT_145a030d8;

struct BGSProcedureLock_1406e8500 { void* pad[7]; IProcedureTreeExecState_1406e8500* FUN_1406e0d30(); };
IProcedureTreeExecState_1406e8500* BGSProcedureLock_1406e8500::FUN_1406e0d30()
{
    unsigned int uiHash;
    IProcedureTreeExecState_1406e8500* pState = 0;
    const FactoryEntry_1406e8500* pEntry = FUN_1406bf130().FindEntry(DAT_145a030d8, uiHash);
    if (pEntry)
    {
        IBSTCreator_1406e8500* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace f4m_1406e0d30

// @f4 0x1406e0dd0
namespace f4m_1406e0dd0 {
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

extern void* DAT_145a030d8;

bool FUN_1406e0dd0(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == DAT_145a030d8;
}
}   // namespace f4m_1406e0dd0

// @f4 0x1406e0e00
namespace f4m_1406e0e00 {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class Actor
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
    uint8_t unk30[0x300 - 0x30];
    void* currentProcess; // 0x300
};

template <class T>
struct NiPointerHolder
{
    T* ptr;

    void Release()
    {
        ptr->handleRef.DecRefCount();
    }
};

class TESPackage;
class IAIWorldLocation;
class IPackageDataAIWorldLocationHandle;

struct BGSProcessParams
{
    Actor* actor;        // 0x00
    uint64_t unk08;      // 0x08
    TESPackage* package; // 0x10
};

struct IProcedureTreeExecState
{
    virtual ~IProcedureTreeExecState();
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;

    TESPackage* GetPackage() const { return rParams.package; }
};

struct BGSProcedureDialogueActivateExecState : IProcedureTreeExecState
{
    const IAIWorldLocation* loc1; // 0x08
    const IAIWorldLocation* loc2; // 0x10
    uint64_t unk18;               // 0x18
    uint32_t targetHandle;        // 0x20
    uint32_t pad24;
    void* topic;                  // 0x28
    uint64_t unk30;               // 0x30
    bool active;                  // 0x38

    void Process(BGSProcessContext& arContext);
};

struct TopicParam
{
    uint64_t unk00;
    uint64_t unk08;
    void* topic; // 0x10
};

struct MenuTopicManager
{
    uint8_t unk00[0x5a];
    bool forceGreet; // 0x5a
};

extern uint32_t DAT_145aa4390;
extern MenuTopicManager* DAT_1458ceb30;

bool FUN_140023740(uint32_t& handle, Actor*& outActor);
TopicParam* FUN_1406c09e0(const void* paramArray, uint32_t index, TESPackage* package);

class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void InitExecState(BGSProcessContext& arContext) const;

    IPackageDataAIWorldLocationHandle* AllocateLocation(
        BGSProcessContext& arContext,
        uint32_t paramIndex,
        const IAIWorldLocation*& outLocation) const;

    uint64_t paramArray[6]; // +0x08
};

class BGSProcedureForceGreet : public BGSProcedureBase
{
public:
    virtual void InitExecState(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406e0e00
void BGSProcedureForceGreet::InitExecState(BGSProcessContext& arContext) const
{
    if (arContext.rParams.actor->currentProcess)
    {
        BGSProcedureDialogueActivateExecState& state =
            static_cast<BGSProcedureDialogueActivateExecState&>(arContext.rExecState);

        Actor* sptarget = 0;
        FUN_140023740(state.targetHandle, sptarget);
        NiPointerHolder<Actor> target = { sptarget };
        if (target.ptr)
        {
            state.Process(arContext);
            target.Release();
        }
        else
        {
            state.targetHandle = DAT_145aa4390;
            AllocateLocation(arContext, 1, state.loc1);
            AllocateLocation(arContext, 2, state.loc2);
            state.active = true;
            TopicParam* param = FUN_1406c09e0(&paramArray, 0, arContext.GetPackage());
            state.topic = param->topic;
            DAT_1458ceb30->forceGreet = true;
        }
    }
}
}   // namespace f4m_1406e0e00

// @f4 0x1406e0f00
namespace f4m_1406e0f00 {
extern "C" void FUN_140716ee0(void* self, void* ptr);

struct VTable_1406c97c0 {
    uint64_t unk_field_1[9];
    void* (__fastcall* func48)(void* self);
};

struct Obj_1406c97c0 {
    VTable_1406c97c0* vtable;
};

struct Inner_1406c97c0 {
    uint64_t unk_field_2;
    void* ptr;
};

struct Arg_1406c97c0 {
    uint64_t unk_field_3;
    Inner_1406c97c0* inner;
};

extern "C" void FUN_1406e0f00(Obj_1406c97c0* self, Arg_1406c97c0* arg, void* out)
{
    Inner_1406c97c0* inner = arg->inner;
    if (inner->ptr == nullptr) {
        self->vtable->func48(self);
    }
    void* ptr = inner->ptr;
    if (ptr != nullptr) {
        FUN_140716ee0(out, ptr);
    }
}
}   // namespace f4m_1406e0f00

// @f4 0x1406e0f40
namespace f4m_1406e0f40 {
// addr: 0x1406e0f40
// src: reasoned name, force greet procedure process from PC_PDB_2019 0x1406e0f40

struct HandleObject_1406e0f40
{
    void* vtbl;
    unsigned int uiHandleBits;
};

struct HandleEntry_1406e0f40
{
    unsigned int uiBits;
    unsigned int uiPad;
    HandleObject_1406e0f40* pObject;
};

extern HandleEntry_1406e0f40 DAT_1438cd030[];

struct ObjectRefHandle_1406e0f40
{
    unsigned int uiHandle;
    bool IsValid() const
    {
        unsigned int idx = uiHandle & 0x1fffff;
        HandleEntry_1406e0f40& e = DAT_1438cd030[idx];
        unsigned int bits = e.uiBits;
        if ((bits & 0x4000000) && !((uiHandle ^ bits) & 0x3e00000))
            return (e.pObject->uiHandleBits >> 11) == idx;
        return false;
    }
};

class BGSProcessContext_1406e0f40;

class BGSProcedureDialogueActivateExecState_1406e0f40
{
public:
    char pad00[0x20];
    ObjectRefHandle_1406e0f40 hActorToSpeakTo;  // 0x20
};

void FUN_1406c9e20(BGSProcedureDialogueActivateExecState_1406e0f40* pState, BGSProcessContext_1406e0f40& arContext);

struct ProcessOwner_1406e0f40
{
    char pad00[0x300];
    void* pField300;  // 0x300
};

struct BGSProcessParams_1406e0f40
{
    ProcessOwner_1406e0f40* pOwner;
};

class BGSProcessContext_1406e0f40
{
public:
    BGSProcessParams_1406e0f40* pParams;
    BGSProcedureDialogueActivateExecState_1406e0f40* pExecState;
};

class BGSProcedureForceGreet_1406e0f40
{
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
    virtual void Prepare(BGSProcessContext_1406e0f40& arContext);
    void FUN_1406e0f40(BGSProcessContext_1406e0f40& arContext);
};

void BGSProcedureForceGreet_1406e0f40::FUN_1406e0f40(BGSProcessContext_1406e0f40& arContext)
{
    if (arContext.pParams->pOwner->pField300)
    {
        BGSProcedureDialogueActivateExecState_1406e0f40* pState = arContext.pExecState;
        if (pState->hActorToSpeakTo.IsValid())
        {
            FUN_1406c9e20(pState, arContext);
            return;
        }
        Prepare(arContext);
        if (pState->hActorToSpeakTo.IsValid())
            FUN_1406c9e20(pState, arContext);
    }
}
}   // namespace f4m_1406e0f40
