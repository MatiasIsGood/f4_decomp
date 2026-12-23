// src/f4staging/f4blk_140fc0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <atomic>
#include <math.h>

// @f4 0x140fce280
namespace f4m_140fce280 {
// FUN_140fce280: qword field getter at far offset 0xe0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_140fce280(void* self) { return *(long long*)((char*)self + 0xe0); }
}   // namespace f4m_140fce280

// @f4 0x140fce5e0
namespace f4m_140fce5e0 {
class TESDamageType;

struct DamageTypeEntry_140fce5e0 {
    TESDamageType* type;
    uint32_t amount;
    uint32_t unk0c;
};

template <class T>
class BSTArray_140fce5e0 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct Iterator {
        T* ptr;
        Iterator(T* p) : ptr(p) {}
        bool operator!=(const Iterator& o) const { return ptr != o.ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };
    Iterator begin() const { T* p = 0; if (size) p = (T*)data; return Iterator(p); }
    Iterator end() const { T* p = 0; if (size) p = (T*)data + size; return Iterator(p); }
};

struct TBO_InstanceData_140fce5e0 {
    uint64_t unk00[22];
    BSTArray_140fce5e0<DamageTypeEntry_140fce5e0>* pDamageTypes;
};

class TESObjectWEAP_140fce5e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual TBO_InstanceData_140fce5e0* GetBaseInstanceData() const;
};

struct WeaponSource_140fce5e0 {
    TESObjectWEAP_140fce5e0* weapon;
    TBO_InstanceData_140fce5e0* instanceData;
};

class Projectile {
public:
    uint64_t unk00[67];
    float fPower;
    uint32_t unk21c;
    uint64_t unk220;
    float fDamage;
    uint32_t unk22c;
    uint64_t unk230;
    WeaponSource_140fce5e0 WeaponSource;

    float GetTotalDamage() const;
};

// src: PC_PDB_2019 0x140fce5e0
float Projectile::GetTotalDamage() const
{
    TBO_InstanceData_140fce5e0* instanceData = WeaponSource.instanceData;
    float total = fDamage;
    if (!instanceData) {
        TESObjectWEAP_140fce5e0* weapon = WeaponSource.weapon;
        if (weapon) {
            instanceData = weapon->GetBaseInstanceData();
        }
    }
    if (instanceData) {
        BSTArray_140fce5e0<DamageTypeEntry_140fce5e0>* damageTypes = instanceData->pDamageTypes;
        if (damageTypes) {
            BSTArray_140fce5e0<DamageTypeEntry_140fce5e0>::Iterator it = damageTypes->begin();
            BSTArray_140fce5e0<DamageTypeEntry_140fce5e0>::Iterator end = damageTypes->end();
            for (; it != end; ++it) {
                total += (float)it->amount;
            }
        }
    }
    return total * fPower;
}
}   // namespace f4m_140fce5e0

// @f4 0x140fce7d0
namespace f4m_140fce7d0 {
struct ScaleSource_140fce7d0
{
    uint8_t unk00[0xc8];     
    float scale;             
};

struct ScaledObject_140fce7d0
{
    void** vtable;           
    uint8_t unk08[0xe0 - 0x08];  
    ScaleSource_140fce7d0* source;     
    uint8_t unkE8[0x21c - 0xe8]; 
    float multiplier;        
};

float FUN_140fce7d0(ScaledObject_140fce7d0* object)
{
    float sourceScale = object->source->scale;
    typedef float (*GetBaseScaleFn)(ScaledObject_140fce7d0*);
    float baseScale = ((GetBaseScaleFn)object->vtable[0x6a0 / sizeof(void*)])(object);
    return baseScale * sourceScale * object->multiplier;
}
}   // namespace f4m_140fce7d0

// @f4 0x140fce820
namespace f4m_140fce820 {
// The speed multiplier a projectile's power gives: a spell's projectile always flies at full speed (1.0), any other
// takes its power.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class MagicItem;

// Private stand-in until include/ has the type; fields after CommonLibF4 Projectiles.h.
// src: RTTI (Projectile)
class Projectile
{
public:
    virtual ~Projectile();
    float FUN_140fce820() const;

    unsigned char unknown008[0x1C0];
    MagicItem* spell;
    unsigned char unknown1D0[0x48];
    float power;
};

float Projectile::FUN_140fce820() const
{
    if (spell)
        return 1.0f;
    return power;
}
}   // namespace f4m_140fce820

