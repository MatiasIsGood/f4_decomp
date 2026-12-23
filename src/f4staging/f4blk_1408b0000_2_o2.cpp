// src/f4staging/f4blk_1408b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1408b2050
namespace f4m_1408b2050 {
struct CoveredPathFactoryRegistration {
    const void* const* dispatch;
};

class CombatFactoryManager;
class CombatFactoryTable;

extern const void* const DAT_142d0ec98[];
extern const void* const DAT_142d0ecb8[];

CombatFactoryManager* FUN_140879650();
void FUN_14087d810(CombatFactoryTable* table, const uint32_t* typeId, CoveredPathFactoryRegistration** creator);

// src: RTTI (the two factory dispatch tables) and the covered-path creator registration.
CoveredPathFactoryRegistration* RegisterCoveredPathCreator(CoveredPathFactoryRegistration* creator,
                                                            const uint32_t& typeId)
{
    creator->dispatch = DAT_142d0ec98;
    CoveredPathFactoryRegistration* registeredCreator = creator;
    CombatFactoryManager* manager = FUN_140879650();
    CombatFactoryTable* table = reinterpret_cast<CombatFactoryTable*>(
        reinterpret_cast<unsigned char*>(manager) + 8);
    FUN_14087d810(table, &typeId, &registeredCreator);
    creator->dispatch = DAT_142d0ecb8;
    return creator;
}
}   // namespace f4m_1408b2050

// @f4 0x1408b20a0
namespace f4m_1408b20a0 {
// Constructor of the auto-registering creator for CombatCoveredPathDebugData: registers the creator with the combat
// object factory manager under its key.  src: RTTI (class and vtable names)

class CombatObjectBase;              // src: RTTI
class CombatCoveredPathDebugData;    // src: RTTI

template <class Base>
class __declspec(novtable) IBSTCreator  // src: RTTI
{
public:
	virtual Base* Create();
};

template <class Derived, class Base>
struct BSTDerivedCreator;  // src: RTTI

template <class Key, class Base, int SIZE>
class BSTCreateFactoryManager  // src: RTTI
{
public:
	struct CreatorMap
	{
		void FUN_14087d810(const Key& a_key, IBSTCreator<Base>* const& a_creator);  // insert
	};

	static BSTCreateFactoryManager* FUN_140879650();  // the singleton

	uint64_t unk00;  // 00
	CreatorMap creators;  // 08
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 0x200> CombatObjectFactoryManager;

template <class Creator, class Manager>
class AutoRegisterFactory : public IBSTCreator<CombatObjectBase>  // src: RTTI
{
public:
	AutoRegisterFactory(const uint32_t& a_key)
	{
		IBSTCreator<CombatObjectBase>* creator = this;
		Manager::FUN_140879650()->creators.FUN_14087d810(a_key, creator);
	}

	virtual CombatObjectBase* Create();
};

template <class T, class Manager>
class AutoRegisterCreator :
	public AutoRegisterFactory<BSTDerivedCreator<T, CombatObjectBase>, Manager>  // src: RTTI
{
public:
	AutoRegisterCreator(const uint32_t& a_key);

	virtual CombatObjectBase* Create();
};

template <>
AutoRegisterCreator<CombatCoveredPathDebugData, CombatObjectFactoryManager>::AutoRegisterCreator(const uint32_t& a_key) :
	AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>, CombatObjectFactoryManager>(a_key)
{
}
}   // namespace f4m_1408b20a0

// @f4 0x1408b20f0
namespace f4m_1408b20f0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestCovered;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        FUN_14028a410()->creators.FUN_14028ab10(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestCovered, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestCovered, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1408b20f0

// @f4 0x1408b2140
namespace f4m_1408b2140 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
class CombatPathRequestCovered;
template <class T0, class T1, class T2>
class CombatPathT;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1408b2140

// @f4 0x1408b2190
namespace f4m_1408b2190 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPathDebugData;
class CombatObjectBase;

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
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1408b2190

// @f4 0x1408b21e0
namespace f4m_1408b21e0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestCovered;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_1408b21e0

// @f4 0x1408b2230
namespace f4m_1408b2230 {
class CombatPathingRequestCovered;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestCovered, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = FUN_14028a4f0() + 8;
    unsigned int hashOut;
    FUN_141b107a0(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!FUN_140289100(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        FUN_14028a780(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestCovered, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1408b2230

// @f4 0x1408b22f0
namespace f4m_1408b22f0 {
extern const uint8_t DAT_142d0ec00;
extern const uint8_t DAT_142d0ec40;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_1408b22f0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d0ec00;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d0ec40;
    return factory;
}
}   // namespace f4m_1408b22f0

// @f4 0x1408b23b0
namespace f4m_1408b23b0 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* FUN_1408b23b0(ScrapArray10* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 0x10);
    return array;
}
}   // namespace f4m_1408b23b0

// @f4 0x1408b2420
namespace f4m_1408b2420 {
// A BSTArray of 0x28-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray28 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0x28-byte items.
ScrapArray28* FUN_1408b2420(ScrapArray28* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 0x28);
    return array;
}
}   // namespace f4m_1408b2420

// @f4 0x1408b2490
namespace f4m_1408b2490 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1408b2490(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1408b2490

// @f4 0x1408b24b0
namespace f4m_1408b24b0 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* FUN_1408b24b0(ScrapArray10* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 0x10);
    return array;
}
}   // namespace f4m_1408b24b0

// @f4 0x1408b2520
namespace f4m_1408b2520 {
// A BSTArray of 0x28-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray28 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 0x28-byte items.
ScrapArray28* FUN_1408b2520(ScrapArray28* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 0x28);
    return array;
}
}   // namespace f4m_1408b2520

