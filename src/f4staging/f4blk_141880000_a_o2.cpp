// src/f4staging/f4blk_141880000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14188a3b0
namespace f4m_14188a3b0 {
extern hkVector4f DAT_142c4b200;

// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  struct Track {
    TrackHeader *m_header;
    char *m_data;
    bool isSparse() const { return (m_header->m_flags & 4) != 0; }
    bool isPalette() const { return (m_header->m_flags & 8) != 0; }
  };
  Track accessTrack(int id) {
    TrackHeader *header = &(m_tracks->m_trackHeaders[id]);
    char *data = reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset;
    Track t = {header, data};
    return t;
  }
};
class hkbGeneratorOutputUtils {
public:
  static void zeroTracks(hkbGeneratorOutput &output);
};

// src: PC_PDB_2019 0x14188a3b0
void hkbGeneratorOutputUtils::zeroTracks(hkbGeneratorOutput &output)
{
  const int numTracks = output.m_tracks->m_numTracks;
  for (int i = 3; i < numTracks; ++i) {
    if (output.hasTrack(i) && i != 3 && i != 4) {
      hkbGeneratorOutput::Track track = output.accessTrack(i);
      track.m_header->m_onFraction = 0.0f;
      if (track.isSparse() || track.isPalette()) {
        track.m_header->m_numData = 0;
      } else {
        const int numBytes = track.m_header->m_elementSizeBytes * track.m_header->m_capacity;
        if (numBytes > 0)
          hkString::memSet16(track.m_data, &DAT_142c4b200, (numBytes + 15) >> 4);
      }
    }
  }
}
}   // namespace f4m_14188a3b0

// @f4 0x14188a960
namespace f4m_14188a960 {
extern int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(int);
extern float DAT_142c48d60;

struct hkLifoAllocator;

extern "C" void* FUN_141506f20(hkLifoAllocator*, int);
extern "C" void FUN_141507190(hkLifoAllocator*, void*, int);

struct hkLifoAllocator
{
    uint8_t pad00[0x10];
    int m10;
    uint8_t pad14[4];
    char* m18;
    char* m20;
    void* m28;
};

struct hkbGeneratorOutput
{
    struct TrackHeader
    {
        short m00;
    };

    struct ConstTrack
    {
        TrackHeader* m_header;
        float* m_data;
    };

    struct Track : ConstTrack
    {
    };
};

extern "C" void FUN_14188d1b0(const hkbGeneratorOutput::ConstTrack&, float, hkbGeneratorOutput::Track, float*, bool);

class hkbGeneratorOutputUtils
{
public:
    static void overlayPaletteTrack(const hkbGeneratorOutput::ConstTrack& trackIn, hkbGeneratorOutput::Track& trackInOut);
};

// src: PC_PDB_2019 0x14188a960
void hkbGeneratorOutputUtils::overlayPaletteTrack(const hkbGeneratorOutput::ConstTrack& trackIn, hkbGeneratorOutput::Track& trackInOut)
{
    hkbGeneratorOutput::TrackHeader* header = trackIn.m_header;
    int capacity = header->m00;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    int rounded = (capacity * 4 + 0x7f) & 0xffffff80;
    char* block = allocator->m18;
    char* end = block + rounded;
    if (rounded > allocator->m10 || end > allocator->m20)
        block = (char*)FUN_141506f20(allocator, rounded);
    else
        allocator->m18 = end;

    FUN_14188d1b0(trackIn, DAT_142c48d60, trackInOut, (float*)block, true);

    allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    int aligned = (rounded + 0xf) & 0xfffffff0;
    if (rounded > allocator->m10 || block + aligned != allocator->m18 || allocator->m28 == block)
        FUN_141507190(allocator, block, aligned);
    else
        allocator->m18 = block;
}
}   // namespace f4m_14188a960

// @f4 0x14188aa40
namespace f4m_14188aa40 {
extern "C" {
extern uint32_t DAT_145b02960;
}

class hkbGeneratorOutput {
public:
    struct TrackHeader {
        hkInt16 m_capacity;
    };

    class ConstTrack {
    public:
        TrackHeader* m_header;
        float* m_data;
    };

    class Track : public ConstTrack {
    };
};

class hkbGeneratorOutputUtils {
public:
    static void overlaySparseTrack(
        const hkbGeneratorOutput::ConstTrack& trackIn,
        hkbGeneratorOutput::Track& trackInOut);

private:
    static void blendInSparseTrack(
        const hkbGeneratorOutput::ConstTrack& trackIn,
        float weight,
        hkbGeneratorOutput::Track trackInOut,
        float* weightsOut,
        bool overlay);
};

// src: PC_PDB_2019 0x14188aa40
void hkbGeneratorOutputUtils::overlaySparseTrack(
    const hkbGeneratorOutput::ConstTrack& trackIn,
    hkbGeneratorOutput::Track& trackInOut)
{
    int numData = trackIn.m_header->m_capacity;
    float* tempWeights = static_cast<float*>(
        static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960))->stack().fastBlockAlloc(
            (numData * static_cast<int>(sizeof(float)) + 127) & ~127));
    blendInSparseTrack(trackIn, 1.0f, trackInOut, tempWeights, true);
    static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960))->stack().fastBlockFree(
        tempWeights,
        (numData * static_cast<int>(sizeof(float)) + 127) & ~127);
}
}   // namespace f4m_14188aa40

// @f4 0x14188ace0
namespace f4m_14188ace0 {
// Track headers follow the aligned master header in the same allocation.
class hkbGeneratorOutput
{
public:
    struct MasterHeader
    {
        int m_numBytes;
        int m_numTracks;
    };

    struct TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSize;
        float m_onFraction;
        unsigned char m_flags;
        unsigned char m_type;
    };

    struct Tracks
    {
        __declspec(align(16)) MasterHeader m_masterHeader;

        TrackHeader* headers() { return reinterpret_cast<TrackHeader*>(this + 1); }
    };

    struct Track
    {
        TrackHeader* m_header;
        void* m_data;
    };

    Track getTrack(int trackId)
    {
        TrackHeader* header = &m_tracks->headers()[trackId];
        Track track = {header, reinterpret_cast<char*>(m_tracks) + header->m_dataOffset};
        return track;
    }

    Tracks* m_tracks;
    bool m_ownsTracks;
};

static_assert(sizeof(hkbGeneratorOutput) == 0x10, "Generator output size");
static_assert(sizeof(hkbGeneratorOutput::TrackHeader) == 0x10, "Generator track header size");
static_assert(sizeof(hkbGeneratorOutput::Tracks) == 0x10, "First track header offset");

class hkbGeneratorOutputUtils
{
public:
    static void scaleTracksOnFraction(float fraction, hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x14188ace0
void hkbGeneratorOutputUtils::scaleTracksOnFraction(float fraction, hkbGeneratorOutput& output)
{
    const int firstTrackAfterPose = 3;
    const int lastUnscaledTrack = 4;
    for (int track = firstTrackAfterPose; track < output.m_tracks->m_masterHeader.m_numTracks; ++track)
    {
        if (track < firstTrackAfterPose || track > lastUnscaledTrack)
            output.getTrack(track).m_header->m_onFraction *= fraction;
    }
}
}   // namespace f4m_14188ace0