// @f4 0x140fce850
namespace f4m_140fce850 {
extern "C" float DAT_142c48d60;

// src: reasoned - getter for a global float
float FUN_140fce850()
{
    return DAT_142c48d60;
}
}   // namespace f4m_140fce850

// @f4 0x140fce860
namespace f4m_140fce860 {
struct RefCountedObject
{
    void* vtable;
    volatile long refCount;
    uint32_t unk0C;
    
    void* unk168;
    void* next; 
};

extern "C" void FUN_140fce860_VirtualMethod(RefCountedObject* self);

extern "C" void FUN_140fce860(RefCountedObject* self, RefCountedObject* target)
{
    RefCountedObject* rax = self;
    RefCountedObject* current = *(RefCountedObject**)((uint8_t*)self + 0x170);

    if (current != target)
    {
        if (target != nullptr)
        {
            _InterlockedIncrement(&target->refCount);
        }

        *(RefCountedObject**)((uint8_t*)rax + 0x170) = target;

        if (current != nullptr)
        {
            if (_InterlockedDecrement(&current->refCount) == 0)
            {
                void** vtable_ptr = (void**)current->vtable;
                void* destructor_ptr = vtable_ptr[1];
                ((void (*)(RefCountedObject*))destructor_ptr)(current);
            }
        }
    }
}
}   // namespace f4m_140fce860

// @f4 0x140fce8a0
namespace f4m_140fce8a0 {
// FUN_140fce8a0: qword field getter at far offset 0x170.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_140fce8a0(void* self) { return *(long long*)((char*)self + 0x170); }
}   // namespace f4m_140fce8a0

// @f4 0x140fce8b0
namespace f4m_140fce8b0 {
// Sets the projectile's actor cause: takes a reference to the new cause, stores it and releases the old one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActorCause); the reference count is named in our own words
class ActorCause
{
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void FUN_140699cc0();   // releases a reference

    unsigned char unknown000[0x14];
    long refCount;   // 014
};

// src: RTTI (Projectile); actorCause after CommonLibF4 Projectiles.h
class Projectile
{
public:
    virtual ~Projectile();
    void FUN_140fce8b0(ActorCause* cause);   // Projectile's SetActorCause (src: CommonLibF4 TESObjectREFRs.h, slot 65)

    unsigned char unknown008[0x198];
    ActorCause* actorCause;   // 1A0
};

void Projectile::FUN_140fce8b0(ActorCause* cause)
{
    ActorCause* previous = actorCause;
    if (previous != cause)
    {
        if (cause)
            cause->IncRefCount();
        actorCause = cause;
        if (previous)
            previous->FUN_140699cc0();
    }
}
}   // namespace f4m_140fce8b0

// @f4 0x140fce8e0
namespace f4m_140fce8e0 {
// FUN_140fce8e0: qword field getter at far offset 0x1a0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_140fce8e0(void* self) { return *(long long*)((char*)self + 0x1a0); }
}   // namespace f4m_140fce8e0

// @f4 0x140fce8f0
namespace f4m_140fce8f0 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};


class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

extern const ObjectRefHandle DAT_1438cce04;   // the invalid reference handle

class bhkNPCollisionObject;
class BGSMaterialType;
class NiNode;

// src: Gamebryo (NiPointer; only its layout is needed here)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes; GetHandle)
class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();

    char cReferenceData[0x110];
};

// src: PC_PDB_2019 (Projectile, 624 bytes: ImpactsA at 0x110; Projectile::ImpactData, 96 bytes)
class Projectile : public TESObjectREFR
{
public:
    struct ImpactData
    {
        NiPoint3 kLocation;                       // 0x00
        NiPoint3 kNormal;                         // 0x0c
        uint64_t hImpactDecalQuery;               // 0x18 bhkCollisionQueryResultHandle
        ObjectRefHandle hCollidee;                // 0x20
        NiPointer<bhkNPCollisionObject> spColObj; // 0x28
        BGSMaterialType* pMaterialType;           // 0x30
        int eDamageLimb;                          // 0x38 BGSBodyPartDefs::LIMB_ENUM
        int eCollisionLayer;                      // 0x3c COL_LAYER
        NiPointer<NiNode> spClosestBone;          // 0x40
        int eResultOverride;                      // 0x48 ImpactResult
        float fDecalSize;                         // 0x4c
        unsigned int iCollisionShapeKey;          // 0x50
        char cImpactData[0x60 - 0x54];
    };

