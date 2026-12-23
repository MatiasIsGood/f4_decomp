// src/f4staging/f4blk_141f90000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>

// @f4 0x141f9f740
namespace f4m_141f9f740 {
// Havok 2014.1 hkaAnimatedReferenceFrame.h
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
	public:
		enum hkaReferenceFrameTypeEnum
		{
			REFERENCE_FRAME_UNKNOWN,
			REFERENCE_FRAME_DEFAULT,
			REFERENCE_FRAME_PARAMETRIC
		};

		inline hkaAnimatedReferenceFrame( hkaReferenceFrameTypeEnum frameType ) : m_frameType(frameType) { }

		virtual void getReferenceFrame(hkReal time, hkQsTransformf& motionOut) const = 0;
		virtual void getDeltaReferenceFrame( hkReal time, hkReal nextTime, int loops, hkQsTransformf& deltaMotionOut, hkReal cropStartAmount, hkReal cropEndAmount ) const = 0;
		virtual hkReal getDuration() const = 0;

	public:
		hkEnum< hkaReferenceFrameTypeEnum, hkInt8 > m_frameType;
};

// Havok 2014.1 hkaDefaultAnimatedReferenceFrame.h
class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
	public:
		hkaDefaultAnimatedReferenceFrame( hkaReferenceFrameTypeEnum frameType = REFERENCE_FRAME_DEFAULT ) : hkaAnimatedReferenceFrame( frameType ) {}

		virtual void getReferenceFrame (hkReal time, hkQsTransformf& motionOut) const;
		virtual void getDeltaReferenceFrame( hkReal time, hkReal nextTime, int loops, hkQsTransformf& output, hkReal cropStartAmount, hkReal cropEndAmount ) const;
		virtual hkReal getDuration() const;

	public:
		hkVector4f m_up;
		hkVector4f m_forward;
		hkReal m_duration;
		hkArray< hkVector4f > m_referenceFrameSamples;
};

// Havok 2014.1 hkaParameterizedReferenceFrame.h
class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
	public:
		hkaParameterizedReferenceFrame( const hkaDefaultAnimatedReferenceFrame* baseReferenceFrame ) { static_cast<hkaDefaultAnimatedReferenceFrame&>(*this) = *baseReferenceFrame; m_frameType = REFERENCE_FRAME_PARAMETRIC; }
		virtual ~hkaParameterizedReferenceFrame() {}

		virtual void getParameters( hkVector4f& outParamVec ) const = 0;
		virtual hkReal getDistanceCovered() const = 0;
};

// Havok 2014.1 hkaParameterizeAnimationUtil.h
class hkaParameterizeAnimationUtil
{
	public:
		static void __cdecl computeMovementDisplacement( const hkaAnimatedReferenceFrame* referenceFrame, hkVector4fParameter rotationAxis, hkVector4f& outDirection );
};

// Havok 2014.1 hkaDirectionalReferenceFrame.h
class hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame
{
	public:
		hkaDirectionalReferenceFrame( const hkaDefaultAnimatedReferenceFrame* baseReferenceFrame );

		virtual void getParameters( hkVector4f& outParamVec ) const;
		virtual hkReal getDistanceCovered() const;

	public:
		hkVector4f m_movementDir;
};

// src: PC_PDB_2019 0x141f9f740
hkaDirectionalReferenceFrame::hkaDirectionalReferenceFrame( const hkaDefaultAnimatedReferenceFrame* baseReferenceFrame )
	: hkaParameterizedReferenceFrame( baseReferenceFrame )
{
	hkaParameterizeAnimationUtil::computeMovementDisplacement( baseReferenceFrame, baseReferenceFrame->m_up, m_movementDir );
}
}   // namespace f4m_141f9f740

// @f4 0x141f9fc20
namespace f4m_141f9fc20 {
// src: PC_PDB_2019 0x141f9fc20
// hkaDirectionalReferenceFrame's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
}

class hkContainerHeapAllocator
{
public:
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return DAT_14382a4d0;
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Element141f9fc20
{
    uint8_t unk00[0x10];
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkaParameterizedReferenceFrame : public hkReferencedObject
{
public:
    virtual ~hkaParameterizedReferenceFrame() {}

    uint8_t unk10[0x48 - 0x10];
    hkArray<Element141f9fc20, hkContainerHeapAllocator> m_array;
};

class __declspec(novtable) hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    virtual ~hkaDirectionalReferenceFrame() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkaDirectionalReferenceFrame) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* FUN_141f9fc20(unsigned int auiFlags);

