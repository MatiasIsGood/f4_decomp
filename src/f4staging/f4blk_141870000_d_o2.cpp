// src/f4staging/f4blk_141870000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14187d000
namespace f4m_14187d000 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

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
    __forceinline void operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    void operator=(const hkbHandle& handle);

    const hkLocalFrame*          m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter*                m_character;
    short                        m_animationBoneIndex;
};

// src: PC_PDB_2019 0x14187d000
void hkbHandle::operator=(const hkbHandle& handle)
{
    m_frame = handle.m_frame;
    m_rigidBody = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
}
}   // namespace f4m_14187d000

// @f4 0x14187d0e0
namespace f4m_14187d0e0 {
extern uint32_t DAT_145b02960;
void FUN_14187ccd0(void* object, uint32_t flags);

struct Worker_14187d0e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsData_14187d0e0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    void* unk58; 
};

void* FUN_14187d0e0(void* object, uint32_t flags)
{
    FUN_14187ccd0(object, flags);

    if ((flags & 1) != 0 && object != 0)
    {
        TlsData_14187d0e0* tls = (TlsData_14187d0e0*)TlsGetValue(DAT_145b02960);
        ((Worker_14187d0e0*)tls->unk58)->unk10(object, 0xf0);
    }

    return object;
}
}   // namespace f4m_14187d0e0