    ImpactData* GetImpactData(TESObjectREFR* apRef);

    BSTArray<ImpactData> ImpactsA;   // 0x110
};

// The impact recorded against a reference (the one this projectile hit), or null.
// src: PC_PDB_2019 0x140fce8f0
Projectile::ImpactData* Projectile::GetImpactData(TESObjectREFR* apRef)
{
    const ObjectRefHandle hRef = apRef ? ObjectRefHandle(apRef->GetHandle()) : DAT_1438cce04;
    const BSTArray<ImpactData>& rImpacts = ImpactsA;
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < rImpacts.GetSize() && uiIndex == (uint32_t)-1; ++i)
    {
        if (rImpacts[i].hCollidee == hRef)
            uiIndex = i;
    }
    return uiIndex != (uint32_t)-1 ? &ImpactsA[uiIndex] : 0;
}
}   // namespace f4m_140fce8f0

// @f4 0x140fce990
namespace f4m_140fce990 {
class BarrierProjectile;

bool FUN_140fce990(const BarrierProjectile*)
{
    return false;
}
}   // namespace f4m_140fce990

// @f4 0x140fce9a0
namespace f4m_140fce9a0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiAVObject;
class BSLight;
template <class T> class NiPointer;

class NiLight
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

class TESObjectREFR;

class TESObjectLIGH
{
public:
    NiLight* GenDynamic(TESObjectREFR* apRefr, NiAVObject* apNode, bool abA, bool abB, bool abC, NiPointer<BSLight>* apOut, float afFade, bool abD);
};

class TESBoundObject
{
public:
    char pad00[0xd0];
    TESObjectLIGH* pLight;          // 0xd0
};

class TESObjectREFR
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* Get3D();    // 0x460

    bool IsDeleted() const { return (flags >> 5) & 1; }

    char pad08[8];
    uint32_t flags;                 // 0x10
};

class Projectile : public TESObjectREFR
{
public:
    void AttachLight();

    char pad18[0xe0 - 0x18];
    TESBoundObject* pBaseObject;    // 0xe0
    char padE8[0x198 - 0xe8];
    NiLight* spLight;               // 0x198
};

