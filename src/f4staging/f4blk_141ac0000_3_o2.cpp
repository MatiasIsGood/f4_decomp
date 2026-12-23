// src/f4staging/f4blk_141ac0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141ac3000
namespace f4m_141ac3000 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void FUN_141ab6e80(void*);

void FUN_141ac3000(Object* apArg1)
{
    FUN_141ab6e80(apArg1->m50);
}
}   // namespace f4m_141ac3000

// @f4 0x141ac3010
namespace f4m_141ac3010 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void FUN_141ab6e40(void*);

void FUN_141ac3010(Object* apArg1)
{
    FUN_141ab6e40(apArg1->m50);
}
}   // namespace f4m_141ac3010

// @f4 0x141ac3020
namespace f4m_141ac3020 {
struct Obj_141ac3020
{
    char pad[88];
    void* f;
    void* FUN_141ac3020();
};

void* Obj_141ac3020::FUN_141ac3020()
{
    return f;
}
}   // namespace f4m_141ac3020

// @f4 0x141ac3030
namespace f4m_141ac3030 {
struct UnkObject_141ac3030 {
    uint8_t unk00[0x70];
    uint64_t unk70;
};

uint64_t FUN_141ac3030(UnkObject_141ac3030* obj)
{
    return obj->unk70 & ~1ull;
}
}   // namespace f4m_141ac3030

// @f4 0x141ac3040
namespace f4m_141ac3040 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141ac3040();
};

int BGSActionData::FUN_141ac3040() {
    return 0;
}
}   // namespace f4m_141ac3040

// @f4 0x141ac3050
namespace f4m_141ac3050 {
struct Inner_141ac3050 {
    char pad00[0x58];
    uint32_t value;
};

struct Outer_141ac3050 {
    char pad00[0x50];
    Inner_141ac3050* inner;
};

uint32_t FUN_141ac3050(Outer_141ac3050* object)
{
    Inner_141ac3050* inner = object->inner;
    if (inner == 0)
        return 0;
    return inner->value;
}
}   // namespace f4m_141ac3050

// @f4 0x141ac3060
namespace f4m_141ac3060 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141ac3060();
};

int BGSActionData::FUN_141ac3060() {
    return 0;
}
}   // namespace f4m_141ac3060

// @f4 0x141ac3070
namespace f4m_141ac3070 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkIndexedTransformSet
{
    uint8_t unknown000[0x18];
    uint32_t count;
};

struct hkMemoryMeshBody
{
    uint8_t unknown000[0x50];
    hkIndexedTransformSet* transformSet;
};

int FUN_141ac3070(hkMemoryMeshBody* const object)
{
    hkIndexedTransformSet* transformSet = object->transformSet;
    if (transformSet != nullptr)
    {
        return transformSet->count;
    }
    return 0;
}
}   // namespace f4m_141ac3070

// @f4 0x141ac3080
namespace f4m_141ac3080 {
// src: PC_PDB_2019 0x141ac3080  int hkArrayBase<hkMeshVertexBuffer*>::FUN_141ac3080() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141ac3080() const;
};

int hkArrayBase::FUN_141ac3080() const
{
    return size;
}
}   // namespace f4m_141ac3080

// @f4 0x141ac3090
namespace f4m_141ac3090 {
struct SourceData {
    uint8_t unknown000[0x10];
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
    __m128 unknown040;
};

void FUN_141ac3090(SourceData* source, __m128* destination)
{
    destination[0] = source->unknown010;
    destination[1] = source->unknown020;
    destination[2] = source->unknown030;
    destination[3] = source->unknown040;
}
}   // namespace f4m_141ac3090

