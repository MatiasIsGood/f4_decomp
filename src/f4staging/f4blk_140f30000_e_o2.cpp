// src/f4staging/f4blk_140f30000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x140f3e300
namespace f4m_140f3e300 {
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(&apPtr->uiRefCount);
        T* pOld = pPtr;
        if (pOld != apPtr)
        {
            pPtr = apPtr;
            apPtr = pOld;
        }
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

class BSPathingAvoidNode;
class BSTArrayHeapAllocator;

template <class T, class Allocator>
class BSTArrayRefCounted
{
public:
    void DecRefCount();
};

struct BSPathingRestrictions
{
    BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>* pAvoidNodes;   // +00
};

struct BSPathingSearchParameters
{
    char pad00[0x10];
};

struct BSPathingActorAttributes
{
    float fUnk00;                     // +00
    char pad04[0x1c - 0x04];
    char cUnk1C;                      // +1C
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyInto(BSPathingRequest* apRequest) const;   // name is a guess

    char pad10[0x98 - 0x10];
    BSPathingRestrictions Restrictions;            // +98
    char padA0[0xb0 - 0xa0];
    BSPathingSearchParameters SearchParameters;    // +B0
    BSPathingActorAttributes ActorAttributes;      // +C0
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key Key;
        Creator* pValue;
        Entry* pNext;
    };

    __forceinline Entry* Find(Key aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    char pad00[0xc];
    unsigned int uiCapacity;          // +0C
    char pad10[0x18 - 0x10];
    Entry* pSentinel;                 // +18
    char pad20[0x620 - 0x20];
    Entry* pEntries;                  // +620
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingRequest>, 64, BSTSingletonImplicit> PathingRequestFactory;

extern "C" const float DAT_143799ed0;

class MovementPlannerAgentWarp
{
private:
    bool BuildForwardRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspOutRequest, const BSPathingRequest& arPreviousRequest);
};

// src: PC_PDB_2019 0x140f3e300
bool MovementPlannerAgentWarp::BuildForwardRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspOutRequest, const BSPathingRequest& arPreviousRequest)
{
    const unsigned int uiType = arPreviousRequest.GetType();
    BSPathingRequest* pRequest = 0;
    const PathingRequestFactory::Entry* pEntry = BSTSingletonImplicit<PathingRequestFactory>::QInstance().Find(uiType);
    if (pEntry)
    {
        const IBSTCreator<BSPathingRequest>* pCreator = pEntry->pValue;
        if (pCreator)
            pRequest = pCreator->Create();
    }
    aspOutRequest = pRequest;

    const bool bResult = aspOutRequest.get() != 0;
    if (bResult)
    {
        arPreviousRequest.CopyInto(aspOutRequest.get());
        BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>*& rpAvoidNodes = aspOutRequest->Restrictions.pAvoidNodes;
        if (rpAvoidNodes)
        {
            BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>* pAvoidNodes = rpAvoidNodes;
            rpAvoidNodes = 0;
            pAvoidNodes->DecRefCount();
        }
        aspOutRequest->ActorAttributes.fUnk00 = DAT_143799ed0;
        aspOutRequest->ActorAttributes.cUnk1C = 11;
    }
    return bResult;
}
}   // namespace f4m_140f3e300

