// src/f4staging/f4blk_140d70000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140d75180
namespace f4m_140d75180 {
// addr: 0x140d75180

template <unsigned A, unsigned B> class BSUntypedPointerHandle_140d75180
{
public:
    BSUntypedPointerHandle_140d75180() : handle(0) {}
    const uint32_t* Get() const { return &handle; }
    uint32_t handle;
};

class TESObjectREFR;

template <class T, class U> class BSPointerHandle : public U
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { this->handle = o.handle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle_140d75180<21, 5> > RefHandle;

class TESForm_140d75180
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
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
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual bool IsDeadSlot(bool abFlag) throw();
    char pad08[8];
    uint32_t formFlags;     // 0x10
    bool FUN_140153cc0() const throw();
    bool IsDeleted() const { return (formFlags >> 11) & 1; }
};

class ExtraDataList_140d75180
{
public:
    bool FUN_140098a70() const throw();
    RefHandle FUN_14008db30() throw();
};

struct HandleRefObject_140d75180
{
    virtual void v0();
    virtual void DeleteThis() throw();
    volatile long count;
};

class TESObjectREFR : public TESForm_140d75180
{
public:
    char pad18[0x20 - 0x18];
    HandleRefObject_140d75180 handleRefObject;  // 0x20
    char pad30[0x100 - 0x30];
    ExtraDataList_140d75180* pExtra;  // 0x100
    bool HasAliasedObject() const throw();
    void MarkAsDeleted() throw();
    char pad108[0x478 - 0x108];
};

struct SmartPtr_140d75180
{
    TESObjectREFR* ptr;
};

struct RefPtr_140d75180
{
    TESObjectREFR* m_pObject;
    ~RefPtr_140d75180() throw()
    {
        if (m_pObject)
        {
            HandleRefObject_140d75180* o = &m_pObject->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};

bool FUN_14000ac90(const uint32_t* handle, SmartPtr_140d75180& out) throw();
void SetReferenceWantsDelete(TESObjectREFR* ref, bool value) throw();

class Actor : public TESObjectREFR
{
public:
    uint32_t iLastSeenTime;     // 0x478
    void HideDroppedItems() throw();
    void FUN_140d75180();
};

// src: public symbol name, PC_PDB_2019 0x140d75180
void Actor::FUN_140d75180()
{
    if (!IsDeadSlot(false))
        return;
    if (!iLastSeenTime)
        return;
    if (IsDeleted())
        return;
    if (pExtra->FUN_140098a70())
        return;
    if (HasAliasedObject())
        return;
    MarkAsDeleted();
    if (FUN_140153cc0())
        SetReferenceWantsDelete(this, true);
    const uint32_t* h = pExtra->FUN_14008db30().Get();
    SmartPtr_140d75180 resolved;
    resolved.ptr = 0;
    FUN_14000ac90(h, resolved);
    RefPtr_140d75180 spashpileref;
    spashpileref.m_pObject = resolved.ptr;
    if (spashpileref.m_pObject)
    {
        spashpileref.m_pObject->MarkAsDeleted();
        SetReferenceWantsDelete(spashpileref.m_pObject, true);
    }
    HideDroppedItems();
}
}   // namespace f4m_140d75180

// @f4 0x140d753c0
namespace f4m_140d753c0 {
class DispatchInterface140d753c0_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140d753c0_37 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_140d753c0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x240);
    if (!(value2 == 0)) {
        if (!((value2 + 0x20) == 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>((value2 + 0x20));
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface140d753c0_25*>((value2 + 0x20))->Invoke();
            if (!(static_cast<uint32_t>(callResult1) == 0)) {
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>((value2 + 0x20));
                return reinterpret_cast<DispatchInterface140d753c0_37*>((value2 + 0x20))->Invoke();
            }
            return static_cast<uint64_t>(0);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140d753c0

// @f4 0x140d75410
namespace f4m_140d75410 {
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d75410(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x418));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((value1 + 0x20));
        uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*)>((value1 + 0x20)))[7]((value1 + 0x20));
        if (result3 != 0) {
            char* value4 = *reinterpret_cast<char**>((value1 + 0x20));
            return (*reinterpret_cast<char* (***)(char*)>((value1 + 0x20)))[8]((value1 + 0x20));
        }
        return DAT_142c4bb83;
    }
    return DAT_142c4bb83;
}
}   // namespace f4m_140d75410