// @f4 0x141ac30b0
namespace f4m_141ac30b0 {
// src: PC_PDB_2019 0x141ac30b0
// hkMemoryMeshBody::getVertexBuffer

class hkMeshVertexBuffer;
class hkIndexedTransformSet;
class hkMeshShape;

struct hkMatrix4f
{
    float m_values[16];
};

template <class T>
class hkRefPtr
{
private:
    T* m_p;
};

template <class T, class A>
class hkArray
{
public:
    T& operator[](int index)
    {
        return m_data[index];
    }

private:
    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

struct hkContainerHeapAllocator
{
};

class hkMeshBody
{
public:
    virtual ~hkMeshBody();

private:
    void* m_userData;           // 0x08
};

class hkMemoryMeshBody : public hkMeshBody
{
public:
    virtual void reservedSlot();
    virtual hkMeshVertexBuffer* getVertexBuffer(int sectionIndex);

private:
    hkMatrix4f m_transform;                                                 // 0x10
    hkRefPtr<hkIndexedTransformSet> m_transformSet;                         // 0x50
    hkRefPtr<const hkMeshShape> m_shape;                                    // 0x58
    hkArray<hkMeshVertexBuffer*, hkContainerHeapAllocator> m_vertexBuffers; // 0x60
};

hkMeshVertexBuffer* hkMemoryMeshBody::getVertexBuffer(int sectionIndex)
{
    return m_vertexBuffers[sectionIndex];
}
}   // namespace f4m_141ac30b0

// @f4 0x141ac30c0
namespace f4m_141ac30c0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkRemoteObjectServerSideListener;

template <typename T>
class hkArrayBase
{
public:
    T** m_data;
    int m_size;
    int m_capacityAndFlags;

    int indexOf(T* const& value, int startIdx, int endIdx) const;
};

int FUN_141ac30c0(const hkArrayBase<hkRemoteObjectServerSideListener>* object, hkRemoteObjectServerSideListener* const& value, int startIdx, int endIdx)
{
    if (endIdx < 0)
        endIdx = object->m_size;

    int index = startIdx;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (object->m_data[i] == value)
            return i;
    }
    return -1;
}
}   // namespace f4m_141ac30c0

// @f4 0x141ac3100
namespace f4m_141ac3100 {
// FUN_141ac3100: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141ac3100(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141ac3100(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141ac3100(const uint64_t& t);
}   // namespace f4m_141ac3100

// @f4 0x141ac3160
namespace f4m_141ac3160 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void FUN_141ab6db0(void*);

void FUN_141ac3160(Object* apArg1)
{
    FUN_141ab6db0(apArg1->m50);
}
}   // namespace f4m_141ac3160

// @f4 0x141ac3170
namespace f4m_141ac3170 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void FUN_1414b01e0(void*);

void FUN_141ac3170(Object* apArg1)
{
    FUN_1414b01e0(&apArg1->m70);
}
}   // namespace f4m_141ac3170

// @f4 0x141ac3180
namespace f4m_141ac3180 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac3180() {
}
}   // namespace f4m_141ac3180

// @f4 0x141ac3190
namespace f4m_141ac3190 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_141ac3190(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141ac3190

// @f4 0x141ac31a0
namespace f4m_141ac31a0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_141ac31a0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace f4m_141ac31a0

// @f4 0x141ac31b0
namespace f4m_141ac31b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141ac31b0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141ac31b0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141ac31b0
template <>
void hkArray<Elem_141ac31b0, Alloc_141ac31b0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141ac31b0::get(), this, newCap, static_cast<int>(sizeof(Elem_141ac31b0)));
    }
    m_size = n;
}
}   // namespace f4m_141ac31b0

// @f4 0x141ac3210
namespace f4m_141ac3210 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkTransformf
{
    __m128 data[4];
};

class hkSimpleLocalFrame
{
public:
    uint8_t base[0x10];
    hkTransformf m_transform;
    uint8_t unknown050[0x30];
};

void FUN_141ac3210(hkSimpleLocalFrame* object, const hkTransformf& transform)
{
    object->m_transform = transform;
}
}   // namespace f4m_141ac3210

// @f4 0x141ac3230
namespace f4m_141ac3230 {
// src: PC_PDB_2019 0x141ac3230  
struct FUN_141ac3230
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_141ac3230::getPtr() const
{
    return ptr;
}
}   // namespace f4m_141ac3230

// @f4 0x141ac3240
namespace f4m_141ac3240 {
// src: PC_PDB_2019 0x141ac3240  
struct FUN_141ac3240
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_141ac3240::getPtr() const
{
    return ptr;
}
}   // namespace f4m_141ac3240

// @f4 0x141ac3250
namespace f4m_141ac3250 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141ac3250(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m10 != apArg1->m0);
    return apArg2;
}
}   // namespace f4m_141ac3250

