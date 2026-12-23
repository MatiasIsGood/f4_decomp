// src/f4staging/f4blk_1419f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419f9080
namespace f4m_1419f9080 {
// src: PC_PDB_2019 0x1419f9080 (hkbLuaBase::hklua_hkbGetBoneLocalSpace, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the local-space transform of a bone from the generator output the script is working on, or the
// identity when that output has no valid pose track.

namespace hkbInternal
{
    struct lua_State;
}

class hkaSkeleton;

// src: Havok (hkQsTransformf)
class hkQsTransformf
{
public:
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

// The identity transform.  src: Havok (hkQsTransformf::getIdentity)
extern const hkQsTransformf DAT_1438314c0;

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    // src: Havok (hkbGeneratorOutput::TrackHeader)
    struct TrackHeader
    {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        signed char m_flags;       // 0c
        signed char m_type;        // 0d
    };

    // src: Havok (hkbGeneratorOutput::TrackMasterHeader)
    struct TrackMasterHeader
    {
        int m_numBytes;            // 00
        int m_numTracks;           // 04
        signed char m_unused[8];   // 08
    };

    // src: Havok (hkbGeneratorOutput::Tracks)
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    // 0x10: the track holds no valid data.  src: reasoned (the pose is used only when it is clear)
    enum { TRACK_FLAG_INVALID = 0x10 };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track
            && !(m_tracks->m_trackHeaders[track].m_flags & TRACK_FLAG_INVALID);
    }

    const hkQsTransformf* getPoseLocal() const
    {
        return (const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    Tracks* m_tracks;   // 00
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbGetBoneLocalSpace(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* options);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* options);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argIndex, const hkaSkeleton* skeleton, bool allowNone, const hkbGeneratorOutput* output);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& transform);
};

int hkbLuaBase::hklua_hkbGetBoneLocalSpace(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);

    if (output->isValid(hkbGeneratorOutput::TRACK_POSE))
    {
        checkNumArgs(L, 1, "getBoneLocalSpace");
        const hkaSkeleton* skeleton = accessSkeleton(L, options);
        int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
        hkQsTransform_push(L, output->getPoseLocal()[boneIndex]);
    }
    else
    {
        hkQsTransform_push(L, DAT_1438314c0);
    }
    return 1;
}
}   // namespace f4m_1419f9080

// @f4 0x1419f9140
namespace f4m_1419f9140 {
// src: PC_PDB_2019 0x1419f9140 (hkbLuaBase::hklua_hkbSetBoneLocalSpace, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: sets the local-space transform of a bone in the generator output the script is working on, when that
// output has a valid pose track.

namespace hkbInternal
{
    struct lua_State;
}

class hkaSkeleton;

// src: Havok (hkQsTransformf)
// src: Havok (hkVector4f)
class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// src: Havok (hkQuaternionf)
class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

// src: Havok (hkQsTransformf)
class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    // src: Havok (hkbGeneratorOutput::TrackHeader)
    struct TrackHeader
    {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        signed char m_flags;       // 0c
        signed char m_type;        // 0d
    };

    // src: Havok (hkbGeneratorOutput::TrackMasterHeader)
    struct TrackMasterHeader
    {
        int m_numBytes;            // 00
        int m_numTracks;           // 04
        signed char m_unused[8];   // 08
    };

    // src: Havok (hkbGeneratorOutput::Tracks)
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    // 0x10: the track holds no valid data.  src: reasoned (the pose is used only when it is clear)
    enum { TRACK_FLAG_INVALID = 0x10 };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track
            && !(m_tracks->m_trackHeaders[track].m_flags & TRACK_FLAG_INVALID);
    }

    hkQsTransformf* accessPoseLocal()
    {
        return (hkQsTransformf*)((char*)m_tracks + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    Tracks* m_tracks;   // 00
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbSetBoneLocalSpace(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* options);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* options);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argIndex, const hkaSkeleton* skeleton, bool allowNone, const hkbGeneratorOutput* output);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int index);
};