// src: PC_PDB_2019 0x140fce9a0
void Projectile::AttachLight()
{
    if (Get3D())
    {
        TESObjectLIGH* light = pBaseObject->pLight;
        if (light && !IsDeleted())
        {
            NiLight* newLight = light->GenDynamic(this, Get3D(), true, false, false, 0, 0.0f, false);
            NiLight* old = spLight;
            if (old != newLight)
            {
                if (newLight)
                    _InterlockedIncrement(&newLight->refCount);
                spLight = newLight;
                if (old && AtomicDecrement(&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
    }
}
}   // namespace f4m_140fce9a0

// @f4 0x140fceab0
namespace f4m_140fceab0 {
uint64_t FUN_14280fd90(uint64_t, uint64_t);
class DispatchInterface140fceab0_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_146721b70;

void FUN_140fceab0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = DAT_146721b70;
    FUN_14280fd90(value2, value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    if (value4 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x198) = 0;
    const uint32_t atomicValue6 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue6 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface140fceab0_46*>(value4)->Invoke();
    return;
}
}   // namespace f4m_140fceab0

// @f4 0x140fceb10
namespace f4m_140fceb10 {
// Stand-in for the flag-bearing object with virtual dispatch at slot 0x668.
class FlagOwner {
public:
    virtual void vm000();
    virtual void vm001();
    virtual void vm002();
    virtual void vm003();
    virtual void vm004();
    virtual void vm005();
    virtual void vm006();
    virtual void vm007();
    virtual void vm008();
    virtual void vm009();
    virtual void vm010();
    virtual void vm011();
    virtual void vm012();
    virtual void vm013();
    virtual void vm014();
    virtual void vm015();
    virtual void vm016();
    virtual void vm017();
    virtual void vm018();
    virtual void vm019();
    virtual void vm020();
    virtual void vm021();
    virtual void vm022();
    virtual void vm023();
    virtual void vm024();
    virtual void vm025();
    virtual void vm026();
    virtual void vm027();
    virtual void vm028();
    virtual void vm029();
    virtual void vm030();
    virtual void vm031();
    virtual void vm032();
    virtual void vm033();
    virtual void vm034();
    virtual void vm035();
    virtual void vm036();
    virtual void vm037();
    virtual void vm038();
    virtual void vm039();
    virtual void vm040();
    virtual void vm041();
    virtual void vm042();
    virtual void vm043();
    virtual void vm044();
    virtual void vm045();
    virtual void vm046();
    virtual void vm047();
    virtual void vm048();
    virtual void vm049();
    virtual void vm050();
    virtual void vm051();
    virtual void vm052();
    virtual void vm053();
    virtual void vm054();
    virtual void vm055();
    virtual void vm056();
    virtual void vm057();
    virtual void vm058();
    virtual void vm059();
    virtual void vm060();
    virtual void vm061();
    virtual void vm062();
    virtual void vm063();
    virtual void vm064();
    virtual void vm065();
    virtual void vm066();
    virtual void vm067();
    virtual void vm068();
    virtual void vm069();
    virtual void vm070();
    virtual void vm071();
    virtual void vm072();
    virtual void vm073();
    virtual void vm074();
    virtual void vm075();
    virtual void vm076();
    virtual void vm077();
    virtual void vm078();
    virtual void vm079();
    virtual void vm080();
    virtual void vm081();
    virtual void vm082();
    virtual void vm083();
    virtual void vm084();
    virtual void vm085();
    virtual void vm086();
    virtual void vm087();
    virtual void vm088();
    virtual void vm089();
    virtual void vm090();
    virtual void vm091();
    virtual void vm092();
    virtual void vm093();
    virtual void vm094();
    virtual void vm095();
    virtual void vm096();
    virtual void vm097();
    virtual void vm098();
    virtual void vm099();
    virtual void vm100();
    virtual void vm101();
    virtual void vm102();
    virtual void vm103();
    virtual void vm104();
    virtual void vm105();
    virtual void vm106();
    virtual void vm107();
    virtual void vm108();
    virtual void vm109();
    virtual void vm110();
    virtual void vm111();
    virtual void vm112();
    virtual void vm113();
    virtual void vm114();
    virtual void vm115();
    virtual void vm116();
    virtual void vm117();
    virtual void vm118();
    virtual void vm119();
    virtual void vm120();
    virtual void vm121();
    virtual void vm122();
    virtual void vm123();
    virtual void vm124();
    virtual void vm125();
    virtual void vm126();
    virtual void vm127();
    virtual void vm128();
    virtual void vm129();
    virtual void vm130();
    virtual void vm131();
    virtual void vm132();
    virtual void vm133();
    virtual void vm134();
    virtual void vm135();
    virtual void vm136();
    virtual void vm137();
    virtual void vm138();
    virtual void vm139();
    virtual void vm140();
    virtual void vm141();
    virtual void vm142();
    virtual void vm143();
    virtual void vm144();
    virtual void vm145();
    virtual void vm146();
    virtual void vm147();
    virtual void vm148();
    virtual void vm149();
    virtual void vm150();
    virtual void vm151();
    virtual void vm152();
    virtual void vm153();
    virtual void vm154();
    virtual void vm155();
    virtual void vm156();
    virtual void vm157();
    virtual void vm158();
    virtual void vm159();
    virtual void vm160();
    virtual void vm161();
    virtual void vm162();
    virtual void vm163();
    virtual void vm164();
    virtual void vm165();
    virtual void vm166();
    virtual void vm167();
    virtual void vm168();
    virtual void vm169();
    virtual void vm170();
    virtual void vm171();
    virtual void vm172();
    virtual void vm173();
    virtual void vm174();
    virtual void vm175();
    virtual void vm176();
    virtual void vm177();
    virtual void vm178();
    virtual void vm179();
    virtual void vm180();
    virtual void vm181();
    virtual void vm182();
    virtual void vm183();
    virtual void vm184();
    virtual void vm185();
    virtual void vm186();
    virtual void vm187();
    virtual void vm188();
    virtual void vm189();
    virtual void vm190();
    virtual void vm191();
    virtual void vm192();
    virtual void vm193();
    virtual void vm194();
    virtual void vm195();
    virtual void vm196();
    virtual void vm197();
    virtual void vm198();
    virtual void vm199();
    virtual void vm200();
    virtual void vm201();
    virtual void vm202();
    virtual void vm203();
    virtual void vm204();
    virtual void vm205();
    unsigned char reserved[600];
    unsigned long long flags;
};

// Clears the flag bit tested by the low-byte nibble and forwards through the virtual slot.
void FUN_140fceb10(FlagOwner* self)
{
    unsigned long long f = self->flags;
    unsigned char c = static_cast<unsigned char>(f >> 4);
    if ((c & 1) != 0) {
        self->flags = f & ~0x10ULL;
        self->vm205();
    }
}
}   // namespace f4m_140fceb10

// @f4 0x140fceb40
namespace f4m_140fceb40 {
struct Inner_140fceb40;

struct Outer_140fceb40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual Inner_140fceb40* unk460(); 
};

struct Inner_140fceb40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Inner_140fceb40* unk20();
};

bool FUN_1403f6880(Inner_140fceb40* object);
void FUN_1403f6640(Inner_140fceb40* object);
void FUN_1403f6440(Inner_140fceb40* object);

void FUN_140fceb40(Outer_140fceb40* owner, bool flag)
{
    Inner_140fceb40* outer = owner->unk460();
    if (outer)
    {
        Inner_140fceb40* inner = outer->unk20();
        if (inner && FUN_1403f6880(inner))
        {
            if (flag)
                FUN_1403f6640(inner);
            else
                FUN_1403f6440(inner);
        }
    }
}
}   // namespace f4m_140fceb40

// @f4 0x140fcebb0
namespace f4m_140fcebb0 {
class ArrowProjectile;

// src: RTTI (slot 214 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140fcebb0(ArrowProjectile* object)
{
}
}   // namespace f4m_140fcebb0

// @f4 0x140fcebc0
namespace f4m_140fcebc0 {
struct Data_140fcebc0 {
	uint8_t unk00[0xc0];
	uint32_t flags; // c0
	uint8_t unkc4[0x4c];
	void* target;   // 110
};

struct Object_140fcebc0 {
	uint8_t unk000[0xd0];
	uint8_t unkd0[0x10];
	Data_140fcebc0* data; // e0
	uint8_t unke8[0xd0];
	uint8_t unk1b8[0xa8];
	uint64_t state;       // 260
};

extern void* DAT_1459d6fd0;

void FUN_141ac8110(void* member);
void FUN_14082f530(void* target, uint32_t a, void* b, uint32_t c);
void FUN_14047f0e0(Object_140fcebc0* object, uint32_t arg);
void FUN_140e966d0();

bool FUN_140fcebc0(Object_140fcebc0* self, void* other, uint8_t skip)
{
	uint8_t deathBit = (uint8_t)(self->data->flags >> 5);
	uint8_t stateBit = (uint8_t)(self->state >> 9);
	if ((deathBit & 1) && !(stateBit & 1)) {
		FUN_141ac8110(self->unk1b8);
		if (!skip) {
			void* target = self->data->target;
			if (target)
				FUN_14082f530(target, 0, self->unkd0, 0);
		}
		self->state |= 0x200;
		FUN_14047f0e0(self, 0);
		if (other && other == DAT_1459d6fd0)
			FUN_140e966d0();
		return true;
	}
	return false;
}
}   // namespace f4m_140fcebc0

// @f4 0x140fcec90
namespace f4m_140fcec90 {
extern uint64_t DAT_1458cf080;

bool FUN_14011b060(void* registry, int index);

bool FUN_140fcec90(void* object)
{
    return !FUN_14011b060((void*)DAT_1458cf080, *(int*)((uint8_t*)object + 0x14));
}
}   // namespace f4m_140fcec90

// @f4 0x140fcecc0
namespace f4m_140fcecc0 {
// True when the projectile's form ID is not one the data handler hands out for temporary forms.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESDataHandler;
extern TESDataHandler* DAT_1458cf080;                  // TESDataHandler::singleton (src: CommonLibF4 TESDataHandler.h, id 711558)

class TESDataHandler
{
public:
    static TESDataHandler* GetSingleton() { return DAT_1458cf080; }   // src: CommonLibF4 TESDataHandler.h
    bool FUN_14011b060(uint32_t formID);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    bool FUN_140fcecc0() const;

    unsigned char unknown000[0x14];
    uint32_t formID;                     // src: CommonLibF4 TESForms.h
};

bool Projectile::FUN_140fcecc0() const
{
    return !TESDataHandler::GetSingleton()->FUN_14011b060(formID);
}
}   // namespace f4m_140fcecc0

// @f4 0x140fcecf0
namespace f4m_140fcecf0 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator*(float afScale) const { return NiPoint3(x * afScale, y * afScale, z * afScale); }
    NiPoint3 operator+(const NiPoint3& arPoint) const { return NiPoint3(x + arPoint.x, y + arPoint.y, z + arPoint.z); }
    float x, y, z;
};

