// src/f4staging/f4blk_1416d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416dc100
namespace f4m_1416dc100 {
// src: PC_PDB_2019 0x1416dc100
// hknpContactImpulseEvent::printCommand - one line on the console stream: the
// event state, the two body ids, and, while the manifold is still alive, the
// contact normal, the four contact positions and the accumulated impulses.


// The four contact points of a manifold, with the contact normal in between.
struct __declspec(align(16)) hkcdManifold4
{
    char m_unknown00[0x10];
    hkVector4f m_normal;             // 0x10
    char m_unknown20[0x20];
    hkVector4f m_positions[4];       // 0x40
};

class hknpWorld;

class hknpContactSolverEvent
{
public:
    void calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifold) const;

    char m_unknown00[8];
    unsigned int m_bodyIdA;          // 0x08
    unsigned int m_bodyIdB;          // 0x0c
    void* m_manifold;                // 0x10
};

struct hknpContactImpulseEvent : public hknpContactSolverEvent
{
    void printCommand(hknpWorld* world, hkOstream& out) const;

    char m_unknown18[8];
    unsigned char m_status;          // 0x20
    char m_unknown21[3];
    float m_frictionFactor;          // 0x24
    char m_unknown28[8];
    hkVector4f m_contactImpulses;    // 0x30
};

extern const char DAT_142c5aa80[];

void hknpContactImpulseEvent::printCommand(hknpWorld* world, hkOstream& out) const
{
    unsigned int bodyIdB = m_bodyIdB;
    unsigned int bodyIdA = m_bodyIdA;
    const char* status[4] = { "NONE", "STARTED", "FINISHED", "CONTINUED" };

    out << "hknpContactImpulseEvent " << status[m_status] << " bodyIds="
        << bodyIdA << DAT_142c5aa80 << bodyIdB;

    if (m_manifold)
    {
        hkcdManifold4 manifold;
        calculateContactPointPositions(world, &manifold);

        out << " normal=" << manifold.m_normal
            << " pos0=" << manifold.m_positions[0]
            << " pos1=" << manifold.m_positions[1]
            << " pos2=" << manifold.m_positions[2]
            << " pos3=" << manifold.m_positions[3]
            << " impulses=" << m_contactImpulses;
    }
    else
    {
        out << " (manifold destroyed)";
    }
}
}   // namespace f4m_1416dc100

// @f4 0x1416dc2b0
namespace f4m_1416dc2b0 {
// src: PC_PDB_2019 0x1416dc2b0

class hknpWorld;

class __declspec(align(16)) hkVector4f {
public:
    float m_x, m_y, m_z, m_w;
};

struct __declspec(align(16)) hkcdManifold4 {
    int m_numPoints;
    int m_reserved0[3];
    hkVector4f m_normal;
    hkVector4f m_reserved1[2];
    hkVector4f m_positions[4];
};

class hkOstream {
public:
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(unsigned int value);
    hkOstream& operator<<(const hkVector4f& value);
};

struct hknpContactSolverEvent {
    void calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifold) const;

    unsigned __int64 m_eventData;
    unsigned int m_bodyIds[2];
};

struct hknpContactImpulseClippedEvent : hknpContactSolverEvent {
    float m_sumContactImpulseUnclipped;

    void printCommand(hknpWorld* world, hkOstream& out) const;
};

void hknpContactImpulseClippedEvent::printCommand(hknpWorld* world, hkOstream& out) const
{
    hkcdManifold4 manifold;
    calculateContactPointPositions(world, &manifold);

    const unsigned int body1 = m_bodyIds[1];
    const unsigned int body0 = m_bodyIds[0];
    out << "hknpContactImpulseClippedEvent bodyIds=" << body0 << "," << body1
        << " normal=" << manifold.m_normal
        << " pos0=" << manifold.m_positions[0]
        << " pos1=" << manifold.m_positions[1]
        << " pos2=" << manifold.m_positions[2]
        << " pos3=" << manifold.m_positions[3];
}
}   // namespace f4m_1416dc2b0

