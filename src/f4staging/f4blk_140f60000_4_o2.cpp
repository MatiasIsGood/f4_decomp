// src/f4staging/f4blk_140f60000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140f64000
namespace f4m_140f64000 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f64000(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f64000

// @f4 0x140f64080
namespace f4m_140f64080 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f64080(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f64080

// @f4 0x140f64110
namespace f4m_140f64110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f64110(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f64110

// @f4 0x140f64160
namespace f4m_140f64160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f64160(ManagedObject* const& object)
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
}   // namespace f4m_140f64160

// @f4 0x140f641e0
namespace f4m_140f641e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f641e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f641e0

// @f4 0x140f64200
namespace f4m_140f64200 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140f64200(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140f64200

// @f4 0x140f64270
namespace f4m_140f64270 {
// src: modding community (TESForm_140f64270, formType at 0x1A)
struct TESForm_140f64270
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_140f64270* const& form);

struct FormTypeFilter_140f64270
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_140f64270(const FormTypeFilter_140f64270* filter, TESForm_140f64270* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_140f64270

// @f4 0x140f642b0
namespace f4m_140f642b0 {
void FUN_1400115b0(void* apArg1);

int FUN_140f642b0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f642b0

// @f4 0x140f642f0
namespace f4m_140f642f0 {
struct Form_140f642f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f642f0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f642f0** form);

struct Functor_140f642f0
{
    const uint8_t* formType;
    Collector_140f642f0** collector;

    uint32_t operator()(Form_140f642f0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f642f0(Functor_140f642f0* self, Form_140f642f0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f642f0

// @f4 0x140f64320
namespace f4m_140f64320 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140f64320(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140f64320

// @f4 0x140f64490
namespace f4m_140f64490 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (slot 0 of ActorMovementDeltaSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorMovementDeltaSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->ActorMovementDeltaSmoothedChannel<Actor, float>::~ActorMovementDeltaSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f64490

// @f4 0x140f644e0
namespace f4m_140f644e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class ActorSpeedSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$ActorSpeedSmoothedChannel@VActor@@M@@)
template <>
class ActorSpeedSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorSpeedSmoothedChannel() {}
};

// src: RTTI (slot 0 of ActorSpeedSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorSpeedSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->ActorSpeedSmoothedChannel<Actor, float>::~ActorSpeedSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f644e0

// @f4 0x140f64530
namespace f4m_140f64530 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class ActorTurnDeltaSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$ActorTurnDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorTurnDeltaSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorTurnDeltaSmoothedChannel() {}
};

// src: RTTI (slot 0 of ActorTurnDeltaSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorTurnDeltaSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->ActorTurnDeltaSmoothedChannel<Actor, float>::~ActorTurnDeltaSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f64530

// @f4 0x140f64580
namespace f4m_140f64580 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class PlayerControllerXSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$PlayerControllerXSmoothedChannel@VActor@@M@@)
template <>
class PlayerControllerXSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~PlayerControllerXSmoothedChannel() {}
};

// src: RTTI (slot 0 of PlayerControllerXSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerControllerXSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->PlayerControllerXSmoothedChannel<Actor, float>::~PlayerControllerXSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f64580

// @f4 0x140f645d0
namespace f4m_140f645d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class PlayerControllerYSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$PlayerControllerYSmoothedChannel@VActor@@M@@)
template <>
class PlayerControllerYSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~PlayerControllerYSmoothedChannel() {}
};

// src: RTTI (slot 0 of PlayerControllerYSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerControllerYSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->PlayerControllerYSmoothedChannel<Actor, float>::~PlayerControllerYSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f645d0

// @f4 0x140f64620
namespace f4m_140f64620 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class PlayerFirstSpeedSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$PlayerFirstSpeedSmoothedChannel@VActor@@M@@)
template <>
class PlayerFirstSpeedSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~PlayerFirstSpeedSmoothedChannel() {}
};

// src: RTTI (slot 0 of PlayerFirstSpeedSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerFirstSpeedSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->PlayerFirstSpeedSmoothedChannel<Actor, float>::~PlayerFirstSpeedSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f64620

// @f4 0x140f64670
namespace f4m_140f64670 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Actor;

template <class T0, class T1> class ActorMovementDeltaSmoothedChannel;

template <class T0, class T1> class PlayerPitchDeltaSmoothedChannel;

// src: RTTI (.?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
template <>
class ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~ActorMovementDeltaSmoothedChannel() {}
};

