// src/f4staging/f4blk_1417c0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1417cd830
namespace f4m_1417cd830 {
class hkDataWorldDict;

struct hkTypeManager
{
    struct Type;
};

struct MemberInfo_1417cd830
{
    char pad[0x20];
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    int m_pad;                          // 0x0C
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    hkDataArrayImpl() throw()
    {
        m_pad = 0;
        m_referenceCount = 0;
        m_memSizeAndFlags = 0xFFFF;
    }
};

template <class T>
struct hkArrayBase
{
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() throw() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;                          // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0C
};

class hkDataClassImpl
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual int getNumMembers() const;     // 0x48
    int pad08;
    mutable int m_referenceCount;          // 0x0C
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo : MemberInfo_1417cd830 {};

    const MemberInfo& getMemberInfo(int index) const
    {
        int local = index - getNumMembers();
        const hkDataClassDict* c = this;
        do
        {
            local += c->m_memberInfo.m_size;
            if (local >= 0)
                return c->m_memberInfo.m_data[local];
            c = c->m_parent;
        } while (c);
        return m_memberInfo.m_data[-1];
    }

    char pad010[0x28 - 0x10];
    hkDataClassDict* m_parent;                     // 0x28
    char pad030[0x40 - 0x30];
    hkArrayBase<MemberInfo> m_memberInfo;          // 0x40
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(T* p)
    {
        if (p)
            ++p->m_referenceCount;
        m_pntr = p;
    }
    T* m_pntr;
};

class StructArrayImplementation : public hkDataArrayImpl
{
public:
    StructArrayImplementation(hkDataWorldDict* world, hkTypeManager::Type* type, const hkDataClassDict* klass, int size);
    virtual ~StructArrayImplementation() throw();
    int _addMember(const hkDataClassDict::MemberInfo& info, int size);

    hkArrayBase<char[0x20]> m_memberData;       // 0x10
    hkRefPtr<const hkDataClassDict> m_class;    // 0x20
    hkTypeManager::Type* m_type;                // 0x28
    int m_size;                                 // 0x30
    hkDataWorldDict* m_world;                   // 0x38
};

class hkDataWorldDict
{
public:
    class ObjectTracker
    {
    public:
        void trackStructArray(hkDataArrayImpl* array);
    };

    char pad00[0x10];
    ObjectTracker* m_tracker;           // 0x10
};

// src: PC_PDB_2019 0x1417cd830
StructArrayImplementation::StructArrayImplementation(hkDataWorldDict* world, hkTypeManager::Type* type, const hkDataClassDict* klass, int size)
    : m_class(klass), m_type(type), m_size(size), m_world(world)
{
    for (int i = 0; i < m_class.m_pntr->getNumMembers(); i++)
        _addMember(m_class.m_pntr->getMemberInfo(i), m_size);
    m_world->m_tracker->trackStructArray(this);
}
}   // namespace f4m_1417cd830

// @f4 0x1417cdbf0
namespace f4m_1417cdbf0 {
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);  // 20
};

template <class T>
struct hkArrayBase
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = (int)0x80000000
	};

	void _clearAndDeallocate(hkMemoryAllocator& a_alloc)
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
			a_alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T*      m_data;              // 00
	int32_t m_size;              // 08
	int32_t m_capacityAndFlags;  // 0C
};

struct hkDataWorldNative
{
	uint8_t            unk00[0x18];
	hkMemoryAllocator* m_allocator;  // 18
};

class hkDataRefCounted  // src: RTTI
{
public:
	virtual ~hkDataRefCounted() {}

	uint32_t m_count;  // 08
	uint32_t pad0C;    // 0C
};

class hkDataArrayImpl : public hkDataRefCounted  // src: RTTI
{
};

template <class T>
class BasicArrayImplementation : public hkDataArrayImpl  // src: RTTI
{
public:
	virtual ~BasicArrayImplementation();

	hkArrayBase<T>     m_data;   // 10
	hkDataWorldNative* m_world;  // 20
};

// src: RTTI (BasicArrayImplementation<float>) - destructor
template <>
BasicArrayImplementation<float>::~BasicArrayImplementation()
{
	m_data._clearAndDeallocate(*m_world->m_allocator);
}
}   // namespace f4m_1417cdbf0

// @f4 0x1417cdc50
namespace f4m_1417cdc50 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkDataWorld {
    uint8_t unk_00[0x18];
    hkMemoryAllocator* allocator;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}
    uint8_t unk_08[0x08];
};

// src: RTTI
template <typename T>
class BasicArrayImplementation : public hkDataRefCounted {
public:
    virtual ~BasicArrayImplementation();

    hkArrayBase<T> m_array;
    hkDataWorld* m_world;
};

template <>
BasicArrayImplementation<char*>::~BasicArrayImplementation() {
    m_array.clearAndDeallocate(*m_world->allocator);
}
}   // namespace f4m_1417cdc50
