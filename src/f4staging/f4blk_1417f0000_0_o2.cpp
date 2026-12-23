// src/f4staging/f4blk_1417f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1417f0000
namespace f4m_1417f0000 {
// Havok memory allocator interface.  src: Havok SDK (vtable order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok SDK
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok SDK (hkArray layout and flags)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;              // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: Havok SDK
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// src: Havok SDK
class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_memSizeAndFlags;  // 08
    short          m_referenceCount;   // 0A
};

class hkStreamReader;

// src: PC_PDB_2019 (hkParserBuffer::~hkParserBuffer is virtual)
class hkParserBuffer : public hkReferencedObject
{
public:
    virtual ~hkParserBuffer() throw();

    hkArray<char>   m_buffer;       // 10
    hkStreamReader* m_reader;       // 20
    int             m_pos;          // 28
    int             m_lexemeStart;  // 2C
    int             m_row;          // 30
    int             m_col;          // 34
    int             m_lexemeRow;    // 38
    int             m_lexemeCol;    // 3C
    int             m_bufferSize;   // 40
};

// src: Havok SDK
class hkXmlLexAnalyzer : public hkReferencedObject
{
public:
    hkParserBuffer m_buffer;  // 10
};

// src: Havok SDK
struct hkStringMapOperations
{
};

// src: PC_PDB_2019 (callee name)
template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    ~hkCachedHashMap() throw();

    void* m_elem;     // 00
    int   m_numElems; // 08
    int   m_hashMod;  // 0C
    bool  m_ownsElems; // 10
};

// src: Havok SDK
template <class V, class Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 (layout)
class __declspec(novtable) hkXmlStreamParser : public hkReferencedObject
{
public:
    struct SubString
    {
        int m_start;
        int m_end;
    };

    enum Token
    {
        TOKEN_ERROR
    };

    virtual ~hkXmlStreamParser() throw();

    hkStringMap<int, hkContainerHeapAllocator>               m_attribMap;   // 10
    hkArray<const char*, hkContainerHeapAllocator>           m_keys;        // 28
    hkArray<char, hkContainerHeapAllocator>                  m_keyStorage;  // 38
    hkXmlLexAnalyzer                                         m_lex;         // 48
    hkArray<SubString, hkContainerHeapAllocator>             m_lexemes;     // A0
    Token                                                    m_token;       // B0
};

// src: PC_PDB_2019 0x1417f0000
hkXmlStreamParser::~hkXmlStreamParser() throw()
{
}
}   // namespace f4m_1417f0000

