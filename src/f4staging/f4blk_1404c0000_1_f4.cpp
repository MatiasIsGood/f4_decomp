// src/f4staging/f4blk_1404c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1404c1a40
namespace f4m_1404c1a40 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BSResource {
struct ID;
}

class TESCondition;
class BGSSoundOutput;
class BGSSoundCategory;

class BGSSoundDescriptor
{
public:
    BGSSoundDescriptor() : pCategory(0), uiAlternates(0) {}
    virtual ~BGSSoundDescriptor();

    BGSSoundCategory* pCategory;
    unsigned int uiAlternates;
};

class BGSStandardSoundDef : public BGSSoundDescriptor
{
public:
    struct PlaybackData
    {
        PlaybackData() : cFrequencyShift(0), cFrequencyVariance(0), ucPriority(0x80), ucdBVariance(0), usStaticAttenuation(0) {}

        char cFrequencyShift;
        char cFrequencyVariance;
        unsigned char ucPriority;
        unsigned char ucdBVariance;
        unsigned short usStaticAttenuation;
    };

    class SoundPlaybackCharacteristics
    {
    public:
        virtual ~SoundPlaybackCharacteristics();

        PlaybackData Data;
    };

    BGSStandardSoundDef();
    virtual ~BGSStandardSoundDef();

    BSTArray<BSResource::ID> FileA;
    SoundPlaybackCharacteristics Playback;
    TESCondition* pConditions;
    BGSSoundOutput* pOutputModel;
    unsigned int uiFlags;
    unsigned int uiLastResolvedTo;
};

// src: PC_PDB_2019 0x1404c1a40
BGSStandardSoundDef::BGSStandardSoundDef()
    : pConditions(0), pOutputModel(0), uiFlags(0), uiLastResolvedTo(0xFFFFFFFF)
{
}
}   // namespace f4m_1404c1a40
