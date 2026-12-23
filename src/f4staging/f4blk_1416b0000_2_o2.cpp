// src/f4staging/f4blk_1416b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1416b2040
namespace f4m_1416b2040 {
// The MemoryManager singleton state used by array allocations.
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
// BSTPoint2<char, BSTPointDefaultOps<char>>::ZERO // src: PDB 1.10.155
extern unsigned char DAT_145b5bc20;
extern unsigned char DAT_145b5bc21;

void FUN_141b0f450(void* bInitialized, void* uiinitFence);   // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* FUN_141b0efd0(void* memoryManager, uint64_t byteCount, unsigned int alignment,
                    bool zeroFill);                          // MemoryManager::Allocate // src: PDB 1.10.155

struct BSTPointDefaultOps {};   // src: PDB 1.10.155

template <class T, class Ops>
struct BSTPoint2 {   // src: PDB 1.10.155
    T x;
    T y;
};

// src: F4SE (vtable order), PDB 1.10.155 (DoRead, m_uiAbsoluteCurrentPos)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t offset);
    virtual uint64_t GetOffset();
    virtual int64_t Unk_04(void* argument);
    virtual uint64_t DoRead(void* buffer, unsigned int bytes);

    uint64_t m_uiAbsoluteCurrentPos;

    // Reads through the stream's virtual reader and advances the absolute position.
    void Read(void* buffer, unsigned int bytes) { m_uiAbsoluteCurrentPos += DoRead(buffer, bytes); }
};

struct AnimationBoneTransform {   // src: PDB 1.10.155 (name and size; fields reasoned)
    float translate[3];
    float rotation[4];

    // Array allocations go through the game's memory manager.
    static void* operator new[](size_t byteCount) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, byteCount, 0, false);
    }
};

template <class T>
class AnimationStanceFireLocationData : public T {   // src: PDB 1.10.155
public:
    BSTPoint2<char, BSTPointDefaultOps> GridExtents;
    BSTPoint2<int, BSTPointDefaultOps> GridStart;
    BSTPoint2<int, BSTPointDefaultOps> GridSize;
    T* pFireLocationGridArray;

    // LoadBinary // src: PDB 1.10.155
    void LoadBinary(NiBinaryStream* arStream);
};

template <class T>
void AnimationStanceFireLocationData<T>::LoadBinary(NiBinaryStream* arStream)
{
    arStream->Read(this, sizeof(T));
    arStream->Read(&GridExtents.x, 1);
    arStream->Read(&GridExtents.y, 1);
    arStream->Read(&GridStart.x, 4);
    arStream->Read(&GridStart.y, 4);
    arStream->Read(&GridSize.x, 4);
    arStream->Read(&GridSize.y, 4);

    unsigned int count = GridExtents.x * GridExtents.y;
    if (count > 1) {
        pFireLocationGridArray = new T[count];
        for (unsigned int i = 0; i < count; ++i)
            arStream->Read(pFireLocationGridArray + i, sizeof(T));
    } else {
        if (count != 0) {
            T discarded;   // the single element is read only to advance the stream
            arStream->Read(&discarded, sizeof(T));
            GridExtents.x = DAT_145b5bc20;
            GridExtents.y = DAT_145b5bc21;
        }
        pFireLocationGridArray = nullptr;
    }
}

template class AnimationStanceFireLocationData<AnimationBoneTransform>;
}   // namespace f4m_1416b2040

// @f4 0x1416b21f0
namespace f4m_1416b21f0 {
// The MemoryManager singleton state used by array allocations.
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
// BSTPoint2<char, BSTPointDefaultOps<char> >::ZERO // src: PDB 1.10.155
extern unsigned char DAT_145b5bc20;
extern unsigned char DAT_145b5bc21;

void FUN_141b0f450(void* bInitialized, void* uiinitFence);   // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* FUN_141b0efd0(void* memoryManager, uint64_t byteCount, unsigned int alignment,
                    bool zeroFill);                          // MemoryManager::Allocate // src: PDB 1.10.155

struct BSTPointDefaultOps {};   // src: PDB 1.10.155

