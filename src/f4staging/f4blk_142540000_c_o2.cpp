// src/f4staging/f4blk_142540000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14254c400
namespace f4m_14254c400 {
// MovementPathManagerAgentAvoidBox::ProcessDoorOnPath  // src: PDB 1.10.155

struct BSPathingDoor;
struct BSPathingLockData;
struct BSPathingSolution;
struct IMovementQueryPathFollowing;
struct IMovementControllerRegisterInterface;
struct IMovementMessageInterface;
struct MovementMessageActivateDoor;

// BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
template <class T>
struct BSTSmartPointer
{
    T* pPtr;
};

struct BSPathingDoor  // src: PDB 1.10.155
{
    void** __vftable;   // 0x00
    long uiRefCount;    // 0x08  BSIntrusiveRefCounted
};

struct BSPathingLockData  // src: PDB 1.10.155
{
    void** __vftable;   // 0x00
};

struct IMovementQueryPathFollowing  // src: PDB 1.10.155
{
    void** __vftable;   // 0x00
};

struct IMovementControllerRegisterInterface  // src: PDB 1.10.155
{
    void** __vftable;   // 0x00
};

struct IMovementMessageInterface  // src: PDB 1.10.155
{
    void** __vftable;   // 0x00
};

struct MovementMessageActivateDoor  // src: PDB 1.10.155
{
    void** __vftable;       // 0x00
    long uiRefCount;        // 0x08  BSIntrusiveRefCounted
    char pad_0x0c[0x14];    // 0x0c
};

// anonymous-namespace node visitor that reports whether the path crosses the door  // src: PDB 1.10.155
struct IsTeleportDoorOnPath
{
    void** __vftable;                       // 0x00
    BSTSmartPointer<BSPathingDoor>* rspDoor; // 0x08
    bool bIsDoorOnPath;                      // 0x10
};

struct MovementPathManagerAgentAvoidBox  // src: PDB 1.10.155
{
    void* __vftable;                                        // 0x00
    char pad_0x08[0x20];
    IMovementControllerRegisterInterface* pRegisterInterface;// 0x28
    char pad_0x30[0x68];
    BSTSmartPointer<BSPathingDoor> spLastDoor;               // 0x98
    BSTSmartPointer<BSPathingLockData> spLockData;           // 0xa0
    BSTSmartPointer<BSPathingSolution> spPathingSolution;     // 0xa8
    bool bCanOpenDoors;                                      // 0xb0
};

extern void* DAT_143035080[];   // IsTeleportDoorOnPath vtable
extern char DAT_1465946a0[];    // IMovementMessageInterface::TypeString
extern void FUN_142503be0(void* pVisitor);  // IMovementQueryPathFollowing::INodeVisitor::~INodeVisitor
extern MovementMessageActivateDoor* FUN_142534da0(void* pMem, BSTSmartPointer<BSPathingDoor>* aspDoor);  // MovementMessageActivateDoor::MovementMessageActivateDoor
extern void FUN_1407455f0(BSTSmartPointer<BSPathingDoor>* spThis, BSTSmartPointer<BSPathingDoor>* aspDoor);  // BSTSmartPointer<BSPathingDoor,...>::operator=
extern void* FUN_1400030d0(unsigned __int64 uiSize);  // operator new

bool FUN_14254c400(MovementPathManagerAgentAvoidBox* this_,
                   BSTSmartPointer<BSPathingDoor>* aspDoor,
                   IMovementQueryPathFollowing* apPathFollowing)
{
    bool bResult = false;
    if (aspDoor->pPtr != nullptr
        && ((bool(__fastcall*)(BSPathingDoor*))aspDoor->pPtr->__vftable[7])(aspDoor->pPtr)
        && aspDoor->pPtr != this_->spLastDoor.pPtr
        && this_->bCanOpenDoors)
    {
        bool commandMode = false;
        float ignoreCost = 0.0f;
        if (this_->spLockData.pPtr == nullptr
            || (((bool(__fastcall*)(BSPathingLockData*, BSTSmartPointer<BSPathingDoor>*, float*, bool*))this_->spLockData.pPtr->__vftable[2])(
                    this_->spLockData.pPtr, aspDoor, &ignoreCost, &commandMode)
                && (!commandMode || this_->spLockData.pPtr == nullptr)))
        {
            BSTSmartPointer<BSPathingDoor> spDoorHit;
            spDoorHit.pPtr = nullptr;
            bool bActivate = !((bool(__fastcall*)(BSPathingDoor*, BSTSmartPointer<BSPathingDoor>*))aspDoor->pPtr->__vftable[16])(
                                 aspDoor->pPtr, &spDoorHit);
            if (!bActivate && apPathFollowing != nullptr)
            {
                IsTeleportDoorOnPath isDoorOnPath;
                isDoorOnPath.__vftable = DAT_143035080;
                isDoorOnPath.rspDoor = aspDoor;
                isDoorOnPath.bIsDoorOnPath = false;
                ((void(__fastcall*)(IMovementQueryPathFollowing*, IsTeleportDoorOnPath*))apPathFollowing->__vftable[25])(
                    apPathFollowing, &isDoorOnPath);
                if (isDoorOnPath.bIsDoorOnPath)
                    bActivate = true;
                FUN_142503be0(&isDoorOnPath);
            }
            if (bActivate)
            {
                IMovementControllerRegisterInterface* pRegisterInterface = this_->pRegisterInterface;
                if (pRegisterInterface != nullptr)
                {
                    IMovementMessageInterface* pMessageInterface = (IMovementMessageInterface*)(
                        ((void*(__fastcall*)(IMovementControllerRegisterInterface*, const void*))pRegisterInterface->__vftable[3])(
                            pRegisterInterface, DAT_1465946a0));
                    if (pMessageInterface != nullptr)
                    {
                        MovementMessageActivateDoor* pMessage = nullptr;
                        void* pMem = FUN_1400030d0(sizeof(MovementMessageActivateDoor));
                        if (pMem != nullptr)
                        {
                            pMessage = FUN_142534da0(pMem, aspDoor);
                            if (pMessage != nullptr)
                                _InterlockedIncrement(&pMessage->uiRefCount);
                        }
                        BSTSmartPointer<MovementMessageActivateDoor> spMessage;
                        spMessage.pPtr = pMessage;
                        if (pMessage != nullptr)
                            _InterlockedIncrement(&pMessage->uiRefCount);
                        ((void(__fastcall*)(IMovementMessageInterface*, BSTSmartPointer<MovementMessageActivateDoor>*))pMessageInterface->__vftable[2])(
                            pMessageInterface, &spMessage);
                        MovementMessageActivateDoor* pSent = spMessage.pPtr;
                        if (pSent != nullptr && _InterlockedDecrement(&pSent->uiRefCount) == 0)
                            ((void(__fastcall*)(MovementMessageActivateDoor*, int))pSent->__vftable[0])(pSent, 1);
                        FUN_1407455f0(&this_->spLastDoor, aspDoor);
                        bResult = true;
                        if (pMessage != nullptr && _InterlockedDecrement(&pMessage->uiRefCount) == 0)
                            ((void(__fastcall*)(MovementMessageActivateDoor*, int))pMessage->__vftable[0])(pMessage, 1);
                    }
                }
            }
            BSPathingDoor* pHit = spDoorHit.pPtr;
            if (pHit != nullptr && _InterlockedDecrement(&pHit->uiRefCount) == 0)
                ((void(__fastcall*)(BSPathingDoor*, int))pHit->__vftable[0])(pHit, 1);
        }
    }
    return bResult;
}
}   // namespace f4m_14254c400

