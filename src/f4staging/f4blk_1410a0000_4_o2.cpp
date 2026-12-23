// src/f4staging/f4blk_1410a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410a4010
namespace f4m_1410a4010 {
class Actor;
class CombatGroup;
class CombatTargetSelectorFixed;
class CombatGroup {
public:
    bool CheckTargetValid(Actor *) const;
};
class CombatTargetSelectorFixed {
public:
    virtual void Update();
};

bool FUN_140023740(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

inline uint8_t * acc_0x40_0(uint8_t *r) { return *(uint8_t * *)(r + 0x40); }

// src: PC_PDB_2019 0x1410a4010
void CombatTargetSelectorFixed::Update()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v3;
    bool v4;
    uint32_t home_8;
    uint8_t *s18 [2];

    home_8 = *(uint32_t *)(self + 0x18);
    s18[0] = (uint8_t *)0x0;
    FUN_140023740((uint8_t *)&home_8, (uint8_t *)s18);
    v3 = s18[0];
    v4 = ((CombatGroup *)(acc_0x40_0((uint8_t *)(*(int64_t *)(self + 0x10)))))->CheckTargetValid((Actor *)(s18[0]));
    if (!v4) {
        *(uint32_t *)(self + 0x20) = *(uint32_t *)(self + 0x20) | 2;
    }
    if (v3 != (uint8_t *)0x0) {
        DecRefCount(v3 + 0x20);
    }
    return;
}
}   // namespace f4m_1410a4010

// @f4 0x1410a4090
namespace f4m_1410a4090 {
struct Out1410a4090 { int value; };

Out1410a4090* FUN_1410a4090(void* self, Out1410a4090* out)
{
    out->value = *(int*)((char*)self + 0x18);
    return out;
}
}   // namespace f4m_1410a4090

// @f4 0x1410a40a0
namespace f4m_1410a40a0 {
extern uint32_t DAT_145ad872c, DAT_145ad8728;
extern const char DAT_142d650d0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetSelectorFixed; caches the registered type ID.
uint32_t FUN_1410a40a0() {
    if (!(DAT_145ad872c & 1)) {
        DAT_145ad872c |= 1;
        return DAT_145ad8728 = FUN_14108a550(DAT_142d650d0);
    }
    return DAT_145ad8728;
}
}   // namespace f4m_1410a40a0

