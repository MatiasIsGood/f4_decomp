// src/f4staging/f4blk_141980000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14198d380
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14198d380 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    long m_memSizeAndRefCount;
};
// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    HK_FORCE_INLINE hkRefPtr() : m_pntr(0) {}
    T* m_pntr;
};
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f(float x, float y, float z, float w) : m_quad(_mm_setr_ps(x, y, z, w)) {}
    __m128 m_quad;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    const char* m_stringAndFlag;
};

// The shape of a character's rigid body.  src: modding community (Havok headers)
struct hkbShapeSetup {
    enum Type { CAPSULE = 0, FILE = 1 };
    HK_FORCE_INLINE hkbShapeSetup() : m_capsuleHeight(1.7f), m_capsuleRadius(0.4f), m_type(CAPSULE) {}
    float m_capsuleHeight;               // +00
    float m_capsuleRadius;               // +04
    hkStringPtr m_fileName;              // +08
    hkEnum<Type, signed char> m_type;    // +10
};
// How to make a character's rigid body.  src: modding community (Havok headers)
struct hkbRigidBodySetup {
    enum Type { INVALID = -1, KEYFRAMED = 0, DYNAMIC = 1, FIXED = 2 };
    HK_FORCE_INLINE hkbRigidBodySetup() : m_collisionFilterInfo(1), m_type(INVALID) {}
    unsigned int m_collisionFilterInfo;  // +00
    hkEnum<Type, signed char> m_type;    // +04
    hkbShapeSetup m_shapeSetup;          // +08
};
// How to make a character's controller.  src: modding community (Havok headers)
struct hkbCharacterControllerSetup {
    hkbRigidBodySetup m_rigidBodySetup;              // +00
    hkRefPtr<hkReferencedObject> m_controllerCinfo;  // +20
};

struct hkbVariableInfo;
class hkMatrix4f;
class hkbVariableValueSet;
class hkbFootIkDriverInfo;
class hkbHandIkDriverInfo;
class hkbCharacterStringData;
class hkbMirroredSkeletonInfo;

// The data shared by all characters of one kind.  src: PC_PDB_2019 (class name, field names and types of 0x14198d380)
class hkbCharacterData : public hkReferencedObject {
public:
    hkbCharacterData();

    hkbCharacterControllerSetup m_characterControllerSetup;                        // +10
    hkVector4f m_modelUpMS;                                                        // +40
    hkVector4f m_modelForwardMS;                                                   // +50
    hkVector4f m_modelRightMS;                                                     // +60
    hkArray<hkbVariableInfo, hkContainerHeapAllocator> m_characterPropertyInfos;   // +70
    hkArray<int, hkContainerHeapAllocator> m_numBonesPerLod;                       // +80
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;                       // +90
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;                              // +98
    hkRefPtr<hkbHandIkDriverInfo> m_handIkDriverInfo;                              // +A0
    hkRefPtr<hkReferencedObject> m_aiControlDriverInfo;                            // +A8
    hkRefPtr<hkbCharacterStringData> m_stringData;                                 // +B0
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;                      // +B8
    hkArray<short, hkContainerHeapAllocator> m_boneAttachmentBoneIndices;          // +C0
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneAttachmentTransforms;      // +D0
    float m_scale;                                                                 // +E0
    short m_numHands;                                                              // +E4
    short m_numFloatSlots;                                                         // +E6
};

