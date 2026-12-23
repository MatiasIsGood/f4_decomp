// src/f4staging/f4blk_141af0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"

// @f4 0x141af1140
namespace f4m_141af1140 {
extern char DAT_145b0d698;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141af1140() const;
};

const void* BGSProcedureRangeExecState::FUN_141af1140() const
{
    return &DAT_145b0d698;
}
}   // namespace f4m_141af1140

// @f4 0x141af1150
namespace f4m_141af1150 {
extern char DAT_145b0d698;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141af1150() const;
};

const void* BGSProcedureRangeExecState::FUN_141af1150() const
{
    return &DAT_145b0d698;
}
}   // namespace f4m_141af1150

// @f4 0x141af1270
namespace f4m_141af1270 {
extern char DAT_145b0d6b0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141af1270() const;
};

const void* BGSProcedureRangeExecState::FUN_141af1270() const
{
    return &DAT_145b0d6b0;
}
}   // namespace f4m_141af1270

// @f4 0x141af1280
namespace f4m_141af1280 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
};
extern void* DAT_142e09978[];
void FUN_141aee4b0(Object* apThis);

Object* FUN_141af1280(Object* apThis)
{
	FUN_141aee4b0(apThis);
	apThis->pVtable = DAT_142e09978;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_141af1280

// @f4 0x141af12c0
namespace f4m_141af12c0 {
extern "C" void* DAT_142e09978;
extern "C" void FUN_141afc4f0();
extern "C" void FUN_141aee3d0(void* self);

struct BSXAudio2Audio_141af12c0 {
    void* vtable;
    void* unk08;
};

extern "C" void FUN_141af12c0(BSXAudio2Audio_141af12c0* self)
{
    self->vtable = &DAT_142e09978;
    void* p = self->unk08;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vt[0])(p, 1);
    }
    self->unk08 = nullptr;
    FUN_141afc4f0();
    FUN_141aee3d0(self);
}
}   // namespace f4m_141af12c0

// @f4 0x141af1310
namespace f4m_141af1310 {
struct IXAudio2MasteringVoice;

class MasteringDevice {
public:
    IXAudio2MasteringVoice* GetVoice() const {
        return *reinterpret_cast<IXAudio2MasteringVoice* const*>(reinterpret_cast<const char*>(this) + 0x10);
    }
};

extern "C" MasteringDevice* DAT_145b0d6c0;
extern "C" MasteringDevice* DAT_145b0d6c8;

class BSXAudio2Audio {
public:
    IXAudio2MasteringVoice* QMasteringVoice(bool useAlternate) const;
};

// src: PC_PDB_2019 0x141af1310
IXAudio2MasteringVoice* BSXAudio2Audio::QMasteringVoice(bool useAlternate) const {
    MasteringDevice* const& selected = useAlternate && DAT_145b0d6c8 ? DAT_145b0d6c8 : DAT_145b0d6c0;
    return selected->GetVoice();
}
}   // namespace f4m_141af1310

// @f4 0x141af1340
namespace f4m_141af1340 {
// src: reasoned; the global audio object at 0x145b0d6c0 (pointer at +8, channel mask at +0x128)
struct Audio_145b0d6c0 {
    void* unk000;
    void* device;               // 008
    char unk010[0x118];
    unsigned int channelMask;   // 128
};

extern Audio_145b0d6c0* DAT_145b0d6c0;

// src: reasoned; the global audio object channel mask. Name unknown.
unsigned int FUN_141af1340()
{
    return DAT_145b0d6c0->channelMask;
}
}   // namespace f4m_141af1340

// @f4 0x141af1360
namespace f4m_141af1360 {
// src: reasoned; the global audio object at 0x145b0d6c0 (pointer at +8, channel mask at +0x128)
struct Audio_145b0d6c0 {
    void* unk000;
    void* device;               // 008
    char unk010[0x118];
    unsigned int channelMask;   // 128
};

extern Audio_145b0d6c0* DAT_145b0d6c0;

// src: reasoned; the global audio object device pointer, or null without one. Name unknown.
void* FUN_141af1360()
{
    Audio_145b0d6c0* audio = DAT_145b0d6c0;
    return audio ? audio->device : 0;
}
}   // namespace f4m_141af1360