int hkbLuaBase::hklua_hkbSetBoneLocalSpace(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);

    if (output->isValid(hkbGeneratorOutput::TRACK_POSE))
    {
        checkNumArgs(L, 2, "setBoneLocalSpace");
        const hkaSkeleton* skeleton = accessSkeleton(L, options);
        int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
        const hkQsTransformf& transform = hkQsTransform_check(L, 2);
        output->accessPoseLocal()[boneIndex] = transform;
    }
    return 0;
}
}   // namespace f4m_1419f9140

// @f4 0x1419f9210
namespace f4m_1419f9210 {
namespace hkbInternal {
struct lua_State;
}

class hkaSkeleton;
class hkbGeneratorOutput;

class hkQsTransformf
{
public:
    float data[12];
};

class hkbLuaBase
{
public:
    class LuaOptions;
private:
    static int hklua_hkbGetBoneModelSpace(hkbInternal::lua_State* L);
    static int hklua_error(hkbInternal::lua_State* L, bool cond, const char* fmt, ...);
    static void checkNumArgs(hkbInternal::lua_State* L, int n, const char* name);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* o);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* o);
    static hkQsTransformf* getLocalPose(hkbInternal::lua_State* L, hkbGeneratorOutput* out);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int idx, const hkaSkeleton* s, bool b, const hkbGeneratorOutput* out);
    static void getBoneModelSpaceInternal(int boneIndex, const hkaSkeleton* s, const hkQsTransformf* localPose, hkQsTransformf& out);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& t);
};

// src: PC_PDB_2019 0x1419f9210
int hkbLuaBase::hklua_hkbGetBoneModelSpace(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "getBoneModelSpace");
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);
    const hkaSkeleton* skeleton = accessSkeleton(L, options);
    int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
    hkQsTransformf* localPose = getLocalPose(L, output);
    hklua_error(L, localPose != 0, "Local pose is not available.");
    hkQsTransformf boneMS;
    getBoneModelSpaceInternal(boneIndex, skeleton, localPose, boneMS);
    hkQsTransform_push(L, boneMS);
    return 1;
}
}   // namespace f4m_1419f9210

// @f4 0x1419f92f0
namespace f4m_1419f92f0 {
namespace hkbInternal {
struct lua_State;
}

class hkbGeneratorOutput;

class hkaSkeleton : public hkReferencedObject {
public:
    const char* m_name;
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;
};

class hkbLuaBase {
    class LuaOptions;

    static void checkNumArgs(hkbInternal::lua_State* L, int count, const char* name);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static hkbGeneratorOutput* accessGeneratorOutput(hkbInternal::lua_State* L, const LuaOptions* options);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const LuaOptions* options);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argument, const hkaSkeleton* skeleton,
                                      bool requirePose, const hkbGeneratorOutput* output);
    static hkQsTransformf& hkQsTransform_check(hkbInternal::lua_State* L, int argument);
    static hkQsTransformf* getLocalPose(hkbInternal::lua_State* L, hkbGeneratorOutput* output);
    static void getBoneModelSpaceInternal(int boneIndex, const hkaSkeleton* skeleton,
                                          const hkQsTransformf* pose, hkQsTransformf& transform);

    static int hklua_hkbSetBoneModelSpace(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419f92f0
int hkbLuaBase::hklua_hkbSetBoneModelSpace(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 2, "setBoneModelSpace");
    const LuaOptions* options = getOptions(L);
    hkbGeneratorOutput* output = accessGeneratorOutput(L, options);
    const hkaSkeleton* skeleton = accessSkeleton(L, options);
    const int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, output);
    const hkQsTransformf& boneMS = hkQsTransform_check(L, 2);
    hkQsTransformf* pose = getLocalPose(L, output);

    hkQsTransformf parentMS;
    getBoneModelSpaceInternal(skeleton->m_parentIndices[boneIndex], skeleton, pose, parentMS);
    hkQsTransformf boneLocal;
    boneLocal.setMulInverseMul(parentMS, boneMS);
    pose[boneIndex] = boneLocal;
    return 0;
}
}   // namespace f4m_1419f92f0