// @f4 0x140f3e450
namespace f4m_140f3e450 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f3e450(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3e450

// @f4 0x140f3e4d0
namespace f4m_140f3e4d0 {
// FUN_140f3e4d0: visitor body. Registers each visited item under the visitor's ID in the
// global table. Returns false.

struct RegistryTable
{
    void FUN_140006a20(void* a_item, unsigned int a_id);
};

struct GlobalRegistry
{
    unsigned char pad000[0x200];
    RegistryTable table;
};

extern GlobalRegistry* DAT_1438ccfd0;

struct RegisterItemsVisitor
{
    bool FUN_140f3e4d0(void** a_item);

    unsigned int id;
};

bool RegisterItemsVisitor::FUN_140f3e4d0(void** a_item)
{
    void* item = *a_item;
    if (item) {
        DAT_1438ccfd0->table.FUN_140006a20(item, id);
    }
    return false;
}
}   // namespace f4m_140f3e4d0

// @f4 0x140f3e560
namespace f4m_140f3e560 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f3e560(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f3e560

// @f4 0x140f3e580
namespace f4m_140f3e580 {
extern unsigned __int64 DAT_1438ccfd8;

// Forces an entry into the static tri-shape database. // src: PDB 1.10.155
extern "C" void FUN_140004050(unsigned __int64 aSingleton, void* aHandle);

// src: PDB 1.10.155  <lambda_2b1331f66542bc670ec6de51c5a9399c>::<helper_func_cdecl>
char FUN_140f3e580(void* aHandle) {
    FUN_140004050(DAT_1438ccfd8, aHandle);
    return 1;
}
}   // namespace f4m_140f3e580

// @f4 0x140f3e5d0
namespace f4m_140f3e5d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f3e5d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f3e5d0

// @f4 0x140f3e620
namespace f4m_140f3e620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f3e620(ManagedObject* const& object)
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
}   // namespace f4m_140f3e620

// @f4 0x140f3e6a0
namespace f4m_140f3e6a0 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0xc];
	float f18;
	float f1c;
	unsigned int u20;
};



unsigned int FUN_140f3e6a0(Object* apThis, Arg1* apArg1, float afArg2, float afArg3, unsigned int auiArg4)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm38(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm38, v0, 0x24);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->f18 = afArg2;
	v2->f1c = afArg3;
	v2->u20 = (unsigned int)auiArg4;
	}
	}
	return v1;
}
}   // namespace f4m_140f3e6a0

// @f4 0x140f3e750
namespace f4m_140f3e750 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

class BSPathingAvoidNode {
public:
    enum AVOID_NODE_TYPE : int;
private:
    NiPoint3 Point1, Point2;
    float fRadius, fCost;
    AVOID_NODE_TYPE eType;
public:
    BSPathingAvoidNode(const NiPoint3& point, float radius, float cost, AVOID_NODE_TYPE type)
        : Point1(point), fRadius(radius), fCost(cost), eType(type) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1, P2 aP2, P3 aP3);
};

template<> template<>
// src: PC_PDB_2019 0x140f3e750
void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::ConstructItems<const NiPoint3&, float, float, BSPathingAvoidNode::AVOID_NODE_TYPE>(
    unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0, float aP1, float aP2, BSPathingAvoidNode::AVOID_NODE_TYPE aP3)
{
    BSPathingAvoidNode* next = static_cast<BSPathingAvoidNode*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingAvoidNode(aP0, aP1, aP2, aP3);
}
}   // namespace f4m_140f3e750

