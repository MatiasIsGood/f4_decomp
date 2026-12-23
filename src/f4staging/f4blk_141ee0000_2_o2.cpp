// src/f4staging/f4blk_141ee0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ee22a0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141ee22a0 {
// Bind Havok's SIMD constants to the table used by this unit.
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

class hkbCharacter;

class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding;
    const Binding* findBindingByMemberPath(const char* memberPath) const;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();

protected:
    const hkbVariableBindingSet* getVariableBindingSet() const { return m_variableBindingSet.val(); }

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    unsigned char m_bindableState[0x18];
};

class hkbNode : public hkbBindable
{
public:
    virtual ~hkbNode();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

private:
    unsigned char m_nodeState[0x20];
};

class hkbModifier : public hkbNode
{
public:
    virtual ~hkbModifier();

private:
    bool m_enable;
};

class hkbHandIkModifier : public hkbModifier
{
public:
    virtual ~hkbHandIkModifier();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    struct Hand
    {
        hkVector4 m_elbowAxisLS;
        hkVector4 m_backHandNormalLS;
        hkVector4 m_handOffsetLS;
        hkQuaternion m_handOrientationOffsetLS;
        hkReal m_maxElbowAngleDegrees;
        hkReal m_minElbowAngleDegrees;
        hkInt16 m_shoulderIndex;
        hkInt16 m_shoulderSiblingIndex;
        hkInt16 m_elbowIndex;
        hkInt16 m_elbowSiblingIndex;
        hkInt16 m_wristIndex;
        bool m_enforceEndPosition;
        bool m_enforceEndRotation;
        hkStringPtr m_localFrameName;
    };

private:
    enum { MAX_HANDS = 4 };
    hkArray<Hand> m_hands;
    unsigned char m_internalState[0x18];
};

// src: PC_PDB_2019 0x141ee22a0
bool hkbHandIkModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_hands.getSize() > MAX_HANDS) {
        errorString = "You have exceeded the maximum number of hands.";
        return false;
    }

    const hkbVariableBindingSet* bindingSet = getVariableBindingSet();
    for (int handIndex = 0; handIndex < m_hands.getSize(); ++handIndex) {
        char shoulderPath[32];
        char elbowPath[32];
        char wristPath[32];
        hkString::sprintf(shoulderPath, "hands:%d/shoulderIndex", handIndex);
        hkString::sprintf(elbowPath, "hands:%d/elbowIndex", handIndex);
        hkString::sprintf(wristPath, "hands:%d/wristIndex", handIndex);

        const bool hasShoulder = m_hands[handIndex].m_shoulderIndex >= 0 ||
                                 (bindingSet && bindingSet->findBindingByMemberPath(shoulderPath));
        const bool hasElbow = m_hands[handIndex].m_elbowIndex >= 0 ||
                              (bindingSet && bindingSet->findBindingByMemberPath(elbowPath));
        const bool hasWrist = m_hands[handIndex].m_wristIndex >= 0 ||
                              (bindingSet && bindingSet->findBindingByMemberPath(wristPath));
        if (!hasShoulder || !hasElbow || !hasWrist) {
            errorString = "You must specify all three bone indices.";
            return false;
        }

        const Hand& hand = m_hands[handIndex];
        if (hand.m_shoulderIndex >= 0 && hand.m_elbowIndex >= 0 && hand.m_wristIndex >= 0) {
            if (hand.m_shoulderIndex == hand.m_elbowIndex || hand.m_shoulderIndex == hand.m_wristIndex ||
                hand.m_elbowIndex == hand.m_wristIndex) {
                errorString = "You must specify unique bone indices for the three bones.";
                return false;
            }
        }
        if (!hand.m_elbowAxisLS.isNormalized<3>()) {
            errorString = "Elbow axis must be normalized.";
            return false;
        }
        if (!hand.m_backHandNormalLS.isNormalized<3>()) {
            errorString = "Back hand normal must be normalized.";
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141ee22a0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ee2590
namespace f4m_141ee2590 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ee1cc0(uint64_t, uint64_t);

void FUN_141ee2590(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x80));
  if (value1 == 0) {
    return;
  }
  FUN_141ee1cc0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ee2590
