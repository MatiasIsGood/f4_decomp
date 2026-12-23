// src/f4staging/f4blk_140200000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x140203400
namespace f4m_140203400 {
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" void* FUN_14006b1f0();

struct Cls_140203400 {
    uint8_t* flag;
};

struct Arg_140203400 {
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" bool FUN_140203400(Cls_140203400* self, Arg_140203400* arg)
{
    uint8_t* p = self->flag;
    *p = (arg->unk04 != 0);
    if (*self->flag == 0) {
        void* rdi = FUN_140152c90(arg->unk00);
        if (rdi != nullptr) {
            void* rax = FUN_14006b1f0();
            void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(rdi) + 0x58);
            void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x3f8);
            float f = reinterpret_cast<float(*)(void*, void*)>(vtbl[1])(reinterpret_cast<uint8_t*>(rdi) + 0x58, rdx);
            if (f != 0.0f) {
                *self->flag = 1;
            }
        }
    }
    return *self->flag == 0;
}
}   // namespace f4m_140203400

// @f4 0x1402038f0
namespace f4m_1402038f0 {
extern const float DAT_142c48d60;
extern unsigned char DAT_1458d5440[];
extern unsigned char DAT_1458d5448[];
extern unsigned __int64 DAT_1458df800;
extern unsigned __int64 DAT_1458df838;
extern unsigned __int64 DAT_1458e0ae8;

namespace
{
struct NiMatrix3
{
    float m[12];
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct ActorValue
{
    char gap[0xd8];
    void* pHEALTH;
};

struct BSHandleRefObject
{
    virtual void Unused() {}
    virtual void DeleteThis() {}
    long m_uiRefCount;
};

struct IAnimationGraphManagerHolder
{
    virtual void Unused() {}
    virtual void NotifyAnimationGraphImpl(const void* name) {}
};

struct IKeywordFormBase
{
    virtual void Unused() {}
    virtual bool HasKeyword(void* keyword, void* arg) { return false; }
};

struct ActorValueOwner
{
    virtual void Unused() {}
    virtual float GetActorValue(void* value) { return 0.0f; }
};

struct TESObjectREFR
{
    char base[0x1a];
    unsigned char cFormType;
    char gap0[5];
    BSHandleRefObject handleRef;
    char gap1[0x18];
    IAnimationGraphManagerHolder animGraph;
    IKeywordFormBase keywordBase;
    ActorValueOwner valueOwner;
};

struct ActorTurret
{
    char gap[0x58];
    ActorValueOwner valueOwner;
};

struct PowerOnEvent
{
    void* pItem;
    void* pPowerSource;
};

struct PowerOffEvent
{
    void* pReference;
};
} // namespace

extern "C"
{
void* FUN_14006b1f0();
void* FUN_1401eec50(void*);
bool FUN_1401eecf0(void*);
unsigned char FUN_1401f3100(void*);
void* FUN_14022a3e0();
void* FUN_14022a480();
void FUN_1402472c0(void*, const PowerOffEvent*);
void FUN_1402475c0(void*, const PowerOnEvent*);
void FUN_140320970(void*, bool);
void FUN_140408850(void*, NiTransform*);
void FUN_140d89f50(void*, bool);
bool FUN_140da75a0(void*);
void FUN_1424d75d0(void*, void*, NiTransform*, unsigned char);
} // extern "C"

namespace PowerUtils
{

void UpdateReferencePower(TESObjectREFR& arReference, bool abDeactivated) // src: PC_PDB_2019 0x1402038f0
{
    TESObjectREFR* ref = &arReference;
    bool canPower = ref->keywordBase.HasKeyword((void*)DAT_1458df800, nullptr);
    void* actor = nullptr;

    if (!canPower)
    {
        void* poweredAV = (void*)DAT_1458df838;
        if (poweredAV != nullptr)
            canPower = ref->valueOwner.GetActorValue(poweredAV) != 0.0f;
    }

    if (canPower)
    {
        if (abDeactivated)
        {
            PowerOffEvent offEvent;
            offEvent.pReference = ref;
            _InterlockedIncrement(&ref->handleRef.m_uiRefCount);
            void* source = FUN_14022a3e0();
            FUN_1402472c0(source, &offEvent);
            if (offEvent.pReference != nullptr)
            {
                BSHandleRefObject* handle = (BSHandleRefObject*)((char*)offEvent.pReference + 0x20);
                if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                    handle->DeleteThis();
            }
            ref->animGraph.NotifyAnimationGraphImpl(&DAT_1458d5448);
        }
        else
        {
            PowerOnEvent onEvent;
            onEvent.pItem = ref;
            _InterlockedIncrement(&ref->handleRef.m_uiRefCount);
            onEvent.pPowerSource = nullptr;
            void* source = FUN_14022a480();
            FUN_1402475c0(source, &onEvent);
            if (onEvent.pPowerSource != nullptr)
            {
                BSHandleRefObject* handle = (BSHandleRefObject*)((char*)onEvent.pPowerSource + 0x20);
                if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                    handle->DeleteThis();
            }
            if (onEvent.pItem != nullptr)
            {
                BSHandleRefObject* handle = (BSHandleRefObject*)((char*)onEvent.pItem + 0x20);
                if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                    handle->DeleteThis();
            }
            ref->animGraph.NotifyAnimationGraphImpl(&DAT_1458d5440);
        }

        void* navActor = ref->cFormType == 0x41 ? ref : nullptr;
        if (navActor == nullptr)
        {
            NiTransform parentXF;
            parentXF.m_fScale = DAT_142c48d60;
            FUN_140408850(ref, &parentXF);
            void* navmesh = (void*)DAT_1458e0ae8;
            unsigned char layer = FUN_1401f3100(ref);
            FUN_1424d75d0(navmesh, ref, &parentXF, layer);
        }
    }

    FUN_140320970(ref, abDeactivated);

    actor = ref->cFormType == 0x41 ? ref : nullptr;
    if (actor != nullptr && FUN_140da75a0(actor) && !FUN_1401eecf0(ref))
    {
        void* turret = FUN_1401eec50(ref);
        if (turret == nullptr)
        {
            if (canPower)
                FUN_140d89f50(actor, abDeactivated);
        }
        else
        {
            ActorValue* values = (ActorValue*)FUN_14006b1f0();
            float health = ((ActorTurret*)turret)->valueOwner.GetActorValue(values->pHEALTH);
            if (health > 0.0f && canPower)
                FUN_140d89f50(actor, abDeactivated);
        }
    }
}

} // namespace PowerUtils
}   // namespace f4m_1402038f0

// @f4 0x140203f40
namespace f4m_140203f40 {
class ActorValueInfo : public TESForm {
public:
    enum { kFormType = 0x62 };
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const = 0;
};
class TESObjectREFR {
public:
    const ActorValueOwner& ActorValues() const {
        return *reinterpret_cast<const ActorValueOwner*>(reinterpret_cast<const char*>(this) + 0x58);
    }
};
class BGSDefaultObject : public TESForm {
public:
    TESForm* object;
    template <class T> T* Get() const {
        T* value = 0;
        if (object && object->cFormType == T::kFormType)
            value = static_cast<T*>(object);
        return value;
    }
};
// src: STRING "WorkshopAcousticSpaceAV_DO"
extern "C" BGSDefaultObject DAT_1458df6c8;
namespace SoundUtils {
    // src: PC_PDB_2019 0x140203f40
    bool RefWantsAcousticSpace(const TESObjectREFR& reference)
    {
        bool wantsAcousticSpace = false;
        if (const ActorValueInfo* value = DAT_1458df6c8.Get<ActorValueInfo>())
            wantsAcousticSpace = reference.ActorValues().GetActorValue(*value) != 0.0f;
        return wantsAcousticSpace;
    }
}
}   // namespace f4m_140203f40