// @f4 0x140f3e8b0
namespace f4m_140f3e8b0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source140f3e8b0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_140f3e8b0(Source140f3e8b0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_140f3e8b0

// @f4 0x140f3e8e0
namespace f4m_140f3e8e0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPlannerAgentWarp;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent > {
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
class AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_140f3e8e0

// @f4 0x140f3e930
namespace f4m_140f3e930 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPlannerAgentWarp;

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
AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_140f3e930

// @f4 0x140f3e980
namespace f4m_140f3e980 {
// Vtables stored into the object during construction.
extern void* DAT_142d489e0;
extern void* DAT_142d48a20;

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
CreatorObject* FUN_140f3e980(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142d489e0;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_142d48a20;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_140f3e980

// @f4 0x140f3eac0
namespace f4m_140f3eac0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentWarp;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementPlannerAgentWarp@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3eac0

// @f4 0x140f3eb10
namespace f4m_140f3eb10 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentWarp;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3eb10

// @f4 0x140f3eb60
namespace f4m_140f3eb60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentWarp;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementPlannerAgentWarp@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementPlannerAgentWarp@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp> : public AutoRegisterCreator<MovementPlannerAgentWarp, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3eb60

// @f4 0x140f3ebb0
namespace f4m_140f3ebb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementPlannerAgentWarp;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentWarp@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3ebb0

// @f4 0x140f3ec00
namespace f4m_140f3ec00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementSetWarp, vtable slot 0 is its scalar deleting destructor)
class IMovementSetWarp
{
public:
	virtual ~IMovementSetWarp() { FUN_1424ef0d0(this); }

	void* FUN_140f3ec00(unsigned int flags);
};

void* IMovementSetWarp::FUN_140f3ec00(unsigned int flags)
{
	this->IMovementSetWarp::~IMovementSetWarp();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f3ec00

// @f4 0x140f3ec60
namespace f4m_140f3ec60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementPlannerAgentWarp;

void FUN_140f3cc70(MovementPlannerAgentWarp* object);  // MovementPlannerAgentWarp's destructor

// src: RTTI (slot 0 of MovementPlannerAgentWarp's vtable, .?AVMovementPlannerAgentWarp@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementPlannerAgentWarp* object, unsigned int flags)
{
    FUN_140f3cc70(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3ec60

// @f4 0x140f3ecc0
namespace f4m_140f3ecc0 {
struct Obj {
    char m_pad[0xa0];
    unsigned char m_value;
};

void FUN_140f3ecc0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140f3ecc0

// @f4 0x140f3ecd0
namespace f4m_140f3ecd0 {
class MemoryManager;
class MovementPlannerAgentWarp;
class MovementAgent;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MovementPlannerAgentWarp* FUN_140f3cb00(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent> {
public:
    virtual ~BSTDerivedCreator();
    virtual MovementPlannerAgentWarp* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MovementPlannerAgentWarp* BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xc8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140f3cb00(storage);
    }
    return nullptr;
}
}   // namespace f4m_140f3ecd0

// @f4 0x140f3ed20
namespace f4m_140f3ed20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementPlannerAgentWarp;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementPlannerAgentWarp, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f3ed20

// @f4 0x140f3ed40
namespace f4m_140f3ed40 {
// src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode
{
public:
    unsigned __int64 data[7];
};

struct NodeArray_140f3ed40
{
    unsigned int capacity;
    union
    {
        BSVirtualPathingNode* heap;
        char local[2 * sizeof(BSVirtualPathingNode)];
    } storage;
    unsigned int size;

    const BSVirtualPathingNode* QBuffer() const
    {
        return (capacity & 0x80000000) ? reinterpret_cast<const BSVirtualPathingNode*>(storage.local) : storage.heap;
    }

    const BSVirtualPathingNode& operator[](unsigned int index) const { return QBuffer()[index]; }
};

// src: RTTI
class BSPathingSolution
{
public:
    unsigned int refCount;
    NodeArray_140f3ed40 VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;

    const BSVirtualPathingNode* GetLastLoadedVirtualNode() const;
};

// src: PC_PDB_2019 0x140f3ed40
const BSVirtualPathingNode* BSPathingSolution::GetLastLoadedVirtualNode() const
{
    if (iFirstLoadedVirtualNodeIndex >= 0)
        return &VirtualPathingNodes[iFirstLoadedVirtualNodeIndex];
    return 0;
}
}   // namespace f4m_140f3ed40

// @f4 0x140f3ed70
namespace f4m_140f3ed70 {
struct Elem_140f3ed70 {
    char data[0x38];
};

#pragma pack(push, 4)
struct Holder_140f3ed70 {
    char pad0[8];
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t pad1;
    union {
        char inlineData[0x7c];
        Elem_140f3ed70* external;
    };
    uint32_t index;

    Elem_140f3ed70* Current()
    {
        Elem_140f3ed70* result = 0;
        if ((int32_t)index >= 0) {
            Elem_140f3ed70* base;
            if (isLocal) {
                base = (Elem_140f3ed70*)inlineData;
            } else {
                base = external;
            }
            result = &base[index];
        }
        return result;
    }
};

#pragma pack(pop)

Elem_140f3ed70* FUN_140f3ed70(Holder_140f3ed70* self)
{
    return self->Current();
}
}   // namespace f4m_140f3ed70

// @f4 0x140f3eda0
namespace f4m_140f3eda0 {
void* FUN_140f3eda0(void* value)
{
    return value;
}
}   // namespace f4m_140f3eda0

// @f4 0x140f3edb0
namespace f4m_140f3edb0 {
struct Object_140f3edb0
{
    uint32_t FUN_140f3edb0() const;

    uint8_t unk00[0x18];
    uint32_t unkBits : 10; // 0x18
    uint32_t flag : 1;    // bit 10
};

// Returns flag bit 10.
uint32_t Object_140f3edb0::FUN_140f3edb0() const
{
    return flag;
}
}   // namespace f4m_140f3edb0

// @f4 0x140f3edc0
namespace f4m_140f3edc0 {
struct Obj {
    char m_pad_0x0[0xd8];
    unsigned m_value;
};

unsigned FUN_140f3edc0(Obj* self) { return (self->m_value >> 10) & 1; }
}   // namespace f4m_140f3edc0

// @f4 0x140f3edd0
namespace f4m_140f3edd0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140f3edd0(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f3edd0

// @f4 0x140f3edf0
namespace f4m_140f3edf0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140f3edf0(void **item);
};

bool HolderStub::FUN_140f3edf0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f3edf0

// @f4 0x140f3ee30
namespace f4m_140f3ee30 {
// FUN_140f3ee30: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f3ee30 { int value; };
Self140f3ee30* FUN_140f3ee30(Self140f3ee30* self, Self140f3ee30* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f3ee30

// @f4 0x140f3ee40
namespace f4m_140f3ee40 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f3ee40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3ee40

// @f4 0x140f3ee90
namespace f4m_140f3ee90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f3ee90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f3ee90

// @f4 0x140f3ef40
namespace f4m_140f3ef40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    Object2* m28; // +0x28
    uint8_t pad30[0x8];
    Object3* m38; // +0x38
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142d48c48[];
extern unsigned char DAT_142d48c68[];
extern unsigned char DAT_142d48ce0[];
extern unsigned char DAT_142d48d00[];
extern unsigned char DAT_145ad3bc0[];
void FUN_1424ef0d0(void*);
void FUN_1424f7370(void*);

void FUN_140f3ef40(Object* apArg1)
{
    apArg1->m0 = DAT_142d48c68;
    apArg1->m18 = DAT_142d48ce0;
    apArg1->m20 = DAT_142d48d00;
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf4(DAT_145ad3bc0);
        apArg1->m28 = 0;
    }
    if (apArg1->m38 != 0)
    {
        Object3* value2 = apArg1->m38;
        long count0 = _InterlockedDecrement((long*)&apArg1->m38->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    apArg1->m20 = DAT_142d48c48;
    FUN_1424ef0d0(&apArg1->m20);
    FUN_1424f7370(apArg1);
}
}   // namespace f4m_140f3ef40

// @f4 0x140f3efd0
namespace f4m_140f3efd0 {
struct Form
{
    void* dispatch;
    uint64_t formMetadata;
    uint32_t flags;
    uint32_t formId;
    uint16_t fileIndex;
    uint8_t type;
    uint8_t recordState[5];
};

struct ReferenceCount
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long count;

    void AddReference() { _InterlockedIncrement(&count); }

    void Release()
    {
        if ((_InterlockedDecrement(&count) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Actor : Form
{
    ReferenceCount references;
};

struct FormSource
{
    virtual void Release() = 0;
    virtual uint32_t GetFormId() = 0;
};

struct ActorHandle
{
    uint32_t value;
};

struct ActorBinding
{
    void* dispatch;
    void* bindingOwner;
    FormSource* source;
    uint8_t sourceState[0x18];
    uint32_t formId;
    uint32_t handle;
};

Form* FUN_140152c90(uint32_t formId);
ActorHandle* FUN_140d89690(Actor* actor, ActorHandle* handle);

void FUN_140f3efd0(ActorBinding* binding)
{
    binding->formId = binding->source->GetFormId();
    Form* form = FUN_140152c90(binding->formId);
    if (form && form->type == 0x41)
    {
        Actor* actor = static_cast<Actor*>(form);
        actor->references.AddReference();
        ActorHandle handle;
        binding->handle = FUN_140d89690(actor, &handle)->value;
        actor->references.Release();
    }
}
}   // namespace f4m_140f3efd0
