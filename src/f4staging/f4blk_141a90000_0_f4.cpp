// src/f4staging/f4blk_141a90000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141a90010
namespace f4m_141a90010 {
class hkStructureLayout {
public:
  struct LayoutRules {
    hkUint8 m_bytesInPointer, m_littleEndian, m_reusePaddingOptimization,
        m_emptyBaseClassOptimization;
  } m_rules;
  hkStructureLayout(const LayoutRules &);
};
class hkObjectCopier {
public:
  enum ObjectCopierFlagBits { FLAG_NONE = 0 };
};
typedef hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned> CopierFlags;
class hkPlatformObjectWriter {
public:
  class Cache;
};
class hkArrayStreamWriter : public hkStreamWriter {
public:
  hkArrayBase<char> *m_arr;
  hkMemoryAllocator &m_allocator;
  int m_offset, m_ownerShip;
  hkArrayStreamWriter(hkArray<char> &arr)
      : m_arr(&arr), m_allocator(hkContainerHeapAllocator::s_alloc),
        m_offset(arr.getSize()), m_ownerShip(1) {
    m_arr->_reserve(m_allocator, m_arr->getSize() + 1);
    m_arr->begin()[m_arr->getSize()] = 0;
  }
  ~hkArrayStreamWriter() {
    if (!m_ownerShip) {
      hkArrayBase<char> *owned = m_arr;
      if (owned)
        hkMemoryRouter::getInstance().heap().blockFree(owned, sizeof(*owned));
    }
  }
  virtual hkBool isOk() const;
  virtual int write(const void *, int);
};
class hkObjectSerialize {
public:
  struct GlobalFixup {
    int fromOffset;
    hkUint64 toID, toClassID;
  };
  static int writeObject(hkStreamWriter *, const hkStructureLayout &, hkUint64,
                         const void *, const hkClass &, hkArray<GlobalFixup> &,
                         hkPlatformObjectWriter::Cache *, CopierFlags);
};

struct hkMonitorStreamFrameInfo {
  hkStringPtr m_heading;
  int m_indexOfTimer0, m_indexOfTimer1, m_absoluteTimeCounter;
  float m_timerFactor0, m_timerFactor1;
  int m_threadId, m_frameStreamStart, m_frameStreamEnd;
  hkMonitorStreamFrameInfo();
};
class hkProcessContext;
class hkProcess {
public:
  virtual ~hkProcess();
  bool m_selectable;
  void *m_inStream, *m_outStream, *m_displayHandler, *m_processHandler;
  hkProcess(bool selectable) : m_selectable(selectable) {}
};
class hkStatisticsProcess : public hkReferencedObject, public hkProcess {
public:
  hkArray<hkProcessContext *> m_contexts;
  hkArray<char> m_frameInfoBuffer, m_streamBuffer;
  hkStatisticsProcess(const hkArray<hkProcessContext *> &);
  virtual ~hkStatisticsProcess();
};
extern unsigned __int64 FUN_141a77300();
extern hkStructureLayout::LayoutRules DAT_142dca2b0;
extern hkClass DAT_145b0c710;
// src: PC_PDB_2019 0x141a90010
hkStatisticsProcess::hkStatisticsProcess(
    const hkArray<hkProcessContext *> &contexts)
    : hkProcess(true) {
  hkMonitorStreamFrameInfo info;
  info.m_heading = static_cast<const char *>(0);
  info.m_indexOfTimer1 = 1;
  info.m_absoluteTimeCounter = 0;
  info.m_indexOfTimer0 = 0;
  info.m_timerFactor0 = 1000.0f / float(FUN_141a77300());
  info.m_timerFactor1 = 1.0f;
  {
    hkArray<hkObjectSerialize::GlobalFixup> fixups;
    hkArrayStreamWriter writer(m_frameInfoBuffer);
    {
      hkStructureLayout layout(DAT_142dca2b0);
      hkObjectSerialize::writeObject(&writer, layout, 1, &info, DAT_145b0c710,
                                     fixups, 0, CopierFlags(2));
    }
  }
  m_contexts = contexts;
}
}   // namespace f4m_141a90010

// @f4 0x141a902c0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141a902c0 {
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


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
class hkProcessContext;
// A visual debugger process.  src: modding community (Buffout 4 PDB); fields not needed here
class hkProcess {
public:
    virtual ~hkProcess() {}
    unsigned char pad08[0x28];
};
// The visual debugger process that sends memory and timer statistics.  src: PC_PDB_2019 0x141a902c0 (class,
// bases, field names and types)
class hkStatisticsProcess : public hkReferencedObject, public hkProcess {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hkStatisticsProcess();

    hkArray<hkProcessContext*> m_contexts;    // +40
    hkArray<char> m_infoBuffer;               // +50
    hkArray<char> m_strBuffer;                // +60
};

// The members free their memory.  src: PC_PDB_2019 0x141a902c0
hkStatisticsProcess::~hkStatisticsProcess()
{
}
}   // namespace f4m_141a902c0
#pragma pop_macro("HK_FORCE_INLINE")