// @f4 0x141ac3260
namespace f4m_141ac3260 {
// src: PC_PDB_2019 0x141ac3260  hkxVertexDescription::hkxVertexDescription(hkFinishLoadedObjectFlag f)
struct FUN_141ac3260
{
    FUN_141ac3260();
};

FUN_141ac3260::FUN_141ac3260()
{
}
}   // namespace f4m_141ac3260

// @f4 0x141ac3270
namespace f4m_141ac3270 {
// src: PC_PDB_2019 0x141ac3270
struct hkxVertexDescription {
  struct ElementDecl {
    unsigned int m_byteOffset;
    unsigned short m_type;
    unsigned short m_usage;
    unsigned int m_byteStride;
    unsigned char m_numValues;
    char pad[11];
    bool operator==(const ElementDecl& o) const {
      return m_type == o.m_type && m_usage == o.m_usage && m_byteOffset == o.m_byteOffset
          && m_byteStride == o.m_byteStride && m_numValues == o.m_numValues;
    }
  };
  ElementDecl* m_data;
  int m_size;
  int m_cap;
  bool operator==(const hkxVertexDescription& other) const;
};
bool hkxVertexDescription::operator==(const hkxVertexDescription& other) const
{
  if (m_size == other.m_size) {
    for (int i = 0; i < m_size; i++) {
      if (!(m_data[i] == other.m_data[i])) return false;
    }
    return true;
  }
  return false;
}
}   // namespace f4m_141ac3270

// @f4 0x141ac32e0
namespace f4m_141ac32e0 {
// src: PC_PDB_2019 0x141ac32e0  hkArrayBase<hkxVertexDescription::ElementDecl>::hkArrayBase<hkxVertexDescription::ElementDecl>(hkFinishLoadedObjectFlag f)
struct FUN_141ac32e0
{
    FUN_141ac32e0();
};

FUN_141ac32e0::FUN_141ac32e0()
{
}
}   // namespace f4m_141ac32e0

// @f4 0x141ac32f0
namespace f4m_141ac32f0 {
// src: PC_PDB_2019 0x141ac32f0  hkArrayBase<hkxVertexDescription::ElementDecl>::hkArrayBase<hkxVertexDescription::ElementDecl>(hkFinishLoadedObjectFlag f)
struct FUN_141ac32f0
{
    FUN_141ac32f0();
};

FUN_141ac32f0::FUN_141ac32f0()
{
}
}   // namespace f4m_141ac32f0

// @f4 0x141ac3300
namespace f4m_141ac3300 {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141ac3300(Object* apArg1, Object2* apArg2, unsigned short apArg3)
{
    apArg2->m0 = (apArg1->m0 != apArg3);
    return apArg2;
}
}   // namespace f4m_141ac3300

// @f4 0x141ac3310
namespace f4m_141ac3310 {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141ac3310(Object* apArg1, Object2* apArg2, unsigned short apArg3)
{
    apArg2->m0 = (apArg1->m0 != apArg3);
    return apArg2;
}
}   // namespace f4m_141ac3310

// @f4 0x141ac3410
namespace f4m_141ac3410 {
void* FUN_141ac3320(void* a1, void* a2);

struct ResultFlag_141ac3410
{
    uint8_t value;      
};

struct Object_141ac3410
{
    char unk00[0x13];   
    uint8_t check;      
};

ResultFlag_141ac3410* FUN_141ac3410(void* a1, ResultFlag_141ac3410* flag, void* a2)
{
    Object_141ac3410* entry = (Object_141ac3410*)FUN_141ac3320(a1, a2);
    if (entry == 0) {
        flag->value = 0;
    } else {
        flag->value = (entry->check == 0);
    }
    return flag;
}
}   // namespace f4m_141ac3410

// @f4 0x141ac3450
namespace f4m_141ac3450 {
extern uint64_t FUN_141ac3320(void);

int64_t FUN_141ac3450(void)
{
  int64_t value1;

  value1 = FUN_141ac3320();
  if ((value1 == 0) || (*(char *)(value1 + 0x13) != '\x01')) {
    value1 = 0;
  }
  return value1;
}
}   // namespace f4m_141ac3450

// @f4 0x141ac3480
namespace f4m_141ac3480 {
typedef uint64_t (*Callback0R)(void);

int64_t FUN_141ac3480(int64_t *argument1)
{
  int64_t value1;

  value1 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x40)))();
  if ((value1 == 0) || (*(char *)(value1 + 0x13) != '\x01')) {
    value1 = 0;
  }
  return value1;
}
}   // namespace f4m_141ac3480