template <class T, class Ops>
struct BSTPoint2 {   // src: PDB 1.10.155
    T x;
    T y;
};

// src: F4SE (vtable order), PDB 1.10.155 (DoRead, m_uiAbsoluteCurrentPos)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t offset);
    virtual uint64_t GetOffset();
    virtual int64_t Unk_04(void* argument);
    virtual uint64_t DoRead(void* buffer, unsigned int bytes);

    uint64_t m_uiAbsoluteCurrentPos;

    // Reads through the stream's virtual reader and advances the absolute position.
    void Read(void* buffer, unsigned int bytes) { m_uiAbsoluteCurrentPos += DoRead(buffer, bytes); }
};

struct NiPoint3 {   // src: PDB 1.10.155
    float x;
    float y;
    float z;

    // Array allocations go through the game's memory manager.
    static void* operator new[](size_t byteCount) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, byteCount, 0, false);
    }
};

template <class T>
class AnimationStanceFireLocationData : public T {   // src: PDB 1.10.155
public:
    BSTPoint2<char, BSTPointDefaultOps> GridExtents;
    BSTPoint2<float, BSTPointDefaultOps> GridStart;
    BSTPoint2<float, BSTPointDefaultOps> GridSize;
    T* pFireLocationGridArray;

    // LoadBinary // src: PC_PDB_2019 0x1416b21f0
    void LoadBinary(NiBinaryStream* arStream);
};

template <class T>
void AnimationStanceFireLocationData<T>::LoadBinary(NiBinaryStream* arStream)
{
    arStream->Read(this, sizeof(T));
    arStream->Read(&GridExtents.x, 1);
    arStream->Read(&GridExtents.y, 1);
    arStream->Read(&GridStart.x, 4);
    arStream->Read(&GridStart.y, 4);
    arStream->Read(&GridSize.x, 4);
    arStream->Read(&GridSize.y, 4);

    unsigned int count = GridExtents.x * GridExtents.y;
    if (count > 1) {
        pFireLocationGridArray = new T[count];
        for (unsigned int i = 0; i < count; ++i)
            arStream->Read(pFireLocationGridArray + i, sizeof(T));
    } else {
        if (count != 0) {
            T discarded;   // the single element is read only to advance the stream
            arStream->Read(&discarded, sizeof(T));
            GridExtents.x = DAT_145b5bc20;
            GridExtents.y = DAT_145b5bc21;
        }
        pFireLocationGridArray = nullptr;
    }
}

template class AnimationStanceFireLocationData<NiPoint3>;
}   // namespace f4m_1416b21f0

// @f4 0x1416b23a0
namespace f4m_1416b23a0 {
struct CountingRecordStream {
  void **vtable;
  uint64_t transferred;
};

// src: reasoned transfer of three consecutive 28-byte records.
void TransferThreeRecords(void *records, CountingRecordStream *stream) {
  uint8_t *record = static_cast<uint8_t *>(records);
  uint64_t remaining = 3;
  do {
    typedef uint64_t (*Transfer)(CountingRecordStream *, void *, uint64_t);
    uint64_t transferred =
        reinterpret_cast<Transfer>(stream->vtable[5])(stream, record, 0x1C);
    record += 0x1C;
    stream->transferred += transferred;
  } while (--remaining);
}
}   // namespace f4m_1416b23a0

// @f4 0x1416b23f0
namespace f4m_1416b23f0 {
// The stream's vtable, addressed by the read slot.  src: reasoned name
struct StreamVtable {
    void* pad00[5];
    size_t (*read)(void* self, void* dest, size_t size);   // +0x28
};

// The stream being read.  src: reasoned name
struct Stream {
    StreamVtable* vtable;   // +0x00
    char* position;         // +0x08
};

// Reads three twelve-byte records into the destination.
void FUN_1416b23f0(char* dest, Stream* stream)
{
    int64_t count = 3;
    do {
        size_t size = stream->vtable->read(stream, dest, 12);
        dest += 12;
        stream->position += size;
    } while (--count != 0);
}
}   // namespace f4m_1416b23f0

// @f4 0x1416b24f0
namespace f4m_1416b24f0 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_1416b24f0(Arg* first, Arg* second);
};

