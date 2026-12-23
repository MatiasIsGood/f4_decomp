// src/f4staging/f4blk_141a80000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141a82110
namespace f4m_141a82110 {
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
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141a82110
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

struct hkbAssetBundleStringData
{
    hkStringPtr                                    m_bundleName;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_assetNames;
};

template void hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_141a82110

// @f4 0x141a82420
namespace f4m_141a82420 {
class hkSeekableStreamReader;

// Havok 2014.1 hkStreamReader.h
class hkStreamReader : public hkReferencedObject
{
public:
	virtual hkBool isOk() const = 0;
	virtual int read(void* buf, int nbytes) = 0;
	virtual int skip(int nbytes);
	virtual int peek(void* buf, int n);
	virtual hkSeekableStreamReader* isSeekTellSupported() { return 0; }
};

class hkSeekableStreamReader : public hkStreamReader
{
public:
	enum SeekWhence { STREAM_SET = 0, STREAM_CUR = 1, STREAM_END = 2 };
	virtual hkResult seek(int offset, SeekWhence whence) = 0;
	virtual int tell() const = 0;
};

// Havok 2014.1 hkFileSystem.h
class hkFileSystem : public hkReferencedObject
{
public:
	enum Result
	{
		RESULT_OK = 0,
		RESULT_ERROR,
		RESULT_NOT_IMPLEMENTED
	};

	enum OpenFlags
	{
		OPEN_BUFFERED = 1,
		OPEN_TRUNCATE = 2,
		OPEN_DEFAULT_READ = OPEN_BUFFERED,
		OPEN_DEFAULT_WRITE = OPEN_BUFFERED | OPEN_TRUNCATE
	};

	struct TimeStamp
	{
		TimeStamp() : m_time(0) {}
		hkUint64 m_time;
	};

	struct Entry
	{
		enum FlagValues
		{
			F_ISFILE = 1,
			F_ISDIR = 2,
			F_ISUNKNOWN = 4
		};
		typedef hkFlags<FlagValues, hkUint32> Flags;

		Entry() : m_fs(0), m_mtime(), m_size(-1), m_flags(0) {}
		hkInt64 getSize() const { return m_size; }

		// Entry::openReader (name not in the symbol map)
		hkRefNew<hkStreamReader> FUN_1416de540(OpenFlags flags) const;

		hkFileSystem* m_fs;
		hkStringPtr m_path;
		TimeStamp m_mtime;
		hkInt64 m_size;
		Flags m_flags;
	};

	virtual hkRefNew<hkStreamReader> openReader(const char* name, OpenFlags flags = OPEN_DEFAULT_READ) = 0;
	virtual void* openWriter(const char* name, OpenFlags flags = OPEN_DEFAULT_WRITE) = 0;
	virtual Result remove(const char* path);
	virtual Result mkdir(const char* path);
	virtual Result stat(const char* path, Entry& entryOut) = 0;
};

extern hkFileSystem* DAT_145b03138;   // hkSingleton<hkFileSystem>::s_instance (static member name not in the symbol map)

// Havok 2014.1 hkLoadUtil.h
class hkLoadUtil
{
public:
	bool toArray(hkArrayBase<char>& out, hkMemoryAllocator& mem);

private:
	const char* m_fileName;
	hkRefPtr<hkStreamReader> m_reader;
};

// src: PC_PDB_2019 0x141a82420
bool hkLoadUtil::toArray(hkArrayBase<char>& out, hkMemoryAllocator& mem)
{
	hkRefPtr<hkStreamReader> sr;
	hkLong pos = -1;
	if (m_fileName)
	{
		hkFileSystem::Entry entry;
		switch (DAT_145b03138->stat(m_fileName, entry))
		{
			case hkFileSystem::RESULT_OK:
			{
				sr = entry.FUN_1416de540(hkFileSystem::OPEN_DEFAULT_READ);
				if (sr == 0)
				{
					return false;
				}
				out._reserve(mem, out.getSize() + int(entry.getSize()));
				break;
			}
			case hkFileSystem::RESULT_ERROR:
			{
				return false;
			}
			case hkFileSystem::RESULT_NOT_IMPLEMENTED:
			{
				sr = DAT_145b03138->openReader(m_fileName);
				if (sr == 0)
				{
					return false;
				}
				break;
			}
		}
	}
	else if (m_reader && m_reader->isOk())
	{
		sr = m_reader;
		if (hkSeekableStreamReader* s = sr->isSeekTellSupported())
		{
			pos = s->tell();
		}
	}
	else
	{
		return false;
	}

	char buf[4096];
	bool ok;
	while (1)
	{
		int n = sr->read(buf, sizeof(buf));
		if (n <= 0)
		{
			ok = (n == 0);
			break;
		}
		int oldSize = out.getSize();
		if (out._trySetSize(mem, oldSize + n) != HK_SUCCESS)
		{
			ok = false;
			break;
		}
		hkMemUtil::memCpy(out.begin() + oldSize, buf, n);
	}
	if (pos != -1)
	{
		sr->isSeekTellSupported()->seek(int(pos), hkSeekableStreamReader::STREAM_SET);
	}
	return ok;
}
}   // namespace f4m_141a82420

// @f4 0x141a82710
namespace f4m_141a82710 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20