// @f4 0x1417f0100
namespace f4m_1417f0100 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1417f0100(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_1417f0100

// @f4 0x1417f0130
namespace f4m_1417f0130 {
extern uint32_t DAT_145b02960;

struct ThreadData_1417f0130
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1417f0130
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void FUN_1417f0130(void* object)
{
    if (object != 0)
    {
        ThreadData_1417f0130* threadData = (ThreadData_1417f0130*)TlsGetValue(DAT_145b02960);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1417f0130*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_1417f0130

// @f4 0x1417f0190
namespace f4m_1417f0190 {
struct RefCounted_1417f0190
{
    virtual void unk00(int flags) = 0;

    uint16_t weakCount;        
    uint32_t strongCount;      
};

struct Handle_1417f0190
{
    RefCounted_1417f0190* ptr;
};

void FUN_1417f0190(Handle_1417f0190* dest, Handle_1417f0190* source)
{
    RefCounted_1417f0190* incoming = source->ptr;
    if (incoming != 0)
    {
        ++incoming->weakCount;
        ++incoming->strongCount;
    }

    RefCounted_1417f0190* previous = dest->ptr;
    if (previous != 0)
    {
        previous->weakCount += (uint16_t)0xffff;
        if (--previous->strongCount == 0)
            previous->unk00(1);
    }

    dest->ptr = source->ptr;
}
}   // namespace f4m_1417f0190

// @f4 0x1417f0200
namespace f4m_1417f0200 {
// src: PC_PDB_2019 0x1417f0200
// hkSubString::operator!=

class hkBool
{
public:
    hkBool()
        : m_bool(0)
    {
    }

    hkBool(bool value)
        : m_bool(value ? 1 : 0)
    {
    }

    operator bool() const
    {
        return m_bool != 0;
    }

private:
    char m_bool;    // 0x00
};

class hkSubString
{
public:
    hkBool operator==(const char* rhs) const;
    hkBool operator!=(const char* rhs) const;

private:
    const char* m_start;    // 0x00
    const char* m_end;      // 0x08
};

hkBool hkSubString::operator!=(const char* rhs) const
{
    return !(*this == rhs);
}
}   // namespace f4m_1417f0200

// @f4 0x1417f0230
namespace f4m_1417f0230 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*);
};


void* FUN_1417f0230(Object* apArg1, void* apArg2)
{
    apArg1->m0->vf3(apArg2);
    return apArg2;
}
}   // namespace f4m_1417f0230

// @f4 0x1417f0250
namespace f4m_1417f0250 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1417eff40(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_1417f0250(void* self, uint32_t flags) {
    FUN_1417eff40(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_1417f0250

// @f4 0x1417f02a0
namespace f4m_1417f02a0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1417f02a0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417f02a0

// @f4 0x1417f0300
namespace f4m_1417f0300 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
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

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1417f0300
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

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

typedef unsigned short hkUint16;
typedef int hkInt32;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    void removeExternalReference() const
    {
        m_externalCount--;
        removeReference();
    }

    mutable hkUint16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataObject
{
public:
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    hkDataObjectImpl* m_impl;
};

template void hkArrayBase<hkDataObject>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1417f0300

// @f4 0x1417f03a0
namespace f4m_1417f03a0 {
// src: PC_PDB_2019 0x1417f03a0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkDataClass
{
	namespace Cinfo
	{
		struct Member
		{
			char m_pad[24];
		};
	}
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417f03a0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkDataClass::Cinfo::Member>;
}   // namespace f4m_1417f03a0

// @f4 0x1417f03f0
namespace f4m_1417f03f0 {
void FUN_1417ef610(void*, void*);

void* FUN_1417f03f0(void* apArg1, void* apArg2)
{
    FUN_1417ef610(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417f03f0

// @f4 0x1417f0410
namespace f4m_1417f0410 {
void FUN_1417ef7b0(void*, void*);

void* FUN_1417f0410(void* apArg1, void* apArg2)
{
    FUN_1417ef7b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417f0410

// @f4 0x1417f0430
namespace f4m_1417f0430 {
struct QwordArray_1417f92d0;

struct RefCounted_1417f0430 {
    uint64_t unk00;      
    uint16_t refCount16; 
    uint32_t refCount32; 
};

struct PtrArray_1417f0430 {
    RefCounted_1417f0430** items; 
    int32_t size;                 
    uint32_t capacityBits;        
};
void FUN_1414d7200(void*,QwordArray_1417f92d0*,uint32_t);

void FUN_1417f0430(PtrArray_1417f0430* array, void* lock, RefCounted_1417f0430** source)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, (QwordArray_1417f92d0*)array, 8);

    RefCounted_1417f0430** slot = &array->items[array->size];
    if (slot != 0)
    {
        RefCounted_1417f0430* value = *source;
        *slot = value;
        if (value != 0)
        {
            ++value->refCount16;
            ++value->refCount32;
        }
    }
    ++array->size;
}
}   // namespace f4m_1417f0430

// @f4 0x1417f04a0
namespace f4m_1417f04a0 {
struct RefCounted_1417f04a0 {
    virtual void unk00(int flags) = 0;
    uint16_t refCount16;    
    uint16_t unk0a;
    long refCount;          
};

struct Object_1417f04a0 {
    void* obj;              
    uint32_t unk08;         
    uint32_t unk0c;
};

struct Entry2_1417f04a0 {
    void* obj;              
    uint64_t unk08;
};

struct Owner_1417f04a0 {
    RefCounted_1417f04a0* shared;   
    Object_1417f04a0* entries;       
    int32_t entryCount;             
    uint32_t unk14;
    Entry2_1417f04a0* entries2;     
    int32_t entry2Count;            
};

void FUN_1417f04a0(Owner_1417f04a0* owner)
{
    int i = 0;
    for (; i < owner->entryCount; i++) {
        RefCounted_1417f04a0* shared = owner->shared;
        if (shared) {
            ++shared->refCount16;
            ++shared->refCount;
        }
        Object_1417f04a0* entry = &owner->entries[i];
        void* obj = entry->obj;
        void** vtable = *(void***)obj;
        ((void(__fastcall*)(void*, uint32_t, RefCounted_1417f04a0*))vtable[0xb0 / 8])(obj, entry->unk08, shared);
        if (shared) {
            --shared->refCount16;
            if (--shared->refCount == 0)
                shared->unk00(1);
        }
    }

    for (int j = 0; j < owner->entry2Count; j++) {
        Entry2_1417f04a0* entry = &owner->entries2[j];
        void* obj = entry->obj;
        void** vtable = *(void***)obj;
        ((void(__fastcall*)(void*, uint64_t, RefCounted_1417f04a0*))vtable[0xb8 / 8])(obj, entry->unk08, owner->shared);
    }
}
}   // namespace f4m_1417f04a0

// @f4 0x1417f0590
namespace f4m_1417f0590 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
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

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x1417f0590
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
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

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

typedef unsigned short hkUint16;
typedef int hkInt32;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    void removeExternalReference() const
    {
        m_externalCount--;
        removeReference();
    }

    mutable hkUint16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataObject
{
public:
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    hkDataObjectImpl* m_impl;
};

template void hkArrayBase<hkDataObject>::clear();
}   // namespace f4m_1417f0590

// @f4 0x1417f06c0
namespace f4m_1417f06c0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

// src: PC_PDB_2019 0x1417f06c0
template <>
void hkArray<const char*, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_1417f06c0

// @f4 0x1417f0720
namespace f4m_1417f0720 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f0720)

struct hkMemoryAllocator_1417f0720 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f0720 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417f0720 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f0720*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f0720<Elem_1417f0720>;
}   // namespace f4m_1417f0720

// @f4 0x1417f0780
namespace f4m_1417f0780 {
// src: PC_PDB_2019 0x1417f0780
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

class DataObject
{
public:
	virtual void DeleteThis(int aFlags);

	unsigned short m_refCount;
	unsigned short m_refPad;
	int m_uiCount;
};

class RefPtr_1417f0780
{
public:
	DataObject* m_p;

	~RefPtr_1417f0780()
	{
		DataObject* p = m_p;
		if (p != 0)
		{
			--p->m_refCount;
			if (--p->m_uiCount == 0)
				p->DeleteThis(1);
		}
	}
};

template <typename T, typename A>
class hkArrayOut_1417f0780
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut_1417f0780();
};

// src: PC_PDB_2019 0x1417f0780
template <typename T, typename A>
hkArrayOut_1417f0780<T, A>::~hkArrayOut_1417f0780()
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
template hkArrayOut_1417f0780<RefPtr_1417f0780, hkContainerHeapAllocator>::~hkArrayOut_1417f0780();
}   // namespace f4m_1417f0780

// @f4 0x1417f0820
namespace f4m_1417f0820 {
class hkTypeManager
{
public:
    class Type;
};

class hkDataClass
{
public:
    struct Cinfo
    {
        struct Member
        {
            const char* name;
            hkTypeManager::Type* type;
            const void* valuePtr;
        };
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1417f0820
template <>
hkDataClass::Cinfo::Member& hkArray<hkDataClass::Cinfo::Member, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkDataClass::Cinfo::Member));
    return m_data[m_size++];
}
}   // namespace f4m_1417f0820

// @f4 0x1417f08f0
namespace f4m_1417f08f0 {
extern char DAT_14382a4d0;

void* FUN_1417c8ad0(void* context);
void FUN_1417c90b0(void* context, bool* flag, void* value);
void* FUN_141654ea0(void* source, uint8_t* data);
void FUN_1417c8ee0(void* context, void* value, int64_t index);
void* FUN_1417c8d60(void* context, void* value);
void FUN_1417c93d0(void* context, void* value, int64_t index);

void* FUN_1417f08f0(void* context, void* source, int index)
{
    bool flag;
    void* ctx = context;
    void* src = source;
    void* result;
    void* value = FUN_1417c8ad0(ctx);
    FUN_1417c90b0(ctx, &flag, value);
    if (!flag)
    {
        result = FUN_141654ea0(src, reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
        FUN_1417c8ee0(ctx, result, index);
    }
    else
    {
        result = FUN_1417c8d60(ctx, value);
        FUN_1417c93d0(ctx, value, index);
    }
    return result;
}
}   // namespace f4m_1417f08f0

// @f4 0x1417f09a0
namespace f4m_1417f09a0 {
void FUN_1417c90b0(void*, void*);

void* FUN_1417f09a0(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1417f09a0

// @f4 0x1417f09d0
namespace f4m_1417f09d0 {
struct QwordArray_1417f92d0;

struct RefCounted_1417f09d0 {
    uint64_t unk00;      
    uint16_t refCount16; 
    uint32_t refCount32; 
};

struct RefArray_1417f09d0 {
    RefCounted_1417f09d0** items; 
    int32_t size;                 
    uint32_t sizeAndFlags;        
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_1417f92d0*,uint32_t);

void FUN_1417f09d0(RefArray_1417f09d0* array, RefCounted_1417f09d0** source)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (QwordArray_1417f92d0*)array, 8);

    RefCounted_1417f09d0** slot = &array->items[array->size];
    if (slot != 0)
    {
        RefCounted_1417f09d0* object = *source;
        *slot = object;
        if (object != 0)
        {
            ++object->refCount16;
            ++object->refCount32;
        }
    }
    ++array->size;
}
}   // namespace f4m_1417f09d0

// @f4 0x1417f0a40
namespace f4m_1417f0a40 {
struct QwordArray_1417f92d0;

struct PairEntry_1417f0a40
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairArray_1417f0a40
{
    PairEntry_1417f0a40* data;
    int32_t size;
    uint32_t capacityBits;
};

struct PairArrayOwner_1417f0a40
{
    uint32_t unk00;
    uint32_t unk04;
    PairArray_1417f0a40 array;
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_1417f92d0*,uint32_t);

void FUN_1417f0a40(PairArrayOwner_1417f0a40* owner, const PairEntry_1417f0a40* entry)
{
    PairArray_1417f0a40* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (QwordArray_1417f92d0*)array, 0x10);

    PairEntry_1417f0a40* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1417f0a40

// @f4 0x1417f0aa0
namespace f4m_1417f0aa0 {
struct QwordArray_1417f92d0;

struct PairEntry_1417f0aa0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairArray_1417f0aa0
{
    PairEntry_1417f0aa0* data;
    int32_t size;
    uint32_t capacityBits;
};

struct PairArrayOwner_1417f0aa0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    PairArray_1417f0aa0 array;
};

extern char DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_1417f92d0*,uint32_t);

void FUN_1417f0aa0(PairArrayOwner_1417f0aa0* owner, const PairEntry_1417f0aa0* entry)
{
    PairArray_1417f0aa0* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (QwordArray_1417f92d0*)array, 0x10);

    PairEntry_1417f0aa0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_1417f0aa0

// @f4 0x1417f0b40
namespace f4m_1417f0b40 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1417f0b40 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1417f0b40 {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417f0b40
template <>
void hkArray<Elem_1417f0b40, Alloc_1417f0b40>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417f0b40::get(), this, newCap, static_cast<int>(sizeof(Elem_1417f0b40)));
    }
    m_size = n;
}
}   // namespace f4m_1417f0b40

// @f4 0x1417f0ce0
namespace f4m_1417f0ce0 {
extern char DAT_140000000[];

int FUN_141935b60();

struct HavokTypeInfo
{
    int m_type;
    unsigned char pad04[4];
    HavokTypeInfo* m_target;
};

namespace
{

// src: PC_PDB_2019 0x1417f0ce0
const char* nameFromType(const HavokTypeInfo& type)
{
    switch (type.m_type)
    {
    case 1:
        return "void";
    case 2:
        return "byte";
    case 4:
        return "int";
    case 3:
        return "real";
    case 5:
        return "string";
    case 7:
        return "ref";
    case 6:
        return "struct";
    case 9:
        if (type.m_target->m_type != 3)
            return nullptr;
        switch (FUN_141935b60())
        {
        case 4:
            return "vec4";
        case 8:
            return "vec8";
        case 12:
            return "vec12";
        case 16:
            return "vec16";
        default:
            return nullptr;
        }
    default:
        return nullptr;
    }
}

}
}   // namespace f4m_1417f0ce0

// @f4 0x1417f0de0
namespace f4m_1417f0de0 {
// src: PC_PDB_2019 0x1417f0de0

namespace
{
    // The member types the XML tagfile writer can be handed.
    enum TagfileType
    {
        TYPE_BOOL = 1,
        TYPE_CHAR,
        TYPE_INT8,
        TYPE_INT16,
        TYPE_INT32,
        TYPE_INT64,
        TYPE_REAL
    };

    // How many values of a type fit on one line before the writer wraps.
    int calcWrapMod(const TagfileType& type)
    {
        switch (type)
        {
        case TYPE_BOOL:
            return 32;
        case TYPE_CHAR:
            return 16;
        case TYPE_INT8:
            return 8;
        case TYPE_INT16:
            return 8;
        case TYPE_INT32:
            return 1;
        case TYPE_INT64:
            return -1;
        case TYPE_REAL:
            return 1;
        }

        return 1;
    }
}
}   // namespace f4m_1417f0de0
