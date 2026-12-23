// src/f4staging/f4blk_141f60000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f690f0
namespace f4m_141f690f0 {
class hkaSkeleton final : public hkReferencedObject { public: char m_skeleton[0x18]; hkArray<short> m_parentIndices; };
struct hkbCharacterSetup { char m_prefix[32]; hkRefPtr<hkaSkeleton> m_animationSkeleton; };
class hkbCharacter { public: char m_header[0x78]; hkbCharacterSetup* m_setup; };
struct hkbBoneIndexArray { char m_header[0x30]; hkArray<short> m_boneIndices; };
class BSLimbCycleModifier {
    char m_modifier[0x50]; hkbBoneIndexArray* m_limbBoneIndexA;
public: virtual bool isValid(const hkbCharacter*, hkStringPtr&) const;
};
extern const char DAT_142ea5350[], DAT_142ea53b0[], DAT_142ea5400[];
class hkaSkeletonUtils { public: static void getDescendants(const hkaSkeleton&,short,hkArray<short>&,bool); };
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
// src: PC_PDB_2019 0x141f690f0
bool BSLimbCycleModifier::isValid(const hkbCharacter* character,hkStringPtr& errorString) const {
    if (character) {
        if (character->m_setup && character->m_setup->m_animationSkeleton &&
            character->m_setup->m_animationSkeleton->m_parentIndices.getSize()>0 && m_limbBoneIndexA) {
            hkRefPtr<hkaSkeleton> skeleton=character->m_setup->m_animationSkeleton;
            int count=-1;
            bool valid=true;
            for (int i=0;valid && i<m_limbBoneIndexA->m_boneIndices.getSize();++i) {
                short bone=m_limbBoneIndexA->m_boneIndices[i];
                if (bone>0 && bone<skeleton->m_parentIndices.getSize()) {
                    hkLocalArray<short> boneOutA(0);
                    hkaSkeletonUtils::getDescendants(*skeleton,bone,boneOutA,true);
                    if (count==-1) count=boneOutA.getSize();
                    else if (!(valid=count==boneOutA.getSize())) errorString.printf(DAT_142ea5350);
                } else {
                    valid=false; errorString.printf(DAT_142ea53b0);
                }
            }
        } else errorString.printf(DAT_142ea5400);
    }
    return errorString.getLength()==0;
}
}   // namespace f4m_141f690f0

// @f4 0x141f69370
namespace f4m_141f69370 {
extern void FUN_1416550a0(void *dst, const void *src, int bytes);
class hkaSkeleton : public hkReferencedObject {};
class hkbCharacterSetup {
public:
  char m_data[32];
  hkRefPtr<hkaSkeleton> m_animationSkeleton;
};
class hkbCharacter {
public:
  char m_drivers[120];
  hkbCharacterSetup *m_setup;
};
class hkbContext {
public:
  hkbCharacter *m_character;
};
class hkbBoneIndexArray : public hkReferencedObject {
public:
  char m_bindings[32];
  hkArray<short> m_boneIndices;
};
class BSLimbCycleModifier : public hkReferencedObject {
public:
  char modifierData[72];
  hkRefPtr<hkbBoneIndexArray> m_limbBoneIndexA;
  char m_events[48];
  hkArray<hkArray<short>> m_boneChainIndexA;
  short m_iFrontIndex;
  virtual void modify(const hkbContext &, class hkbGeneratorOutput &);
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
class hkbGeneratorOutput {
public:
  enum StandardTracks {
    TRACK_WORLD_FROM_MODEL,
    TRACK_EXTRACTED_MOTION,
    TRACK_POSE
  };

  struct TrackHeader {
    hkInt16 m_capacity;
    hkInt16 m_numData;
    hkInt16 m_dataOffset;
    hkInt16 m_elementSizeBytes;
    hkFloat32 m_onFraction;
    enum TrackFlags { Disabled = 16 };
    hkFlags<TrackFlags, hkInt8> m_flags;
    hkInt8 m_type;
  };
  struct Tracks {
    int m_numBytes;
    int m_numTracks;
    char m_masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  };