// @f4 0x141af1380
namespace f4m_141af1380 {
struct Manager_141af1380;
extern Manager_141af1380* DAT_145b0d6c0; // default manager
extern Manager_141af1380* DAT_145b0d6c8; // alternate manager

void FUN_141af35f0(Manager_141af1380* manager, void* a, void* b, void* c, bool d, bool e);

struct Object_141af1380
{
    void FUN_141af1380(void* a, void* b, void* c, bool d, bool e, bool useAlternate);
};

// Forwards to the alternate manager when asked and present, otherwise to the default one.
void Object_141af1380::FUN_141af1380(void* a, void* b, void* c, bool d, bool e, bool useAlternate)
{
    Manager_141af1380** manager = useAlternate && DAT_145b0d6c8 ? &DAT_145b0d6c8 : &DAT_145b0d6c0;
    FUN_141af35f0(*manager, a, b, c, d, e);
}
}   // namespace f4m_141af1380

// @f4 0x141af1420
namespace f4m_141af1420 {
extern void* DAT_145b0d6c0;
extern void* DAT_145b0d6c8;

void FUN_141af3ed0(void* object, uint64_t source, uint64_t count, uint64_t index, uint8_t value);

void FUN_141af1420(void* object, uint64_t source, uint64_t count, uint64_t index, uint8_t value, uint64_t data, uint8_t flag)
{
    void** target;
    if (flag != 0 && DAT_145b0d6c8 != 0)
        target = &DAT_145b0d6c8;
    else
        target = &DAT_145b0d6c0;
    FUN_141af3ed0(*target, source, count, index, value);
}
}   // namespace f4m_141af1420

// @f4 0x141af1460
namespace f4m_141af1460 {
extern void* DAT_145b0d6c8;
extern void* DAT_145b0d6c0;

void FUN_141af4ad0(void* target, void* a, void* b, void* c, uint8_t flag);

void FUN_141af1460(void* unused, void* a, void* b, void* c, uint8_t flag, bool useOverride)
{
    void** slot;
    if (useOverride && DAT_145b0d6c8)
        slot = &DAT_145b0d6c8;
    else
        slot = &DAT_145b0d6c0;
    FUN_141af4ad0(*slot, a, b, c, flag);
}
}   // namespace f4m_141af1460

// @f4 0x141af14a0
namespace f4m_141af14a0 {
extern void* DAT_145b0d6c0;
extern void* DAT_145b0d6c8;
void* FUN_141af4990(void* a, void* b, void* c, void* d);

void* FUN_141af14a0(void* a, void* b, void* c, void* d, void* e, bool flag)
{
    void** slot;
    if (flag && DAT_145b0d6c8 != 0)
        slot = &DAT_145b0d6c8;
    else
        slot = &DAT_145b0d6c0;
    return FUN_141af4990(*slot, b, c, d);
}
}   // namespace f4m_141af14a0

// @f4 0x141af1820
namespace f4m_141af1820 {
struct EffectDispatcher;
struct TimedEffect;
struct EffectManager;

extern EffectDispatcher* DAT_145b0d6c0;
extern EffectDispatcher* DAT_145b0d6c8;

void FUN_141af3040(EffectDispatcher* dispatcher, uint8_t channel, const TimedEffect* effect, uint64_t duration);

void FUN_141af1820(EffectManager*, uint8_t channel, const TimedEffect* effect, uint64_t duration)
{
    if (DAT_145b0d6c0)
        FUN_141af3040(DAT_145b0d6c0, channel, effect, duration);

    if (DAT_145b0d6c8)
        FUN_141af3040(DAT_145b0d6c0, channel, effect, duration);
}
}   // namespace f4m_141af1820

// @f4 0x141af1d20
namespace f4m_141af1d20 {
// BSSpinLock::Lock
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();

// Holds a BSSpinLock for the lifetime of the scope (BSSpinLock::Unlock inlined in the destructor).
struct SpinLockGuard141af1d20 {
    explicit SpinLockGuard141af1d20(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, NULL); }
    ~SpinLockGuard141af1d20()
    {
        uint32_t previous = lock->lockCount;
        uint32_t count = previous - 1;
        if (count == 0)
        {
            lock->owningThread = count;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, count, previous);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    BSSpinLock* lock;
};

// A sound entry: the sound and its data (the name lives at data + 0x34).
struct SoundEntry141af1d20 {
    char* data;
    void* sound;
};

// BSTSmallArray<SoundEntry, 8>.
struct SoundArray141af1d20 {
    uint32_t capacity;   // 00 (top bit: inline storage)
    char pad04[4];
    union {
        SoundEntry141af1d20* heap;           // 08
        SoundEntry141af1d20 local[8];
    };
    uint32_t size;       // 88