// @f4 0x14254c660
namespace f4m_14254c660 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_14254c660(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14254c660

// @f4 0x14254c6e0
namespace f4m_14254c6e0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source14254c6e0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_14254c6e0(Source14254c6e0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_14254c6e0

// @f4 0x14254c700
namespace f4m_14254c700 {
// FUN_14254c700: writes an object to a stream: its 32-bit type (the object's virtual at +8) through the stream's
// virtual at +0x20, then the object itself (its virtual at +0x18); for no object only a 0 is written. Always returns
// true. The stream and the object are private stand-ins with their virtuals named by offset.

class SaveStream
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t value);   // writes a 32-bit value
};

class SavedObject
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008();             // the object's type
    virtual void unknown010();
    virtual void unknown018(SaveStream& stream);   // writes the object
};

bool FUN_14254c700(SaveStream& stream, SavedObject* const& object)
{
    if (object)
    {
        uint32_t type = object->unknown008();
        stream.unknown020(type);
        object->unknown018(stream);
    }
    else
    {
        stream.unknown020(0);
    }
    return true;
}
}   // namespace f4m_14254c700

// @f4 0x14254c770
namespace f4m_14254c770 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentAvoidBox;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPathManagerAgentAvoidBox, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPathManagerAgentAvoidBox, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_14254c770

