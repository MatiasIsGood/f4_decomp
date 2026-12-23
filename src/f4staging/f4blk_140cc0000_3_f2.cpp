// src/f4staging/f4blk_140cc0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140cc3980
namespace f4m_140cc3980 {
extern float DAT_142c48d60;
extern unsigned char DAT_142c48f30[16];

struct ReceiverData
{
    uint8_t pad0[0x48];
    float prevFreq; // +0x48
    float currFreq; // +0x4c
    uint8_t pad50[0x8];
    float freqRatio; // +0x58
};

float FUN_14082fa70();

void FUN_140cc3980(ReceiverData* self, float afFreq)
{
    self->currFreq = afFreq;
    if (self->prevFreq == 0.0f)
    {
        self->freqRatio = DAT_142c48d60;
        return;
    }
    float delta = fabsf(afFreq - self->prevFreq);
    float speed = FUN_14082fa70();
    float ratio = DAT_142c48d60;
    if (delta < speed)
    {
        float zero = _mm_cvtss_f32(_mm_setzero_ps());
        if (speed > zero)
            ratio = delta / speed;
    }
    self->freqRatio = ratio;
}
}   // namespace f4m_140cc3980

// @f4 0x140cc3a70
namespace f4m_140cc3a70 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

namespace {

// src: PC_PDB_2019
struct TransmitterData {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint32_t transmitterHandle;
    uint32_t unknown34;
    float frequency;
    bool active;
};

// src: reasoned names for the receiver's transmitter lookup table.
struct TransmitterTable {
    struct Entry {
        uint32_t transmitterHandle;
        TransmitterData* transmitter;
        Entry* next;
    };

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint64_t unknown10;
    Entry* endOfChain;
    uint64_t unknown20;
    Entry* buckets;

    bool GetAt(const uint32_t& transmitterHandle, TransmitterData*& transmitter) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, transmitterHandle, 0);
        Entry* found = nullptr;
        if (buckets) {
            const size_t index = size_t(capacity - 1) & size_t(crc);
            Entry* entry = buckets + index;
            if (entry && entry->next) {
                do {
                    if (entry->transmitterHandle == transmitterHandle) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        const bool present = found != nullptr;
        if (present)
            transmitter = found->transmitter;
        return present;
    }
};

// src: PC_PDB_2019
struct ReceiverData {
    TransmitterTable transmitters;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    float frequency;
    uint32_t unknown4C;
    uint64_t unknown50;
    uint32_t unknown58;
    bool enabled;

    bool ActivelyReceives(TransmitterData& arTransData);
};

// src: PC_PDB_2019 0x140cc3a70
bool ReceiverData::ActivelyReceives(TransmitterData& arTransData)
{
    // Q14: The order of the equality operands affects instruction selection.
    if (enabled && frequency == arTransData.frequency) {
        TransmitterData* transmitter;
        if (transmitters.GetAt(arTransData.transmitterHandle, transmitter) && transmitter->active)
            return true;
    }
    return false;
}

}
}   // namespace f4m_140cc3a70
