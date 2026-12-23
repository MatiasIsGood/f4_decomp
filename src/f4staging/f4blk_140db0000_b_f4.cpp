// src/f4staging/f4blk_140db0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140dbb0d0
namespace f4m_140dbb0d0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void* allocation, bool aligned);
};

class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

class BipedAnim {
public:
    ~BipedAnim();
    void RemoveBipedTorch(BGSEquipIndex index);
    void AddRef() { _InterlockedIncrement(&refCount); }
    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~BipedAnim();
            MemoryManager::GetSingleton().Deallocate(this, false);
        }
    }

private:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}
    ~BSTSmartPointer()
    {
        if (object)
            object->Release();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* replacement = other.object;
        if (replacement != object) {
            T* previous = object;
            object = replacement;
            if (object)
                object->AddRef();
            if (previous)
                previous->Release();
        }
        return *this;
    }
    T* operator->() const { return object; }
    operator bool() const { return object != 0; }

private:
    T* object;
};

class NiAVObject;
class TESBoundObject {};
class TESObjectLIGH : public TESBoundObject {};
class Actor;

enum ACTOR_SOUND_HANDLE { TorchLoop = 1 };
class AIProcess {
public:
    void StopSoundHandle(ACTOR_SOUND_HANDLE handle);
    void PlayTorchUnequip(Actor& actor, TESBoundObject* torch);
};

class TESObjectREFR {
public:
    virtual NiAVObject* Get3D() const;
    class TESAudioAcousticSpaceAutoLocker {
    public:
        TESAudioAcousticSpaceAutoLocker();
        ~TESAudioAcousticSpaceAutoLocker();
    };
};

extern "C" void FUN_1404011c0(TESObjectREFR::TESAudioAcousticSpaceAutoLocker* locker);
inline TESObjectREFR::TESAudioAcousticSpaceAutoLocker::TESAudioAcousticSpaceAutoLocker()
{
    FUN_1404011c0(this);
}

class Actor {
public:
    void InitLightingPropertyPtr(NiAVObject* object);
    TESObjectLIGH* GetCurrentTorch(BGSEquipIndex index) const;

protected:
    void RemoveTorch(BGSEquipIndex index);

private:
    typedef BSTSmartPointer<BipedAnim> BipedPointer;
    const BipedPointer& GetBiped(bool firstPerson) const { return vtable->getBiped(this, firstPerson); }
    const BipedPointer& GetBiped() const { return vtable->getCurrentBiped(this); }
    NiAVObject* Get3D() const { return reinterpret_cast<const TESObjectREFR*>(this)->TESObjectREFR::Get3D(); }

    struct VirtualFunctions {
        void* precedingMethods[161];
        const BipedPointer& (*getBiped)(const Actor*, bool);
        const BipedPointer& (*getCurrentBiped)(const Actor*);
    };
    const VirtualFunctions* vtable;
    unsigned char actorData[0x2f8];
    AIProcess* process;
};

extern "C" Actor* DAT_1459d6fd0;

// src: PC_PDB_2019 0x140dbb0d0
void Actor::RemoveTorch(BGSEquipIndex index)
{
    if (!Get3D())
        return;

    BipedPointer biped;
    TESObjectREFR::TESAudioAcousticSpaceAutoLocker acousticSpaceLock;
    if (this == DAT_1459d6fd0) {
        biped = GetBiped(true);
        if (biped)
            biped->RemoveBipedTorch(index);
        biped = GetBiped(false);
    } else {
        biped = GetBiped();
    }
    if (biped)
        biped->RemoveBipedTorch(index);

    AIProcess* actorProcess = process;
    if (actorProcess) {
        actorProcess->StopSoundHandle(TorchLoop);
        InitLightingPropertyPtr(Get3D());
        TESObjectLIGH* torch = GetCurrentTorch(index);
        if (torch)
            actorProcess->PlayTorchUnequip(*this, torch);
    }
}
}   // namespace f4m_140dbb0d0

