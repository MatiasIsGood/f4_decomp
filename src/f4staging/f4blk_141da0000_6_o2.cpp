// src/f4staging/f4blk_141da0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "BSFixedString.h"

// @f4 0x141da6040
namespace f4m_141da6040 {
void FUN_141b96440();

void FUN_141da6040(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141da6040

// @f4 0x141da6050
namespace f4m_141da6050 {
void FUN_141b96450();

void FUN_141da6050(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141da6050

// @f4 0x141da6230
namespace f4m_141da6230 {
void FUN_141b94a90();

void FUN_141da6230(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141da6230

// @f4 0x141da6240
namespace f4m_141da6240 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141da6410(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_141da6240 {
    uint32_t prev;

    AutoTag_141da6240(uint32_t v)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }

    ~AutoTag_141da6240()
    {
        DAT_146a8c9c0 = prev;
    }
};

static inline void* GetMemMgr_141da6240()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0x80-byte object under TLS tag 0x32.
// src: reasoned name
void* AllocWithTag_141da6240()
{
    AutoTag_141da6240 guard(0x32);
    void* obj = FUN_141b0efd0(GetMemMgr_141da6240(), 0x80, 0, false);
    if (obj) {
        return FUN_141da6410(obj);
    }
    return 0;
}
}   // namespace f4m_141da6240

// @f4 0x141da6410
namespace f4m_141da6410 {
extern unsigned char DAT_142e42e48[];
extern unsigned char DAT_1438537d8[];
extern unsigned char DAT_146544208[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_141b96610(void*, void*);

static inline void InitArray(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((uint8_t*)array + 0x10);
}

void* FUN_141da6410(void* self)
{
    uint64_t zero = 0;
    FUN_141b96610(self, &DAT_146544208);
    ((void**)self)[0] = &DAT_142e42e48;
    InitArray((uint8_t*)self + 0x18);
    *(uint64_t*)((uint8_t*)self + 0x3c) = zero;
    *(uint32_t*)((uint8_t*)self + 0x44) = (uint32_t)zero;
    *(uint64_t*)((uint8_t*)self + 0x48) = (uint64_t)&DAT_1438537d8;
    *(uint64_t*)((uint8_t*)self + 0x58) = zero;
    InitArray((uint8_t*)self + 0x60);
    *(uint64_t*)((uint8_t*)self + 0x78) = zero;
    return self;
}
}   // namespace f4m_141da6410

// @f4 0x141da6880
namespace f4m_141da6880 {
class BSClothExtraData;

bool FUN_141da6880(const BSClothExtraData*)
{
    return true;
}
}   // namespace f4m_141da6880

// @f4 0x141da6c00
namespace f4m_141da6c00 {
void FUN_141da9dd0(void* member, bool flag);

// Answers whether the count at +0x70 was non-zero, after calling FUN_141da9dd0 on the member at +0x60 with the flag set.
bool FUN_141da6c00(char* object)
{
    bool had = *reinterpret_cast<uint32_t*>(object + 0x70) != 0;
    FUN_141da9dd0(object + 0x60, true);
    return had;
}
}   // namespace f4m_141da6c00

// @f4 0x141da6e10
namespace f4m_141da6e10 {
// FUN_141da6e10: whether the pointer at +0x78 is set.
// src: reasoned (name unknown)
struct Object_141da6e10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    void*    value;  // 78

    bool FUN_141da6e10();
};

bool Object_141da6e10::FUN_141da6e10()
{
    return value != 0;
}
}   // namespace f4m_141da6e10

// @f4 0x141da6e20
namespace f4m_141da6e20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hclClothInstance;
class hkBitField;
class hkQsTransformf {};

namespace BSClothUtils
{
    void Teleport(hclClothInstance*, const hkQsTransformf&, const hkQsTransformf&, const hkBitField*, hkQsTransformf*);
}

extern hkQsTransformf DAT_1438314c0;

class BSClothExtraData
{
public:
    void FUN_141da6e20(const hkQsTransformf& transform);

    uint8_t unknown000[0x60];
    hclClothInstance** cloths;
    uint8_t unknown068[0x8];
    uint32_t count;
};

void BSClothExtraData::FUN_141da6e20(const hkQsTransformf& transform)
{
    hclClothInstance** current = count == 0 ? 0 : cloths;
    hclClothInstance** end = count == 0 ? 0 : cloths + count;
    for (; current != end; ++current)
        BSClothUtils::Teleport(*current, DAT_1438314c0, transform, 0, 0);
}
}   // namespace f4m_141da6e20

// @f4 0x141da6eb0
namespace f4m_141da6eb0 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
class hkMonitorStream {
public:
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : public Command {
        hkUint32 m_time0;
        hkUint32 m_time1;
        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };
    static __forceinline hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
    __forceinline char *getEnd() { return m_end.val(); }
    __forceinline char *getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char *ptr) { m_end = ptr; }

    hkPadSpu<char *> m_start;
    hkPadSpu<char *> m_end;
    hkPadSpu<char *> m_capacity;
    hkPadSpu<char *> m_capacityMinus16;
};

// The body of Havok's HK_TIMER_INTERN macro.
static __forceinline void hkTimerIntern(hkMonitorStream &mStream, const char *name) {
    if (mStream.memoryAvailable()) {
        hkMonitorStream::TimerCommand *h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd());
        h->m_commandAndMonitor = name;
        h->setTime();
        mStream.setEnd(reinterpret_cast<char *>(h + 1));
    }
}

class hkBitField {
public:
    hkArray<hkUint32> m_words;
    int m_numBits;
};

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3 &rot);

