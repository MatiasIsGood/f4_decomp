// src/f4staging/f4blk_1419a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419ab020
namespace f4m_1419ab020 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ab020)

struct hkMemoryAllocator_1419ab020 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419ab020 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419ab020 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419ab020*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419ab020<Elem_1419ab020>;
}   // namespace f4m_1419ab020

// @f4 0x1419ab080
namespace f4m_1419ab080 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ab080)

struct hkMemoryAllocator_1419ab080 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419ab080 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1419ab080 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419ab080*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419ab080<Elem_1419ab080>;
}   // namespace f4m_1419ab080

// @f4 0x1419ab0e0
namespace f4m_1419ab0e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ab0e0)

struct hkMemoryAllocator_1419ab0e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419ab0e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1419ab0e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419ab0e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419ab0e0<Elem_1419ab0e0>;
}   // namespace f4m_1419ab0e0

// @f4 0x1419ab380
namespace f4m_1419ab380 {
struct QwordArray_1419ab380 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, QwordArray_1419ab380* array, uint32_t itemSize);

uint64_t* FUN_1419ab380(QwordArray_1419ab380* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_1419ab380

// @f4 0x1419ab400
namespace f4m_1419ab400 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct BonePartition
{
    uint8_t unknown000[0x8];
    short startBone;
    short boneCount;
    uint8_t unknown00c[0x4];
};

struct hkaSkeleton
{
    uint8_t unknown000[0x78];
    BonePartition* partitions;
    int partitionCount;
};

short FUN_1419ab400(const hkaSkeleton* object, short boneIndex)
{
    int zero = 0;
    short index = (short)zero;
    int count = object->partitionCount;
    if (count > 0)
    {
        BonePartition* partitions = object->partitions;
        int target = boneIndex;
        for (; (int)index < count; ++index)
        {
            const BonePartition& partition = partitions[index];
            int before = zero;
            int after = zero;
            before = target < partition.startBone + partition.boneCount;
            after = partition.startBone <= target;
            if (before & after)
                return index;
        }
    }
    return -1;
}
}   // namespace f4m_1419ab400

// @f4 0x1419ab4d0
namespace f4m_1419ab4d0 {
struct QwordArray_1419ab380;

struct Object_1419ab4d0
{
    uint16_t unk00;      
    uint16_t unk02;      
    uint16_t unk04;      
    uint16_t unk06;      
    uint64_t unk08;      
    __m128 unk10;        
    __m128 unk20;        
    __m128 unk30;        
    __m128 unk40;        
    __m128 unk50;        
    __m128 unk60;        
};

struct EntryArray_1419ab4d0
{
    Object_1419ab4d0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_1419ab380*,uint32_t);

void FUN_1419ab4d0(EntryArray_1419ab4d0* array, const Object_1419ab4d0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (QwordArray_1419ab380*)array, 0x70);

    Object_1419ab4d0* slot = array->data + array->size;
    slot->unk00 = entry->unk00;
    slot->unk02 = entry->unk02;
    slot->unk04 = entry->unk04;
    slot->unk06 = entry->unk06;
    slot->unk10 = entry->unk10;
    slot->unk20 = entry->unk20;
    slot->unk30 = entry->unk30;
    slot->unk40 = entry->unk40;
    slot->unk50 = entry->unk50;
    slot->unk60 = entry->unk60;

    ++array->size;
}
}   // namespace f4m_1419ab4d0

// @f4 0x1419ab570
namespace f4m_1419ab570 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void setSize(int size, const T& fill);
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkaSkeletonMapperData { public: struct PartitionMappingRange { int m_startMappingIndex; int m_numMappings; }; };
typedef hkaSkeletonMapperData::PartitionMappingRange CState;

// src: PC_PDB_2019 0x1419ab570
template <>
void hkArray<CState, hkContainerHeapAllocator>::setSize(int size, const CState& fill) {
    reserve(size);
    const int numToFill = size - m_size;
    CState* dst = m_data + m_size;
    for (int i = 0; i < numToFill; ++i)
        dst[i] = fill;
    m_size = size;
}
}   // namespace f4m_1419ab570

// @f4 0x1419ab660
namespace f4m_1419ab660 {
// src: PC_PDB_2019 0x1419ab660 (hkaAnimationBinding::findTrackIndexFromBoneIndex)
// The track that drives boneIndex: the bone itself without a mapping, the same index when it maps to itself,
// otherwise the first track mapped to it, or -1.
short FUN_1419ab660(short boneIndex, int numTracks, const short* trackToBoneIndices)
{
    if (!trackToBoneIndices) {
        return boneIndex;
    }
    if (boneIndex < numTracks && trackToBoneIndices[boneIndex] == boneIndex) {
        return boneIndex;
    }
    for (short i = 0; i < numTracks; i++) {
        if (trackToBoneIndices[i] == boneIndex) {
            return i;
        }
    }
    return -1;
}
}   // namespace f4m_1419ab660

