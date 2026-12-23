// src/f4staging/f4blk_140ff0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include "MemoryManager.h"

// @f4 0x140ff7040
namespace f4m_140ff7040 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMatchTargetAimController;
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
AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_140ff7040

// @f4 0x140ff7090
namespace f4m_140ff7090 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMeleeAimController;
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
AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_140ff7090

// @f4 0x140ff70e0
namespace f4m_140ff70e0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatProjectileAimController;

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
AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_140ff70e0

// @f4 0x140ff7130
namespace f4m_140ff7130 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatProjectileDebugData;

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
AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_140ff7130

// @f4 0x140ff7180
namespace f4m_140ff7180 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTrackTargetAimController;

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
AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_140ff7180

// @f4 0x140ff71d0
namespace f4m_140ff71d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ff71d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ff71d0

// @f4 0x140ff71f0
namespace f4m_140ff71f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ff71f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ff71f0

// @f4 0x140ff7510
namespace f4m_140ff7510 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142d591a8[];
extern uint8_t DAT_142d593b8[];
extern uint32_t DAT_145c08e70;
void FUN_141b41d70(uint64_t, uint64_t);

uint64_t * FUN_140ff7510(uint64_t *argument1,int64_t argument2)

{
  int64_t value1;
  
  *(uint32_t *)(argument1 + 1) = 0;
  *argument1 = (uint64_t)DAT_142c4cc38;
  _InterlockedIncrement((long *)(&DAT_145c08e70));
  *argument1 = (uint64_t)DAT_142d591a8;
  argument1[2] = *(uint64_t *)(argument2 + 0x10);
  *(uint32_t *)(argument1 + 3) = *(uint32_t *)(argument2 + 0x18);
  *(uint32_t *)((int64_t)argument1 + 0x1c) = *(uint32_t *)(argument2 + 0x1c);
  *(uint32_t *)(argument1 + 4) = *(uint32_t *)(argument2 + 0x20);
  *(uint32_t *)((int64_t)argument1 + 0x24) = *(uint32_t *)(argument2 + 0x24);
  *(uint32_t *)(argument1 + 5) = *(uint32_t *)(argument2 + 0x28);
  *(uint32_t *)((int64_t)argument1 + 0x2c) = *(uint32_t *)(argument2 + 0x2c);
  *(uint32_t *)(argument1 + 6) = *(uint32_t *)(argument2 + 0x30);
  *(uint32_t *)((int64_t)argument1 + 0x34) = *(uint32_t *)(argument2 + 0x34);
  argument1[7] = *(uint64_t *)(argument2 + 0x38);
  *argument1 = (uint64_t)DAT_142d593b8;
  argument1[8] = *(uint64_t *)(argument2 + 0x40);
  *(uint32_t *)(argument1 + 9) = *(uint32_t *)(argument2 + 0x48);
  *(uint32_t *)((int64_t)argument1 + 0x4c) = *(uint32_t *)(argument2 + 0x4c);
  *(uint32_t *)(argument1 + 10) = *(uint32_t *)(argument2 + 0x50);
  *(uint32_t *)((int64_t)argument1 + 0x54) = *(uint32_t *)(argument2 + 0x54);
  *(uint32_t *)(argument1 + 0xb) = *(uint32_t *)(argument2 + 0x58);
  *(uint32_t *)((int64_t)argument1 + 0x5c) = *(uint32_t *)(argument2 + 0x5c);
  *(uint32_t *)(argument1 + 0xc) = *(uint32_t *)(argument2 + 0x60);
  *(uint32_t *)((int64_t)argument1 + 100) = *(uint32_t *)(argument2 + 100);
  *(uint32_t *)(argument1 + 0xd) = *(uint32_t *)(argument2 + 0x68);
  *(uint64_t *)((int64_t)argument1 + 0x6c) = *(uint64_t *)(argument2 + 0x6c);
  *(uint32_t *)((int64_t)argument1 + 0x74) = *(uint32_t *)(argument2 + 0x74);
  *(uint32_t *)(argument1 + 0xf) = *(uint32_t *)(argument2 + 0x78);
  *(uint32_t *)((int64_t)argument1 + 0x7c) = *(uint32_t *)(argument2 + 0x7c);
  *(uint32_t *)(argument1 + 0x10) = *(uint32_t *)(argument2 + 0x80);
  *(uint32_t *)((int64_t)argument1 + 0x84) = *(uint32_t *)(argument2 + 0x84);
  *(uint32_t *)(argument1 + 0x11) = *(uint32_t *)(argument2 + 0x88);
  *(uint32_t *)((int64_t)argument1 + 0x8c) = *(uint32_t *)(argument2 + 0x8c);
  *(uint32_t *)(argument1 + 0x12) = *(uint32_t *)(argument2 + 0x90);
  *(uint32_t *)((int64_t)argument1 + 0x94) = *(uint32_t *)(argument2 + 0x94);
  *(uint32_t *)(argument1 + 0x13) = *(uint32_t *)(argument2 + 0x98);
  *(uint32_t *)((int64_t)argument1 + 0x9c) = *(uint32_t *)(argument2 + 0x9c);
  *(uint32_t *)(argument1 + 0x14) = *(uint32_t *)(argument2 + 0xa0);
  *(uint32_t *)((int64_t)argument1 + 0xa4) = *(uint32_t *)(argument2 + 0xa4);
  *(uint32_t *)(argument1 + 0x15) = *(uint32_t *)(argument2 + 0xa8);
  *(uint64_t *)((int64_t)argument1 + 0xac) = *(uint64_t *)(argument2 + 0xac);
  *(uint32_t *)((int64_t)argument1 + 0xb4) = *(uint32_t *)(argument2 + 0xb4);
  argument1[0x17] = *(uint64_t *)(argument2 + 0xb8);
  value1 = *(int64_t *)(argument2 + 0xb8);
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 8)));
  }
  argument1[0x17] = value1;
  *(uint32_t *)(argument1 + 0x18) = *(uint32_t *)(argument2 + 0xc0);
  FUN_141b41d70((uint64_t)(argument1 + 0x19),(uint64_t)(argument2 + 200));
  return argument1;
}
}   // namespace f4m_140ff7510