// @f4 0x1408b2590
namespace f4m_1408b2590 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray140* FUN_1408b2590(SmallArray140* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_1408b2590

// @f4 0x1408b2630
namespace f4m_1408b2630 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray140* FUN_1408b2630(SmallArray140* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_1408b2630

// @f4 0x1408b26c0
namespace f4m_1408b26c0 {
extern "C" {
    void FUN_1409b3be0(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* FUN_1408b26c0(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    FUN_1409b3be0(self);
    ((TargetObject*)self)->unk_field_2 = unk_arg2;
    return self;
}
}   // namespace f4m_1408b26c0

// @f4 0x1408b26f0
namespace f4m_1408b26f0 {
class CombatPathBuilder;
class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual bool VFunc08(CombatNavmeshSearch* apSearch);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class CombatCoverSearch {
public:
    void SetRequest(const CombatPathingRequest* apRequest);
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(const CombatPathingRequest& arRequest);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual void VFunc00();

    uint8_t pad08[0x168];
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint8_t pad178[0x50];
    uint32_t eState;
    uint32_t pad1CC;
};

class CombatPathingGoalPolicyCovered {
public:
    CombatPathingGoalPolicyCovered() : pSearch(nullptr), pCoverSearch(nullptr) {}

    void Setup(CombatNavmeshSearch* apSearch) {
        CombatCoverSearch* pCover = pCoverSearch;
        pSearch = apSearch;
        pCover->SetRequest(apSearch->spRequest.pPtr);
    }

    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() : pSearch(nullptr), pUnk08(nullptr), bUnk14(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;
    void* pUnk08;
    uint32_t uiFlags;
    bool bUnk14;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    CombatPathingSearchPolicyTunnel() : fTunnelCost(0.0f), bInTunnel(false) {
        this->uiFlags = 0x10000;
    }

    void Setup(CombatNavmeshSearch* apSearch) {
        BasePolicy::Setup(apSearch);
        const CombatPathingRequest* pReq = this->pSearch->spRequest.pPtr;
        fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*pReq);
        bInTunnel = false;
    }

    float fTunnelCost;
    bool bInTunnel;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
};

// src: PC_PDB_2019 0x1408b26f0
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(
    CombatPathBuilder* apBuilder,
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest) {
    if (!spRequest.pPtr->VFunc08(this)) {
        eState = 2;
    }
    CombatPathingGoalPolicyCovered::Setup(this);
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}
}   // namespace f4m_1408b26f0

// @f4 0x1408b27b0
namespace f4m_1408b27b0 {
struct CombatPathBuilder;
struct Object2;
struct Object3;

struct CombatPathBuilder
{
    void* m0; // +0x0
    uint8_t pad8[0x168];
    Object3* m170; // +0x170
    uint8_t pad178[0x50];
    int m1c8; // +0x1c8
    uint8_t pad1cc[0x4];
    void* m1d0; // +0x1d0
    void* m1d8; // +0x1d8
    unsigned char m1e0; // +0x1e0
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x3];
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    int m24; // +0x24
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8(void*);
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_142d0edd8[];
void FUN_14100b1d0(void*, void*);
void FUN_1411e6950(void*);
void FUN_1411ecd60(Object2*, void*);

void* FUN_1408b27b0(CombatPathBuilder* apBuilder)
{
    FUN_1411e6950(apBuilder);
    apBuilder->m1d0 = 0;
    apBuilder->m1d8 = 0;
    Object2* sub = (Object2*)&apBuilder->m1e0;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m14 = 0;
    sub->m10 = 0x10000;
    sub->m18 = DAT_145c08da0;
    sub->m1c = DAT_145c08da4;
    sub->m20 = DAT_145c08da8;
    (&sub->m24)[0] = 0;
    Object3* value2 = apBuilder->m170;
    apBuilder->m0 = DAT_142d0edd8;
    if (value2->vf8(apBuilder) == 0)
    {
        apBuilder->m1c8 = 2;
    }
    void* value3 = apBuilder->m1d8;
    apBuilder->m1d0 = apBuilder;
    FUN_14100b1d0(value3, (&apBuilder->m170)[0]);
    FUN_1411ecd60(sub, apBuilder);
    return apBuilder;
}
}   // namespace f4m_1408b27b0

// @f4 0x1408b2910
namespace f4m_1408b2910 {
class CombatPathBuilder;
class CombatNavmeshSearch;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R> class BSTSmartPointer {
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
};

class CombatPathingRequest {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual bool SetupSearch(CombatNavmeshSearch* apSearch);
};

class CombatNavmeshSearch {
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest);
    virtual void vf00();
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint32_t eState;
    uint32_t unk1cc;
};

class CombatPathingGoalPolicyStandard {
public:
    CombatPathingGoalPolicyStandard() : pSearch(0) {}
    void Setup(CombatNavmeshSearch* apSearch);
    CombatNavmeshSearch* pSearch;
    uint64_t unk08, unk10, unk18, unk20;
};

class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard() : pSearch(0), unk08(0), uiFlags(0x10000), bBackward(false) {}
    void Setup(CombatNavmeshSearch* apSearch);
    CombatNavmeshSearch* pSearch;
    uint64_t unk08;
    uint32_t uiFlags;
    bool bBackward;
};

class CombatTunnelPathController {
public:
    static float CalculateTunnelCost(CombatPathingRequest const& arRequest);
};

template <class P> class CombatPathingSearchPolicyTunnel : public P {
public:
    CombatPathingSearchPolicyTunnel() : fTunnelCost(0), bTunneled(false) {}
    void Setup(CombatNavmeshSearch* apSearch) {
        P::Setup(apSearch);
        fTunnelCost = CombatTunnelPathController::CalculateTunnelCost(*this->pSearch->spRequest);
        bTunneled = false;
    }
    float fTunnelCost;
    bool bTunneled;
};

template <class G, class S> class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest);
    virtual void vf00();
};

struct SearchPolicyRef_1408b2910 { CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>* p; };
// src: PC_PDB_2019 0x1408b2910
template <> CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    SearchPolicyRef_1408b2910 policy = { this };
    if (!spRequest->SetupSearch(this))
        eState = 2;
    CombatPathingGoalPolicyStandard::Setup(this);
    policy.p->Setup(this);
}
}   // namespace f4m_1408b2910

