// src/f4staging/f4blk_140ec0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140ec7090
namespace f4m_140ec7090 {
extern "C" uint32_t FUN_1401a61d0(void* self);

struct FUN_140ec7090_Inner {
    uint32_t unk00;
};

struct FUN_140ec7090_Arg1 {
    FUN_140ec7090_Inner* unk00;
    uint32_t* unk08;
};

struct FUN_140ec7090_Arg2 {
    uint8_t* unk00;
};

extern "C" int FUN_140ec7090(FUN_140ec7090_Arg1* self, FUN_140ec7090_Arg2* arg)
{
    uint8_t* p = arg->unk00;
    if (p != nullptr) {
        uint32_t value = p[0x1A];
        if (value == self->unk00->unk00) {
            uint32_t* counter = self->unk08;
            uint32_t result = FUN_1401a61d0(arg);
            *counter += result;
        }
    }
    return 1;
}
}   // namespace f4m_140ec7090

// @f4 0x140ec7170
namespace f4m_140ec7170 {
void FUN_1403b5b00(void*, int);
void FUN_1403c2f70(void*);

int FUN_140ec7170(void* apArg1, void* apArg2)
{
    FUN_1403b5b00(apArg2, 0);
    FUN_1403c2f70(apArg2);
    return 1;
}
}   // namespace f4m_140ec7170

// @f4 0x140ec71a0
namespace f4m_140ec71a0 {
// FUN_140ec71a0: resets the object's state (with option 0), refreshes it and reports success.

struct ResettableObject
{
    unsigned int FUN_140ec71a0();
    void FUN_1403b5b00(int a_option);
    void FUN_1403c2f70();
};

unsigned int ResettableObject::FUN_140ec71a0()
{
    FUN_1403b5b00(0);
    FUN_1403c2f70();
    return 1;
}
}   // namespace f4m_140ec71a0

// @f4 0x140ec7280
namespace f4m_140ec7280 {
// Processes the two byte arguments through a context.  src: traced callee
extern "C" void FUN_140ecefb0(void* self, void* pContext);

// The context holding the two argument addresses.  src: reasoned name
struct ByteContext {
    uint8_t* m_pArg3;   // +0x00
    uint8_t* m_pArg2;   // +0x08
};

// Forwards the two byte arguments to the processor.  src: reasoned name
void FUN_140ec7280(void* self, uint8_t arg2, uint8_t arg3)
{
    if (!self)
        return;

    ByteContext context;
    context.m_pArg3 = &arg3;
    context.m_pArg2 = &arg2;

    FUN_140ecefb0(self, &context);
}
}   // namespace f4m_140ec7280

// @f4 0x140ec7530
namespace f4m_140ec7530 {
class FUN_140ec7530_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetEnabled(bool enabled); // 0x168
};

// Reasoned: functor; enables the target when the setting is clear; continues.
struct FUN_140ec7530_Functor
{
    int32_t FUN_140ec7530(FUN_140ec7530_Target* target);
    const bool* disabled; // 0x00
};

int32_t FUN_140ec7530_Functor::FUN_140ec7530(FUN_140ec7530_Target* target)
{
    target->SetEnabled(*disabled == 0);
    return 0;
}
}   // namespace f4m_140ec7530

