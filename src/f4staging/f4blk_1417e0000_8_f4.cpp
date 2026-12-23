// src/f4staging/f4blk_1417e0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417e8790
namespace f4m_1417e8790 {
namespace
{
    struct Writer
    {
        struct MemberWriteFlags
        {
            MemberWriteFlags(int nm);

            hkArray<hkUint8>::Temp m_flags;
        };
    };
}

// src: PC_PDB_2019 0x1417e8790
Writer::MemberWriteFlags::MemberWriteFlags(int nm)
{
    m_flags.setSize((nm + 7) & ~7, 0);
    m_flags.setSize(nm);
}
}   // namespace f4m_1417e8790

// @f4 0x1417e8850
namespace f4m_1417e8850 {
class hkStreamWriter;
class hkTagfileWriter {
public:
  class AddDataObjectListener;
  struct Options;
};
class hkOArchive {
  char archiveState[32];

public:
  hkOArchive(hkStreamWriter *, hkBool);
};

struct hkStringMapOperations {};
struct StringMap;
extern void FUN_1417c88c0(StringMap *, hkStringMapOperations);
struct StringMap {
  StringMap() { FUN_1417c88c0(this, hkStringMapOperations()); }
  void *m_elem;
  int m_numElems, m_hashMod;
  void *m_allocator;
};
extern void FUN_1417c8ee0(void *, unsigned __int64, unsigned __int64);
struct hkDataObject_Handle {
  void *p0;
  void *p1;
};
struct ObjectMap {
  void *m_elem;
  int m_numElems, m_hashMod;
  ObjectMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
};
extern unsigned FUN_1417eac70(void *, hkMemoryAllocator &, hkDataObject_Handle,
                              int);
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
struct TempMemory {
  static hkMemoryAllocator &get(const void *) { return DAT_14382a4c8; }
};
struct ObjectInfo {
  hkDataObject_Handle handle;
  int classIndex, flags;
};
extern const char DAT_142c4bb83[];
class Writer {
  hkOArchive m_archive;
  StringMap m_classes, m_strings;
  int m_nextClass;
  ObjectMap m_objects;
  hkArray<char, TempMemory> m_buffer;
  hkArray<ObjectInfo, TempMemory> m_infos;
  hkTagfileWriter::AddDataObjectListener *m_listener;
  ObjectMap m_replacements;
  hkArray<void *, TempMemory> m_referenced;
  void *m_world;
  const hkTagfileWriter::Options &m_options;

public:
  Writer(hkStreamWriter *, hkTagfileWriter::AddDataObjectListener *,
         const hkTagfileWriter::Options &);
};
// src: PC_PDB_2019 0x1417e8850
Writer::Writer(hkStreamWriter *sw,
               hkTagfileWriter::AddDataObjectListener *listener,
               const hkTagfileWriter::Options &options)
    : m_archive(sw, false), m_nextClass(1), m_listener(listener), m_world(0),
      m_options(options) {
  FUN_1417c8ee0(&m_strings, reinterpret_cast<hkUlong>(DAT_142c4bb83), 0);
  FUN_1417c8ee0(&m_classes, reinterpret_cast<hkUlong>(DAT_142c4bb83), 0);
  hkDataObject_Handle nullObject = {0, 0};
  FUN_1417eac70(&m_objects, hkContainerHeapAllocator::s_alloc, nullObject, 0);
  m_buffer.reserve(512);
  m_infos.reserve(128);
  ObjectInfo &info = m_infos.expandOne();
  info.handle = nullObject;
  info.classIndex = -1;
  info.flags = 0;
}
}   // namespace f4m_1417e8850

// @f4 0x1417e8be0
namespace f4m_1417e8be0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() throw();
    virtual void* blockAlloc(int numBytes) throw();
    virtual void blockFree(void* p, int numBytes) throw();
    virtual void* bufAlloc(int& reqNumBytesInOut) throw();
    virtual void bufFree(void* p, int numBytes) throw();
};

// src: Havok (hkContainerHeapAllocator::Allocator)
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocatorImpl DAT_14382a4c8;   // hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;   // the allocator the handle map is released with

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

// src: Havok (hkLifoAllocator, reduced)
class hkLifoAllocator
{
public:
    void* m_vtable;                 // 00
    void* m_impl;                   // 08
    int m_slabSize;                 // 10
    void* m_cur;                    // 18
    void* m_end;                    // 20
    void* m_firstNonLifoEnd;        // 28
    void* m_cachedEmptySlab;        // 30
    void* m_slabAllocator;          // 38
    void* m_internalAllocator;      // 40
    void* m_externalAllocator;      // 48
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    hkLifoAllocator m_stack;        // 00
    hkMemoryAllocator* m_temp;      // 50
    hkMemoryAllocator* m_heap;      // 58
};

// src: Havok (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw();

    void removeExternalReference() const { --m_externalCount; }
    void removeReference() const
    {
        if (--m_count == 0)
            delete this;
    }

    mutable unsigned short m_externalCount;   // 08
    mutable int m_count;                      // 0c
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

// src: Havok (hkDataObject: a counted handle to an object implementation)
class hkDataObject
{
public:
    ~hkDataObject()
    {
        hkDataObjectImpl* impl = m_impl;
        if (impl)
        {
            impl->removeExternalReference();
            impl->removeReference();
        }
    }

    static void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes); }

    hkDataObjectImpl* m_impl;   // 00
};

// src: Havok (hkDataObject_Handle)
struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

// src: Havok (hkArray<T>, reduced)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray() { releaseMemory(); }

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    void releaseMemory()
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, getCapacity() * sizeof(T));
    }

    void clearAndDeallocate()
    {
        m_size = 0;
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::clearAndDeallocate (its anonymous-namespace name cannot be bound)
void FUN_1417ea2f0(void* map, hkMemoryAllocator& alloc) throw();

// src: Havok (hkMapBase<K, V, Ops>, reduced)
template <class K, class V, class Ops>
class hkMapBase
{
public:
    void clearAndDeallocate(hkMemoryAllocator& alloc) { FUN_1417ea2f0(this, alloc); }

    void* m_elem;               // 00
    int m_numElems;             // 08
    int m_hashMod;              // 0c
};

// src: Havok (hkMap<K, V, Ops>)
template <class K, class V, class Ops>
class hkMap : public hkMapBase<K, V, Ops>
{
public:
    ~hkMap() { this->clearAndDeallocate(DAT_14382a4d0); }
};

namespace
{
// src: PC_PDB_2019 (Havok/Common/Serialize/Tagfile/Binary/hkBinaryTagfileWriter.cpp)
class Writer
{
public:
    struct HandleOps
    {
    };

    struct ListenerCache
    {
        ~ListenerCache();

        void* m_listener;                                       // 00
        hkMap<hkDataObject_Handle, int, HandleOps> m_cache;     // 08
        hkArray<hkDataObject*> m_objects;                       // 18
    };
};

// src: PC_PDB_2019 0x1417e8be0
Writer::ListenerCache::~ListenerCache()
{
    for (int i = 0; i < m_objects.getSize(); ++i)
    {
        delete m_objects[i];
    }
    m_objects.clearAndDeallocate();
}
}
}   // namespace f4m_1417e8be0
