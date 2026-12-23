// src/f4staging/f4blk_140ca0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include "TESForm.h"
#include <stdio.h>
#include <stdarg.h>
#include "TESObjectREFR.h"

// @f4 0x140ca0070
namespace f4m_140ca0070 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140c9e710(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140ca0070(BSTEventSink* sink);
};

void BSTEventSource::FUN_140ca0070(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140c9e710(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ca0070

// @f4 0x140ca0210
namespace f4m_140ca0210 {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64(void);

extern bool DAT_145a6b060;

extern BSSpinLock DAT_145a6b408;

struct BSActiveTimeState
{
    uint64_t startTime;   // 00
    uint32_t timeout;     // 08
    uint32_t mode;        // 0C
    bool active;          // 10
};

void FUN_141b109b0(BSSpinLock* lock);
void FUN_141b10c00(BSSpinLock* lock);
void FUN_140c92080(uint32_t mode, bool active);

void FUN_140ca0210(BSActiveTimeState* state, int32_t force)
{
    bool active = force != 0;
    if (active) {
        if (state->startTime != 0)
            state->startTime = 0;
    } else {
        if (state->startTime == 0) {
            state->startTime = GetTickCount64();
            active = true;
        } else if (state->active) {
            uint64_t elapsed = GetTickCount64() - state->startTime;
            if (elapsed < state->timeout)
                active = true;
        }
    }

    if (state->active == active)
        return;

    if (active) {
        if (state->mode == 2) {
            FUN_141b109b0(&DAT_145a6b408);
            DAT_145a6b060 = true;
            FUN_141b10c00(&DAT_145a6b408);
        } else {
            FUN_140c92080(state->mode, true);
        }
    } else {
        uint32_t mode = state->mode;
        if (mode == 2) {
            FUN_141b109b0(&DAT_145a6b408);
            DAT_145a6b060 = false;
            FUN_141b10c00(&DAT_145a6b408);
        }
        FUN_140c92080(mode, false);
    }
    state->active = active;
}
}   // namespace f4m_140ca0210

// @f4 0x140ca0310
namespace f4m_140ca0310 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	float f8;
};

struct Object
{
	char pad00[0x20];
	unsigned short u20;
};

unsigned short FUN_141aedf40(float);

void FUN_140ca0310(Object* apThis, Arg1* apArg1)
{
	float v0 = apArg1->f8 * -1.0f;
	unsigned short r0 = FUN_141aedf40(v0);
	unsigned __int64 v1 = r0;
	apThis->u20 = (unsigned short)v1;
}
}   // namespace f4m_140ca0310

// @f4 0x140ca0340
namespace f4m_140ca0340 {
// src: PC_PDB_2019 layout and sound handle methods
class BSSoundHandle {
public:
    bool IsPlaying() const;
    bool FadeOutAndRelease(unsigned short fadeTimeMS);
    bool Release(bool stopPlayback);
    bool Play();

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

bool FUN_141ac8110(BSSoundHandle* handle); // src: PC_PDB_2019 BSSoundHandle::Stop

// src: RTTI and the sound descriptor form's two virtual tables
class BSISoundDescriptor {
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};

class BGSDefaultObjectManager;

// src: PC_PDB_2019 singleton accessor
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public TESForm,
                               public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    // src: reasoned names for the default objects selected by the two health bands
    enum DefaultObject {
        kHeartbeatFast = 176,
        kHeartbeatSlow = 177
    };

    // src: reasoned name for the default form table
    TESForm* objects[kHeartbeatSlow + 1];
};

// src: PC_PDB_2019 sound handle lookup
class BSAudioManager {
public:
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor,
                        float frequencyShift, unsigned int flags,
                        BSISoundDescriptor::ExtraResolutionData* resolution);
};

BSAudioManager* FUN_141ac9a70(); // src: PC_PDB_2019 BSAudioManager::QPlatformInstance

namespace BSAudioUtil {
    unsigned short ClampFadeTimeMS(unsigned int fadeTimeMS); // src: PC_PDB_2019
}

// src: PC_PDB_2019 setting symbols
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow;
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast;
extern SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS;