// @f4 0x140ec76a0
namespace f4m_140ec76a0 {
// addr: 0x140ec76a0
// src: public symbol PC_PDB_2019 0x140ec76a0
// PerkUtilities::GatherHighlightObjects(arHighlightObjectArena)

struct Actor_140ec76a0;
struct TESObjectREFR_140ec76a0;
struct BSTObjectArenaScrapAlloc_140ec76a0;

template <class T, class Alloc, uint32_t N>
struct BSTObjectArena_140ec76a0
{
};

typedef BSTObjectArena_140ec76a0<TESObjectREFR_140ec76a0*, BSTObjectArenaScrapAlloc_140ec76a0, 32> HighlightArena_140ec76a0;

// BGSEntryPoint::HandleEntryPoint
void FUN_140560d00(uint32_t entryPoint, Actor_140ec76a0* actor, float* outValue) throw();

struct BSReadWriteLock_140ec76a0
{
    void FUN_141b10930() throw();   // LockForRead
    void FUN_141b10bf0() throw();   // UnlockRead
    uint32_t data[4];
};

struct BSAutoReadLock_140ec76a0
{
    explicit BSAutoReadLock_140ec76a0(BSReadWriteLock_140ec76a0* l) throw() : lock(l) { lock->FUN_141b10930(); }
    ~BSAutoReadLock_140ec76a0() throw() { if (lock) lock->FUN_141b10bf0(); }
    BSReadWriteLock_140ec76a0* lock;
};

struct GatherFunctor_140ec76a0
{
    float* pDistance;
    HighlightArena_140ec76a0* pArena;
};

struct GatherFunctorRef_140ec76a0
{
    GatherFunctor_140ec76a0* pFunctor;
};

struct HighlightMapA_140ec76a0
{
    char pad[0x98];
};

struct HighlightMapB_140ec76a0
{
    char pad[0x98];
};

void FUN_140ed0610(HighlightMapA_140ec76a0* map, GatherFunctorRef_140ec76a0* functor) throw();
void FUN_140ed03f0(HighlightMapB_140ec76a0* map, GatherFunctorRef_140ec76a0* functor) throw();

struct LockedMapA_140ec76a0
{
    BSReadWriteLock_140ec76a0 lock;
    HighlightMapA_140ec76a0 map;

    void ForEach(GatherFunctor_140ec76a0& f)
    {
        BSAutoReadLock_140ec76a0 guard(&lock);
        GatherFunctorRef_140ec76a0 ref = { &f };
        FUN_140ed0610(&map, &ref);
    }
};

struct LockedMapB_140ec76a0
{
    BSReadWriteLock_140ec76a0 lock;
    HighlightMapB_140ec76a0 map;

    void ForEach(GatherFunctor_140ec76a0& f)
    {
        BSAutoReadLock_140ec76a0 guard(&lock);
        GatherFunctorRef_140ec76a0 ref = { &f };
        FUN_140ed03f0(&map, &ref);
    }
};

struct HighlightManager_140ec76a0
{
    LockedMapA_140ec76a0 mapA;
    LockedMapB_140ec76a0 mapB;
};

struct BSTHashMapBase_140ec76a0
{
    uint32_t pad00;
    uint32_t pad04;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad14;
    void* sentinel;
    void* pad20;
    void* entries;
    uint32_t size() const { return capacity - freeCount; }
};

struct PlayerCharacterGlobals_140ec76a0
{
    char pad00[0x180];
    BSTHashMapBase_140ec76a0 map;
};

extern Actor_140ec76a0* DAT_145aa4388;
extern PlayerCharacterGlobals_140ec76a0* DAT_145a5fc90;
extern HighlightManager_140ec76a0* DAT_1459d64c8;

struct PerkUtilities_140ec76a0
{
    static void FUN_140ec76a0(HighlightArena_140ec76a0& arHighlightObjectArena);   // GatherHighlightObjects
};

void PerkUtilities_140ec76a0::FUN_140ec76a0(HighlightArena_140ec76a0& arHighlightObjectArena)
{
    float fcomponentRadarDistance = 0.0f;
    FUN_140560d00(0x84, DAT_145aa4388, &fcomponentRadarDistance);
    if (fcomponentRadarDistance > 0.0f && DAT_145a5fc90->map.size() != 0)
    {
        {
            GatherFunctor_140ec76a0 f = { &fcomponentRadarDistance, &arHighlightObjectArena };
            DAT_1459d64c8->mapA.ForEach(f);
        }
        {
            GatherFunctor_140ec76a0 f = { &fcomponentRadarDistance, &arHighlightObjectArena };
            DAT_1459d64c8->mapB.ForEach(f);
        }
    }
}
}   // namespace f4m_140ec76a0

