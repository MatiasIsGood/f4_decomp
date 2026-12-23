// src/f4staging/f4blk_141ac0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141acd1e0
namespace f4m_141acd1e0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Switches the thread's memory context for the lifetime of the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
};

struct BSAudioCallbacks
{
    void* pCallback00;
    bool (*pGetSoundDescriptor)(const char* apName, BSISoundDescriptor** appDescriptor);
    void* pCallback10;
};

class BSAudioManager
{
public:
    void Precache(const char* apToCache, float afDistance, unsigned int auiFlags);
    void PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtraData);

    uint8_t unk000[0x220];
    BSAudioCallbacks AudioCallbacks;
};

// src: PC_PDB_2019 0x141acd1e0
void BSAudioManager::Precache(const char* apToCache, float afDistance, unsigned int auiFlags)
{
    MemoryContextScope scope(0x2f);
    BSISoundDescriptor* pdescriptor = 0;
    if (AudioCallbacks.pGetSoundDescriptor && AudioCallbacks.pGetSoundDescriptor(apToCache, &pdescriptor) && pdescriptor)
    {
        PrecacheDescriptor(*pdescriptor, afDistance, auiFlags, 0);
    }
}
}   // namespace f4m_141acd1e0
