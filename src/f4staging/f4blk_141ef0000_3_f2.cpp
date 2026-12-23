// src/f4staging/f4blk_141ef0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ef39a0
namespace f4m_141ef39a0 {
class hkbCharacter;
class hkbNodeInfo;

class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding;
    const Binding* findBindingByMemberPath(const char* memberPath) const;
};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
    hkUint8 m_padModifier[3];
};

class hkbHandle : public hkReferencedObject
{
public:
    void* m_frame;
    void* m_rigidBody;
    void* m_character;
    hkInt16 m_animationBoneIndex;
};

class hkbEventPayload;

class hkbEventBase
{
public:
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkbSenseHandleModifier : public hkbModifier
{
public:
    struct Range
    {
        hkbEventProperty m_event;
        hkReal m_minDistance;
        hkReal m_maxDistance;
        hkBool m_ignoreHandle;
    };

    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkbHandle m_handle;
    hkVector4f m_sensorLocalOffset;
    hkArray<Range> m_ranges;
    hkRefPtr<hkbHandle> m_handleOut;
    hkRefPtr<hkbHandle> m_handleIn;
    hkStringPtr m_localFrameName;
    hkStringPtr m_sensorLocalFrameName;
    hkReal m_minDistance;
    hkReal m_maxDistance;
    hkReal m_distanceOut;
    hkUint32 m_collisionFilterInfo;
    hkInt16 m_sensorRagdollBoneIndex;
    hkInt16 m_sensorAnimationBoneIndex;
    hkInt8 m_sensingMode;
    hkBool m_extrapolateSensorPosition;
    hkBool m_keepFirstSensedHandle;
    hkBool m_foundHandleOut;
    hkReal m_timeSinceLastModify;
    int m_rangeIndexForEventToSendNextUpdate;
};

// src: PC_PDB_2019 0x141ef39a0
bool hkbSenseHandleModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    const hkbVariableBindingSet* bindingSet = m_variableBindingSet;
    const bool ragdollBoneSet = (m_sensorRagdollBoneIndex >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("sensorRagdollBoneIndex"));
    const bool animationBoneSet = (m_sensorAnimationBoneIndex >= 0) || (bindingSet && bindingSet->findBindingByMemberPath("sensorAnimationBoneIndex"));
    if (ragdollBoneSet)
    {
        if (animationBoneSet)
        {
            errorString = "You cannot specify both a ragdoll bone and an animation bone for sensing.";
            return false;
        }
    }
    else if (m_extrapolateSensorPosition)
    {
        errorString = "You can only extrapolate the sensor position when using a ragdoll bone for sensing.";
        return false;
    }
    for (int i = 0; i < m_ranges.getSize(); i++)
    {
        if (m_ranges[i].m_maxDistance < m_ranges[i].m_minDistance)
        {
            errorString = "The minimum distance between the sensor position and the sensed handle cannot be greater than the maximum distance.";
            return false;
        }
        if (m_ranges[i].m_maxDistance <= 0.0f)
        {
            errorString = "The maximum distance to a handle must be greater than zero.";
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141ef39a0

// @f4 0x141ef3ed0
namespace f4m_141ef3ed0 {
class hkbSenseHandleModifier {
public:
    struct Range {
        char m_event[0x10];
        hkReal m_minDistance;
        hkReal m_maxDistance;
        hkBool m_ignoreHandle;
        char pad[7];
    };
    char pad[0xa0];
    hkArray<Range> m_ranges;
    char pad1[0xd0 - 0xb0];
    hkReal m_minDistance;
    hkReal m_maxDistance;
    void computeMinAndMaxDistance(hkReal &minDistance, hkReal &maxDistance) const;
};

// src: PC_PDB_2019 0x141ef3ed0
void hkbSenseHandleModifier::computeMinAndMaxDistance(hkReal &minDistance, hkReal &maxDistance) const {
    maxDistance = m_maxDistance;
    minDistance = m_minDistance;
    const int numRanges = m_ranges.getSize();
    for (int i = 0; i < numRanges; i++) {
        if (m_ranges[i].m_maxDistance > maxDistance) {
            maxDistance = m_ranges[i].m_maxDistance;
        }
        if (m_ranges[i].m_minDistance < minDistance) {
            minDistance = m_ranges[i].m_minDistance;
        }
    }
}
}   // namespace f4m_141ef3ed0