// @f4 0x140ec77c0
namespace f4m_140ec77c0 {
// The object whose value is looked up.  src: reasoned name
struct LookupSource {
    float* value;  // +0x00
    void* table;   // +0x08
};

// The object the slot receives.  src: reasoned name
struct TargetObject {
    char pad00[0xE0];
    void* fieldE0;  // +0xE0
};

// The global registration context.  src: reasoned name
extern "C" void* DAT_145a5fc90;

// Whether the reference passes the value test.  src: reasoned name
extern "C" bool FUN_140ec7590(TargetObject* target, float value);

// Whether the object is registered in the context.  src: reasoned name
extern "C" bool FUN_1412707b0(void* context, void* object);

// Returns the slot owned by the table entry.  src: reasoned name
extern "C" void** FUN_14024b470(void* table);

// Stores the reference in the slot its value selects.  src: reasoned name
int32_t FUN_140ec77c0(LookupSource* self, TargetObject* target)
{
    float value = *self->value;

    if (FUN_140ec7590(target, value))
    {
        if (FUN_1412707b0(DAT_145a5fc90, target->fieldE0))
        {
            void** slot = FUN_14024b470(self->table);
            if (slot != NULL)
                *slot = target;
        }
    }

    return true;
}
}   // namespace f4m_140ec77c0

// @f4 0x140ec7850
namespace f4m_140ec7850 {
struct Source_140ec7850
{
    float* values;              
    void* unk08;                 
};

struct Node_140ec7850
{
    uint8_t unk00[0x58];
    void* unk58;                 
    uint8_t unk60[0x18];
    void* unk78;                 
    uint8_t unk80[0x78];
    void* unkF8;                 
};

struct Object_140ec7850
{
    void* first;                 
    void* second;                
};

extern "C" bool FUN_140ec7590(void* object, float value);
extern "C" void FUN_141b10930(void* array);
extern "C" void FUN_140ece640(void* target, Object_140ec7850* pair);
extern "C" void FUN_141b10bf0(void* array);
extern "C" void* FUN_1404011f0(void* object);
extern "C" void* FUN_1401a5f80();
extern "C" void FUN_140ecf480(void* object, void** args);

int FUN_140ec7850(Source_140ec7850* source, Node_140ec7850* node)
{
    if (FUN_140ec7590(node, source->values[0]))
    {
        Object_140ec7850 pair;
        pair.first = source->unk08;
        pair.second = node;

        void* existing = node->unkF8;
        if (existing != 0)
        {
            void* array = (char*)existing + 0x78;
            FUN_141b10930(array);
            FUN_140ece640((char*)existing + 0x58, &pair);
            if (array != 0)
                FUN_141b10bf0(array);
            return 1;
        }

        void* created = FUN_1404011f0(node);
        if (created != 0)
        {
            void* value = FUN_1401a5f80();
            void* args[2];
            args[0] = value;
            args[1] = &pair;
            FUN_140ecf480(created, args);
        }
    }
    return 1;
}
}   // namespace f4m_140ec7850

// @f4 0x140ec7930
namespace f4m_140ec7930 {
extern "C" {
bool FUN_1412707b0(void* a1, void* a2);
void* FUN_14024b470(void* a1);
}

extern void* DAT_145a5fc90;

struct Holder {
    void* field0;
    void* field8;
};

int FUN_140ec7930(Holder* a1, void** a2) {
    if (FUN_1412707b0(DAT_145a5fc90, *a2)) {
        void* value = a1->field8;
        void* p = FUN_14024b470(a1->field0);
        if (p)
            *(void**)p = value;
        return 0;
    }
    return 1;
}
}   // namespace f4m_140ec7930