// @f4 0x141ac34b0
namespace f4m_141ac34b0 {
extern void* DAT_145b0d110;
extern void* DAT_145b0d118;
extern uint32_t DAT_145b0d120;
extern uint8_t DAT_142bfcb40;
extern void* DAT_142e08968;

void FUN_142936bcc(void* object);

void* FUN_141ac34b0()
{
    void* result = DAT_145b0d110;
    if (result == 0)
    {
        if ((DAT_145b0d120 & 1) == 0)
        {
            DAT_145b0d120 |= 1;
            DAT_145b0d118 = &DAT_142e08968;
            FUN_142936bcc(&DAT_142bfcb40);
        }
        result = &DAT_145b0d118;
    }
    return result;
}
}   // namespace f4m_141ac34b0

// @f4 0x141ac3560
namespace f4m_141ac3560 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e088f8[];

Object* FUN_141ac3560(Object* apArg1)
{
    apArg1->m0 = DAT_142e088f8;
    return apArg1;
}
}   // namespace f4m_141ac3560

// @f4 0x141ac3570
namespace f4m_141ac3570 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e088f8[];

Object* FUN_141ac3570(Object* apArg1)
{
    apArg1->m0 = DAT_142e088f8;
    return apArg1;
}
}   // namespace f4m_141ac3570

// @f4 0x141ac3580
namespace f4m_141ac3580 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac3580() {
}
}   // namespace f4m_141ac3580

// @f4 0x141ac3590
namespace f4m_141ac3590 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac3590() {
}
}   // namespace f4m_141ac3590

// @f4 0x141ac35a0
namespace f4m_141ac35a0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141ac35a0();
};

int BGSActionData::FUN_141ac35a0() {
    return 0;
}
}   // namespace f4m_141ac35a0

// @f4 0x141ac35b0
namespace f4m_141ac35b0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141ac35b0();
};

int BGSActionData::FUN_141ac35b0() {
    return 0;
}
}   // namespace f4m_141ac35b0

// @f4 0x141ac35c0
namespace f4m_141ac35c0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_141ac35c0();
};

int BGSActionData::FUN_141ac35c0() {
    return 0;
}
}   // namespace f4m_141ac35c0

// @f4 0x141ac35d0
namespace f4m_141ac35d0 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac35d0() {
}
}   // namespace f4m_141ac35d0

// @f4 0x141ac35e0
namespace f4m_141ac35e0 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac35e0() {
}
}   // namespace f4m_141ac35e0

// @f4 0x141ac35f0
namespace f4m_141ac35f0 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac35f0() {
}
}   // namespace f4m_141ac35f0

// @f4 0x141ac3600
namespace f4m_141ac3600 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac3600() {
}
}   // namespace f4m_141ac3600

// @f4 0x141ac3610
namespace f4m_141ac3610 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac3610() {
}
}   // namespace f4m_141ac3610

// @f4 0x141ac3620
namespace f4m_141ac3620 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac3620() {
}
}   // namespace f4m_141ac3620

// @f4 0x141ac3630
namespace f4m_141ac3630 {
struct hkBool
{
    char m_bool;
};

struct hkDefaultMemoryTracker
{
    struct ClassAlloc
    {
        const char* m_typeName;
        uint64_t m_size;
        void* m_ptr;
        int m_flags;

        hkBool operator==(const ClassAlloc& rhs) const;
    };
};

int FUN_141654840(const char* a, const char* b);

// src: PC_PDB_2019 0x141ac3630
hkBool hkDefaultMemoryTracker::ClassAlloc::operator==(const ClassAlloc& rhs) const
{
    hkBool result;
    if (m_typeName != rhs.m_typeName)
    {
        if (!m_typeName || !rhs.m_typeName || FUN_141654840(m_typeName, rhs.m_typeName) != 0)
        {
            result.m_bool = 0;
            return result;
        }
    }
    char equal;
    if (m_size == rhs.m_size && m_ptr == rhs.m_ptr && m_flags == rhs.m_flags)
        equal = 1;
    else
        equal = 0;
    result.m_bool = equal;
    return result;
}
}   // namespace f4m_141ac3630