// @f4 0x1419f9540
namespace f4m_1419f9540 {
// src: PC_PDB_2019 0x1419f9540 (hkbLuaBase::hklua_hkbGetOldBoneLocalSpace, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the local-space transform of a bone from the character's previous pose output, or the identity
// when that output has no valid pose track.

namespace hkbInternal
{
    struct lua_State;
}

class hkaSkeleton;

// src: Havok (hkQsTransformf)
class hkQsTransformf
{
public:
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

// The identity transform.  src: Havok (hkQsTransformf::getIdentity)
extern const hkQsTransformf DAT_1438314c0;

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    // src: Havok (hkbGeneratorOutput::TrackHeader)
    struct TrackHeader
    {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        signed char m_flags;       // 0c
        signed char m_type;        // 0d
    };

    // src: Havok (hkbGeneratorOutput::TrackMasterHeader)
    struct TrackMasterHeader
    {
        int m_numBytes;            // 00
        int m_numTracks;           // 04
        signed char m_unused[8];   // 08
    };

    // src: Havok (hkbGeneratorOutput::Tracks)
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    // 0x10: the track holds no valid data.  src: reasoned (the pose is used only when it is clear)
    enum { TRACK_FLAG_INVALID = 0x10 };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track
            && !(m_tracks->m_trackHeaders[track].m_flags & TRACK_FLAG_INVALID);
    }

    const hkQsTransformf* getPoseLocal() const
    {
        return (const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    Tracks* m_tracks;   // 00
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    char unk00[0x30];
    hkbGeneratorOutput* m_generatorOutput;   // 30
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbGetOldBoneLocalSpace(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const hkbCharacter* character);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argIndex, const hkaSkeleton* skeleton, bool allowNone, const hkbGeneratorOutput* output);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& transform);
};

int hkbLuaBase::hklua_hkbGetOldBoneLocalSpace(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    const hkbCharacter* character = accessCharacter(L, options);

    if (character->m_generatorOutput->isValid(hkbGeneratorOutput::TRACK_POSE))
    {
        checkNumArgs(L, 1, "getBoneLocalSpace");
        const hkaSkeleton* skeleton = accessSkeleton(L, character);
        int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, 0);
        hkQsTransform_push(L, character->m_generatorOutput->getPoseLocal()[boneIndex]);
    }
    else
    {
        hkQsTransform_push(L, DAT_1438314c0);
    }
    return 1;
}
}   // namespace f4m_1419f9540

// @f4 0x1419f9600
namespace f4m_1419f9600 {
// src: PC_PDB_2019 0x1419f9600 (hkbLuaBase::hklua_hkbGetOldBoneModelSpace, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the model-space transform of a bone, built from the character's last generator output pose, or
// the identity when that output has no valid pose track.

namespace hkbInternal
{
    struct lua_State;
}

class hkaSkeleton;

// src: Havok (hkQsTransformf)
class hkQsTransformf
{
public:
    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

// The identity transform.  src: Havok (hkQsTransformf::getIdentity)
extern const hkQsTransformf DAT_1438314c0;

// src: Havok (hkbGeneratorOutput)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    // src: Havok (hkbGeneratorOutput::TrackHeader)
    struct TrackHeader
    {
        short m_capacity;          // 00
        short m_numData;           // 02
        short m_dataOffset;        // 04
        short m_elementSizeBytes;  // 06
        float m_onFraction;        // 08
        signed char m_flags;       // 0c
        signed char m_type;        // 0d
    };

    // src: Havok (hkbGeneratorOutput::TrackMasterHeader)
    struct TrackMasterHeader
    {
        int m_numBytes;            // 00
        int m_numTracks;           // 04
        signed char m_unused[8];   // 08
    };

    // src: Havok (hkbGeneratorOutput::Tracks)
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    // 0x10: the track holds no valid data.  src: reasoned (the pose is used only when it is clear)
    enum { TRACK_FLAG_INVALID = 0x10 };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track
            && !(m_tracks->m_trackHeaders[track].m_flags & TRACK_FLAG_INVALID);
    }

