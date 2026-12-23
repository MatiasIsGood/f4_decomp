// src/f4staging/f4blk_141ed0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141ed8a80
namespace f4m_141ed8a80 {
class hkbNode : public hkReferencedObject {
protected:
  hkbNode(const hkbNode &);
  char nodeState[64];
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  char m_padModifier[7];
  virtual ~hkbModifier();
  hkbModifier(const hkbModifier &mod) : hkbNode(mod), m_enable(mod.m_enable) {}
};
struct hkbFootIkGains {
  float m_onOffGain;
  float m_groundAscendingGain;
  float m_groundDescendingGain;
  float m_footPlantedGain;
  float m_footRaisedGain;
  float m_footLockingGain;
  float m_worldFromModelFeedbackGain;
  float m_errorUpDownBias;
  float m_alignWorldFromModelGain;
  float m_hipOrientationGain;
  float m_maxKneeAngleDifference;
  float m_ankleOrientationGain;
  hkbFootIkGains()
      : m_onOffGain(0.2f), m_groundAscendingGain(1.0f),
        m_groundDescendingGain(1.0f), m_footPlantedGain(1.0f),
        m_footRaisedGain(1.0f), m_footLockingGain(1.0f),
        m_worldFromModelFeedbackGain(0.0f), m_errorUpDownBias(1.0f),
        m_alignWorldFromModelGain(0.0f), m_hipOrientationGain(0.0f),
        m_maxKneeAngleDifference(0.0f), m_ankleOrientationGain(0.5f) {}
};
class hkbFootIkModifier : public hkbModifier {
public:
  struct Leg {
    hkQsTransformf m_originalAnkleTransformMS;
    hkVector4f m_kneeAxisLS, m_footEndLS;
    struct Event {
      int m_id;
      hkRefPtr<hkReferencedObject> m_payload;
    } m_ungroundedEvent;
    float m_footPlantedAnkleHeightMS, m_footRaisedAnkleHeightMS,
        m_maxAnkleHeightMS, m_minAnkleHeightMS, m_maxKneeAngleDegrees,
        m_minKneeAngleDegrees, m_verticalError;
    short m_hipIndex, m_kneeIndex, m_ankleIndex;
    hkBool m_hitSomething, m_isPlantedMS, m_isOriginalAnkleTransformMSSet;
    Leg(const Leg &);
    Leg &operator=(const Leg &);
  };
  struct InternalLegData {};
  hkbFootIkGains m_gains;
  hkArray<Leg> m_legs;
  float m_raycastDistanceUp;
  float m_raycastDistanceDown;
  float m_originalGroundHeightMS;
  float m_errorOut;
  float m_verticalOffset;
  unsigned int m_collisionFilterInfo;
  float m_forwardAlignFraction;
  float m_sidewaysAlignFraction;
  float m_sidewaysSampleWidth;
  hkBool m_useTrackData;
  hkBool m_lockFeetWhenPlanted;
  hkBool m_useCharacterUpVector;
  hkBool m_keepSourceFootEndAboveGround;
  hkInt8 m_alignMode;
  hkArray<InternalLegData> m_internalLegData;
  float m_prevIsFootIkEnabled;
  hkBool m_isSetUp, m_isGroundPositionValid;
  virtual ~hkbFootIkModifier();

protected:
  hkbFootIkModifier(const hkbFootIkModifier &mod);
};
extern void FUN_1416550a0(void *, const void *, int);

// src: PC_PDB_2019 0x141ed8a80
hkbFootIkModifier::hkbFootIkModifier(const hkbFootIkModifier &mod)
    : hkbModifier(mod), m_prevIsFootIkEnabled(0), m_isSetUp(false) {
  m_gains = mod.m_gains;
  m_legs = mod.m_legs;
  FUN_1416550a0(&m_raycastDistanceUp, &mod.m_raycastDistanceUp, 41);
}
}   // namespace f4m_141ed8a80

// @f4 0x141ed8d40
namespace f4m_141ed8d40 {
// src: PC_PDB_2019 0x141ed8d40

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkbNode : public hkReferencedObject {
public:
    virtual ~hkbNode();
    uint8_t unk10[0x78];
};

struct FootIkElem90 {
    uint8_t unk00[0x58];
    hkRefPtr<hkReferencedObject> m_unk58;
    uint8_t unk60[0x30];
};

struct FootIkElem20 {
    uint8_t unk00[0x10];
    hkBaseObject* m_unk10;
    uint8_t unk18[0x08];
};

class hkbFootIkModifier : public hkbNode {
public:
    virtual ~hkbFootIkModifier();
    hkObjArray<FootIkElem90> m_unk88;    // +0x88
    uint8_t unk98[0x30];                 // +0x98
    hkPodArray<FootIkElem20> m_unkC8;    // +0xc8
};

hkbFootIkModifier::~hkbFootIkModifier() {
    for (int32_t i = 0; i < m_unkC8.m_size; ++i) {
        delete m_unkC8.m_data[i].m_unk10;
    }
}
}   // namespace f4m_141ed8d40
