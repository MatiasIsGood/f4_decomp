// src/f4staging/f4blk_141af0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include <xaudio2.h>
#include <xaudio2fx.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x141af2140
namespace f4m_141af2140 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<Size>: local storage while bit 31 of the first word is set)
template <unsigned int Size>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiFlags & 0x80000000) ? static_cast<void*>(cLocal) : pHeap; }

    unsigned int uiFlags;    // 0x00
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[Size];
    };                       // 0x08
};

// src: modding community (BSTArray over an allocator; the element count follows the allocator)
template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(uiSize == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(uiSize == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiSize); }

    // Calls the functor on every element until it asks to stop.
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);

    unsigned int uiSize;
};

// src: XAudio2 (IXAudio2Voice: DestroyVoice is slot 18)
class IXAudio2Voice
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void DestroyVoice();
};

// src: PC_PDB_2019 (the monitor's effect object: its destructor is slot 14)
class XAudio2MonitorEffect
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual ~XAudio2MonitorEffect();
};

namespace
{
    // src: PC_PDB_2019 (anonymous XAudio2Monitor: an effect and the voice it watches)
    struct XAudio2Monitor
    {
        XAudio2MonitorEffect* pEffect;   // 0x00
        IXAudio2Voice* pVoice;           // 0x08
    };