// src: RTTI (.?AV?$PlayerPitchDeltaSmoothedChannel@VActor@@M@@)
template <>
class PlayerPitchDeltaSmoothedChannel<Actor, float> : public ActorMovementDeltaSmoothedChannel<Actor, float> {
public:
    virtual ~PlayerPitchDeltaSmoothedChannel() {}
};

// src: RTTI (slot 0 of PlayerPitchDeltaSmoothedChannel<Actor, float>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerPitchDeltaSmoothedChannel<Actor, float>* object, unsigned int flags)
{
    object->PlayerPitchDeltaSmoothedChannel<Actor, float>::~PlayerPitchDeltaSmoothedChannel();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f64670

// @f4 0x140f646f0
namespace f4m_140f646f0 {
extern "C" void FUN_140f64c80(__int64, __int64);

void FUN_140f646f0(__int64 a0, __int64 a1, __int64 a2)
{
    
    {
      __int64 v1002;
    
      {
        __int64 v_lh3;
        v1002 = (__int64)((__int64)&v_lh3);
      }
      FUN_140f64c80((__int64)((((__int64)(a1)))), (__int64)(v1002));
    }
    return;
}
}   // namespace f4m_140f646f0

// @f4 0x140f64710
namespace f4m_140f64710 {
struct Response_140f64710
{
    virtual ~Response_140f64710();
    volatile long refCount;
    long DecRefCount() throw()
    {
        return _InterlockedDecrement(&refCount);
    }
};

struct ResponsePtr_140f64710
{
    ResponsePtr_140f64710() throw() : ptr(0) {}
    ~ResponsePtr_140f64710() throw()
    {
        if (ptr && ptr->DecRefCount() == 0)
            delete ptr;
    }
    Response_140f64710* ptr;
};

struct NoOpFunctor_140f64710
{
    NoOpFunctor_140f64710() throw() {}
};

void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t initial) throw();

inline uint32_t HashKey_140f64710(const uint64_t& key) throw()
{
    uint32_t crc;
    FUN_141b10830(crc, key, 0);
    return crc;
}

struct ScatterTable_140f64710
{
    uint8_t data[0x20];
    void* entries;

    __declspec(noalias) bool FUN_140ddd7f0(void* apEntries, uint32_t hash, const uint64_t& key, const ResponsePtr_140f64710& value, NoOpFunctor_140f64710& functor) throw();
    void FUN_140df1b20() throw();

    bool Insert(const uint64_t& key, const ResponsePtr_140f64710& value) throw()
    {
        uint32_t hash = HashKey_140f64710(key);
        NoOpFunctor_140f64710 functor;
        while (!FUN_140ddd7f0(entries, hash, key, value, functor))
            FUN_140df1b20();
        return true;
    }
};

struct MapBase_140f64710
{
    virtual ~MapBase_140f64710();
};

struct MapObject_140f64710 : MapBase_140f64710, ScatterTable_140f64710
{
};

struct MapLookup_140f64710
{
    MapObject_140f64710* map;
};

extern uint64_t DAT_1458d5110;
extern uint64_t DAT_1458d5118;

__declspec(noalias) bool FUN_140f65360(const uint64_t& name, const MapLookup_140f64710& lookup, ResponsePtr_140f64710& response) throw();

struct Policy_140f64710
{
    void Initialize(MapObject_140f64710& arMapToInitialize) throw();
};

// src: PC_PDB_2019 0x140f64710
void Policy_140f64710::Initialize(MapObject_140f64710& arMapToInitialize) throw()
{
    MapLookup_140f64710 mapLookup;
    mapLookup.map = &arMapToInitialize;
    ResponsePtr_140f64710 sploadedResponse;

    if (FUN_140f65360(DAT_1458d5110, mapLookup, sploadedResponse))
        arMapToInitialize.Insert(DAT_1458d5110, sploadedResponse);

    if (FUN_140f65360(DAT_1458d5118, mapLookup, sploadedResponse))
        arMapToInitialize.Insert(DAT_1458d5118, sploadedResponse);
}
}   // namespace f4m_140f64710