void FUN_1416b2720(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_1416b24f0(Arg* first, Arg* second)
{
    FUN_1416b2720(&member, first, &second);
    return true;
}
}   // namespace f4m_1416b24f0

// @f4 0x1416b2510
namespace f4m_1416b2510 {
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_1416b25d0(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1416b2510(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                FUN_1416b25d0(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1416b2510

// @f4 0x1416b25d0
namespace f4m_1416b25d0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1416b16e0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1416b25d0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1416b16e0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1416b25d0

// @f4 0x1416b2720
namespace f4m_1416b2720 {
struct Result {
    unsigned char flag;
};

struct Hash {
    unsigned int value;
};

struct Container {
    char padding[0xd8];
    void* field_d8;
};

extern void FUN_141b10830(Hash* out, void* value, int flag);
extern bool FUN_1416af420(Container* self, void* table, unsigned int hash, void** key, void* extra, Result* result);
extern void FUN_1416b2510(Container* self);

// Looks a key up, refreshing the container until the lookup succeeds.
bool FUN_1416b2720(Container* self, void** key, void* extra)
{
    Hash hashed;
    Result result;
    FUN_141b10830(&hashed, *key, 0);
    unsigned int hash = hashed.value;
    bool found = FUN_1416af420(self, self->field_d8, hash, key, extra, &result);
    while (!found) {
        FUN_1416b2510(self);
        found = FUN_1416af420(self, self->field_d8, hash, key, extra, &result);
    }
    return found;
}
}   // namespace f4m_1416b2720

// @f4 0x1416b27b0
namespace f4m_1416b27b0 {
// BSTArrayHeapAllocator::Allocate (0x141b10ff0) and ::Reallocate (0x141b11070) are not declared on the allocator in
// the shared BSTArray.h yet, so they are called through their address placeholders.
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A point in space.  src: PC_PDB_2019 (class name)
class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

// The positions of the stance nodes.  src: PC_PDB_2019 (class layout)
template <class T>
class AnimationStanceNodeLocationData
{
public:
    // The engine declares this empty destructor (0x1416afed0); the array code is built around it.
    ~AnimationStanceNodeLocationData() {}

    T NodeLocationArray[3];
};

// src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T;
        }
    }

    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }
};

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        // Already the requested size; the game sets the flag here as well.
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = FUN_141b10ff0(this, aiNewSize, sizeof(T));
        } else {
            result = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

// src: PC_PDB_2019 0x1416b27b0
template bool BSTArray<BSTTuple<uint32_t, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_1416b27b0

// @f4 0x1416b2a20
namespace f4m_1416b2a20 {
extern int DAT_142dc0c58[];

void *FUN_1416b2a20(void *object) {
  const char *bytes = static_cast<const char *>(object);
  uint8_t third = bytes[3];
  uint8_t second = bytes[2];
  int offset = DAT_142dc0c58[third] + ((second + 2) << 5);
  return static_cast<char *>(object) + offset;
}
}   // namespace f4m_1416b2a20

// @f4 0x1416b2a50
namespace f4m_1416b2a50 {
// Stand-in (Q5 flagged until include/ has the class).
struct Cls1416b2a50 {
    uint32_t f00;       // +0x00
    uint8_t f04;        // +0x04

    Cls1416b2a50* FUN_1416b2a50();
};

Cls1416b2a50* Cls1416b2a50::FUN_1416b2a50()
{
    return (Cls1416b2a50*)((char*)this + (f04 ? 0x10 : 0));
}
}   // namespace f4m_1416b2a50

// @f4 0x1416b2a70
namespace f4m_1416b2a70 {
// Reasoned: the address of a part chosen by two flags in the byte at 0x04 (16 bytes each).
struct FUN_1416b2a70_Object
{
    void* FUN_1416b2a70();

    uint32_t unk00;
    uint8_t  flags; // 0x04
};

void* FUN_1416b2a70_Object::FUN_1416b2a70()
{
    uint8_t f = flags;
    int32_t offset = (f ? 0x10 : 0) + (int32_t)(((uint64_t)f << 3) & 0x10);
    return (char*)this + offset;
}
}   // namespace f4m_1416b2a70

// @f4 0x1416b2aa0
namespace f4m_1416b2aa0 {
namespace hknpStreamContactSolverTypes {
struct __declspec(align(16)) JacModHdr {
    hkUint32 m_enabledModifiers;
    unsigned char m_modifierFlags;
};
static_assert(sizeof(JacModHdr) == 16, "Jacobian modifier header stride");

struct JacModMfoldData;
}

class hknpStreamContactJacobianUtil {
public:
    static hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(
        const hknpStreamContactSolverTypes::JacModHdr* header);
};

// src: PC_PDB_2019 0x1416b2aa0
hknpStreamContactSolverTypes::JacModMfoldData* hknpStreamContactJacobianUtil::getJacModMfoldData(
    const hknpStreamContactSolverTypes::JacModHdr* header)
{
    const unsigned char flags = header->m_modifierFlags;
    const hk_size_t blockSize = sizeof(hknpStreamContactSolverTypes::JacModHdr);
    const int headerBytes = flags ? static_cast<int>(blockSize) : 0;
    const int surfaceVelocityBytes = static_cast<int>(hkUlong(flags) << 3) & static_cast<int>(blockSize);
    const int otherModifierBytes = static_cast<int>(hkUlong(flags) << 4) & static_cast<int>(blockSize);
    const int offset = surfaceVelocityBytes + otherModifierBytes + headerBytes;
    return reinterpret_cast<hknpStreamContactSolverTypes::JacModMfoldData*>(
        reinterpret_cast<unsigned char*>(const_cast<hknpStreamContactSolverTypes::JacModHdr*>(header)) + offset);
}
}   // namespace f4m_1416b2aa0

// @f4 0x1416b2ae0
namespace f4m_1416b2ae0 {
struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};

struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};