    float m_fW, m_fX, m_fY, m_fZ;
};

class NiAVObject {
public:
    char objectState00[0x10];
    BSFixedString m_name;
    char objectState18[0x18];
    NiTransform m_kLocal;
};

template <class T>
static inline T *arrayBegin(BSTArray<T, BSTArrayHeapAllocator> &array) {
    if (!array.size)
        return 0;
    return static_cast<T *>(array.data);
}

template <class T>
static inline T *arrayEnd(BSTArray<T, BSTArrayHeapAllocator> &array) {
    if (!array.size)
        return 0;
    return static_cast<T *>(array.data) + array.size;
}

class hkaSkeleton : public hkReferencedObject {
public:
    const char *m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<void *> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

namespace BSClothUtils {
class BSTransformSet;
}

class hclClothInstance {
public:
    char clothState00[0x40];
    hkArray<BSClothUtils::BSTransformSet *> m_transformSets;
};

class hclTransformSet : public hkReferencedObject {
public:
    virtual ~hclTransformSet();

    hkArray<hkMatrix4f> m_transforms;
    hkArray<hkMatrix4f> m_inverseTransposes;
};

namespace BSClothUtils {
class BSTransformSet : public hclTransformSet {
public:
    const NiTransform &GetRootTransform() const;
    void TransformUnparentedBones(const hkQsTransformf &arTransform);

    hkRefPtr<hkaSkeleton> spSkeleton;
    void *spUnparentedClothNode;
    hkBitField TransformsWritten;
    hkBitField TransformsNeededForScaling;
    hkBitField TransformsToPredict;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
    NiAVObject *GetBone(unsigned index) const {
        return static_cast<NiPointer<NiAVObject> *>(BoneMap.data)[index];
    }
    char setStateA0[0x188 - 0xa0];
    unsigned uiRootIdx;
};

void Teleport(hclClothInstance *apCloth, const hkQsTransformf &arPreviousWorldFromModel, const hkQsTransformf &arNewWorldFromModel, const hkBitField *apTransformsToUpdate, hkQsTransformf *apWorldDelta);
}

// Mask off the scale lane when extracting translation.
extern const __m128 DAT_142c49380;

static __forceinline void NI2HK(const NiTransform &arNiTran, hkQsTransformf &arhkTran) {
    NiQuaternion niRotation;
    hkQuaternionf &rotation = arhkTran.m_rotation;
    niRotation.FromRotation(arNiTran.m_Rotate);
    rotation.m_vec(0) = niRotation.m_fX;
    rotation.m_vec(1) = niRotation.m_fY;
    rotation.m_vec(2) = niRotation.m_fZ;
    rotation.m_vec(3) = niRotation.m_fW;
    rotation.normalize();
    hkVector4f translate;
    translate.load<4>(&arNiTran.m_Translate.x);
    hkVector4f& translation = arhkTran.m_translation;
    translation.m_quad = _mm_and_ps(translate.m_quad, DAT_142c49380);
    arhkTran.m_scale.setAll(translate.getComponent<3>());
}

template <class T>
struct ArrayIterator {
    T* current;
    T& operator*() const { return *current; }
    ArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const ArrayIterator& rhs) const { return current != rhs.current; }
};