extern const float DAT_1437b2e58;

class Projectile {
public:
    static void GetConeEndpoints(NiPoint3* apPoints, int aiNumPoints, const NiPoint3& arOrigin, float afHeading, float afLooking, float afSpread, float afRange, float afAngleOffset);
};

// src: PC_PDB_2019 0x140fcecf0
void Projectile::GetConeEndpoints(NiPoint3* apPoints, int aiNumPoints, const NiPoint3& arOrigin, float afHeading, float afLooking, float afSpread, float afRange, float afAngleOffset) {
    for (int i = 0; i < aiNumPoints; ++i) {
        float fStep = 1.0f / aiNumPoints;
        float fAngle = i * fStep * DAT_1437b2e58 + afAngleOffset;
        float fPitch = sinf(fAngle) * afSpread + afLooking;
        float fYaw = cosf(fAngle) * afSpread + afHeading;
        float fCosPitch = cosf(fPitch);
        NiPoint3 kDirection(sinf(fYaw) * fCosPitch, cosf(fYaw) * fCosPitch, -sinf(fPitch));
        NiPoint3 kPoint = kDirection * afRange + arOrigin;
        apPoints[i].x = kPoint.x;
        apPoints[i].y = kPoint.y;
        apPoints[i].z = kPoint.z;
    }
}
}   // namespace f4m_140fcecf0