    SoundEntry141af1d20* Items() { return (capacity >> 31) ? local : heap; }
};

extern BSSpinLock DAT_145b0d6b8;
extern SoundArray141af1d20 DAT_143842870;
// The empty name.
extern const char* DAT_1438423e8;

struct SoundName141af1d20 {
    explicit SoundName141af1d20(const char* text) : text(text) {}
    const char* text;
};

// Stand-in for BSXAudio2Audio.
struct Audio141af1d20 {
    SoundName141af1d20 FUN_141af1d20(uint32_t id);
};

// src: RTTI - BSXAudio2Audio, virtual function slot 11: the name of sound `id` (empty when unknown).
SoundName141af1d20 Audio141af1d20::FUN_141af1d20(uint32_t id)
{
    SpinLockGuard141af1d20 guard(&DAT_145b0d6b8);
    if (id < DAT_143842870.size && DAT_143842870.Items()[id].data != NULL && DAT_143842870.Items()[id].sound != NULL)
    {
        return SoundName141af1d20(DAT_143842870.Items()[id].data + 0x34);
    }
    return SoundName141af1d20(DAT_1438423e8);
}
}   // namespace f4m_141af1d20

// @f4 0x141af1e20
namespace f4m_141af1e20 {
// src: reasoned; the global audio object at 0x145b0d6c0 (pointer at +8, channel mask at +0x128)
struct Audio_145b0d6c0 {
    void* unk000;
    void* device;               // 008
    char unk010[0x118];
    unsigned int channelMask;   // 128
};

extern Audio_145b0d6c0* DAT_145b0d6c0;

extern "C" __declspec(dllimport) long __stdcall X3DAudioInitialize(unsigned int speakerChannelMask, float speedOfSound, unsigned char* instance);

// src: reasoned layout: the X3DAudio instance handle at +0x18
struct Listener_141af1e20 {
    char unk00[0x18];
    unsigned char handle[20];  // 18
};

// src: XAudio2 import (X3DAudioInitialize); initializes the 3D audio handle for the global channel mask. Name unknown.
long FUN_141af1e20(Listener_141af1e20* listener, float speedOfSound)
{
    return X3DAudioInitialize(DAT_145b0d6c0->channelMask, speedOfSound, listener->handle);
}
}   // namespace f4m_141af1e20

// @f4 0x141af1e40
namespace f4m_141af1e40 {
// src: reasoned; the global audio object at 0x145b0d6c0 (pointer at +8, channel mask at +0x128)
struct Audio_145b0d6c0 {
    void* unk000;
    void* device;               // 008
    char unk010[0x118];
    unsigned int channelMask;   // 128
};

extern Audio_145b0d6c0* DAT_145b0d6c0;

void FUN_141af3840(Audio_145b0d6c0* audio);

// src: reasoned; FUN_141af3840 on the global audio object when there is one. Name unknown.
void FUN_141af1e40()
{
    Audio_145b0d6c0* audio = DAT_145b0d6c0;
    if (audio) {
        FUN_141af3840(audio);
    }
}
}   // namespace f4m_141af1e40

// @f4 0x141af1f90
namespace f4m_141af1f90 {
class Object_145b0d6a0 {
public:
    virtual void DeletingDestructor(unsigned int flags);
};

extern Object_145b0d6a0* DAT_145b0d6a0;

void FUN_141af5ab0();

// src: reasoned; FUN_141af5ab0, then deletes the global object and clears it. Name unknown.
void FUN_141af1f90()
{
    FUN_141af5ab0();
    if (DAT_145b0d6a0) {
        DAT_145b0d6a0->DeletingDestructor(1);
    }
    DAT_145b0d6a0 = 0;
}
}   // namespace f4m_141af1f90

// @f4 0x141af1fe0
namespace f4m_141af1fe0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*) throw();

struct AudioEngine_141af1fe0
{
    char pad000[0x131];
    bool ready;     // 0x131
    char pad132[6];

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
};

AudioEngine_141af1fe0* FUN_141af2610(void* self, int arg) throw();
void FUN_141af2d80(AudioEngine_141af1fe0*, unsigned) throw();

extern AudioEngine_141af1fe0* DAT_145b0d6c0;
extern AudioEngine_141af1fe0* DAT_145b0d6c8;

static void Reset(AudioEngine_141af1fe0*& slot, AudioEngine_141af1fe0* value) throw()
{
    if (value != slot)
    {
        AudioEngine_141af1fe0* old = slot;
        slot = value;
        if (old)
            FUN_141af2d80(old, 1);
    }
}

bool FUN_141af1fe0() throw()
{
    void* memory = AudioEngine_141af1fe0::operator new(0x138);
    AudioEngine_141af1fe0* created = memory ? FUN_141af2610(memory, 0) : 0;
    Reset(DAT_145b0d6c0, created);
    return DAT_145b0d6c0 && DAT_145b0d6c0->ready && (!DAT_145b0d6c8 || DAT_145b0d6c8->ready);
}
}   // namespace f4m_141af1fe0
