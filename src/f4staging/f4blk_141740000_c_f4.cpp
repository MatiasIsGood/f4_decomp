// src/f4staging/f4blk_141740000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x14174c720
namespace f4m_14174c720 {
// src: PC_PDB_2019 0x14174c720
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr() throw();
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem_14174c720
{
	hkStringPtr m_a;
	hkStringPtr m_b;
	RefHolder m_ref;
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14174c720
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem_14174c720, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14174c720

// @f4 0x14174c860
namespace f4m_14174c860 {
// hkRootLevelContainer holds a heap array of named variants. // src: PDB 1.10.155
class hkRootLevelContainer
{
public:
    class NamedVariant
    {
    public:
        hkStringPtr m_name;      // src: PDB 1.10.155
        hkStringPtr m_className; // src: PDB 1.10.155
        hkRefVariant m_variant;  // src: PDB 1.10.155
    };

    hkArray<NamedVariant, hkContainerHeapAllocator> m_namedVariants; // src: PDB 1.10.155
};

void* FUN_14174c860(hkRootLevelContainer* object, unsigned int flags)
{
    object->m_namedVariants.clearAndDeallocate();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(object, sizeof(hkRootLevelContainer));
    }
    return object;
}
}   // namespace f4m_14174c860

// @f4 0x14174cde0
namespace f4m_14174cde0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    hkReferencedObject() throw() : m_refAndSize(0xffff0001) {}
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkStreamWriter : public hkReferencedObject
{
public:
    hkStreamWriter() throw() {}
};

class hkMemoryTrack;

class hkMemoryTrackStreamWriter : public hkStreamWriter
{
public:
    enum Mode { TRACK_BORROWED = 1 };
    hkMemoryTrackStreamWriter(hkMemoryTrack* track, int mode) throw() : m_track(track), m_mode(mode) {}
    virtual ~hkMemoryTrackStreamWriter();

    void* operator new(size_t, void* p) throw() { return p; }

    hkMemoryTrack* m_track;     // 0x10
    int m_mode;                 // 0x18
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr() throw() : m_pntr(0) {}
    void setAndDontIncrementRefCount(T* p)
    {
        T* old = m_pntr;
        if (old && old != p)
            old->removeReference();
        m_pntr = p;
    }
    T* m_pntr;
};

class hkOstream : public hkReferencedObject
{
public:
    hkOstream(hkMemoryTrack* buf);
    virtual ~hkOstream();

    hkRefPtr<hkStreamWriter> m_writer;      // 0x10
};

// src: PC_PDB_2019 0x14174cde0
hkOstream::hkOstream(hkMemoryTrack* buf)
{
    void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkMemoryTrackStreamWriter));
    hkMemoryTrackStreamWriter* writer = mem ? new (mem) hkMemoryTrackStreamWriter(buf, hkMemoryTrackStreamWriter::TRACK_BORROWED) : 0;
    hkStreamWriter* old = m_writer.m_pntr;
    if (old && old != writer)
        old->removeReference();
    m_writer.m_pntr = writer;
}
}   // namespace f4m_14174cde0