extern float DAT_143787c48; // src: PC_PDB_2019 flastHealthRatio

namespace {

// src: PC_PDB_2019 0x140ca0340
void UpdateHeartbeatSound(float afHealthRatio, BSSoundHandle& arHandle)
{
    if (!(afHealthRatio > 0.0f && !(afHealthRatio > fPlayerHealthHeartbeatSlow.uValue.f)) &&
        arHandle.IsPlaying()) {
        arHandle.FadeOutAndRelease(
            BSAudioUtil::ClampFadeTimeMS(static_cast<unsigned int>(iPlayerHealthHeartbeatFadeMS.uValue.i)));
    } else {
        BGSSoundDescriptorForm* sound = nullptr;
        if (afHealthRatio > fPlayerHealthHeartbeatFast.uValue.f &&
            !(afHealthRatio > fPlayerHealthHeartbeatSlow.uValue.f) &&
            (!(DAT_143787c48 > fPlayerHealthHeartbeatFast.uValue.f &&
               !(DAT_143787c48 > fPlayerHealthHeartbeatSlow.uValue.f)) || !arHandle.IsPlaying())) {
            sound = static_cast<BGSSoundDescriptorForm*>(
                BGSDefaultObjectManager::QInstance().objects[BGSDefaultObjectManager::kHeartbeatSlow]);
        } else if (afHealthRatio > 0.0f && !(afHealthRatio > fPlayerHealthHeartbeatFast.uValue.f) &&
                   (!(DAT_143787c48 > 0.0f && !(DAT_143787c48 > fPlayerHealthHeartbeatFast.uValue.f)) ||
                    !arHandle.IsPlaying())) {
            sound = static_cast<BGSSoundDescriptorForm*>(
                BGSDefaultObjectManager::QInstance().objects[BGSDefaultObjectManager::kHeartbeatFast]);
        }

        if (sound) {
            FUN_141ac8110(&arHandle);
            arHandle.Release(true);
            FUN_141ac9a70()->GetSoundHandle(arHandle, *sound, 0.0f, 0, nullptr);
            arHandle.bAssumeSuccess = true;
            arHandle.Play();
        }
    }

    DAT_143787c48 = afHealthRatio;
}

} // namespace
}   // namespace f4m_140ca0340

