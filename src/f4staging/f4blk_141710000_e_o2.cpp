// src/f4staging/f4blk_141710000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14171e070
namespace f4m_14171e070 {
void* FUN_1414b01e0(void* text, const char* message);

struct Object_14171e070 {
    char unk00[0x88];
    void* sequence;  // 88
};

// src: a string in the executable ("m_pSequence is NULL (unset)."); validates the sequence, writing the error. Name unknown.
bool FUN_14171e070(const Object_14171e070* object, void* unused, void* error)
{
    if (!object->sequence) {
        FUN_1414b01e0(error, "m_pSequence is NULL (unset).");
        return false;
    }
    return true;
}
}   // namespace f4m_14171e070

// @f4 0x14171e0b0
namespace f4m_14171e0b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_14171e160(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_14171e0b0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0xb8);
    return mem ? FUN_14171e160(mem, arg) : 0;
}
}   // namespace f4m_14171e0b0

// @f4 0x14171e100
namespace f4m_14171e100 {
struct FadeState14171e100 {
    char pad[0x90];
    int8_t direction;
    char pad91[3];
    float progress;
};

inline float ClampFloat(float value, float lo, float hi)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&value), _mm_load_ss(&lo)), _mm_load_ss(&hi)));
}

// src: reasoned name (fade alpha from the direction and progress, clamped to [0,1])
float GetFadeAlpha(const FadeState14171e100* state)
{
    float alpha = 1.0f;
    switch (state->direction) {
    case 1:
        alpha = state->progress;
        break;
    case 2:
        alpha = 1.0f - state->progress;
        break;
    }
    return ClampFloat(alpha, 0.0f, 1.0f);
}
}   // namespace f4m_14171e100

// @f4 0x14171e160
namespace f4m_14171e160 {
extern "C" void* DAT_142dc2218;
extern "C" void* DAT_142dc24f8;
void FUN_1418bb5a0(void*, const void*);
void FUN_141872490(void*);

struct hkbNode {
    void* vftable;
    uint8_t pad8[0x28];
    void* m30;
    uint8_t pad38[0x18];

    hkbNode(const hkbNode& other)
    {
        FUN_1418bb5a0(this, &other);
    }
};

struct hkbGeneratorPartitionInfo {
    uint8_t data[0x28];

    hkbGeneratorPartitionInfo(int)
    {
        FUN_141872490(this);
    }
};

struct hkbGenerator : hkbNode {
    hkbGeneratorPartitionInfo m_partitionInfo;
    void* m78;
    uint8_t pad80[0x8];

    hkbGenerator(const hkbGenerator& other)
        : hkbNode(other)
        , m_partitionInfo((vftable = &DAT_142dc2218, 0))
    {
        m78 = 0;
    }
};

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct BGSGamebryoSequenceGenerator : hkbGenerator {
    char* m_pSequence;
    int8_t m_eBlendModeFunction;
    float m_fPercent;
    int8_t m_eUseTimePercentage;
    float m_fTimePercent;
    hkArray m_events;
    float m_fTime;
    uint8_t m_bDelayedActivate;
    uint8_t m_bLooping;

    BGSGamebryoSequenceGenerator(const BGSGamebryoSequenceGenerator& arCopy);
};

BGSGamebryoSequenceGenerator::BGSGamebryoSequenceGenerator(const BGSGamebryoSequenceGenerator& arCopy)
    : hkbGenerator(arCopy)
    , m_pSequence((vftable = &DAT_142dc24f8, arCopy.m_pSequence))
    , m_eBlendModeFunction(arCopy.m_eBlendModeFunction)
    , m_fPercent(arCopy.m_fPercent)
    , m_eUseTimePercentage(arCopy.m_eUseTimePercentage)
    , m_fTimePercent(arCopy.m_fTimePercent)
    , m_events()
    , m_fTime(arCopy.m_fTime)
    , m_bDelayedActivate(0)
    , m_bLooping(1)
{
    m30 = 0;
}
}   // namespace f4m_14171e160

// @f4 0x14171e220
namespace f4m_14171e220 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class BGSGamebryoSequenceTrigger {
public:
    uint8_t pad00[0x10];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<BGSGamebryoSequenceTrigger>(BGSGamebryoSequenceTrigger* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].~BGSGamebryoSequenceTrigger();
    }
}
}   // namespace f4m_14171e220