class hclClothData;
class hclBSWorld;
class BSClothExtraData {
public:
    void TeleportToMatchBoneTransform(const BSFixedString &arBoneName);

    char extraData[24];
    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator> ClothDataA;
    char SkeletonSet[48];
    BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator> ClothInstanceA;
    hkRefPtr<hclBSWorld> spClothWorld;
};

// src: PC_PDB_2019 0x141da6eb0
void BSClothExtraData::TeleportToMatchBoneTransform(const BSFixedString &arBoneName) {
    {
        hkMonitorStream &mStream = hkMonitorStream::getInstance();
        hkTimerIntern(mStream, "TtTeleportToMatchBoneTransform");
    }
    typedef ArrayIterator<hkRefPtr<hclClothInstance> > Iterator;
    Iterator it = { arrayBegin(ClothInstanceA) };
    Iterator itEnd = { arrayEnd(ClothInstanceA) };
    for (; it != itEnd; ++it) {
        hclClothInstance *pCloth = *it;
        if (pCloth->m_transformSets.getSize() == 0)
            continue;
        BSClothUtils::BSTransformSet *pTransformSet = pCloth->m_transformSets[0];
        unsigned uiBoneCount = pTransformSet->BoneMap.size;
        unsigned uiRootIdx = pTransformSet->uiRootIdx;
        hkaSkeleton *pSkeleton = pTransformSet->spSkeleton;
        unsigned uiBone = 0;
        for (; uiBone < uiBoneCount; ++uiBone) {
            NiAVObject *pBone = pTransformSet->GetBone(uiBone);
            if (pBone && pBone->m_name.pData == arBoneName.pData)
                break;
        }
        if (uiBone == uiBoneCount)
            continue;
        hkQsTransformf rootFromBoneReferencePose = pSkeleton->m_referencePose[uiBone];
        hkQsTransformf rootFromBoneCurrent;
        NI2HK(pTransformSet->GetBone(uiBone)->m_kLocal, rootFromBoneCurrent);
        hkInt16 sParent = pSkeleton->m_parentIndices[uiBone];
        bool bReachedRoot = true;
        while (sParent != (hkInt16)uiRootIdx) {
            if (sParent == -1 || !pTransformSet->GetBone(sParent)) {
                bReachedRoot = false;
                break;
            }
            rootFromBoneReferencePose.setMul(pSkeleton->m_referencePose[sParent], rootFromBoneReferencePose);
            hkQsTransformf parentFromCur;
            NI2HK(pTransformSet->GetBone(sParent)->m_kLocal, parentFromCur);
            rootFromBoneCurrent.setMul(parentFromCur, rootFromBoneCurrent);
            sParent = pSkeleton->m_parentIndices[sParent];
        }
        if (!bReachedRoot)
            continue;
        hkQsTransformf rootDelta;
        rootDelta.setMulMulInverse(rootFromBoneCurrent, rootFromBoneReferencePose);
        hkQsTransformf originalTransform;
        NI2HK(pTransformSet->GetRootTransform(), originalTransform);
        hkQsTransformf newTransform = originalTransform;
        newTransform.setMulEq(rootDelta);
        hkQsTransformf worldDelta;
        BSClothUtils::Teleport(pCloth, originalTransform, newTransform, 0, &worldDelta);
        worldDelta.setMulMulInverse(newTransform, originalTransform);
        for (int i = 0; i < pCloth->m_transformSets.getSize(); ++i)
            pCloth->m_transformSets[i]->TransformUnparentedBones(worldDelta);
    }
    {
        hkMonitorStream &mStream = hkMonitorStream::getInstance();
        hkTimerIntern(mStream, DAT_142c630d0);
    }
}
}   // namespace f4m_141da6eb0
