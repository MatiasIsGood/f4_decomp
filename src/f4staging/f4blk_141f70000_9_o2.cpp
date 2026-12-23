// src/f4staging/f4blk_141f70000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f79300
namespace f4m_141f79300 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141f79300(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f79300

// @f4 0x141f79370
namespace f4m_141f79370 {
// Reference: FNV hkxsparselyanimatedenumclass.cpp array destruction. Target contains three arrays; final base type from target vtable binding.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,int);};extern Allocator DAT_14382a4d0;
struct hkBaseObject {virtual ~hkBaseObject(){};};
template<class T>struct Array {T* data;int count,capacity;void Clear(Allocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct Object:hkBaseObject {unsigned __int64 field8;Array<int> first,second;Array<char> third;void FUN_141f79370();};
void Object::FUN_141f79370(){third.Clear(DAT_14382a4d0);second.Clear(DAT_14382a4d0);first.Clear(DAT_14382a4d0);hkBaseObject::~hkBaseObject();}
}   // namespace f4m_141f79370

// @f4 0x141f79440
namespace f4m_141f79440 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141f79440(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f79440

// @f4 0x141f79470
namespace f4m_141f79470 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141f79470(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f79470

// @f4 0x141f79500
namespace f4m_141f79500 {
void FUN_141f79370(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclAntiPinchConstraintInstanceData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclAntiPinchConstraintInstanceData(void* object, uint32_t flags) {
    FUN_141f79370(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 72 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f79500

// @f4 0x141f79560
namespace f4m_141f79560 {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void FUN_141f79560(MemoryInterface& memory) throw();
};
void Buffer::FUN_141f79560(MemoryInterface& memory) throw() {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*1);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace f4m_141f79560

// @f4 0x141f79600
namespace f4m_141f79600 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141f79600(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141f79600

// @f4 0x141f79650
namespace f4m_141f79650 {
// Growable byte array: data pointer, element count, capacity with flag bits in the top two bits.
struct ByteArray141f79650
{
    uint8_t* data;
    int size;
    int capacityAndFlags;

    void FUN_141f79650(void* allocator, int n, const uint8_t& fill);
};

// Grows the storage of an array to hold at least the requested number of elements.
void FUN_1414d7140(int* result, void* allocator, void* array, int capacity, int elementSize);

// src: reasoned name unknown; kept as the placeholder.
// Resizes the array to n elements, filling every newly added element with the given byte.
void ByteArray141f79650::FUN_141f79650(void* allocator, int n, const uint8_t& fill)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int doubled = capacity * 2;
        int result;
        FUN_1414d7140(&result, allocator, this, n < doubled ? doubled : n, 1);
    }
    int count = n - size;
    uint8_t* p = data + size;
    for (int i = 0; i < count; ++i)
    {
        new (p + i) uint8_t(fill);
    }
    size = n;
}
}   // namespace f4m_141f79650

// @f4 0x141f796e0
namespace f4m_141f796e0 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* DAT_14382a4d0[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void FUN_141f796e0(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)DAT_14382a4d0;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f796e0

// @f4 0x141f797b0
namespace f4m_141f797b0 {
struct GrowResult {
    uint32_t status;
};

extern const uint8_t DAT_14382a4d0[];
void FUN_1414d7140(GrowResult* result, const void* allocator, void* array, int32_t capacity, int32_t elementSize);

// A Havok-style byte array.  src: modding community (hkArray)
struct ByteArray {
    uint8_t* data;
    int32_t size;
    int32_t capacityAndFlags;
};

inline void ConstructFill(uint8_t* bytes, int32_t count, const uint8_t& fill) {
    for (int32_t i = 0; i < count; ++i) {
        new (bytes + i) uint8_t(fill);
    }
}

// Resizes the array to size, filling new bytes with *fill (growing the buffer, at least doubling, when needed).
void FUN_141f797b0(ByteArray* array, int32_t size, const uint8_t* fill) {
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size) {
        int32_t doubled = capacity * 2;
        GrowResult result;
        FUN_1414d7140(&result, DAT_14382a4d0, array, size < doubled ? doubled : size, 1);
    }
    ConstructFill(array->data + array->size, size - array->size, *fill);
    array->size = size;
}
}   // namespace f4m_141f797b0

// @f4 0x141f79880
namespace f4m_141f79880 {
void FUN_141f78270(void* self, uint32_t type);

extern const void* DAT_142e84748[];

struct LinkArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    void Init()
    {
        data = 0;
        size = 0;
        capacityAndFlags = static_cast<int32_t>(0x80000000);
    }
};

// src: RTTI
class hclBendLinkConstraintSet
{
public:
    const void* const* vtable;
    uint32_t memSizeAndRefCount;
    uint32_t unk0C;
    const char* name;
    uint32_t type;
    LinkArray links;

    hclBendLinkConstraintSet* FUN_141f79880();
};

// Constructs the set: base set of type 3, then an empty link array.
hclBendLinkConstraintSet* hclBendLinkConstraintSet::FUN_141f79880()
{
    FUN_141f78270(this, 3);
    vtable = DAT_142e84748;
    links.Init();
    return this;
}
}   // namespace f4m_141f79880

// @f4 0x141f798c0
namespace f4m_141f798c0 {
unsigned char* FUN_141f798c0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f798c0

// @f4 0x141f798d0
namespace f4m_141f798d0 {
class hclBendLinkConstraintSet;

unsigned int FUN_141f798d0(const hclBendLinkConstraintSet*)
{
    return 0x1u;
}
}   // namespace f4m_141f798d0

// @f4 0x141f798e0
namespace f4m_141f798e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t   DAT_145b02f18;   // TLS slot of the thread's monitor stream
extern const char DAT_142c630d0[]; // "Et" (end timer)
extern const char DAT_142ea7570[];         // "TtSolve Bend Links"

// src: Havok (hkMonitorStream: current write position at 0x08, end at 0x18)
struct hkMonitorStream_141f798e0
{
    uint64_t unk00;
    char*    current; // 0x08
    uint64_t unk10;
    char*    end;     // 0x18

    // HK_TIMER_BEGIN / HK_TIMER_END: writes a named timer marker with the low 32 bits of the time stamp.
    void Marker(const char* name)
    {
        if (current < end)
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(current);
            h->command = name;
            h->setTime();
            current = reinterpret_cast<char*>(h + 1);
        }
    }

    // src: Havok (hkMonitorStream::TimerCommand)
    struct TimerCommand
    {
        void setTime() { ticks = (uint32_t)__rdtsc(); }

        const char* command; // 0x00
        uint32_t    ticks;   // 0x08
        uint32_t    unk0C;
    };
};

struct FUN_141f798e0_Setup
{
    uint8_t unk00[0x38];
    void*   links; // 0x38
};

// src: Havok (hclSimulateOperator-style input: setup at 0x10, buffers at 0x18)
struct FUN_141f798e0_Input
{
    uint8_t              unk00[0x10];
    FUN_141f798e0_Setup* setup;   // 0x10
    void*                buffers; // 0x18
};

void FUN_141f799f0(int32_t count, void* buffers, void* links, void* constraints, const __m128& dt);

// src: Havok (hclBendLinkConstraintSet: the links at 0x20, their count at 0x28)
struct FUN_141f798e0_BendLinks
{
    void FUN_141f798e0(FUN_141f798e0_Input* input, void*, void*, float dt);

    uint8_t unk00[0x20];
    void*   constraints; // 0x20
    int32_t count;       // 0x28
};

// Solves the bend links for the time step, inside a "TtSolve Bend Links" timer.
void FUN_141f798e0_BendLinks::FUN_141f798e0(FUN_141f798e0_Input* input, void*, void*, float dt)
{
    if (dt > 0.0f)
    {
        void* buffers = input->buffers;
        void* links = input->setup->links;
        hkMonitorStream_141f798e0& stream = *static_cast<hkMonitorStream_141f798e0*>(TlsGetValue(DAT_145b02f18));
        stream.Marker(DAT_142ea7570);
        __m128 step = _mm_set1_ps(dt);
        FUN_141f799f0(count, buffers, links, constraints, step);
        stream.Marker(DAT_142c630d0);
    }
}
}   // namespace f4m_141f798e0

// @f4 0x141f79c30
namespace f4m_141f79c30 {
template <class T>
struct hkArray {
    __forceinline hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

class __declspec(novtable) hclConstraintSet {
public:
    __forceinline explicit hclConstraintSet(uint32_t type) {
        FUN_141f78270(type);
    }
    virtual ~hclConstraintSet();

    void FUN_141f78270(uint32_t type);

    uint8_t unk08[0x18];
};

class hclBendLinkConstraintSetMx : public hclConstraintSet {
public:
    __forceinline hclBendLinkConstraintSetMx() : hclConstraintSet(0xe) {}
    virtual ~hclBendLinkConstraintSetMx();

    hclBendLinkConstraintSetMx* FUN_141f79c30();

    hkArray<void*> batches;
    hkArray<void*> singles;
};

// Constructs the constraint set in place.
hclBendLinkConstraintSetMx* hclBendLinkConstraintSetMx::FUN_141f79c30() {
    this->hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx();
    return this;
}
}   // namespace f4m_141f79c30

// @f4 0x141f79c80
namespace f4m_141f79c80 {
unsigned char* FUN_141f79c80(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f79c80

// @f4 0x141f79c90
namespace f4m_141f79c90 {
class hclBendLinkConstraintSetMx;

unsigned int FUN_141f79c90(const hclBendLinkConstraintSetMx*)
{
    return 0x1u;
}
}   // namespace f4m_141f79c90

// @f4 0x141f79ca0
namespace f4m_141f79ca0 {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
    extern unsigned long DAT_145b02f18;
    extern const char DAT_142c630d0[];
}

struct hkMonitorStream {
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    bool memoryAvailable() const {
        return m_end < m_capacityMinus16;
    }

    void timerBegin(const char* name) {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    void timerEnd() {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = DAT_142c630d0;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

template <class T>
struct hclMxBatchReaderCpu {};

class hclClothInstance;

class hclSimClothInstance {
public:
    uint8_t pad00[0x18];
    hkVector4f* m_particlePositions;
};

class hclBendLinkConstraintSetMx {
public:
    struct Batch {};
    struct Single {};

    virtual void apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

private:
    template <class T>
    void _solveBatches(hkVector4f* positions, hkSimdFloat32 const& stiffness) const;
    void _solveSingles(hkVector4f* positions, hkSimdFloat32 const& stiffness) const;
};

// src: PC_PDB_2019 0x141f79ca0
void hclBendLinkConstraintSetMx::apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const {
    (void)clothInstance;
    (void)index;
    (void)preserveVelocity;

    if (constraintStiffness > 0.0f) {
        hkVector4f* positions = simClothInstance->m_particlePositions;
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        stream.timerBegin("TtBend Links MX");

        __m128 s = _mm_set1_ps(constraintStiffness);
        {
            hkSimdFloat32 stiffness;
            stiffness.m_real = s;
            _solveBatches<hclMxBatchReaderCpu<Batch> >(positions, stiffness);
        }
        {
            hkSimdFloat32 stiffness;
            stiffness.m_real = s;
            _solveSingles(positions, stiffness);
        }

        stream.timerEnd();
    }
}
}   // namespace f4m_141f79ca0