// @f4 0x140ca0490
namespace f4m_140ca0490 {
struct _140ca0490_BSString {
    uint8_t inlineBuf[0x80];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format_140ca0490(char* fmt, va_list args);
};

int _140ca0490_BSString::Format_140ca0490(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x80;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace f4m_140ca0490

// @f4 0x140ca07d0
namespace f4m_140ca07d0 {
// Default constructor of a query object: it initialises the two sub-objects,
// marks the index invalid and clears the four stored pointers and the trailing
// small fields.  src: reasoned name
struct QueryObject
{
    void* first;          // 0x00
    uint32_t count;       // 0x08
    unsigned char pad0c[4];
    uint32_t kind;        // 0x10
    unsigned char pad14[4];
    void* valueA;         // 0x18
    void* valueB;         // 0x20
    void* valueC;         // 0x28
    void* valueD;         // 0x30
    int32_t index;        // 0x38
    uint16_t flags;       // 0x3c
    uint8_t moreFlags;    // 0x3e
};

extern "C" void FUN_141b10fd0(QueryObject* self);
extern "C" void FUN_141b10d00(uint32_t* kind);

extern "C" void* FUN_140ca07d0(QueryObject* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->kind);
    self->index = -1;
    self->valueA = 0;
    self->valueB = 0;
    self->valueC = 0;
    self->valueD = 0;
    self->flags = 0;
    self->moreFlags = 0;
    return self;
}
}   // namespace f4m_140ca07d0

// @f4 0x140ca0820
namespace f4m_140ca0820 {
struct DialogueItem;
struct Object3;

struct DialogueItem
{
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
    uint8_t pad14[0x4];
    void* pInfo;
    void* pTopic;
    void* pQuest;
    void* pSpeaker;
    unsigned int CurrentResponse;
    unsigned char bEndResponse;
    unsigned char bCanSkip;
    unsigned char bSubtitle;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct StackObj70
{
    void* m0;
};

extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned char DAT_142c4a948[];
extern "C" uint8_t DAT_142c496c8;
void FUN_141b0f450(void*, void*);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void* FUN_141b0efd0(void*, int, int, int);
int FUN_141b10d80(void*, void*, int, int);
void* FUN_14061f100(void*);
void* FUN_140623100(void*, void*);
void* FUN_140ca1bf0(void*, void*, void*, void*, void*, void*);

void* FUN_140ca0820(DialogueItem* apThis, void* apQuest, void* apTopic, void* apInfo, void* apSpeaker)
{
    StackObj70 lResponseList;
    StackObj30 functor;
    FUN_141b10fd0(apThis);
    FUN_141b10d00(&apThis->size);
    apThis->CurrentResponse = 0xffffffff;
    apThis->pInfo = 0;
    apThis->pTopic = 0;
    apThis->pQuest = 0;
    apThis->pSpeaker = 0;
    apThis->bEndResponse = 0;
    apThis->bCanSkip = 0;
    apThis->bSubtitle = 0;
    if (apTopic != 0 && apInfo != 0 && apQuest != 0)
    {
        apThis->pInfo = apInfo;
        apThis->pTopic = apTopic;
        apThis->pSpeaker = apSpeaker;
        apThis->pQuest = apQuest;
        lResponseList.m0 = 0;
        FUN_140623100(apInfo, &lResponseList);
        Object3* cur = (Object3*)lResponseList.m0;
        if (lResponseList.m0 != 0)
        {
            do
            {
                if (DAT_1438cce00 != 2)
                {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                void* result5 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x40, 0, 0);
                void* value10;
                if (result5 != 0)
                {
                    value10 = FUN_140ca1bf0(result5, apThis->pTopic, apInfo, apSpeaker, cur, apQuest);
                }
                else
                {
                    value10 = 0;
                }
                functor.m0 = DAT_142c4a948;
                functor.m8 = apThis;
                auto t1 = apThis->capacity;
                int idx = FUN_141b10d80(&apThis->size, &functor, t1, 8);
                functor.m0 = &DAT_142c496c8;
                if (idx != -1)
                {
                    unsigned int pos = (unsigned int)idx;
                    void** slot = &((void**)apThis->data)[pos];
                    if (slot != 0)
                    {
                        *slot = value10;
                    }
                }
                cur = (Object3*)cur->m8;
            } while (cur != 0);
        }
        if (apThis->size != 0)
        {
            apThis->CurrentResponse = 0;
        }
        FUN_14061f100(&lResponseList);
    }
    return apThis;
}
}   // namespace f4m_140ca0820

// @f4 0x140ca09d0
namespace f4m_140ca09d0 {
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* p);

struct Array {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct Obj {
    Array arr;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    volatile int32_t f38;
    uint8_t f3c;
    uint8_t f3d;
    uint8_t f3e;

