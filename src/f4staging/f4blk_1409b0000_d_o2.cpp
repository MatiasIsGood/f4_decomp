// src/f4staging/f4blk_1409b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <float.h>
#include <intrin.h>
#include <new>
#include <type_traits>
#include "BSTArray.h"

// @f4 0x1409bd020
namespace f4m_1409bd020 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d10710;
extern char DAT_142d10750;
extern unsigned int DAT_145a5d208;
extern unsigned int DAT_145a5d20c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1409bd020(Registrant* object)
{
    if ((DAT_145a5d20c & 1) == 0) {
        DAT_145a5d20c |= 1;
        DAT_145a5d208 = FUN_14108a550("CombatViewControllerPath");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5d208;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d10710;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d10750;
    return object;
}
}   // namespace f4m_1409bd020

// @f4 0x1409bd110
namespace f4m_1409bd110 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d10610;
extern char DAT_142d10650;
extern unsigned int DAT_145a5d1f8;
extern unsigned int DAT_145a5d1fc;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1409bd110(Registrant* object)
{
    if ((DAT_145a5d1fc & 1) == 0) {
        DAT_145a5d1fc |= 1;
        DAT_145a5d1f8 = FUN_14108a550("CombatViewControllerStandard");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5d1f8;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d10610;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d10650;
    return object;
}
}   // namespace f4m_1409bd110

// @f4 0x1409bd200
namespace f4m_1409bd200 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerGlance;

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

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1409bd200

// @f4 0x1409bd250
namespace f4m_1409bd250 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerPath;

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

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1409bd250

// @f4 0x1409bd2a0
namespace f4m_1409bd2a0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerStandard;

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

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatViewControllerStandard, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatViewControllerStandard, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1409bd2a0

// @f4 0x1409bd2f0
namespace f4m_1409bd2f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerGlance;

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
AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1409bd2f0

// @f4 0x1409bd340
namespace f4m_1409bd340 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerPath;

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
AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerPath, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1409bd340

// @f4 0x1409bd390
namespace f4m_1409bd390 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatViewControllerStandard;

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
AutoRegisterFactory<BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1409bd390

// @f4 0x1409bd5b0
namespace f4m_1409bd5b0 {
extern const unsigned char DAT_142d10448[];
void FUN_1408a0a70(void* controller, void* viewController);
void FUN_14108a530(void* object);

// src: PDB 1.10.155
struct CombatViewControllerGlance
{
    const void* vftable;      // 0x00
    char pad[0x18];           // 0x08
    void* pCombatController;  // 0x20
};

// CombatViewControllerGlance::~CombatViewControllerGlance  // src: PDB 1.10.155
void FUN_1409bd5b0(CombatViewControllerGlance* pThis)
{
    pThis->vftable = DAT_142d10448;
    void* pController = pThis->pCombatController;
    if (pController != nullptr)
        FUN_1408a0a70(pController, pThis);
    FUN_14108a530(pThis);
}
}   // namespace f4m_1409bd5b0

// @f4 0x1409bd5f0
namespace f4m_1409bd5f0 {
extern "C" void* DAT_142d10448;
extern "C" void FUN_1408a0a70(void* self, void* owner);
extern "C" void FUN_14108a530(void* self);

struct CombatViewController_1409bbe40 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_1409bd5f0(CombatViewController_1409bbe40* self)
{
    self->vtable = &DAT_142d10448;
    void* p = self->unk20;
    if (p != nullptr) {
        FUN_1408a0a70(p, self);
    }
    FUN_14108a530(self);
}
}   // namespace f4m_1409bd5f0