// @f4 0x1419ab6c0
namespace f4m_1419ab6c0 {
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

class hkaAnimation;

template<typename T>
class hkRefPtr
{
public:
    T* m_pntr;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    enum BlendHint {};

    bool isMonotonic() const;

    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
    hkArray<short, hkContainerHeapAllocator> m_transformTrackToBoneIndices;
    hkArray<short, hkContainerHeapAllocator> m_floatTrackToFloatSlotIndices;
    hkArray<short, hkContainerHeapAllocator> m_partitionIndices;
    hkEnum<BlendHint, signed char> m_blendHint;
};

// True when both track-to-index maps are strictly increasing.
// src: PC_PDB_2019 0x1419ab6c0
bool hkaAnimationBinding::isMonotonic() const
{
    for (int i = 1; i < m_transformTrackToBoneIndices.getSize(); i++)
    {
        if (m_transformTrackToBoneIndices[i] <= m_transformTrackToBoneIndices[i - 1])
            return false;
    }
    for (int i = 1; i < m_floatTrackToFloatSlotIndices.getSize(); i++)
    {
        if (m_floatTrackToFloatSlotIndices[i] <= m_floatTrackToFloatSlotIndices[i - 1])
            return false;
    }
    return true;
}
}   // namespace f4m_1419ab6c0

// @f4 0x1419ab740
namespace f4m_1419ab740 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0xc];
    int m38; // +0x38
};


int FUN_1419ab740(Object* apArg1)
{
    apArg1->m28 = 0;
    apArg1->m38 = 0;
    return 0;
}
}   // namespace f4m_1419ab740

// @f4 0x1419ab950
namespace f4m_1419ab950 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    float m10; // +0x10
    uint8_t pad14[0x24];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(float, void*, void*);
};


void FUN_1419ab950(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m38->m18->vf4(apArg1->m10, apArg2, apArg3);
}
}   // namespace f4m_1419ab950

// @f4 0x1419ab980
namespace f4m_1419ab980 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkQsTransformf;

struct TrackDispatcher {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(float reference, unsigned int trackCount, hkQsTransformf* transforms, unsigned int count, float* weights);
};

struct AnimationTarget {
    uint8_t unknown000[0x18];
    TrackDispatcher* unknown018;
};

struct hkaDefaultAnimationControl {
    uint8_t unknown000[0x10];
    float unknown010;
    uint8_t unknown014[0x24];
    AnimationTarget* unknown038;
};

void FUN_1419ab980(const hkaDefaultAnimationControl* object, unsigned int trackCount, hkQsTransformf* transforms, unsigned int count, float* weights)
{
    TrackDispatcher* dispatcher = object->unknown038->unknown018;
    dispatcher->unknown028(object->unknown010, trackCount, transforms, count, weights);
}
}   // namespace f4m_1419ab980

// @f4 0x1419ab9c0
namespace f4m_1419ab9c0 {
struct Object;

struct Object
{
    char pad0[0x38];
    void* m38; // +0x38
};


void FUN_1419abcd0(void*);

struct HkReferencedObject
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2() throw();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff0000 & oldVal) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* __restrict o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long oldVal, newVal;
        long* word = (long*)&o->m8;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((0xffff & newVal) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1419ab9c0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if ((&apArg1->m38)[0] != 0)
    {
        HkRemoveReference((apArg1->m38));
    }
    apArg1->m38 = apArg2;
    FUN_1419abcd0(apArg1);
}
}   // namespace f4m_1419ab9c0

// @f4 0x1419aba60
namespace f4m_1419aba60 {
// src: PC_PDB_2019 0x1419aba60

extern char DAT_14382a4d0;
extern void FUN_1414d7200(void*, void*, int);

// A Havok array of pointers: data, size, and the capacity with its flag bits.
struct Array_1419aba60
{
    void* m_data;
    int m_size;
    int m_capacity;
};

// The listener owner: its listener array at +0x40.
struct Owner_1419aba60
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    Array_1419aba60 m_listeners;  // 40
    float m_motionTrackWeight;    // 50
};

// Appends a listener pointer to the owner's array, growing it by one step first when it is full.
void FUN_1419aba60(Owner_1419aba60* self, void* listener)
{
    Array_1419aba60& a = self->m_listeners;
    int n = a.m_capacity & 0x3fffffff;
    if (a.m_size == n)
        FUN_1414d7200(&DAT_14382a4d0, &a, 8);
    ((void**)a.m_data)[a.m_size] = listener;
    ++a.m_size;
}
}   // namespace f4m_1419aba60