    Obj& assign(Obj& other);
};

static inline void swap32(uint32_t& a, uint32_t& b)
{
    uint32_t t = a;
    a = b;
    b = t;
}

static inline void swapPtr(void*& a, void*& b)
{
    void* t = a;
    a = b;
    b = t;
}

Obj& Obj::assign(Obj& other)
{
    FUN_141b10fd0(&arr.alloc);
    FUN_141b10d00(&arr.base);
    f18 = other.f18;
    f20 = other.f20;
    f28 = other.f28;
    f30 = other.f30;
    f38 = other.f38;
    f3c = other.f3c;
    f3d = other.f3d;
    f3e = other.f3e;

    swap32(arr.base.size, other.arr.base.size);
    swap32(arr.alloc.capacity, other.arr.alloc.capacity);
    swapPtr(arr.alloc.data, other.arr.alloc.data);

    other.f18 = 0;
    other.f20 = 0;
    other.f28 = 0;
    other.f3c = 0;
    other.f3d = 0;
    other.f3e = 0;
    other.f38 = -1;

    return *this;
}
}   // namespace f4m_140ca09d0

// @f4 0x140ca0a90
namespace f4m_140ca0a90 {
extern "C" void FUN_140ca1460(void* self, uint8_t flag);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);

struct Container_1405f8e40 {
    BSTArrayHeapAllocator allocator;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase base;
};

extern "C" void FUN_140ca0a90(Container_1405f8e40* self)
{
    FUN_140ca1460(self, 1);
    if (self->allocator.data != nullptr) {
        FUN_141b111f0(&self->allocator);
        self->unk10 = 0;
    }
    FUN_141b10fc0(&self->unk10);
    FUN_141b11250(self);
}
}   // namespace f4m_140ca0a90

// @f4 0x140ca0ae0
namespace f4m_140ca0ae0 {
struct Record_140ca0ae0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t unk3d;
    uint8_t unk3e;
};

template <class T>
static inline void Swap_140ca0ae0(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

Record_140ca0ae0* FUN_140ca0ae0(Record_140ca0ae0* self, Record_140ca0ae0* other)
{
    Swap_140ca0ae0(other->unk10, self->unk10);
    Swap_140ca0ae0(other->unk08, self->unk08);
    Swap_140ca0ae0(other->unk00, self->unk00);
    Swap_140ca0ae0(other->unk18, self->unk18);
    Swap_140ca0ae0(other->unk20, self->unk20);
    Swap_140ca0ae0(other->unk28, self->unk28);
    Swap_140ca0ae0(other->unk30, self->unk30);
    Swap_140ca0ae0(other->unk38, self->unk38);
    Swap_140ca0ae0(other->unk3c, self->unk3c);
    Swap_140ca0ae0(other->unk3d, self->unk3d);
    Swap_140ca0ae0(other->unk3e, self->unk3e);
    return self;
}
}   // namespace f4m_140ca0ae0

// @f4 0x140ca0ba0
namespace f4m_140ca0ba0 {
struct Iter {
    void** data; char pad[8]; unsigned int count; char pad2[0x24]; unsigned int index;
    bool FUN_140ca0ba0();
};
bool Iter::FUN_140ca0ba0() {
    index = 0;
    return count != 0 && *data != 0;
}
}   // namespace f4m_140ca0ba0

// @f4 0x140ca0bd0
namespace f4m_140ca0bd0 {
// name: cursor advance

// src: reasoned name (advances a cursor field while it is below a count field, returning whether it did)
bool TryAdvanceIndex_140ca0bd0(void* self)
{
    uint32_t index = *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x38);
    uint32_t count = *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x10);
    bool advanced = index < count;
    if (advanced) {
        uint32_t next = index + 1;
        *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x38) = next;
        advanced = next < count;
    }
    return advanced;
}
}   // namespace f4m_140ca0bd0

// @f4 0x140ca0c00
namespace f4m_140ca0c00 {
// Reasoned: whether the cursor (0x38) is before the last item (size at 0x10).
struct FUN_140ca0c00_List
{
    bool FUN_140ca0c00() const;

    uint8_t  unk00[0x10];
    uint32_t size;   // 0x10
    uint8_t  unk14[0x24];
    uint32_t cursor; // 0x38
};

bool FUN_140ca0c00_List::FUN_140ca0c00() const
{
    if (size && cursor < size - 1)
        return true;
    return false;
}
}   // namespace f4m_140ca0c00

// @f4 0x140ca0c20
namespace f4m_140ca0c20 {
// Reasoned: a list with a cursor (data at 0x00, size at 0x10, cursor at 0x38).
struct FUN_140ca0c20_List
{
    void* FUN_140ca0c20() const;

    void**   data;   // 0x00
    uint64_t unk08;
    uint32_t size;   // 0x10
    uint8_t  unk14[0x24];
    uint32_t cursor; // 0x38
};

// The item at the cursor, or NULL past the end.
void* FUN_140ca0c20_List::FUN_140ca0c20() const
{
    if (cursor < size)
        return data[cursor];
    return NULL;
}
}   // namespace f4m_140ca0c20

// @f4 0x140ca0c40
namespace f4m_140ca0c40 {
struct Form
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    uint32_t flags;
};

struct Object
{
    void *field00;
    void *field08;
    void *field10;
    void *target;
    void *field20;
    void *field28;
    Form *form;
};

