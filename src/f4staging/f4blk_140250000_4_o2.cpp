// src/f4staging/f4blk_140250000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x140254010
namespace f4m_140254010 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_pad_0000[8];
};

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

class hknpCollisionFilter
{
public:
    unsigned char m_pad_0000[24];
};

class hknpModifierManager
{
public:
    unsigned char m_pad_0000[0x5E8];                        // +0x000
    hknpCollisionFilter* m_collisionFilter;                 // +0x5E8
};

class hknpWorld
{
public:
    hknpCollisionFilter const* getCollisionFilter() const;

    unsigned char m_pad_0000[0x150];                        // +0x000
    hknpModifierManager* m_modifierManager;                 // +0x150
    unsigned char m_pad_0158[0x690 - 0x158];                // +0x158
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

// src: PC_PDB_2019 0x140254010
hknpCollisionFilter const* hknpWorld::getCollisionFilter() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_modifierManager->m_collisionFilter;
}
}   // namespace f4m_140254010

// @f4 0x140254200
namespace f4m_140254200 {
// src: PC_PDB_2019 0x140254200

// 16-byte SIMD vector used by the physics shapes (hkVector4f in the original headers).
struct hkVector4f
{
    __m128 m_quad;
};

// A relative array: the two 16-bit header words sit inline, the elements live at
// a byte offset measured from the array's own address (hkRelArray in the original headers).
template <typename T>
class hkRelArray
{
public:
    unsigned short getSize() const { return m_size; }

    const T& operator[](int i) const { return getData()[i]; }

    const T* getData() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

private:
    unsigned short m_size;    // 0x00
    unsigned short m_offset;  // 0x02
};

// Polymorphic base of the convex shapes; only its size (0x40) matters here.
class hknpConvexShape
{
public:
    virtual ~hknpConvexShape();

private:
    unsigned char m_unused[56];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    // One face of the polytope: an index range into m_indices plus the face's
    // smallest edge angle.
    struct Face
    {
        unsigned char m_firstIndex;  // 0x00
        unsigned char m_numIndices;  // 0x01
        unsigned char m_planeIndex;  // 0x02
        unsigned char m_minAngle;    // 0x03
    };

    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;

private:
    hkRelArray<hkVector4f> m_planes;    // 0x40
    hkRelArray<Face> m_faces;           // 0x44
    hkRelArray<unsigned char> m_indices; // 0x48
};

void hknpConvexPolytopeShape::getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const
{
    planeOut.m_quad = m_planes[faceId].m_quad;
    minAngleOut = m_faces[faceId].m_minAngle;
}
}   // namespace f4m_140254200

// @f4 0x140254230
namespace f4m_140254230 {
void* FUN_140254230(void** table, int row, int col)
{
    return table[(int64_t)row * 11 + (int64_t)col];
}
}   // namespace f4m_140254230

// @f4 0x140254250
namespace f4m_140254250 {
void* FUN_140254250(void** table, int row, int col)
{
    return table[(int64_t)row * 11 + (int64_t)col];
}
}   // namespace f4m_140254250

// @f4 0x140254270
namespace f4m_140254270 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};


Object2* FUN_140254270(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m40;
    return apArg2;
}
}   // namespace f4m_140254270

// @f4 0x140254280
namespace f4m_140254280 {
// src: PC_PDB_2019 0x140254280  hknpShapeCastQueryResult::getHitShapeKey
struct hknpShapeCastQueryResult
{
    uint8_t pad0[0x48];      // 0x00
    unsigned int hitShapeKey; // 0x48
    unsigned int getHitShapeKey() const;
};

unsigned int hknpShapeCastQueryResult::getHitShapeKey() const
{
    return hitShapeKey;
}
}   // namespace f4m_140254280

// @f4 0x140254290
namespace f4m_140254290 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void FUN_140254290(Object* apArg1)
{
    apArg1->m30->vf6();
}
}   // namespace f4m_140254290

// @f4 0x1402542a0
namespace f4m_1402542a0 {
extern unsigned char DAT_143828620[];

void* FUN_1402542a0()
{
    return DAT_143828620;
}
}   // namespace f4m_1402542a0

// @f4 0x1402542b0
namespace f4m_1402542b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long DAT_145b02f18;  // TLS slot of the per-thread monitor stream

class hkMonitorStream
{
public:
	static hkMonitorStream* getInstancePtr();
};

// src: PC_PDB_2019 0x1402542b0
hkMonitorStream* hkMonitorStream::getInstancePtr()
{
	return static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
}
}   // namespace f4m_1402542b0