// @f4 0x140ff76d0
namespace f4m_140ff76d0 {
// src: RTTI (CombatProjectileAimController : CombatAimController : CombatObject : NiRefObject). Constructor: the
// NiRefObject part counts the new object, the aim-controller parts clear their state (unset angles = -FLT_MAX), and
// the projectile controller adds its own fields and an empty name.

extern volatile long DAT_145c08e70;   // NiRefObject live object count

void FUN_141b41ca0(void* string) throw();   // BSFixedString default constructor

class BSFixedString
{
public:
    BSFixedString() { FUN_141b41ca0(this); }

    const char* data;
};

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;   // 08
};

// src: RTTI (CombatAimController)
class __declspec(novtable) CombatAimController : public NiRefObject
{
public:
    CombatAimController() : unk24(0), unk34(0) {}

    char unk10[0x24 - 0x10];
    uint32_t unk24;          // 24
    char unk28[0x34 - 0x28];
    uint32_t unk34;          // 34
    struct AngleRange
    {
        AngleRange() : minAngle(-3.402823466e+38f), maxAngle(-3.402823466e+38f) {}
        float minAngle;
        float maxAngle;
    } angles;                // 38
};

// src: RTTI (CombatProjectileAimController)
class CombatProjectileAimController : public CombatAimController
{
public:
    CombatProjectileAimController();
    virtual ~CombatProjectileAimController();

    char unk40[0xac - 0x40];
    struct Pair { Pair() : a(0), b(0) {} uint32_t a; uint32_t b; } unkac;   // ac
    uint32_t unkb4;          // b4
    struct Ptr { Ptr() : p(0) {} void* p; } unkb8;                         // b8
    struct Angle { Angle() : v(-3.402823466e+38f) {} float v; } unkc0;     // c0
    BSFixedString name;      // c8
};

CombatProjectileAimController::CombatProjectileAimController()
{
}
}   // namespace f4m_140ff76d0

