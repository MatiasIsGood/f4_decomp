// src/f4staging/f4blk_1417c0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417c9470
namespace f4m_1417c9470 {
class hkStreamReader;

// Havok 2014.1 hkFileSystem.h
class hkFileSystem : public hkReferencedObject
{
public:
    enum OpenFlags
    {
        OPEN_BUFFERED = 1,
        OPEN_TRUNCATE = 2,
        OPEN_DEFAULT_READ = OPEN_BUFFERED,
        OPEN_DEFAULT_WRITE = OPEN_BUFFERED | OPEN_TRUNCATE
    };

    virtual hkRefNew<hkStreamReader> openReader(const char* name, OpenFlags flags = OPEN_DEFAULT_READ) = 0;
};

class hkStreamReader : public hkReferencedObject
{
};

extern hkFileSystem* DAT_145b03138;   // hkSingleton<hkFileSystem>::s_instance (static member name not in the symbol map)

// Havok 2014.1 hkIstream.h
class hkIstream : public hkReferencedObject
{
public:
    hkIstream(const char* fname);

protected:
    hkRefPtr<hkStreamReader> m_streamReader;
};

// Opens the named file through the file system singleton.
// src: PC_PDB_2019 0x1417c9470
hkIstream::hkIstream(const char* fname)
{
    m_streamReader = DAT_145b03138->openReader(fname);
}
}   // namespace f4m_1417c9470

// @f4 0x1417c9c00
namespace f4m_1417c9c00 {
// src: PC_PDB_2019 0x1417c9c00
// hkIstream& hkIstream::operator>>(hkStringPtr& str)
// Original source file: Havok/Common/Base/System/Io/IStream/hkIStream.cpp
//
// Reads one string out of a stream and hands it to the string pointer. The read goes
// through a temporary 128-character string buffer whose storage lives inline on the
// stack, so the block given back on the way out is that buffer.

// The reference-counted string pointer that streamed strings are assigned to.
class hkStringPtr
{
public:
	hkStringPtr& operator=(const char* str);
};

// The memory allocator interface; a block is returned through its fifth virtual.
class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p);
	virtual void* bufAlloc(int& reqSizeInBytes);
	virtual void* bufRealloc(void* p, int& reqSizeInBytes);
	virtual void free(void* p, int numBytes);
};

// The container temp allocator singleton; its vtable is the first word.
extern hkMemoryAllocator DAT_14382a4c8;

// Gives a block back to an allocator that is only known by its interface.
static void freeStringBlock(hkMemoryAllocator& alloc, void* p, int numBytes)
{
	alloc.free(p, numBytes);
}

// The block, the length including the terminator, and the capacity together with its flags.
class hkStringBase
{
public:
	~hkStringBase()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			freeStringBlock(DAT_14382a4c8, m_data, m_capacityAndFlags & 0x3fffffff);
		}
	}

	const char* cString() const { return m_data; }

	char* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// A string with 128 characters of storage of its own, which is what a stream read fills.
class hkStringBuf : public hkStringBase
{
public:
	hkStringBuf()
	{
		m_capacityAndFlags = (int)0x80000080;
		m_size = 1;
		m_data = m_buffer;
		m_buffer[0] = 0;
	}

	char m_buffer[128];
};

class hkIstream
{
public:
	hkIstream& operator>>(hkStringBuf& str);
	hkIstream& operator>>(hkStringPtr& str);
};

hkIstream& hkIstream::operator>>(hkStringPtr& str)
{
	hkStringBuf sb;
	*this >> sb;
	str = sb.cString();
	return *this;
}
}   // namespace f4m_1417c9c00
