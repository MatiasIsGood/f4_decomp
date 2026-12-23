// src/f4staging/f4blk_141a80000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a895b0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141a895b0 {
#define g_vectorfConstants DAT_143828450

class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbBehaviorGraph;

class hkbContext {
public:
  hkbContext(hkbCharacter *character, hkbPhysicsInterface *physicsInterface = 0,
             hkbAttachmentManager *attachmentManager = 0) throw();
  ~hkbContext() throw();
private:
  char m_data[0x58];
};

class hkbGeneratorOutput {
public:
  struct OutputSetup {
    int m_numPoseLocal;
    int m_a, m_b, m_c, m_d;
    int m_numTracks;
    hkArray<int> m_extra;
    int m_e;
    OutputSetup() throw() : m_numPoseLocal(0), m_a(0), m_b(0), m_c(0), m_d(0), m_numTracks(0), m_e(0) {}
  };
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags, m_type;
  };
  struct Tracks {
    hkInt32 m_numBytes, m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  hkbGeneratorOutput(const OutputSetup &setup) throw();
  ~hkbGeneratorOutput() throw() {
    if (m_deleteTracks) {
      void *p = m_tracks;
      hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
    }
  }
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  Tracks *m_tracks;
  bool m_deleteTracks;
};

struct hkaSkeletonX { char pad[0x18]; const short *m_parentIndices; };
struct hkbCharacterSetupX { char pad[0x20]; hkaSkeletonX *m_skeleton; };

extern void FUN_14173c880(hkbBehaviorGraph *self, class hkbContext const &context, class hkbGeneratorOutput &output, bool setCharacterPose, float timeOffset, bool doUpdateActiveNodesFirst) throw();
extern void FUN_1418853d0(int boneIndex, short const *parentIndices, class hkQsTransformf const *poseLocal, class hkQsTransformf &boneModelOut) throw();

class hkbPosePredictionUtils {
public:
  static void predictWorldFromModelWithBone(const hkbCharacter &character, hkReal timeOffset,
                                            hkQsTransformf &predictedWorldFromModel, hkInt32 boneIndex,
                                            hkQsTransformf *boneFromModel);
};

class hkbCharacter {
public:
  char pad0[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  char pad1[0x40];
  hkbCharacterSetupX *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
};

// src: PC_PDB_2019 0x141a895b0
void hkbPosePredictionUtils::predictWorldFromModelWithBone(const hkbCharacter &character, hkReal timeOffset,
                                                           hkQsTransformf &predictedWorldFromModel,
                                                           hkInt32 boneIndex, hkQsTransformf *boneFromModel) {
  const hkbGeneratorOutput *current = character.m_generatorOutput;
  int numPoseLocal = current->hasTrack(2) ? current->m_tracks->m_trackHeaders[2].m_numData : 0;
  int numTracks = 2;
  if (!boneFromModel)
    numPoseLocal = 0;
  else if (boneIndex >= 0)
    numTracks = 3;
  hkbContext context(const_cast<hkbCharacter *>(&character), 0, 0);
  hkbGeneratorOutput::OutputSetup setup;
  setup.m_numPoseLocal = numPoseLocal;
  setup.m_numTracks = numTracks;
  hkbGeneratorOutput output(setup);
  FUN_14173c880(character.m_behaviorGraph, context, output, false, timeOffset, false);
  predictedWorldFromModel = *reinterpret_cast<const hkQsTransformf *>(
      reinterpret_cast<const char *>(output.m_tracks) + output.m_tracks->m_trackHeaders[0].m_dataOffset);
  if (boneFromModel) {
    if (boneIndex >= 0 && output.hasTrack(2)) {
      FUN_1418853d0(boneIndex, character.m_setup->m_skeleton->m_parentIndices,
                    reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<const char *>(output.m_tracks) +
                                                             output.m_tracks->m_trackHeaders[2].m_dataOffset),
                    *boneFromModel);
    } else {
      boneFromModel->setIdentity();
    }
  }
}
}   // namespace f4m_141a895b0
#pragma pop_macro("g_vectorfConstants")