// @f4 0x1402542c0
namespace f4m_1402542c0 {
struct Table_1402542c0
{
    uint8_t unk00[0xa8];       
    void* entries[1];          
};

void* FUN_1402542c0(Table_1402542c0* table, int index)
{
    return table->entries[index];
}
}   // namespace f4m_1402542c0

// @f4 0x1402542d0
namespace f4m_1402542d0 {
// Object whose +0x40 slot holds the 64-bit value this accessor returns.
struct SettingsStorage {
    uint64_t reserved[8];   // +0x00 .. +0x3f
    uint64_t value;         // +0x40
};

uint64_t FUN_1402542d0(const SettingsStorage* self) {
    return self->value;
}
}   // namespace f4m_1402542d0

// @f4 0x1402542e0
namespace f4m_1402542e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void FUN_1402542e0(Object* apArg1)
{
    apArg1->m30->vf5();
}
}   // namespace f4m_1402542e0

// @f4 0x1402542f0
namespace f4m_1402542f0 {
// hknpConvexPolytopeShape, virtual function slot 12.
// Stand-in declaration: only the word field this accessor reads is needed.
struct hknpConvexPolytopeShape
{
    uint8_t  m_reserved[0x44]; // bytes preceding the queried field
    uint16_t m_index;          // word at offset 0x44
};

uint16_t FUN_1402542f0(const hknpConvexPolytopeShape *shape)
{
    return shape->m_index;
}
}   // namespace f4m_1402542f0

// @f4 0x140254300
namespace f4m_140254300 {
// src: PC_PDB_2019 0x140254300
class hkVector4f;
class hknpScaledConvexShapeBase {
public:
    class hkVector4f const & getScale() const;
};

class hkVector4f const & hknpScaledConvexShapeBase::getScale() const
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x40);
}
}   // namespace f4m_140254300

// @f4 0x140254310
namespace f4m_140254310 {
extern const float DAT_142c62ee0[];

__m128* FUN_140254310(const __m128* values, __m128* dest, uint32_t index)
{
    int bit = 1 << index;
    __m128 mask = _mm_load_ps(&DAT_142c62ee0[bit * 4]);
    __m128 result = _mm_and_ps(mask, *values);
    __m128 shifted = _mm_shuffle_ps(result, result, 0x4e);
    result = _mm_or_ps(shifted, result);
    shifted = _mm_shuffle_ps(result, result, 0xb1);
    result = _mm_or_ps(shifted, result);
    *dest = result;
    return dest;
}
}   // namespace f4m_140254310

// @f4 0x140254350
namespace f4m_140254350 {
// src: PC_PDB_2019 0x140254350  hkArrayBase::FUN_140254350
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int FUN_140254350() const;
};

int hkArrayBase::FUN_140254350() const
{
    return size;
}
}   // namespace f4m_140254350

// @f4 0x140254360
namespace f4m_140254360 {
// src: PC_PDB_2019 0x140254360  hkArrayBase::FUN_140254360
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int FUN_140254360() const;
};

int hkArrayBase::FUN_140254360() const
{
    return size;
}
}   // namespace f4m_140254360

// @f4 0x140254370
namespace f4m_140254370 {
// src: PC_PDB_2019 0x140254370
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int FUN_140254370() const;
};

int hkArrayBase::FUN_140254370() const
{
    return size;
}
}   // namespace f4m_140254370

// @f4 0x140254380
namespace f4m_140254380 {
// src: PC_PDB_2019 0x140254380  hkRelArray::FUN_140254380
struct hkRelArray
{
    unsigned short size;      // 0x00
    unsigned short FUN_140254380() const;
};

unsigned short hkRelArray::FUN_140254380() const
{
    return size;
}
}   // namespace f4m_140254380

// @f4 0x140254400
namespace f4m_140254400 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int FUN_140254400()
{
    return 3;
}
}   // namespace f4m_140254400

// @f4 0x140254410
namespace f4m_140254410 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_140254410()
{
    return 1;
}
}   // namespace f4m_140254410

// @f4 0x140254420
namespace f4m_140254420 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void FUN_140254420(Object* apArg1)
{
    apArg1->m30->vf4();
}
}   // namespace f4m_140254420

// @f4 0x140254430
namespace f4m_140254430 {
// src: PC_PDB_2019 0x140254430
// The helper has no name in the development build's symbols; it takes the
// component-wise minimum of two four-float vectors in place.

extern "C" void FUN_140254430(const __m128* a, __m128* b)
{
    *b = _mm_min_ps(*b, *a);
}
}   // namespace f4m_140254430