// @f4 0x1409bd640
namespace f4m_1409bd640 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409bd640(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1409bd640(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd640

// @f4 0x1409bd690
namespace f4m_1409bd690 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409bd690(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1409bd690(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd690

// @f4 0x1409bd6e0
namespace f4m_1409bd6e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409bd6e0(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1409bd6e0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd6e0

// @f4 0x1409bd730
namespace f4m_1409bd730 {
class CombatObjectBase;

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
//   AutoRegisterCreator<CombatViewControllerGlance, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatViewControllerGlance_BSTCreateFactoryManager_unsignedint_CombatObjectBase_512_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1409bd730

// @f4 0x1409bd780
namespace f4m_1409bd780 {
class CombatObjectBase;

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
//   AutoRegisterCreator<CombatViewControllerPath, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatViewControllerPath_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409bd780

// @f4 0x1409bd7d0
namespace f4m_1409bd7d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409bd7d0(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1409bd7d0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd7d0

// @f4 0x1409bd820
namespace f4m_1409bd820 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409bd820(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1409bd820(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd820

// @f4 0x1409bd870
namespace f4m_1409bd870 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409bd870(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1409bd870(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd870

// @f4 0x1409bd8c0
namespace f4m_1409bd8c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409bd8c0(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1409bd8c0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409bd8c0

// @f4 0x1409bd910
namespace f4m_1409bd910 {
class CombatObjectBase;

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
//   BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatViewControllerGlance_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409bd910

// @f4 0x1409bd960
namespace f4m_1409bd960 {
// FUN_1409bd960: deleting destructor of a creator for CombatObjectBase
// objects. Unwinds to IBSTCreator<CombatObjectBase>, then returns the object to its pool when
// bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class CombatObjectBase;

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

class CombatObjectBaseDerivedCreator : public IBSTCreator<CombatObjectBase>
{
public:
    CombatObjectBaseDerivedCreator* FUN_1409bd960(unsigned int a_flags);
};

CombatObjectBaseDerivedCreator* CombatObjectBaseDerivedCreator::FUN_1409bd960(unsigned int a_flags)
{
    this->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1409bd960

// @f4 0x1409bd9b0
namespace f4m_1409bd9b0 {
class CombatObjectBase;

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
//   BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatViewControllerStandard_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409bd9b0

// @f4 0x1409bda00
namespace f4m_1409bda00 {
struct CombatViewManager;
struct MemoryManager;

struct CombatViewController
{
    const void* vtable;
    void* camera;
    void* target;
    void* view;
    CombatViewManager* manager;
};

extern const void* DAT_142d10448[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1408a0a70(CombatViewManager* manager, CombatViewController* controller);
void FUN_14108a530(CombatViewController* controller);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

CombatViewController* FUN_1409bda00(CombatViewController* controller, uint32_t flags)
{
    controller->vtable = DAT_142d10448;
    if (controller->manager)
        FUN_1408a0a70(controller->manager, controller);

    FUN_14108a530(controller);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, controller, false);
    }
    return controller;
}
}   // namespace f4m_1409bda00

// @f4 0x1409bda80
namespace f4m_1409bda80 {
// A combat view controller: a vtabled object holding a child at 0x20.
struct CombatViewController {
    void** vfptr;      // 0x00
    char pad0[0x18];
    void* child;       // 0x20
};

extern void* DAT_142d10448;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_1408a0a70(void* child, void* self);
void FUN_14108a530(void* self);
void FUN_141b0f450(void* lock, int* state);
void FUN_141b0f2e0(void* heap, void* block, unsigned int alignment);

// Deleting destructor: restores the vtable, releases the child and the base part, then frees the object.
// src: RTTI CombatViewController, vtable at the address stored here
void* CombatViewController_DeleteThis(CombatViewController* self, unsigned int flags)
{
    self->vfptr = &DAT_142d10448;
    if (self->child != 0)
        FUN_1408a0a70(self->child, self);
    FUN_14108a530(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1409bda80

// @f4 0x1409bdb00
namespace f4m_1409bdb00 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern uint32_t DAT_145a5ccec;

void FUN_141b0f450(void* manager, int* state);

struct EventHandle_1409bdb00
{
    void* data;
    void* extra;
};

class CombatViewControllerPath;

void FUN_1409b3be0(EventHandle_1409bdb00* result, CombatViewControllerPath* path);
void FUN_14087ecd0(void* owner, uint32_t eventID, EventHandle_1409bdb00* handle);
void FUN_1408a0a70(void* owner, void* controller);

class NiRefObject_FUN_14108a530
{
public:
    virtual ~NiRefObject_FUN_14108a530() throw();

    long refCount;
};

class CombatViewController : public NiRefObject_FUN_14108a530
{
public:
    virtual ~CombatViewController() throw()
    {
        if (owner)
            FUN_1408a0a70(owner, this);
    }

    char pad10[0x10];
    void* owner;              // 0x20
    uint32_t type;
    uint32_t state;
};

class CombatViewControllerPath : public CombatViewController
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    virtual ~CombatViewControllerPath() throw()
    {
        if (owner)
        {
            EventHandle_1409bdb00 handle;
            FUN_1409b3be0(&handle, this);
            FUN_14087ecd0(owner, DAT_145a5ccec, &handle);
        }
    }

    void* FUN_1409bdb00(uint32_t flags);
};

void* CombatViewControllerPath::FUN_1409bdb00(uint32_t flags)
{
    this->CombatViewControllerPath::~CombatViewControllerPath();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1409bdb00

// @f4 0x1409bdbb0
namespace f4m_1409bdbb0 {
extern "C" void* DAT_142d10448;
extern "C" void FUN_1408a0a70(void* self, void* obj);
extern "C" void FUN_14108a530(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct CombatViewController_1409bdbb0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" CombatViewController_1409bdbb0* FUN_1409bdbb0(CombatViewController_1409bdbb0* self, int flags)
{
    self->vtable = &DAT_142d10448;
    if (self->unk20 != nullptr) {
        FUN_1408a0a70(self->unk20, self);
    }
    FUN_14108a530(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1409bdbb0

// @f4 0x1409bdc30
namespace f4m_1409bdc30 {
void FUN_1409bdc30(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x20) = 0;
}
}   // namespace f4m_1409bdc30

// @f4 0x1409bdc40
namespace f4m_1409bdc40 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Live NiRefObject count.
extern long DAT_145c08e70;

// src: RTTI
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual void DeleteThis();

    uint32_t refCount;  // +0x08
};

// src: RTTI
class CombatObjectBase : public NiRefObject {
public:
    CombatObjectBase() {}
};

class CombatObject;
class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: RTTI
template <class T, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
    CombatObjectT() {}
};

// src: RTTI
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    CombatObject() {}
};

// src: RTTI
class CombatViewController : public CombatObject {
public:
    CombatViewController() : unk2c(0) {}

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
};

// src: RTTI
class CombatViewControllerGlance : public CombatViewController {
public:
    struct Timer {
        Timer() : start(-FLT_MAX), end(-FLT_MAX) {}
        float start;
        float end;
    };

    CombatViewControllerGlance() : unk30(0) {}

    uint32_t unk30;
    Timer timer;
};

// src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual T* Create() = 0;
};

// src: RTTI
template <class T, class Base>
struct BSTDerivedCreator : public IBSTCreator<Base> {
    virtual T* Create();
};

// src: RTTI (BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase> vtable, slot 1)
template <>
CombatViewControllerGlance* BSTDerivedCreator<CombatViewControllerGlance, CombatObjectBase>::Create() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(CombatViewControllerGlance), 0, false);
    return memory ? new (memory) CombatViewControllerGlance() : 0;
}
}   // namespace f4m_1409bdc40

// @f4 0x1409bdcc0
namespace f4m_1409bdcc0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern long DAT_145c08e70;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject();

    NiRefObject() throw() : referenceCount(0)
    {
        _InterlockedIncrement(&DAT_145c08e70);
    }

private:
    long referenceCount;
};

class CombatViewController : public NiRefObject
{
protected:
    CombatViewController() throw() : pathFlags(0) {}

private:
    std::aligned_storage<0x1c, 4>::type controllerState;
    uint32_t pathFlags;
};

struct PathBounds
{
    float minimumDistance;
    float maximumDistance;

    PathBounds() throw() : minimumDistance(-FLT_MAX), maximumDistance(-FLT_MAX) {}
};

class CombatViewControllerPath : public CombatViewController
{
public:
    CombatViewControllerPath() throw() {}

private:
    PathBounds bounds;
};

CombatViewControllerPath* FUN_1409bdcc0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(CombatViewControllerPath), 0, false);
    return memory ? new (memory) CombatViewControllerPath() : 0;
}
}   // namespace f4m_1409bdcc0

// @f4 0x1409bdd40
namespace f4m_1409bdd40 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile DAT_145c08e70;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// Turns a combat actor to look at things.  src: RTTI (vtable name); layout src: reasoned
class CombatViewControllerStandard : public CombatObjectBase {
public:
    CombatViewControllerStandard() : flags(0)
    {
    }
    ~CombatViewControllerStandard();

    uint8_t unknown10[0x1c];
    uint32_t flags;
};

// Allocates and constructs a new CombatViewControllerStandard.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatViewControllerStandard, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x30, 0, false);  // sizeof(CombatViewControllerStandard)
    return memory ? new (memory) CombatViewControllerStandard : 0;
}
}   // namespace f4m_1409bdd40

// @f4 0x1409bddb0
namespace f4m_1409bddb0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_1409bddb0(DeletableObject* object) const;
};

void ObjectDeleter::FUN_1409bddb0(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409bddb0

// @f4 0x1409bddd0
namespace f4m_1409bddd0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_1409bddd0(DeletableObject* object) const;
};

void ObjectDeleter::FUN_1409bddd0(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409bddd0

// @f4 0x1409bddf0
namespace f4m_1409bddf0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_1409bddf0(DeletableObject* object) const;
};

void ObjectDeleter::FUN_1409bddf0(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409bddf0

// @f4 0x1409bde10
namespace f4m_1409bde10 {
// SetSecondBit of the flag word at +0x2C.
// src: reasoned name

class FlagWordOwner
{
public:
    void SetSecondBit();

    char pad00[0x2C];
    unsigned int m_flags;   // +0x2C
};

void FlagWordOwner::SetSecondBit()
{
    m_flags |= 2;
}
}   // namespace f4m_1409bde10

// @f4 0x1409bde20
namespace f4m_1409bde20 {
// ClearSecondBit of the flag word at +0x2C.
// src: reasoned name

class FlagWordOwner
{
public:
    void ClearSecondBit();

    char pad00[0x2C];
    unsigned int m_flags;   // +0x2C
};

void FlagWordOwner::ClearSecondBit()
{
    m_flags &= 0xfffffffd;
}
}   // namespace f4m_1409bde20

// @f4 0x1409bde30
namespace f4m_1409bde30 {
extern uint32_t DAT_145a5d1f4;
extern const char DAT_142d10488[];
extern uint32_t DAT_145a5d1f0;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1409bde30()
{
    if ((DAT_145a5d1f4 & 1) == 0) {
        DAT_145a5d1f4 |= 1;
        DAT_145a5d1f0 = FUN_14108a550(DAT_142d10488);
    }
    return DAT_145a5d1f0;
}
}   // namespace f4m_1409bde30

// @f4 0x1409bde70
namespace f4m_1409bde70 {
extern uint32_t DAT_145a5d204;
extern const char DAT_142d10558[];
extern uint32_t DAT_145a5d200;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1409bde70()
{
    if ((DAT_145a5d204 & 1) == 0) {
        DAT_145a5d204 |= 1;
        DAT_145a5d200 = FUN_14108a550(DAT_142d10558);
    }
    return DAT_145a5d200;
}
}   // namespace f4m_1409bde70

// @f4 0x1409bdeb0
namespace f4m_1409bdeb0 {
extern uint32_t DAT_145a5d20c;
extern const char DAT_142d105c8[];
extern uint32_t DAT_145a5d208;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1409bdeb0()
{
    if ((DAT_145a5d20c & 1) == 0) {
        DAT_145a5d20c |= 1;
        DAT_145a5d208 = FUN_14108a550(DAT_142d105c8);
    }
    return DAT_145a5d208;
}
}   // namespace f4m_1409bdeb0

// @f4 0x1409bdef0
namespace f4m_1409bdef0 {
extern uint32_t DAT_145a5d1fc;
extern const char DAT_142d104e8[];
extern uint32_t DAT_145a5d1f8;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1409bdef0()
{
    if ((DAT_145a5d1fc & 1) == 0) {
        DAT_145a5d1fc |= 1;
        DAT_145a5d1f8 = FUN_14108a550(DAT_142d104e8);
    }
    return DAT_145a5d1f8;
}
}   // namespace f4m_1409bdef0
