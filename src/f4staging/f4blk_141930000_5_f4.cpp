// src/f4staging/f4blk_141930000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141935000
namespace f4m_141935000 {
// src: PC_PDB_2019 0x141935000

class hkClass;

class hkStructureLayout
{
public:
    // The four rules a structure layout is built from.
    struct LayoutRules
    {
        unsigned char m_bytesInPointer;
        unsigned char m_littleEndian;
        unsigned char m_reusePaddingOptimization;
        unsigned char m_emptyBaseClassOptimization;
    };

    hkStructureLayout(LayoutRules const& rules);

    LayoutRules const& getRules() const { return m_rules; }

    bool operator==(hkStructureLayout const& other) const
    {
        return m_rules.m_bytesInPointer == other.m_rules.m_bytesInPointer
            && m_rules.m_littleEndian == other.m_rules.m_littleEndian
            && m_rules.m_reusePaddingOptimization == other.m_rules.m_reusePaddingOptimization
            && m_rules.m_emptyBaseClassOptimization == other.m_rules.m_emptyBaseClassOptimization;
    }
    bool operator!=(hkStructureLayout const& other) const { return !(*this == other); }

private:
    LayoutRules m_rules;
};

// The default platform layout the writer compares a requested host layout against.
extern hkStructureLayout const DAT_143830bfc;

class hkObjectWriter : public hkReferencedObject
{
public:
    virtual ~hkObjectWriter() {}
};

class hkObjectCopier : public hkReferencedObject
{
public:
    enum ObjectCopierFlagBits
    {
        OBJECT_COPIER_NONE = 0
    };

    hkObjectCopier(hkStructureLayout const& platformLayout, hkStructureLayout const& hostLayout,
                   hkFlags<ObjectCopierFlagBits, unsigned int> flags);

private:
    hkStructureLayout m_platformLayout;   // 0x10
    hkStructureLayout m_hostLayout;       // 0x14
    unsigned int m_flags;                 // 0x18
};

class hkPlatformObjectWriter : public hkObjectWriter
{
public:
    class Cache;

    hkPlatformObjectWriter(hkStructureLayout const& layout, Cache* cache,
                           hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> flags);
    virtual ~hkPlatformObjectWriter();

    hkStructureLayout const& getLayout() const;

private:
    hkObjectCopier* m_copier;   // 0x10
    Cache* m_cache;             // 0x18
};

class hkPlatformObjectWriter::Cache : public hkReferencedObject
{
public:
    Cache();

private:
    hkPointerMap<void const*, void*, hkContainerHeapAllocator> m_platformClassFromHostClass;   // 0x10
    hkPointerMap<hkClass const*, int, hkContainerHeapAllocator> m_platformClassComputed;       // 0x20
    hkArray<void*, hkContainerHeapAllocator> m_allocations;                                   // 0x30
};

hkPlatformObjectWriter::hkPlatformObjectWriter(hkStructureLayout const& layout, Cache* cache,
                                               hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int> flags)
{
    m_copier = new hkObjectCopier(DAT_143830bfc.getRules(), layout, flags);

    if (getLayout() == DAT_143830bfc)
    {
        m_cache = 0;
    }
    else if (cache != 0)
    {
        cache->addReference();
        m_cache = cache;
    }
    else
    {
        m_cache = new Cache;
    }
}
}   // namespace f4m_141935000