// @f4 0x140254440
namespace f4m_140254440 {
struct hkVector4f { float v[4]; };
struct hknpFace { unsigned char d[4]; };

template <typename T>
struct hkRelArray
{
    unsigned short m_size;
    unsigned short m_offset;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    char pad0[8];
    unsigned short m_flags;
    char pad1[46];
};

class hknpConvexShape : public hknpShape
{
public:
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
protected:
    void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<hknpFace> m_faces;
    hkRelArray<unsigned char> m_indices;
};

static inline unsigned short alignUp16(unsigned short x) { return (unsigned short)((x + 15) & 0xfff0); }

// src: PC_PDB_2019 0x140254440
void hknpConvexPolytopeShape::init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
{
    m_flags |= 2;
    if (numFaces < 256)
    {
        m_flags |= 0x100;
    }
    int numPlanes = (numFaces + 3) & ~3;

    unsigned short planesOffset = alignUp16((unsigned short)(alignUp16((unsigned short)sizeOfBaseClass) + numVertices * 16));
    unsigned short facesOffset = alignUp16((unsigned short)(planesOffset + numPlanes * 16));
    unsigned short indicesOffset = alignUp16((unsigned short)(facesOffset + numFaces * 4));

    m_planes.m_offset = planesOffset - 0x40;
    m_planes.m_size = (unsigned short)numPlanes;
    m_faces.m_size = (unsigned short)numFaces;
    m_faces.m_offset = facesOffset - 0x44;
    m_indices.m_size = (unsigned short)numIndices;
    m_indices.m_offset = indicesOffset - 0x48;
}
}   // namespace f4m_140254440

// @f4 0x1402545a0
namespace f4m_1402545a0 {
struct Object_1402545a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1402545a0
{
    Object_1402545a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(void*, void*, int);

void FUN_1402545a0(EntryArray_1402545a0* array, const Object_1402545a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x20);

    Object_1402545a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_1402545a0

// @f4 0x140254610
namespace f4m_140254610 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x140254610
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

class hknpShape : public hkReferencedObject
{
};

struct hknpShapeInstance
{
    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

template void hkArrayBase<hknpShapeInstance>::removeAt(int index);
}   // namespace f4m_140254610

// @f4 0x1402546d0
namespace f4m_1402546d0 {
// src: PC_PDB_2019 0x1402546d0

struct __declspec(align(16)) hkVector4f { float m_x; float m_y; float m_z; float m_w; };

struct hknpBodyId
{
    unsigned int m_value;
    operator unsigned int() const { return m_value; }
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        unsigned int m_unk00;
        unsigned int m_unk04;
        hknpBodyId m_unk08;
        unsigned int m_unk0C;
        unsigned int m_unk10;
        unsigned int m_unk14;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    unsigned int m_unk24;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned int m_queryType;
    unsigned int m_hitResult;
};

struct BSTObjectArenaScrapAlloc { unsigned int m_unk00; unsigned int m_unk04; };

template <class T> class BSTScrapSet;

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
class BSTBTreePolicy : public BSTObjectArenaScrapAlloc
{
public:
    struct NoOpFunctor {};
    struct Node { Key m_keys[8]; Node* m_children[9]; unsigned int m_count; };
private:
    template <class> friend class BSTScrapSet;
    template <class Functor>
    void ClearNode(Node** appNode, Functor& arFunctor, bool abFree);
public:
    unsigned int m_size;
    unsigned int m_maxEntries;
    Node* m_pRoot;
    Node* m_pFree;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry { T m_key; };
    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;

    __forceinline void Clear()
    {
        typename Policy::Node* pNode = m_tree.m_pRoot;
        if (pNode)
        {
            unsigned int uiCount = pNode->m_count;
            if (uiCount != 0)
            {
                typename Policy::NoOpFunctor functor;
                typename Policy::Node** ppChild = pNode->m_children;
                do
                {
                    m_tree.ClearNode(ppChild++, functor, false);
                } while (--uiCount);
                m_tree.ClearNode(ppChild, functor, false);
            }
            pNode->m_children[0] = m_tree.m_pFree;
            pNode->m_count = 0;
            m_tree.m_pFree = pNode;
        }
        m_tree.m_pRoot = 0;
        m_tree.m_size = 0;
    }