// @f4 0x141ac36c0
namespace f4m_141ac36c0 {
// src: PC_PDB_2019 0x141ac36c0
// hkDefaultMemoryTracker::onNewObject

class hkDefaultMemoryTracker
{
public:
    struct ClassAlloc;

    virtual void reservedSlot();
    virtual void onNewObject(const char* typeName, unsigned __int64 size, void* ptr);

protected:
    ClassAlloc* _addClassAlloc(const char* typeName, unsigned __int64 size, void* ptr, int state);
};

void hkDefaultMemoryTracker::onNewObject(const char* typeName, unsigned __int64 size, void* ptr)
{
    _addClassAlloc(typeName, size, ptr, 1);
}
}   // namespace f4m_141ac36c0

// @f4 0x141ac36e0
namespace f4m_141ac36e0 {
void FUN_141ac3c20();

void FUN_141ac36e0(void)
{
    FUN_141ac3c20();
    return;
}
}   // namespace f4m_141ac36e0

// @f4 0x141ac36f0
namespace f4m_141ac36f0 {
void* FUN_141ac3b20(void* pThis, const char* name, unsigned __int64 size, void* ptr, int flag);

void FUN_141ac36f0(void* pThis, const char* name, unsigned __int64 size, void* ptr)
{
    FUN_141ac3b20(pThis, name, size, ptr, 0);
}
}   // namespace f4m_141ac36f0

// @f4 0x141ac3710
namespace f4m_141ac3710 {
void FUN_141ac3c20();

void FUN_141ac3710(void)
{
    FUN_141ac3c20();
    return;
}
}   // namespace f4m_141ac3710

// @f4 0x141ac3720
namespace f4m_141ac3720 {
// Memory tracker the engine reports allocations to.
class hkDefaultMemoryTracker
{
public:
    struct ClassAlloc;

    virtual void onNewRaw(const char* name, unsigned __int64 size, void* ptr);

protected:
    ClassAlloc* _addClassAlloc(const char* name, unsigned __int64 size, void* ptr, int alignment);
};

// src: PC_PDB_2019 0x141ac3720
void hkDefaultMemoryTracker::onNewRaw(const char* name, unsigned __int64 size, void* ptr)
{
    _addClassAlloc(name, size, ptr, 0);
}
}   // namespace f4m_141ac3720

// @f4 0x141ac3740
namespace f4m_141ac3740 {
void FUN_141ac3c20();

void FUN_141ac3740(void)
{
    FUN_141ac3c20();
    return;
}
}   // namespace f4m_141ac3740

// @f4 0x141ac37c0
namespace f4m_141ac37c0 {
struct hkStringMapOperations {};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
void FUN_141ac3d80(void* map, hkStringMapOperations operations);
void FUN_141ac3e70(void* map);
void FUN_141ac4c10(void* first, void* second);

// src: PC_PDB_2019 0x141ac37c0
class hkDefaultMemoryTracker
{
public:
    virtual void clearTypeDefinitions();

private:
    uint8_t trackerState[0xa8];
    uint8_t typeDefinitions[0x20];
    uint8_t criticalSection[0x28];
};

void hkDefaultMemoryTracker::clearTypeDefinitions()
{
    EnterCriticalSection(criticalSection);
    {
        uint8_t emptyMap[32];
        FUN_141ac3d80(emptyMap, hkStringMapOperations());
        FUN_141ac4c10(typeDefinitions, emptyMap);
        FUN_141ac3e70(emptyMap);
    }
    LeaveCriticalSection(criticalSection);
}
}   // namespace f4m_141ac37c0

// @f4 0x141ac3830
namespace f4m_141ac3830 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t FUN_141ac45a0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_141ac3830(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  EnterCriticalSection((void *)(argument1 + 0xd0));
  value1 = FUN_141ac45a0((uint64_t)(argument1 + 0xb0), (uint64_t)(argument2), (uint64_t)(0));
  LeaveCriticalSection((void *)(argument1 + 0xd0));
  return value1;
}
}   // namespace f4m_141ac3830

// @f4 0x141ac3890
namespace f4m_141ac3890 {
// src: PC_PDB_2019 0x141ac3890
// hkDefaultMemoryTracker::getTypeDefinitions (Havok/Common/Base/Memory/Tracker/Default/hkDefaultMemoryTracker.cpp):
// copies every registered type definition into the caller's array (when given) and returns how many there are.

// src: Havok (hkBool)
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = char(b); }
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