  __forceinline bool trackExists(int trackId) const {
    return (m_tracks->m_numTracks > trackId) &&
           m_tracks->m_trackHeaders[trackId].m_flags.noneIsSet(
               TrackHeader::Disabled);
  }
  __forceinline hkQsTransformf *accessTrackDataQsTransform(int trackId) {
    return reinterpret_cast<hkQsTransformf *>(
        reinterpret_cast<char *>(m_tracks) +
        m_tracks->m_trackHeaders[trackId].m_dataOffset);
  }
  __forceinline int getNumPoseLocal() const {
    if (trackExists(TRACK_POSE)) {
      return m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
    }
    return 0;
  }
  Tracks *m_tracks;
};

// src: PC_PDB_2019 0x141f69370
void BSLimbCycleModifier::modify(const hkbContext &context,
                                 hkbGeneratorOutput &inOut) {
  hkRefPtr<hkaSkeleton> skeleton =
      context.m_character->m_setup
          ? context.m_character->m_setup->m_animationSkeleton
          : hkRefPtr<hkaSkeleton>();
  if (inOut.accessTrackDataQsTransform(hkbGeneratorOutput::TRACK_POSE) &&
      skeleton && m_limbBoneIndexA &&
      m_limbBoneIndexA->m_boneIndices.getSize() > 0 && m_iFrontIndex &&
      inOut.getNumPoseLocal() >= m_limbBoneIndexA->m_boneIndices.getSize()) {
    hkLocalArray<hkQsTransformf> tempQsA(inOut.getNumPoseLocal());
    tempQsA.setSize(inOut.getNumPoseLocal());
    FUN_1416550a0(
        tempQsA.begin(),
        inOut.accessTrackDataQsTransform(hkbGeneratorOutput::TRACK_POSE),
        inOut.getNumPoseLocal() * sizeof(hkQsTransformf));
    for (int i = 0; i < m_limbBoneIndexA->m_boneIndices.getSize(); ++i) {
      int dest =
          m_iFrontIndex + i < m_limbBoneIndexA->m_boneIndices.getSize()
              ? m_iFrontIndex + i
              : m_iFrontIndex - m_limbBoneIndexA->m_boneIndices.getSize() + i;
      int count = hkMath::min2(m_boneChainIndexA[dest].getSize(),
                               m_boneChainIndexA[i].getSize());
      for (int j = 0; j < count; ++j) {
        if (m_boneChainIndexA[dest][j] < inOut.getNumPoseLocal() &&
            m_boneChainIndexA[i][j] < inOut.getNumPoseLocal())
          inOut.accessTrackDataQsTransform(
              hkbGeneratorOutput::TRACK_POSE)[m_boneChainIndexA[dest][j]] =
              tempQsA[m_boneChainIndexA[i][j]];
      }
    }
  }
}
}   // namespace f4m_141f69370

// @f4 0x141f69940
namespace f4m_141f69940 {
class hkaSkeleton : public hkReferencedObject {};
class hkbCharacterSetup {public: char m_data[32]; hkRefPtr<hkaSkeleton> m_animationSkeleton;};
class hkbCharacter {public: char m_drivers[120]; hkbCharacterSetup* m_setup;};
class hkbContext {public: hkbCharacter* m_character;};
class hkbBoneIndexArray : public hkReferencedObject {public: char m_bindings[32]; hkArray<short> m_boneIndices;};
class hkaSkeletonUtils {public: static void getDescendants(const hkaSkeleton&,short,hkArray<short>&,bool);};
class BSLimbCycleModifier : public hkReferencedObject {
public:
    char modifierData[72];
    hkRefPtr<hkbBoneIndexArray> m_limbBoneIndexA;
    char m_events[48];
    hkArray<hkArray<short> > m_boneChainIndexA;
    virtual void activate(const hkbContext&);
};
// src: PC_PDB_2019 0x141f69940
void BSLimbCycleModifier::activate(const hkbContext& arContext) {
    hkRefPtr<hkaSkeleton> skeleton = arContext.m_character->m_setup ? arContext.m_character->m_setup->m_animationSkeleton : hkRefPtr<hkaSkeleton>();
    if (skeleton && m_limbBoneIndexA) {
        m_boneChainIndexA.setSize(m_limbBoneIndexA->m_boneIndices.getSize());
        for(int i=0;i<m_boneChainIndexA.getSize();++i)
            hkaSkeletonUtils::getDescendants(*skeleton,m_limbBoneIndexA->m_boneIndices[i],m_boneChainIndexA[i],true);
    }
}
}   // namespace f4m_141f69940
