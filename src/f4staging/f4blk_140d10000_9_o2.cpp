// src/f4staging/f4blk_140d10000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140d19080
namespace f4m_140d19080 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d19080(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d19080

// @f4 0x140d190d0
namespace f4m_140d190d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d190d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d190d0

// @f4 0x140d19260
namespace f4m_140d19260 {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct NiPoint3_140d19260
{
    float x, y, z;
    NiPoint3_140d19260() {}
    NiPoint3_140d19260(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3_140d19260 operator-(const NiPoint3_140d19260& other) const { return NiPoint3_140d19260(x - other.x, y - other.y, z - other.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

struct Source_140d19260;
struct Extra_140d19260;

// One playback slot: last use time and the distance score of its current source.
struct Slot_140d19260
{
    void* handle;                            // 0x00
    uint64_t lastUsed;                       // 0x08
    float score;                             // 0x10
    char pad14[4];

    bool FUN_141ac81f0();                    // is the slot busy
    void FUN_141ac8110();                    // stop the current source
    void FUN_140d1d010(Source_140d19260* source, const NiPoint3_140d19260* position, Extra_140d19260* extra, bool immediate);
};

struct Listener_140d19260
{
    const NiPoint3_140d19260* FUN_141acceb0();   // listener position
};
Listener_140d19260* FUN_141ac9a70();

bool FUN_140d1bd20(Source_140d19260* source, const NiPoint3_140d19260* position);
float FUN_1404bf060(Source_140d19260* source);  // falloff distance

extern float DAT_142c48d60;                  // minimum falloff distance

struct SlotPool_140d19260
{
    Slot_140d19260* slots;                   // 0x00
    char pad08[8];
    uint32_t count;                          // 0x10

    bool FUN_140d19260(Source_140d19260* source, const NiPoint3_140d19260* position, Extra_140d19260* extra);
};

// Assigns the source to a free slot, or steals the oldest slot whose source scores worse.
bool SlotPool_140d19260::FUN_140d19260(Source_140d19260* source, const NiPoint3_140d19260* position, Extra_140d19260* extra)
{
    if (!source || !FUN_140d1bd20(source, position))
        return false;
    Slot_140d19260* best = 0;
    NiPoint3_140d19260 listener = *FUN_141ac9a70()->FUN_141acceb0();
    float dy = listener.y - position->y;
    float dx = listener.x - position->x;
    float dz = listener.z - position->z;
    float score = dx * dx + dy * dy + dz * dz;
    float falloff = FUN_1404bf060(source);
    if (!(falloff > DAT_142c48d60))
        falloff = DAT_142c48d60;
    score /= falloff * falloff;
    for (uint32_t i = 0; i < count; ++i)
    {
        Slot_140d19260* data = slots;
        if (!data[i].FUN_141ac81f0())
        {
            best = &slots[i];
            break;
        }
        Slot_140d19260* slot = &slots[i];
        if (!(score >= slot->score) && (!best || best->lastUsed > slot->lastUsed))
            best = slot;
    }
    if (best)
    {
        best->lastUsed = GetTickCount64();
        best->score = score;
        best->FUN_141ac8110();
        best->FUN_140d1d010(source, position, extra, false);
    }
    return true;
}
}   // namespace f4m_140d19260

// @f4 0x140d19f20
namespace f4m_140d19f20 {
struct BGSSoundDescriptorForm; // src: PDB 1.10.155
struct NiAVObject; // src: PDB 1.10.155

struct BSSoundHandle // src: PDB 1.10.155
{
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;

    BSSoundHandle() : iSoundID(0xFFFFFFFF), bAssumeSuccess(false), eState(0) {}
};

struct BGSImpactData // src: PDB 1.10.155
{
    char reserved[0x78];
    BGSSoundDescriptorForm* pSound1;
    BGSSoundDescriptorForm* pSound2;
};

extern bool FUN_140d1d010(BSSoundHandle*, BGSSoundDescriptorForm*, const NiPoint3&, NiAVObject*, bool);
extern bool FUN_140d19260(void*, BGSSoundDescriptorForm*, const NiPoint3&, NiAVObject*);

struct BGSImpactManager
{
    struct SoundHandlePool; // src: PDB 1.10.155

    struct ImpactSoundData // src: PDB 1.10.155
    {
        const BGSImpactData& rImpactData;
        const NiPoint3& rLocation;
        NiAVObject* pObjectToFollow;
        BSSoundHandle* pSoundHandle1;
        BSSoundHandle* pSoundHandle2;
        bool bPlaySound1;
        bool bPlaySound2;
        bool bLowPriority;
        SoundHandlePool* pPool;
    };

    struct ImpactSoundDebugData // src: PDB 1.10.155
    {
    };

    bool PlayImpactDataSounds(ImpactSoundData& arSD, const ImpactSoundDebugData& arDD); // src: PC_PDB_2019 0x140d19f20
};

bool BGSImpactManager::PlayImpactDataSounds(ImpactSoundData& arSD, const ImpactSoundDebugData& arDD)
{
    BSSoundHandle* pSoundHandle1 = arSD.pSoundHandle1;
    SoundHandlePool* pPool = arSD.pPool;
    BSSoundHandle tempSoundHandle;
    BSSoundHandle* pHandle1 = &tempSoundHandle;
    BSSoundHandle* pHandle2 = &tempSoundHandle;
    if (pSoundHandle1 != nullptr)
        pHandle1 = pSoundHandle1;
    if (arSD.pSoundHandle2 != nullptr)
        pHandle2 = arSD.pSoundHandle2;
    bool sound1Played = false;
    bool result;

    if (arSD.pPool == nullptr)
    {
        if (arSD.bPlaySound1)
        {
            BGSSoundDescriptorForm* sound = arSD.rImpactData.pSound1;
            sound1Played = FUN_140d1d010(pHandle1, sound, arSD.rLocation, arSD.pObjectToFollow, arSD.bLowPriority);
        }
        if (arSD.bPlaySound2)
            result = FUN_140d1d010(pHandle2, arSD.rImpactData.pSound2, arSD.rLocation, arSD.pObjectToFollow, arSD.bLowPriority);
        else
            return sound1Played;
    }
    else
    {
        if (arSD.bPlaySound1)
        {
            BGSSoundDescriptorForm* sound = arSD.rImpactData.pSound1;
            sound1Played = FUN_140d19260(arSD.pPool, sound, arSD.rLocation, arSD.pObjectToFollow);
        }
        if (arSD.bPlaySound2)
        {
            BGSSoundDescriptorForm* sound = arSD.rImpactData.pSound2;
            result = FUN_140d19260(arSD.pPool, sound, arSD.rLocation, arSD.pObjectToFollow);
        }
        else
            return sound1Played;
    }
    if (result || sound1Played)
        return true;
    return false;
}
}   // namespace f4m_140d19f20