// @f4 0x1416dc3c0
namespace f4m_1416dc3c0 {
void FUN_14174d030(void*, const char*, void*);

void FUN_1416dc3c0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14174d030(apArg3, "ConstraintForceEvent", apArg3);
}
}   // namespace f4m_1416dc3c0

// @f4 0x1416dc3e0
namespace f4m_1416dc3e0 {
void FUN_14174d030(void*, const char*, void*);

void FUN_1416dc3e0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14174d030(apArg3, "ConstraintForceExceededEvent", apArg3);
}
}   // namespace f4m_1416dc3e0

// @f4 0x1416dc400
namespace f4m_1416dc400 {
class hkVector4f
{
public:
    float m_quad[4];
};

class hkOstream
{
public:
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(uint32_t value);
    hkOstream& operator<<(const hkVector4f& value);
};

class hknpWorld;

class hknpLinearIntegrationClippedEvent
{
public:
    void printCommand(hknpWorld* world, hkOstream& out) const;
};

// src: PC_PDB_2019 0x1416dc400
void hknpLinearIntegrationClippedEvent::printCommand(hknpWorld* world, hkOstream& out) const
{
    uint32_t id = *(const uint32_t*)((const uint8_t*)this + 8);
    const hkVector4f& stolenVelocity = *(const hkVector4f*)((const uint8_t*)this + 0x10);
    out << "LinearIntegrationClippedCommand Id=" << id << " StolenVel =" << stolenVelocity;
}
}   // namespace f4m_1416dc400

// @f4 0x1416dc480
namespace f4m_1416dc480 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_pad_0000[8];
};

class hknpContactSolverType
{
public:
    enum Enum
    {
        Enum_Default = 0
    };
};

class hknpWorld
{
public:
    hknpContactSolverType::Enum getContactSolverType() const;

    unsigned char m_pad_0000[0x310];                        // +0x000
    hknpContactSolverType::Enum m_contactSolverType;        // +0x310
    unsigned char m_pad_0314[0x690 - 0x314];                // +0x314
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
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

// src: PC_PDB_2019 0x1416dc480
hknpContactSolverType::Enum hknpWorld::getContactSolverType() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_contactSolverType;
}
}   // namespace f4m_1416dc480

// @f4 0x1416dc4c0
namespace f4m_1416dc4c0 {
// src: PC_PDB_2019 0x1416dc4c0
// hkStreamWriter::isBuffered - reports false by default.

class hkBool
{
public:
	char m_bool; // src: PDB 1.10.155

	hkBool() {}
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}
};

class hkStreamWriter
{
public:
	virtual hkBool isBuffered() const;
};

hkBool hkStreamWriter::isBuffered() const
{
	return hkBool(false);
}
}   // namespace f4m_1416dc4c0

// @f4 0x1416dc4d0
namespace f4m_1416dc4d0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* FUN_1416dc4d0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_1416dc4d0

// @f4 0x1416dc4e0
namespace f4m_1416dc4e0 {
// src: PC_PDB_2019 0x1416dc4e0  hkStreamWriter::tell
struct hkStreamWriter
{
    void** vtbl;              // 0x00
    int tell() const;
};

int hkStreamWriter::tell() const
{
    return -1;
}
}   // namespace f4m_1416dc4e0

// @f4 0x1416dc4f0
namespace f4m_1416dc4f0 {
// src: PC_PDB_2019 0x1416dc4f0

class hkBool {
public:
    char m_bool;
};

class hkStreamWriter {
public:
    virtual hkBool FUN_1416dc4f0() const;
};

hkBool hkStreamWriter::FUN_1416dc4f0() const {
    hkBool result;
    result.m_bool = 0;
    return result;
}
}   // namespace f4m_1416dc4f0