// @f4 0x1419abb20
namespace f4m_1419abb20 {
// src: PC_PDB_2019 0x1419abb20
class hkaAnimationControl {
public:
    bool hasExtractedMotion() const;
};

bool hkaAnimationControl::hasExtractedMotion() const
{
    void* binding = *(void**)((char*)this + 0x38);
    return binding != 0 &&
        *(void**)((char*)(*(void**)((char*)binding + 0x18)) + 0x20) != 0;
}
}   // namespace f4m_1419abb20

// @f4 0x1419abb40
namespace f4m_1419abb40 {
// src: PC_PDB_2019 0x1419abb40

class hkQsTransformf;

class hkaAnimationControl
{
public:
    virtual void getExtractedMotionDeltaReferenceFrame(
        float deltaTime, hkQsTransformf& deltaMotionOut) const;

protected:
    void getExtractedMotionDeltaReferenceFrameInternal(
        float deltaTime, hkQsTransformf& deltaMotionOut, float fromTime, float toTime) const;
};

void hkaAnimationControl::getExtractedMotionDeltaReferenceFrame(
    float deltaTime, hkQsTransformf& deltaMotionOut) const
{
    getExtractedMotionDeltaReferenceFrameInternal(deltaTime, deltaMotionOut, 0.0f, 0.0f);
}
}   // namespace f4m_1419abb40

// @f4 0x1419abb60
namespace f4m_1419abb60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};


int FUN_1419abb60(Object* apArg1)
{
    return apArg1->m38->m18->m18;
}
}   // namespace f4m_1419abb60

// @f4 0x1419abb80
namespace f4m_1419abb80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x1c];
    int m1c; // +0x1c
};


int FUN_1419abb80(Object* apArg1)
{
    return apArg1->m38->m18->m1c;
}
}   // namespace f4m_1419abb80

// @f4 0x1419abba0
namespace f4m_1419abba0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


int FUN_1419abba0(Object* apArg1)
{
    return apArg1->m38->m28;
}
}   // namespace f4m_1419abba0

// @f4 0x1419abbb0
namespace f4m_1419abbb0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* FUN_1419abbb0(Object* apArg1)
{
    return apArg1->m38->m20;
}
}   // namespace f4m_1419abbb0

// @f4 0x1419abbc0
namespace f4m_1419abbc0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};


int FUN_1419abbc0(Object* apArg1)
{
    return apArg1->m38->m38;
}
}   // namespace f4m_1419abbc0

// @f4 0x1419abbd0
namespace f4m_1419abbd0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


void* FUN_1419abbd0(Object* apArg1)
{
    return apArg1->m38->m30;
}
}   // namespace f4m_1419abbd0

// @f4 0x1419abbe0
namespace f4m_1419abbe0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x48];
    int m48; // +0x48
};


int FUN_1419abbe0(Object* apArg1)
{
    return apArg1->m38->m48;
}
}   // namespace f4m_1419abbe0

// @f4 0x1419abbf0
namespace f4m_1419abbf0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void* FUN_1419abbf0(Object* apArg1)
{
    return apArg1->m38->m40;
}
}   // namespace f4m_1419abbf0

// @f4 0x1419abc00
namespace f4m_1419abc00 {
// src: PC_PDB_2019 0x1419abc00

// hkaAnimationControl::getSkeletonMapper - virtual slot 17.
// The control has no skeleton mapper to hand out here, so it returns null.

class hkaSkeletonMapper;

class hkaAnimationControl
{
public:
    virtual const hkaSkeletonMapper* getSkeletonMapper() const;
};

const hkaSkeletonMapper* hkaAnimationControl::getSkeletonMapper() const
{
    return 0;
}
}   // namespace f4m_1419abc00

// @f4 0x1419abc10
namespace f4m_1419abc10 {
// src: PC_PDB_2019 0x1419abc10

extern __m128 DAT_143828480;    // the unit scale triple
extern __m128 DAT_143828650;    // the identity rotation

struct hkVector4f
{
    __m128 m_quad;
};

struct hkQuaternionf
{
    __m128 m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;   // 0x00
    hkQuaternionf m_rotation;   // 0x10
    hkVector4f m_scale;         // 0x20

