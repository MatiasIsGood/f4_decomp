// src/f4staging/f4blk_141ef0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ef4df0
namespace f4m_141ef4df0 {
class hkbCharacter;
class hkLocalFrame;
struct hkbHandle : hkReferencedObject {
    const hkLocalFrame* m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter* m_character;
    short m_animationBoneIndex;

    __forceinline void clear() {
        m_frame = 0;
        m_rigidBody = static_cast<hkReferencedObject*>(0);
        m_character = 0;
        m_animationBoneIndex = -1;
    }
};
struct hkbSenseHandleModifier {
    struct EventProperty {
        int m_id;
        hkRefPtr<hkReferencedObject> m_payload;
    };
    struct Range {
        EventProperty m_event;
        float m_minDistance, m_maxDistance;
        hkBool m_ignoreHandle;
    };
    char m_modifier[88];
    hkbHandle m_handle;
    hkVector4f m_sensorLocalOffset;
    hkArray<Range> m_ranges;
    hkRefPtr<hkbHandle> m_handleOut, m_handleIn;
    hkStringPtr m_localFrameName, m_sensorLocalFrameName;
    float m_minDistance, m_maxDistance, m_distanceOut;
    unsigned m_collisionFilterInfo;
    short m_sensorRagdollBoneIndex, m_sensorAnimationBoneIndex;
    char m_sensingMode;
    hkBool m_extrapolateSensorPosition, m_keepFirstSensedHandle, m_foundHandleOut;
    float m_timeSinceLastModify;
    int m_rangeIndexForEventToSendNextUpdate;
private:
    void setOutputProperties();
};

// src: PC_PDB_2019 0x141ef4df0
void hkbSenseHandleModifier::setOutputProperties() {
    if (!m_handle.m_rigidBody && !m_handle.m_character) {
        if (m_handleOut) m_handleOut->clear();
        m_foundHandleOut = false;
        return;
    }
    if (m_handleOut) {
        hkbHandle& output = *m_handleOut;
        output.m_frame = m_handle.m_frame;
        output.m_rigidBody = m_handle.m_rigidBody;
        output.m_character = m_handle.m_character;
        output.m_animationBoneIndex = m_handle.m_animationBoneIndex;
    }
    m_foundHandleOut = true;
    const int rangeCount = m_ranges.getSize();
    for (int rangeIndex = 0; rangeIndex < rangeCount; ++rangeIndex) {
        if (m_distanceOut > m_ranges[rangeIndex].m_minDistance && m_distanceOut <= m_ranges[rangeIndex].m_maxDistance) {
            m_rangeIndexForEventToSendNextUpdate = rangeIndex;
            if (m_ranges[m_rangeIndexForEventToSendNextUpdate].m_ignoreHandle) {
                if (m_handleOut) m_handleOut->clear();
                m_foundHandleOut = false;
            }
            break;
        }
    }
}
}   // namespace f4m_141ef4df0
