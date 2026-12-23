// src/f4staging/f4blk_140d90000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140d9cc00
namespace f4m_140d9cc00 {
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
};

class NiObjectNET : public NiObject {
    const char* name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
};

struct NiBound {
    NiPoint3 center;
    float radius;
};

struct __declspec(align(16)) NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

class NiAVObject : public NiObjectNET {
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    uint64_t userData;
    float fadeAmount;
    unsigned char lodState[4];

public:
    bool HasWorldBound() const
    {
        return 0.0f != worldBound.radius;
    }
    bool IsFadeNode() const { return (flags >> 14) & 1; }
};

template <class T> class NiPointer {
    T* object;

public:
    T* get() const { return object; }
};

template <class T> class NiTNewInterface;

template <class T, class Allocator> class NiTArray {
    T* data;
    uint16_t capacity, size, count, growBy;

public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return size; }
    const T& GetAt(unsigned int index) const { return data[index]; }
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};

class NiNode : public NiAVObject {
    NiTObjectArray<NiPointer<NiAVObject> > children;

public:
    unsigned int GetArrayCount() const { return children.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return children.GetAt(index).get(); }
};

class BSGeometrySegmentData {
public:
    unsigned int GetNumPrimitives(unsigned int segment, unsigned int subsegment) const;
};

class BSGeometry : public NiAVObject {
    struct SegmentDispatch {
        uintptr_t inheritedEntries[59];
        BSGeometrySegmentData* (*GetSegments)(BSGeometry*);
    };

public:
    BSGeometrySegmentData* GetSegments()
    {
        // The segment accessor follows the inherited scene and geometry virtuals.
        const SegmentDispatch* dispatch;
        memcpy(&dispatch, this, sizeof(dispatch));
        return dispatch->GetSegments(this);
    }
};

class Actor {
public:
    bool IsSkinnedToLimb(NiAVObject* object, unsigned char limb);
};

// src: PC_PDB_2019 0x140d9cc00
bool Actor::IsSkinnedToLimb(NiAVObject* object, unsigned char limb)
{
    if (!object)
        return false;

    if (BSGeometry* geometry = object->AsGeometry()) {
        if (BSGeometrySegmentData* segments = geometry->GetSegments()) {
            bool skinned = false;
            if (segments->GetNumPrimitives(limb, 0xff))
                skinned = true;
            return skinned;
        }
    } else if (NiNode* node = object->AsNode()) {
        if (node->HasWorldBound() && !(node->IsFadeNode() && node->AsFadeNode())) {
            for (unsigned int index = 0; index < node->GetArrayCount(); ++index) {
                if (IsSkinnedToLimb(node->GetAt(index), limb))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140d9cc00