// @f4 0x1408b2a50
namespace f4m_1408b2a50 {
extern char DAT_142d0f4b8;

struct VtableObject {
    void* vtable;
};

void FUN_1408b26f0(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408b2a50(VtableObject* object)
{
    FUN_1408b26f0(object);
    object->vtable = &DAT_142d0f4b8;
    return object;
}
}   // namespace f4m_1408b2a50

// @f4 0x1408b2a80
namespace f4m_1408b2a80 {
extern char DAT_142d0f398;

struct VtableObject {
    void* vtable;
};

void FUN_1408b2910(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408b2a80(VtableObject* object)
{
    FUN_1408b2910(object);
    object->vtable = &DAT_142d0f398;
    return object;
}
}   // namespace f4m_1408b2a80

// @f4 0x1408b2ab0
namespace f4m_1408b2ab0 {
extern char DAT_142d0ef98;

struct VtableObject {
    void* vtable;
};

void FUN_1411e6330(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408b2ab0(VtableObject* object)
{
    FUN_1411e6330(object);
    object->vtable = &DAT_142d0ef98;
    return object;
}
}   // namespace f4m_1408b2ab0

// @f4 0x1408b2ae0
namespace f4m_1408b2ae0 {
extern char DAT_142d0ef58;

struct VtableObject {
    void* vtable;
};

void FUN_1411e5170(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408b2ae0(VtableObject* object)
{
    FUN_1411e5170(object);
    object->vtable = &DAT_142d0ef58;
    return object;
}
}   // namespace f4m_1408b2ae0

// @f4 0x1408b2b40
namespace f4m_1408b2b40 {
struct CombatController;
struct CombatPathDestinationNone;
struct CombatPathContext;

struct CoverReference
{
    const void* dispatch;
    long referenceCount;
};

struct SharedPathData
{
    long referenceCount;
};

struct CoverReferencePtr
{
    CoverReference* value;

