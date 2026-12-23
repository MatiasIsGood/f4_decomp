// src/f4staging/f4blk_140c70000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140c77020
namespace f4m_140c77020 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c77020(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c77020

// @f4 0x140c770b0
namespace f4m_140c770b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c770b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c770b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c770b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c770b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c770b0(void* context, Entry140c770b0** item)
{
    EntryManager140c770b0* manager = DAT_1438ccfd0;
    Entry140c770b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c770b0

// @f4 0x140c77100
namespace f4m_140c77100 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c77100(ManagedObject* const& object)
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
}   // namespace f4m_140c77100

// @f4 0x140c77180
namespace f4m_140c77180 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c77180(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c77180

// @f4 0x140c771a0
namespace f4m_140c771a0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c771a0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c771a0

// @f4 0x140c771e0
namespace f4m_140c771e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NightEyeEffect;

void FUN_140c4e550(NightEyeEffect* object);  // NightEyeEffect's destructor

// src: RTTI (slot 0 of NightEyeEffect's vtable, .?AVNightEyeEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NightEyeEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c771e0

// @f4 0x140c772b0
namespace f4m_140c772b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c772b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c772b0

// @f4 0x140c77300
namespace f4m_140c77300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c77300(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c77300

// @f4 0x140c77350
namespace f4m_140c77350 {
extern "C" void FUN_140c777e0(void* a1, void* a2);
extern "C" void FUN_1400c4bb0(void* a1);

extern char DAT_142c52b88;
extern void* DAT_145a6ab60;

struct NonActorMagicCaster {
    virtual void update() {}

    char pad0[0x10];
    void* field_18;
    char pad1[0x40];
    void* field_60;

    ~NonActorMagicCaster();
};

// src: RTTI
NonActorMagicCaster::~NonActorMagicCaster() {
    field_18 = &DAT_142c52b88;
    FUN_140c777e0(DAT_145a6ab60, field_60);
    FUN_1400c4bb0(this);
}
}   // namespace f4m_140c77350

// @f4 0x140c773a0
namespace f4m_140c773a0 {
// src: PC_PDB_2019 0x140c773a0

class MagicItem;
class Actor;

class ActorObj {
public:
    char pad[0x28];
    uint32_t uiFlags;
};

struct CasterHandle {
    uint32_t value;
};

extern "C" {
    void FUN_1400229c0(CasterHandle* out, Actor*);

    extern uint32_t DAT_1438cce04;
}

class MagicCaster {
public:
    virtual void casterV0();
    virtual void casterV1();
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual void casterV3();
    virtual void casterV4();
    virtual void casterV5();
    virtual void casterV6();
    virtual void casterV7();
    virtual void casterV8();
    virtual void casterV9();
    virtual void casterV10();
    virtual void casterV11();
    virtual TESObjectREFR* GetCasterObject();
    void PrepareCastingSounds(MagicItem*);
    void PlayReleaseSound(MagicItem*);
    char pad[0x48];
};

class MagicItemObj {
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
    virtual int getEffectTypeB();
    virtual void v106();
    virtual int getEffectTypeA();
    char pad[0x10];
};

class NonActorMagicCaster : public MagicCaster {
public:
    class Manager {
    public:
        void Add(TESObjectREFR*);
    };
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    uint32_t hBlameActor;
};

extern NonActorMagicCaster::Manager* DAT_145a6ab60;

void NonActorMagicCaster::CastSpellImmediate(MagicItem* apSpell, bool abLoadCast, TESObjectREFR* apDesiredTarget,
                                             float afEffectivenessMult, bool abAdjustOnlyHostileEffectiveness,
                                             float afMagnitudeOverride, Actor* apBlameActor)
{
    uint32_t handle;
    if (apBlameActor && !(((ActorObj*)apBlameActor)->uiFlags & 0x3ff))
        handle = DAT_1438cce04;
    else {
        CasterHandle tmp;
        FUN_1400229c0(&tmp, apBlameActor);
        handle = tmp.value;
    }
    hBlameActor = handle;

    MagicCaster::CastSpellImmediate(apSpell, abLoadCast, apDesiredTarget, afEffectivenessMult,
                                    abAdjustOnlyHostileEffectiveness, afMagnitudeOverride, apBlameActor);

    if (this->GetCasterObject()) {
        this->PrepareCastingSounds(apSpell);
        this->PlayReleaseSound(apSpell);
        if (((MagicItemObj*)apSpell)->getEffectTypeA() == 2 && ((MagicItemObj*)apSpell)->getEffectTypeB() == 2)
        {
            NonActorMagicCaster::Manager* manager = DAT_145a6ab60;
            manager->Add(this->GetCasterObject());
        }
    }
}
}   // namespace f4m_140c773a0

// @f4 0x140c774c0
namespace f4m_140c774c0 {
extern "C" void FUN_140023870(void* self, void** out);

typedef void (*FUN_VTABLE_RELEASE_140c774c0)(void*);

struct RefCounted_140c774c0 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

extern "C" void* FUN_140c774c0(void* self)
{
    void* result = nullptr;
    FUN_140023870(reinterpret_cast<uint8_t*>(self) + 0x50, &result);
    if (result != nullptr) {
        RefCounted_140c774c0* obj = reinterpret_cast<RefCounted_140c774c0*>(reinterpret_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3ff) {
            return result;
        }
        FUN_VTABLE_RELEASE_140c774c0 release =
            reinterpret_cast<FUN_VTABLE_RELEASE_140c774c0>(obj->vtable[1]);
        release(obj);
    }
    return result;
}
}   // namespace f4m_140c774c0

// @f4 0x140c77510
namespace f4m_140c77510 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void FUN_140c77510(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s12();
    return;
}
}   // namespace f4m_140c77510

// @f4 0x140c77520
namespace f4m_140c77520 {
class NonActorCasterSaveBuffer;

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NonActorCasterHandleRefObject {
public:
    virtual ~NonActorCasterHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct NonActorCasterReference {
    uint8_t unk00[0x20];
    NonActorCasterHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference, filled by the handle lookup)
struct NonActorCasterReferencePointer {
    NonActorCasterReference* object;
};

// src: modding community (the reference's handle reference released)
inline void ReleaseNonActorCasterReference(NonActorCasterReference* reference) throw()
{
    if (reference) {
        NonActorCasterHandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}

bool FUN_140023740(const uint32_t& handle, NonActorCasterReferencePointer& reference) throw();     // looks the handle up (modding community: LookupREFRByHandle)
void FUN_140d09aa0(NonActorCasterSaveBuffer* buffer, void* form, uint32_t flags) throw();   // saves a form as its ID

// src: RTTI (.?AVNonActorMagicCaster@@, a MagicCaster); fields from this function
struct NonActorMagicCasterSaveView {
    uint8_t unk00[0x48];
    void* unk48;             // 48 (a form)
    uint32_t casterHandle;   // 50 (the caster reference's handle)
};

void FUN_140c66500(NonActorMagicCasterSaveView* caster, NonActorCasterSaveBuffer* buffer) throw();   // the base caster's save

// src: RTTI (slot 25 of NonActorMagicCaster's vtable); the function's name is not known. Saves the base caster, the
// form at +0x48, then the reference its handle at +0x50 resolves to.
void FUN_140c77520(NonActorMagicCasterSaveView* caster, NonActorCasterSaveBuffer* buffer)
{
    FUN_140c66500(caster, buffer);
    FUN_140d09aa0(buffer, caster->unk48, 0);
    uint32_t handle = caster->casterHandle;
    NonActorCasterReferencePointer pointer;
    pointer.object = 0;
    FUN_140023740(handle, pointer);
    NonActorCasterReference* reference = pointer.object;
    FUN_140d09aa0(buffer, reference, 0);
    ReleaseNonActorCasterReference(reference);
}
}   // namespace f4m_140c77520

// @f4 0x140c775b0
namespace f4m_140c775b0 {
void FUN_140c66630();
void FUN_140d06bc0(char*, uint32_t*);
char* FUN_140152c90(uint32_t);
char* FUN_142936c62(char*, uint32_t, char*, char*, uint32_t);
void FUN_14001de60(char*, char*);
void FUN_140c77730(char*, char*);
extern char DAT_1436cb140[];
extern char DAT_1436cb328[];
extern char* DAT_145a6ab60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c775b0(char* arg0, char* arg1)
{
    uint32_t out1;
    FUN_140c66630();
    out1 = 0x0;
    FUN_140d06bc0(arg1, &out1);
    uint32_t value3 = out1;
    char* result4 = FUN_140152c90(value3);
    char* result5 = FUN_142936c62(result4, 0, DAT_1436cb140, DAT_1436cb328, 0x0);
    *reinterpret_cast<char**>((arg0 + 0x48)) = result5;
    FUN_14001de60(arg1, (arg0 + 0x50));
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value7 != 0) {
        char* value8 = *reinterpret_cast<char**>(value7);
        uint32_t result9 = (*reinterpret_cast<uint32_t (***)(char*)>(value7))[107](value7);
        if (result9 == 2) {
            char* value10 = *reinterpret_cast<char**>(value7);
            uint32_t result11 = (*reinterpret_cast<uint32_t (***)(char*)>(value7))[105](value7);
            if (result11 == 2) {
                char* value12 = *reinterpret_cast<char**>(arg0);
                char* result13 = (*reinterpret_cast<char* (***)(char*)>(arg0))[12](arg0);
                if (result13 != 0) {
                    char* value14 = *reinterpret_cast<char**>(arg0);
                    char* value15 = DAT_145a6ab60;
                    char* result16 = (*reinterpret_cast<char* (***)(char*)>(arg0))[12](arg0);
                    FUN_140c77730(value15, result16);
                }
            }
        }
    }
}
}   // namespace f4m_140c775b0

// @f4 0x140c77680
namespace f4m_140c77680 {
// addr: 0x140c77680
// src: PC_PDB_2019 0x140c77680
// src: public symbol name, PC_PDB_2019 0x140c77680

// NiNode
class NiNode_140c77680;

// BSFixedString
struct BSFixedString_140c77680
{
    const char* pData;
};

// NiAVObject
class NiAVObject_140c77680
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode_140c77680* IsNode();
};

// BSUtilities::GetObjectByName
NiAVObject_140c77680* FUN_141c93980(NiAVObject_140c77680* apRoot, const BSFixedString_140c77680& arName, bool abTestScenegraph, bool abDefer);

// TESObjectREFR
class TESObjectREFR_140c77680
{
public:
    // virtual at table offset 0x460
    NiAVObject_140c77680* Get3D()
    {
        typedef NiAVObject_140c77680* (*Get3DFn)(TESObjectREFR_140c77680*);
        return ((Get3DFn)vtbl[140])(this);
    }

    void** vtbl;
};

// name of the magic node
extern BSFixedString_140c77680 DAT_1458d4f88;

// NonActorMagicCaster
class NonActorMagicCaster_140c77680
{
public:
    char pad00[0x48];
    TESObjectREFR_140c77680* pCasterObject;

    // GetMagicNode
    NiNode_140c77680* FUN_140c77680();
};

NiNode_140c77680* NonActorMagicCaster_140c77680::FUN_140c77680()
{
    if (pCasterObject && pCasterObject->Get3D())
    {
        bool bTest = true;
        NiAVObject_140c77680* pObj = FUN_141c93980(pCasterObject->Get3D(), DAT_1458d4f88, bTest, bTest);
        if (pObj)
            return pObj->IsNode();
    }
    return 0;
}
}   // namespace f4m_140c77680

// @f4 0x140c776f0
namespace f4m_140c776f0 {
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

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};

namespace NonActorMagicCaster {

class Manager;
// The one Manager.  src: reasoned (.data)
extern Manager* DAT_145a6ab60;

// Keeps the magic casters of objects that are not actors.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Manager : public BSTSingletonSDM<Manager, &DAT_145a6ab60> {
public:
    Manager();

    uint64_t unknown00;
    BSTArray casters;
};

// src: modding community (Buffout 4 PDB)
Manager::Manager()
{
}
}
}   // namespace f4m_140c776f0