// @f4 0x14254c7c0
namespace f4m_14254c7c0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentAvoidBox;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_14254c7c0

// @f4 0x14254c810
namespace f4m_14254c810 {
// Vtables stored into the object during construction.
extern void* DAT_143034f58;
extern void* DAT_143034f98;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_14254c810(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143034f58;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_143034f98;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_14254c810

// @f4 0x14254c940
namespace f4m_14254c940 {
// Base constructor.  src: reasoned name
void FUN_142488da0(void* self);

// Bounds object with a per-axis limit.  src: reasoned name
struct AxisBounds {
    char pad000[0x30];
    float limitX;   // +0x30
    float limitY;   // +0x34
    float limitZ;   // +0x38
};

// Initialises the bounds with an unclamped limit on every axis.  src: reasoned name
AxisBounds* FUN_14254c940(AxisBounds* self)
{
    FUN_142488da0(self);
    self->limitX = 3.402823466e+38F;
    self->limitY = 3.402823466e+38F;
    self->limitZ = 3.402823466e+38F;
    return self;
}
}   // namespace f4m_14254c940

// @f4 0x14254ca60
namespace f4m_14254ca60 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_14254ca60(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_14254ca60

// @f4 0x14254cc90
namespace f4m_14254cc90 {
// src: RTTI
class TESObjectREFR;

struct Object_14254cc90 {
    bool IsForDoor(TESObjectREFR* const& arDoor) const { return door == arDoor; }

    char pad0[0x10];
    TESObjectREFR* door;
};

struct MovementMessagePtr_14254cc90 {
    Object_14254cc90* operator->() const { return pointer; }

    Object_14254cc90* pointer;
};

// src: PC_PDB_2019 BSPathingNode
class BSPathingNode {
public:
    bool IsTeleportDoorNode() const;  // src: PC_PDB_2019 0x1424cb060

    char location[0x30];
    MovementMessagePtr_14254cc90 spActionAtNode;
};

namespace BSContainer {
// src: PC_PDB_2019 0x14254cc90
enum ForEachResult {
    kStop,
    kContinue
};
}

namespace {
// src: PC_PDB_2019 0x14254cc90
class IsTeleportDoorOnPath {
public:
    virtual void unk00();
    virtual BSContainer::ForEachResult operator()(const BSPathingNode& arNode, float, float);

    TESObjectREFR* const& door;
    bool found;
};

// src: PC_PDB_2019 0x14254cc90
BSContainer::ForEachResult IsTeleportDoorOnPath::operator()(const BSPathingNode& arNode, float, float) {
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (arNode.IsTeleportDoorNode()) {
        result = BSContainer::kStop;
        found = arNode.spActionAtNode->IsForDoor(door);
    }
    return result;
}
}
}   // namespace f4m_14254cc90

// @f4 0x14254cdc0
namespace f4m_14254cdc0 {
class MovementAgent;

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
//   AutoRegisterCreator<MovementPathManagerAgentAvoidBox, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementPathManagerAgentAvoidBox_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14254cdc0

// @f4 0x14254ce10
namespace f4m_14254ce10 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14254ce10(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14254ce10(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254ce10

// @f4 0x14254ce60
namespace f4m_14254ce60 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_14254ce60(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14254ce60(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14254ce60

// @f4 0x14254ceb0
namespace f4m_14254ceb0 {
class MovementAgent;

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
//   BSTDerivedCreator<MovementPathManagerAgentAvoidBox, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementPathManagerAgentAvoidBox_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14254ceb0

// @f4 0x14254cf00
namespace f4m_14254cf00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142503be0(void*, int);

void* FUN_14254cf00(void* apArg1, int apArg2)
{
    FUN_142503be0(apArg1, apArg2);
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
}   // namespace f4m_14254cf00

// @f4 0x14254cf60
namespace f4m_14254cf60 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct PathFollowingNodeVisitor
{
    void FUN_142503be0();
    PathFollowingNodeVisitor* FUN_14254cf60(uint32_t flags);
};

PathFollowingNodeVisitor* PathFollowingNodeVisitor::FUN_14254cf60(uint32_t flags)
{
    FUN_142503be0();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14254cf60

// @f4 0x14254cfc0
namespace f4m_14254cfc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14254b2c0(void*, int);

void* FUN_14254cfc0(void* apArg1, int apArg2)
{
    FUN_14254b2c0(apArg1, apArg2);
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
}   // namespace f4m_14254cfc0
