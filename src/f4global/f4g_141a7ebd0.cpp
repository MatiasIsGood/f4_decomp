#include "hkbContext.h"
#include "hkbGeneratorOutput.h"

template <class T> class hkFixedArray {
  protected:
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;

  public:
    T *begin() { return m_data; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
  public:
    explicit hkLocalBuffer(int count) {
        this->m_data = hkAllocateStack<T>(count);
        this->m_size = count;
    }
    ~hkLocalBuffer() { hkDeallocateStack(this->m_data.val(), this->m_size.val()); }
};

namespace hkbInternal {
struct lua_State;
}
struct hkaSkeleton : hkReferencedObject {
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<class hkaBone> m_bones;
};
class hkbRagdollInterface : public hkReferencedObject {
  public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface *clone() const = 0;
    virtual void scaleBy(float scale) = 0;
    virtual void *getRigidBodyOfBone(int index) const = 0;
    virtual void *getConstraintOfBone(int index) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton *getSkeleton() const = 0;
    virtual void setSkeleton(hkaSkeleton *) = 0;
    virtual void getPoseWorldSpace(hkQsTransformf *) const = 0;
    __forceinline void getPoseModelSpace(hkQsTransformf *pose, const hkQsTransformf &worldFromModel) const {
        getPoseWorldSpace(pose);
        const int numBones = getNumBones();

        hkQsTransformf modelFromWorld;
        modelFromWorld.setInverse(worldFromModel);
        for (int i = 0; i < numBones; ++i) {
            const hkQsTransformf &worldPose = pose[i];
            pose[i].setMul(modelFromWorld, worldPose);
        }
    }
    hkInt16 getNumBones() const { return static_cast<hkInt16>(getSkeleton()->m_bones.getSize()); }
};
struct hkbGeneratorOutput::Tracks {
    char masterHeader[0x10];
    struct TrackHeader {
        short capacity, numData, m_dataOffset;
    } m_trackHeaders[1];

    const hkQsTransformf &worldFromModel() const {
        return *reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<const char *>(this) +
                                                         m_trackHeaders[0].m_dataOffset);
    }
};
class hkbCharacter {
  public:
    char characterData[0x30];
    hkbGeneratorOutput *m_generatorOutput;
    char driverData[0x10];
    hkbRagdollInterface *m_ragdollInterface;
};
extern void FUN_1419fafb0(hkbInternal::lua_State *, int, const char *);
// The returned options pointer is passed as a context.
extern const hkbContext *FUN_1419fb100(hkbInternal::lua_State *);
// The returned object's first field is the character passed to the pose calculation.
extern const hkbContext *FUN_1419fb1b0(hkbInternal::lua_State *, const hkbContext *);
extern int FUN_1419faf40(hkbInternal::lua_State *, bool, const char *, ...);
extern int FUN_141a565d0(hkbInternal::lua_State *, int);
extern hkbPhysicsInterface *FUN_141720620(const hkbContext *);
extern float FUN_1418a8510(hkbPhysicsInterface *, const hkbRagdollInterface *, const hkQsTransformf *,
                           const hkQsTransformf &, hkVector4f &);
extern void FUN_1418a88f0(hkbPhysicsInterface *, const hkbRagdollInterface *, const hkQsTransformf *,
                          const hkQsTransformf &, int, int, float, hkVector4f &);
extern hkVector4f &FUN_1419fdd80(hkbInternal::lua_State *, const hkVector4f &);
extern const hkVector4f DAT_142e00ae0;
extern const char DAT_142e00a80[];
class hkbLuaUser {
    static int hklua_hkbGetRagdollBalanceErrorModelSpace(hkbInternal::lua_State *L);
};

// src: PC_PDB_2019 0x141a7ebd0
int hkbLuaUser::hklua_hkbGetRagdollBalanceErrorModelSpace(hkbInternal::lua_State *L) {
    FUN_1419fafb0(L, 3, "getRagdollBalanceErrorModelSpace");
    const hkbContext *options = FUN_1419fb100(L);
    const hkbContext *context = FUN_1419fb1b0(L, options);
    hkbRagdollInterface *ragdoll = context->m_character->m_ragdollInterface;
    hkbGeneratorOutput *output = context->m_character->m_generatorOutput;
    FUN_1419faf40(L, ragdoll != 0, DAT_142e00a80);
    int leftFoot = FUN_141a565d0(L, 1);
    int rightFoot = FUN_141a565d0(L, 2);
    int upAxis = FUN_141a565d0(L, 3);
    hkLocalBuffer<hkQsTransformf> pose(ragdoll->getNumBones());
    hkQsTransformf *bones = pose.begin();
    ragdoll->getPoseModelSpace(bones, output->m_tracks->worldFromModel());
    hkVector4f goalCom, com;
    FUN_1418a8510(FUN_141720620(context), ragdoll, bones, output->m_tracks->worldFromModel(), com);
    FUN_1418a88f0(FUN_141720620(context), ragdoll, bones, output->m_tracks->worldFromModel(), leftFoot,
                  rightFoot, 0.5f, goalCom);
    hkVector4f offset, worldOffset;
    offset = DAT_142e00ae0;
    worldOffset.setRotatedDir(output->m_tracks->worldFromModel().m_rotation, offset);
    goalCom.add(worldOffset);
    hkVector4f planarCom = com;
    hkVector4f planarGoal = goalCom;
    planarCom(upAxis) = 0.0f;
    planarGoal(upAxis) = 0.0f;
    hkVector4f error, modelError;
    error.setSub(planarCom, planarGoal);
    modelError.setRotatedInverseDir(output->m_tracks->worldFromModel().m_rotation, error);
    FUN_1419fdd80(L, modelError);
    return 1;
}