// @f4 0x14171e340
namespace f4m_14171e340 {
// src: PC_PDB_2019 0x14171e340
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

struct Elem_14171e340
{
	char m_head[16];
	hkReferencedObject* m_ref;

	~Elem_14171e340()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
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

// src: PC_PDB_2019 0x14171e340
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
template hkArray<Elem_14171e340, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14171e340

// @f4 0x14171e420
namespace f4m_14171e420 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_14171e420(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_14171e420

// @f4 0x14171e450
namespace f4m_14171e450 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_14171e450(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14171e450

// @f4 0x14171e4a0
namespace f4m_14171e4a0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_14171e4a0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_14171e4a0

// @f4 0x14171e510
namespace f4m_14171e510 {
void FUN_14171da00(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BGSGamebryoSequenceGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSGamebryoSequenceGenerator(void* object, uint32_t flags) {
    FUN_14171da00(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 184 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14171e510

// @f4 0x14171e570
namespace f4m_14171e570 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

union ReferenceState {
    long packed;
    struct {
        unsigned long references : 16;
        unsigned long sizeAndFlags : 16;
    };
};

struct CountedObject;
typedef void (*ReleaseMethod)(CountedObject*);
struct CountedObject {
    ReleaseMethod* methods;
    ReferenceState state;
};

struct ThreadAllocator;
typedef void (*FreeBlockMethod)(ThreadAllocator*, void*, int);
struct ThreadAllocator {
    FreeBlockMethod* methods;
};

// src: Reasoned from the reference release and optional 24-byte block deallocation.
void* DestroyCountedObjectHolder(void* holder, unsigned flags) {
    CountedObject*& object = *reinterpret_cast<CountedObject**>(
        static_cast<char*>(holder) + 16);
    CountedObject* target = object;
    if (target && target->state.sizeAndFlags) {
        long before;
        ReferenceState after;

        do {
            before = target->state.packed;
            after.packed = before;
            --after.references;
        } while (_InterlockedCompareExchange(&target->state.packed, after.packed, before) != before);
        if (after.references == 0)
            target->methods[3](target);
    }
    object = 0;
    if ((flags & 1) && holder) {
        char* router = static_cast<char*>(TlsGetValue(DAT_145b02960));
        ThreadAllocator* allocator = *reinterpret_cast<ThreadAllocator**>(router + 0x58);
        allocator->methods[2](allocator, holder, 24);
    }
    return holder;
}
}   // namespace f4m_14171e570

// @f4 0x14171e610
namespace f4m_14171e610 {
class Type_145b06798;

class Type_145b06798
{

public:
	virtual void V0();
	virtual unsigned char V1(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
};

extern Type_145b06798* DAT_145b06798;

unsigned char FUN_14171e610(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Type_145b06798* v0 = DAT_145b06798;
	if (v0)
	{
	unsigned char r0 = v0->V1(auiArg0, auiArg1, auiArg2, auiArg3);
	return (unsigned char)r0;
	}
	return 0;
}
}   // namespace f4m_14171e610

// @f4 0x14171e6b0
namespace f4m_14171e6b0 {
// src: PC_PDB_2019 0x14171e6b0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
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

class BGSGamebryoSequenceTrigger
{
public:
	char m_pad0[0x10];
	hkReferencedObject* m_pSequence;

	~BGSGamebryoSequenceTrigger()
	{
		if (m_pSequence != 0)
			m_pSequence->removeReference();
		m_pSequence = 0;
	}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14171e6b0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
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

template class hkArrayBase<BGSGamebryoSequenceTrigger>;
}   // namespace f4m_14171e6b0

// @f4 0x14171e790
namespace f4m_14171e790 {
class BGSGamebryoSequenceGenerator;

bool FUN_14171e790(const BGSGamebryoSequenceGenerator*)
{
    return true;
}
}   // namespace f4m_14171e790

// @f4 0x14171e7a0
namespace f4m_14171e7a0 {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class BGSGamebryoSequenceTrigger {
public:
    uint8_t pad00[0x10];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<BGSGamebryoSequenceTrigger>::clear()
{
    BGSGamebryoSequenceTrigger* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~BGSGamebryoSequenceTrigger();
    }
    m_size = 0;
}
}   // namespace f4m_14171e7a0

// @f4 0x14171e850
namespace f4m_14171e850 {
// src: PC_PDB_2019 0x14171e850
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

struct Elem_14171e850
{
	char m_head[16];
	hkReferencedObject* m_ref;

	~Elem_14171e850()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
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

// src: PC_PDB_2019 0x14171e850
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
template hkArray<Elem_14171e850, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_14171e850

// @f4 0x14171e920
namespace f4m_14171e920 {
extern hkVector4f DAT_143828470;

// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  int getNumPoseLocal() const {
    if (hasTrack(2)) return m_tracks->m_trackHeaders[2].m_numData;
    return 0;
  }
  int getNumBoneWeights() const {
    if (hasTrack(2)) return m_tracks->m_trackHeaders[2].m_numData + 1;
    return 0;
  }
  void clearPoseData();
};

// src: PC_PDB_2019 0x14171e920
void hkbGeneratorOutput::clearPoseData()
{
  if (hasTrack(2)) {
    const int numPoseLocal = getNumPoseLocal();
    char *base = reinterpret_cast<char *>(m_tracks);
    hkQsTransformf *poseLocal = reinterpret_cast<hkQsTransformf *>(base + m_tracks->m_trackHeaders[2].m_dataOffset);
    hkString::memSet16(poseLocal, &DAT_143828470, (sizeof(hkQsTransformf) * numPoseLocal) >> 4);

    const int numBoneWeights = getNumBoneWeights();
    float *boneWeights = reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[2].m_dataOffset
        + m_tracks->m_trackHeaders[2].m_numData * sizeof(hkQsTransformf));
    hkString::memSet4(boneWeights, 0, (sizeof(float) * numBoneWeights) >> 2);
  }
}
}   // namespace f4m_14171e920

// @f4 0x14171ea10
namespace f4m_14171ea10 {
struct Record_14171ea10
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unka0;
    unsigned int unka4;
    unsigned int unka8;
    unsigned int unkac;
    float value;
};
void FUN_14171ea10(Record_14171ea10* record, unsigned int context, float value)
{
    record->value = value;
}
}   // namespace f4m_14171ea10

// @f4 0x14171ea20
namespace f4m_14171ea20 {
struct DispatchObject14171ea20 { const void* dispatch; };
extern const char DAT_142dc2668[];

DispatchObject14171ea20* FUN_14171ea20(DispatchObject14171ea20* self)
{
    self->dispatch = DAT_142dc2668;
    return self;
}
}   // namespace f4m_14171ea20

// @f4 0x14171ea40
namespace f4m_14171ea40 {
struct C14171ea40 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc2668;

void FUN_14171ea40(C14171ea40* self)
{
    self->vptr = &DAT_142dc2668;
}
}   // namespace f4m_14171ea40

// @f4 0x14171ea60
namespace f4m_14171ea60 {
struct DispatchObject14171ea60 { const void* dispatch; };
extern const char DAT_142dc2678[];

DispatchObject14171ea60* FUN_14171ea60(DispatchObject14171ea60* self)
{
    self->dispatch = DAT_142dc2678;
    return self;
}
}   // namespace f4m_14171ea60

// @f4 0x14171ea80
namespace f4m_14171ea80 {
struct C14171ea80 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char DAT_142dc2678;

void FUN_14171ea80(C14171ea80* self)
{
    self->vptr = &DAT_142dc2678;
}
}   // namespace f4m_14171ea80

// @f4 0x14171ea90
namespace f4m_14171ea90 {
void FUN_14171ea80(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14171ea90(void* apArg1, int apArg2)
{
    FUN_14171ea80(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14171ea90

// @f4 0x14171eac0
namespace f4m_14171eac0 {
void FUN_14171ea40(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14171eac0(void* apArg1, int apArg2)
{
    FUN_14171ea40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14171eac0

// @f4 0x14171eb60
namespace f4m_14171eb60 {
unsigned char* FUN_14171eb60(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace f4m_14171eb60

// @f4 0x14171eb70
namespace f4m_14171eb70 {
// hkaRaycastInterface::castRay -- ray cast stub that refuses the cast.
// FUN_14171eb70: hkaRaycastInterface, virtual function slot 1.
char* FUN_14171eb70(void* self, char* result) {
    *result = 0;
    return result;
}
}   // namespace f4m_14171eb70

// @f4 0x14171eb80
namespace f4m_14171eb80 {
// src: PC_PDB_2019 0x14171eb80
// Havok/Animation/Animation/Ik/FootPlacement/hkaFootPlacementIkSolver.cpp

class hkaSkeleton;

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

extern __declspec(align(16)) const hkVector4f DAT_143828470;

class hkaFootPlacementIkSolver
{
public:
    struct Setup
    {
        Setup();

        const hkaSkeleton* m_skeleton;      // +0x00
        short m_hipIndex;                   // +0x08
        short m_kneeIndex;                  // +0x0A
        short m_ankleIndex;                 // +0x0C
        hkVector4f m_kneeAxisLS;            // +0x10
        hkVector4f m_footEndLS;             // +0x20
        hkVector4f m_worldUpDirectionWS;    // +0x30
        hkVector4f m_modelUpDirectionMS;    // +0x40
        float m_originalGroundHeightMS;     // +0x50
        float m_footPlantedAnkleHeightMS;   // +0x54
        float m_footRaisedAnkleHeightMS;    // +0x58
        float m_maxAnkleHeightMS;           // +0x5C
        float m_minAnkleHeightMS;           // +0x60
        float m_cosineMaxKneeAngle;         // +0x64
        float m_cosineMinKneeAngle;         // +0x68
        float m_raycastDistanceUp;          // +0x6C
        float m_raycastDistanceDown;        // +0x70
        bool m_useFootLocking;              // +0x74
    };
};

hkaFootPlacementIkSolver::Setup::Setup()
{
    m_skeleton = nullptr;
    m_hipIndex = -1;
    m_kneeIndex = -1;
    m_ankleIndex = -1;
    m_kneeAxisLS = DAT_143828470;
    m_footEndLS = DAT_143828470;
    m_worldUpDirectionWS = DAT_143828470;
    m_modelUpDirectionMS = DAT_143828470;
    m_originalGroundHeightMS = 0.0f;
    m_footPlantedAnkleHeightMS = 0.0f;
    m_footRaisedAnkleHeightMS = 0.0f;
    m_maxAnkleHeightMS = 0.7f;
    m_minAnkleHeightMS = -0.1f;
    m_cosineMaxKneeAngle = -1.0f;
    m_cosineMinKneeAngle = 1.0f;
    m_raycastDistanceUp = 0.5f;
    m_raycastDistanceDown = 0.8f;
    m_useFootLocking = false;
}
}   // namespace f4m_14171eb80

// @f4 0x14171ec00
namespace f4m_14171ec00 {
// src: PC_PDB_2019 0x14171ec00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkaRaycastInterface;

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0xe];
};

namespace hkaFootPlacementIkSolver {
class Input
{
public:
    Input();

    uint8_t m_originalAnkleTransformMS[0x30];   // 00 hkQsTransformf
    uint8_t m_worldFromModel[0x30];   // 30 hkQsTransformf
    bool m_footPlacementOn;   // 60
    hkaRaycastInterface* m_raycastInterface;   // 68
    float m_onOffGain;   // 70
    float m_groundAscendingGain;   // 74
    float m_groundDescendingGain;   // 78
    float m_footPlantedGain;   // 7C
    float m_footRaisedGain;   // 80
    float m_footLockingGain;   // 84
    float m_maxKneeAngleDifference;   // 88
    unsigned int m_collisionFilterInfo;   // 8C
    bool m_useCollisionFilterInfo;   // 90
    hkBool m_keepSourceFootEndAboveGround;   // 91 hkBool
};
}


hkaFootPlacementIkSolver::Input::Input()
    : m_footPlacementOn(true), m_raycastInterface(0), m_onOffGain(0.2f), m_groundAscendingGain(1.0f), m_groundDescendingGain(1.0f), m_footPlantedGain(1.0f), m_footRaisedGain(1.0f), m_footLockingGain(1.0f), m_maxKneeAngleDifference(0.0f), m_collisionFilterInfo(0), m_useCollisionFilterInfo(false), m_keepSourceFootEndAboveGround()
{
}
}   // namespace f4m_14171ec00