// Sets the default character: up is +Y, forward is +Z, right is +X, two hands.
// src: PC_PDB_2019 0x14198d380
hkbCharacterData::hkbCharacterData() :
    m_modelUpMS(0.0f, 1.0f, 0.0f, 0.0f), m_modelForwardMS(0.0f, 0.0f, 1.0f, 0.0f), m_modelRightMS(1.0f, 0.0f, 0.0f, 0.0f),
    m_scale(1.0f), m_numHands(2), m_numFloatSlots(0)
{
}
}   // namespace f4m_14198d380
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14198d490
namespace f4m_14198d490 {
extern "C" {
    extern char DAT_14382a4d0[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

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
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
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

struct hkbCharacterControllerSetup {
    uint8_t m_rigidBodySetup[0x10];
    hkStringPtr m_rigidBodyName;
    uint64_t m_unusedSlot;
    hkRefPtr<hkReferencedObject> m_controllerCinfo;
    uint64_t m_tailSlot;
};

struct __declspec(align(16)) hkVector4f {
    float m_v[4];
};

struct __declspec(align(16)) hkMatrix4f {
    float m_m[16];
};

struct hkbVariableInfo {
    uint8_t m_bytes[6];
};

class hkbVariableValueSet : public hkReferencedObject {};
class hkbFootIkDriverInfo : public hkReferencedObject {};
class hkbHandIkDriverInfo : public hkReferencedObject {};
class hkbCharacterStringData : public hkReferencedObject {};
class hkbMirroredSkeletonInfo : public hkReferencedObject {};

// src: PC_PDB_2019 0x14198d490
class hkbCharacterData : public hkReferencedObject {
public:
    virtual ~hkbCharacterData();

    hkbCharacterControllerSetup m_characterControllerSetup;
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkPodArray<hkbVariableInfo> m_characterPropertyInfos;
    hkPodArray<int32_t> m_numBonesPerLod;
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkReferencedObject> m_aiControlDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkPodArray<int16_t> m_boneAttachmentBoneIndices;
    hkPodArray<hkMatrix4f> m_boneAttachmentTransforms;
    float m_scale;
    int16_t m_numHands;
    int16_t m_numFloatSlots;
};

// src: PC_PDB_2019 0x14198d490
hkbCharacterData::~hkbCharacterData() {
}
}   // namespace f4m_14198d490

// @f4 0x14198d910
namespace f4m_14198d910 {
// src: PC_PDB_2019 0x14198d910
// Havok/Behavior/Behavior/Character/hkbCharacterData.cpp

class hkbFootIkDriverInfo;
class hkbHandIkDriverInfo;
class hkbMirroredSkeletonInfo;

struct hkbRoleAttribute
{
    enum Role
    {
        ROLE_DEFAULT = 0
    };

    hkEnum<Role, hkInt16> m_role;
    hkInt16 m_flags;
};

struct hkbVariableInfo
{
    enum VariableType
    {
        VARIABLE_TYPE_POINTER = 5
    };

    hkbRoleAttribute m_role;
    hkEnum<VariableType, hkInt8> m_type;
};

struct hkbVariableValue
{
    hkInt32 m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkbVariableValueSet() {}
    virtual ~hkbVariableValueSet();

    int addObject(hkReferencedObject* obj);

    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;
};

class hkbCharacterStringData : public hkReferencedObject
{
public:
    struct FileNameMeshNamePair
    {
        hkStringPtr m_fileName;
        hkStringPtr m_meshName;
    };

    hkArray<FileNameMeshNamePair> m_skinNames;
    hkArray<FileNameMeshNamePair> m_boneAttachmentNames;
    hkArray<hkStringPtr> m_animationNames;
    hkArray<hkStringPtr> m_animationFilenames;
    hkArray<hkStringPtr> m_characterPropertyNames;
};

struct hkbRigidBodySetup
{
    hkUint32 m_collisionFilterInfo;
    hkInt8 m_type;
    hkRefPtr<hkReferencedObject> m_shapeSetup;
    hkStringPtr m_shapeSetupName;
};

struct hkbCharacterControllerSetup
{
    hkbRigidBodySetup m_rigidBodySetup;
    hkRefPtr<hkReferencedObject> m_controllerCinfo;
    hkUint32 m_controllerType;
};

class hkbCharacterData : public hkReferencedObject
{
public:
    int addCharacterPropertyObject(const char* name, hkReferencedObject* obj);

    hkbCharacterControllerSetup m_characterControllerSetup;
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkReferencedObject> m_aiControlDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkArray<hkInt16> m_boneAttachmentBoneIndices;
    hkArray<hkMatrix4f> m_boneAttachmentTransforms;
    hkReal m_scale;
    hkInt16 m_numHands;
    hkInt16 m_numFloatSlots;
};

int hkbCharacterData::addCharacterPropertyObject(const char* name, hkReferencedObject* obj)
{
    hkbVariableInfo info;
    info.m_role.m_role = hkbRoleAttribute::ROLE_DEFAULT;
    info.m_role.m_flags = 0;
    info.m_type = hkbVariableInfo::VARIABLE_TYPE_POINTER;

    m_stringData->m_characterPropertyNames.pushBack(name);
    m_characterPropertyInfos.pushBack(info);

    if (m_characterPropertyValues == 0)
    {
        m_characterPropertyValues.setAndDontIncrementRefCount(new hkbVariableValueSet());
    }

    return m_characterPropertyValues->addObject(obj);
}
}   // namespace f4m_14198d910

// @f4 0x14198dab0
namespace f4m_14198dab0 {
struct hkbCharacterStringData {
  struct FileNameMeshNamePair {
    hkStringPtr m_fileName;
    hkStringPtr m_meshName;
  };
  char pad[0x20];
  hkArray<FileNameMeshNamePair> m_boneAttachmentNames;
};
class hkaBoneAttachment {
public:
  char pad0[0x20];
  hkMatrix4f m_boneFromAttachment;
  void *m_attachment;
  hkStringPtr m_name;
  short m_boneIndex;
};
class hkbCharacterData {
public:
  void getBoneAttachment(int index, hkaBoneAttachment &attachmentOut) const;
  char pad[0xb0];
  hkbCharacterStringData *m_stringData;
  char pad1[0xc0 - 0xb8];
  hkArray<short> m_boneAttachmentBoneIndices;
  hkArray<hkMatrix4f> m_boneAttachmentTransforms;
};

// src: PC_PDB_2019 0x14198dab0
void hkbCharacterData::getBoneAttachment(int index, hkaBoneAttachment &attachmentOut) const
{
  attachmentOut.m_boneFromAttachment = m_boneAttachmentTransforms[index];
  attachmentOut.m_name = m_stringData ? hkStringPtr(m_stringData->m_boneAttachmentNames[index].m_meshName) : hkStringPtr((const char *)0);
  attachmentOut.m_boneIndex = m_boneAttachmentBoneIndices[index];
}
}   // namespace f4m_14198dab0