// @f4 0x14187d130
namespace f4m_14187d130 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14187cd80(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14187d130(hkObj* self, uint32_t flags) {
    FUN_14187cd80(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14187d130

// @f4 0x14187d190
namespace f4m_14187d190 {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x14187d190)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Heap_14187d190 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router_14187d190 {
    uint64_t f0[11];
    Heap_14187d190* m_heap;
};

struct hkRefObj_14187d190 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_14187d190*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper_14187d190 {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    uint64_t f_pre0;
    const hkRefObj_14187d190* m_nameReg;

    void* FUN_14187d190(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &DAT_142c4a7c0;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 48 : m_memSizeAndFlags;
            Router_14187d190* r = reinterpret_cast<Router_14187d190*>(TlsGetValue(DAT_145b02960));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call_14187d190(Wrapper_14187d190* w, uint32_t flags) {
    return w->FUN_14187d190(flags);
}
}   // namespace f4m_14187d190

// @f4 0x14187d240
namespace f4m_14187d240 {
// src: PC_PDB_2019 0x0x14187d240
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkbHandIkDriver
{
	class InternalHandData
	{
	public:
		~InternalHandData();

		char m_pad[240];
	};
}

template <typename T>
class hkArrayBase_14187d240
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x0x14187d240
template <typename T>
void hkArrayBase_14187d240<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase_14187d240<hkbHandIkDriver::InternalHandData>;
}   // namespace f4m_14187d240

// @f4 0x14187d2d0
namespace f4m_14187d2d0 {
struct HashSlot_14187d2d0
{
    uint32_t value;
};

struct HashTable_14187d2d0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_14187d2d0* slot, void* key, HashTable_14187d2d0* table, int capacity, int mode);

HashSlot_14187d2d0* FUN_14187d2d0(HashTable_14187d2d0* table, HashSlot_14187d2d0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0xF0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14187d2d0

// @f4 0x14187d430
namespace f4m_14187d430 {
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
    // src: PC_PDB_2019 0x14187d430
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkbHandIkDriver { struct InternalHandData
{
    ~InternalHandData();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
};
} 

template void hkArrayBase<hkbHandIkDriver::InternalHandData>::clear();
}   // namespace f4m_14187d430

// @f4 0x14187d490
namespace f4m_14187d490 {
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

    void addReference() const;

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
    void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkLocalFrame;
class hkbCharacter;

class hkbHandle : public hkReferencedObject
{
public:
    void clear();

    const hkLocalFrame*           m_frame;
    hkRefPtr<hkReferencedObject>  m_rigidBody;
    hkbCharacter*                 m_character;
    short                         m_animationBoneIndex;
};

// Resets the handle so it refers to nothing.
// src: PC_PDB_2019 0x14187d490
void hkbHandle::clear()
{
    m_frame = 0;
    m_rigidBody = 0;
    m_character = 0;
    m_animationBoneIndex = -1;
}
}   // namespace f4m_14187d490

// @f4 0x14187d500
namespace f4m_14187d500 {
// src: PC_PDB_2019 0x14187d500

class hkbHandIkDriver
{
public:
    struct InternalHandData
    {
        char bytes[0xf0];
        ~InternalHandData();
    };
};

class hkMemoryAllocator
{
public:
    virtual void* bufAllocate();
    virtual void bufRelease();
    virtual void* bufResize();
    virtual void* blockAllocate();
    virtual void blockFree(void* block, int numBytes);
};

struct hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void clearAndDeallocate();
};

template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
    T* data = this->m_data;
    int i = this->m_size - 1;
    for (; i >= 0; i--)
    {
        data[i].~T();
    }
    this->m_size = 0;
    if (this->m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.blockFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000;
}

template void hkArray<hkbHandIkDriver::InternalHandData, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_14187d500

// @f4 0x14187d5d0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14187d5d0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

// src: PC_PDB_2019 0x14187d5d0

hkResult& normalize3IfNotZeroResult(hkVector4f& vector, hkResult& result)
{
    result = vector.normalize3IfNotZero();
    return result;
}
}   // namespace f4m_14187d5d0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14187d660
namespace f4m_14187d660 {
class hkLocalFrame;
class hkbCharacter;
class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  __forceinline hkbHandle() : m_rigidBody(0) {}
};

class hkbHandIkDriver {
public:
  struct InternalHandData {
    hkbHandle m_localFrameHandle;
    hkbHandle m_targetHandle;
    char m_rest[0xf0 - 0x60];
    __forceinline InternalHandData() {}
    ~InternalHandData();
  };
};

// src: PC_PDB_2019 0x14187d660
void FUN_14187d660(hkArray<hkbHandIkDriver::InternalHandData> *self, int n) {
  self->setSize(n);
}
}   // namespace f4m_14187d660

// @f4 0x14187d7e0
namespace f4m_14187d7e0 {
struct AllocHeader_14187d9b0;

struct Handle_14187d7e0
{
    void* ptr;          
    uint8_t flag;       
};

extern uint32_t DAT_145b02960;

uint32_t FUN_14188b4a0(int count, const uint32_t* desc);
AllocHeader_14187d9b0* FUN_1414ae9f0(void*,uint32_t);
void FUN_14188b5a0(uint32_t handle, int count, const uint32_t* desc, void* ptr);

Handle_14187d7e0* FUN_14187d7e0(Handle_14187d7e0* handle)
{
    handle->ptr = 0;
    handle->flag = 1;

    uint32_t desc[3];
    desc[0] = 0x300001;
    desc[1] = 0x10100;
    desc[2] = 0x1000030;

    uint32_t id = FUN_14188b4a0(2, desc);

    void* tls = TlsGetValue(DAT_145b02960);
    void* context = *(void**)((uint8_t*)tls + 0x58);
    void* result = FUN_1414ae9f0(context, id & 0xfffffff0);

    handle->ptr = result;
    FUN_14188b5a0(id, 2, desc, result);

    return handle;
}
}   // namespace f4m_14187d7e0

// @f4 0x14187d870
namespace f4m_14187d870 {
class hkBitField {
    hkArray<hkUint32> m_words;
    int m_numBits;
};

class hkbGeneratorOutput {
public:
    struct OutputSetup {
        int m_numBones, m_numRagdollBones, m_numAttributes, m_numHands, m_numFloatSlots, m_numTracks;
        hkBitField m_enabledTracks;
    };
    struct Tracks;
    hkbGeneratorOutput(const OutputSetup& setup);

private:
    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbGeneratorOutputUtils {
public:
    struct TrackInfo {
        hkUint16 m_capacity, m_elementSizeBytes;
        hkUint8 m_flags, m_type;
    };
    static void initTrackInfos(int bones, int ragdollBones, int attributes, int hands, int floatSlots,
                               int numTracks, TrackInfo* infos, const hkBitField& enabled);
    static int computeTrackBufferSizeBytes(int numTracks, TrackInfo* infos);
    static void initTracks(int size, int numTracks, const TrackInfo* infos, hkbGeneratorOutput::Tracks* tracks);
};

// src: PC_PDB_2019 0x14187d870
hkbGeneratorOutput::hkbGeneratorOutput(const OutputSetup& setup) : m_deleteTracks(true)
{
    const int count = setup.m_numTracks;
    hkbGeneratorOutputUtils::TrackInfo* infos = hkAllocateStack<hkbGeneratorOutputUtils::TrackInfo>(count);
    hkbGeneratorOutputUtils::initTrackInfos(setup.m_numBones, setup.m_numRagdollBones, setup.m_numAttributes,
        setup.m_numHands, setup.m_numFloatSlots, setup.m_numTracks, infos, setup.m_enabledTracks);
    const int bytes = hkbGeneratorOutputUtils::computeTrackBufferSizeBytes(setup.m_numTracks, infos);
    m_tracks = static_cast<Tracks*>(hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), bytes & ~15));
    hkbGeneratorOutputUtils::initTracks(bytes, setup.m_numTracks, infos, m_tracks);
    hkDeallocateStack(infos, count);
}
}   // namespace f4m_14187d870

// @f4 0x14187d9b0
namespace f4m_14187d9b0 {
extern uint32_t DAT_145b02960;

struct AllocHeader_14187d9b0 {
    uint32_t size;
};

struct Handle_14187d9b0 {
    AllocHeader_14187d9b0* allocation;
    uint8_t initialized;
};

AllocHeader_14187d9b0* FUN_1414ae9f0(void* allocator, uint32_t size);

Handle_14187d9b0* FUN_14187d9b0(Handle_14187d9b0* handle, uint32_t size)
{
    handle->initialized = 1;
    void* tls = TlsGetValue(DAT_145b02960);
    AllocHeader_14187d9b0* allocation = FUN_1414ae9f0(*(void**)((uint8_t*)tls + 0x58), size & 0xfffffff0);
    handle->allocation = allocation;
    allocation->size = size;
    return handle;
}
}   // namespace f4m_14187d9b0

// @f4 0x14187da60
namespace f4m_14187da60 {
// src: PC_PDB_2019 0x14187da60

// The per-thread allocator index, the router and the allocator it hands out.
extern unsigned long DAT_145b02960;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
};

class hkMemoryRouter
{
public:
    static void* easyAlloc(hkMemoryAllocator& allocator, int numBytes);
};

struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];      // 0x00
    hkMemoryAllocator* m_allocator;    // 0x58
};

class hkVector4f
{
public:
    float m_quad[4];  // 0x00
};

template <typename T>
T* hkAllocate(int numberOfObjects, int alignment)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(DAT_145b02960);
    return (T*)hkMemoryRouter::easyAlloc(*tls->m_allocator, numberOfObjects * (int)sizeof(T));
}

template hkVector4f* hkAllocate<hkVector4f>(int numberOfObjects, int alignment);
}   // namespace f4m_14187da60