// @f4 0x140ff79c0
namespace f4m_140ff79c0 {
struct CombatProjectileDebugData_ProjectileData;  // CombatProjectileDebugData::ProjectileData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatProjectileDebugData::ProjectileData*, BSTArrayHeapAllocator>
struct CombatProjectileDebugData_ProjectileDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ff79c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatProjectileDebugData_ProjectileDataPtrArray::FUN_140ff79c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ff79c0

// @f4 0x140ff7a00
namespace f4m_140ff7a00 {
struct BSTTupleNiPoint3NiPoint3;  // BSTTuple<NiPoint3,NiPoint3>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<NiPoint3,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ff7a00();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleNiPoint3NiPoint3Array::FUN_140ff7a00()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ff7a00

// @f4 0x140ff7ad0
namespace f4m_140ff7ad0 {
extern "C" void* DAT_142d591a8;
extern "C" void* DAT_142d59178;
extern "C" void FUN_1408a0170(void* ptr, void* self);
extern "C" void FUN_14108a530(void* self);

extern "C" void FUN_140ff7ad0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d591a8;
    void* field = *reinterpret_cast<void**>(p + 0x10);
    if (field != nullptr) {
        FUN_1408a0170(field, self);
    }
    *reinterpret_cast<void**>(p) = &DAT_142d59178;
    FUN_14108a530(self);
}
}   // namespace f4m_140ff7ad0

// @f4 0x140ff7b10
namespace f4m_140ff7b10 {
extern "C" void* DAT_142d591a8;
extern "C" void* DAT_142d59178;
extern "C" void FUN_1408a0170(void* ptr, void* self);
extern "C" void FUN_14108a530(void* self);

extern "C" void FUN_140ff7b10(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d591a8;
    void* field = *reinterpret_cast<void**>(p + 0x10);
    if (field != nullptr) {
        FUN_1408a0170(field, self);
    }
    *reinterpret_cast<void**>(p) = &DAT_142d59178;
    FUN_14108a530(self);
}
}   // namespace f4m_140ff7b10

// @f4 0x140ff7b50
namespace f4m_140ff7b50 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_14108a530(uint64_t);
uint64_t FUN_1408a0170(uint64_t, uint64_t);
class DispatchInterface140ff7b50_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142d591a8[];
extern unsigned char DAT_142d59178[];

uint64_t FUN_140ff7b50(uint64_t arg1)
{
    FUN_141b41e60((arg1 + 0xc8));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb8);
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d591a8);
        if (value3 == 0) {
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d59178);
            return FUN_14108a530(arg1);
        }
        const uint64_t callResult2 = FUN_1408a0170(value3, arg1);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d59178);
        return FUN_14108a530(arg1);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d591a8);
        if (value4 == 0) {
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d59178);
            return FUN_14108a530(arg1);
        }
        const uint64_t callResult2 = FUN_1408a0170(value4, arg1);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d59178);
        return FUN_14108a530(arg1);
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface140ff7b50_2a*>(value2)->Invoke();
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d591a8);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d59178);
        return FUN_14108a530(arg1);
    }
    FUN_1408a0170(value6, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d59178);
    return FUN_14108a530(arg1);
}
}   // namespace f4m_140ff7b50