// src: Havok (opaque iterator type of the hash maps)
class Dummy;

struct hkStringMapOperations;
struct hkDefaultMemoryTrackerAllocator;

// src: Havok (hkCachedHashMap)
template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    Iterator getIterator() const;
    Iterator getNext(Iterator it) const;
    hkBool isValid(Iterator it) const;
    int getSize() const { return m_numElems; }

    void* m_elem;        // 00
    int m_numElems;      // 08
    int m_hashMod;       // 0c
};

typedef hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator> hkCachedStringHashMap;

// hkCachedHashMap<hkStringMapOperations,hkDefaultMemoryTrackerAllocator>::getValue (not bound yet)
unsigned __int64 FUN_141ac4580(const hkCachedStringHashMap* map, hkCachedStringHashMap::Iterator it);

// src: Havok (hkStringMap)
template <class V, class Allocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const { return m_map.getIterator(); }
    Iterator getNext(Iterator it) const { return m_map.getNext(it); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    V getValue(Iterator it) const { return (V)FUN_141ac4580(&m_map, it); }
    int getSize() const { return m_map.getSize(); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: Havok (hkMemoryTracker)
class hkMemoryTracker
{
public:
    // src: PC_PDB_2019
    struct TypeDefinition
    {
        const char* m_typeName;      // 00
        const char* m_library;       // 08
        unsigned short m_size;       // 10
        unsigned char m_alignment;   // 12
        unsigned char m_type;        // 13
    };
};

// src: PC_PDB_2019 (reduced to the fields used here)
class hkDefaultMemoryTracker : public hkMemoryTracker
{
public:
    virtual unsigned __int64 getTypeDefinitions(const TypeDefinition** typeDefinitions);

    char m_trackerData[0xb0 - 0x08];                                                    // 08 maps and free list
    hkStringMap<const TypeDefinition*, hkDefaultMemoryTrackerAllocator> m_nameTypeMap;  // b0
};

unsigned __int64 hkDefaultMemoryTracker::getTypeDefinitions(const TypeDefinition** typeDefinitions)
{
    if (typeDefinitions)
    {
        hkStringMap<const TypeDefinition*, hkDefaultMemoryTrackerAllocator>::Iterator iter = m_nameTypeMap.getIterator();
        for (; m_nameTypeMap.isValid(iter); iter = m_nameTypeMap.getNext(iter))
        {
            *typeDefinitions++ = m_nameTypeMap.getValue(iter);
        }
    }
    return m_nameTypeMap.getSize();
}
}   // namespace f4m_141ac3890

// @f4 0x141ac3960
namespace f4m_141ac3960 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t FUN_1416dc990(uint64_t, uint64_t, uint64_t);

uint64_t FUN_141ac3960(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  EnterCriticalSection((void *)(argument1 + 0xd0));
  value1 = FUN_1416dc990((uint64_t)(argument1 + 0xa0), (uint64_t)(argument2), (uint64_t)(0));
  LeaveCriticalSection((void *)(argument1 + 0xd0));
  return value1;
}
}   // namespace f4m_141ac3960

// @f4 0x141ac39c0
namespace f4m_141ac39c0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void FUN_141ac39c0(int64_t argument1,uint64_t argument2)
{
  EnterCriticalSection((void *)(argument1 + 0xd0));
  *(uint64_t *)(argument1 + 200) = argument2;
                     LeaveCriticalSection((void *)(argument1 + 0xd0));
  return;
}
}   // namespace f4m_141ac39c0

// @f4 0x141ac3a10
namespace f4m_141ac3a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void FUN_1416dc6e0(void*);

void FUN_141ac3a10(Object* apArg1)
{
    FUN_1416dc6e0(&apArg1->m10);
    FUN_1416dc6e0(&apArg1->m20);
}
}   // namespace f4m_141ac3a10

// @f4 0x141ac3b20
namespace f4m_141ac3b20 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator* DAT_145b0d130;

template <class K> struct hkMapOperations {};
template <class K, class V, class Ops>
struct hkMapBase {
    unsigned int insert(hkMemoryAllocator& alloc, K key, V value);
    void* storage; int size; int cap;
};
typedef hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > hkPointerMapBase;

struct FreeLink { FreeLink* next; };