    const hkQsTransformf* getPoseLocal() const
    {
        return (const hkQsTransformf*)((const char*)m_tracks + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    Tracks* m_tracks;   // 00
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    char unk00[0x30];
    hkbGeneratorOutput* m_generatorOutput;   // 30
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
private:
    static int hklua_hkbGetOldBoneModelSpace(hkbInternal::lua_State* L);

    class LuaOptions;

    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const LuaOptions* options);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const hkaSkeleton* accessSkeleton(hkbInternal::lua_State* L, const hkbCharacter* character);
    static int checkBoneIndexInternal(hkbInternal::lua_State* L, int argIndex, const hkaSkeleton* skeleton, bool allowNone, const hkbGeneratorOutput* output);
    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static void getBoneModelSpaceInternal(int boneIndex, const hkaSkeleton* skeleton, const hkQsTransformf* poseLocal, hkQsTransformf& boneModelSpace);
    static hkQsTransformf& hkQsTransform_push(hkbInternal::lua_State* L, const hkQsTransformf& transform);
};

int hkbLuaBase::hklua_hkbGetOldBoneModelSpace(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    const hkbCharacter* character = accessCharacter(L, options);

    if (character->m_generatorOutput->isValid(hkbGeneratorOutput::TRACK_POSE))
    {
        checkNumArgs(L, 1, "getBoneModelSpace");
        const hkaSkeleton* skeleton = accessSkeleton(L, character);
        int boneIndex = checkBoneIndexInternal(L, 1, skeleton, true, 0);
        const hkQsTransformf* poseLocal = character->m_generatorOutput->getPoseLocal();
        hklua_error(L, poseLocal != 0, "Local pose is not available.");
        hkQsTransformf boneModelSpace;
        getBoneModelSpaceInternal(boneIndex, skeleton, poseLocal, boneModelSpace);
        hkQsTransform_push(L, boneModelSpace);
    }
    else
    {
        hkQsTransform_push(L, DAT_1438314c0);
    }
    return 1;
}
}   // namespace f4m_1419f9600

// @f4 0x1419f9710
namespace f4m_1419f9710 {
extern void FUN_1419fafb0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1419fb100(uint64_t);
extern uint64_t FUN_1419fb2b0(uint64_t, uint64_t);
extern uint64_t FUN_1419fb340(uint64_t, uint64_t);
extern uint64_t FUN_1419fba20(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a560d0(uint64_t, uint64_t);

uint64_t FUN_1419f9710(uint64_t argument1)
{
  int value1;
  uint64_t value2;
  uint64_t value3;

  FUN_1419fafb0((uint64_t)(argument1), (uint64_t)(1), (uint64_t)("isBoneValid"));
  value2 = FUN_1419fb100((uint64_t)(argument1));
  value3 = FUN_1419fb340((uint64_t)(argument1), (uint64_t)(value2));
  value2 = FUN_1419fb2b0((uint64_t)(argument1), (uint64_t)(value2));
  value1 = (int)FUN_1419fba20((uint64_t)(argument1), (uint64_t)(1), (uint64_t)(value2), (uint64_t)(0), (uint64_t)(value3));
  FUN_141a560d0((uint64_t)(argument1), (uint64_t)(value1 != -1));
  return 1;
}
}   // namespace f4m_1419f9710

// @f4 0x1419f97a0
namespace f4m_1419f97a0 {
// src: PC_PDB_2019 0x1419f97a0 (hkbLuaBase::hklua_hkbFireEvent, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: looks up the named behavior event and queues it on the context's event queue (or the character's when
// the context has none). Not allowed while the behavior graph is generating.

namespace hkbInternal
{
    struct lua_State;

    const char* luaL_checklstring(lua_State* L, int index, size_t* length);
}

class hkbEventPayload;
class hkbNode;

// src: Havok (hkbEvent)
class hkbEvent
{
public:
    hkbEvent(int id) : m_id(id), m_payload(0), m_sender(0) {}

    int m_id;                     // 00
    hkbEventPayload* m_payload;   // 08
    hkbNode* m_sender;            // 10
};

// src: Havok (hkQueue)
template <class T>
class hkQueue
{
public:
    void enqueue(const T& element);
};

// src: Havok (hkbEventQueue)
class hkbEventQueue : public hkQueue<hkbEvent>
{
};

// src: Havok (hkbWorld)
class hkbWorld
{
public:
    int getEventId(const char* eventName) const;
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    virtual ~hkbCharacter();