// @f4 0x140c77ad0
namespace f4m_140c77ad0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* FUN_140c77ad0(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_140c77ad0

// @f4 0x140c77ae0
namespace f4m_140c77ae0 {
void FUN_140c777e0(char*, char*);
extern char* DAT_145a6ab60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c77ae0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = DAT_145a6ab60;
    char* result3 = (*reinterpret_cast<char* (***)(char*)>(arg0))[12](arg0);
    FUN_140c777e0(value2, result3);
}
}   // namespace f4m_140c77ae0

// @f4 0x140c77b10
namespace f4m_140c77b10 {
struct Vtbl_140c77b10 {
    uint8_t unk00[0x348];
    int (__fastcall* fn348)(void* self);
    uint8_t unk350[0x8];
    int (__fastcall* fn358)(void* self);
};

struct Obj_140c77b10 {
    Vtbl_140c77b10* vtable;
};

extern "C" bool FUN_140c77b10(Obj_140c77b10* self)
{
    if (self->vtable->fn358(self) == 2) {
        if (self->vtable->fn348(self) == 2) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140c77b10

// @f4 0x140c77d50
namespace f4m_140c77d50 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c77d50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c77d50

// @f4 0x140c77dd0
namespace f4m_140c77dd0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c77dd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c77dd0

// @f4 0x140c77e50
namespace f4m_140c77e50 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c77e50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c77e50

// @f4 0x140c77ee0
namespace f4m_140c77ee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c77ee0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c77ee0

// @f4 0x140c77f30
namespace f4m_140c77f30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c77f30(ManagedObject* const& object)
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
}   // namespace f4m_140c77f30

// @f4 0x140c77fb0
namespace f4m_140c77fb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c77fb0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c77fb0

// @f4 0x140c77fd0
namespace f4m_140c77fd0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c77fd0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c77fd0