    uint8_t unk58[0x70 - 0x58];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkaDirectionalReferenceFrame::FUN_141f9fc20(unsigned int auiFlags)
{
    this->hkaDirectionalReferenceFrame::~hkaDirectionalReferenceFrame();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_141f9fc20

// @f4 0x141f9fcf0
namespace f4m_141f9fcf0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int) = 0;
    virtual void blockFree(void*, int) = 0;
    virtual void* bufAlloc(int&) = 0;
    virtual void bufFree(void*, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&DAT_14382a4d0);
}

class hkBool
{
public:
    unsigned char m_bool;
    __forceinline hkBool() {}
    __forceinline hkBool(bool value) : m_bool(value) {}
    __forceinline hkBool(const hkBool& other) : m_bool(other.m_bool) {}
    __forceinline void operator=(bool value) { m_bool = value; }
    __forceinline void operator=(const hkBool& other) { m_bool = other.m_bool; }
    __forceinline operator bool() const { return m_bool != 0; }
};

enum hkResultEnum { HK_SUCCESS, HK_FAILURE };

struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum result) : m_enum(result) {}
    int m_enum;
};

namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
template<> struct hkIsPodType<char>
{
    typedef hkTrait::TraitBool<true> type;
};
template<> struct hkIsPodType<float>
{
    typedef hkTrait::TraitBool<true> type;
};
class hkMatrix4f;
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator&, void*, int, int);
    template<class T> static __forceinline void constructWithValue(T* data, int count,
        const T& value, hkTrait::TraitBool<true>)
    {
        for (long long index = count; index > 0; --index)
            *data++ = value;
    }
    template<class T> static __forceinline void constructWithValue(T* data, int count,
        const T& value, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T(value);
    }
    template<class T> static __forceinline void destruct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void construct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void destruct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
    template<class T> static __forceinline void construct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T;
    }
    template<class T> static __forceinline void constructWithArray(T* destination, int count, const T* source, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (destination + index) T(source[index]);
    }
};

class __declspec(novtable) hkBaseObject
{
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject();
    virtual const hkClass* getClassType() const;
protected:
    virtual void deleteThisReferencedObject() const;
public:
    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }

};

template<class T>
class hkRefPtr
{
public:
    T* m_ptr;
    __forceinline hkRefPtr() : m_ptr(0) {}
    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_ptr) other.m_ptr->addReference();
        m_ptr = other.m_ptr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_ptr) m_ptr->removeReference();
        m_ptr = 0;
    }
    __forceinline T* operator->() const { return m_ptr; }
    __forceinline T* val() const { return m_ptr; }

    __forceinline void operator=(T* pointer)
    {
        if (pointer) pointer->addReference();
        if (m_ptr) m_ptr->removeReference();
        m_ptr = pointer;
    }
};

template<class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase(hkMemoryAllocator& allocator, int size, const T& value)
    {
        int capacity = size;
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = 0x80000000;
        T* data;
        if (size != 0)
        {
            int bytes = size * static_cast<int>(sizeof(T));
            data = static_cast<T*>(allocator.bufAlloc(bytes));
            capacity = bytes / static_cast<int>(sizeof(T));
        }
        else
            data = 0;
        this->m_data = data;
        this->m_size = size;
        this->m_capacityAndFlags = capacity ? capacity : 0x80000000;
        hkArrayUtil::constructWithValue(data, size, value, typename hkIsPodType<T>::type());
        }

    __forceinline hkArrayBase(T* data, int size, int capacity) : m_data(data), m_size(size), m_capacityAndFlags(capacity) {}

    __forceinline hkResult _reserve(hkMemoryAllocator& allocator, int capacity)
    {
        int currentCapacity = m_capacityAndFlags & 0x3fffffff;
        if (currentCapacity < capacity)
        {
            int newCapacity = capacity < currentCapacity * 2 ? currentCapacity * 2 : capacity;
            return hkArrayUtil::_reserve(allocator, this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline hkResult _reserveExactly(hkMemoryAllocator& allocator, int capacity)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < capacity)
            return hkArrayUtil::_reserve(allocator, this, capacity, sizeof(T));
        return HK_SUCCESS;
    }

    __forceinline void setSizeUnchecked(int size)
    {
        typedef typename hkIsPodType<T>::type Trait;
        hkArrayUtil::destruct(m_data + size, m_size - size, Trait());
        hkArrayUtil::construct(m_data + m_size, size - m_size, Trait());
        m_size = size;
    }

    __forceinline void _setSize(hkMemoryAllocator& allocator, int size)
    {
        _reserve(allocator, size);
        setSizeUnchecked(size);
    }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }

    void _append(hkMemoryAllocator&, const T*, int);

    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline int getSize() const { return m_size; }
    __forceinline T& operator[](int index) { return m_data[index]; }
    __forceinline const T& operator[](int index) const { return m_data[index]; }

    static __forceinline void copy(T* destination, const T* source, int count)
    {
        for (int index = 0; index < count; ++index)
            destination[index] = source[index];
    }