    int m_memSizeAndRefCount;      // 08 hkReferencedObject
    char m_unk10[0x90];
    hkbWorld* m_world;             // a0
    char m_unkA8[0x10];
    hkbEventQueue* m_eventQueue;   // b8
};

// src: Havok (hkbContext)
class hkbContext
{
public:
    hkbEventQueue* getEventQueue() const
    {
        return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
    }

    hkbCharacter* m_character;     // 00
    void* m_rootBehavior;          // 08
    void* m_behavior;              // 10
    void* m_projectData;           // 18
    hkbEventQueue* m_eventQueue;   // 20
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static int hklua_hkbFireEvent(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static bool isGenerating(const LuaOptions* options);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);
};

// hkbLuaBase::accessBehavior (src: PC_PDB_2019), not bound in the shared symbol map: returns the behavior context.
const hkbContext* FUN_1419fb1b0(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);

int hkbLuaBase::hklua_hkbFireEvent(hkbInternal::lua_State* L)
{
    const char* eventName = hkbInternal::luaL_checklstring(L, 1, 0);
    const LuaOptions* options = getOptions(L);
    hklua_error(L, !isGenerating(options), "Cannot raise events during generate");

    const hkbContext* context = FUN_1419fb1b0(L, options);
    const hkbCharacter* character = accessCharacter(L, context);
    int eventId = character->m_world->getEventId(eventName);
    hklua_error(L, eventId >= 0, "Event '%s' not found.", eventName);

    hkbEventQueue* eventQueue = context->getEventQueue();
    eventQueue->enqueue(hkbEvent(eventId));
    return 0;
}
}   // namespace f4m_1419f97a0

// @f4 0x1419f9880
namespace f4m_1419f9880 {
// src: PC_PDB_2019 0x1419f9880 (hkbLuaBase::hklua_hkbGetHandleEventName, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: pushes the name of the event the script is currently handling, looked up in the behavior's string data.

namespace hkbInternal
{
    struct lua_State;

    void lua_pushstring(lua_State* L, const char* s);
}

class hkbContext;

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    enum { OWNED_FLAG = 0x1 };

    const char* cString() const { return (const char*)((size_t)m_stringAndFlag & ~(size_t)OWNED_FLAG); }

    const char* m_stringAndFlag;
};

// src: Havok (hkbEvent)
class hkbEvent
{
public:
    int getId() const { return m_id; }

    int m_id;   // 00
};

// src: Havok (hkbBehaviorGraphStringData)
class hkbBehaviorGraphStringData
{
public:
    virtual ~hkbBehaviorGraphStringData();

    int m_memSizeAndRefCount;      // 08 hkReferencedObject
    hkStringPtr* m_eventNames;     // 10 hkArray<hkStringPtr>
    int m_eventNamesSize;          // 18
    int m_eventNamesCapacity;      // 1c
};

// src: Havok (hkbBehaviorGraphData)
class hkbBehaviorGraphData
{
public:
    virtual ~hkbBehaviorGraphData();

    char m_unk08[0x60];
    hkbBehaviorGraphStringData* m_stringData;   // 68
};

// src: Havok (hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    virtual ~hkbBehaviorGraph();