// @f4 0x140d75460
namespace f4m_140d75460 {
struct Obj {
    char m_pad_0x0[0x2f8];
    void* m_value;
};

void FUN_140d75460(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_140d75460

// @f4 0x140d75470
namespace f4m_140d75470 {
struct FUN_140d75470_Context {
    uint8_t unk00[0x2f0];
    void* target_ptr;
};

extern "C" void* FUN_140d75470(FUN_140d75470_Context* rcx)
{
    void* rdx = rcx->target_ptr;
    void* rax = nullptr;

    if (rdx != nullptr)
    {
        uint8_t* rdx_ptr = (uint8_t*)rdx;
        if (rdx_ptr[0x1a] == 0x4a)
        {
            rax = rdx;
        }
    }

    return rax;
}
}   // namespace f4m_140d75470

// @f4 0x140d75490
namespace f4m_140d75490 {
struct Cls_140d75490 {
    uint8_t unk00[0x2f0];
    uint8_t* unk2f0;
};

extern "C" void* FUN_140d75490(Cls_140d75490* self)
{
    uint8_t* result = nullptr;
    uint8_t* p = self->unk2f0;
    if (p != nullptr && p[0x1a] == 0x3f) {
        result = p;
        if ((p[0x40] & 1) == 0) {
            result = nullptr;
        }
    }
    return result;
}
}   // namespace f4m_140d75490

// @f4 0x140d754c0
namespace f4m_140d754c0 {
struct Target_140d754c0 {
    uint8_t unk00[0x40];
    uint8_t flags;           // 40
};

struct Result_140d754c0;
struct Fallback_140d754c0;

struct Tracker_140d754c0 {
    uint8_t unk000[0xb8];
    Target_140d754c0* target;    // b8
    uint32_t unkc0;
    uint32_t unkc4;
    uint32_t unkc8;
    uint8_t unkcc[4];
    uint32_t unkd0;
    uint32_t unkd4;
    uint32_t unkd8;
    uint8_t unkdc[0x1fc];
    uint32_t unk2d8;
    uint32_t unk2dc;
    uint32_t unk2e0;
    uint32_t unk2e4;
    uint32_t unk2e8;
    uint32_t unk2ec;
    Target_140d754c0* active;    // 2f0
    Result_140d754c0* result;    // 2f8
};

Fallback_140d754c0* FUN_14040f290();
Result_140d754c0* FUN_1403af4d0(Target_140d754c0* target);
Result_140d754c0* FUN_140496360(Fallback_140d754c0* fallback, uint32_t* position);

void FUN_140d754c0(Tracker_140d754c0* tracker)
{
    Target_140d754c0* target = tracker->target;
    tracker->unk2d8 = tracker->unkd0;
    tracker->unk2dc = tracker->unkd4;
    tracker->unk2e0 = tracker->unkd8;
    tracker->unk2e4 = tracker->unkc0;
    tracker->unk2e8 = tracker->unkc4;
    tracker->unk2ec = tracker->unkc8;

    Fallback_140d754c0* fallback = 0;
    if (target && (target->flags & 1)) {
        tracker->active = target;
    } else {
        fallback = FUN_14040f290();
        tracker->active = (Target_140d754c0*)fallback;
    }

    if (target)
        tracker->result = FUN_1403af4d0(target);
    else if (fallback)
        tracker->result = FUN_140496360(fallback, &tracker->unk2d8);
}
}   // namespace f4m_140d754c0

// @f4 0x140d75590
namespace f4m_140d75590 {
// Callees at 0x1403af4d0 and 0x140496360, declared by their addresses.
void* FUN_1403af4d0(void* p);
void* FUN_140496360(void* p, void* slot);

// Stores the argument, then, when it is non-null, resolves it through one of two
// helpers chosen by the tag byte at offset 0x1a, and keeps the result at offset 0x2f8.
void* FUN_140d75590(void* self, void* p)
{
    uint8_t* obj = (uint8_t*)self;
    *(void**)(obj + 0x2f0) = p;

    void* result = p;
    if (p != NULL) {
        if (*((uint8_t*)p + 0x1a) == 0x3f) {
            result = FUN_1403af4d0(p);
        } else {
            result = FUN_140496360(p, obj + 0x2d8);
        }
        *(void**)(obj + 0x2f8) = result;
    }
    return result;
}
}   // namespace f4m_140d75590

// @f4 0x140d755f0
namespace f4m_140d755f0 {
struct Object_140d755f0
{
    bool FUN_140d755f0() const;

    uint8_t unk00[0x2F0];
    void* value; // 0x2F0
};

// Whether the field is set.
bool Object_140d755f0::FUN_140d755f0() const
{
    return value ? true : false;
}
}   // namespace f4m_140d755f0

// @f4 0x140d75610
namespace f4m_140d75610 {
class TESForm;

class NiPoint3
{
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x, y, z;
};

class TESRace
{
public:
    bool IsImmobile() const { return immobile; }

private:
    char precedingRaceFlags[0x1a0];
    unsigned int : 9;
    unsigned int immobile : 1;
};

class TESObjectREFR
{
public:
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* relativeTo);
    bool GetEditorDead() const;
};

class Actor : public TESObjectREFR
{
public:
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* relativeTo);

private:
    char precedingEditorLocation[0x2d8 - sizeof(TESObjectREFR)];
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    char precedingRace[0x418 - 0x2f8];
    TESRace* pRace;
};

// src: PC_PDB_2019 0x140d75610
bool Actor::GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm*)
{
    if (!pEditorLocForm)
        return false;

    position = EditorLocCoord;
    bool keepFullRotation;
    if (GetEditorDead())
        keepFullRotation = true;
    else if (pRace)
        keepFullRotation = pRace->IsImmobile();
    else
        keepFullRotation = false;
    rotation = keepFullRotation
        ? NiPoint3(EditorLocRot.x, EditorLocRot.y, EditorLocRot.z)
        : NiPoint3(0.0f, 0.0f, EditorLocRot.z);
    location = pEditorLocForm;
    return true;
}
}   // namespace f4m_140d75610

// @f4 0x140d759b0
namespace f4m_140d759b0 {
char* FUN_140e72d50(char*);
void FUN_141d98ca0(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140d759b0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        char* result2 = FUN_140e72d50(value1);
        if (result2 != 0) {
            FUN_141d98ca0(result2, 0);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_140d759b0
