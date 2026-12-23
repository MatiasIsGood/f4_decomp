// src/f4staging/f4blk_140b40000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b420b0
namespace f4m_140b420b0 {
class BGSHeadPart {
public:
    enum HeadPartType : int;
};

class AIProcess {
public:
    bool QFaceGenLoadPending() const;
};

class Actor {
public:
    char referenceData[0x300];
    AIProcess* currentProcess;
};

class BGSChargenUtils {
public:
    uint32_t GetHeadPartIndex(BGSHeadPart::HeadPartType type) const;
    void SetHeadPart(BGSHeadPart::HeadPartType type, uint32_t index);

    char characterData[0x58];
    Actor* editedActor;
};

extern "C" BGSChargenUtils* DAT_145a67420[];
extern "C" uint32_t DAT_145a67440;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry;
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits>
struct BSTScatterTableTraits;

template <class Traits>
class BSTScatterTableKernel;

template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, Storage, Hash, Allocator, MinimumBits>> {
public:
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, uint32_t hash, const K& key, const V& value, PreviousValueFunctor& previous);

protected:
    char tableState[0x20];
    Entry* entries;
    uint32_t allocationState;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    void Rehash();

public:
    template <class K>
    static uint32_t GetHash(K key)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, static_cast<uint32_t>(key), 0);
        return hash;
    }

    template <class K, class V>
    void SetAt(const K& key, const V& value, uint32_t hash)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previous;
        if (!BSTScatterTableKernel<Traits>::SetAt(this->entries, hash, key, value, previous)) {
            do {
                Rehash();
            } while (!BSTScatterTableKernel<Traits>::SetAt(this->entries, hash, key, value, previous));
        }
    }
};

class LooksMenu {
protected:
    bool ChangeHeadPart(BGSHeadPart::HeadPartType type, uint32_t partIndex);

private:
    enum EditState { kApplyHeadPartsImmediately = 8 };
    typedef BGSHeadPart::HeadPartType HeadPartType;
    typedef BSTScatterTableDefaultKVStorage Storage;
    typedef BSTScatterTableEntry<HeadPartType, uint32_t, Storage> Entry;
    typedef BSTScatterTableTraits<HeadPartType, uint32_t, Storage,
        BSTScatterTableDefaultHashPolicy<HeadPartType>, BSTScatterTableHeapAllocator<Entry>, 8> HeadPartTraits;

    char menuState[0x170];
    BSTScatterTableBase<HeadPartTraits> pendingHeadParts[2];
    char previewState[0x10];
    EditState editState;
};

// src: PC_PDB_2019 0x140b420b0
bool LooksMenu::ChangeHeadPart(const BGSHeadPart::HeadPartType type, const uint32_t partIndex)
{
    const BGSHeadPart::HeadPartType requestedType = type;
    const uint32_t requestedIndex = partIndex;
    const uint32_t previousPart = DAT_145a67420[DAT_145a67440]->GetHeadPartIndex(requestedType);
    if (requestedIndex != previousPart) {
        const AIProcess* process = DAT_145a67420[DAT_145a67440]->editedActor->currentProcess;
        const uint32_t pendingQueue = editState != kApplyHeadPartsImmediately;
        if (process->QFaceGenLoadPending() || pendingQueue) {
            typedef BSTScatterTableBase<HeadPartTraits> Queue;
            Queue& queue = pendingHeadParts[pendingQueue];
            const uint32_t hash = Queue::GetHash(requestedType);
            queue.SetAt(type, partIndex, hash);
        } else {
            DAT_145a67420[DAT_145a67440]->SetHeadPart(requestedType, requestedIndex);
        }
    }
    return requestedIndex != previousPart;
}
}   // namespace f4m_140b420b0

// @f4 0x140b42200
namespace f4m_140b42200 {
struct AIProcess
{
    bool QFaceGenLoadPending() const;
};

struct ChargenActor
{
    uint64_t unk00[0x60];
    AIProcess* currentProcess;
};

struct BGSChargenUtils
{
    uint64_t unk00[0x0B];
    ChargenActor* actor;

    float GetFacialMorphPresetValue(unsigned int auiRegionID, unsigned int& auiActivePreset) const;
    void SetFacialMorphPresetValue(unsigned int auiRegionID, unsigned int auiActivePreset, float afIntensity);
};

extern unsigned int DAT_145a67440;
extern BGSChargenUtils* DAT_145a67420[];

class GameMenuBase
{
public:
    uint64_t unk00[28];
};

class LooksMenu : public GameMenuBase
{
public:
    struct QueuedPresetIntensityChangeData
    {
        unsigned int uiRegionID;
        float fIntensity;
    };

    struct QueuedSaveData
    {
        unsigned int uiType;
        unsigned int uiValue;
    };

    uint64_t unkE0;
    void* spInputLayer;
    uint64_t InputRepeatHandler[9];
    void* pBracketExtents;
    uint64_t hFacePickMask[2];
    unsigned int uiCurrentRegionID;
    unsigned int uiLastRegionID;
    QueuedPresetIntensityChangeData QueuedPresetIntensityChange[2];
    uint64_t QueuedHeadPartChange[12];
    unsigned int QueuedEyeColorChange[2];
    unsigned int QueuedHairColorChange[2];
    unsigned int QueuedSkinColorChange[2];
    QueuedSaveData QueuedSave;

protected:
    void ChangePresetIntensity(unsigned int auiRegionID, float afNewIntensity);
};

// src: PC_PDB_2019 0x140b42200
void LooksMenu::ChangePresetIntensity(unsigned int auiRegionID, float afNewIntensity)
{
    AIProcess* process = DAT_145a67420[DAT_145a67440]->actor->currentProcess;
    unsigned int bQueued = (QueuedSave.uiType != 8);
    if (process->QFaceGenLoadPending() || bQueued)
    {
        QueuedPresetIntensityChange[bQueued].fIntensity = afNewIntensity;
        QueuedPresetIntensityChange[bQueued].uiRegionID = auiRegionID;
    }
    else
    {
        unsigned int uiactivePreset = 0;
        DAT_145a67420[DAT_145a67440]->GetFacialMorphPresetValue(auiRegionID, uiactivePreset);
        DAT_145a67420[DAT_145a67440]->SetFacialMorphPresetValue(auiRegionID, uiactivePreset, afNewIntensity);
    }
}
}   // namespace f4m_140b42200

