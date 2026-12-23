// src/f4staging/f4blk_1411f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1411f1010
namespace f4m_1411f1010 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1411f10d0(void*);

void FUN_1411f1010(Object* apArg1)
{
    FUN_1411f10d0(&apArg1->m8);
}
}   // namespace f4m_1411f1010

// @f4 0x1411f1250
namespace f4m_1411f1250 {
// src: PC_PDB_2019 0x1411f1250 (Game/AI/Combat/CombatPathingRequest.cpp)

namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_NONE = 0
    };

    unsigned GenerateCRC(unsigned& crc, const char* __restrict data, ForceCaseMode mode, unsigned len) throw();
}

// uiclassType of CombatPathBuilderStandard / CombatPathBuilderOpen (function-local statics) and their init guards
extern unsigned DAT_145a59514;
extern unsigned DAT_145a59518;
extern unsigned DAT_145a5951c;
extern unsigned DAT_145a59520;

class CombatPathBuilderStandard
{
public:
    static unsigned GetClassType()
    {
        if (!(DAT_145a59518 & 1))
        {
            DAT_145a59518 |= 1;
            unsigned crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderStandard", BSCRC32::FORCE_CASE_NONE, 0);
            DAT_145a59514 = crc;
        }
        return DAT_145a59514;
    }
};

class CombatPathBuilderOpen
{
public:
    static unsigned GetClassType()
    {
        if (!(DAT_145a59520 & 1))
        {
            DAT_145a59520 |= 1;
            unsigned crc;
            BSCRC32::GenerateCRC(crc, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
            DAT_145a5951c = crc;
        }
        return DAT_145a5951c;
    }
};

// src: PC_PDB_2019 (CombatPathingRequest, reduced to its flags at +0x144)
class CombatPathingRequest
{
public:
    unsigned int GetFlags() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x144);
    }

    bool IsPartial() const { return (GetFlags() & 1) != 0; }
    bool IsOpenPartial() const { if (IsOpen() && IsPartial()) return true; return false; }
    bool IsOpenComplete() const { if (IsOpen() && !IsPartial()) return true; return false; }
    bool IsOpen() const { return ((GetFlags() >> 1) & 1) != 0; }
};

class CombatPathingRequestMultiGoal : public CombatPathingRequest
{
};

namespace CombatPathBuilderUtilities
{
    template <class T>
    unsigned int GetBuilderType(T* apRequest)
    {
        if (apRequest->IsOpenPartial() || apRequest->IsOpenComplete())
            return CombatPathBuilderStandard::GetClassType();
        return CombatPathBuilderOpen::GetClassType();
    }

    template unsigned int GetBuilderType<const CombatPathingRequestMultiGoal>(const CombatPathingRequestMultiGoal* apRequest);

}
}   // namespace f4m_1411f1250

// @f4 0x1411f1300
namespace f4m_1411f1300 {
struct CombatPathBuilderHost {
    unsigned char unk000[0x144];
    unsigned int flags144;
    int FUN_1411f1300();
};

struct CombatPathKey {
    int id;
    CombatPathKey() {}
    CombatPathKey(const CombatPathKey& o) : id(o.id) {}
};

CombatPathKey FUN_141b10470(const char* name, int a, int b);

extern int DAT_145a59514;
extern int DAT_145a59518;

static inline int GetCombatPathKey() {
    if (!(DAT_145a59518 & 1)) {
        DAT_145a59518 |= 1;
        CombatPathKey key = FUN_141b10470("CombatPathBuilderStandard", 0, 0);
        DAT_145a59514 = key.id;
        return key.id;
    }
    return DAT_145a59514;
}

int CombatPathBuilderHost::FUN_1411f1300() {
    bool flagged = (flags144 >> 1) & 1;
    int value = flagged ? GetCombatPathKey() : GetCombatPathKey();
    return flagged ? value : value;
}
}   // namespace f4m_1411f1300