class hkFreeList {
public:
    FreeLink* m_free;
    unsigned __int64 m_elementSize;
    char pad10[0x30];
    char* m_top;
    char* m_blockEnd;
    char pad58[0x18];
    unsigned __int64 m_numFreeElements;
protected:
    void* addSpace();
public:
    void* allocate()
    {
        FreeLink* p = m_free;
        if (p)
        {
            --m_numFreeElements;
            m_free = p->next;
            return p;
        }
        char* top = m_top;
        if (top >= m_blockEnd)
            return addSpace();
        --m_numFreeElements;
        m_top = top + m_elementSize;
        return top;
    }
};

class hkMemoryTracker { public: virtual ~hkMemoryTracker(); };

class hkDefaultMemoryTracker : public hkMemoryTracker {
public:
    struct ClassAlloc {
        const char* m_typeName;
        unsigned __int64 m_size;
        void* m_ptr;
        int m_flags;
    };
protected:
    ClassAlloc* _addClassAlloc(const char* typeName, unsigned __int64 size, void* ptr, int flags);
public:
    bool m_trackingEnabled;
    char pad10[0x10];
    hkPointerMapBase m_createdMap;
    hkFreeList m_classAllocFreeList;
    hkPointerMapBase m_classAllocMap;
    char pad_b0[0x20];
    char m_criticalSection[0x28];
};

// src: PC_PDB_2019 0x141ac3b20
hkDefaultMemoryTracker::ClassAlloc* hkDefaultMemoryTracker::_addClassAlloc(const char* typeName, unsigned __int64 size, void* ptr, int flags)
{
    if (!ptr)
        return 0;
    EnterCriticalSection(m_criticalSection);
    ClassAlloc* alloc = (ClassAlloc*)m_classAllocFreeList.allocate();
    alloc->m_typeName = typeName;
    alloc->m_size = size;
    alloc->m_ptr = ptr;
    alloc->m_flags = flags;
    m_classAllocMap.insert(*DAT_145b0d130, (unsigned __int64)ptr, (unsigned __int64)alloc);
    if (m_trackingEnabled)
        m_createdMap.insert(*DAT_145b0d130, (unsigned __int64)ptr, (unsigned __int64)alloc);
    LeaveCriticalSection(m_criticalSection);
    return alloc;
}
}   // namespace f4m_141ac3b20

// @f4 0x141ac3c20
namespace f4m_141ac3c20 {
class hkDefaultMemoryTracker;
class hkDefaultMemoryTracker {
protected:
    void _removeClassAlloc(void * ptr);
};

extern uint8_t * DAT_145b0d130;
uint8_t * FUN_1416dc770(uint8_t *, uint64_t);
uint32_t FUN_1416dca50(uint8_t *, uint8_t *, uint64_t, uint64_t);
void FUN_1416dcc10(uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

// src: PC_PDB_2019 0x141ac3c20
void hkDefaultMemoryTracker::_removeClassAlloc(void * ptr)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)ptr;
    uint64_t *v1;
    uint8_t *v2;

    if (a1 != (uint8_t *)0x0) {
        EnterCriticalSection((uint8_t *)(self + 0xd0));
        v2 = FUN_1416dc770((uint8_t *)(self + 0xa0),(uint64_t)a1);
        if ((int)v2 <= *(int *)(self + 0xac)) {
            v1 = *(uint64_t **)(*(int64_t *)(self + 0xa0) + 8 + (int64_t)(int)v2 * 0x10);
            *(int64_t *)(self + 0x98) = *(int64_t *)(self + 0x98) + 1;
            *v1 = *(uint64_t *)(self + 0x30);
            *(uint64_t **)(self + 0x30) = v1;
            FUN_1416dcc10((uint8_t *)(self + 0xa0),v2);
            if (v1 == *(uint64_t **)(self + 200)) {
                *(uint64_t *)(self + 200) = 0;
            }
        }
        if (self[8] != (uint8_t)0x0) {
            v2 = FUN_1416dc770((uint8_t *)(self + 0x20),(uint64_t)a1);
            if (!((int)v2 > *(int *)(self + 0x2c))) {
                FUN_1416dcc10((uint8_t *)(self + 0x20),v2);
            }
            else {
                FUN_1416dca50((uint8_t *)(self + 0x10),DAT_145b0d130,(uint64_t)a1,1);
            }
        }
        LeaveCriticalSection((uint8_t *)(self + 0xd0));
    }
    return;
}
}   // namespace f4m_141ac3c20