// @f4 0x140f648c0
namespace f4m_140f648c0 {
// FUN_140f648c0: creates an object of the given kind through its registered creator and
// stores it in the output pointer; returns whether an object was produced.

struct CreatedObject
{
    virtual void DeleteThis(unsigned int a_flags);

    long refCount;
};

struct CreatedPtr
{
    CreatedPtr& operator=(CreatedObject* a_rhs)
    {
        CreatedObject* old = ptr;
        if (a_rhs != old) {
            if (a_rhs) {
                _InterlockedIncrement(&a_rhs->refCount);
            }
            ptr = a_rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return *this;
    }

    CreatedObject* ptr;
};

class ObjectCreator
{
public:
    virtual void Unk_00();
    virtual CreatedObject* Create();
};

struct CreatorRegistry
{
    ObjectCreator* FUN_140f66b70(void* a_kind);
};

struct ObjectFactory
{
    bool FUN_140f648c0(void* a_kind, CreatedPtr* a_out);
    CreatorRegistry* FUN_140f66d10();
};

bool ObjectFactory::FUN_140f648c0(void* a_kind, CreatedPtr* a_out)
{
    CreatedObject* created = 0;
    ObjectCreator* creator = FUN_140f66d10()->FUN_140f66b70(a_kind);
    if (creator) {
        created = creator->Create();
    }
    *a_out = created;
    return a_out->ptr != 0;
}
}   // namespace f4m_140f648c0

// @f4 0x140f64960
namespace f4m_140f64960 {
struct HashKey {
    uint32_t value;
};

struct HashEntry {
    uint64_t key;
    uint64_t value;
    uint64_t link;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* entries;
};

struct VisitState {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

struct VisitOwner {
    uint64_t field_00;
    VisitState state;
};

void FUN_141b10830(HashKey* hash, uint64_t key, uint32_t flags);
bool FUN_140f65af0(VisitState* state, void* context, uint32_t hash, HashEntry* entry, uint64_t* value, void* out);
void FUN_140f66ea0(VisitState* state);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end) {
    return current < end && current->link == 0;
}

static inline void VisitEntry(VisitState* state, HashEntry* current, uint64_t* value) {
    HashKey hash;
    FUN_141b10830(&hash, current->key, 0);
    uint32_t hashValue = hash.value;
    uint8_t discarded;
    if (!FUN_140f65af0(state, state->field_20, hashValue, current, value, &discarded)) {
        do {
            FUN_140f66ea0(state);
        } while (!FUN_140f65af0(state, state->field_20, hashValue, current, value, &discarded));
    }
}

// Walks the occupied entries of a table, visiting each one.
void FUN_140f64960(HashTable* table, VisitOwner** ownerRef) {
    HashEntry* last = 0;
    HashEntry* current = 0;
    HashEntry* end = 0;
    if (table->entries != 0) {
        current = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(current, end)) {
            ++current;
        }
    }
    if (table->entries != 0) {
        last = table->entries + table->capacity;
    }
    while (current != last) {
        VisitEntry(&(*ownerRef)->state, current, &current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
}
}   // namespace f4m_140f64960

// @f4 0x140f64a80
namespace f4m_140f64a80 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_140f64a80(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_140f64a80

// @f4 0x140f64af0
namespace f4m_140f64af0 {
// FUN_140f64af0: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table: hands each entry in use (its key and value) to the callback, marks it free and destroys its key; when asked,
// also lets go of the entry block. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void FUN_140f64af0(EntryCallback callback, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x1808];
    Entry* entries;
};

void ScatterTable::FUN_140f64af0(EntryCallback callback, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                callback(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (release)
        {
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_140f64af0

// @f4 0x140f64b90
namespace f4m_140f64b90 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;  // 00
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An intrusively reference-counted object with a virtual destructor.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    volatile long refCount;  // 08
};

// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr
{
    RefCountedObject* object;

    ~RefCountedPtr()
    {
        RefCountedObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }
};

// One slot of a hash table keyed by string.
struct HashEntry
{
    BSFixedString key;    // 00
    RefCountedPtr value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr* value);

// String-keyed hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void FUN_140f64b90(HashTable* table, HashEntryVisitor visitor, bool release)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                visitor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        if (release) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace f4m_140f64b90