// @f4 0x1411f1360
namespace f4m_1411f1360 {
extern unsigned int DAT_145a59520;
extern unsigned int DAT_145a5951c;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen_1411f1360()
{
    if (!(DAT_145a59520 & 1))
    {
        DAT_145a59520 |= 1;
        unsigned int crc;
        FUN_141b10470(&crc, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = crc;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_1411f1360

// @f4 0x1411f13b0
namespace f4m_1411f13b0 {
class CombatPathingTypeSink
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool WriteTypeID(uint32_t typeID);
};

extern uint32_t DAT_145a5ce54;
extern uint32_t DAT_145a5ce50;
void FUN_141b10470(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyLocation": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyLocationType(CombatPathingTypeSink* sink)
{
    uint32_t typeID;
    if (!(DAT_145a5ce54 & 1)) {
        DAT_145a5ce54 |= 1;
        typeID = 0;
        FUN_141b10470(&typeID, "CombatPathingGoalPolicyLocation", nullptr, nullptr);
        DAT_145a5ce50 = typeID;
    }
    sink->WriteTypeID(DAT_145a5ce50);
}
}   // namespace f4m_1411f13b0

// @f4 0x1411f1430
namespace f4m_1411f1430 {
struct FUN_1411f1430_Self {
    void** vtable;
};

struct FUN_1411f1430_Arg {
    uint32_t* unk00;
    uint16_t unk08;
    uint16_t pad0a;
    uint32_t pad0c;
    float unk10;
    float unk14;
    float unk18;
};

extern "C" bool FUN_1411f1430(FUN_1411f1430_Self* self, FUN_1411f1430_Arg* arg)
{
    uint32_t* p = arg->unk00;
    uint32_t value = 0;
    if (p != nullptr) {
        value = *p;
    }
    typedef void (*VFunc58)(void*, uint32_t);
    typedef void (*VFunc30)(void*, uint16_t);
    typedef void (*VFunc08)(void*, float);
    void** vtable = self->vtable;
    reinterpret_cast<VFunc58>(vtable[0x58 / 8])(self, value);
    vtable = self->vtable;
    reinterpret_cast<VFunc30>(vtable[0x30 / 8])(self, arg->unk08);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arg->unk10);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arg->unk14);
    vtable = self->vtable;
    reinterpret_cast<VFunc08>(vtable[8 / 8])(self, arg->unk18);
    return true;
}
}   // namespace f4m_1411f1430

// @f4 0x1411f14b0
namespace f4m_1411f14b0 {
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

extern char DAT_142d7a808;
extern char DAT_142d7a848;
extern unsigned int DAT_145ada660;
extern unsigned int DAT_145ada664;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1411f14b0(Registrant* object)
{
    if ((DAT_145ada664 & 1) == 0) {
        DAT_145ada664 |= 1;
        DAT_145ada660 = FUN_14108a550("CombatPathingDebugData");
    }
    unsigned int handle;
    unsigned int id = DAT_145ada660;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d7a808;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7a848;
    return object;
}
}   // namespace f4m_1411f14b0

// @f4 0x1411f15a0
namespace f4m_1411f15a0 {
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

extern char DAT_142d7a788;
extern char DAT_142d7a7c8;
extern unsigned int DAT_145ada640;
extern unsigned int DAT_145ada644;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1411f15a0(Registrant* object)
{
    if ((DAT_145ada644 & 1) == 0) {
        DAT_145ada644 |= 1;
        DAT_145ada640 = FUN_14108a550("CombatPathingSearchArea");
    }
    unsigned int handle;
    unsigned int id = DAT_145ada640;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d7a788;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d7a7c8;
    return object;
}
}   // namespace f4m_1411f15a0

// @f4 0x1411f1690
namespace f4m_1411f1690 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingDebugData;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathingDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411f1690

// @f4 0x1411f16e0
namespace f4m_1411f16e0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestAdapter;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest > {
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
class AutoRegisterCreator<CombatPathingRequestAdapter, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestAdapter, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1411f16e0

// @f4 0x1411f1730
namespace f4m_1411f1730 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d7a6d8[];
extern const void* const DAT_142d7a6f8[];

struct FixedString1411f1730 {
    const char* data;
};

struct FactoryManager1411f1730 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1411f1730* FUN_14028a410();
// Register a creator under a name.
void FUN_14028ab10(void* factories, const FixedString1411f1730& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1411f1730 {
    const void* const* vftable;

    AutoRegisterCreator1411f1730* FUN_1411f1730(const FixedString1411f1730& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1411f1730* AutoRegisterCreator1411f1730::FUN_1411f1730(const FixedString1411f1730& name)
{
    vftable = DAT_142d7a6d8;
    void* self = this;
    FUN_14028ab10(FUN_14028a410()->factories, name, self);
    vftable = DAT_142d7a6f8;
    return this;
}
}   // namespace f4m_1411f1730

// @f4 0x1411f1780
namespace f4m_1411f1780 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestStandard;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest > {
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
class AutoRegisterCreator<CombatPathingRequestStandard, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestStandard, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1411f1780

// @f4 0x1411f17d0
namespace f4m_1411f17d0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingSearchArea;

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
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase > {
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
class AutoRegisterCreator<CombatPathingSearchArea, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingSearchArea, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1411f17d0

// @f4 0x1411f1820
namespace f4m_1411f1820 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingDebugData;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1411f1820

// @f4 0x1411f1870
namespace f4m_1411f1870 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestAdapter;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_1411f1870

// @f4 0x1411f18c0
namespace f4m_1411f18c0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestMultiGoal;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_1411f18c0

// @f4 0x1411f1910
namespace f4m_1411f1910 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingRequestStandard;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_1411f1910

// @f4 0x1411f1960
namespace f4m_1411f1960 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPathingSearchArea;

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
AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1411f1960

// @f4 0x1411f19b0
namespace f4m_1411f19b0 {
class CombatPathingRequestMultiGoal;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1411f19b0

// @f4 0x1411f1a70
namespace f4m_1411f1a70 {
class CombatPathingRequestStandard;
class CombatPathingRequestBuilder;

char* FUN_14028a4f0();
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);
bool FUN_140289100(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void FUN_14028a780(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestStandard, CombatPathingRequestBuilder>)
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

template AutoRegisterPathBuilderFactory<CombatPathingRequestStandard, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
}   // namespace f4m_1411f1a70

// @f4 0x1411f1b30
namespace f4m_1411f1b30 {
extern const uint8_t DAT_142d7a658;
extern const uint8_t DAT_142d7a698;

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
Factory* FUN_1411f1b30(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d7a658;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d7a698;
    return factory;
}
}   // namespace f4m_1411f1b30

// @f4 0x1411f1bf0
namespace f4m_1411f1bf0 {
extern const uint8_t DAT_142d7a6d8;
extern const uint8_t DAT_142d7a718;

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
Factory* FUN_1411f1bf0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d7a6d8;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d7a718;
    return factory;
}
}   // namespace f4m_1411f1bf0

// @f4 0x1411f1cb0
namespace f4m_1411f1cb0 {
struct PathingFactoryEntry;
struct PathingFactoryTable
{
    PathingFactoryEntry* Entries() const
    {
        const size_t entriesOffset = 0x618;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<PathingFactoryEntry* const*>(storage + entriesOffset);
    }
};

struct PathingFactoryManager
{
    PathingFactoryTable& Factories()
    {
        const size_t factoriesOffset = sizeof(void*);
        return *reinterpret_cast<PathingFactoryTable*>(reinterpret_cast<char*>(this) + factoriesOffset);
    }
};

struct PathingRequestRegistrar
{
    const void* const* dispatch;
    PathingRequestRegistrar* FUN_1411f1cb0(uint32_t type);
};

extern const void* const DAT_142d7a5d8[];
extern const void* const DAT_142d7a618[];
PathingFactoryManager* FUN_14028a410();
void FUN_141b107a0(uint32_t* hash, uint32_t type, uint32_t seed);
bool FUN_140288f90(PathingFactoryTable* table, PathingFactoryEntry* entries, uint32_t hash,
                   const uint32_t* type, PathingRequestRegistrar* const* creator, bool* inserted);
void FUN_14028a6d0(PathingFactoryTable* table);

PathingRequestRegistrar* PathingRequestRegistrar::FUN_1411f1cb0(uint32_t type)
{
    dispatch = DAT_142d7a5d8;
    const uint32_t requestType = type;
    PathingRequestRegistrar* creator = this;
    PathingFactoryTable& table = FUN_14028a410()->Factories();
    uint32_t hashOutput;
    FUN_141b107a0(&hashOutput, requestType, 0);
    const uint32_t hash = hashOutput;
    bool inserted;
    while (!FUN_140288f90(&table, table.Entries(), hash, &type, &creator, &inserted))
        FUN_14028a6d0(&table);
    dispatch = DAT_142d7a618;
    return this;
}
}   // namespace f4m_1411f1cb0

// @f4 0x1411f1d70
namespace f4m_1411f1d70 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1411f1d70(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1411f1d70

// @f4 0x1411f1d90
namespace f4m_1411f1d90 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1411f1d90: construct the array allocator and base, then return it.
void* FUN_1411f1d90(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1d90

// @f4 0x1411f1db0
namespace f4m_1411f1db0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1411f1db0: construct the array allocator and base, then return it.
void* FUN_1411f1db0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1db0

// @f4 0x1411f1dd0
namespace f4m_1411f1dd0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1411f1dd0: construct the array allocator and base, then return it.
void* FUN_1411f1dd0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1dd0

// @f4 0x1411f1df0
namespace f4m_1411f1df0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1411f1df0: construct the array allocator and base, then return it.
void* FUN_1411f1df0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1df0

// @f4 0x1411f1e10
namespace f4m_1411f1e10 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1411f1e10: construct the array allocator and base, then return it.
void* FUN_1411f1e10(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1411f1e10

// @f4 0x1411f1f20
namespace f4m_1411f1f20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x168];
    Object3* m170; // +0x170
    uint8_t pad178[0x50];
    int m1c8; // +0x1c8
    uint8_t pad1cc[0x4];
    void* m1d0; // +0x1d0
    void* m1d8; // +0x1d8
    unsigned short m1e0; // +0x1e0
    uint8_t pad1e2[0x6];
    float m1e8; // +0x1e8
    float m1ec; // +0x1ec
    float m1f0; // +0x1f0
    uint8_t pad1f4[0x4];
    unsigned char m1f8; // +0x1f8
};

struct Object2
{
    Object4* m0; // +0x0
    void* __restrict m8; // +0x8
    int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0x3];
    int m18; // +0x18
    unsigned char m1c; // +0x1c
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
    uint8_t pad8[0x8];
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    uint8_t pad1c[0x128];
    unsigned int m144; // +0x144
};

struct Object4
{
    uint8_t pad0[0x170];
    void* m170; // +0x170
};

extern unsigned char DAT_142d7a908[];
float FUN_1409b9eb0(void*);
void* FUN_1411e6950(void*);
void* FUN_1411ecd60(Object2*, void*);

void* FUN_1411f1f20(Object* apArg1)
{
    FUN_1411e6950(apArg1);
    apArg1->m1d0 = 0;
    Object2* sub = (Object2*)&apArg1->m1f8;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0x10000;
    sub->m14 = 0;
    sub->m18 = 0;
    sub->m1c = 0;
    Object3* value3 = apArg1->m170;
    apArg1->m0 = DAT_142d7a908;
    unsigned char result2 = value3->vf8(apArg1);
    if (result2 == 0)
    {
        apArg1->m1c8 = 2;
    }
    (&apArg1->m1d0)[0] = apArg1;
    if ((((uint8_t)(apArg1->m170->m144 >> 1) & 1)) == 0)
    {
        float value6 = apArg1->m170->m10;
        float value7;
        value7 = apArg1->m170->m14;
        float value8 = apArg1->m170->m18;
        (&apArg1->m1d8)[0] = 0;
        apArg1->m1e0 = 0xffff;
        apArg1->m1e8 = value6;
        apArg1->m1ec = value7;
        apArg1->m1f0 = value8;
    }
    FUN_1411ecd60(sub, apArg1);
    auto t1 = sub->m0->m170;
    float result4 = FUN_1409b9eb0(t1);
    sub->m1c = 0;
    (*(float*)&sub->m18) = result4;
    return apArg1;
}
}   // namespace f4m_1411f1f20
