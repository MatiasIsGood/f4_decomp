// src/f4staging/f4blk_1418b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418bc550
namespace f4m_1418bc550 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dcf768[];

Object* FUN_1418bc550(Object* apArg1)
{
    apArg1->m0 = DAT_142dcf768;
    return apArg1;
}
}   // namespace f4m_1418bc550

// @f4 0x1418bc560
namespace f4m_1418bc560 {
// src: PC_PDB_2019 0x1418bc560  hkbGeneratorSyncInfo::SyncPoint::SyncPoint()
struct FUN_1418bc560
{
    FUN_1418bc560();
};

FUN_1418bc560::FUN_1418bc560()
{
}
}   // namespace f4m_1418bc560

// @f4 0x1418bc570
namespace f4m_1418bc570 {
// src: PC_PDB_2019 0x1418bc570  hkbGeneratorSyncInfo::SyncPoint::SyncPoint()
struct FUN_1418bc570
{
    FUN_1418bc570();
};

FUN_1418bc570::FUN_1418bc570()
{
}
}   // namespace f4m_1418bc570

// @f4 0x1418bc580
namespace f4m_1418bc580 {
struct Object;

struct Object
{
    uint8_t pad0[0x8e];
    unsigned char m8e; // +0x8e
    uint8_t pad8f[0x1];
    unsigned char m90; // +0x90
};

void FUN_1416550a0(void*, void*, int);
void FUN_1418bbae0(void*, void*);

void* FUN_1418bc580(Object* apArg1, void* apArg2)
{
    FUN_1418bbae0(&apArg1->m90, apArg2);
    FUN_1416550a0(apArg1, apArg2, 0xa8);
    apArg1->m8e = 0;
    return apArg1;
}
}   // namespace f4m_1418bc580

// @f4 0x1418bc5e0
namespace f4m_1418bc5e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418bc5e0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418bc5e0

// @f4 0x1418bc630
namespace f4m_1418bc630 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418bc630(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418bc630

// @f4 0x1418bc6f0
namespace f4m_1418bc6f0 {
// src: PC_PDB_2019 (hkbStateListener), 16 bytes
class hkbStateListener {
public:
    virtual hkbStateListener* clone();
};

// The base listener cannot be copied.
// src: PC_PDB_2019 0x1418bc6f0
hkbStateListener* hkbStateListener::clone()
{
    return NULL;
}
}   // namespace f4m_1418bc6f0

// @f4 0x1418bc700
namespace f4m_1418bc700 {
extern unsigned char DAT_145b07600[];

void* FUN_1418bc700()
{
    return DAT_145b07600;
}
}   // namespace f4m_1418bc700

// @f4 0x1418bc710
namespace f4m_1418bc710 {
extern unsigned char DAT_145b07680[];

void* FUN_1418bc710()
{
    return DAT_145b07680;
}
}   // namespace f4m_1418bc710

// @f4 0x1418bc720
namespace f4m_1418bc720 {
void FUN_14171c540(void* object);

void FUN_1418bc720(void* object)
{
    if (object != 0)
        FUN_14171c540(object);
}
}   // namespace f4m_1418bc720

// @f4 0x1418bc740
namespace f4m_1418bc740 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_1418bc740(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418bc740

// @f4 0x1418bc750
namespace f4m_1418bc750 {
struct BSiStateTaggingGenerator
{
    uint8_t storage[0xa0];
};

void FUN_14171c540(BSiStateTaggingGenerator*, int);

void* FUN_1418bc750()
{
    BSiStateTaggingGenerator u;
    FUN_14171c540(&u, 0);
    return *(void**)&u;
}
}   // namespace f4m_1418bc750

// @f4 0x1418bc780
namespace f4m_1418bc780 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_14171c940(void* apThis);

void FUN_1418bc780(void* apThis)
{
	if (apThis)
		FUN_14171c940(apThis);
}
}   // namespace f4m_1418bc780

// @f4 0x1418bc7a0
namespace f4m_1418bc7a0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_1418bc7a0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418bc7a0

// @f4 0x1418bc7b0
namespace f4m_1418bc7b0 {
// Flag Havok passes while it finishes loading an object.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class BSiStateTaggingStateListener
{
public:
    BSiStateTaggingStateListener(hkFinishLoadedObjectFlag flag);

    virtual const void* getClassType() const;

    void* m_pListener;   // 0x08
    void* m_pUserData;   // 0x10
};

// src: PC_PDB_2019 0x1418bc7b0
const void* getVtableBSiStateTaggingStateListener()
{
    BSiStateTaggingStateListener object(hkFinishLoadedObjectFlag(false));
    return *(void* const*)&object;
}
}   // namespace f4m_1418bc7b0

// @f4 0x1418bc810
namespace f4m_1418bc810 {
class hkaSkeleton
{
public:
    unsigned char m_pad_0000[136];
};

class hkQsTransformf
{
public:
    float m_translation[4];                                 // +0x00
    float m_rotation[4];                                    // +0x10
    float m_scale[4];                                       // +0x20
};

template <class T>
class hkArrayBase
{
public:
    T* m_data;                                              // +0x00
    int m_size;                                             // +0x08
    int m_capacityAndFlags;                                 // +0x0C
};

template <class T>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = static_cast<int>(0x80000000u);
    }
};