    void setIdentity()
    {
        m_translation.m_quad = _mm_setzero_ps();
        m_rotation.m_vec = DAT_143828650;
        m_scale.m_quad = DAT_143828480;
    }
};

class hkaAnimation;

// An animation samples the motion delta between two times.
class hkaAnimation
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void getExtractedMotionDelta( float localTime, float futureLocalTime, int loops,
                                          hkQsTransformf& deltaMotionOut, float cropStartAmount,
                                          float cropEndAmount ) const;
};

class hkaAnimationBinding
{
public:
    void* m_vtable;                     // 0x00
    int m_referenceCount;               // 0x08
    int m_pad0c;                        // 0x0c
    void* m_pad10;                      // 0x10
    const hkaAnimation* m_animation;    // 0x18
};

struct hkArrayStub
{
    void* m_data;       // 0x00
    int m_size;         // 0x08
    int m_capacity;     // 0x0c
};

class hkaAnimationControl
{
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void getFutureLocalTimeAndNumLoops( float deltaTime, float& futureLocalTime, int& loops ) const;

    void getExtractedMotionDeltaReferenceFrameInternal( float deltaTime, hkQsTransformf& deltaMotionOut,
                                                        float cropStartAmount, float cropEndAmount ) const;

    int m_referenceCount;                    // 0x08
    float m_pad0c;                           // 0x0c
    float m_localTime;                       // 0x10
    float m_weight;                          // 0x14
    hkArrayStub m_transformTrackWeights;     // 0x18
    hkArrayStub m_floatTrackWeights;         // 0x28
    const hkaAnimationBinding* m_binding;    // 0x38
    hkArrayStub m_listeners;                 // 0x40
    float m_motionTrackWeight;               // 0x50
};

bool FUN_1419abb20( const hkaAnimationControl* pControl );  // hkaAnimationControl::hasExtractedMotion

void hkaAnimationControl::getExtractedMotionDeltaReferenceFrameInternal(
    float deltaTime, hkQsTransformf& deltaMotionOut, float cropStartAmount, float cropEndAmount ) const
{
    if ( !FUN_1419abb20( this ) )
    {
        deltaMotionOut.setIdentity();
        return;
    }

    float futureLocalTime;
    int loops;
    getFutureLocalTimeAndNumLoops( deltaTime, futureLocalTime, loops );

    const hkaAnimation* animation = m_binding->m_animation;
    animation->getExtractedMotionDelta( m_localTime, futureLocalTime, loops, deltaMotionOut,
                                        cropStartAmount, cropEndAmount );
}
}   // namespace f4m_1419abc10

// @f4 0x1419abcd0
namespace f4m_1419abcd0 {
// src: PC_PDB_2019 0x1419abcd0

class hkaAnimationBinding;
class hkaAnimationControl;

class hkaAnimation
{
public:
    virtual ~hkaAnimation() {}
    int m_reserved08[4];                 // 0x08 .. 0x18
    int m_numTransformTracks;            // 0x18
    int m_numFloatTracks;                // 0x1c
};

class hkaAnimationBinding
{
public:
    virtual ~hkaAnimationBinding() {}
    char m_reserved08[0x10];             // 0x08 .. 0x18
    hkaAnimation const* m_animation;     // 0x18
};

class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;                                              // 0x10
    float m_weight;                                                 // 0x14
    hkArray<unsigned char, hkContainerHeapAllocator> m_transformTrackWeights; // 0x18
    hkArray<unsigned char, hkContainerHeapAllocator> m_floatTrackWeights;     // 0x28
    hkaAnimationBinding const* m_binding;                           // 0x38
    hkArray<hkaAnimationControl*, hkContainerHeapAllocator> m_listeners;      // 0x40
    float m_motionTrackWeight;                                      // 0x50

protected:
    void initWeights();
};

void hkaAnimationControl::initWeights()
{
    if (m_binding)
    {
        m_transformTrackWeights.reserve(16);
        m_transformTrackWeights.setSize(m_binding->m_animation->m_numTransformTracks, (unsigned char)0xff);
        m_floatTrackWeights.reserve(16);
        m_floatTrackWeights.setSize(m_binding->m_animation->m_numFloatTracks, (unsigned char)0xff);
    }
}
}   // namespace f4m_1419abcd0

// @f4 0x1419abf20
namespace f4m_1419abf20 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419abf20)

struct hkMemoryAllocator_1419abf20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419abf20 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419abf20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419abf20*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419abf20<Elem_1419abf20>;
}   // namespace f4m_1419abf20

// @f4 0x1419abf90
namespace f4m_1419abf90 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1419abf90 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1419abf90();
};

hkRefPtr_1419abf90::~hkRefPtr_1419abf90() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1419abf90

// @f4 0x1419abff0
namespace f4m_1419abff0 {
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

void FUN_1419abff0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419abff0