    char m_unk08[0xc0];
    hkbBehaviorGraphData* m_data;   // c8
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static int hklua_hkbGetHandleEventName(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbEvent* accessHandleEvent(hkbInternal::lua_State* L, const LuaOptions* options);
};

// hkbLuaBase::accessBehavior overloads (src: PC_PDB_2019), not bound in the shared symbol map.
const hkbContext* FUN_1419fb1b0(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);
hkbBehaviorGraph* FUN_1419fb1e0(hkbInternal::lua_State* L, const hkbContext* context);

int hkbLuaBase::hklua_hkbGetHandleEventName(hkbInternal::lua_State* L)
{
    const LuaOptions* options = getOptions(L);
    int eventId = accessHandleEvent(L, options)->getId();
    hkbBehaviorGraph* behavior = FUN_1419fb1e0(L, FUN_1419fb1b0(L, options));

    hkbBehaviorGraphData* data = behavior->m_data;
    hklua_error(L, data != 0, "No event names available for this behavior");
    hkbBehaviorGraphStringData* stringData = data->m_stringData;
    hklua_error(L, eventId >= 0 && eventId < stringData->m_eventNamesSize, "Event %d does not exist for this behavior", eventId);

    hkbInternal::lua_pushstring(L, stringData->m_eventNames[eventId].cString());
    return 1;
}
}   // namespace f4m_1419f9880

// @f4 0x1419f9940
namespace f4m_1419f9940 {
void* FUN_141a0f680(void* obj, int mode, int zero);
void* FUN_1419fb100(void* obj);
void* FUN_1419fb1b0(void* obj, void* arg);
void* FUN_1419fb1e0(void* obj, void* arg);
bool FUN_141a7ffb0(void* a, void* b);
void FUN_141a560d0(void* obj, uint8_t flag);

int FUN_1419f9940(void* obj)
{
    void* a = FUN_141a0f680(obj, 1, 0);
    void* b = FUN_1419fb100(obj);
    void* c = FUN_1419fb1b0(obj, b);
    void* d = FUN_1419fb1e0(obj, c);
    bool result = FUN_141a7ffb0(d, a);
    FUN_141a560d0(obj, result);
    return 1;
}
}   // namespace f4m_1419f9940

// @f4 0x1419f9b50
namespace f4m_1419f9b50 {
namespace hkbInternal {
struct lua_State;
}

struct hkbSpatialQueryInterface;

struct hkbSpatialQueryInterfaceVTable {
    void (*destroy)(hkbSpatialQueryInterface*);
    hkBool* (*castRay)(hkbSpatialQueryInterface*, hkBool*, const hkVector4f*, const hkVector4f*, unsigned int, float*,
                       hkVector4f*);
    hkBool* (*castRay_2)(hkbSpatialQueryInterface*, hkBool*, const hkVector4f*, const hkVector4f*, float*, hkVector4f*);
    void (*getNearbyRigidBodies)();
    void (*lock)(hkbSpatialQueryInterface*);
    void (*unlock)(hkbSpatialQueryInterface*);
};

struct hkbSpatialQueryInterface {
    hkbSpatialQueryInterfaceVTable* vftable;
};

extern __declspec(align(16)) float DAT_143828470;
extern const char DAT_142df3f50[];

extern "C" {
int FUN_1419faf40(hkbInternal::lua_State* L, bool condition, const char* message, ...);
const void* FUN_1419fb100(hkbInternal::lua_State* L);
hkbSpatialQueryInterface* FUN_1419fb2e0(hkbInternal::lua_State* L, const void* options);
void FUN_1419fbe20(hkbInternal::lua_State* L, bool value);
void FUN_1419fbea0(hkbInternal::lua_State* L, float value);
void FUN_1419fdd80(hkbInternal::lua_State* L, const hkVector4f* value);
hkVector4f* FUN_1419fdf90(hkbInternal::lua_State* L, int index);
int FUN_141a0f620(hkbInternal::lua_State* L, int index);
int FUN_141a55fc0(hkbInternal::lua_State* L);
}

class hkbLuaBase {
    static int hklua_hkbCastRay(hkbInternal::lua_State* L);
};

// src: PC_PDB_2019 0x1419f9b50
int hkbLuaBase::hklua_hkbCastRay(hkbInternal::lua_State* L)
{
    hkVector4f* from = FUN_1419fdf90(L, 1);
    hkVector4f* to = FUN_1419fdf90(L, 2);
    FUN_1419faf40(L,
                  (_mm_movemask_ps(_mm_cmpord_ps(from->m_quad, from->m_quad)) & 7) == 7 &&
                      (_mm_movemask_ps(_mm_cmpord_ps(to->m_quad, to->m_quad)) & 7) == 7,
                  DAT_142df3f50);

    int filter = 0;
    if (FUN_141a55fc0(L) == 3)
        filter = FUN_141a0f620(L, 3);

    const void* options = FUN_1419fb100(L);
    hkbSpatialQueryInterface* interface = FUN_1419fb2e0(L, options);
    hkVector4f normalWSOut;
    hkBool hit;
    float hitFraction;
    hitFraction = 0.0f;
    normalWSOut.m_quad = *reinterpret_cast<const __m128*>(&DAT_143828470);
    interface->vftable->lock(interface);
    bool didHit = static_cast<bool>(*interface->vftable->castRay(interface, &hit, from, to,
                                                                  static_cast<unsigned int>(filter), &hitFraction,
                                                                  &normalWSOut));
    interface->vftable->unlock(interface);

    hkVector4f hitPosition;
    hitPosition.m_quad = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(to->m_quad, from->m_quad), _mm_set1_ps(hitFraction)),
                                    from->m_quad);
    FUN_1419fbe20(L, didHit);
    FUN_1419fbea0(L, hitFraction);
    FUN_1419fdd80(L, &normalWSOut);
    FUN_1419fdd80(L, &hitPosition);
    return 4;
}
}   // namespace f4m_1419f9b50

