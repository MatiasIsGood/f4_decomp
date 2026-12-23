// src/f4staging/f4blk_141880000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14188ab20
namespace f4m_14188ab20 {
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
  bool trackExists(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  bool isValid(int id) const {
    if (trackExists(id))
      return m_tracks->m_trackHeaders[id].m_onFraction > 0.0f;
    return false;
  }
  bool m_deleteTracks;

  struct Track {
    TrackHeader *m_header;
    char *m_data;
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
  static void scaleTracks(hkReal scalar, hkbGeneratorOutput &output);
};

// src: PC_PDB_2019 0x14188ab20
void hkbGeneratorOutputUtils::scaleTracks(hkReal scalar, hkbGeneratorOutput &output)
{
  for (int i = 3; i < output.m_tracks->m_numTracks; ++i) {
    if (i != 3 && i != 4 && output.isValid(i)) {
      hkbGeneratorOutput::Track track = output.accessTrack(i);
      if (track.m_header->m_type == 0) {
        float *data = reinterpret_cast<float *>(track.m_data);
        const int numFloats = (track.m_header->m_elementSizeBytes * track.m_header->m_numData) >> 2;
        for (int k = 0; k < numFloats; ++k)
          data[k] *= scalar;
      }
    }
  }
}
}   // namespace f4m_14188ab20

// @f4 0x14188ad30
namespace f4m_14188ad30 {
// src: PDB 1.10.155 (class hkbGeneratorOutput: nested track types, members, getNumTracks, trackExists, isValid and accessTrack; the size, 0x10)
class hkbGeneratorOutput {
public:
  enum TrackFlags {
    TRACK_FLAG_ADDITIVE_POSE = 1,
    TRACK_FLAG_ADDITIVE_DEPRECATED_POSE = 2,
    TRACK_FLAG_PALETTE = 4,
    TRACK_FLAG_SPARSE = 8,
    TRACK_FLAG_DISABLED = 0x10
  };
  enum TrackTypes {
    TRACK_TYPE_REAL = 0,
    TRACK_TYPE_QSTRANSFORM = 1,
    TRACK_TYPE_BINARY = 2
  };
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    hkFlags<TrackFlags, signed char> m_flags;
    hkEnum<TrackTypes, signed char> m_type;
  };
  struct TrackMasterHeader {
    int m_numBytes;
    int m_numTracks;
    signed char m_unused[8];
  };
  struct Tracks {
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  // src: PDB 1.10.155 0x141729fc0 (getNumTracks), with the body of the game's own copy
  int getNumTracks() const { return m_tracks->m_masterHeader.m_numTracks; }
  // src: PDB 1.10.155 0x14164ad70 (trackExists), with the body of the game's own copy
  bool trackExists(int trackId) const {
    return m_tracks->m_masterHeader.m_numTracks > trackId && !(m_tracks->m_trackHeaders[trackId].m_flags.get() & TRACK_FLAG_DISABLED);
  }
  // src: PDB 1.10.155 0x14164a4c0 (isValid), with the body of the game's own copy
  bool isValid(int trackId) const {
    if (trackExists(trackId))
      return 0.0f < m_tracks->m_trackHeaders[trackId].m_onFraction;
    return false;
  }
  class ConstTrack {
  public:
    // src: PDB 1.10.155 0x141633150 (ConstTrack), with the body of the game's own copy
    ConstTrack(TrackHeader *header, float *data) : m_header(header), m_data(data) {}
    TrackHeader *m_header;
    float *m_data;
    // src: PDB 1.10.155 0x14188ecc0 (isSparse), with the body of the game's own copy
    bool isSparse() const { return m_header->m_flags.anyIsSet(TRACK_FLAG_SPARSE); }
    // src: PDB 1.10.155 0x14188eca0 (isPalette), with the body of the game's own copy
    bool isPalette() const { return m_header->m_flags.anyIsSet(TRACK_FLAG_PALETTE); }
    // src: PDB 1.10.155 (isValid; the game has no copy of its own for it)
    bool isValid() const { return m_header->m_onFraction > 0.0f; }
    // src: PDB 1.10.155 0x14188ec30 (getType), with the body of the game's own copy
    TrackTypes getType() const { return m_header->m_type; }
  };
  class Track : public ConstTrack {
  public:
    // src: PDB 1.10.155 0x1416340c0 (Track), with the body of the game's own copy
    Track(TrackHeader *header, float *data) : ConstTrack(header, data) {}
  };
  // src: PDB 1.10.155 0x141648490 (accessTrack), with the body of the game's own copy
  Track accessTrack(int trackId) {
    return Track(&(m_tracks->m_trackHeaders[trackId]), reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset));
  }
};
// src: PDB 1.10.155 (class hkbGeneratorOutputUtils: normalizeTracks)
class hkbGeneratorOutputUtils {
public:
  static void normalizeTracks(hkReal *trackWeightSums, hkReal *sparseTrackWeights, hkbGeneratorOutput &output);
};

// src: PC_PDB_2019 0x14188ad30
void hkbGeneratorOutputUtils::normalizeTracks(hkReal *trackWeightSums, hkReal *sparseTrackWeights, hkbGeneratorOutput &output)
{
  const int numTracks = output.getNumTracks();
  for (int i = 0; i < numTracks; ++i) {
    if (output.trackExists(i)) {
      hkbGeneratorOutput::Track track = output.accessTrack(i);
      if (output.isValid(i) && trackWeightSums[i] != 0.0f) {
        if (track.isPalette() || track.isSparse()) {
          const int numData = track.m_header->m_numData;
          if (track.getType() == hkbGeneratorOutput::TRACK_TYPE_QSTRANSFORM) {
            hkQsTransformf *transforms = reinterpret_cast<hkQsTransformf *>(track.m_data);
            for (int j = 0; j < numData; ++j) {
              if (sparseTrackWeights[j] != 0.0f) {
                transforms[0].blendNormalize(sparseTrackWeights[j]);
                ++transforms;
              }
            }
          } else if (track.m_header->m_type == hkbGeneratorOutput::TRACK_TYPE_REAL) {
            float *data = reinterpret_cast<float *>(track.m_data);
            const int elems = track.m_header->m_elementSizeBytes >> 2;
            for (int j = 0; j < numData; ++j) {
              const float w = sparseTrackWeights[j];
              if (w != 0.0f) {
                const float scalar = 1.0f / w;
                for (int k = 0; k < elems; ++k) {
                  *data *= scalar;
                  ++data;
                }
              }
            }
          }
        } else if (track.m_header->m_type == hkbGeneratorOutput::TRACK_TYPE_REAL) {
          float *data = reinterpret_cast<float *>(track.m_data);
          const int numData = track.m_header->m_numData;
          const float scalar = 1.0f / trackWeightSums[i];
          for (int k = 0; k < numData; ++k) {
            if (data[k] != 3.40282e+38f)
              data[k] *= scalar;
          }
        }
      }
      if (track.isPalette() || track.isSparse())
        sparseTrackWeights += track.m_header->m_capacity;
    }
  }
}
}   // namespace f4m_14188ad30