// @f4 0x140b42aa0
namespace f4m_140b42aa0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140b42aa0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140b42aa0

// @f4 0x140b42ad0
namespace f4m_140b42ad0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140b42ad0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140b42ad0

// @f4 0x140b42c00
namespace f4m_140b42c00 {
extern void* DAT_145a67420;
extern void* DAT_145a67428;

void FUN_140cac850(void*);

void FUN_140b42c00()
{
    if (DAT_145a67420 != 0) {
        FUN_140cac850(DAT_145a67420);
    }
    if (DAT_145a67428 != 0) {
        FUN_140cac850(DAT_145a67428);
    }
}
}   // namespace f4m_140b42c00

// @f4 0x140b42d90
namespace f4m_140b42d90 {
extern "C" void FUN_141d80640(void* self, void* out);

extern "C" int FUN_140b42d90(void* self, void* obj)
{
    uint32_t flags;
    FUN_141d80640(obj, &flags);
    uint32_t value = static_cast<uint16_t>(flags);
    void** vtable = *reinterpret_cast<void***>(obj);
    value |= 0x80000U;
    flags = value;
    typedef void (__fastcall *Fn)(void*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
    fn(obj, flags);
    return 0;
}
}   // namespace f4m_140b42d90

// @f4 0x140b42dd0
namespace f4m_140b42dd0 {
extern "C" void FUN_141d80640(void* self, void* out);

extern "C" int FUN_140b42dd0(void* self)
{
    uint32_t flags;
    FUN_141d80640(self, &flags);
    uint32_t value = static_cast<uint16_t>(flags);
    void** vtable = *reinterpret_cast<void***>(self);
    value |= 0x80000U;
    flags = value;
    typedef void (__fastcall *Fn)(void*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
    fn(self, flags);
    return 0;
}
}   // namespace f4m_140b42dd0

// @f4 0x140b42e30
namespace f4m_140b42e30 {
struct Target;
void FUN_140b420b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140b42e30(Target** slot)
{
    FUN_140b420b0(*slot);
    return 1;
}
}   // namespace f4m_140b42e30

// @f4 0x140b42e70
namespace f4m_140b42e70 {
// src: PC_PDB_2019 0x140b42e70

namespace Scaleform { namespace GFx {

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
        bool SetMember(void* obj, char const* name, Value const& val, bool isDisplayObj);
        bool PushBack(void* obj, Value const& val);
    };

    ObjectInterface* pObj;    // +0x00
    unsigned int     flags;   // +0x08
    unsigned int     pad0;    // +0x0c
    union {
        void*          ptr;   // +0x10
        unsigned char  uc;
        char           c;
    } u;
};

}} // namespace Scaleform::GFx

struct LambdaCtx
{
    void*              f0;      // +0x00
    Scaleform::GFx::Value* f8;  // +0x08
    Scaleform::GFx::Value* f10; // +0x10
    Scaleform::GFx::Value* f18; // +0x18
};

extern "C" void FUN_1420ff480(void*, void*, unsigned int, unsigned int, unsigned int);

namespace {

struct lambda_67582782da85b69052941a80ca4e0643
{
    bool operator()(char const* apText, unsigned char aApplied);
};

} // namespace

// src: PC_PDB_2019 0x140b42e70
bool lambda_67582782da85b69052941a80ca4e0643::operator()(char const* apText, unsigned char aApplied)
{
    LambdaCtx* const ctx = (LambdaCtx*)this;

    FUN_1420ff480(*(void**)((char*)ctx->f0 + 0x40), ctx->f8, 0, 0, 0);

    Scaleform::GFx::Value* textVal = ctx->f10;
    unsigned int tf = textVal->flags;
    if (((tf >> 6) & 1) ? true : false)
    {
        textVal->pObj->ObjectRelease(textVal, textVal->u.ptr);
        textVal->pObj = 0;
    }
    textVal->flags = 6;
    textVal->u.ptr = (void*)apText;

    {
        Scaleform::GFx::Value* target = ctx->f8;
        unsigned int af = target->flags;
        bool isDisplayObj = ((af & 0x8f) == 0xa);
        target->pObj->SetMember(target->u.ptr, "text", *ctx->f10, isDisplayObj);
    }

    {
        Scaleform::GFx::Value boolVal;
        boolVal.pObj = 0;
        boolVal.flags = 2;
        boolVal.u.uc = aApplied;

        Scaleform::GFx::Value* target = ctx->f8;
        unsigned int af = target->flags;
        bool isDisplayObj = ((af & 0x8f) == 0xa);
        target->pObj->SetMember(target->u.ptr, "applied", boolVal, isDisplayObj);

        unsigned int bf = boolVal.flags;
        if (((bf >> 6) & 1) ? true : false)
        {
            boolVal.pObj->ObjectRelease(&boolVal, boolVal.u.ptr);
        }
    }

    Scaleform::GFx::Value* arr = ctx->f18;
    return arr->pObj->PushBack(arr->u.ptr, *ctx->f8);
}
}   // namespace f4m_140b42e70

// @f4 0x140b42fb0
namespace f4m_140b42fb0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b42fb0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b42fb0