// @f4 0x1416dc500
namespace f4m_1416dc500 {
int FUN_1416dc500(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1416dc500

// @f4 0x1416dc510
namespace f4m_1416dc510 {
void FUN_1416dc550(void*);

void* FUN_1416dc510(void* apArg1)
{
    FUN_1416dc550(apArg1);
    return apArg1;
}
}   // namespace f4m_1416dc510

// @f4 0x1416dc550
namespace f4m_1416dc550 {
void FUN_1416dca00(void*);

void* FUN_1416dc550(void* apArg1)
{
    FUN_1416dca00(apArg1);
    return apArg1;
}
}   // namespace f4m_1416dc550

// @f4 0x1416dc570
namespace f4m_1416dc570 {
struct U64MapBase
{
    void FUN_1416dc570();
};

void U64MapBase::FUN_1416dc570()
{
}
}   // namespace f4m_1416dc570

// @f4 0x1416dc580
namespace f4m_1416dc580 {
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

void* FUN_1416dc580()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1416dc580

// @f4 0x1416dc5c0
namespace f4m_1416dc5c0 {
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

void* FUN_1416dc5c0()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1416dc5c0

// @f4 0x1416dc610
namespace f4m_1416dc610 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_1416dc610(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1416dc610

// @f4 0x1416dc660
namespace f4m_1416dc660 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_1416dc660(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1416dc660

// @f4 0x1416dc6e0
namespace f4m_1416dc6e0 {
void FUN_1416dc6e0(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x10;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace f4m_1416dc6e0

// @f4 0x1416dc710
namespace f4m_1416dc710 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/PointerMap/hkMap.h and hkMap.cxx,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template <typename KEY>
struct hkMapOperations;

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    // src: PC_PDB_2019 0x1416dc6e0
    void clear();
    // src: PC_PDB_2019 0x1416dc710
    void clearAndDeallocate(hkMemoryAllocator& alloc);

protected:
    enum
    {
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1416dc710 (function name)
template <typename KEY, typename VAL, typename OPS>
void hkMapBase<KEY, VAL, OPS>::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_numElems & DONT_DEALLOCATE_FLAG) == 0)
    {
        alloc.blockFree(m_elem, sizeof(Pair) * (m_hashMod + 1));
    }
    m_elem = 0;
    m_numElems = 0;
    m_hashMod = -1;
}

template void hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::clearAndDeallocate(
    hkMemoryAllocator& alloc);
}   // namespace f4m_1416dc710

// @f4 0x1416dc770
namespace f4m_1416dc770 {
uint64_t FUN_1416dc770(int64_t *argument1,uint64_t argument2)
{
  uint32_t value1;
  uint64_t value2;
  uint32_t value3;

  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  if (0 < (int)value1) {
    value3 = (int)(argument2 >> 4) * -0x61c8864f & value1;
    value2 = *(uint64_t *)(*argument1 + (uint64_t)value3 * 0x10);
    while (value2 != 0xffffffffffffffff) {
      if (value2 == argument2) {
        return (uint64_t)value3;
      }
      value3 = value3 + 1 & value1;
      value2 = *(uint64_t *)(*argument1 + (uint64_t)value3 * 0x10);
    }
  }
  return (int64_t)(int)(value1 + 1);
}
}   // namespace f4m_1416dc770

// @f4 0x1416dc7d0
namespace f4m_1416dc7d0 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc7f0(void*, void*, void*, void*);

void FUN_1416dc7d0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1416dc7f0(apArg1, DAT_14382a4d0, apArg2, apArg3);
}
}   // namespace f4m_1416dc7d0

// @f4 0x1416dc7f0
namespace f4m_1416dc7f0 {
class Dummy;
class hkMemoryAllocator;

struct hkResult
{
    int m_enum;
};

template <typename K> struct hkMapOperations {};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };

    Dummy* findOrInsertKey(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int numElems);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1416dc7f0
template <>
Dummy* hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::findOrInsertKey(hkMemoryAllocator& alloc, unsigned __int64 key, unsigned __int64 val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        resizeTable(alloc, m_hashMod * 2 + 2);
    unsigned int i = (((unsigned int)(key >> 4)) * 0x9e3779b1u) & m_hashMod;
    while (m_elem[i].key != key)
    {
        if (m_elem[i].key == (unsigned __int64)-1)
        {
            m_elem[i].key = key;
            m_elem[i].value = val;
            m_numElems++;
            return (Dummy*)(size_t)i;
        }
        i = (i + 1) & m_hashMod;
    }
    return (Dummy*)(size_t)i;
}
}   // namespace f4m_1416dc7f0

// @f4 0x1416dc8b0
namespace f4m_1416dc8b0 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1416dc8b0
    hkResult get(KEY key, VAL* out) const
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            *out = getValue(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::get(unsigned __int64 key, unsigned __int64* out) const;
}   // namespace f4m_1416dc8b0

// @f4 0x1416dc940
namespace f4m_1416dc940 {
template <typename K> struct hkMapOperations {};

// Open-addressed hash map storage: m_hashMod + 1 slots of key/value pairs.
template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V val;
    };

    int getMemSize() const;

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1416dc940
// Bytes used by the slot array (capacity is m_hashMod + 1).
template <>
int hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::getMemSize() const
{
    return (m_hashMod + 1) * static_cast<int>(sizeof(Pair));
}
}   // namespace f4m_1416dc940

// @f4 0x1416dc950
namespace f4m_1416dc950 {
// src: PC_PDB_2019 0x1416dc950  hkMapBase::operator new
struct hkMapBase
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkMapBase::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1416dc950

// @f4 0x1416dc960
namespace f4m_1416dc960 {
// Object whose flags word lives at offset 8.
struct Unk1417d48e0 {
    void* unk00;
    uint32_t unk08;
};

// Returns the flags word with the top bit cleared.
uint32_t FUN_1416dc960(Unk1417d48e0* obj) {
    return obj->unk08 & ~(1u << 31);
}
}   // namespace f4m_1416dc960

// @f4 0x1416dc970
namespace f4m_1416dc970 {
uint32_t FUN_1416dc970(int count)
{
    int needed = count + count;
    int capacity = 8;
    while (capacity < needed)
        capacity += capacity;
    return (uint32_t)capacity << 4;
}
}   // namespace f4m_1416dc970

// @f4 0x1416dc990
namespace f4m_1416dc990 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    // The value stored for key, or def when key is absent.
    // src: PC_PDB_2019 0x1416dc990
    VAL getWithDefault(KEY key, VAL def) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return m_elem[i].val;
                }
            }
        }
        return def;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template unsigned __int64 hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::getWithDefault(
    unsigned __int64 key, unsigned __int64 def) const;
}   // namespace f4m_1416dc990