    CoverReferencePtr(const CoverReferencePtr& source) : value(source.value)
    {
        CoverReference* cover = source.value;
        if (cover)
            _InterlockedIncrement(&cover->referenceCount);
    }
};

struct OwnedCoverReferencePtr
{
    CoverReference* value;

    OwnedCoverReferencePtr(const OwnedCoverReferencePtr& source) : value(source.value)
    {
        CoverReference* cover = source.value;
        if (cover)
            _InterlockedIncrement(&cover->referenceCount);
        value = cover;
    }
};

struct SharedPathDataPtr
{
    SharedPathData* value;

    SharedPathDataPtr(const SharedPathDataPtr& source) : value(source.value)
    {
        SharedPathData* data = source.value;
        if (data)
            _InterlockedIncrement(&data->referenceCount);
    }
};

struct CombatPathRequestCovered
{
    CoverReferencePtr startCover;
    OwnedCoverReferencePtr endCover;
    SharedPathDataPtr sharedPath;
    float startDistance;
    float endDistance;
    float clearance;
    uint32_t flags;

    CombatPathRequestCovered(const CombatPathRequestCovered& source)
        : startCover(source.startCover), endCover(source.endCover),
          sharedPath(source.sharedPath), startDistance(source.startDistance),
          endDistance(source.endDistance), clearance(source.clearance),
          flags(source.flags)
    {}
};

struct CombatCoveredPath
{
    const void* dispatch;