// @f4 0x1419f9cd0
namespace f4m_1419f9cd0 {
// src: PC_PDB_2019 0x1419f9cd0 (hkbLuaBase::hklua_hkbGetVariable, Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: looks up a behavior variable by name (world id, then the behavior's internal id) and pushes its value.

namespace hkbInternal
{
    struct lua_State;

    const char* luaL_checklstring(lua_State* L, int index, size_t* length);
}

class hkClass;
class hkbContext;

// src: Havok (hkbWorld)
class hkbWorld
{
public:
    int getVariableId(const char* variableName) const;
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    virtual ~hkbCharacter();

    int m_memSizeAndRefCount;      // 08 hkReferencedObject
    char m_unk10[0x90];
    hkbWorld* m_world;             // a0
};

// src: Havok (hkbSymbolIdMap): maps world-wide symbol ids to the ids a behavior graph uses internally.
class hkbSymbolIdMap
{
public:
    // hkBaseObject / hkReferencedObject slots.  src: Havok
    virtual ~hkbSymbolIdMap();
    virtual void __first_virtual_table_function__();
    virtual const hkClass* getClassType() const;
    virtual void calcContentStatistics(void* collector, const hkClass* cls) const;
    virtual void deleteThisReferencedObject() const;

    // src: reasoned (takes the world variable id, returns the behavior's id, negative when not mapped)
    virtual int getInternal(int externalId) const;
};

// src: Havok (hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    virtual ~hkbBehaviorGraph();

    char m_unk08[0xf8];
    hkbSymbolIdMap* m_variableIdMap;   // 100 hkRefPtr
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static int hklua_hkbGetVariable(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static void checkNumArgs(hkbInternal::lua_State* L, int numArgs, const char* funcName);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);
    static void pushVariableValueInternal(hkbInternal::lua_State* L, int variableIndex, const hkbContext& context);
};

// hkbLuaBase::accessBehavior overloads (src: PC_PDB_2019), not bound in the shared symbol map.
const hkbContext* FUN_1419fb1b0(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);
hkbBehaviorGraph* FUN_1419fb1e0(hkbInternal::lua_State* L, const hkbContext* context);

int hkbLuaBase::hklua_hkbGetVariable(hkbInternal::lua_State* L)
{
    checkNumArgs(L, 1, "getVariable");
    const char* variableName = hkbInternal::luaL_checklstring(L, 1, 0);
    const hkbContext* context = FUN_1419fb1b0(L, getOptions(L));

    int variableId = accessCharacter(L, context)->m_world->getVariableId(variableName);
    hklua_error(L, variableId >= 0, "Variable '%s' was not found", variableName);

    int variableIndex = FUN_1419fb1e0(L, context)->m_variableIdMap->getInternal(variableId);
    hklua_error(L, variableIndex >= 0, "Variable '%s' was not found", variableName);

    pushVariableValueInternal(L, variableIndex, *context);
    return 1;
}
}   // namespace f4m_1419f9cd0