class hknpMotion { public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

struct hknpStreamContactJacobian {
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector3 m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpStreamContactJacobianUtil {
    // src: PC_PDB_2019 0x1416b2ae0
    static void getProjVelDiff(const hknpStreamContactJacobian* jh, int numPoints, const hknpMotion& motionA, const hknpMotion& motionB, hkSimdFloat32* dv);
};

// src: PC_PDB_2019 0x1416b2ae0
void hknpStreamContactJacobianUtil::getProjVelDiff(const hknpStreamContactJacobian* jh, int numPoints, const hknpMotion& motionA, const hknpMotion& motionB, hkSimdFloat32* dv)
{
    const hkVector4f* __restrict ja;
    ja = (const hkVector4f*)((const char*)jh + 0x40);
    for (int i = 0; numPoints > i; ++i) {
        hkVector4f v=(&motionA.m_linearVelocity)[0];
        hkVector4f d=ja[1];
        hkVector4f a=(&motionA.m_angularVelocity)[0];
        v.sub((&motionB.m_linearVelocity)[0]);
        d.mul((&motionB.m_angularVelocity)[0]);
        a.mul(ja[0]);
        v.mul(jh->m_normal);
        d.add(a);
        d.add(v);
        dv[i]=d.horizontalAdd<3>();
        ja += 2;
    }
}
}   // namespace f4m_1416b2ae0

// @f4 0x1416b2b50
namespace f4m_1416b2b50 {
// src: reasoned; the address of the +0xc part of 32-byte record i + 2. Name unknown.
void* FUN_1416b2b50(char* object, int index)
{
    return object + 0xc + ((index + 2) << 5);
}
}   // namespace f4m_1416b2b50

// @f4 0x1416b2b70
namespace f4m_1416b2b70 {
// src: reasoned - constant getter
int FUN_1416b2b70()
{
    return 0x20;
}
}   // namespace f4m_1416b2b70

// @f4 0x1416b2b80
namespace f4m_1416b2b80 {
// src: reasoned; the address of the +0x1c part of 32-byte record i + 2. Name unknown.
void* FUN_1416b2b80(char* object, int index)
{
    return object + 0x1c + ((index + 2) << 5);
}
}   // namespace f4m_1416b2b80

// @f4 0x1416b2ba0
namespace f4m_1416b2ba0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x2];
    unsigned char m2; // +0x2
    unsigned char m3; // +0x3
};