// @f4 0x1416dc9f0
namespace f4m_1416dc9f0 {
uint32_t FUN_1416dc9f0(uint64_t value, uint32_t mask)
{
    uint32_t mixed = (uint32_t)(value >> 4) * 0x9e3779b1u;
    return mixed & mask;
}
}   // namespace f4m_1416dc9f0

// @f4 0x1416dca00
namespace f4m_1416dca00 {
struct FreeEntry_1416dca00
{
    uint64_t unk00;     
    uint64_t unk08;     
};

struct IndexPool_1416dca00
{
    FreeEntry_1416dca00* entries;  
    uint32_t unk08;                
    uint32_t unk0c;                
};

void FUN_1416dca00(IndexPool_1416dca00* pool, FreeEntry_1416dca00* entries, uint32_t byteCount)
{
    pool->entries = entries;
    int count = (int)(byteCount >> 4);
    pool->unk08 = 0x80000000;
    pool->unk0c = count - 1;
    for (int i = 0; i < count; ++i)
        pool->entries[i].unk00 = 0xffffffffffffffff;
}
}   // namespace f4m_1416dca00

// @f4 0x1416dca50
namespace f4m_1416dca50 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // Inserts or overwrites key; returns whether the key was new.
    // src: PC_PDB_2019 0x1416dca50
    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        hkBool32 isNewKey = true;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                isNewKey = false;
                break;
            }
        }

        m_numElems += isNewKey;

        m_elem[i].key = key;
        m_elem[i].val = val;
        return isNewKey;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkUint32 hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::insert(hkMemoryAllocator& alloc, unsigned __int64 key, unsigned __int64 val);
}   // namespace f4m_1416dca50