// @f4 0x140ec79f0
namespace f4m_140ec79f0 {
extern unsigned __int64 DAT_1458d0898;
unsigned __int64 FUN_14204c870();
unsigned char FUN_142042160(unsigned __int64, unsigned __int64);
unsigned __int64 FUN_14204b130();
unsigned __int64 FUN_14204abf0();
unsigned __int64 FUN_14204beb0();
unsigned char FUN_1401ef270();

unsigned char FUN_140ec79f0()
{
	unsigned __int64 v0 = DAT_1458d0898;
	unsigned __int64 r0 = FUN_14204c870();
	unsigned char r1 = FUN_142042160(v0, r0);
	if (!(unsigned char)r1)
	{
	unsigned __int64 v1 = DAT_1458d0898;
	unsigned __int64 r2 = FUN_14204b130();
	unsigned char r3 = FUN_142042160(v1, r2);
	if (!(unsigned char)r3)
	{
	unsigned __int64 v2 = DAT_1458d0898;
	unsigned __int64 r4 = FUN_14204abf0();
	unsigned char r5 = FUN_142042160(v2, r4);
	if (!(unsigned char)r5)
	{
	unsigned __int64 v3 = DAT_1458d0898;
	unsigned __int64 r6 = FUN_14204beb0();
	unsigned char r7 = FUN_142042160(v3, r6);
	if (!(unsigned char)r7)
	{
	unsigned char r8 = FUN_1401ef270();
	if (!(unsigned char)r8)
	{
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_140ec79f0

// @f4 0x140ec7a90
namespace f4m_140ec7a90 {
void FUN_1401e83e0(void*, void*, void*);

int FUN_140ec7a90(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1401e83e0(apArg3, apArg2, apArg3);
    return 1;
}
}   // namespace f4m_140ec7a90

// @f4 0x140ec7ab0
namespace f4m_140ec7ab0 {
void FUN_1401e83e0(void*, void*);

int FUN_140ec7ab0(void* apArg1, void* apArg2)
{
    FUN_1401e83e0(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_140ec7ab0

// @f4 0x140ec7ae0
namespace f4m_140ec7ae0 {
extern uint8_t DAT_143796270[];
extern uint64_t DAT_143796290;
void FUN_141b107a0(uint64_t, uint32_t, uint64_t);
void FUN_140ecae00(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);
void FUN_1401e85a0(uint64_t);

uint64_t FUN_140ec7ae0(uint64_t argument1,uint32_t *argument2,uint64_t argument3)

{
  uint8_t auStackX_20 [8];
  uint32_t value1 [4];
  
  FUN_141b107a0((uint64_t)(value1),(uint32_t)(*argument2),(uint64_t)(0));
  FUN_140ecae00((uint64_t)(reinterpret_cast<uintptr_t>(DAT_143796270)),(uint64_t)(DAT_143796290),(uint32_t)(value1[0]),(uint64_t)(argument2),(uint64_t)(auStackX_20));
  FUN_1401e85a0((uint64_t)(argument3));
  return 1;
}
}   // namespace f4m_140ec7ae0

// @f4 0x140ec7b50
namespace f4m_140ec7b50 {
// FUN_140ec7b50 (Game/AI/PlayerCharacter.cpp): drops a VATS effect target: takes its reference handle out of the
// handle -> target map at DAT_143796270, then removes the target from VatsEffectControl. Returns true so a
// for-each over targets carries on.
// src: PC_PDB_2019 0x140ec7b50

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>, reduced)
class ObjectRefHandle
{
public:
    unsigned int uiHandle;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed);
}

class VatsEffectTarget;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, the default reference policy)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>, reduced)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

// src: PC_PDB_2019 (VatsEffectControl::RemoveTarget)
class VatsEffectControl
{
public:
    static void RemoveTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
};

// src: PC_PDB_2019 (BSTHashMap<ObjectRefHandle, BSTSmartPointer<VatsEffectTarget>>, reduced to its erase)
struct VatsTargetMap
{
    struct AlwaysMatchFunctor
    {
    };

    // src: PC_PDB_2019 (BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchFunctor>)
    bool ConditionalRemoveAt_FUN_140ecae00(void* apEntries, unsigned int auiHash, const ObjectRefHandle& akKey,
                                           const AlwaysMatchFunctor& akFunctor);

    bool erase(ObjectRefHandle akKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, akKey.uiHandle, 0);
        AlwaysMatchFunctor functor;
        return ConditionalRemoveAt_FUN_140ecae00(pEntries, hash, akKey, functor);
    }

    char unk00[0x20];
    void* pEntries;   // 20
};

extern VatsTargetMap DAT_143796270;

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// a lambda of PlayerCharacter.cpp (<helper_func_cdecl>), written as a free function
BSContainer::ForEachResult FUN_140ec7b50(const ObjectRefHandle& ahRef, const BSTSmartPointer<VatsEffectTarget>& aspTarget)
{
    DAT_143796270.erase(ahRef);
    VatsEffectControl::RemoveTarget(aspTarget);
    return BSContainer::Continue;
}
}   // namespace f4m_140ec7b50

// @f4 0x140ec7d10
namespace f4m_140ec7d10 {
class BSFixedString;

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204ab90
    const BSFixedString& QContainerMenu();
    // src: PC_PDB_2019 0x14204abf0
    const BSFixedString& QCookingMenu();
    // src: PC_PDB_2019 0x14204ac50
    const BSFixedString& QCraftingMenu();
    // src: PC_PDB_2019 0x14204beb0
    const BSFixedString& QPowerArmorModMenu();
    // src: PC_PDB_2019 0x14204c870
    const BSFixedString& QVATSMenu();
}

class UI // src: RTTI
{
public:
    // src: PC_PDB_2019 0x142042160
    bool GetMenuOpen(const BSFixedString& menuName);
};

namespace Workshop
{
    // src: PC_PDB_2019 0x1401ef270
    bool QEnabled();
}

struct MenuModeState // src: reasoned from the menu mode checks
{
    // Only the menu mode flag is known here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    bool inMenuMode;
};

class ActorState // src: RTTI
{
public:
    // Other virtual functions precede and separate these movement queries.
    virtual void UnidentifiedSlot0();
    virtual void UnidentifiedSlot1();
    virtual void UnidentifiedSlot2();
    virtual void UnidentifiedSlot3();
    virtual void UnidentifiedSlot4();
    virtual void UnidentifiedSlot5();
    virtual void UnidentifiedSlot6();
    virtual void UnidentifiedSlot7();
    virtual void UnidentifiedSlot8();
    virtual void UnidentifiedSlot9();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();
    virtual void UnidentifiedSlot21();
    virtual void UnidentifiedSlot22();
    virtual void UnidentifiedSlot23();
    virtual void UnidentifiedSlot24();
    virtual void UnidentifiedSlot25();
    virtual void UnidentifiedSlot26();
    virtual void UnidentifiedSlot27();
    virtual void UnidentifiedSlot28();
    virtual void UnidentifiedSlot29();
    virtual void UnidentifiedSlot30();
    virtual bool IsSprinting() const; // src: reasoned from the movement checks
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual int GetFlyState() const; // src: reasoned from the movement checks

    bool IsSwimming() const // src: reasoned from the move mode bit
    {
        const unsigned short swimming = 0x400;
        return DoGetMoveModeBits(swimming);
    }

protected:
    // src: PC_PDB_2019 0x140e23070
    bool DoGetMoveModeBits(unsigned short moveModeBits) const;
};

class Actor // src: RTTI
{
public:
    // src: PC_PDB_2019 0x140e00c10
    bool IsMeleeAttacking() const;
    // src: PC_PDB_2019 0x140d72930
    bool IsJumping();

    // Only the ActorState subobject is modeled here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    ActorState actorState;
};

extern MenuModeState* DAT_145aa4278;
extern UI* DAT_1458d0898; // src: PC_PDB_2019 pinstanceS
extern Actor* DAT_145aa4388;
extern bool DAT_145ac8b3c; // src: PC_PDB_2019 bwasInMenuModeS

namespace
{
    // src: reasoned from the repeated menu queries
    bool IsMenuOpen(const BSFixedString& (*getMenuName)())
    {
        UI* const ui = DAT_1458d0898;
        const BSFixedString& menuName = getMenuName();
        return ui->GetMenuOpen(menuName);
    }
}

namespace PerkUtilities
{
    // src: PC_PDB_2019 0x140ec7d10
    bool CanShowTrajectory()
    {
        const bool inMenuMode = DAT_145aa4278->inMenuMode
            || IsMenuOpen(InterfaceStrings::QContainerMenu)
            || IsMenuOpen(InterfaceStrings::QCookingMenu)
            || IsMenuOpen(InterfaceStrings::QCraftingMenu)
            || IsMenuOpen(InterfaceStrings::QPowerArmorModMenu)
            || IsMenuOpen(InterfaceStrings::QVATSMenu);

        const bool canShow = !DAT_145aa4388->actorState.IsSprinting()
            && !DAT_145aa4388->IsMeleeAttacking()
            && !DAT_145aa4388->IsJumping()
            && !DAT_145aa4388->actorState.IsSwimming()
            && DAT_145aa4388->actorState.GetFlyState() == 0
            && !inMenuMode
            && DAT_145ac8b3c == inMenuMode
            && !Workshop::QEnabled();

        DAT_145ac8b3c = inMenuMode;
        return canShow;
    }
}
}   // namespace f4m_140ec7d10
