// src/f4staging/f4blk_141940000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141946120
namespace f4m_141946120 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141946120
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkXmlParser { struct Attribute
{
    hkStringPtr m_string00;
    hkStringPtr m_string08;
};
} 

template void hkArrayBase<hkXmlParser::Attribute>::clear();
}   // namespace f4m_141946120

// @f4 0x141946210
namespace f4m_141946210 {
// src: PC_PDB_2019 0x141946210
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

	~hkStringPtr();
};

namespace hkXmlParser
{
	struct Attribute
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~Attribute() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141946210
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

// src: PC_PDB_2019 0x141946210
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141946210

// @f4 0x141946390
namespace f4m_141946390 {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hkStringPtr {
public:
    hkStringPtr(const hkStringPtr& other);
    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator {};

struct hkXmlParser {
    struct Attribute {
        static void* operator new(size_t, void* p) { return p; }
        static void operator delete(void*, void*) {}
        Attribute(const Attribute& o) : name(o.name), value(o.value) {}
        hkStringPtr name;
        hkStringPtr value;
    };
};

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141946390
template <>
void hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>::pushBack(const hkXmlParser::Attribute& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkXmlParser::Attribute));
    new (m_data + m_size) hkXmlParser::Attribute(e);
    m_size++;
}
}   // namespace f4m_141946390