extern uint32_t DAT_1438cce04;
void FUN_14000a8a0(uint32_t *id, Form *form);
void FUN_140623250(void *target, uint32_t action, uint32_t *id, bool enabled);

void FUN_140ca0c40(Object *object, uint32_t action, bool enabled)
{
    if (object->target) {
        Form *form = object->form;
        uint32_t id;
        if (form && !(form->flags & 0x3ff))
            id = DAT_1438cce04;
        else
            FUN_14000a8a0(&id, form);
        FUN_140623250(object->target, action, &id, enabled);
    }
}
}   // namespace f4m_140ca0c40

// @f4 0x140ca0cc0
namespace f4m_140ca0cc0 {
struct Ref_140ca0cc0
{
    uint8_t pad00[0x28];
    uint32_t refCount;      // 0x28
};

struct Target_140ca0cc0;

extern uint32_t DAT_1438cce04;

void FUN_14000a8a0(uint32_t* out, Ref_140ca0cc0* ref) throw();
void FUN_1406234f0(Target_140ca0cc0* target, uint32_t* handle) throw();

struct Owner_140ca0cc0
{
    uint8_t pad00[0x18];
    Target_140ca0cc0* target;   // 0x18
    uint8_t pad20[0x10];
    Ref_140ca0cc0* ref;         // 0x30

    void FUN_140ca0cc0();
};

void Owner_140ca0cc0::FUN_140ca0cc0()
{
    if (target)
    {
        uint32_t handle;
        if (ref && (ref->refCount & 0x3ff) == 0)
            handle = DAT_1438cce04;
        else
            FUN_14000a8a0(&handle, ref);
        FUN_1406234f0(target, &handle);
    }
}
}   // namespace f4m_140ca0cc0

// @f4 0x140ca0d30
namespace f4m_140ca0d30 {
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
    uint8_t unknown014[0x24];
    uint32_t found;
};

void FUN_140ca0d30(SearchArray* array, void* target)
{
    if (target != 0)
    {
        uint32_t count = array->count;
        int index = -1;
        uint32_t i = 0;
        for (; i < count && index == -1; ++i)
        {
            if (array->entries[i] == target)
                index = i;
        }
        if (index != -1)
            array->found = index;
    }
    else
    {
        array->found = 0xffffffff;
    }
}
}   // namespace f4m_140ca0d30

// @f4 0x140ca0d90
namespace f4m_140ca0d90 {
struct PointerArray {
    void** data;
    void* reserved;
    unsigned size;
};

int FUN_140ca0d90(PointerArray* self, void* target) {
    int found = -1;
    for (unsigned i = 0; i < self->size; i++) {
        if (found != -1)
            break;
        if (self->data[i] == target)
            found = i;
    }
    return found == -1 ? 0 : found;
}
}   // namespace f4m_140ca0d90