// @f4 0x1410a4330
namespace f4m_1410a4330 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct TargetSelectorSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void FUN_140d0a110(TargetSelectorSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void TargetSelectorWrite(TargetSelectorSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        FUN_140d0a110(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI (.?AVCombatTargetSelectorRandom@@, a CombatTargetSelector); fields from this function
struct TargetSelectorRandomSaveView {
    uint8_t unk00[0x30];
    float unk30;  // 30
    float unk34;  // 34
};

void FUN_1410a2be0(TargetSelectorRandomSaveView* selector, TargetSelectorSaveBuffer* buffer);  // the base selector's save

// src: RTTI (slot 3 of CombatTargetSelectorRandom's vtable); the function's name is not known. Saves the base
// selector, then its two floats at +0x30 and +0x34.
void FUN_1410a4330(TargetSelectorRandomSaveView* selector, TargetSelectorSaveBuffer* buffer)
{
    FUN_1410a2be0(selector, buffer);
    TargetSelectorWrite(buffer, selector->unk30);
    TargetSelectorWrite(buffer, selector->unk34);
}
}   // namespace f4m_1410a4330

// @f4 0x1410a43c0
namespace f4m_1410a43c0 {
class SelectorLoadBuffer;
void FUN_14001de60(SelectorLoadBuffer* buffer, uint32_t* formID);                            // reads a form ID
void FUN_140d06e20(SelectorLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void FUN_1408ab020(void* value, SelectorLoadBuffer* buffer);                                 // loads the member at +0x20

// src: RTTI (.?AVCombatTargetSelectorRandom@@, a CombatTargetSelector); fields from this function
struct TargetSelectorRandomLoadView {
    void* vtable;
    void* unk08;
    void* unk10;          // 10 (cleared before loading)
    uint32_t unk18;       // 18 (a form ID)
    uint32_t unk1C;       // 1C
    uint8_t unk20[0x10];  // 20
    float unk30;          // 30
    float unk34;          // 34
};

void FUN_14108b4c0(TargetSelectorRandomLoadView* selector, SelectorLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatTargetSelectorRandom's vtable); the function's name is not known. Loads the base object,
// clears +0x10, then reads the form ID at +0x18, the value at +0x1C, the member at +0x20 and the floats at +0x30/+0x34.
void FUN_1410a43c0(TargetSelectorRandomLoadView* selector, SelectorLoadBuffer* buffer)
{
    FUN_14108b4c0(selector, buffer);
    selector->unk10 = 0;
    FUN_14001de60(buffer, &selector->unk18);
    FUN_140d06e20(buffer, &selector->unk1C, 4, 4);
    FUN_1408ab020(selector->unk20, buffer);
    FUN_140d06e20(buffer, &selector->unk30, 4, 4);
    FUN_140d06e20(buffer, &selector->unk34, 4, 4);
}
}   // namespace f4m_1410a43c0

// @f4 0x1410a4450
namespace f4m_1410a4450 {
extern uint32_t DAT_145ad8734, DAT_145ad8730;
extern const char DAT_142d65140[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetSelectorRandom; caches the registered type ID.
uint32_t FUN_1410a4450() {
    if (!(DAT_145ad8734 & 1)) {
        DAT_145ad8734 |= 1;
        return DAT_145ad8730 = FUN_14108a550(DAT_142d65140);
    }
    return DAT_145ad8730;
}
}   // namespace f4m_1410a4450

// @f4 0x1410a4680
namespace f4m_1410a4680 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410a4680(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410a4680

// @f4 0x1410a4700
namespace f4m_1410a4700 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410a4700(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410a4700

// @f4 0x1410a4790
namespace f4m_1410a4790 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410a4790(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410a4790

// @f4 0x1410a47b0
namespace f4m_1410a47b0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410a47b0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410a47b0

// @f4 0x1410a4800
namespace f4m_1410a4800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410a4800(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410a4800

// @f4 0x1410a4850
namespace f4m_1410a4850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410a4850(ManagedObject* const& object)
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
}   // namespace f4m_1410a4850

// @f4 0x1410a48c0
namespace f4m_1410a48c0 {
void FUN_1409b3be0(void*);
void FUN_1410a48f0(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* FUN_1410a48c0(void* apArg1)
{
    FUN_1409b3be0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &FUN_1410a48f0;
    return apArg1;
}
}   // namespace f4m_1410a48c0

// @f4 0x1410a48f0
namespace f4m_1410a48f0 {
struct Target_1410a48f0 {
    char pad0[0x18];
    uint32_t id;
    char pad1[0x2c - 0x1c];
    float value;
};

struct Arg_1410a48f0 {
    char pad[8];
    void* key;
};

Target_1410a48f0* FUN_1409b3c20(void* self);
uint32_t* FUN_140d89690(void* key, uint32_t* out);

void FUN_1410a48f0(void* self, Arg_1410a48f0* arg)
{
    Target_1410a48f0* t = FUN_1409b3c20(self);
    uint32_t tmp;
    if (*FUN_140d89690(arg->key, &tmp) == t->id)
        t->value = -1.0f;
}
}   // namespace f4m_1410a48f0

// @f4 0x1410a4960
namespace f4m_1410a4960 {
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

extern char DAT_142d652b0;
extern char DAT_142d652f0;
extern unsigned int DAT_145ad8728;
extern unsigned int DAT_145ad872c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410a4960(Registrant* object)
{
    if ((DAT_145ad872c & 1) == 0) {
        DAT_145ad872c |= 1;
        DAT_145ad8728 = FUN_14108a550("CombatTargetSelectorFixed");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8728;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d652b0;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d652f0;
    return object;
}
}   // namespace f4m_1410a4960

// @f4 0x1410a4a50
namespace f4m_1410a4a50 {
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

extern char DAT_142d65230;
extern char DAT_142d65270;
extern unsigned int DAT_145ad8720;
extern unsigned int DAT_145ad8724;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410a4a50(Registrant* object)
{
    if ((DAT_145ad8724 & 1) == 0) {
        DAT_145ad8724 |= 1;
        DAT_145ad8720 = FUN_14108a550("CombatTargetSelectorPreferred");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8720;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d65230;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d65270;
    return object;
}
}   // namespace f4m_1410a4a50

// @f4 0x1410a4b40
namespace f4m_1410a4b40 {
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

extern char DAT_142d65330;
extern char DAT_142d65370;
extern unsigned int DAT_145ad8730;
extern unsigned int DAT_145ad8734;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410a4b40(Registrant* object)
{
    if ((DAT_145ad8734 & 1) == 0) {
        DAT_145ad8734 |= 1;
        DAT_145ad8730 = FUN_14108a550("CombatTargetSelectorRandom");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8730;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d65330;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d65370;
    return object;
}
}   // namespace f4m_1410a4b40

// @f4 0x1410a4c30
namespace f4m_1410a4c30 {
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

extern char DAT_142d651b0;
extern char DAT_142d651f0;
extern unsigned int DAT_145ad8718;
extern unsigned int DAT_145ad871c;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410a4c30(Registrant* object)
{
    if ((DAT_145ad871c & 1) == 0) {
        DAT_145ad871c |= 1;
        DAT_145ad8718 = FUN_14108a550("CombatTargetSelectorStandard");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad8718;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d651b0;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d651f0;
    return object;
}
}   // namespace f4m_1410a4c30

// @f4 0x1410a4d20
namespace f4m_1410a4d20 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorFixed;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase > {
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
class AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetSelectorFixed, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410a4d20

// @f4 0x1410a4d70
namespace f4m_1410a4d70 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d65230[];
extern const void* const DAT_142d65250[];

struct FixedString1410a4d70 {
    const char* data;
};

struct FactoryManager1410a4d70 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1410a4d70* FUN_140879650();
// Register a creator under a name.
void FUN_14087d810(void* factories, const FixedString1410a4d70& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1410a4d70 {
    const void* const* vftable;

    AutoRegisterCreator1410a4d70* FUN_1410a4d70(const FixedString1410a4d70& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1410a4d70* AutoRegisterCreator1410a4d70::FUN_1410a4d70(const FixedString1410a4d70& name)
{
    vftable = DAT_142d65230;
    void* self = this;
    FUN_14087d810(FUN_140879650()->factories, name, self);
    vftable = DAT_142d65250;
    return this;
}
}   // namespace f4m_1410a4d70

// @f4 0x1410a4dc0
namespace f4m_1410a4dc0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorRandom;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase > {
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
class AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatTargetSelectorRandom, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorRandom, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410a4dc0

// @f4 0x1410a4e10
namespace f4m_1410a4e10 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d651b0[];
extern const void* const DAT_142d651d0[];

struct FixedString1410a4e10 {
    const char* data;
};

struct FactoryManager1410a4e10 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1410a4e10* FUN_140879650();
// Register a creator under a name.
void FUN_14087d810(void* factories, const FixedString1410a4e10& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1410a4e10 {
    const void* const* vftable;

    AutoRegisterCreator1410a4e10* FUN_1410a4e10(const FixedString1410a4e10& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1410a4e10* AutoRegisterCreator1410a4e10::FUN_1410a4e10(const FixedString1410a4e10& name)
{
    vftable = DAT_142d651b0;
    void* self = this;
    FUN_14087d810(FUN_140879650()->factories, name, self);
    vftable = DAT_142d651d0;
    return this;
}
}   // namespace f4m_1410a4e10

// @f4 0x1410a4e60
namespace f4m_1410a4e60 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorFixed;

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
AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorFixed, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1410a4e60

// @f4 0x1410a4eb0
namespace f4m_1410a4eb0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>,
// BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const DAT_142d65230;

void* FUN_140879650();
void FUN_14087d810(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorPreferred, CombatObjectBase>, ...>
// (constructor): registers the factory under its key with the combat object factory manager.
const void** AutoRegisterFactory_CombatTargetSelectorPreferred(const void** factory, const unsigned int& key)
{
    *factory = &DAT_142d65230;
    const void* self = factory;
    FUN_14087d810(static_cast<char*>(FUN_140879650()) + 8, key, &self);
    return factory;
}
}   // namespace f4m_1410a4eb0

// @f4 0x1410a4f00
namespace f4m_1410a4f00 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d65330[];

struct Key1410a4f00 {
    const void* data;
};

struct FactoryManager1410a4f00 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager1410a4f00* FUN_140879650();
// Register a creator under a key.
void FUN_14087d810(void* factories, const Key1410a4f00& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory1410a4f00 {
    const void* const* vftable;

    AutoRegisterFactory1410a4f00* FUN_1410a4f00(const Key1410a4f00& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory1410a4f00* AutoRegisterFactory1410a4f00::FUN_1410a4f00(const Key1410a4f00& key)
{
    vftable = DAT_142d65330;
    void* self = this;
    FUN_14087d810(FUN_140879650()->factories, key, self);
    return this;
}
}   // namespace f4m_1410a4f00

// @f4 0x1410a4f50
namespace f4m_1410a4f50 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTargetSelectorStandard;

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
AutoRegisterFactory<BSTDerivedCreator<CombatTargetSelectorStandard, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1410a4f50

// @f4 0x1410a4fe0
namespace f4m_1410a4fe0 {
extern "C" {
    void FUN_1409b3be0(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
    uint64_t unk_field_3;
};

TargetObject* FUN_1410a4fe0(TargetObject* self, void* unk_arg1, void* unk_arg2) {
    FUN_1409b3be0(self);
    ((TargetObject*)self)->unk_field_2 = unk_arg2;
    return self;
}
}   // namespace f4m_1410a4fe0