    CombatPathRequestCovered& Request()
    {
        return *reinterpret_cast<CombatPathRequestCovered*>(
            reinterpret_cast<uint8_t*>(this) + 0xd0);
    }
};

extern const char DAT_142d0efd8;
void FUN_140860220(CombatCoveredPath* path, CombatController* controller,
                   CombatPathContext* context);

CombatCoveredPath* FUN_1408b2b40(CombatCoveredPath* path, CombatController* controller,
                                const CombatPathRequestCovered* request,
                                const CombatPathDestinationNone* destination,
                                CombatPathContext* context)
{
    FUN_140860220(path, controller, context);
    path->Request().CombatPathRequestCovered::CombatPathRequestCovered(*request);
    path->dispatch = &DAT_142d0efd8;
    return path;
}
}   // namespace f4m_1408b2b40

// @f4 0x1408b2bf0
namespace f4m_1408b2bf0 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();
void FUN_1411a3c10(void* data, const void* other) throw();
void FUN_14110de20(void* data, const void* other) throw();
void FUN_141174720(void* request, const void* other) throw();
void FUN_1411a2370(void* request, const void* other) throw();
void FUN_14085ef10(void* request, const void* other) throw();
void FUN_141122510(void* request, const void* other) throw();
void FUN_1410fec10(void* request, const void* other) throw();
void FUN_141122650(void* request, const void* other) throw();
void FUN_14120e110(void* data, const void* other) throw();
void FUN_141208600(void* data, const void* other) throw();
void FUN_141208910(void* destination, const void* other) throw();
void FUN_14120de50(void* destination, const void* other) throw();
void FUN_14120dd20(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { FUN_1411dcb80(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { FUN_1411a3c10(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { FUN_14110de20(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { FUN_14120e110(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141174720(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_1411a2370(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_14085ef10(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141122510(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_1410fec10(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141122650(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { FUN_141208600(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { FUN_141208910(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { FUN_14120de50(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { FUN_14120dd20(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestCovered*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1408b2bf0

// @f4 0x1408b2ca0
namespace f4m_1408b2ca0 {
uint64_t FUN_1411d8e50(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142d0e938[];
extern unsigned char DAT_142d0f0d8[];

uint64_t FUN_1408b2ca0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    FUN_1411d8e50(arg1, arg2, arg5);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d0e938);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x60) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = 0xff7fffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x74) = 0xff7fffffu;
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = value611;
    const uint64_t value821 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value821 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value821)->value);
    }
    const uint64_t value941 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = value941;
    const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    if (!(value1051 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1051)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = value1051;
    const uint64_t value1251 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = value1251;
    const uint64_t value1361 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    if (!(value1361 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value1361)->value);
    }
    const uint32_t value1481 = *reinterpret_cast<const uint32_t*>(arg3 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x90) = value1481;
    const uint32_t value1571 = *reinterpret_cast<const uint32_t*>(arg3 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x94) = value1571;
    const uint32_t value1661 = *reinterpret_cast<const uint32_t*>(arg3 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x98) = value1661;
    const uint32_t value1751 = *reinterpret_cast<const uint32_t*>(arg3 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x9c) = value1751;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d0f0d8);
    return arg1;
}
}   // namespace f4m_1408b2ca0

// @f4 0x1408b2d70
namespace f4m_1408b2d70 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();
void FUN_1411dcb80(void* request) throw();
void FUN_1411a3c10(void* data, const void* other) throw();
void FUN_14110de20(void* data, const void* other) throw();
void FUN_141174720(void* request, const void* other) throw();
void FUN_1411a2370(void* request, const void* other) throw();
void FUN_14085ef10(void* request, const void* other) throw();
void FUN_141122510(void* request, const void* other) throw();
void FUN_1410fec10(void* request, const void* other) throw();
void FUN_141122650(void* request, const void* other) throw();
void FUN_14120e110(void* data, const void* other) throw();
void FUN_141208600(void* data, const void* other) throw();
void FUN_141208910(void* destination, const void* other) throw();
void FUN_14120de50(void* destination, const void* other) throw();
void FUN_14120dd20(void* destination, const void* other) throw();

// Position part of a combat path destination, copied member by member.  src: reasoned (layout from the copy)
struct CombatPathDestinationPoint {
    CombatPathDestinationPoint(const CombatPathDestinationPoint& other)
        : x(other.x), y(other.y), z(other.z), data(other.data), flags(other.flags) {}
    float x;
    float y;
    float z;
    void* data;
    uint32_t flags;
};

// src: RTTI (CombatPathDestination)
class CombatPathDestination : public CombatPathDestinationPoint {
public:
    virtual ~CombatPathDestination();
};

// Offset of a reference destination.  src: reasoned
struct CombatPathRefOffset {
    float x;
    float y;
};

// src: RTTI (CombatPathDestinationRef)
class CombatPathDestinationRef : public CombatPathDestination {
public:
    virtual ~CombatPathDestinationRef();
    uint32_t refHandle;
    CombatPathRefOffset offset;
};

// src: RTTI (CombatPathDestinationActor)
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual ~CombatPathDestinationActor();
    uint32_t actorHandle;
};

// src: RTTI (CombatPathDestinationLocation): the point only, no vtable
class CombatPathDestinationLocation : public CombatPathDestinationPoint {
};

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestStandard)
class CombatPathRequestStandard {
public:
    void* request;
    CombatPathRequestStandard() : request(0) {}
};

// src: RTTI (CombatPathRequestRotatePath)
class CombatPathRequestRotatePath {
public:
    void* request;
    CombatPathRequestRotatePath() : request(0) {}
};

// src: RTTI (CombatPathRequestStraightPath)
class CombatPathRequestStraightPath {
public:
    void* request;
    CombatPathRequestStraightPath() : request(0) {}
};

// src: RTTI (CombatPathRequestFlight)
class CombatPathRequestFlight {
public:
    void* request;
    CombatPathRequestFlight() { FUN_1411dcb80(this); }
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// Smart pointer of a goal policy: the copy stores the pointer again after taking the reference.  src: reasoned
struct CombatPathPolicyPointer {
    CombatPathPolicyPointer(const CombatPathPolicyPointer& other) : object(other.object)
    {
        CombatPathRefCounted* target = other.object;
        if (target) _InterlockedIncrement(&target->refCount);
        object = target;
    }
    CombatPathRefCounted* object;
};

// Search goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathSearchGoalData {
    CombatPathSearchGoalData(const CombatPathSearchGoalData& other) { FUN_1411a3c10(this, &other); }
    char data[0x50];
};

// src: RTTI (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat {
public:
    void* owner;
    void* threat;
};

// src: RTTI (CombatPathingGoalPolicyFindCover)
class CombatPathingGoalPolicyFindCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
};

// src: RTTI (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover {
public:
    void* owner;
    CombatPathPolicyPointer cover;
    uint32_t flags;
};

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicyRetreat)
class CombatPathingGoalPolicyRetreat {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyRetreat(const CombatPathingGoalPolicyRetreat& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingGoalPolicySearch)
class CombatPathingGoalPolicySearch {
public:
    CombatPathSearchGoalData search;
};

// Attack-location goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathAttackGoalData {
    CombatPathAttackGoalData(const CombatPathAttackGoalData& other) { FUN_14110de20(this, &other); }
    void* data[19];
};

// src: RTTI (CombatPathingGoalPolicyFindAttackLocation)
class CombatPathingGoalPolicyFindAttackLocation {
public:
    CombatPathAttackGoalData attack;
};

// Follow goal data, copied by its own copy constructor.  src: reasoned
struct CombatPathFollowGoalData {
    CombatPathFollowGoalData(const CombatPathFollowGoalData& other) { FUN_14120e110(this, &other); }
    void* data[13];
};

// src: RTTI (CombatPathingGoalPolicyFollow)
class CombatPathingGoalPolicyFollow {
public:
    CombatPathFollowGoalData follow;
};

// src: RTTI (goal policies whose request copy is not inlined)
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingGoalPolicyCharge;
class CombatPathingSearchPolicyCharge;
class CombatPathingGoalPolicyDistract;
class CombatPathingSearchPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingSearchPolicyFlank;

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141174720(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, ...>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[12];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_1411a2370(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_14085ef10(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141122510(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_1410fec10(this, &other); }
};

// src: RTTI (CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>: its copy constructor is a call)
template <>
class CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> {
public:
    void* data[1];
    CombatPathRequestGeneric(const CombatPathRequestGeneric& other) { FUN_141122650(this, &other); }
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone {
};

// Reference-counted object with the count first (no vtable).  src: reasoned
struct CombatPathIntrusiveObject {
    volatile long refCount;
};

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};

// src: RTTI (CombatPathRequestLanding)
class CombatPathRequestLanding {
public:
    CombatPathSmartPointer request;
    float x;
    float y;
    float z;
    float heading;
};

// src: RTTI (CombatPathRequestOrbit)
class CombatPathRequestOrbit {
public:
    CombatPathSmartPointer request;
    float radius;
};

// Goal list of a weighted multi-goal request, copied by its own copy constructor.  src: reasoned
struct CombatPathGoalList {
    CombatPathGoalList(const CombatPathGoalList& other) { FUN_141208600(this, &other); }
    void* data[3];
};

// src: RTTI (CombatPathRequestWeightedMultiGoal)
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathSmartPointer request;
    CombatPathGoalList goals;
};

// src: RTTI (CombatPathRequestCovered)
class CombatPathRequestCovered {
public:
    CombatPathSmartPointer request;
    CombatPathPolicyPointer cover;
    CombatPathIntrusivePointer data;
    float x;
    float y;
    float z;
    float radius;
};

// src: RTTI (CombatPathDestinationLocations): copied by its copy constructor
class CombatPathDestinationLocations {
public:
    void* data[3];
    CombatPathDestinationLocations(const CombatPathDestinationLocations& other) { FUN_141208910(this, &other); }
};

// src: RTTI (CombatPathDestinationRefs): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationRefs {
public:
    virtual ~CombatPathDestinationRefs();
    void* data[9];
    CombatPathDestinationRefs(const CombatPathDestinationRefs& other) { FUN_14120de50(this, &other); }
};

// src: RTTI (CombatPathDestinationFollowActor): copied by its copy constructor (which sets the vtable itself)
class __declspec(novtable) CombatPathDestinationFollowActor {
public:
    virtual ~CombatPathDestinationFollowActor();
    void* data[8];
    CombatPathDestinationFollowActor(const CombatPathDestinationFollowActor& other) { FUN_14120dd20(this, &other); }
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Destination* destination, void* b) : Path(a, b), Request(), Destination(*destination) {}
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request), Destination(*destination) {}
};

// src: RTTI (constructor of the CombatPathT whose vtables it stores)
template CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestCovered*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1408b2d70