// @f4 0x140ca0e00
namespace f4m_140ca0e00 {
struct TargetStruct
{
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[0x20];
    uint32_t unk34;
    uint32_t unk38;
};

extern "C" bool FUN_140ca0e00(TargetStruct* self)
{
    uint32_t val = self->unk10;
    if (val != 0)
    {
        if (self->unk38 == (val - 1))
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140ca0e00

// @f4 0x140ca0e20
namespace f4m_140ca0e20 {
// src: reasoned name — the only caller uses this object to decide whether an
// idle/teleport step may run; the layout is its own (non-shared) state block.
struct PredicateState
{
    void** m_ppOwner;          // 0x00
    uint8_t m_auGap08[8];      // 0x08
    uint32_t m_uiFlags10;      // 0x10
    uint8_t m_auGap14[0x24];   // 0x14
    uint32_t m_uiFlags38;      // 0x38
};

bool FUN_140ca0e20(PredicateState* self)
{
    return self->m_uiFlags10 != 0
        && self->m_uiFlags38 == 0
        && *self->m_ppOwner != 0;
}
}   // namespace f4m_140ca0e20

// @f4 0x140ca0e50
namespace f4m_140ca0e50 {
// Does nothing (an empty override or callback).
void FUN_140ca0e50()
{
}
}   // namespace f4m_140ca0e50

// @f4 0x140ca0e60
namespace f4m_140ca0e60 {
class TESTopicInfo : public TESForm
{
};

class TESTopic : public TESForm
{
};

class TESQuest : public TESForm
{
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (DialogueResponse)
class DialogueResponse
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (DialogueItem)
class DialogueItem
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    BSTArray<DialogueResponse*> lResponses;     // 00
    TESTopicInfo* pInfo;                        // 18
    TESTopic* pTopic;                           // 20
    TESQuest* pQuest;                           // 28
    TESObjectREFR* pSpeaker;                    // 30
    uint32_t CurrentResponse;                   // 38
    bool bEndResponse;                          // 3c
    bool bCanSkip;                              // 3d
    bool bSubtitle;                             // 3e
};

// src: PC_PDB_2019 0x140ca0e60
void DialogueItem::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    const BSTArray<DialogueResponse*>* responses = &lResponses;
    const uint32_t count = responses ? lResponses.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        (*responses)[i]->SaveGame(apSaveGameBuffer);
    int16_t scurrentResponse = CurrentResponse < lResponses.size ? (int16_t)CurrentResponse : -1;
    apSaveGameBuffer->Write(scurrentResponse);
    apSaveGameBuffer->SaveFormID(pInfo, 0);
    apSaveGameBuffer->SaveFormID(pTopic, 0);
    apSaveGameBuffer->SaveFormID(pQuest, 0);
    apSaveGameBuffer->SaveFormID(pSpeaker, 0);
    apSaveGameBuffer->Write(bEndResponse);
}
}   // namespace f4m_140ca0e60

// @f4 0x140ca0f70
namespace f4m_140ca0f70 {
// src: PC_PDB_2019
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);
};

extern MemoryManager DAT_1438cc980;     // the memory manager singleton
extern uint32_t DAT_1438cce00;          // its initialization fence (2 = ready)

// src: reasoned name (the singleton accessor, inlined)
struct MemoryManagerAccess : MemoryManager
{
    static __forceinline MemoryManager& Get()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

// src: PC_PDB_2019
class TESTopicInfo : public TESForm
{
};

// src: PC_PDB_2019
class TESTopic : public TESForm
{
};

// src: PC_PDB_2019
class TESQuest : public TESForm
{
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class DialogueResponse
{
public:
    DialogueResponse* FUN_140ca1ba0();      // DialogueResponse::DialogueResponse (out of line)
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x40];
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
    bool SetSize(uint32_t auiSize);
};

// src: PC_PDB_2019
class DialogueItem
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSTArray<DialogueResponse*, BSTArrayHeapAllocator> lResponses;  // 00
    TESTopicInfo* pInfo;                // 18
    TESTopic* pTopic;                   // 20
    TESQuest* pQuest;                   // 28
    TESObjectREFR* pSpeaker;            // 30
    uint32_t CurrentResponse;           // 38
    bool bEndResponse;                  // 3c
    bool bCanSkip;                      // 3d
    bool bSubtitle;                     // 3e
};

// src: PC_PDB_2019 0x140ca0f70
void DialogueItem::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    lResponses.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        DialogueResponse*& rpResponse = lResponses[i];
        void* pMemory = MemoryManagerAccess::Get().Allocate(sizeof(DialogueResponse), 0, false);
        DialogueResponse* pResponse = pMemory ? static_cast<DialogueResponse*>(pMemory)->FUN_140ca1ba0() : 0;
        rpResponse = pResponse;
        pResponse->LoadGame(apLoadGameBuffer);
    }
    int16_t scurrentResponse = -1;
    apLoadGameBuffer->LoadDataEndian(&scurrentResponse, sizeof(scurrentResponse), sizeof(scurrentResponse));
    CurrentResponse = (scurrentResponse != -1 && scurrentResponse < (int16_t)lResponses.size) ? scurrentResponse : (uint32_t)-1;
    uint32_t uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pInfo = dynamic_cast<TESTopicInfo*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pTopic = dynamic_cast<TESTopic*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pQuest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pSpeaker = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uiFormID));
    apLoadGameBuffer->LoadDataEndian(&bEndResponse, sizeof(bool), sizeof(bool));
}
}   // namespace f4m_140ca0f70