// @f4 0x141ac3d80
namespace f4m_141ac3d80 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern int64_t * DAT_145b0d130;
extern void FUN_1416550c0(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_141ac3d80(uint64_t *argument1)
{
  uint64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*DAT_145b0d130 + 8)))((uint64_t)(DAT_145b0d130), (uint64_t)(0x180));
  *argument1 = value1;
  FUN_1416550c0((uint64_t)(value1), (uint64_t)(0xff), (uint64_t)(0x180));
  *(uint32_t *)(argument1 + 1) = 0;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0xf;
  return argument1;
}
}   // namespace f4m_141ac3d80

// @f4 0x141ac3dd0
namespace f4m_141ac3dd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

extern void* DAT_145b0d130;
void FUN_1416dcd00(Object*, void*, int);

void* FUN_141ac3dd0(Object* apArg1, int apArg2)
{
    apArg1->mc = 0xffffffff;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    if (apArg2 != 0)
    {
        FUN_1416dcd00(apArg1, DAT_145b0d130, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141ac3dd0

// @f4 0x141ac3e50
namespace f4m_141ac3e50 {
// src: PC_PDB_2019 0x141ac3e50

class hkStringMapOperations {
};

extern void FUN_141ac3d80(void* self, hkStringMapOperations operations);

void* FUN_141ac3e50(void* self) {
    FUN_141ac3d80(self, hkStringMapOperations());
    return self;
}
}   // namespace f4m_141ac3e50

// @f4 0x141ac3e70
namespace f4m_141ac3e70 {
struct Item_141ac3e70
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Manager_141ac3e70
{
    void** vtable;
};

extern Manager_141ac3e70* DAT_145b0d130;

void FUN_141ac3e70(Item_141ac3e70* item)
{
    Manager_141ac3e70* manager = DAT_145b0d130;
    void** vtable = manager->vtable;
    uint32_t count = item->unk0c + 1;
    uint32_t size = (count + count * 2) * 8;
    ((void (*)(Manager_141ac3e70*, void*, uint32_t))vtable[2])(manager, item->unk00, size);
}
}   // namespace f4m_141ac3e70

// @f4 0x141ac3ea0
namespace f4m_141ac3ea0 {
extern void* DAT_145b0d130;
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141ac3ea0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_145b0d130);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141ac3ea0

// @f4 0x141ac3ed0
namespace f4m_141ac3ed0 {
extern void* DAT_145b0d130;
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141ac3ed0(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_145b0d130);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141ac3ed0

// @f4 0x141ac3f00
namespace f4m_141ac3f00 {
extern void* DAT_145b0d130;
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141ac3f00(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_145b0d130);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141ac3f00

// @f4 0x141ac3f40
namespace f4m_141ac3f40 {
extern uint8_t DAT_142e088f8[];
extern uint64_t DAT_145b0d130;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void *);
extern void FUN_1416dc570(uint64_t);
extern void FUN_1416dc710(uint64_t, uint64_t);
extern void FUN_1419e8dd0(uint64_t);
extern void FUN_141ac3e70(uint64_t);

void FUN_141ac3f40(uint64_t *argument1)
{
  DeleteCriticalSection((void *)(argument1 + 0x1a));
  FUN_141ac3e70((uint64_t)(argument1 + 0x16));
  FUN_1416dc710((uint64_t)(argument1 + 0x14), (uint64_t)(DAT_145b0d130));
  FUN_1416dc570((uint64_t)(argument1 + 0x14));
  FUN_1419e8dd0((uint64_t)(argument1 + 6));
  FUN_1416dc710((uint64_t)(argument1 + 4), (uint64_t)(DAT_145b0d130));
  FUN_1416dc570((uint64_t)(argument1 + 4));
  FUN_1416dc710((uint64_t)(argument1 + 2), (uint64_t)(DAT_145b0d130));
  FUN_1416dc570((uint64_t)(argument1 + 2));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142e088f8);
  return;
}
}   // namespace f4m_141ac3f40

// @f4 0x141ac3fe0
namespace f4m_141ac3fe0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141ac3fe0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace f4m_141ac3fe0
