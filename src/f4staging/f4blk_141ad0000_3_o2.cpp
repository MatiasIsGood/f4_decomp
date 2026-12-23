// src/f4staging/f4blk_141ad0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141ad3280
namespace f4m_141ad3280 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSize);
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSMultisound
{
public:
    unsigned int QMasterID() const;
};

template <class TKey, class TValue>
class BSTScatterTable
{
public:
    struct Entry
    {
        TKey key;
        TValue value;
        Entry* pNext;
    };

    bool GetAt(const TKey& arKey, TValue& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = (pFound != 0);
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    const Entry* pSentinel;
    uint64_t unk20;
    const Entry* pEntries;
};

extern BSReadWriteLock DAT_145b0d480;

class BSAudioManager
{
public:
    unsigned int GetMultisoundMasterID(unsigned int auiMultisoundID) const;

    uint8_t unk00[0x118];
    BSTScatterTable<unsigned int, BSMultisound*> MultisoundMap;
};

// src: PC_PDB_2019 0x141ad3280
unsigned int BSAudioManager::GetMultisoundMasterID(unsigned int auiMultisoundID) const
{
    DAT_145b0d480.LockForRead();
    BSMultisound* pMultisound;
    if (MultisoundMap.GetAt(auiMultisoundID, pMultisound))
        auiMultisoundID = pMultisound->QMasterID();
    DAT_145b0d480.UnlockRead();
    return auiMultisoundID;
}
}   // namespace f4m_141ad3280

// @f4 0x141ad3490
namespace f4m_141ad3490 {
extern "C" void FUN_141ca7bd0(void* self, uint32_t a, uint32_t b, uint8_t c);
extern "C" void* DAT_142e09198;
extern "C" volatile long DAT_145b0d21c;

struct AudioLoadTask_141ad3490 {
    void* vtable;
    uint8_t unk08[0x58];
    void* unk60;
};

extern "C" AudioLoadTask_141ad3490* FUN_141ad3490(AudioLoadTask_141ad3490* self, void* param)
{
    uint8_t* p = static_cast<uint8_t*>(param);
    uint32_t edx = 0;
    if (p[0xbe] > 0x80) {
        edx = 4;
    }
    FUN_141ca7bd0(self, edx, 0, 1);
    self->unk60 = param;
    self->vtable = &DAT_142e09198;
    _InterlockedIncrement(&DAT_145b0d21c);
    return self;
}
}   // namespace f4m_141ad3490

// @f4 0x141ad3700
namespace f4m_141ad3700 {
// A 64-byte entry of the registry: its owner and an identifier.
struct RegistryEntry
{
	void* owner;     // 00
	uint32_t id;     // 08
	uint32_t unk0C;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
};

// An iterator over the registry's entries.
struct EntryIterator
{
	RegistryEntry* entry;

	EntryIterator(RegistryEntry* a_entry) : entry(a_entry) {}
	~EntryIterator() {}
};

struct EntryArray
{
	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10

	bool empty() const { return base.size == 0; }
	RegistryEntry* begin() const { return empty() ? 0 : static_cast<RegistryEntry*>(allocator.data); }
	RegistryEntry* endptr() const { return empty() ? 0 : static_cast<RegistryEntry*>(allocator.data) + base.size; }
};

extern EntryArray DAT_145b0d288;

// Finds the registry entry of an owner, or (with a non-zero id) of that id; the entry found, or the end, is left in
// a_entry.
bool FUN_141ad3700(void* a_owner, uint32_t a_id, RegistryEntry** a_entry)
{
	bool found = false;
	*a_entry = DAT_145b0d288.begin();
	while (!found && *a_entry != EntryIterator(DAT_145b0d288.endptr()).entry)
	{
		RegistryEntry* entry = *a_entry;
		if (a_owner == entry->owner || (a_id && entry->id == a_id))
			found = true;
		else
			*a_entry = entry + 1;
	}
	return found;
}
}   // namespace f4m_141ad3700

// @f4 0x141ad3c30
namespace f4m_141ad3c30 {
// src: PC_PDB_2019 0x141ad3c30

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* data;
        unsigned char inlineData[N];
    };
};

namespace BSAudioMonitor {
class Request {};
}

template <class T, class Allocator>
class BSTArray {
public:
    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& destination) const;

    unsigned char storage[40];
};

class BSISoundCategory;
class BSISoundOutputModel;

class BSISoundDescriptor {
public:
    class BSIPlaybackCharacteristics {
    public:
        virtual void Unknown0() = 0;
        virtual signed char GetFrequencyVariance() const = 0;
        virtual unsigned char GetFrequencyBase() const = 0;
        virtual unsigned char GetPriority() const = 0;
        virtual unsigned short GetStaticAttenuation() const = 0;
        virtual unsigned char GetAttenuationVariance() const = 0;
    };

    struct Resolution {
        unsigned char file[12];
        unsigned int uiSourceID;
        unsigned int uiAlternateID;
        unsigned int uiFlags;
        BSIPlaybackCharacteristics const* pPlayback;
        BSISoundOutputModel const* pOutput;
        BSISoundCategory const* pCategory;
        BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>> MonitorsA;
    };
};

class BSGameSound {
public:
    void* vtable;
    BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>> MonitorsA;
    unsigned char pad30[0x40];
    BSISoundCategory const* pCategory;
    unsigned char pad78[0x24];
    unsigned int uiSourceID;
    unsigned int uiAlternateID;
    float fCurrentVolume;
    unsigned char padA8[0xc];
    unsigned short usDistanceAttenuation;
    unsigned char padB6[7];
    unsigned char ucFreqBase;
    unsigned char ucFreqVariance;