    // Destroys each monitor's voice and deletes its effect.
    // src: PC_PDB_2019 (anonymous MonitorReleaser)
    struct MonitorReleaser
    {
        BSContainer::ForEachResult operator()(XAudio2Monitor& arMonitor)
        {
            if (arMonitor.pVoice)
                arMonitor.pVoice->DestroyVoice();
            delete arMonitor.pEffect;
            return BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 0x141af2140
template <class T, class Allocator>
template <class Functor>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(Functor& functor)
{
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        if (functor(*it) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128> >::ForEach<MonitorReleaser>(MonitorReleaser& functor);
}   // namespace f4m_141af2140

// @f4 0x141af21e0
namespace f4m_141af21e0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141af21e0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141af21e0* m_next;     // 10

	ScatterEntry_141af21e0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141af21e0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_141af34b0(ScatterEntry_141af21e0* a_entry, ScatterEntry_141af21e0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141af21e0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141af21e0* m_eolPtr;   // 10

	ScatterEntry_141af21e0* FUN_141af39e0(ScatterEntry_141af21e0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141af21e0* Find(ScatterEntry_141af21e0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141af21e0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_141af21e0(ScatterEntry_141af21e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141af21e0::FUN_141af21e0(ScatterEntry_141af21e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141af21e0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141af21e0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141af21e0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141af21e0* freeEntry = FUN_141af39e0(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141af21e0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_141af34b0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141af21e0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141af21e0), entry, sizeof(ScatterEntry_141af21e0));
						prev->m_next = freeEntry;
						FUN_141af34b0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_141af21e0

// @f4 0x141af2350
namespace f4m_141af2350 {
extern "C" {
void FUN_141b10830(unsigned int* outSlot, void*, unsigned int);
unsigned char FUN_141af21e0(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_141af43b0(void* self);
}

struct EntryOwner_141af2350
{
    char pad_0[0xd8];
    void* entryList_d8;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_141af2350(EntryOwner_141af2350* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b10830(&slot, *item, 0);
    index = slot;
    result = FUN_141af21e0(self, self->entryList_d8, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_141af43b0(self);
        result = FUN_141af21e0(self, self->entryList_d8, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_141af2350

// @f4 0x141af23f0
namespace f4m_141af23f0 {
class BSAudio;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BSXAudio2Audio;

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
    bool FUN_141af48f0(BSFixedString& key, IBSTCreator<BSAudio>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_141ae5e10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio >, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > > : public BSTDerivedCreator<BSXAudio2Audio, BSAudio > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<BSAudio>* creator = this;
        FUN_141ae5e10()->creators.FUN_141af48f0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > > : public AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio >, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio >, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > >(key)
{
}
}   // namespace f4m_141af23f0

// @f4 0x141af2440
namespace f4m_141af2440 {
class BSAudio;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BSXAudio2Audio;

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
    bool FUN_141af48f0(BSFixedString& key, IBSTCreator<BSAudio>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_141ae5e10();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio >, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BSAudio>* creator = this;
    FUN_141ae5e10()->creators.FUN_141af48f0(key, creator);
}
}   // namespace f4m_141af2440

// @f4 0x141af2490
namespace f4m_141af2490 {
struct InitializedOwner141af2490 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141af2490* FUN_141af2490(InitializedOwner141af2490* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141af2490

// @f4 0x141af24c0
namespace f4m_141af24c0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_141af24c0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_141af24c0

// @f4 0x141af24f0
namespace f4m_141af24f0 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint32_t unk_field_17;
};

TargetObject* FUN_141af24f0(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0x88);
    return self;
}
}   // namespace f4m_141af24f0

// @f4 0x141af2550
namespace f4m_141af2550 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_141af2550(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141af2550

// @f4 0x141af2580
namespace f4m_141af2580 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_141af2580(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_141af2580(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141af2580

// @f4 0x141af25c0
namespace f4m_141af25c0 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint32_t unk_field_17;
};

TargetObject* FUN_141af25c0(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0x88);
    return self;
}
}   // namespace f4m_141af25c0

// @f4 0x141af2610
namespace f4m_141af2610 {
// The default reverb parameters of a graph entry (the I3DL2 default preset).
static const XAUDIO2FX_REVERB_I3DL2_PARAMETERS DAT_142e09888 = XAUDIO2FX_I3DL2_PRESET_DEFAULT;
enum XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER { AllProcessors = XAUDIO2_ANY_PROCESSOR };
long XAudio2Create(IXAudio2**, unsigned int, XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER);

namespace
{
    // Entry and graph field names are inferred from audio setup and monitor use.
    struct ReverbEntry
    {
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS startParams;
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS targetParams;
        IUnknown* effect;
        IXAudio2SubmixVoice* voice;
        UINT64 startTime;
        UINT64 endTime;
    };

    class BSXAudio2Graph : public IXAudio2EngineCallback
    {
    public:
        BSXAudio2Graph(bool aProtected);
        STDMETHOD_(void, OnProcessingPassStart)();
        STDMETHOD_(void, OnProcessingPassEnd)();
        STDMETHOD_(void, OnCriticalError)(HRESULT);
    private:
        IXAudio2* engine;
        IXAudio2MasteringVoice* masteringVoice;
        ReverbEntry entries[2];
        DWORD channelMask;
        UINT32 channels;
        bool callbacksRegistered;
        bool valid;
        bool monitorEnabled;
    };
}

bool FUN_141af4b90(BSXAudio2Graph*, bool);
bool FUN_141af4d20(BSXAudio2Graph*);

// src: PC_PDB_2019 0x141af2610
BSXAudio2Graph::BSXAudio2Graph(bool aProtected)
    : engine(NULL), masteringVoice(NULL)
{
    for (unsigned i = 0; i < _countof(entries); ++i)
    {
        entries[i].startParams = DAT_142e09888;
        entries[i].targetParams = DAT_142e09888;
        entries[i].effect = NULL;
        entries[i].voice = NULL;
        entries[i].startTime = 0;
        entries[i].endTime = 0;
    }

    channelMask = 0;
    channels = 0;
    callbacksRegistered = false;
    valid = false;
    monitorEnabled = !aProtected;

    valid = XAudio2Create(&engine, 0, AllProcessors) >= 0
        && FUN_141af4b90(this, aProtected) && FUN_141af4d20(this);
}
}   // namespace f4m_141af2610

// @f4 0x141af27c0
namespace f4m_141af27c0 {
class MonitorAPO;
class AudioEffectRegistration;

struct MonitorAPOState {
    void* buffer;
    uint32_t sampleCount;
    float interval;
};

extern const void* const DAT_142e09a48[];
extern const AudioEffectRegistration DAT_143842440;
extern const float DAT_142c4b194;

void FUN_141b016c4(MonitorAPO* monitor, const AudioEffectRegistration* registration);

// src: RTTI (MonitorAPO dispatch table) and the setup of its monitoring state.
MonitorAPO* InitializeAudioMonitor(MonitorAPO* monitor, float interval)
{
    FUN_141b016c4(monitor, &DAT_143842440);
    unsigned char* storage = reinterpret_cast<unsigned char*>(monitor);
    const float minimumInterval = DAT_142c4b194;
    *reinterpret_cast<const void* const**>(storage) = DAT_142e09a48;

    MonitorAPOState* state = reinterpret_cast<MonitorAPOState*>(storage + 0x30);
    state->buffer = nullptr;
    state->sampleCount = 0;

    if (interval > minimumInterval) {
        state->interval = interval;
    } else {
        state->interval = minimumInterval;
    }
    return monitor;
}
}   // namespace f4m_141af27c0

// @f4 0x141af2820
namespace f4m_141af2820 {
// XAudio2 2.7 (DirectX SDK June 2010) I3DL2 reverb parameters, xaudio2fx.h
#pragma pack(push, 1)
struct XAUDIO2FX_REVERB_I3DL2_PARAMETERS {
    float WetDryMix;
    int Room;
    int RoomHF;
    float RoomRolloffFactor;
    float DecayTime;
    float DecayHFRatio;
    int Reflections;
    float ReflectionsDelay;
    int Reverb;
    float ReverbDelay;
    float Diffusion;
    float Density;
    float HFReference;
};
#pragma pack(pop)

namespace {

class ReverbSendData {
public:
    ReverbSendData();

    XAUDIO2FX_REVERB_I3DL2_PARAMETERS params[2];   // 0x00
    void* first;     // 0x68
    void* second;    // 0x70
    void* third;     // 0x78
    void* fourth;    // 0x80
};

// Both parameter sets start from the defaults.
// src: PC_PDB_2019 0x141af2820
ReverbSendData::ReverbSendData()
{
    // XAUDIO2FX_I3DL2_PRESET_DEFAULT
    static const XAUDIO2FX_REVERB_I3DL2_PARAMETERS defaults = { 100, -10000, 0, 0.0f, 1.00f, 0.50f, -10000, 0.020f, -10000, 0.040f, 100.0f, 100.0f, 5000.0f };
    for (int i = 0; i < 2; ++i) {
        params[i] = defaults;
    }
    first = 0;
    second = 0;
    third = 0;
    fourth = 0;
}

}  // namespace
}   // namespace f4m_141af2820

// @f4 0x141af28d0
namespace f4m_141af28d0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141af28d0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141af28d0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141af28d0

// @f4 0x141af2900
namespace f4m_141af2900 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141af2900();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141af2900()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141af2900

// @f4 0x141af2930
namespace f4m_141af2930 {
// FUN_141af2930: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af2930 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141af2930 {
    void FUN_141af2930();

    SmallArrayAllocator_141af2930 allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray_141af2930::FUN_141af2930()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141af2930

// @f4 0x141af29a0
namespace f4m_141af29a0 {
// FUN_141af29a0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af29a0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141af29a0 {
    void FUN_141af29a0();

    SmallArrayAllocator_141af29a0 allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray_141af29a0::FUN_141af29a0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141af29a0

// @f4 0x141af2a10
namespace f4m_141af2a10 {
// The engine-callback interface the graph implements: the three slots of its
// vtable.  src: RTTI (??_7BSXAudio2Graph@?A0x10161111@@6B@ lists exactly these)
class IXAudio2EngineCallback {
public:
    virtual void OnProcessingPassStart() = 0;
    virtual void OnProcessingPassEnd() = 0;
    virtual void OnCriticalError(long error) = 0;
};

// The voice interface the graph destroys; DestroyVoice is its last slot.
// src: modding community (XAudio2)
class IXAudio2Voice {
public:
    virtual unsigned int GetVoiceDetails(void* details) = 0;
    virtual void SetOutputVoices(const void* sendList) = 0;
    virtual void SetEffectChain(const void* effectChain) = 0;
    virtual void EnableEffect(unsigned int effectIndex) = 0;
    virtual void DisableEffect(unsigned int effectIndex) = 0;
    virtual bool GetEffectState(unsigned int effectIndex) = 0;
    virtual void SetEffectParameters(unsigned int effectIndex, const void* parameters) = 0;
    virtual void GetEffectParameters(unsigned int effectIndex, void* parameters) = 0;
    virtual void SetFilterParameters(const void* parameters) = 0;
    virtual void GetFilterParameters(void* parameters) = 0;
    virtual void SetOutputFilterParameters(IXAudio2Voice* destination, const void* parameters) = 0;
    virtual void GetOutputFilterParameters(IXAudio2Voice* destination, void* parameters) = 0;
    virtual void SetVolume(float volume) = 0;
    virtual float GetVolume() = 0;
    virtual void SetChannelVolumes(unsigned int channels, const float* volumes) = 0;
    virtual void GetChannelVolumes(unsigned int channels, float* volumes) = 0;
    virtual void SetOutputMatrix(IXAudio2Voice* destination, unsigned int sourceChannels, unsigned int destinationChannels, const float* levelMatrix) = 0;
    virtual void GetOutputMatrix(IXAudio2Voice* destination, unsigned int sourceChannels, unsigned int destinationChannels, float* levelMatrix) = 0;
    virtual void DestroyVoice() = 0;
};

// The engine interface the graph drives: Initialize, the callback registration
// and COM reference counting.  src: modding community (XAudio2)
class IXAudio2 {
public:
    virtual long QueryInterface(const void* iid, void** object) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual unsigned int GetDeviceCount() = 0;
    virtual long GetDeviceDetails(unsigned int index, void* details) = 0;
    virtual long Initialize(unsigned int flags, unsigned int processor) = 0;
    virtual long RegisterForCallbacks(IXAudio2EngineCallback* callback) = 0;
    virtual void UnregisterForCallbacks(IXAudio2EngineCallback* callback) = 0;
};

// One rendering-format block of the graph: thirteen 32-bit words, the last of
// which is the sample rate.  src: reasoned (layout the constructor fills)
struct AudioFormatDesc {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t sampleRate;
};

// One XAudio2 graph: the engine, its mastering voice and the rendering formats.
// src: RTTI (??_R0?AVBSXAudio2Graph@?A0x10161111@@@8)
class BSXAudio2Graph {
public:
    ~BSXAudio2Graph();

    void* vtable;                   // +0x00 ??_7BSXAudio2Graph@?A0x10161111@@6B@
    IXAudio2* engine;               // +0x08 the engine, driven through its own vtable
    IXAudio2Voice* masteringVoice;  // +0x10 destroyed before the engine is released
    AudioFormatDesc formatsA[2];    // +0x18
    void* unk80;                    // +0x80
    void* unk88;                    // +0x88
    void* unk90;                    // +0x90
    void* unk98;                    // +0x98
    AudioFormatDesc formatsB[2];    // +0xa0
    void* unk108;                   // +0x108
    void* unk110;                   // +0x110
    void* unk118;                   // +0x118
    void* unk120;                   // +0x120
    void* unk128;                   // +0x128
    bool callbacksRegistered;       // +0x130 the callbacks are still registered
    bool ready;                     // +0x131
    bool initialised;               // +0x132
};

// The graph's vtable, kept as data because the class is not re-created here.
extern char DAT_142e09ac8;

// Tears the graph down: destroys the mastering voice, unregisters the engine
// callbacks when they are still registered and releases the engine.
BSXAudio2Graph::~BSXAudio2Graph()
{
    vtable = &DAT_142e09ac8;

    if (masteringVoice) {
        masteringVoice->DestroyVoice();
        masteringVoice = 0;
    }

    if (engine) {
        if (callbacksRegistered)
            engine->UnregisterForCallbacks(reinterpret_cast<IXAudio2EngineCallback*>(this));
        engine->Release();
        engine = 0;
    }
}
}   // namespace f4m_141af2a10

// @f4 0x141af2a80
namespace f4m_141af2a80 {
void FUN_141af2d80(void* object, unsigned int flags);

struct Owner_141af2a80 {
    void* object;  // 00
};

// src: reasoned; takes the new object and deletes the old one (FUN_141af2d80 with 1); returns the holder. Name unknown.
Owner_141af2a80* FUN_141af2a80(Owner_141af2a80* owner, void* object)
{
    void* old = owner->object;
    if (object != old) {
        owner->object = object;
        if (old) {
            FUN_141af2d80(old, 1);
        }
    }
    return owner;
}
}   // namespace f4m_141af2a80

// @f4 0x141af2b70
namespace f4m_141af2b70 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(int value);
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
};

struct ObjectHolder
{
    VirtualObject* unknown000;
    VirtualObject* unknown008;
};

int FUN_141af2b70(void* self, ObjectHolder* holder)
{
    if (holder->unknown008 != NULL)
        holder->unknown008->unknown090();
    if (holder->unknown000 != NULL)
        holder->unknown000->unknown070(1);
    return 1;
}
}   // namespace f4m_141af2b70

// @f4 0x141af2bb0
namespace f4m_141af2bb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSAudio;

class BSFixedString;

class BSXAudio2Audio;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSAudio@@@@)
template <>
struct IBSTCreator<BSAudio> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@)
template <>
struct BSTDerivedCreator<BSXAudio2Audio, BSAudio> : public IBSTCreator<BSAudio> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBSAudio@@$03@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>> : public BSTDerivedCreator<BSXAudio2Audio, BSAudio> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBSXAudio2Audio@@V?$BSTCreateFactoryManager@VBSFixedString@@VBSAudio@@$03@@@@)
template <>
struct AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>> : public AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af2bb0

// @f4 0x141af2c00
namespace f4m_141af2c00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSAudio;

class BSFixedString;

class BSXAudio2Audio;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSAudio@@@@)
template <>
struct IBSTCreator<BSAudio> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@)
template <>
struct BSTDerivedCreator<BSXAudio2Audio, BSAudio> : public IBSTCreator<BSAudio> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBSAudio@@$03@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>> : public BSTDerivedCreator<BSXAudio2Audio, BSAudio> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af2c00

// @f4 0x141af2c50
namespace f4m_141af2c50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSAudio;

class BSXAudio2Audio;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSAudio@@@@)
template <>
struct IBSTCreator<BSAudio> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@)
template <>
struct BSTDerivedCreator<BSXAudio2Audio, BSAudio> : public IBSTCreator<BSAudio> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BSXAudio2Audio, BSAudio>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BSXAudio2Audio, BSAudio>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BSXAudio2Audio, BSAudio>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af2c50

// @f4 0x141af2ca0
namespace f4m_141af2ca0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSAudio;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSAudio@@@@)
template <>
struct IBSTCreator<BSAudio> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<BSAudio>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<BSAudio>* object, unsigned int flags)
{
    object->IBSTCreator<BSAudio>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141af2ca0

// @f4 0x141af2cf0
namespace f4m_141af2cf0 {
// BSXAudio2Audio::`scalar deleting destructor' // src: PDB 1.10.155

extern const unsigned char DAT_142e09978[];  // BSXAudio2Audio::`vftable' // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void __fastcall FUN_141afc4f0();                                  // BSXAudio2GameSound::ClearDefaultOutputMatrices // src: PDB 1.10.155
void __fastcall FUN_141aee3d0(void* thisptr);                     // BSAudio::~BSAudio // src: PDB 1.10.155
void __fastcall FUN_141b0f450(unsigned char* cbuffer, unsigned* uinitFence);
void __fastcall FUN_141b0f2e0(unsigned char* cbuffer, void* ptr, int a3);

struct BSAudioListener;  // src: PDB 1.10.155

struct BSAudioListenerVtbl  // src: PDB 1.10.155
{
    void (__fastcall* dtor)(BSAudioListener*, int);  // dtr_BSAudioListener // src: PDB 1.10.155
};

struct BSAudioListener  // src: PDB 1.10.155
{
    const BSAudioListenerVtbl* vftable;  // src: PDB 1.10.155
};

struct BSXAudio2Audio  // src: PDB 1.10.155
{
    const unsigned char* vftable;
    BSAudioListener* pListener;  // src: PDB 1.10.155
};

BSXAudio2Audio* __fastcall FUN_141af2cf0(BSXAudio2Audio* thisptr, int deallocate)
{
    thisptr->vftable = DAT_142e09978;
    BSAudioListener* pListener = thisptr->pListener;
    if (pListener != nullptr)
        pListener->vftable->dtor(pListener, 1);
    thisptr->pListener = nullptr;
    FUN_141afc4f0();
    FUN_141aee3d0(thisptr);
    if (deallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisptr, 0);
    }
    return thisptr;
}
}   // namespace f4m_141af2cf0

// @f4 0x141af2d80
namespace f4m_141af2d80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object3* m8; // +0x8
    Object2* m10; // +0x10
    uint8_t pad18[0x118];
    unsigned char m130; // +0x130
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void* vf18(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7(void*);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e09ac8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_141af2d80(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e09ac8;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf18(apArg2);
        apArg1->m10 = 0;
    }
    if (apArg1->m8 != 0)
    {
        if (apArg1->m130 != 0)
        {
            apArg1->m8->vf7(apArg1);
        }
        apArg1->m8->vf2();
        apArg1->m8 = 0;
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141af2d80

// @f4 0x141af2e30
namespace f4m_141af2e30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b00fbc(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141af2e30(void* apArg1, int apArg2)
{
    FUN_141b00fbc(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141af2e30

// @f4 0x141af2ea0
namespace f4m_141af2ea0 {
struct IXAudio2Voice;

#pragma pack(push, 1)
struct XAUDIO2_SEND_DESCRIPTOR
{
    uint32_t Flags;
    IXAudio2Voice* pOutputVoice;
};
#pragma pack(pop)

class BSScrapArrayAllocator
{
public:
    void* heap;
    XAUDIO2_SEND_DESCRIPTOR* data;
    uint32_t capacity;
};

class ScrapArray_141af2ea0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;

    uint32_t Add(const XAUDIO2_SEND_DESCRIPTOR& aValue);
};

uint32_t ScrapArray_141af2ea0::Add(const XAUDIO2_SEND_DESCRIPTOR& aValue)
{
    uint32_t capacity = this->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(XAUDIO2_SEND_DESCRIPTOR));
    if (index != 0xffffffff)
        new (data + index) XAUDIO2_SEND_DESCRIPTOR(aValue);
    return index;
}
}   // namespace f4m_141af2ea0

// @f4 0x141af2f10
namespace f4m_141af2f10 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Element_141af2f10
{
    uint64_t a;
    uint64_t b;
};

struct ElementArray_141af2f10 : public BSTSmallArrayHeapAllocator<0x80>
{
    BSTArrayBase base;          // 0x88

    uint32_t FUN_141af2f10(const Element_141af2f10* source);
};

uint32_t ElementArray_141af2f10::FUN_141af2f10(const Element_141af2f10* source)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x80> > functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(Element_141af2f10));
    if (index != 0xFFFFFFFF)
    {
        Element_141af2f10* element = &((Element_141af2f10*)GetData())[index];
        if (element)
        {
            element->a = source->a;
            element->b = source->b;
        }
    }
    return index;
}
}   // namespace f4m_141af2f10

// @f4 0x141af2fa0
namespace f4m_141af2fa0 {
// src: reasoned layout: a reference count at +0x2c
struct Counted_141af2fa0 {
    char unk00[0x2c];
    volatile long refCount;  // 2c
};

// src: reasoned; atomically increments the reference count and returns the new value. Name unknown.
long FUN_141af2fa0(Counted_141af2fa0* object)
{
    return _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_141af2fa0

// @f4 0x141af2fb0
namespace f4m_141af2fb0 {
struct XAUDIO2_SEND_DESCRIPTOR;  // XAUDIO2_SEND_DESCRIPTOR
class ScrapHeap;

// BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>
struct XAUDIO2_SEND_DESCRIPTORArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t XAUDIO2_SEND_DESCRIPTORArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(XAUDIO2_SEND_DESCRIPTOR) */);
}
}   // namespace f4m_141af2fb0

// @f4 0x141af2ff0
namespace f4m_141af2ff0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
public:
    uint32_t FUN_141af2ff0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141af2ff0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x80> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_141af2ff0