// @f4 0x140ff7bb0
namespace f4m_140ff7bb0 {
// src: RTTI (CombatProjectileDebugData). Destructor: deletes every entry of its array (+0x10) through a visitor
// (FUN_140ff6590), frees the array, then the array member and the base part (FUN_14108a530).

void FUN_141b10fc0(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct DeleteEntries140ff7bb0
{
};

struct EntryArray140ff7bb0
{
    ~EntryArray140ff7bb0() throw()
    {
        clear();
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    void clear() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void FUN_140ff6590(DeleteEntries140ff7bb0& visitor) throw();   // visits every entry

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

class CombatDebugData140ff7bb0;
void FUN_14108a530(CombatDebugData140ff7bb0* data) throw();

class __declspec(novtable) CombatDebugData140ff7bb0
{
public:
    virtual ~CombatDebugData140ff7bb0() { FUN_14108a530(this); }

    char unk08[0x10 - 0x08];
};

// src: RTTI (CombatProjectileDebugData)
class CombatProjectileDebugData : public CombatDebugData140ff7bb0
{
public:
    virtual ~CombatProjectileDebugData();

    EntryArray140ff7bb0 entries;   // 10
};

CombatProjectileDebugData::~CombatProjectileDebugData()
{
    DeleteEntries140ff7bb0 visitor;
    entries.FUN_140ff6590(visitor);
    entries.clear();
}
}   // namespace f4m_140ff7bb0

// @f4 0x140ff7c30
namespace f4m_140ff7c30 {
extern "C" void* DAT_142d591a8;
extern "C" void* DAT_142d59178;
extern "C" void FUN_1408a0170(void* ptr, void* self);
extern "C" void FUN_14108a530(void* self);

extern "C" void FUN_140ff7c30(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d591a8;
    void* field = *reinterpret_cast<void**>(p + 0x10);
    if (field != nullptr) {
        FUN_1408a0170(field, self);
    }
    *reinterpret_cast<void**>(p) = &DAT_142d59178;
    FUN_14108a530(self);
}
}   // namespace f4m_140ff7c30

// @f4 0x140ff7d10
namespace f4m_140ff7d10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(Object*);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);

int FUN_140ff7d10(void* apArg1, Object* apArg2)
{
    if (apArg2 != 0)
    {
        if (apArg2->m18 != 0)
        {
            Object3* sub = (Object3*)&apArg2->m18->m20;
            long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result - 1) & 0x3ff) == 0)
            {
                sub->vf1(apArg2);
            }
        }
        if (apArg2->m0 != 0)
        {
            FUN_141b111f0(apArg2);
            apArg2->m10 = 0;
        }
        FUN_141b10fc0(&apArg2->m10);
        FUN_141b11250(apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_140ff7d10

// @f4 0x140ff7db0
namespace f4m_140ff7db0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAimController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatAimController> : public AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7db0

// @f4 0x140ff7e00
namespace f4m_140ff7e00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatDisableAimController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatDisableAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatDisableAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatDisableAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatDisableAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatDisableAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatDisableAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatDisableAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatDisableAimController> : public AutoRegisterCreator<CombatDisableAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatDisableAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatDisableAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatDisableAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7e00

// @f4 0x140ff7e50
namespace f4m_140ff7e50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMatchTargetAimController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMatchTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMatchTargetAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMatchTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMatchTargetAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatMatchTargetAimController> : public AutoRegisterCreator<CombatMatchTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMatchTargetAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMatchTargetAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMatchTargetAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7e50

// @f4 0x140ff7ea0
namespace f4m_140ff7ea0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeAimController;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMeleeAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMeleeAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatMeleeAimController> : public AutoRegisterCreator<CombatMeleeAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMeleeAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMeleeAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMeleeAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7ea0

// @f4 0x140ff7ef0
namespace f4m_140ff7ef0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileAimController;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatProjectileAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatProjectileAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatProjectileAimController> : public AutoRegisterCreator<CombatProjectileAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatProjectileAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatProjectileAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatProjectileAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7ef0

// @f4 0x140ff7f40
namespace f4m_140ff7f40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatProjectileDebugData;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatProjectileDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatProjectileDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatProjectileDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatProjectileDebugData@@@@)
template <>
class AutoRegisterCombatObject<CombatProjectileDebugData> : public AutoRegisterCreator<CombatProjectileDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatProjectileDebugData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatProjectileDebugData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatProjectileDebugData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7f40

// @f4 0x140ff7f90
namespace f4m_140ff7f90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTrackTargetAimController;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTrackTargetAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTrackTargetAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTrackTargetAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTrackTargetAimController@@@@)
template <>
class AutoRegisterCombatObject<CombatTrackTargetAimController> : public AutoRegisterCreator<CombatTrackTargetAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTrackTargetAimController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTrackTargetAimController>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTrackTargetAimController>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7f90

// @f4 0x140ff7fe0
namespace f4m_140ff7fe0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatAimController;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatAimController, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatAimController@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatAimController, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatAimController@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatAimController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatAimController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ff7fe0