// @f4 0x140dbb400
namespace f4m_140dbb400 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Config{char fields[0x1a0];unsigned flags;bool HasFlag()const{return(flags>>7)&1;}};struct Provider{char fields[0x1b8];Config* config;};
struct Created_FUN_14161b790 {virtual void Destroy(unsigned);long count;char fields[0x3c4];Created_FUN_14161b790(void*,bool);static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,16,true);}};
struct Owner{char fields[0x98];Provider* provider;char rest[0x330];Config* config;bool FUN_140dbb400(Created_FUN_14161b790**);};
bool Owner::FUN_140dbb400(Created_FUN_14161b790** output){if(provider)config=provider->config;Created_FUN_14161b790* result=new Created_FUN_14161b790((char*)this-0x48,!config->HasFlag());Created_FUN_14161b790* old=*output;if(result!=old){if(result)_InterlockedIncrement(&result->count);*output=result;if(old&&!_InterlockedDecrement(&old->count))old->Destroy(1);}return *output!=0;}
}   // namespace f4m_140dbb400

// @f4 0x140dbb9d0
namespace f4m_140dbb9d0 {
// FUN_140dbb9d0: Actor, virtual slot 11 of its animation graph holder base (src: RTTI).
// Fills the list of animation graph data channels the actor feeds to its behaviour graphs.

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();
    void* data;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

// Channel names kept as globals.
extern BSFixedString DAT_1458d51f8;
extern BSFixedString DAT_1458d51d0;
extern BSFixedString DAT_1458d51d8;
extern BSFixedString DAT_1458d50c0;
extern BSFixedString DAT_1458d50c8;
extern BSFixedString DAT_1458d5370;

extern "C" const char DAT_142d40af8[];  // "Pitch"
extern "C" const char DAT_142d40b20[];  // "Roll"
extern "C" const char DAT_142d40b68[];  // "PitchDelta"
extern "C" const char DAT_142d40bd8[];  // "iWantBlock"
extern "C" const char DAT_142d40c08[];  // "TimeDelta"
extern "C" const char DAT_142d40c38[];  // "bCCSupport"
extern "C" const char DAT_142d40c68[];  // "fCCNormDotUp"
extern "C" const char DAT_142d40c98[];  // "bCCOnStairs"
extern "C" const char DAT_142c5e978[];  // "TurnDeltaSmoothed"
extern "C" const char DAT_142c5e9d0[];  // "SpeedSmoothed"

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    BSAnimationGraphChannel(const BSFixedString& channelName) : name(channelName) { value.u = 0; }
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(bool update) = 0;

    BSFixedString name;
    union {
        float f;
        int32_t i;
        uint32_t u;
    } value;
};

class Actor;

// Per-channel state blocks with out-of-line constructors.
struct DirectionState_FUN_140f62d00 { DirectionState_FUN_140f62d00() throw(); void* unk00; };
struct SpeedState_FUN_140f627d0 { SpeedState_FUN_140f627d0() throw(); void* unk00; };
struct TurnDeltaState_FUN_140f62b30 { TurnDeltaState_FUN_140f62b30() throw(); void* unk00; };
struct DirectionDegreesState_FUN_140f62fa0 { DirectionDegreesState_FUN_140f62fa0() throw(); void* unk00; };

class TurnDeltaSmoothedBase_FUN_140f638a0 {
public:
    TurnDeltaSmoothedBase_FUN_140f638a0() throw();
    virtual void SmoothValue();
    uint8_t unk08[0x18];
};
class SpeedSmoothedBase_FUN_140f636d0 {
public:
    SpeedSmoothedBase_FUN_140f636d0() throw();
    virtual void SmoothValue();
    uint8_t unk08[0x20];
};

