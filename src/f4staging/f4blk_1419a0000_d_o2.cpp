// src/f4staging/f4blk_1419a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419ad1a0
namespace f4m_1419ad1a0 {
namespace hkString {
    __forceinline void __cdecl memCpy4(void* dst, const void* src, int numWords) {
        const uint32_t* src32 = reinterpret_cast<const uint32_t*>(src);
        uint32_t* dst32 = reinterpret_cast<uint32_t*>(dst);
        for (int i = 0; i < numWords; i++) {
            *(dst32++) = *(src32++);
        }
    }

    __forceinline void __cdecl memSet4(void* dst, const int value, int numWords) {
        uint32_t* dst32 = reinterpret_cast<uint32_t*>(dst);
        for (int i = numWords - 1; i >= 0; i--) {
            *dst32 = value;
            dst32++;
        }
    }
}

struct hkbTrackHeader {
    int16_t m_unk0;
    int16_t m_capacity;
    int16_t m_dataOffset;
    int16_t m_unk6;
    float m_onFraction;
    uint32_t m_flags;
};

class hkbGeneratorOutput {
public:
    struct Tracks {
        int32_t m_masterHeader;
        int32_t m_numTracks;
        uint8_t m_pad[8];
        hkbTrackHeader m_trackHeaders[6];
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbClipGeneratorUtils {
public:
    static void initializeFloatSlots(hkbGeneratorOutput& output, int numReferenceFloats, float const* referenceFloats, int& numFloatSlotsOut, float*& floatSlotsOut);
};

// src: PC_PDB_2019 0x1419ad1a0
void hkbClipGeneratorUtils::initializeFloatSlots(hkbGeneratorOutput& output, int numReferenceFloats, float const* referenceFloats, int& numFloatSlotsOut, float*& floatSlotsOut) {
    hkbGeneratorOutput::Tracks* tracks = output.m_tracks;
    if (tracks->m_numTracks > 5 && (tracks->m_trackHeaders[5].m_flags & 0x10) == 0) {
        numFloatSlotsOut = tracks->m_trackHeaders[5].m_capacity;
        hkbGeneratorOutput::Tracks* t = output.m_tracks;
        floatSlotsOut = reinterpret_cast<float*>(reinterpret_cast<char*>(t) + t->m_trackHeaders[5].m_dataOffset);
        if (numFloatSlotsOut > 0) {
            int numWords = static_cast<int>((static_cast<size_t>(numFloatSlotsOut) * sizeof(float)) >> 2);
            if (numReferenceFloats == 0) {
                hkString::memSet4(floatSlotsOut, 0, numWords);
            } else {
                hkString::memCpy4(floatSlotsOut, referenceFloats, numWords);
            }
            output.m_tracks->m_trackHeaders[5].m_onFraction = 1.0f;
        }
    }
}
}   // namespace f4m_1419ad1a0