// @f4 0x1416dcb20
namespace f4m_1416dcb20 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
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

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Checks that every entry can be reached from its hash.
    // src: PC_PDB_2019 0x1416dcb20
    hkBool isOk() const
    {
        for (int i = 0; i <= m_hashMod; ++i)
        {
            if (OPS::isValid(m_elem[i].key))
            {
                hkUint32 j = OPS::hash(m_elem[i].key, m_hashMod);
                while (!OPS::equal(m_elem[j].key, m_elem[i].key))
                {
                    j = (j + 1) & m_hashMod;
                }
            }
        }
        return true;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkBool hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::isOk() const;
}   // namespace f4m_1416dcb20

// @f4 0x1416dcbc0
namespace f4m_1416dcbc0 {
struct LookupTable_1416dcbc0 {
    uint8_t unk00[0xc];
    int count;           
};

int64_t FUN_1416dc770(LookupTable_1416dcbc0* table, const void* key);
void FUN_1416dcc10(LookupTable_1416dcbc0* table, int64_t index);

int* FUN_1416dcbc0(LookupTable_1416dcbc0* table, int* result, const void* key)
{
    int64_t index = FUN_1416dc770(table, key);
    if ((int)index <= table->count)
    {
        FUN_1416dcc10(table, index);
        *result = 0;
        return result;
    }
    *result = 1;
    return result;
}
}   // namespace f4m_1416dcbc0

// @f4 0x1416dcc10
namespace f4m_1416dcc10 {
template <class K> struct hkMapOperations {
    static unsigned hash(K key, unsigned mod) { return unsigned((key >> 4) * 2654435761U) & mod; }
    static void invalidate(K& key) { key = K(-1); }
    static bool isValid(K key) { return key != K(-1); }
};
class Dummy;
template <class KEY, class VAL, class OPS = hkMapOperations<KEY> >
class hkMapBase {
public:
    typedef Dummy* Iterator;
    void remove(Iterator it);
    struct Pair { KEY key; VAL val; };
    Pair* m_elem;     // 00
    int m_numElems;   // 08
    int m_hashMod;    // 0c
};

// src: PC_PDB_2019 0x1416dcc10
template <>
void hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::remove(Iterator it) {
    unsigned i = static_cast<unsigned>(reinterpret_cast<uintptr_t>(it));
    --m_numElems;
    hkMapOperations<unsigned __int64>::invalidate(m_elem[i].key);
    unsigned lo = (i + m_hashMod) & m_hashMod;
    while (hkMapOperations<unsigned __int64>::isValid(m_elem[lo].key))
        lo = (lo + m_hashMod) & m_hashMod;
    lo = (lo + 1) & m_hashMod;
    unsigned empty = i;
    for (i = (i + 1) & m_hashMod; hkMapOperations<unsigned __int64>::isValid(m_elem[i].key); i = (i + 1) & m_hashMod) {
        unsigned hash = hkMapOperations<unsigned __int64>::hash(m_elem[i].key, m_hashMod);
        if ((i >= lo) && (hash > empty))
            continue;
        else if ((i < empty) && (hash > empty || hash <= i))
            continue;
        else if (hash > empty && hash < lo)
            continue;
        m_elem[empty].key = m_elem[i].key;
        m_elem[empty].val = m_elem[i].val;
        hkMapOperations<unsigned __int64>::invalidate(m_elem[i].key);
        empty = i;
    }
}
}   // namespace f4m_1416dcc10

// @f4 0x1416dcd00
namespace f4m_1416dcd00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkResult
{
    int unknown000;
};

class hkMemoryAllocator;

template <typename T>
struct hkMapOperations;

template <typename K, typename V, typename Ops>
struct hkMapBase;

void FUN_1416dcd00(hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t>>* object, hkMemoryAllocator& allocator, int count);

template <typename K, typename V, typename Ops>
struct hkMapBase
{
    friend void FUN_1416dcd00(hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t>>* object, hkMemoryAllocator& allocator, int count);
protected:
    hkResult resizeTable(hkMemoryAllocator& allocator, int capacity);
};