// @f4 0x140fceec0
namespace f4m_140fceec0 {
// The projectile's gravity: 1 when bit 17 of its base object's flags is set, otherwise the base object's gravity.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// BGSProjectileData after CommonLibF4 TESBoundObjects.h, with a bit test of our own.
struct BGSProjectileData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;   // 00
    float gravity;    // 04
};

// src: RTTI (TESBoundObject)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

// src: RTTI (BGSProjectile); data after CommonLibF4 TESBoundObjects.h
class BGSProjectile : public TESBoundObject
{
public:
    unsigned char unknown008[0xB8];
    BGSProjectileData data;   // 0C0
};

// src: RTTI (TESObjectREFR); data.objectReference after CommonLibF4 TESObjectREFRs.h (OBJ_REFR at +0xC0)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    unsigned char unknown008[0xD8];
    TESBoundObject* objectReference;   // 0E0 (data.objectReference)
};

// src: RTTI (Projectile)
class Projectile : public TESObjectREFR
{
public:
    float FUN_140fceec0() const;   // Projectile's GetGravity (src: CommonLibF4 Projectiles.h, slot D9)
};

float Projectile::FUN_140fceec0() const
{
    BGSProjectile* projectile = static_cast<BGSProjectile*>(objectReference);
    if (projectile->data.IsFlagSet(17))
        return 1.0f;
    return projectile->data.gravity;
}
}   // namespace f4m_140fceec0

// @f4 0x140fceef0
namespace f4m_140fceef0 {
struct SceneNode;

struct VisitContext {
    bool* force;
    SceneNode* node;
    bool* changed;
};

struct NodeList;
void FUN_140fdc750(NodeList* list, VisitContext* context);
void FUN_141d72f60(SceneNode* node);

struct SceneNode {
    bool FUN_140fceef0(NodeList* list, bool force, bool update);
};

// Visits the list with this node; updates afterwards when asked. Returns whether anything changed.
bool SceneNode::FUN_140fceef0(NodeList* list, bool force, bool update) {
    bool changed = false;
    VisitContext context = { &force, this, &changed };
    FUN_140fdc750(list, &context);
    if (update) {
        FUN_141d72f60(this);
    }
    return changed;
}
}   // namespace f4m_140fceef0