    template <typename TYPE>
    void _bufFree(void* p, int numElem) { bufFree(p, numElem * int(sizeof(TYPE))); }
};

extern hkMemoryAllocator DAT_14382a4c8;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4c8; }
};

template <class T, class Allocator>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    ~hkArray()
    {
        _clearAndDeallocate(Allocator().get(this));
    }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkMemUtil_memCpy(void* dst, const void* src, int numBytes);

class hkStreamReader;

template <class T>
struct hkRefPtr
{
    T* m_pntr;
};

class hkLoadUtil
{
public:
    void* toAllocation(int* sizeOut, hkMemoryAllocator& mem);
    bool FUN_141a823a0(hkArray<char, hkContainerHeapAllocator>& out);      // hkLoadUtil::toArray

    const char* m_fileName;
    hkRefPtr<hkStreamReader> m_reader;
};

namespace hkMemUtil
{
    void memCpy(void* dst, const void* src, int numBytes);
}

// src: PC_PDB_2019 0x141a82710
void* hkLoadUtil::toAllocation(int* sizeOut, hkMemoryAllocator& mem)
{
    hkArray<char, hkContainerHeapAllocator> temp;
    if (FUN_141a823a0(temp))
    {
        *sizeOut = temp.m_size;
        void* p = mem.blockAlloc(temp.m_size);
        hkMemUtil::memCpy(p, temp.m_data, temp.m_size);
        return p;
    }
    return 0;
}
}   // namespace f4m_141a82710

// @f4 0x141a828e0
namespace f4m_141a828e0 {
// src: PC_PDB_2019 0x141a828e0

// The byte array and the allocator its destructor releases through are not part of the shared
// headers, so only the shapes this function touches are declared here.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

// The temporary allocator singleton the arrays release through.
extern hkContainerTempAllocator DAT_14382a4c8;

template <typename T>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4c8;
            allocator.bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
        }
    }

    T* m_data;               // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

class hkLoadUtil
{
public:
    int toString(char* buf, int bufSize);

    const char* m_fileName;  // 0x00
    void* m_reader;          // 0x08
};

namespace hkMemUtil
{
void memCpy(void* dst, const void* src, int numBytes);
}

// Reads the whole file into the given array.
bool FUN_141a823a0(hkLoadUtil* loadUtil, hkArray<char>& contents);

int hkLoadUtil::toString(char* buf, int bufSize)
{
    hkArray<char> temp;
    if (FUN_141a823a0(this, temp))
    {
        int length = bufSize - 1;
        if (temp.m_size < length)
            length = temp.m_size;

        hkMemUtil::memCpy(buf, temp.m_data, length);
        buf[length] = 0;
        return length;
    }
    return 0;
}
}   // namespace f4m_141a828e0