// @f4 0x1419f9dc0
namespace f4m_1419f9dc0 {
// src: PC_PDB_2019 0x1419f9dc0
// Original source: Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp

namespace hkbInternal
{
    struct lua_State;
    const char* luaL_checklstring(lua_State*, int, unsigned __int64*);
    const char* lua_tolstring(lua_State*, int, unsigned __int64*);
}

class hkbContext;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbWorld;

struct VariableTable
{
    virtual ~VariableTable() {}
    virtual int unused1() = 0;
    virtual int unused2() = 0;
    virtual int unused3() = 0;
    virtual int unused4() = 0;
    virtual int getValue(int) const = 0;
};

class hkbContext
{
public:
    char m_reserved0[0x10];
    hkbContext* m_context;
    char m_reserved1[0xe8];
    VariableTable* m_table;
};

class hkbBehaviorGraph : public hkbContext
{
};

class hkbCharacter
{
public:
    char m_reserved[0xa0];
    hkbWorld* m_world;
};

class hkbWorld
{
public:
    int getVariableId(const char*) const;
};

extern "C" hkbContext* FUN_1419fb1e0(hkbInternal::lua_State*, const hkbContext*);

class hkbLuaBase
{
public:
    class LuaOptions;

private:
    // src: PC_PDB_2019 0x1419f9dc0
    static int hklua_hkbSetVariable(hkbInternal::lua_State* L);

    static int checkNumArgs(hkbInternal::lua_State*, int, int, const char*);
    static const LuaOptions* getOptions(hkbInternal::lua_State*);
    static const hkbBehaviorGraph* accessBehavior(hkbInternal::lua_State*, const hkbContext*);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State*, const hkbContext*);
    static int hklua_error(hkbInternal::lua_State*, bool, const char*, ...);
    static void setVariableValueInternal(hkbInternal::lua_State*, int, int, int, bool, const hkbContext&);
};

class hkbLuaBase::LuaOptions : public hkbContext
{
};

int hkbLuaBase::hklua_hkbSetVariable(hkbInternal::lua_State* L)
{
    int nArgs = checkNumArgs(L, 2, 3, "setVariable");
    const char* name = hkbInternal::luaL_checklstring(L, 1, 0);
    const LuaOptions* options = getOptions(L);
    const hkbBehaviorGraph* behavior = accessBehavior(L, options);
    const hkbCharacter* character = accessCharacter(L, behavior);
    int variableId = character->m_world->getVariableId(name);
    hklua_error(L, variableId >= 0, "Variable \"%s\" was not found", name);

    hkbContext* context = FUN_1419fb1e0(L, behavior);
    int value = context->m_table->getValue(variableId);
    hklua_error(L, value >= 0, "Variable \"%s\" was not found", name);

    bool hasValue = true;
    if (nArgs == 3)
    {
        typedef int (*CheckFn)(hkbInternal::lua_State*, int);
        CheckFn check = reinterpret_cast<CheckFn>(&hkbInternal::lua_tolstring);
        hasValue = check(L, 3) != 0;
    }
    setVariableValueInternal(L, variableId, value, 2, hasValue, *behavior);
    return 0;
}
}   // namespace f4m_1419f9dc0

// @f4 0x1419f9ee0
namespace f4m_1419f9ee0 {
// addr: 0x1419f9ee0
// src: STRING "getTimestep"; reasoned from the exported Havok Lua binding symbols

struct lua_State;
struct LuaOptions;

void FUN_1419fafb0(lua_State* L, int numArgs, const char* functionName);
const LuaOptions* FUN_1419fb100(lua_State* L);
float FUN_1419fb170(lua_State* L, const LuaOptions* options);
void FUN_141a563e0(lua_State* L, float value);

int FUN_1419f9ee0(lua_State* L)
{
    FUN_1419fafb0(L, 0, "getTimestep");
    FUN_141a563e0(L, FUN_1419fb170(L, FUN_1419fb100(L)));
    return 1;
}
}   // namespace f4m_1419f9ee0
