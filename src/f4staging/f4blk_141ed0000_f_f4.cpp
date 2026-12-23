// src/f4staging/f4blk_141ed0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141edf0c0
namespace f4m_141edf0c0 {
// src: Fallout 4 HKX reflection, hkbBindable, hkbNode and hkbModifier
class hkbVariableBindingSet;
class hkbHandle;
class hkbBindable : public hkReferencedObject {
protected:
    hkbVariableBindingSet* m_variableBindingSet;
    hkArray<void*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
protected:
    hkbNode(const hkbNode&);
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    void* m_nodeInfo;
};
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& mod) : hkbNode(mod), m_enable(mod.m_enable) {}
    hkBool m_enable;
    hkBool m_padModifier[3];
};

// src: Fallout 4 HKX reflection, hkbHandIkControlData version 2
struct hkbHandIkControlData {
    enum HandleChangeMode { HANDLE_CHANGE_MODE_ABRUPT, HANDLE_CHANGE_MODE_CONSTANT_VELOCITY };
    hkVector4 m_targetPosition;
    hkQuaternion m_targetRotation;
    hkVector4 m_targetNormal;
    hkbHandle* m_targetHandle;
    hkReal m_transformOnFraction;
    hkReal m_normalOnFraction;
    hkReal m_fadeInDuration;
    hkReal m_fadeOutDuration;
    hkReal m_extrapolationTimeStep;
    hkReal m_handleChangeSpeed;
    hkEnum<HandleChangeMode, hkInt8> m_handleChangeMode;
    hkBool m_fixUp;
};

class hkbHandIkControlsModifier : public hkbModifier {
public:
    struct Hand {
        hkbHandIkControlData m_controlData;
        hkInt32 m_handIndex;
        hkBool m_enable;
    };
protected:
    hkbHandIkControlsModifier(const hkbHandIkControlsModifier& mod);
    hkArray<Hand> m_hands;
};

static_assert(sizeof(hkbBindable)==0x30,"binding data");
static_assert(sizeof(hkbNode)==0x50,"node");
static_assert(sizeof(hkbModifier)==0x58,"modifier");
static_assert(sizeof(hkbHandIkControlData)==0x60,"control data");
static_assert(sizeof(hkbHandIkControlsModifier::Hand)==0x70,"hand");

// src: PC_PDB_2019 0x141edf0c0
hkbHandIkControlsModifier::hkbHandIkControlsModifier(const hkbHandIkControlsModifier& mod)
    : hkbModifier(mod)
{
    m_hands = mod.m_hands;
}
}   // namespace f4m_141edf0c0

// @f4 0x141edf8f0
namespace f4m_141edf8f0 {
class hkbCharacter;
class hkbHandle;

void FUN_1416550c0(void* dst, int c, int n);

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

template <typename T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int n) : m_n(n) { m_p = hkAllocateStack<T>(n); }
    ~hkLocalBuffer() { hkDeallocateStack<T>(m_p, m_n); }
    T* begin() { return m_p; }
    T& operator[](int i) { return m_p[i]; }

    T* m_p;
    int m_n;
};

struct hkbHandIkControlData
{
    hkVector4f m_targetPosition;
    hkQuaternionf m_targetRotation;
    hkVector4f m_targetNormal;
    hkRefPtr<hkbHandle> m_targetHandle;
    hkReal m_transformOnFraction;
    hkReal m_normalOnFraction;
    hkReal m_fadeInDuration;
    hkReal m_fadeOutDuration;
    hkReal m_extrapolationTimeStep;
    hkReal m_handleChangeSpeed;
    hkInt8 m_handleChangeMode;
    hkBool m_fixUp;
};

class hkbHandIkControlsModifier : public hkbModifier
{
public:
    struct Hand
    {
        hkbHandIkControlData m_controlData;
        int m_handIndex;
        hkBool m_enable;
    };

    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    hkArray<Hand> m_hands;
};

// src: PC_PDB_2019 0x141edf8f0
bool hkbHandIkControlsModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_hands.getSize() > 4)
    {
        errorString = "Too many hands.";
        return false;
    }
    hkLocalBuffer<hkBool> usedIndices(4);
    FUN_1416550c0(usedIndices.begin(), 0, 4);
    for (int i = 0; i < m_hands.getSize(); i++)
    {
        if (usedIndices[m_hands[i].m_handIndex])
        {
            errorString = "Each hand must have a unique index.";
            return false;
        }
        usedIndices[m_hands[i].m_handIndex] = true;
        if (m_hands[i].m_handIndex >= 4)
        {
            errorString = "Invalid hand index.";
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141edf8f0