    Policy m_tree;
};

class hknpAllHitsCollector
{
public:
    virtual void addHit(hknpCollisionResult const& arHit);
    unsigned int m_unk08;
    unsigned int m_unk0C;
    __m128 m_earlyOutThreshold;
    hknpCollisionResult* m_pHits;
    int m_numHits;
    int m_maxHits;
    hknpCollisionResult m_hits[10];
};

namespace Workshop
{
    class hknpCheckShelterHitsCollector : public hknpAllHitsCollector
    {
    public:
        virtual void addHit(hknpCollisionResult const& arHit);
        virtual void reset();
        BSTScrapSet<unsigned int> VisitedKeys;
    };
}

extern const __m128 DAT_143828670;

void Workshop::hknpCheckShelterHitsCollector::reset()
{
    VisitedKeys.Clear();
    _mm_store_ps((float*)&m_earlyOutThreshold, DAT_143828670);
    m_numHits = 0;
}
}   // namespace f4m_1402546d0

// @f4 0x140254780
namespace f4m_140254780 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void FUN_140254780(Object* apArg1)
{
    apArg1->m30->vf2();
}
}   // namespace f4m_140254780

// @f4 0x140254790
namespace f4m_140254790 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    char pad66[0x2];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    void* m78; // +0x78
    uint8_t m80; // +0x80
    uint8_t pad81[0x1f];
    void* ma0; // +0xa0
};


extern __m128 DAT_143828670;

int FUN_140254790(Object* apArg1)
{
    apArg1->ma0 = 0;
    (&apArg1->m10)[0] = DAT_143828670;
    apArg1->m78 = 0;
    (&apArg1->m40)[0] = 0x7f7fffee;
    apArg1->m20 = _mm_setzero_ps();
    (&apArg1->m30)[0] = _mm_setzero_ps();
    (&apArg1->m48)[0] = 0x7fffffff;
    apArg1->m50 = 0xffffffff;
    apArg1->m4c = 0xffff;
    apArg1->m54 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = 0x7fffffff;
    apArg1->m68 = 0xffffffff;
    apArg1->m64 = 0xffff;
    (&apArg1->m6c)[0] = 0;
    apArg1->m70 = 0;
    apArg1->m80 = 0;
    return 0xffff;
}
}   // namespace f4m_140254790

// @f4 0x140254800
namespace f4m_140254800 {
class hknpShape;

extern const uint32_t DAT_142dbe8c0[];

namespace hkMath
{
template <typename T>
inline T min2(T a, T b)
{
    return a < b ? a : b;
}
}

struct hknpShapeKeyPath
{
    uint32_t m_key;
    int m_size;

    void appendSubKey(uint32_t subKey, int subKeySize)
    {
        int oldSize = m_size;
        int newSize = subKeySize + oldSize;
        uint32_t keyBits = ((subKey + 1) << (uint8_t)(32 - newSize)) - 1;
        m_key = keyBits | (DAT_142dbe8c0[oldSize] & m_key);
        m_size = newSize;
    }
};

struct hknpShapeQueryInfo
{
    const void* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
};

class hknpShape
{
public:
    void* m_vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t m_padding0C;
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
};

class hknpCompositeShape : public hknpShape
{
public:
    uint8_t m_compositeData[0x48];
};

class hknpLodShape : public hknpCompositeShape
{
public:
    struct LevelOfDetailInfo
    {
        float m_maxDistance;
        float m_maxShrink;
    };

    int m_numLevelsOfDetail;
    LevelOfDetailInfo m_infos[8];
    uint32_t m_padding0A4;
    const hknpShape* m_shapes[8];

    const hknpShape* resolveLod(int levelOfDetail, hknpShapeQueryInfo* queryInfo) const;
};

// src: PC_PDB_2019 0x140254800
const hknpShape* hknpLodShape::resolveLod(int levelOfDetail, hknpShapeQueryInfo* queryInfo) const
{
    int numLods = m_numLevelsOfDetail;
    int numBits = m_numShapeKeyBits;
    int lod = hkMath::min2(levelOfDetail, numLods - 1);
    queryInfo->m_shapeKeyPath.appendSubKey(lod, numBits);
    return m_shapes[lod];
}
}   // namespace f4m_140254800

// @f4 0x1402548b0
namespace f4m_1402548b0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1402548b0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1402548b0

