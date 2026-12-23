// src/f4staging/f4blk_140f70000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <new>
#include <string.h>

// @f4 0x140f72010
namespace f4m_140f72010 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel140f72010 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_140f71790(void*, void**);

int FUN_140f72010(Rel140f72010* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel140f72010* obj = (Rel140f72010*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_140f71790(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_140f72010

// @f4 0x140f720b0
namespace f4m_140f720b0 {
struct Registry;
struct RegistryEntries;
struct VisitorContext;

struct RegistryLock
{
    uint32_t owner;
    long depth;
};

struct EntryFilter
{
    const uint8_t* type;
    VisitorContext* const* context;
};

RegistryLock* FUN_140e7ace0(Registry* registry);
RegistryEntries* FUN_140e7ad00(Registry* registry);
void FUN_1400244d0(RegistryLock* lock, uint32_t spinCount);
int FUN_140f718f0(RegistryEntries* entries, const EntryFilter& filter);

struct RegistryLockScope
{
    RegistryLock* lock;

    void Enter(RegistryLock* target)
    {
        lock = target;
        if (lock)
            FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            long depth = lock->depth;
            long next = depth - 1;
            if (!next)
            {
                lock->owner = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->depth, next, depth);
            }
            else
                _InterlockedDecrement(&lock->depth);
        }
    }
};

int FUN_140f720b0(Registry* registry, VisitorContext* context)
{
    VisitorContext* visitorContext = context;
    uint8_t formType = 0x2b;
    RegistryLockScope scope;
    scope.Enter(FUN_140e7ace0(registry));

    int result;
    RegistryEntries* entries = FUN_140e7ad00(registry);
    if (entries)
    {
        EntryFilter filter = { &formType, &visitorContext };
        result = FUN_140f718f0(entries, filter);
    }
    else
        result = 1;

    scope.Leave();
    return result;
}
}   // namespace f4m_140f720b0

// @f4 0x140f72470
namespace f4m_140f72470 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_140f72470
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_140f72470* m_next;     // 10

	ScatterEntry_140f72470(const BSFixedString& a_key, void* const& a_value, ScatterEntry_140f72470* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_140f87560(ScatterEntry_140f72470* a_entry, ScatterEntry_140f72470* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_140f72470
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_140f72470* m_eolPtr;   // 10

	ScatterEntry_140f72470* FUN_140f8be00(ScatterEntry_140f72470* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_140f72470* Find(ScatterEntry_140f72470* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_140f72470* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_140f72470(ScatterEntry_140f72470* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_140f72470::FUN_140f72470(ScatterEntry_140f72470* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_140f72470* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_140f72470(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_140f72470* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_140f72470* freeEntry = FUN_140f8be00(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_140f72470* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_140f87560(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_140f72470* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_140f72470), entry, sizeof(ScatterEntry_140f72470));
						prev->m_next = freeEntry;
						FUN_140f87560(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_140f72470

// @f4 0x140f725e0
namespace f4m_140f725e0 {
extern "C" {
void FUN_141b10830(unsigned int* outSlot, void*, unsigned int);
unsigned char FUN_140f72470(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_140f8bfc0(void* self);
}

struct EntryOwner_140f725e0
{
    char pad_0[0x1818];
    void* entryList_1818;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_140f725e0(EntryOwner_140f725e0* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b10830(&slot, *item, 0);
    index = slot;
    result = FUN_140f72470(self, self->entryList_1818, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_140f8bfc0(self);
        result = FUN_140f72470(self, self->entryList_1818, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_140f725e0

// @f4 0x140f72680
namespace f4m_140f72680 {
class ActionActivateDoneHandler;
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<ActionActivateDoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<ActionActivateDoneHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<ActionActivateDoneHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72680

// @f4 0x140f726d0
namespace f4m_140f726d0 {
class Actor;
class AddRagdollHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AddRagdollHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AddRagdollHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AddRagdollHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f726d0

// @f4 0x140f72720
namespace f4m_140f72720 {
struct FixedString
{
    const char* text;
};

struct HandlerRegistry {};
struct HandlerFactoryManager
{
    void* vtable;
    HandlerRegistry handlers;
};

struct AlertStateChangeRegistration
{
    const void* vtable;

    AlertStateChangeRegistration* FUN_140f72720(const FixedString& name);
};

extern const void* const DAT_142d4fdd8[];
extern const void* const DAT_142d4fdf8[];

HandlerFactoryManager* FUN_140f66d10();
void FUN_140f8c1d0(HandlerRegistry* registry, const FixedString& name,
                   AlertStateChangeRegistration* const* creator);

AlertStateChangeRegistration* AlertStateChangeRegistration::FUN_140f72720(const FixedString& name)
{
    vtable = DAT_142d4fdd8;
    AlertStateChangeRegistration* creator = this;
    FUN_140f8c1d0(&FUN_140f66d10()->handlers, name, &creator);
    vtable = DAT_142d4fdf8;
    return this;
}
}   // namespace f4m_140f72720

// @f4 0x140f72770
namespace f4m_140f72770 {
class Actor;
class AllowRotationHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AllowRotationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AllowRotationHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AllowRotationHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72770

// @f4 0x140f727c0
namespace f4m_140f727c0 {
class Actor;
class AnimatedCameraDeltaStartHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AnimatedCameraDeltaStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AnimatedCameraDeltaStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraDeltaStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f727c0

// @f4 0x140f72810
namespace f4m_140f72810 {
class Actor;
class AnimatedCameraEndHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AnimatedCameraEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AnimatedCameraEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72810

// @f4 0x140f72860
namespace f4m_140f72860 {
class Actor;
class AnimatedCameraStartHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AnimatedCameraStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AnimatedCameraStartHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AnimatedCameraStartHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72860

// @f4 0x140f728b0
namespace f4m_140f728b0 {
class Actor;
class AnimationDrivenHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AnimationDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AnimationDrivenHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AnimationDrivenHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f728b0

// @f4 0x140f72900
namespace f4m_140f72900 {
class Actor;
class AnimationObjectDrawHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AnimationObjectDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AnimationObjectDrawHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AnimationObjectDrawHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72900

// @f4 0x140f72950
namespace f4m_140f72950 {
class Actor;
class AnimationObjectLoadHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AnimationObjectLoadHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AnimationObjectLoadHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AnimationObjectLoadHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72950

// @f4 0x140f729a0
namespace f4m_140f729a0 {
class Actor;
class AnticipateAttackHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AnticipateAttackHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AnticipateAttackHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AnticipateAttackHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f729a0

// @f4 0x140f729f0
namespace f4m_140f729f0 {
class Actor;
class ArrowAttachHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<ArrowAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<ArrowAttachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<ArrowAttachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f729f0

// @f4 0x140f72a40
namespace f4m_140f72a40 {
class Actor;
class ArrowDetachHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<ArrowDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<ArrowDetachHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<ArrowDetachHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72a40

// @f4 0x140f72a90
namespace f4m_140f72a90 {
class Actor;
class AttachReferenceHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AttachReferenceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AttachReferenceHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AttachReferenceHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72a90

// @f4 0x140f72ae0
namespace f4m_140f72ae0 {
class Actor;
class AttackStateChangeHandler0;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AttackStateChangeHandler0, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AttackStateChangeHandler0, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler0, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72ae0

// @f4 0x140f72b30
namespace f4m_140f72b30 {
class Actor;
class AttackStateChangeHandler1;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AttackStateChangeHandler1, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AttackStateChangeHandler1, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler1, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72b30

// @f4 0x140f72b80
namespace f4m_140f72b80 {
class Actor;
class AttackStateChangeHandler2;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AttackStateChangeHandler2, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AttackStateChangeHandler2, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler2, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72b80

// @f4 0x140f72bd0
namespace f4m_140f72bd0 {
class Actor;
class AttackStateChangeHandler3;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AttackStateChangeHandler3, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AttackStateChangeHandler3, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler3, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72bd0

// @f4 0x140f72c20
namespace f4m_140f72c20 {
class Actor;
class AttackStateChangeHandler4;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AttackStateChangeHandler4, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AttackStateChangeHandler4, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler4, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72c20

// @f4 0x140f72c70
namespace f4m_140f72c70 {
class Actor;
class AttackStateChangeHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AttackStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AttackStateChangeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AttackStateChangeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72c70

// @f4 0x140f72cc0
namespace f4m_140f72cc0 {
class Actor;
class AttackStopHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AttackStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AttackStopHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AttackStopHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72cc0

// @f4 0x140f72d10
namespace f4m_140f72d10 {
class Actor;
class AttackWinEndHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AttackWinEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AttackWinEndHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AttackWinEndHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72d10

// @f4 0x140f72d60
namespace f4m_140f72d60 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d4ccb0[];
extern const void* const DAT_142d4ccd0[];

struct FixedString140f72d60 {
    const char* data;
};

struct FactoryManager140f72d60 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140f72d60* FUN_140f66d10();
// Register a creator under a name.
void FUN_140f8c1d0(void* factories, const FixedString140f72d60& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140f72d60 {
    const void* const* vftable;

    AutoRegisterCreator140f72d60* FUN_140f72d60(const FixedString140f72d60& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140f72d60* AutoRegisterCreator140f72d60::FUN_140f72d60(const FixedString140f72d60& name)
{
    vftable = DAT_142d4ccb0;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, name, self);
    vftable = DAT_142d4ccd0;
    return this;
}
}   // namespace f4m_140f72d60

// @f4 0x140f72db0
namespace f4m_140f72db0 {
class Actor;
class AwakeSoundFadeHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AwakeSoundFadeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AwakeSoundFadeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AwakeSoundFadeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72db0

// @f4 0x140f72e00
namespace f4m_140f72e00 {
class Actor;
class AwakeSoundPauseHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AwakeSoundPauseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AwakeSoundPauseHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AwakeSoundPauseHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72e00

// @f4 0x140f72e50
namespace f4m_140f72e50 {
class Actor;
class AwakeSoundResumeHandler;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AwakeSoundResumeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AwakeSoundResumeHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AwakeSoundResumeHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72e50

// @f4 0x140f72ea0
namespace f4m_140f72ea0 {
class BSFixedString;
class Actor;
class AwakeSoundStopHandler;

// Registry of creators held by the factory manager.
struct CreatorTable
{
    void* field_00;
};

// Singleton manager that owns the creator table.
struct FactoryManager
{
    void* field_00;
    CreatorTable table;
};

// Base of every creator the factory can build.
struct CreatorBase
{
    virtual void Create() {}
};

FactoryManager* FUN_140f66d10();
void FUN_140f8c1d0(CreatorTable* table, const BSFixedString* name, CreatorBase** creator);

template <class THandler, class TArg>
class IHandlerFunctor
{
};

template <class THandler, class TFunctor>
struct BSTDerivedCreator : CreatorBase
{
};

template <class TKey, class TFunctor, int TBucketCount>
class BSTCreateFactoryManager
{
};

// src: RTTI
template <class TCreator, class TManager>
class AutoRegisterFactory : public TCreator
{
public:
    AutoRegisterFactory(const BSFixedString* name)
    {
        CreatorBase* creator = this;
        FactoryManager* manager = FUN_140f66d10();
        FUN_140f8c1d0(&manager->table, name, &creator);
    }
};

// src: RTTI
template <class THandler, class TManager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<THandler, IHandlerFunctor<Actor, BSFixedString> >, TManager>
{
public:
    AutoRegisterCreator(const BSFixedString* name);
};

typedef BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString>, 256> SoundStopFactoryManager;

// Registers this creator with the factory manager's creator table.
template <class THandler, class TManager>
AutoRegisterCreator<THandler, TManager>::AutoRegisterCreator(const BSFixedString* name)
    : AutoRegisterFactory<BSTDerivedCreator<THandler, IHandlerFunctor<Actor, BSFixedString> >, TManager>(name)
{
}

template class AutoRegisterCreator<AwakeSoundStopHandler, SoundStopFactoryManager>;
}   // namespace f4m_140f72ea0

// @f4 0x140f72ef0
namespace f4m_140f72ef0 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BedEnterHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BedEnterHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BedEnterHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72ef0

// @f4 0x140f72f40
namespace f4m_140f72f40 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BedFurnitureExitHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BedFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BedFurnitureExitHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BedFurnitureExitHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72f40

// @f4 0x140f72f90
namespace f4m_140f72f90 {
class Actor;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BowDrawnHandler;
template <class T0, class T1>
class IHandlerFunctor;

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
    bool FUN_140f8c1d0(BSFixedString& key, IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f66d10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString > > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IHandlerFunctor<Actor, BSFixedString >>* creator = this;
        FUN_140f66d10()->creators.FUN_140f8c1d0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BowDrawnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BowDrawnHandler, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BowDrawnHandler, IHandlerFunctor<Actor, BSFixedString > >, BSTCreateFactoryManager<BSFixedString, IHandlerFunctor<Actor, BSFixedString >, 256 > >(key)
{
}
}   // namespace f4m_140f72f90

// @f4 0x140f72fe0
namespace f4m_140f72fe0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d4e1a0[];
extern const void* const DAT_142d4e1c0[];

struct FixedString140f72fe0 {
    const char* data;
};

struct FactoryManager140f72fe0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140f72fe0* FUN_140f66d10();
// Register a creator under a name.
void FUN_140f8c1d0(void* factories, const FixedString140f72fe0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140f72fe0 {
    const void* const* vftable;

    AutoRegisterCreator140f72fe0* FUN_140f72fe0(const FixedString140f72fe0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140f72fe0* AutoRegisterCreator140f72fe0::FUN_140f72fe0(const FixedString140f72fe0& name)
{
    vftable = DAT_142d4e1a0;
    void* self = this;
    FUN_140f8c1d0(FUN_140f66d10()->factories, name, self);
    vftable = DAT_142d4e1c0;
    return this;
}
}   // namespace f4m_140f72fe0