class hkaPose
{
public:
    enum PoseSpace
    {
        POSE_SPACE_LOCAL = 0,
        POSE_SPACE_MODEL = 1
    };

    hkaPose(PoseSpace space, hkaSkeleton const* skeleton, hkArrayBase<hkQsTransformf> const& pose);

private:
    void init(PoseSpace space, hkaSkeleton const* skeleton, hkArrayBase<hkQsTransformf> const& pose);

public:
    hkaSkeleton const* m_skeleton;                          // +0x00
    hkArray<hkQsTransformf> m_localPose;                    // +0x08
    hkArray<hkQsTransformf> m_modelPose;                    // +0x18
    hkArray<unsigned int> m_boneFlags;                      // +0x28
    bool m_modelInSync;                                     // +0x38
    bool m_localInSync;                                     // +0x39
    hkArray<float> m_floatSlotValues;                       // +0x40
};

// src: PC_PDB_2019 0x1418bc810
hkaPose::hkaPose(PoseSpace space, hkaSkeleton const* skeleton, hkArrayBase<hkQsTransformf> const& pose)
    : m_skeleton(skeleton)
    , m_localPose()
    , m_modelPose()
    , m_boneFlags()
    , m_floatSlotValues()
{
    init(space, skeleton, pose);
}
}   // namespace f4m_1418bc810

// @f4 0x1418bc870
namespace f4m_1418bc870 {
template <typename T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    hkArrayBase(T* buffer, int size, int capacity) : m_data(buffer), m_size(size), m_capacityAndFlags(capacity | DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T> class hkArray : public hkArrayBase<T> {};
class hkQsTransformf { public: __m128 m_translation, m_rotation, m_scale; };
class hkaSkeleton;
class hkaPose {
public:
    enum PoseSpace { MODEL_SPACE, LOCAL_SPACE };
    hkaPose(PoseSpace space, const hkaSkeleton* skeleton, const hkQsTransformf* pose, int numBones);
private:
    void init(PoseSpace space, const hkaSkeleton* skeleton, const hkArrayBase<hkQsTransformf>& pose);
public:
    const hkaSkeleton* m_skeleton;          // 00
    hkArray<hkQsTransformf> m_localPose;    // 08
    hkArray<hkQsTransformf> m_modelPose;    // 18
    hkArray<unsigned> m_boneFlags;          // 28
    bool m_modelInSync;                     // 38
    bool m_localInSync;                     // 39
    hkArray<float> m_floatSlotValues;       // 40
};

// src: PC_PDB_2019 0x1418bc870
hkaPose::hkaPose(PoseSpace space, const hkaSkeleton* skeleton, const hkQsTransformf* pose, int numBones) : m_skeleton(skeleton) {
    hkArrayBase<hkQsTransformf> poseArray(const_cast<hkQsTransformf*>(pose), numBones, numBones);
    init(space, skeleton, poseArray);
}
}   // namespace f4m_1418bc870

// @f4 0x1418bc8f0
namespace f4m_1418bc8f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1418bca10(void*);

void* FUN_1418bc8f0(Object* apArg1)
{
    FUN_1418bca10(apArg1);
    return &apArg1->m8;
}
}   // namespace f4m_1418bc8f0

// @f4 0x1418bc910
namespace f4m_1418bc910 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_1418bccc0(void*);

void* FUN_1418bc910(Object* apArg1)
{
    FUN_1418bccc0(apArg1);
    return &apArg1->m18;
}
}   // namespace f4m_1418bc910

// @f4 0x1418bc930
namespace f4m_1418bc930 {
class hkaBone
{
public:
    const char* m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    enum
    {
        BONE_LOCAL = 2
    };

    void setPoseLocalSpace(hkArrayBase<hkQsTransformf> const& poseLocal);

private:
    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<unsigned int> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<float> m_floatSlotValues;
};

// src: PC_PDB_2019 0x1418bc930
void hkaPose::setPoseLocalSpace(hkArrayBase<hkQsTransformf> const& poseLocal)
{
    const int numBones = m_skeleton->m_bones.getSize();
    hkString::memCpy16(m_localPose.begin(), poseLocal.begin(), numBones * (sizeof(hkQsTransformf) / 16));

    for (int i = 0; i < numBones; ++i)
    {
        m_boneFlags[i] = BONE_LOCAL;
    }

    m_modelInSync = false;
    m_localInSync = true;
}
}   // namespace f4m_1418bc930

// @f4 0x1418bc9a0
namespace f4m_1418bc9a0 {
class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void setPoseModelSpace(const hkArrayBase<hkQsTransformf>& poseModel);

private:
    enum BoneFlag { LOCAL_DIRTY = 1 };

    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<unsigned int> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<float> m_floatSlotValues;
};

// src: PC_PDB_2019 0x1418bc9a0
void hkaPose::setPoseModelSpace(const hkArrayBase<hkQsTransformf>& poseModel)
{
    const hkLong numBones = m_skeleton->m_bones.getSize();
    hkString::memCpy16(m_modelPose.begin(), poseModel.begin(),
                      static_cast<int>(numBones) * (sizeof(hkQsTransformf) / 16));
    for (hkLong bone = 0; bone < numBones; ++bone) {
        m_boneFlags.begin()[bone] = LOCAL_DIRTY;
    }
    m_modelInSync = true;
    m_localInSync = false;
}
}   // namespace f4m_1418bc9a0
