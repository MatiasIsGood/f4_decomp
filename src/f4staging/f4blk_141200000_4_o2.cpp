// src/f4staging/f4blk_141200000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141204010
namespace f4m_141204010 {
extern char DAT_142d7b2d0;
extern char DAT_142d7b310;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1412248d0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141204010(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1412248d0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7b2d0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7b310;
    return object;
}
}   // namespace f4m_141204010

// @f4 0x1412040d0
namespace f4m_1412040d0 {
extern char DAT_142d7add0;
extern char DAT_142d7ae10;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_1412249b0();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1412040d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_1412249b0();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7add0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7ae10;
    return object;
}
}   // namespace f4m_1412040d0

// @f4 0x141204190
namespace f4m_141204190 {
struct PathFactory
{
    const void* const* dispatch;
};

struct FactoryEntry
{
    uint32_t key;
    PathFactory* factory;
    FactoryEntry* next;
};
struct FactoryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    uint64_t managerState;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const void* const DAT_142d7b050[];
extern const void* const DAT_142d7b090[];

uint32_t FUN_141224a90();
FactoryManager* FUN_140879650();
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14085b100(FactoryTable* table, FactoryEntry* entries,
    uint32_t hash, const uint32_t* key, PathFactory* const* factory,
    const FactoryKeyPolicy* policy);
void FUN_14087a680(FactoryTable* table);

PathFactory* FUN_141204190(PathFactory* factory)
{
    FactoryKeyPolicy policy;
    const uint32_t type = FUN_141224a90();
    PathFactory* creator = factory;
    const uint32_t key = type;
    factory->dispatch = DAT_142d7b050;
    FactoryTable* table = &FUN_140879650()->table;
    uint32_t hashOutput;
    FUN_141b107a0(&hashOutput, type, 0);
    const uint32_t hash = hashOutput;
    while (!FUN_14085b100(table, table->entries, hash, &key, &creator, &policy))
    {
        FUN_14087a680(table);
    }
    factory->dispatch = DAT_142d7b090;
    return factory;
}
}   // namespace f4m_141204190

// @f4 0x141204250
namespace f4m_141204250 {
extern char DAT_142d7bf50;
extern char DAT_142d7bf90;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141224b70();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_141204250(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141224b70();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7bf50;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7bf90;
    return object;
}
}   // namespace f4m_141204250

// @f4 0x141204310
namespace f4m_141204310 {
struct PathFactory
{
    const void* const* dispatch;
};

struct FactoryEntry
{
    uint32_t key;
    PathFactory* factory;
    FactoryEntry* next;
};
struct FactoryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    uint64_t managerState;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const void* const DAT_142d7ba50[];
extern const void* const DAT_142d7ba90[];

uint32_t FUN_141224c50();
FactoryManager* FUN_140879650();
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14085b100(FactoryTable* table, FactoryEntry* entries,
    uint32_t hash, const uint32_t* key, PathFactory* const* factory,
    const FactoryKeyPolicy* policy);
void FUN_14087a680(FactoryTable* table);

PathFactory* FUN_141204310(PathFactory* factory)
{
    FactoryKeyPolicy policy;
    const uint32_t type = FUN_141224c50();
    PathFactory* creator = factory;
    const uint32_t key = type;
    factory->dispatch = DAT_142d7ba50;
    FactoryTable* table = &FUN_140879650()->table;
    uint32_t hashOutput;
    FUN_141b107a0(&hashOutput, type, 0);
    const uint32_t hash = hashOutput;
    while (!FUN_14085b100(table, table->entries, hash, &key, &creator, &policy))
    {
        FUN_14087a680(table);
    }
    factory->dispatch = DAT_142d7ba90;
    return factory;
}
}   // namespace f4m_141204310