    void SetFrequency(float value);
    void SetVolume(float value);
    void SetOutputModel(BSISoundOutputModel const* model);
};

namespace BSRandom {
unsigned int UnsignedInt(unsigned int value);
}

extern float const DAT_142c4b198;
extern float const DAT_142c48d60;
extern float const DAT_142c4b7a8;

namespace {
void ApplyResolutionToGameSound(
    BSGameSound* apSound,
    BSISoundDescriptor::Resolution const& arResolution)
{
    if (!apSound)
        return;

    apSound->uiSourceID = arResolution.uiSourceID;
    apSound->uiAlternateID = arResolution.uiAlternateID;
    apSound->pCategory = arResolution.pCategory;

    if (arResolution.pPlayback) {
        apSound->ucFreqBase = arResolution.pPlayback->GetFrequencyBase();
        signed char variance = arResolution.pPlayback->GetFrequencyVariance();
        apSound->SetFrequency((float)variance * DAT_142c4b198 + DAT_142c48d60);

        unsigned short attenuation = arResolution.pPlayback->GetStaticAttenuation();
        unsigned char randomRange = arResolution.pPlayback->GetAttenuationVariance();
        if (randomRange) {
            unsigned int random = BSRandom::UnsignedInt(
                (unsigned int)((float)randomRange * DAT_142c4b7a8));
            unsigned int maximum = 0xffffu;
            unsigned int value = random + attenuation;
            attenuation = (unsigned short)((value < maximum) ? value : maximum);
        }
        apSound->ucFreqVariance = arResolution.pPlayback->GetPriority();
        apSound->usDistanceAttenuation = attenuation;
        apSound->SetVolume(apSound->fCurrentVolume);
    }
    apSound->SetOutputModel(arResolution.pOutput);
    arResolution.MonitorsA.CopyTo(apSound->MonitorsA);
}
}
}   // namespace f4m_141ad3c30

// @f4 0x141ad3d50
namespace f4m_141ad3d50 {
extern "C" void* FUN_141ad3c30(void* self, void* a);
extern "C" void* DAT_145b0d210;

struct Cls_141ad3d50 {
    uint8_t unk00[0x14];
    uint32_t flags;
};

extern "C" void* FUN_141ad3d50(Cls_141ad3d50* self, uint32_t edx, uint32_t r8d)
{
    void* mgr = DAT_145b0d210;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    void* result = reinterpret_cast<void*(*)(void*, void*)>(vtbl[3])(mgr, self);
    void* rbx = result;
    if (result != nullptr) {
        uint32_t r9d = self->flags;
        if ((edx & 7) != 0) {
            r9d &= 0xfffffff8U;
        }
        if ((edx & 0x3800) != 0) {
            r9d &= 0xffffc7ffU;
        }
        r9d |= edx;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x94) = r9d;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x90) = r8d;
        FUN_141ad3c30(result, self);
        return rbx;
    }
    return nullptr;
}
}   // namespace f4m_141ad3d50

// @f4 0x141ad3de0
namespace f4m_141ad3de0 {
// src: reasoned 0x141ad3de0
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }
    int32_t saved;
};
struct Sys_x { char pad[0x20c]; unsigned char flags; };
extern Sys_x* DAT_145b0d208;
struct Inner_x { virtual void v0(); virtual void v1(); char pad[4]; unsigned int flags; };
struct Src_x {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual bool s5();
    char pad[0x60]; Inner_x* inner;
};
namespace { class AudioLoadTask { public: virtual void r0(); char pad[0x58]; Src_x* src; }; }
class AudioLoadForPlaybackTask : public AudioLoadTask { public: virtual void Run(); };
void AudioLoadForPlaybackTask::Run() {
    MemoryContextScope scope(0x2f);
    if (DAT_145b0d208->flags & 1) {
        if (src->s5()) {
            Inner_x* i = src->inner;
            if (i && (i->flags & 0x3000000))
                i->v1();
        }
    }
    scope.Restore();
}
}   // namespace f4m_141ad3de0

// @f4 0x141ad3e70
namespace f4m_141ad3e70 {
// The object whose active-state flags are updated.  src: reasoned name
struct Target
{
    uint8_t m_auGap00[0x98];
    uint32_t m_uiFlags98;   // 0x98
};

// The object that owns the target.  src: reasoned name
struct Owner
{
    uint8_t m_auGap00[0x60];
    Target* m_pTarget;      // 0x60
};

// The engine settings object holding the relevant feature flag.  src: reasoned name
struct Settings
{
    uint8_t m_auGap000[0x20c];
    uint8_t m_ucFlag20c;    // 0x20c
};

extern "C" Settings* DAT_145b0d208;

// Applies the target's active-state flag.  src: reasoned name
extern "C" bool FUN_141aeeaf0(Target* target, bool active);

// src: reasoned name — clears the target's active state when the feature is on.
void FUN_141ad3e70(Owner* self)
{
    if (self->m_pTarget != NULL && (DAT_145b0d208->m_ucFlag20c & 1) != 0)
    {
        FUN_141aeeaf0(self->m_pTarget, false);
        self->m_pTarget->m_uiFlags98 &= ~0x800u;
        self->m_pTarget->m_uiFlags98 |= 0x400u;
    }
}
}   // namespace f4m_141ad3e70