// @f4 0x140254920
namespace f4m_140254920 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_140254920(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_140254920

// @f4 0x140254bb0
namespace f4m_140254bb0 {
extern void (*DAT_1436ddd90)(void* handle); // an imported function, called through its pointer

// Reasoned: passes the handle at 0x110 to the import.
struct FUN_140254bb0_Owner
{
    void FUN_140254bb0();

    uint8_t unk000[0x110];
    void*   handle; // 0x110
};

void FUN_140254bb0_Owner::FUN_140254bb0()
{
    DAT_1436ddd90(handle);
}
}   // namespace f4m_140254bb0

// @f4 0x140254bd0
namespace f4m_140254bd0 {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

bool FUN_140254bd0(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140254bd0

// @f4 0x140254bf0
namespace f4m_140254bf0 {
// Stand-in for INISettingCollection.
struct SettingCollection140254bf0 {
    char pad000[0x110];
    void* handle;  // 110

    bool FUN_140254bf0();
};

// src: RTTI - INISettingCollection, virtual function slot 6: close (forget the file handle); always succeeds.
bool SettingCollection140254bf0::FUN_140254bf0()
{
    handle = NULL;
    return true;
}
}   // namespace f4m_140254bf0

// @f4 0x140254d50
namespace f4m_140254d50 {
// Always false (a trivial override).
bool FUN_140254d50()
{
    return false;
}
}   // namespace f4m_140254d50

// @f4 0x140254d60
namespace f4m_140254d60 {
// src: PC_PDB_2019 0x140254d60
extern "C" bool FUN_140131730(void* file);            // TESFile::NextChunk
extern "C" int  FUN_1401316e0(void* file);            // TESFile::GetTESChunk
extern "C" bool FUN_1401317f0(void* file, void* dst, unsigned int size); // GetChunkData
extern "C" void FUN_1401b2cf0(void* local);           // BGSLocalizedString ctor
extern "C" void FUN_1401b30b0(void* local, void* file); // LoadChunk
extern "C" const char* FUN_1401b2e10(const void* local); // GetTextAfterLocalizationId
extern "C" void FUN_141c91f50(void* setting, const char* text); // Setting::operator=
extern "C" void FUN_141b427e0(void* local);           // BSFixedStringCS destructor
extern "C" void FUN_141c91e10(const void* setting);   // SettingUpdated
extern "C" int  FUN_141c92180(const char* key);       // Setting::DataType

bool DefaultReadSetting(TESFile* apFile, Setting& arSetting)
{
    bool result = false;
    if (apFile) {
        FUN_140131730(apFile);
        if (FUN_1401316e0(apFile) == 0x41544144) {
            unsigned char raw[8];
            switch (FUN_141c92180(arSetting.pKey)) {
            case 6: {
                FUN_1401b2cf0(raw);
                FUN_1401b30b0(raw, apFile);
                FUN_141c91f50(&arSetting, FUN_1401b2e10(raw));
                result = true;
                FUN_141b427e0(raw);
                break;
            }
            case 5:
                result = FUN_1401317f0(apFile, raw, 4);
                if (result) {
                    arSetting.uValue.f = *(float*)raw;
                    FUN_141c91e10(&arSetting);
                }
                break;
            case 0:
            case 3:
            case 4:
                result = FUN_1401317f0(apFile, raw, 4);
                if (result) {
                    arSetting.uValue.i = *(int*)raw;
                    FUN_141c91e10(&arSetting);
                }
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140254d60

// @f4 0x140254ea0
namespace f4m_140254ea0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140254ea0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140254ea0

// @f4 0x140254f30
namespace f4m_140254f30 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140254f30(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140254f30

// @f4 0x140254f50
namespace f4m_140254f50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140254f50(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140254f50

// @f4 0x140254f80
namespace f4m_140254f80 {
struct FloatHolder_140254f80 {
    void* unk00;   
    float value;   
};

void FUN_141c91e10(FloatHolder_140254f80* self);

FloatHolder_140254f80* FUN_140254f80(FloatHolder_140254f80* self, float value)
{
    self->value = value;
    FUN_141c91e10(self);
    return self;
}
}   // namespace f4m_140254f80

// @f4 0x140254fc0
namespace f4m_140254fc0 {
struct Object;
struct Local8;

struct Object
{
	char pad00[0x128];
	unsigned __int64 u128;
};

struct Local8
{
	unsigned __int64 u0;
};

unsigned char FUN_14001e290(unsigned __int64, unsigned __int64, void*);

unsigned char FUN_140254fc0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	unsigned __int64 v0 = apThis->u128;
	kLocal8.u0 = auiArg2;
	if (v0)
	{
	unsigned char r0 = FUN_14001e290(v0, auiArg1, &kLocal8);
	return (unsigned char)r0;
	}
	return 0;
}
}   // namespace f4m_140254fc0