// @f4 0x1412043d0
namespace f4m_1412043d0 {
extern char DAT_142d7bcd0;
extern char DAT_142d7bd10;

struct ObjectRegistration {
    void* vtable;
};

struct FactoryManager {
    char fields_0000[0x3018];
    void* table;
};

struct FactoryRegistry {
    void* field_0000;
    FactoryManager manager;
};

uint32_t FUN_141224d30();
FactoryRegistry* FUN_140879650();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
void FUN_14087a680(FactoryManager* manager);
bool FUN_14085b100(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* FUN_1412043d0(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = FUN_141224d30();
    owner = object;
    key = id;
    object->vtable = &DAT_142d7bcd0;
    FactoryManager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&hash, id, 0);
    uint32_t bucket = hash;
    while (!FUN_14085b100(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7bd10;
    return object;
}
}   // namespace f4m_1412043d0

// @f4 0x141204490
namespace f4m_141204490 {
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

extern char DAT_142d7d5d0;
extern char DAT_142d7d610;
extern unsigned int DAT_145ad9020;
extern unsigned int DAT_145ad9024;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141204490(Registrant* object)
{
    if ((DAT_145ad9024 & 1) == 0) {
        DAT_145ad9024 |= 1;
        DAT_145ad9020 = FUN_14108a550("CombatApproachTargetPathController");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad9020;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d7d5d0;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7d610;
    return object;
}
}   // namespace f4m_141204490

// @f4 0x141204580
namespace f4m_141204580 {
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

extern char DAT_142d7d650;
extern char DAT_142d7d690;
extern unsigned int DAT_145a5952c;
extern unsigned int DAT_145a59530;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_141204580(Registrant* object)
{
    if ((DAT_145a59530 & 1) == 0) {
        DAT_145a59530 |= 1;
        DAT_145a5952c = FUN_14108a550("CombatFollowTargetPathController");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5952c;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d7d650;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7d690;
    return object;
}
}   // namespace f4m_141204580

// @f4 0x141204670
namespace f4m_141204670 {
// vtables of AutoRegisterFactory<BSTDerivedCreator<CombatPathingTweener, CombatObjectBase>, ...> and
// AutoRegisterCombatObject<CombatPathingTweener>
extern const void* const DAT_142d7d6d0;
extern const void* const DAT_142d7d710;

// Cached combat object type id for "CombatPathingTweener" and its init guard.
extern unsigned int DAT_145ada9b4;
extern unsigned int DAT_145ada9b0;

// Combat object factory table: a fixed-size hash map of creators keyed by type id.
struct CombatObjectCreatorMap {
    uint8_t buckets[0x3018];
    void* sentinel;
};

unsigned int FUN_14108a550(const char* name);
void* FUN_140879650();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_14085b100(CombatObjectCreatorMap* map, void* sentinel, unsigned int hash, const unsigned int* key,
                   const void* const* creator, void* inserted);
void FUN_14087a680(CombatObjectCreatorMap* map);

// src: RTTI AutoRegisterCombatObject<CombatPathingTweener> (constructor): registers the creator under its type id
// with the combat object factory manager, growing the table until the insert succeeds.
const void** AutoRegisterCombatObject_CombatPathingTweener(const void** creator)
{
    if (!(DAT_145ada9b4 & 1)) {
        DAT_145ada9b4 |= 1;
        DAT_145ada9b0 = FUN_14108a550("CombatPathingTweener");
    }
    unsigned int typeId = DAT_145ada9b0;
    unsigned int key = typeId;
    *creator = &DAT_142d7d6d0;
    const void* self = creator;
    CombatObjectCreatorMap* map =
        reinterpret_cast<CombatObjectCreatorMap*>(static_cast<char*>(FUN_140879650()) + 8);
    unsigned int hashed;
    FUN_141b107a0(&hashed, typeId, 0);
    unsigned int hash = hashed;
    char inserted;
    while (!FUN_14085b100(map, map->sentinel, hash, &key, &self, &inserted)) {
        FUN_14087a680(map);
    }
    *creator = &DAT_142d7d710;
    return creator;
}
}   // namespace f4m_141204670

// @f4 0x141204760
namespace f4m_141204760 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7cb30;
extern char DAT_142d7cb50;
extern char DAT_142d7cb70;
extern char DAT_142d7cb90;

void FUN_141203890(Part* part);
void FUN_141202b10(Part* part);
void FUN_141201d90(Part* part);
void FUN_141201010(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_141204760(Request* object)
{
    FUN_141203890(&object->part_00);
    FUN_141202b10(&object->part_08);
    FUN_141201d90(&object->part_10);
    FUN_141201010(&object->part_18);
    object->part_00.vtable = &DAT_142d7cb30;
    object->part_08.vtable = &DAT_142d7cb50;
    object->part_10.vtable = &DAT_142d7cb70;
    object->part_18.vtable = &DAT_142d7cb90;
    return object;
}
}   // namespace f4m_141204760

// @f4 0x1412047e0
namespace f4m_1412047e0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7c630;
extern char DAT_142d7c650;
extern char DAT_142d7c670;
extern char DAT_142d7c690;

void FUN_141203950(Part* part);
void FUN_141202bd0(Part* part);
void FUN_141201e50(Part* part);
void FUN_1412010d0(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_1412047e0(Request* object)
{
    FUN_141203950(&object->part_00);
    FUN_141202bd0(&object->part_08);
    FUN_141201e50(&object->part_10);
    FUN_1412010d0(&object->part_18);
    object->part_00.vtable = &DAT_142d7c630;
    object->part_08.vtable = &DAT_142d7c650;
    object->part_10.vtable = &DAT_142d7c670;
    object->part_18.vtable = &DAT_142d7c690;
    return object;
}
}   // namespace f4m_1412047e0

// @f4 0x141204860
namespace f4m_141204860 {
struct FlightReferenceRegistration;
void FUN_141203a10(FlightReferenceRegistration* registration);

struct FlightReferenceRegistration
{
    const void* dispatch;
    FlightReferenceRegistration() { FUN_141203a10(this); }
};

struct FlightPathRegistration;
void FUN_141202c90(FlightPathRegistration* registration);

struct FlightPathRegistration
{
    const void* dispatch;
    FlightPathRegistration() { FUN_141202c90(this); }
};

struct FlightDestinationRegistration;
void FUN_141201f10(FlightDestinationRegistration* registration);

struct FlightDestinationRegistration
{
    const void* dispatch;
    FlightDestinationRegistration() { FUN_141201f10(this); }
};

struct FlightRequestRegistration;
void FUN_141201190(FlightRequestRegistration* registration);

struct FlightRequestRegistration
{
    const void* dispatch;
    FlightRequestRegistration() { FUN_141201190(this); }
};

extern const void* DAT_142d7c8b0[];
extern const void* DAT_142d7c8d0[];
extern const void* DAT_142d7c8f0[];
extern const void* DAT_142d7c910[];

struct CombatFlightRegistration : FlightReferenceRegistration, FlightPathRegistration, FlightDestinationRegistration, FlightRequestRegistration
{
    CombatFlightRegistration();
    CombatFlightRegistration* FUN_141204860();
};

__forceinline CombatFlightRegistration::CombatFlightRegistration()
{
    FlightReferenceRegistration::dispatch = DAT_142d7c8b0;
    FlightPathRegistration::dispatch = DAT_142d7c8d0;
    FlightDestinationRegistration::dispatch = DAT_142d7c8f0;
    FlightRequestRegistration::dispatch = DAT_142d7c910;
}

CombatFlightRegistration* CombatFlightRegistration::FUN_141204860()
{
    this->CombatFlightRegistration::CombatFlightRegistration();
    return this;
}
}   // namespace f4m_141204860

// @f4 0x1412048e0
namespace f4m_1412048e0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7d530;
extern char DAT_142d7d550;
extern char DAT_142d7d570;
extern char DAT_142d7d590;

void FUN_141203ad0(Part* part);
void FUN_141202d50(Part* part);
void FUN_141201fd0(Part* part);
void FUN_141201250(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_1412048e0(Request* object)
{
    FUN_141203ad0(&object->part_00);
    FUN_141202d50(&object->part_08);
    FUN_141201fd0(&object->part_10);
    FUN_141201250(&object->part_18);
    object->part_00.vtable = &DAT_142d7d530;
    object->part_08.vtable = &DAT_142d7d550;
    object->part_10.vtable = &DAT_142d7d570;
    object->part_18.vtable = &DAT_142d7d590;
    return object;
}
}   // namespace f4m_1412048e0

// @f4 0x141204960
namespace f4m_141204960 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7d2b0;
extern char DAT_142d7d2d0;
extern char DAT_142d7d2f0;
extern char DAT_142d7d310;

void FUN_141203b90(Part* part);
void FUN_141202e10(Part* part);
void FUN_141202090(Part* part);
void FUN_141201310(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_141204960(Request* object)
{
    FUN_141203b90(&object->part_00);
    FUN_141202e10(&object->part_08);
    FUN_141202090(&object->part_10);
    FUN_141201310(&object->part_18);
    object->part_00.vtable = &DAT_142d7d2b0;
    object->part_08.vtable = &DAT_142d7d2d0;
    object->part_10.vtable = &DAT_142d7d2f0;
    object->part_18.vtable = &DAT_142d7d310;
    return object;
}
}   // namespace f4m_141204960

// @f4 0x1412049e0
namespace f4m_1412049e0 {
extern "C" void FUN_141203c50(void* object);
extern "C" void FUN_141202ed0(void* object);
extern "C" void FUN_141202150(void* object);
extern "C" void FUN_1412013d0(void* object);

extern "C" uint8_t DAT_142d7d030[];
extern "C" uint8_t DAT_142d7d050[];
extern "C" uint8_t DAT_142d7d070[];
extern "C" uint8_t DAT_142d7d090[];

// One base subobject: only its vtable pointer is modelled.
// src: RTTI (class keys ??_7?$AutoRegisterCombatPath@VCombatPathRequestLanding@@
// VCombatPathDestinationLocation@@@?A0x080ae965@@6B@ and its secondary bases)
struct BaseSlot
{
    void* m_pVtable;
};

// The landing-path object: four polymorphic bases laid out at 0, 8, 0x10, 0x18.
// src: RTTI (class keys above)
struct CombatPathLanding
{
    BaseSlot m_kBase0;  // 0x00
    BaseSlot m_kBase1;  // 0x08
    BaseSlot m_kBase2;  // 0x10
    BaseSlot m_kBase3;  // 0x18
};

// src: reasoned name — constructs the four bases and installs their vtables.
CombatPathLanding* CombatPathLanding_Ctor(CombatPathLanding* self)
{
    FUN_141203c50(&self->m_kBase0);
    FUN_141202ed0(&self->m_kBase1);
    FUN_141202150(&self->m_kBase2);
    FUN_1412013d0(&self->m_kBase3);

    self->m_kBase0.m_pVtable = DAT_142d7d030;
    self->m_kBase1.m_pVtable = DAT_142d7d050;
    self->m_kBase2.m_pVtable = DAT_142d7d070;
    self->m_kBase3.m_pVtable = DAT_142d7d090;

    return self;
}
}   // namespace f4m_1412049e0

// @f4 0x141204a60
namespace f4m_141204a60 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7b730;
extern char DAT_142d7b750;
extern char DAT_142d7b770;
extern char DAT_142d7b790;

void FUN_141203d10(Part* part);
void FUN_141202f90(Part* part);
void FUN_141202210(Part* part);
void FUN_141201490(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_141204a60(Request* object)
{
    FUN_141203d10(&object->part_00);
    FUN_141202f90(&object->part_08);
    FUN_141202210(&object->part_10);
    FUN_141201490(&object->part_18);
    object->part_00.vtable = &DAT_142d7b730;
    object->part_08.vtable = &DAT_142d7b750;
    object->part_10.vtable = &DAT_142d7b770;
    object->part_18.vtable = &DAT_142d7b790;
    return object;
}
}   // namespace f4m_141204a60

// @f4 0x141204ae0
namespace f4m_141204ae0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7b9b0;
extern char DAT_142d7b9d0;
extern char DAT_142d7b9f0;
extern char DAT_142d7ba10;

void FUN_141203dd0(Part* part);
void FUN_141203050(Part* part);
void FUN_1412022d0(Part* part);
void FUN_141201550(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_141204ae0(Request* object)
{
    FUN_141203dd0(&object->part_00);
    FUN_141203050(&object->part_08);
    FUN_1412022d0(&object->part_10);
    FUN_141201550(&object->part_18);
    object->part_00.vtable = &DAT_142d7b9b0;
    object->part_08.vtable = &DAT_142d7b9d0;
    object->part_10.vtable = &DAT_142d7b9f0;
    object->part_18.vtable = &DAT_142d7ba10;
    return object;
}
}   // namespace f4m_141204ae0

// @f4 0x141204b60
namespace f4m_141204b60 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7cdb0;
extern char DAT_142d7cdd0;
extern char DAT_142d7cdf0;
extern char DAT_142d7ce10;

void FUN_141203e90(Part* part);
void FUN_141203110(Part* part);
void FUN_141202390(Part* part);
void FUN_141201610(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_141204b60(Request* object)
{
    FUN_141203e90(&object->part_00);
    FUN_141203110(&object->part_08);
    FUN_141202390(&object->part_10);
    FUN_141201610(&object->part_18);
    object->part_00.vtable = &DAT_142d7cdb0;
    object->part_08.vtable = &DAT_142d7cdd0;
    object->part_10.vtable = &DAT_142d7cdf0;
    object->part_18.vtable = &DAT_142d7ce10;
    return object;
}
}   // namespace f4m_141204b60

// @f4 0x141204be0
namespace f4m_141204be0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7c3b0;
extern char DAT_142d7c3d0;
extern char DAT_142d7c3f0;
extern char DAT_142d7c410;

void FUN_141203f50(Part* part);
void FUN_1412031d0(Part* part);
void FUN_141202450(Part* part);
void FUN_1412016d0(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_141204be0(Request* object)
{
    FUN_141203f50(&object->part_00);
    FUN_1412031d0(&object->part_08);
    FUN_141202450(&object->part_10);
    FUN_1412016d0(&object->part_18);
    object->part_00.vtable = &DAT_142d7c3b0;
    object->part_08.vtable = &DAT_142d7c3d0;
    object->part_10.vtable = &DAT_142d7c3f0;
    object->part_18.vtable = &DAT_142d7c410;
    return object;
}
}   // namespace f4m_141204be0

// @f4 0x141204c60
namespace f4m_141204c60 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7b4b0;
extern char DAT_142d7b4d0;
extern char DAT_142d7b4f0;
extern char DAT_142d7b510;

void FUN_141204010(Part* part);
void FUN_141203290(Part* part);
void FUN_141202510(Part* part);
void FUN_141201790(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_141204c60(Request* object)
{
    FUN_141204010(&object->part_00);
    FUN_141203290(&object->part_08);
    FUN_141202510(&object->part_10);
    FUN_141201790(&object->part_18);
    object->part_00.vtable = &DAT_142d7b4b0;
    object->part_08.vtable = &DAT_142d7b4d0;
    object->part_10.vtable = &DAT_142d7b4f0;
    object->part_18.vtable = &DAT_142d7b510;
    return object;
}
}   // namespace f4m_141204c60

// @f4 0x141204ce0
namespace f4m_141204ce0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7afb0;
extern char DAT_142d7afd0;
extern char DAT_142d7aff0;
extern char DAT_142d7b010;

void FUN_1412040d0(Part* part);
void FUN_141203350(Part* part);
void FUN_1412025d0(Part* part);
void FUN_141201850(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_141204ce0(Request* object)
{
    FUN_1412040d0(&object->part_00);
    FUN_141203350(&object->part_08);
    FUN_1412025d0(&object->part_10);
    FUN_141201850(&object->part_18);
    object->part_00.vtable = &DAT_142d7afb0;
    object->part_08.vtable = &DAT_142d7afd0;
    object->part_10.vtable = &DAT_142d7aff0;
    object->part_18.vtable = &DAT_142d7b010;
    return object;
}
}   // namespace f4m_141204ce0

// @f4 0x141204d60
namespace f4m_141204d60 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7b230;
extern char DAT_142d7b250;
extern char DAT_142d7b270;
extern char DAT_142d7b290;

void FUN_141204190(Part* part);
void FUN_141203410(Part* part);
void FUN_141202690(Part* part);
void FUN_141201910(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_141204d60(Request* object)
{
    FUN_141204190(&object->part_00);
    FUN_141203410(&object->part_08);
    FUN_141202690(&object->part_10);
    FUN_141201910(&object->part_18);
    object->part_00.vtable = &DAT_142d7b230;
    object->part_08.vtable = &DAT_142d7b250;
    object->part_10.vtable = &DAT_142d7b270;
    object->part_18.vtable = &DAT_142d7b290;
    return object;
}
}   // namespace f4m_141204d60

// @f4 0x141204de0
namespace f4m_141204de0 {
struct PathFactoryRegistration
{
    const void* dispatch;
};

struct StraightPathRegistration
{
    PathFactoryRegistration location;
    PathFactoryRegistration target;
    PathFactoryRegistration cover;
    PathFactoryRegistration fallback;

    StraightPathRegistration* FUN_141204de0();
};

void FUN_141204250(PathFactoryRegistration* registration) throw();
void FUN_1412034d0(PathFactoryRegistration* registration) throw();
void FUN_141202750(PathFactoryRegistration* registration) throw();
void FUN_1412019d0(PathFactoryRegistration* registration) throw();

extern const void* const DAT_142d7c130[];
extern const void* const DAT_142d7c150[];
extern const void* const DAT_142d7c170[];
extern const void* const DAT_142d7c190[];

StraightPathRegistration* StraightPathRegistration::FUN_141204de0()
{
    FUN_141204250(&location);
    FUN_1412034d0(&target);
    FUN_141202750(&cover);
    FUN_1412019d0(&fallback);
    location.dispatch = DAT_142d7c130;
    target.dispatch = DAT_142d7c150;
    cover.dispatch = DAT_142d7c170;
    fallback.dispatch = DAT_142d7c190;
    return this;
}
}   // namespace f4m_141204de0

// @f4 0x141204e60
namespace f4m_141204e60 {
void FUN_141201a90(char*);
void FUN_141202810(char*);
void FUN_141203590(char*);
void FUN_141204310(char*);
extern char DAT_142d7bc30[];
extern char DAT_142d7bc50[];
extern char DAT_142d7bc70[];
extern char DAT_142d7bc90[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_141204e60(char* p0)
{
    FUN_141204310(p0);
    FUN_141203590((p0 + 0x8));
    FUN_141202810((p0 + 0x10));
    FUN_141201a90((p0 + 0x18));
    *reinterpret_cast<char**>(p0) = DAT_142d7bc30;
    *reinterpret_cast<char**>((p0 + 0x8)) = DAT_142d7bc50;
    *reinterpret_cast<char**>((p0 + 0x10)) = DAT_142d7bc70;
    *reinterpret_cast<char**>((p0 + 0x18)) = DAT_142d7bc90;
    return p0;
}
}   // namespace f4m_141204e60

// @f4 0x141204ee0
namespace f4m_141204ee0 {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char DAT_142d7beb0;
extern char DAT_142d7bed0;
extern char DAT_142d7bef0;
extern char DAT_142d7bf10;

void FUN_1412043d0(Part* part);
void FUN_141203650(Part* part);
void FUN_1412028d0(Part* part);
void FUN_141201b50(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* FUN_141204ee0(Request* object)
{
    FUN_1412043d0(&object->part_00);
    FUN_141203650(&object->part_08);
    FUN_1412028d0(&object->part_10);
    FUN_141201b50(&object->part_18);
    object->part_00.vtable = &DAT_142d7beb0;
    object->part_08.vtable = &DAT_142d7bed0;
    object->part_10.vtable = &DAT_142d7bef0;
    object->part_18.vtable = &DAT_142d7bf10;
    return object;
}
}   // namespace f4m_141204ee0

// @f4 0x141204f60
namespace f4m_141204f60 {
extern int FUN_141224e10();
extern void FUN_141208480(void* subobject, int value);
extern void FUN_141208240(void* subobject, int value);
extern void FUN_141205080(void* subobject);

extern char DAT_142d7de98;
extern char DAT_142d7deb8;
extern char DAT_142d7ded0;
extern char DAT_142d7def0;
extern char DAT_142d7df10;
extern char DAT_142d7df30;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* FUN_141204f60(MultiBaseObject* object)
{
    FUN_141208480(&object->vtable0, FUN_141224e10());
    FUN_141208240(&object->vtable1, FUN_141224e10());
    FUN_141205080(&object->vtable2);
    object->vtable0 = &DAT_142d7de98;
    object->vtable1 = &DAT_142d7deb8;
    object->vtable2 = &DAT_142d7ded0;
    object->vtable3 = &DAT_142d7def0;
    object->vtable4 = &DAT_142d7df10;
    object->vtable5 = &DAT_142d7df30;
    return object;
}
}   // namespace f4m_141204f60

// @f4 0x141204ff0
namespace f4m_141204ff0 {
extern int FUN_141102890();
extern void FUN_141208540(void* subobject, int value);
extern void FUN_141208300(void* subobject, int value);
extern void FUN_141205100(void* subobject);

extern char DAT_142d7dac8;
extern char DAT_142d7dae8;
extern char DAT_142d7db00;
extern char DAT_142d7db20;
extern char DAT_142d7db40;
extern char DAT_142d7db60;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* FUN_141204ff0(MultiBaseObject* object)
{
    FUN_141208540(&object->vtable0, FUN_141102890());
    FUN_141208300(&object->vtable1, FUN_141102890());
    FUN_141205100(&object->vtable2);
    object->vtable0 = &DAT_142d7dac8;
    object->vtable1 = &DAT_142d7dae8;
    object->vtable2 = &DAT_142d7db00;
    object->vtable3 = &DAT_142d7db20;
    object->vtable4 = &DAT_142d7db40;
    object->vtable5 = &DAT_142d7db60;
    return object;
}
}   // namespace f4m_141204ff0