protected:
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator,
        const hkArrayBase& other, hkTrait::TraitBool<true>)
    {
        clear();
        _append(allocator, other.m_data, other.m_size);
        return *this;
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase& other, hkTrait::TraitBool<false> trait)
    {
        int newSize = other.m_size;
        int oldSize = m_size;
        int commonSize = newSize;
        if (commonSize > oldSize) commonSize = oldSize;
        if ((m_capacityAndFlags & 0x3fffffff) < newSize)
            _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, trait);
        copy(m_data, other.m_data, commonSize);
        hkArrayUtil::constructWithArray(m_data + commonSize, newSize - commonSize, other.m_data + commonSize, trait);
        m_size = newSize;
        return *this;
    }
};


template<class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray() : hkArrayBase<T>(0, 0, 0x80000000) {}
    __forceinline hkArray(int size, const T& value) : hkArrayBase<T>(Allocator::get(this), size, value) {}
    __forceinline hkResult reserve(int size)
    {
        return hkArrayBase<T>::_reserve(Allocator::get(this), size);
    }
    __forceinline hkResult reserveExactly(int size)
    {
        return hkArrayBase<T>::_reserveExactly(Allocator::get(this), size);
    }
    __forceinline void setSize(int size)
    {
        hkArrayBase<T>::_setSize(Allocator::get(this), size);
    }
    __forceinline hkArray& operator=(const hkArray& other)
    {
        this->copyFromArray(Allocator::get(this), other, typename hkIsPodType<T>::type());
        return *this;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            Allocator::get(this).bufFree(this->m_data,
                (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }

};


namespace hkString
{
    int strLen(const char*);
    void strCpy(char*, const char*);
}

class hkaFootstepAnalysisInfo : public hkReferencedObject
{
public:
    hkArray<char> m_name;
    hkArray<char> m_nameStrike;
    hkArray<char> m_nameLift;
    hkArray<char> m_nameLock;
    hkArray<char> m_nameUnlock;
    hkArray<float> m_minPos;
    hkArray<float> m_maxPos;
    hkArray<float> m_minVel;
    hkArray<float> m_maxVel;
    hkArray<float> m_allBonesDown;
    hkArray<float> m_anyBonesDown;
    float m_posTol;
    float m_velTol;
    float m_duration;
    hkaFootstepAnalysisInfo(int n, float duration, float posTol, float velTol,
        const char* name, const char* nameStrike, const char* nameLift,
        const char* nameLock, const char* nameUnlock);
    virtual ~hkaFootstepAnalysisInfo();
};
static_assert(sizeof(hkaFootstepAnalysisInfo) == 208, "hkaFootstepAnalysisInfo size");

// src: PC_PDB_2019 0x141f9fcf0
hkaFootstepAnalysisInfo::hkaFootstepAnalysisInfo(int n, float duration, float posTol, float velTol,
    const char* name, const char* nameStrike, const char* nameLift,
    const char* nameLock, const char* nameUnlock)
    : m_minPos(n, 3.40282e38f), m_maxPos(n, -3.40282e38f),
      m_minVel(n, 3.40282e38f), m_maxVel(n, -3.40282e38f),
      m_allBonesDown(n, 0.0f), m_anyBonesDown(n, 1.0f),
      m_posTol(posTol), m_velTol(velTol), m_duration(duration)
{
    m_name.setSize(hkString::strLen(name) + 1);
    hkString::strCpy(m_name.begin(), name);
    m_nameStrike.setSize(hkString::strLen(nameStrike) + 1);
    hkString::strCpy(m_nameStrike.begin(), nameStrike);
    m_nameLift.setSize(hkString::strLen(nameLift) + 1);
    hkString::strCpy(m_nameLift.begin(), nameLift);
    m_nameLock.setSize(hkString::strLen(nameLock) + 1);
    hkString::strCpy(m_nameLock.begin(), nameLock);
    m_nameUnlock.setSize(hkString::strLen(nameUnlock) + 1);
    hkString::strCpy(m_nameUnlock.begin(), nameUnlock);
}
}   // namespace f4m_141f9fcf0