void FUN_1416dcd00(hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t>>* object, hkMemoryAllocator& allocator, int count)
{
    int doubled = count + count;
    int capacity = 8;
    if (doubled > capacity)
    {
        do
        {
            capacity += capacity;
        } while (capacity < doubled);
    }
    object->resizeTable(allocator, capacity);
}
}   // namespace f4m_1416dcd00

// @f4 0x1416dcd30
namespace f4m_1416dcd30 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1416dcd30
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace f4m_1416dcd30

// @f4 0x1416dce90
namespace f4m_1416dce90 {
extern uint8_t DAT_14382a4d0[];
extern void FUN_1416dceb0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1416dce90(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  FUN_1416dceb0((uint64_t)(argument1), (uint64_t)(DAT_14382a4d0), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace f4m_1416dce90

// @f4 0x1416dceb0
namespace f4m_1416dceb0 {
struct Map_1416dceb0 {
    uint64_t unk00;       
    int32_t bucketCount;  
    int32_t itemCount;    
};

extern int* FUN_1416dcd30(Map_1416dceb0* map, int* local, void* key, int32_t newSize);
extern int FUN_1416dca50(Map_1416dceb0* map, void* key, void* arg3, void* arg4);

int FUN_1416dceb0(Map_1416dceb0* map, void* key, void* arg3, void* arg4, int* out)
{
    int32_t capacity = (map->bucketCount & 0x7fffffff) * 2;
    int32_t count = map->itemCount;
    if (capacity > count)
    {
        int local;
        int value = *FUN_1416dcd30(map, &local, key, count * 2 + 2);
        *out = value;
        if (value != 0)
            return 0;
    }
    else
    {
        *out = 0;
    }
    return FUN_1416dca50(map, key, arg3, arg4);
}
}   // namespace f4m_1416dceb0

// @f4 0x1416dcf50
namespace f4m_1416dcf50 {
class Stream_1416dcf50
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28(void* buffer, int count);
};

int FUN_1416dcf50(Stream_1416dcf50* stream, int total)
{
    int remaining = total;
    if (total != 0)
    {
        uint8_t buffer[0x200];
        while (remaining != 0)
        {
            int chunk = remaining;
            if (chunk > 0x200)
                chunk = 0x200;
            int read = stream->unk28(buffer, chunk);
            if (read == 0)
                break;
            remaining -= read;
        }
    }
    return total - remaining;
}
}   // namespace f4m_1416dcf50

// @f4 0x1416dcfd0
namespace f4m_1416dcfd0 {
int FUN_1416dcfd0()
{
    return 0;
}
}   // namespace f4m_1416dcfd0

// @f4 0x1416dcfe0
namespace f4m_1416dcfe0 {
struct Data_1416dcfe0 {
    void* payload;                    
    uint32_t unk08;                   
    int32_t code;                     
    uint8_t unk10[0x80];              
};

struct Context_1416dcfe0;
struct Object_1416dcfe0;

struct Container_1416dcfe0 {
    Object_1416dcfe0* object;         
};

class Manager_1416dcfe0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* data, uint32_t code);
};

extern Manager_1416dcfe0 DAT_14382a4c8;

void FUN_14175b850(Data_1416dcfe0* data, void* source);
void FUN_1416dd5d0(Data_1416dcfe0* data);
void* FUN_141896bd0(void* ptr);
Object_1416dcfe0* FUN_1416de920(Context_1416dcfe0* context, void* allocated, uint32_t flags);

Container_1416dcfe0* FUN_1416dcfe0(Context_1416dcfe0* context, Container_1416dcfe0* container, void* source, uint32_t flags)
{
    Data_1416dcfe0 data;
    FUN_14175b850(&data, source);
    FUN_1416dd5d0(&data);
    Object_1416dcfe0* object = FUN_1416de920(context, FUN_141896bd0(data.payload), flags & 0xFFFFFFFEu);
    int32_t code = data.code;
    data.unk08 = 0;
    container->object = object;
    if (code >= 0)
    {
        Manager_1416dcfe0* manager = &DAT_14382a4c8;
        manager->unk20(data.payload, static_cast<uint32_t>(code) & 0x3fffffffu);
    }
    return container;
}
}   // namespace f4m_1416dcfe0