// @f4 0x1419351f0
namespace f4m_1419351f0 {
class hkClass { public: const char* getName() const; };
namespace hkString { int strCmp(const char*,const char*); }
extern hkClass DAT_145b07d70;
class hkStructureLayout;
class hkRelocationInfo {
    struct Local { int from, to; };
    struct Global { int from; const void* to; const hkClass* type; };
    struct Finish { int from; const char* className; };
    struct Import { int from; const char* identifier; };
    hkArray<Local> m_local; hkArray<Global> m_global;
    hkArray<Finish> m_finish; hkArray<Import> m_imports;
    void* m_pool;
public: hkRelocationInfo():m_pool(0) {} ~hkRelocationInfo();
};
class hkOffsetOnlyStreamWriter:public hkStreamWriter {
    int position, end;
public: hkOffsetOnlyStreamWriter(); virtual hkBool isOk() const; virtual int write(const void*,int);
    virtual hkResult seek(int,SeekWhence);
};
class hkObjectCopier: public hkReferencedObject { public: virtual hkResult copyObject(const void*,const hkClass&,hkStreamWriter*,const hkClass&,hkRelocationInfo&); };
class hkPlatformObjectWriter: public hkReferencedObject {
    class Cache { public: hkClass* get(const hkClass*, const hkStructureLayout&); };
    hkObjectCopier* m_copier; Cache* m_cache;
public: const hkStructureLayout& getLayout() const;
    virtual hkResult writeObject(hkStreamWriter*, const void*, const hkClass&, hkRelocationInfo&);
};
// src: PC_PDB_2019 0x1419351f0
hkResult hkPlatformObjectWriter::writeObject(hkStreamWriter* writer, const void* dataIn, const hkClass& klass, hkRelocationInfo& reloc) {
    Cache* cache=m_cache;
    const hkClass* target=cache?cache->get(&klass,getLayout()):&klass;
    hkOffsetOnlyStreamWriter dummyWriter;
    if (m_cache && !hkString::strCmp(target->getName(),"hkClass")) {
        target=m_cache->get(&DAT_145b07d70,getLayout());
        const hkClass* converted=m_cache->get(static_cast<const hkClass*>(dataIn),getLayout());
        dummyWriter.seek(writer->tell(), hkStreamWriter::STREAM_SET);
        hkRelocationInfo dummyReloc;
        m_copier->copyObject(converted,klass,writer,*target,dummyReloc);
        writer=&dummyWriter;
    }
    m_copier->copyObject(dataIn,klass,writer,*target,reloc);
    return writer->isOk()?HK_SUCCESS:HK_FAILURE;
}
}   // namespace f4m_1419351f0

// @f4 0x1419357e0
namespace f4m_1419357e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: Havok (HK_THREAD_LOCAL on Windows: a TLS slot read with TlsGetValue)
template <class T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(__int64)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

class hkMemoryAllocator;

// src: PC_PDB_2019 (hkMemoryRouter, reduced: heap allocator at +0x58)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }
    static void* easyAlloc(hkMemoryAllocator& b, int nbytes);


    char m_unk00[0x58];   // stack, temp and solver allocators
    hkMemoryAllocator* m_heap;   // 58
};

// hkMemoryRouter::s_memoryRouter
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

inline hkMemoryRouter& hkMemoryRouter::getInstance() { return *DAT_145b02960.getData(); }

// hkString::memCpy (the shared map binds its address under the folded name hkString::memSet)
void FUN_1416550a0(void* dst, const void* src, int nbytes);

// src: Havok (hkReferencedObject: reference count 1, memory size 0xffff = not heap-sized)
class hkReferencedObject
{
public:
    hkReferencedObject() : m_referenceCount(1), m_memSizeAndFlags(0xffff) {}
    virtual ~hkReferencedObject() {}

    short m_referenceCount;             // 08
    unsigned short m_memSizeAndFlags;   // 0a
};

class hkStreamReader : public hkReferencedObject
{
};

class hkSeekableStreamReader : public hkStreamReader
{
};

// src: Havok (hkBool: a bool stored as a char)
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

// src: PC_PDB_2019 0x1419357e0
class hkMemoryStreamReader : public hkSeekableStreamReader
{
public:
    enum MemoryType
    {
        MEMORY_COPY = 0,
        MEMORY_TAKE = 1,
        MEMORY_INPLACE = 2
    };

    hkMemoryStreamReader(const void* mem, int memSize, MemoryType mt);

    char* m_buf;            // 10
    int m_bufCurrent;       // 18
    int m_bufSize;          // 1c
    MemoryType m_memType;   // 20
    hkBool m_hitEof;        // 24
};

hkMemoryStreamReader::hkMemoryStreamReader(const void* mem, int memSize, MemoryType mt)
    : m_bufCurrent(0), m_bufSize(memSize), m_memType(mt), m_hitEof(false)
{
    if (m_memType == MEMORY_COPY)
    {
        m_buf = static_cast<char*>(hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), memSize));
        FUN_1416550a0(m_buf, mem, memSize);
    }
    else
    {
        m_buf = static_cast<char*>(const_cast<void*>(mem));
    }
}
}   // namespace f4m_1419357e0

// @f4 0x141935bd0
namespace f4m_141935bd0 {
class hkTypeManager
{
	public:
		class Type
		{
			public:
				void asText(hkOstream& stream) const;
				hkStringPtr asString() const;
		};
};

// src: PC_PDB_2019 0x141935bd0
hkStringPtr hkTypeManager::Type::asString() const
{
	hkArray<char> buf;
	hkOstream stream(buf);
	asText(stream);
	buf.pushBack(0);
	return buf.begin();
}
}   // namespace f4m_141935bd0