struct Object2
{
    uint8_t pad0[0xc];
    float mc; // +0xc
    uint8_t pad10[0xc];
    float m1c; // +0x1c
    uint8_t pad20[0x1c];
    float m3c; // +0x3c
    uint8_t pad40[0xc];
    float m4c; // +0x4c
    uint8_t pad50[0x1c];
    float m6c; // +0x6c
    uint8_t pad70[0xc];
    float m7c; // +0x7c
};


void FUN_1416b2ba0(Object* apArg1, float apArg2, float apArg3)
{
    if (3 <= apArg1->m3)
    {
        Object2* sub = (Object2*)((uint8_t*)apArg1 + ((__int64)((apArg1->m2 + 2) << 5)));
        float value4 = sub->m4c * apArg2;
        sub->m1c = apArg2 * sub->m1c;
        sub->m4c = value4;
        (&sub->m6c)[0] = (apArg2 * sub->m6c);
        {
            float value6 = apArg3 * (&sub->m3c)[0];
            sub->mc = sub->mc * apArg3;
            (&sub->m3c)[0] = value6;
            sub->m7c = apArg3 * (&sub->m7c)[0];
        }
    }
}
}   // namespace f4m_1416b2ba0

// @f4 0x1416b2c10
namespace f4m_1416b2c10 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
};

void FUN_1416b2c10(UnkObject* self) {
    self->unk05 = 3;
}
}   // namespace f4m_1416b2c10

// @f4 0x1416b2c20
namespace f4m_1416b2c20 {
// src: reasoned layout from this setter
struct State_1416b2c20 {
    unsigned char bit0 : 1;   // 00
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    unsigned char dirty : 1;
    unsigned char unk01[5];
    unsigned char marker;     // 06
    unsigned char unk07[0x11];
    float value;              // 18
};

// src: reasoned; stores the value, clears bit 3 and sets the marker byte to 0xff. Name unknown.
void FUN_1416b2c20(State_1416b2c20* state, float value)
{
    state->dirty = 0;
    state->value = value;
    state->marker = 0xff;
}
}   // namespace f4m_1416b2c20

// @f4 0x1416b2c40
namespace f4m_1416b2c40 {
struct hkVector4f
{
    float& operator()(int i) { return m_quad.m128_f32[i]; }
    __m128 m_quad;
};

struct hknpStreamContactJacobian
{
    struct JacAng
    {
        hkVector4f m_angular[2];    // effective mass in m_angular[0](3)
    };

    uint8_t m_type;
    uint8_t m_flags;
    uint8_t m_numPoints;
    char pad03[0x3d];
    JacAng m_jacAng[1];             // 0x40
};

struct hknpStreamContactJacobianUtil
{
    static void scaleEffectiveMass(hknpStreamContactJacobian* jh, float factor);
};

// src: PC_PDB_2019 0x1416b2c40
void hknpStreamContactJacobianUtil::scaleEffectiveMass(hknpStreamContactJacobian* jh, float factor)
{
    hknpStreamContactJacobian::JacAng* ja = jh->m_jacAng;
    const int numPoints = jh->m_numPoints;
    for (int i = 0; i < numPoints; i++)
    {
        ja->m_angular[0](3) *= factor;
        ja++;
    }
}
}   // namespace f4m_1416b2c40

// @f4 0x1416b2ce0
namespace f4m_1416b2ce0 {
struct Slot_1416b2ce0
{
    char pad00[0x1c];
    float timer;            // 0x1c
};

struct Owner_1416b2ce0
{
    char pad00[2];
    uint8_t count;          // 0x02
    char pad03[0x40 - 3];
    Slot_1416b2ce0 slots[1];   // 0x40

    void FUN_1416b2ce0(float scale);
};

void Owner_1416b2ce0::FUN_1416b2ce0(float scale)
{
    Slot_1416b2ce0* slot = slots;
    int n = count;
    for (int i = 0; i < n; ++i, ++slot)
    {
        if (slot->timer > 0.0f)
            slot->timer *= scale;
    }
}
}   // namespace f4m_1416b2ce0
