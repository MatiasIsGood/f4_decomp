// src/f4staging/f4blk_1414d0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414de800
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1414de800 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;    // +00
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An array whose first block comes from the thread's stack allocator.  src: modding community (Havok headers)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    HK_FORCE_INLINE hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    HK_FORCE_INLINE ~hkLocalArray() { hkDeallocateStack<T>(m_localMemory, m_initialCapacity); }
    T* m_localMemory;
    int m_initialCapacity;
};

// When bodies wake up.  src: modding community (Havok headers)
struct hknpActivationMode {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1
    };
};

// The physics world.  src: modding community (Buffout 4 PDB)
class hknpWorld : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    void destroyConstraints(const hknpConstraintId* ids, int numIds);
    // src: PC_PDB_2019 (bound name)
    void destroyBodies(const hknpBodyId* ids, int numIds, hknpActivationMode::Enum activationMode);
};
class hknpPhysicsSystemData : public hkReferencedObject {
};

// The bodies and constraints one system data put into a world.  src: PC_PDB_2019 (class name)
class hknpPhysicsSystem : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpPhysicsSystem();

    hkRefPtr<const hknpPhysicsSystemData> m_data;    // +10
    hkRefPtr<hknpWorld> m_world;                     // +18
    hkArray<hknpBodyId> m_bodyIds;                   // +20
    hkArray<hknpConstraintId> m_constraintIds;       // +30
};

// Takes the system's valid constraints, then its valid bodies, out of the world.  src: PC_PDB_2019 0x1414de800
hknpPhysicsSystem::~hknpPhysicsSystem()
{
    {
        hkLocalArray<hknpConstraintId> constraintIds(m_constraintIds.getSize());
        for (int i = 0; i < m_constraintIds.getSize(); i++) {
            if (m_constraintIds[i].isValid()) {
                constraintIds.pushBackUnchecked(m_constraintIds[i]);
            }
        }
        m_world->destroyConstraints(constraintIds.begin(), constraintIds.getSize());
    }
    {
        hkLocalArray<hknpBodyId> bodyIds(m_bodyIds.getSize());
        for (int i = 0; i < m_bodyIds.getSize(); i++) {
            if (m_bodyIds[i].isValid()) {
                bodyIds.pushBackUnchecked(m_bodyIds[i]);
            }
        }
        m_world->destroyBodies(bodyIds.begin(), bodyIds.getSize(), hknpActivationMode::ACTIVATE);
    }
}
}   // namespace f4m_1414de800
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414deb80
namespace f4m_1414deb80 {
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit hkLocalArray(int capacity) : m_initialCapacity(capacity) {
    m_localMemory = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_data = m_localMemory;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
  }
  ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags;
  char properties[40];
  unsigned m_broadPhaseId;
  char bounds[32];
  hkBool32 canBeAdded() const { return ((m_flags >> 18) & 1) ^ 1; }
};
class hknpThreadSafetyCheck {
public:
  template <int Access> class Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <> class hknpThreadSafetyCheck::Accessor<0> {
    hknpThreadSafetyCheck &check;

  public:
    explicit Accessor(hknpThreadSafetyCheck &target) : check(target) {
      check.acquireReadAccess();
    }
    ~Accessor() { check.releaseReadAccess(); }
  };
class hknpWorld {
  char header[32];
  hkArray<hknpBody> m_bodies;
  char simulation[1632];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

public:
  enum AdditionMode { Immediate };
  enum AdditionFlagsEnum { Default = 0 };
  void addBodies(const hknpBodyId *, int, AdditionMode,
                 hkFlags<AdditionFlagsEnum, unsigned char>);
  __forceinline hkBool32 isBodyValid(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    hkBool32 result = id.value() != 0x7fffffff &&
                      id.value() < unsigned(m_bodies.getCapacity()) &&
                      (m_bodies[int(id.value())].m_flags & 3) != 0;
    return result;
  }
  __forceinline hkBool32 isBodyAdded(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    hkBool32 result =
        isBodyValid(id) && m_bodies[int(id.value())].m_broadPhaseId + 1u != 0;
    return result;
  }
  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[int(id.value())];
    return body;
  }
};
struct hknpActivationMode {
  enum Enum { Activate };
};
class hknpPhysicsSystem : public hkReferencedObject {
  void *m_data;
  hknpWorld *m_world;
  hkArray<hknpBodyId> m_bodyIds;

public:
  void addToWorld(hknpWorld::AdditionMode,
                  hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char>,
                  hknpActivationMode::Enum);
};
// src: PC_PDB_2019 0x1414deb80
void hknpPhysicsSystem::addToWorld(
    hknpWorld::AdditionMode mode,
    hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> additionFlags,
    hknpActivationMode::Enum constraintActivationMode) {
  hkLocalArray<hknpBodyId> bodies(m_bodyIds.getSize());
  for (int i = 0; i < m_bodyIds.getSize(); ++i) {
    if (m_bodyIds[i].value() != 0x7fffffff &&
        !m_world->isBodyAdded(m_bodyIds[i]) &&
        m_world->getBody(m_bodyIds[i]).canBeAdded()) {
      bodies.pushBackUnchecked(m_bodyIds[i]);
    }
  }
  m_world->addBodies(bodies.begin(), bodies.getSize(), mode, additionFlags);
}
}   // namespace f4m_1414deb80

// @f4 0x1414dee10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414dee10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;

    hkBool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

struct hknpActivationMode
{
    enum Enum
    {
        DONT_ACTIVATE = 0,
        ACTIVATE = 1
    };
};

class hknpWorld : public hkReferencedObject
{
public:
    void removeBodies(const hknpBodyId* bodyIds, int numBodyIds, hknpActivationMode::Enum activationMode);
};

class hknpPhysicsSystemData : public hkReferencedObject
{
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray(int capacity)
        : m_localMemory(capacity ? hkAllocateStack<T>(capacity) : 0)
        , m_initialCapacity(capacity)
    {
        this->m_data = m_localMemory;
        this->m_size = 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkLocalArray()
    {
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hknpPhysicsSystem : public hkReferencedObject
{
public:
    void removeFromWorld();

    hkRefPtr<const hknpPhysicsSystemData> m_data;
    hkRefPtr<hknpWorld> m_world;
    hkArray<hknpBodyId> m_bodyIds;
    hkArray<hkUint32> m_constraintIds;
};

// src: PC_PDB_2019 0x1414dee10
void hknpPhysicsSystem::removeFromWorld()
{
    hkLocalArray<hknpBodyId> validBodyIds(m_bodyIds.getSize());
    for (int i = 0; i < m_bodyIds.getSize(); ++i)
    {
        if (m_bodyIds[i].isValid())
        {
            validBodyIds.pushBackUnchecked(m_bodyIds[i]);
        }
    }
    m_world->removeBodies(validBodyIds.begin(), validBodyIds.getSize(), hknpActivationMode::ACTIVATE);
}
}   // namespace f4m_1414dee10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