template <class O, class T> class ActorDirectionChannel { DirectionState_FUN_140f62d00 state; };
template <class O, class T> class ActorSpeedChannel { SpeedState_FUN_140f627d0 state; };
template <class O, class T> class ActorTurnDeltaChannel { TurnDeltaState_FUN_140f62b30 state; };
template <class O, class T> class ActorDirectionDegreesChannel { DirectionDegreesState_FUN_140f62fa0 state; };
template <class O, class T> class ActorPitchChannel {};
template <class O, class T> class ActorRollChannel {};
template <class O, class T> class ActorPitchDeltaChannel {};
template <class O, class T> class ActorWeaponSpeedChannel {};
template <class O, class T> class ActorLeftWeaponSpeedChannel {};
template <class O, class T> class ActorWantBlockChannel {};
template <class O, class T> class ActorTimeDeltaChannel {};
template <class O, class T> class ActorCCSuportChannel {};
template <class O, class T> class ActorCCNormDotUpChannel {};
template <class O, class T> class ActorCCOnStairsChannel {};
template <class O, class T> class ActorTurnDeltaSmoothedChannel : public TurnDeltaSmoothedBase_FUN_140f638a0 {};
template <class O, class T> class ActorSpeedSmoothedChannel : public SpeedSmoothedBase_FUN_140f636d0 {};

template <class O, class T, template <class, class> class Impl>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel, public Impl<O, T> {
public:
    BSTAnimationGraphDataChannel(const BSFixedString& channelName, O* source, const T& initial)
        : BSAnimationGraphChannel(channelName) {
        Store(initial);
        owner = source;
    }
    void Store(float v) { value.f = v; }
    void Store(int32_t v) { value.i = v; }
    void Store(bool v) { value.u = v; }
    virtual void PollChannelUpdateImpl(bool update);

    O* owner;
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize) throw();

struct ChannelArray {
    void Reserve(uint32_t count) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        FUN_141b10f40(&base, functor, allocator.capacity, count, 8);
    }
    void PushBack(BSAnimationGraphChannel* channel) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, 8);
        if (index != (uint32_t)-1) {
            BSAnimationGraphChannel** slot = static_cast<BSAnimationGraphChannel**>(allocator.data) + index;
            if (slot) {
                *slot = channel;
                if (channel)
                    _InterlockedIncrement((long*)&channel->refCount);
            }
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class TESObjectREFR_Head {
public:
    virtual ~TESObjectREFR_Head();
    uint8_t unk08[0x40];
};

class IAnimationGraphManagerHolder {
public:
    virtual bool FUN_140dbb9d0(ChannelArray& channels) = 0;
};

class Actor : public TESObjectREFR_Head, public IAnimationGraphManagerHolder {
public:
    virtual bool FUN_140dbb9d0(ChannelArray& channels);
};

// The left-hand weapon speed channel sets its owner before its starting value.
template <>
inline BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>::BSTAnimationGraphDataChannel(const BSFixedString& channelName, Actor* source, const float& initial)
    : BSAnimationGraphChannel(channelName) {
    owner = source;
    Store(initial);
}

bool Actor::FUN_140dbb9d0(ChannelArray& channels) {
    channels.Reserve(0x20);
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorDirectionChannel>(DAT_1458d51f8, this, 0.0f));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorSpeedChannel>(DAT_1458d51d0, this, 0.0f));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorPitchChannel>(BSFixedString(DAT_142d40af8), this, 0.0f));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorRollChannel>(BSFixedString(DAT_142d40b20), this, 0.0f));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorTurnDeltaChannel>(DAT_1458d51d8, this, 0.0f));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorPitchDeltaChannel>(BSFixedString(DAT_142d40b68), this, 0.0f));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorWeaponSpeedChannel>(DAT_1458d50c0, this, 1.0f));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>(DAT_1458d50c8, this, 1.0f));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, int32_t, ActorWantBlockChannel>(BSFixedString(DAT_142d40bd8), this, 0));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorTimeDeltaChannel>(BSFixedString(DAT_142d40c08), this, 0.0f));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, bool, ActorCCSuportChannel>(BSFixedString(DAT_142d40c38), this, true));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorCCNormDotUpChannel>(BSFixedString(DAT_142d40c68), this, 1.0f));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, bool, ActorCCOnStairsChannel>(BSFixedString(DAT_142d40c98), this, false));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorTurnDeltaSmoothedChannel>(BSFixedString(DAT_142c5e978), this, 0.0f));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorSpeedSmoothedChannel>(BSFixedString(DAT_142c5e9d0), this, 0.0f));
    channels.PushBack(new BSTAnimationGraphDataChannel<Actor, float, ActorDirectionDegreesChannel>(DAT_1458d5370, this, 0.0f));
    return true;
}
}   // namespace f4m_140dbb9d0
