// src/f4staging/f4blk_141f50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>

// @f4 0x141f540f0
namespace f4m_141f540f0 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

class hkbGeneratorSyncInfo;

// src: PC_PDB_2019 0x141f540f0
template <>
hkLocalBuffer<hkbGeneratorSyncInfo*>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbGeneratorSyncInfo*)) + 127) & ~127;
    m_data = reinterpret_cast<hkbGeneratorSyncInfo**>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_141f540f0

// @f4 0x141f54160
namespace f4m_141f54160 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f54160)

struct hkMemoryAllocator_141f54160 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f54160 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_141f54160 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f54160() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f54160*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f54160<Elem_141f54160>;
}   // namespace f4m_141f54160

// @f4 0x141f541d0
namespace f4m_141f541d0 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141f541d0
extern unsigned int DAT_145b02960;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(DAT_145b02960);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_141f541d0
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem_141f541d0>;
}   // namespace f4m_141f541d0

// @f4 0x141f54240
namespace f4m_141f54240 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141f54240(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f54240

// @f4 0x141f54270
namespace f4m_141f54270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141f54270(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f54270

// @f4 0x141f542c0
#pragma push_macro("s_alloc")
namespace f4m_141f542c0 {
extern "C" unsigned char DAT_14382a4d0[];
#define s_alloc DAT_14382a4d0

namespace hkbRadialSelectorGenerator
{
struct GeneratorPair
{
	unsigned __int64 m_a;
	unsigned __int64 m_b;
	unsigned __int64 m_c;
	unsigned __int64 m_d;
	unsigned __int64 m_e;
};
}

// src: PC_PDB_2019 0x141f542c0
hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator>& FUN_141f542c0(hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator>* self, hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace f4m_141f542c0
#pragma pop_macro("s_alloc")

// @f4 0x141f54440
namespace f4m_141f54440 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f533c0(void* self);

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

hkObj* target_141f54440(hkObj* self, uint32_t flags) {
    FUN_141f533c0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f54440

// @f4 0x141f544a0
namespace f4m_141f544a0 {
class Allocator_141f544a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Buffer_141f544a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_141f544a0(Buffer_141f544a0* buffer, Allocator_141f544a0* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace f4m_141f544a0

// @f4 0x141f544f0
namespace f4m_141f544f0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f544f0 {
    uint8_t unk00[40];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f544f0
template <>
hkResult hkArrayBase<Elem_141f544f0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f544f0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141f544f0

// @f4 0x141f54560
namespace f4m_141f54560 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f54560)

struct hkMemoryAllocator_141f54560 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f54560 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_141f54560 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f54560() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f54560*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f54560<Elem_141f54560>;
}   // namespace f4m_141f54560

// @f4 0x141f54610
namespace f4m_141f54610 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkbRadialSelectorGenerator {
public:
    class GeneratorPair {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };
};

// src: PC_PDB_2019 0x141f54610
template <>
hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>&
hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkbRadialSelectorGenerator::GeneratorPair));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141f54610

// @f4 0x141f54770
namespace f4m_141f54770 {
// src: PC_PDB_2019 0x141f54770 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};
class hkbStateMachine;

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), unk50((uint8_t)0x1) {}

    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
};

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

struct hkArray_int_hkContainerHeapAllocator
{
    hkArray_int_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkRefPtr_hkbModifier
{
    hkRefPtr_hkbModifier() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkBool_78
{
    hkBool_78() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

class hkbStateDependentModifier : public hkbModifier
{
public:
    hkbStateDependentModifier();

    hkBool m_applyModifierDuringTransition;   // 58 hkBool
    hkArray_int_hkContainerHeapAllocator m_stateIds;   // 60 hkArray<int,hkContainerHeapAllocator>
    hkRefPtr_hkbModifier m_modifier;   // 70 hkRefPtr<hkbModifier>
    hkBool_78 m_isActive;   // 78 hkBool
    hkbStateMachine* m_stateMachine;   // 80
};

hkbStateDependentModifier::hkbStateDependentModifier()
    : hkbModifier((hkbNodeType)0x67), m_applyModifierDuringTransition(), m_stateIds(), m_modifier(), m_isActive(), m_stateMachine(0)
{
}
}   // namespace f4m_141f54770

// @f4 0x141f54920
namespace f4m_141f54920 {
// src: PC_PDB_2019 0x141f54920 (Havok/Behavior/Utilities/Modifier/StateDependent/hkbStateDependentModifier.cpp)

// src: PC_PDB_2019 (hkBool: a bool stored in one byte)
class hkBool
{
public:
    operator bool() const { return m_bool != 0; }
    hkBool& operator=(bool b) { m_bool = static_cast<char>(b); return *this; }

    char m_bool;
};

// src: PC_PDB_2019 (hkArray<T>, reduced)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// src: PC_PDB_2019 (hkbStateMachine, reduced to what the modifier reads)
class hkbStateMachine
{
public:
    // A transition being played (40 bytes).
    struct ActiveTransitionInfo
    {
        void* m_transitionEffect;                    // 00
        void* m_transitionEffectInternalStateInfo;   // 08
        char m_transitionInfoReference[0xC];         // 10
        int m_fromStateId;                           // 1C
        int m_toStateId;                             // 20
        hkBool m_isReturnToPreviousState;            // 24
    };

    // The state being left, or the current state when no transition plays.
    int getFromStateId() const
    {
        int numTransitions = m_activeTransitions.getSize();
        if (numTransitions > 0)
            return m_activeTransitions[(int)((unsigned)numTransitions - 1)].m_fromStateId;
        return m_currentStateId;
    }

    // The state being entered, or the current state when no transition plays.
    int getToStateId() const
    {
        int numTransitions = m_activeTransitions.getSize();
        if (numTransitions > 0)
            return m_activeTransitions[(int)((unsigned)numTransitions - 1)].m_toStateId;
        return m_currentStateId;
    }

    char m_base[0xC0];                                  // 000 hkbGenerator
    int m_currentStateId;                               // 0C0
    char m_pad0C4[0xF0 - 0xC4];
    hkArray<ActiveTransitionInfo> m_activeTransitions;  // 0F0
};

// src: PC_PDB_2019 (hkbNode::GetChildrenFlagBits)
enum GetChildrenFlagBits
{
    FLAG_ACTIVE_ONLY = 1,
    FLAG_GENERATORS_ONLY = 4
};

// src: PC_PDB_2019 (hkbStateDependentModifier)
class hkbStateDependentModifier
{
public:
    virtual int getMaxNumChildren(int flags);

    char m_base08[0x50 - 0x08];                 // 08 hkbModifier
    hkBool m_enable;                            // 50 hkbModifier
    char m_pad51[0x58 - 0x51];
    hkBool m_applyModifierDuringTransition;     // 58
    hkArray<int> m_stateIds;                    // 60
    void* m_modifier;                           // 70 hkRefPtr<hkbModifier>
    hkBool m_isActive;                          // 78
    hkbStateMachine* m_stateMachine;            // 80
};

int hkbStateDependentModifier::getMaxNumChildren(int flags)
{
    m_isActive = false;

    if (m_applyModifierDuringTransition || m_stateMachine->m_activeTransitions.getSize() <= 0)
    {
        for (int i = 0; i < m_stateIds.getSize(); i++)
        {
            if (m_stateMachine->getFromStateId() == m_stateIds[i] || m_stateMachine->getToStateId() == m_stateIds[i])
            {
                m_isActive = true;
                break;
            }
        }
    }

    if (!(flags & FLAG_GENERATORS_ONLY) && (!(flags & FLAG_ACTIVE_ONLY) || m_isActive) && m_enable)
        return 1;
    return 0;
}
}   // namespace f4m_141f54920

// @f4 0x141f54a10
namespace f4m_141f54a10 {
extern "C" {
extern void* DAT_14382a4d0;
void __fastcall FUN_1414d7140(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo_141f54a10 {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo_141f54a10() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct_141f54a10(ChildInfo_141f54a10* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo_141f54a10();
    }
}

struct ChildInfoArray_141f54a10 {
    ChildInfo_141f54a10* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            FUN_1414d7140(&res, &DAT_14382a4d0, this, newCap, (int)sizeof(ChildInfo_141f54a10));
        }
        construct_141f54a10(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo_141f54a10 {
    ChildInfoArray_141f54a10* m_childInfos;
};

struct Node_141f54a10 {
    uint8_t pad00[0x50];
    uint8_t m_enable;
    uint8_t pad51[0x1f];
    void* m_modifier;
    uint8_t m_isActive;

    void getChildren(int flags, ChildrenInfo_141f54a10& childrenInfo);
};

// Populates the child info list with the state-dependent modifier's wrapped modifier.
// src: PC_PDB_2019 0x141f54a10
void Node_141f54a10::getChildren(int flags, ChildrenInfo_141f54a10& childrenInfo) {
    if ((flags & 4) == 0) {
        if (((flags & 1) == 0 || m_isActive != 0) && m_enable != 0) {
            childrenInfo.m_childInfos->setSize(1);
            childrenInfo.m_childInfos->m_data[0].m_node = m_modifier;
        }
    }
}
}   // namespace f4m_141f54a10

// @f4 0x141f54af0
namespace f4m_141f54af0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141f547d0(uint64_t, uint64_t);

void FUN_141f54af0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x88));
  if (value1 == 0) {
    return;
  }
  FUN_141f547d0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141f54af0

// @f4 0x141f54b40
namespace f4m_141f54b40 {
// src: PC_PDB_2019 0x141f54b40

class hkbContext;
class hkbModifier;
class hkbGeneratorOutput;

struct hkbModifierUtils
{
    static void modify(const hkbContext& context, hkbModifier& modifier, hkbGeneratorOutput& output,
                       float timeOffset);
};

class hkbStateDependentModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

    unsigned char m_reserved00[0x68];
    hkbModifier*  m_pModifier;                        // +0x70
    bool          m_bEnabled;                         // +0x78
};

void hkbStateDependentModifier::modify(const hkbContext& context, hkbGeneratorOutput& output)
{
    if (m_bEnabled && m_pModifier)
        hkbModifierUtils::modify(context, *m_pModifier, output, 0.0f);
}
}   // namespace f4m_141f54b40

// @f4 0x141f54b70
namespace f4m_141f54b70 {
struct Holder_141f54b70 {
    uint8_t unk00[0x70];
    void* ptr;      
    uint8_t flag;   
};

void FUN_1418e0990(void* dest, void* src);

void FUN_141f54b70(Holder_141f54b70* holder, void* dest) {
    if (holder->flag != 0 && holder->ptr != 0)
        FUN_1418e0990(dest, holder->ptr);
}
}   // namespace f4m_141f54b70

// @f4 0x141f54ba0
namespace f4m_141f54ba0 {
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
    __forceinline void operator=(T* e)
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

class hkbModifier : public hkReferencedObject
{
};

class hkbStateDependentModifier : public hkReferencedObject
{
public:
    void setModifier(hkbModifier* modifier);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    hkRefPtr<hkbModifier> m_modifier;
};

// src: PC_PDB_2019 0x141f54ba0
void hkbStateDependentModifier::setModifier(hkbModifier* modifier)
{
    m_modifier = modifier;
}
}   // namespace f4m_141f54ba0

// @f4 0x141f54c40
namespace f4m_141f54c40 {
struct IntArray_141f59770;

struct IntArray_141f54c40 {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct IntArrayOwner_141f54c40 {
    uint8_t unk00[0x60];   
    IntArray_141f54c40 array; 
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,IntArray_141f59770*,uint32_t);

void FUN_141f54c40(IntArrayOwner_141f54c40* owner, int32_t value)
{
    IntArray_141f54c40* array = &owner->array;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (IntArray_141f59770*)array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_141f54c40

// @f4 0x141f54c90
namespace f4m_141f54c90 {
// src: PC_PDB_2019 0x141f54c90

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_STATE_DEPENDENT_MODIFIER = 0x67
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

protected:
    char m_reserved[0x3B];
    hkbNodeType m_nodeType;   // +0x43
};

class hkbStateDependentModifier : public hkbNode
{
public:
    hkbStateDependentModifier(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

private:
    char m_body[0x44];
};

hkbStateDependentModifier::hkbStateDependentModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag)
{
    if (flag.m_finishing)
    {
        m_nodeType = HKB_NODE_TYPE_STATE_DEPENDENT_MODIFIER;
    }
}
}   // namespace f4m_141f54c90

// @f4 0x141f54d60
namespace f4m_141f54d60 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141f54d60(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f54d60

// @f4 0x141f54d90
namespace f4m_141f54d90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141f54d90(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f54d90

// @f4 0x141f54de0
namespace f4m_141f54de0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f54cc0(void* self);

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

hkObj* target_141f54de0(hkObj* self, uint32_t flags) {
    FUN_141f54cc0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f54de0

// @f4 0x141f54ed0
namespace f4m_141f54ed0 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 via hklayout); no SDK .cpp exists; the real-value read hkbVariableValue_getReal is the Havok 2013 kit (projectanarchy_2013) Source/Behavior/Behavior/Variables/hkbVariableValue.inl:37-53 hkbVariableValue::get<hkReal> (HK_FORCE_INLINE, union copied verbatim) written as a free helper
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkVariableTweakingHelper::hkVariableTweakingHelper (0x141f54ed0, 1300 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??0hkVariableTweakingHelper@@QEAA@PEAVhkbBehaviorGraph@@@Z
// signature:  public: __cdecl hkVariableTweakingHelper::hkVariableTweakingHelper(class hkbBehaviorGraph *)
// params:     hkbBehaviorGraph * behavior
// locals:     boolInfo, intInfo, realInfo, info  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1414b0100 hkStringPtr::hkStringPtr
// callee:     0x1414b01e0 hkStringPtr::operator=
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
// callee:     0x1414b0180 hkStringPtr::hkStringPtr
// callee:     0x1414b01c0 hkStringPtr::~hkStringPtr
//   note:     hkStringPtr::hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::hkStringPtr(void)
//   note:     hkStringPtr::operator= is a member of the shared hkStringPtr: public: class hkStringPtr & __cdecl hkStringPtr::operator=(char const *)
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
//   note:     hkStringPtr::hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::hkStringPtr(class hkStringPtr const &)
//   note:     hkStringPtr::~hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::~hkStringPtr(void)
// lines:      56 statement groups from the dev PDB line table (1.10.155 rva 0x1f54ec0, relocations only)
//   +0x00..+0x8e hkvariabletweakinghelper.cpp:28  34 ins
//   +0x8f..+0xb5 hkvariabletweakinghelper.cpp:29  11 ins
//   +0xb6..+0xc4 hkvariabletweakinghelper.cpp:31  3 ins
//   +0xc5..+0xcd hkvariabletweakinghelper.cpp:33  2 ins
//   +0xce..+0xf7 hkvariabletweakinghelper.cpp:39  9 ins
//   +0xf8..+0x101 hkvariabletweakinghelper.cpp:35  2 ins
//   +0x102..+0x10c hkvariabletweakinghelper.cpp:44  4 ins
//   +0x10d..+0x118 hkvariabletweakinghelper.cpp:46  3 ins
//   +0x119..+0x11a hkvariabletweakinghelper.cpp:48  1 ins
//   +0x11b..+0x121 hkvariabletweakinghelper.cpp:50  1 ins
//   +0x122..+0x140 hkvariabletweakinghelper.cpp:53  7 ins
//   +0x141..+0x149 hkvariabletweakinghelper.cpp:57  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x14a..+0x155 hkvariabletweakinghelper.cpp:59  3 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x156..+0x169 hkvariabletweakinghelper.cpp:60  4 ins
//   +0x16a..+0x16c hkvariabletweakinghelper.cpp:62  1 ins
//   +0x16d..+0x170 hkvariabletweakinghelper.cpp:61  1 ins
//   +0x171..+0x174 hkvariabletweakinghelper.cpp:60  1 ins
//   +0x175..+0x1bd hkvariabletweakinghelper.cpp:62  19 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x1be..+0x1f2 hkvariabletweakinghelper.cpp:63  13 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x1f3..+0x1f7 hkvariabletweakinghelper.cpp:65  1 ins
//   +0x1f8..+0x200 hkvariabletweakinghelper.cpp:71  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x201..+0x20c hkvariabletweakinghelper.cpp:73  3 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x20d..+0x21f hkvariabletweakinghelper.cpp:74  4 ins
//   +0x220..+0x222 hkvariabletweakinghelper.cpp:76  1 ins
//   +0x223..+0x226 hkvariabletweakinghelper.cpp:75  1 ins
//   +0x227..+0x229 hkvariabletweakinghelper.cpp:74  1 ins
//   +0x22a..+0x27d hkvariabletweakinghelper.cpp:76  22 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x27e..+0x2b2 hkvariabletweakinghelper.cpp:77  13 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x2b3..+0x2b7 hkvariabletweakinghelper.cpp:79  1 ins
//   +0x2b8..+0x2c0 hkvariabletweakinghelper.cpp:83  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x2c1..+0x2cc hkvariabletweakinghelper.cpp:85  3 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x2cd..+0x2df hkvariabletweakinghelper.cpp:86  4 ins
//   +0x2e0..+0x2e2 hkvariabletweakinghelper.cpp:88  1 ins
//   +0x2e3..+0x2e6 hkvariabletweakinghelper.cpp:87  1 ins
//   +0x2e7..+0x2e9 hkvariabletweakinghelper.cpp:86  1 ins
//   +0x2ea..+0x341 hkvariabletweakinghelper.cpp:88  22 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x342..+0x376 hkvariabletweakinghelper.cpp:89  13 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x377..+0x37b hkvariabletweakinghelper.cpp:91  1 ins
//   +0x37c..+0x384 hkvariabletweakinghelper.cpp:102  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x385..+0x390 hkvariabletweakinghelper.cpp:104  3 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x391..+0x3a3 hkvariabletweakinghelper.cpp:105  4 ins
//   +0x3a4..+0x3a6 hkvariabletweakinghelper.cpp:111  1 ins
//   +0x3a7..+0x3aa hkvariabletweakinghelper.cpp:105  1 ins
//   +0x3ab..+0x3af hkvariabletweakinghelper.cpp:111  1 ins
//   +0x3b0..+0x3b3 hkvariabletweakinghelper.cpp:105  1 ins
//   +0x3b4..+0x3b7 hkvariabletweakinghelper.cpp:111  1 ins
//   +0x3b8..+0x3c0 hkvariabletweakinghelper.cpp:106  2 ins
//   +0x3c1..+0x3ca hkvariabletweakinghelper.cpp:107  2 ins
//   +0x3cb..+0x3d4 hkvariabletweakinghelper.cpp:108  2 ins
//   +0x3d5..+0x3d9 hkvariabletweakinghelper.cpp:109  1 ins
//   +0x3da..+0x3dd hkvariabletweakinghelper.cpp:110  1 ins
//   +0x3de..+0x3e2 hkvariabletweakinghelper.cpp:109  1 ins
//   +0x3e3..+0x44f hkvariabletweakinghelper.cpp:111  26 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x450..+0x49c hkvariabletweakinghelper.cpp:112  15 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??1hkStringPtr@@QEAA@XZ
//   +0x49d..+0x4b3 hkvariabletweakinghelper.cpp:39  6 ins
//   +0x4b4..+0x513 hkvariabletweakinghelper.cpp:124  32 ins
//   statement order: 28 29 31 33 39 35 44 46 48 50 53 57 59 60 62 61 60 62 63 65 71 73 74 76 75 74 76 77 79 83 85 86 88 87 86 88 89 91 102 104 105 111 105 111 105 111 106 107 108 109 110 109 111 112 39 124
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkVariableTweakingHelper.obj  (module hkVariableTweakingHelper.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Behavior/Utilities/Variables/hkVariableTweakingHelper.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Utilities/hkbUtilities.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH _UNICODE UNICODE
// class hdr:  Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:31
// types:      29 defined here, 19 forward-declared, 8 enums
// enums:      hkJobSpuType, hkJobType, hkbBehaviorGraph::VariableMode, hkbNode::CloneState, hkbNodeInfo::Flags, hkbNodeType, hkbStateMachine::StartStateMode, hkbStateMachine::StateMachineSelfTransitionMode (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.


struct hkJob;
class hkPseudoRandomGenerator;
class hkVariableTweakingHelper;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbCustomIdSelector;
class hkbEvent;
class hkbEventBase;
class hkbEventInfo;
class hkbEventPayload;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableBindingSet;
struct hkbVariableBounds;
class hkbVariableInfo;
class hkbVariableValue;
class hkbVariableValueSet;
enum hkJobSpuType {};   // enumerators are not in the PDB facts
enum hkJobType {};   // enumerators are not in the PDB facts
enum hkbNodeType {};   // enumerators are not in the PDB facts
// Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:31  (size 0x88)
class hkVariableTweakingHelper
{
public:
    struct BoolVariableInfo;
    struct IntVariableInfo;
    struct RealVariableInfo;
    struct Vector4VariableInfo;
    // Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:61  (size 0x10)
    struct BoolVariableInfo
    {
        hkStringPtr m_name;   // 0x0
        hkBool m_value;   // 0x8
        hkBool m_tweakOn;   // 0x9
    };
    // Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:75  (size 0x10)
    struct IntVariableInfo
    {
        hkStringPtr m_name;   // 0x0
        int m_value;   // 0x8
        hkBool m_tweakOn;   // 0xc
    };
    // Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:89  (size 0x10)
    struct RealVariableInfo
    {
        hkStringPtr m_name;   // 0x0
        float m_value;   // 0x8
        hkBool m_tweakOn;   // 0xc
    };
    // Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:103  (size 0x20)
    struct Vector4VariableInfo
    {
        hkStringPtr m_name;   // 0x0
        float m_x;   // 0x8
        float m_y;   // 0xc
        float m_z;   // 0x10
        float m_w;   // 0x14
        hkBool m_tweakOn;   // 0x18
    };
    hkVariableTweakingHelper(hkbBehaviorGraph * behavior) throw();   // the target
    hkArray<hkVariableTweakingHelper::BoolVariableInfo,hkContainerHeapAllocator> m_boolVariableInfo;   // 0x0
    hkArray<hkVariableTweakingHelper::IntVariableInfo,hkContainerHeapAllocator> m_intVariableInfo;   // 0x10
    hkArray<hkVariableTweakingHelper::RealVariableInfo,hkContainerHeapAllocator> m_realVariableInfo;   // 0x20
    hkArray<hkVariableTweakingHelper::Vector4VariableInfo,hkContainerHeapAllocator> m_vector4VariableInfo;   // 0x30
    hkbBehaviorGraph* m_behavior;   // 0x40
    hkArray<int,hkContainerHeapAllocator> m_boolIndices;   // 0x48
    hkArray<int,hkContainerHeapAllocator> m_intIndices;   // 0x58
    hkArray<int,hkContainerHeapAllocator> m_realIndices;   // 0x68
    hkArray<int,hkContainerHeapAllocator> m_vector4Indices;   // 0x78
};
// havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h:16  (size 0x28)
class hkbGeneratorPartitionInfo
{
public:
    unsigned int m_boneMask[8];   // 0x0
    unsigned int m_partitionMask[1];   // 0x20
    short m_numBones;   // 0x24
    short m_numMaxPartitions;   // 0x26
};
// havok/source/behavior/behavior/node/hkbbindable.h:30  (size 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 0x10
    hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};
// havok/source/behavior/behavior/node/hkbnode.h:191  (size 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState {};   // enumerators are not in the PDB facts
    unsigned __int64 m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    unsigned short m_id;   // 0x40
    hkEnum<hkbNode::CloneState,signed char> m_cloneState;   // 0x42
    hkEnum<hkbNodeType,unsigned char> m_type;   // 0x43
    hkbNodeInfo* m_nodeInfo;   // 0x48
};
// havok/source/behavior/behavior/generator/hkbgenerator.h:25  (size 0x88)
class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;   // 0x50
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char m_pad[4];   // 0x80
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:40  (size 0x1b0)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GenerateWorkingData;
    class GlobalTransitionData;
    struct StateMachineInfo;
    enum VariableMode {};   // enumerators are not in the PDB facts
    // havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:244  (size 0x60)
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator> m_stateMachineInfos;   // 0x10
        hkArray<int,hkContainerHeapAllocator> m_eventlessGlobalTransitionStateMachineIndices;   // 0x20
        hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;   // 0x30
        hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;   // 0x40
        hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator> m_idToStateMachineTemplateMap;   // 0x50
    };
    hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;   // 0x88
    hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;   // 0x90
    hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;   // 0xa0
    hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;   // 0xa8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;   // 0xb8
    hkRefPtr<hkbGenerator> m_rootGenerator;   // 0xc0
    hkRefPtr<hkbBehaviorGraphData> m_data;   // 0xc8
    hkRefPtr<hkbBehaviorGraph> m_template;   // 0xd0
    hkbGenerator* m_rootGeneratorClone;   // 0xd8
    hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;   // 0xe0
    hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;   // 0xe8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;   // 0xf0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;   // 0xf8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;   // 0x100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 0x108
    hkbVariableValueSet* m_variableValueSet;   // 0x110
    hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;   // 0x118
    hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;   // 0x120
    hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;   // 0x128
    hkbNodePartitionInfo* m_nodePartitionInfo;   // 0x138
    int m_numIntermediateOutputs;   // 0x140
    hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;   // 0x148
    hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;   // 0x158
    hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;   // 0x168
    hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;   // 0x178
    hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;   // 0x188
    hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;   // 0x198
    unsigned short m_nextUniqueId;   // 0x1a8
    hkBool m_isActive;   // 0x1aa
    hkBool m_isLinked;   // 0x1ab
    hkBool m_updateActiveNodes;   // 0x1ac
    hkBool m_updateActiveNodesForEnable;   // 0x1ad
    hkBool m_checkNodeValidity;   // 0x1ae
    hkBool m_stateOrTransitionChanged;   // 0x1af
};
// havok/source/behavior/behavior/variables/hkbvariablebindingset.h:25  (size 0x28)
class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding;
    hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator> m_bindings;   // 0x10
    int m_indexOfBindingToEnable;   // 0x20
    hkBool m_hasOutputBinding;   // 0x24
    hkBool m_initializedOffsets;   // 0x25
};
// havok/source/behavior/behavior/node/hkbnodeinfo.h:52  (size 0x40)
struct hkbNodeInfo
{
    enum Flags {};   // enumerators are not in the PDB facts
    hkbNode* m_nodeTemplate;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    hkbNode* m_rootwardmostParentClone;   // 0x18
    hkbNode* m_parentClone;   // 0x20
    hkArray<hkbNodeChildInfo,hkContainerHeapAllocator> m_activeChildren;   // 0x28
    short m_index;   // 0x38
    unsigned char m_numParents;   // 0x3a
    unsigned char m_countParents;   // 0x3b
    hkFlags<hkbNodeInfo::Flags,signed char> m_flags;   // 0x3c
};
// havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:23  (size 0xa8)
class hkbGeneratorSyncInfo
{
public:
    struct ActiveInterval;
    struct SyncPoint;
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:57  (size 0x8)
    struct SyncPoint
    {
        int m_id;   // 0x0
        float m_time;   // 0x4
    };
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:78  (size 0x14)
    struct ActiveInterval
    {
        hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];   // 0x0
        float m_fraction;   // 0x10
    };
    hkbGeneratorSyncInfo::SyncPoint m_syncPoints[16];   // 0x0
    float m_duration;   // 0x80
    float m_localTime;   // 0x84
    float m_playbackSpeed;   // 0x88
    char m_numSyncPoints;   // 0x8c
    hkBool m_isCyclic;   // 0x8d
    hkBool m_isMirrored;   // 0x8e
    hkBool m_isAdditive;   // 0x8f
    hkbGeneratorSyncInfo::ActiveInterval m_activeInterval;   // 0x90
    float m_nativePlaybackSpeed;   // 0xa4
};
// havok/source/behavior/behavior/event/hkbevent.h:22  (size 0x10)
class hkbEventBase
{
public:
    int m_id;   // 0x0
    hkbEventPayload* m_payload;   // 0x8
};
// havok/source/behavior/behavior/event/hkbevent.h:82  (size 0x18)
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;   // 0x10
};
// Havok/behavior/behavior/statemachine/hkbstatemachine.h:44  (size 0x148)
class hkbStateMachine : public hkbGenerator
{
public:
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;
    class StateInfo;
    class TransitionInfoArray;
    enum StartStateMode {};   // enumerators are not in the PDB facts
    enum StateMachineSelfTransitionMode {};   // enumerators are not in the PDB facts
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;   // 0x88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;   // 0xa0
    int m_startStateId;   // 0xa8
    int m_returnToPreviousStateEventId;   // 0xac
    int m_randomTransitionEventId;   // 0xb0
    int m_transitionToNextHigherStateEventId;   // 0xb4
    int m_transitionToNextLowerStateEventId;   // 0xb8
    int m_syncVariableIndex;   // 0xbc
    int m_currentStateId;   // 0xc0
    hkBool m_wrapAroundStateId;   // 0xc4
    char m_maxSimultaneousTransitions;   // 0xc5
    hkEnum<hkbStateMachine::StartStateMode,signed char> m_startStateMode;   // 0xc6
    hkEnum<hkbStateMachine::StateMachineSelfTransitionMode,signed char> m_selfTransitionMode;   // 0xc7
    hkBool m_isActive;   // 0xc8
    hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator> m_states;   // 0xd0
    hkbStateMachine::TransitionInfoArray* m_wildcardTransitions;   // 0xe0
    hkPointerMap<int,int,hkContainerHeapAllocator>* m_stateIdToIndexMap;   // 0xe8
    hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator> m_activeTransitions;   // 0xf0
    hkArray<unsigned char,hkContainerHeapAllocator> m_transitionFlags;   // 0x100
    hkArray<unsigned char,hkContainerHeapAllocator> m_wildcardTransitionFlags;   // 0x110
    hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> m_delayedTransitions;   // 0x120
    float m_timeInState;   // 0x130
    float m_lastLocalTime;   // 0x134
    int m_previousStateId;   // 0x138
    int m_nextStartStateIndexOverride;   // 0x13c
    hkBool m_stateOrTransitionChanged;   // 0x140
    hkBool m_echoNextUpdate;   // 0x141
    hkBool m_hasEventlessWildcardTransitions;   // 0x142
    unsigned short m_sCurrentStateIndexAndEntered;   // 0x144
};
// Havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h:15  (size 0x8)
class hkPseudoRandomGenerator
{
public:
    unsigned int m_seed;   // 0x0
    unsigned int m_current;   // 0x4
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h:25  (size 0x70)
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float,hkContainerHeapAllocator> m_attributeDefaults;   // 0x10
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_variableInfos;   // 0x20
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_characterPropertyInfos;   // 0x30
    hkArray<hkbEventInfo,hkContainerHeapAllocator> m_eventInfos;   // 0x40
    hkArray<hkbVariableBounds,hkContainerHeapAllocator> m_variableBounds;   // 0x50
    hkbVariableValueSet* m_variableInitialValues;   // 0x60
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 0x68
};
// havok/source/behavior/behavior/linker/hkbsymbolidmap.h:18  (size 0x30)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    hkArray<int,hkContainerHeapAllocator> m_internalToExternalMap;   // 0x10
    hkPointerMap<int,int,hkContainerHeapAllocator> m_externalToInternalMap;   // 0x20
};
// havok/source/behavior/behavior/variables/hkbvariablevalueset.h:17  (size 0x40)
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue,hkContainerHeapAllocator> m_wordVariableValues;   // 0x10
    hkArray<hkVector4f,hkContainerHeapAllocator> m_quadVariableValues;   // 0x20
    hkArray<hkRefVariant,hkContainerHeapAllocator> m_variantVariableValues;   // 0x30
};
// Havok/behavior/behavior/statemachine/hkbstatelistener.h:25  (size 0x10)
class hkbStateListener : public hkReferencedObject
{
public:
};
// Havok/behavior/behavior/multithreaded/cpu/hkbcpuutils.h:22  (size 0x10)
struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;   // 0x0
    int m_numNodesInPartition;   // 0x4
    int m_numGeneratorsInPartition;   // 0x8
    hkBool m_runOnSpu;   // 0xc
    hkBool m_requiresOwnOutput;   // 0xd
};
// havok/source/common/base/thread/jobqueue/hkjobqueue.h:60  (size 0x10)
struct hkJob
{
    unsigned char m_jobSubType;   // 0x0
    hkEnum<hkJobType,unsigned char> m_jobType;   // 0x1
    hkEnum<hkJobSpuType,unsigned char> m_jobSpuType;   // 0x2
    unsigned short m_size;   // 0x4
    short m_threadAffinity;   // 0x6
    unsigned char pad_0008[0x8];
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:25  (size 0x20)
class hkbBehaviorJob : public hkJob
{
public:
    hkbBehaviorGraph::GenerateWorkingData* m_behaviorGenerateData;   // 0x10
    unsigned char pad_0018[0x8];
};
// havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:18  (size 0x10)
class hkbGeneratorOutput
{
public:
    struct Tracks;
    hkbGeneratorOutput::Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:127  (size 0x80)
class hkbGenerateNodesJob : public hkbBehaviorJob
{
public:
    struct CharacterInfo;
    struct VariableAndAttributeSetup;
    hkbGenerateNodesJob::CharacterInfo* m_characterInfo;   // 0x20
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;   // 0x28
    hkbGeneratorOutput::Tracks* m_tracksTemplate;   // 0x30
    hkbGenerateNodesJob::VariableAndAttributeSetup* m_variableAndAttributeSetups;   // 0x38
    hkVector4f* m_intermediateOutputTracksBufferCpu;   // 0x40
    short* m_intermediateOutputSizesSpu;   // 0x48
    unsigned int* m_intermediateOutputTracksBufferOffsetCpu;   // 0x50
    int* m_childrenIndices;   // 0x58
    float* m_attributes;   // 0x60
    unsigned int m_intermediateOutputTotalTracksBufferSizeSpu;   // 0x68
    unsigned int m_numIntermediateOutputsCpu;   // 0x6c
    unsigned short m_tracksTemplateSizeBytes;   // 0x70
    short m_childrenIndicesSizeBytes;   // 0x72
    short m_numVariableAndAttributeSetups;   // 0x74
    unsigned short m_numAttributes;   // 0x76
    unsigned char m_numNodes;   // 0x78
    unsigned char m_numIntermediateOutputsSpu;   // 0x79
    char m_nodeSetupIndexOfRootNode;   // 0x7a
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.

struct hkbRoleAttribute
{
    short m_role;
    short m_flags;
};
class hkbVariableInfo
{
public:
    enum VariableType { VARIABLE_TYPE_INVALID = -1, VARIABLE_TYPE_BOOL = 0, VARIABLE_TYPE_INT8 = 1, VARIABLE_TYPE_INT16 = 2, VARIABLE_TYPE_INT32 = 3, VARIABLE_TYPE_REAL = 4, VARIABLE_TYPE_POINTER = 5, VARIABLE_TYPE_VECTOR3 = 6, VARIABLE_TYPE_VECTOR4 = 7, VARIABLE_TYPE_QUATERNION = 8 };
    hkbRoleAttribute m_role;   // 0x0
    hkEnum<hkbVariableInfo::VariableType,signed char> m_type;   // 0x4
};
class hkbVariableValue
{
public:
    int m_value;   // 0x0
};
class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_eventNames;   // 0x10
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_attributeNames;   // 0x20
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_variableNames;   // 0x30
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_characterPropertyNames;   // 0x40
};

// src: projectanarchy_2013 Source/Behavior/Behavior/Variables/hkbVariableValue.inl:37-53 (hkbVariableValue::get<hkReal>, HK_FORCE_INLINE)
static __forceinline float hkbVariableValue_getReal(const hkbVariableValue& v)
{
    union { float r; int i; } u;
    u.i = v.m_value;
    return u.r;
}

hkVariableTweakingHelper::hkVariableTweakingHelper(hkbBehaviorGraph* behavior) throw()
    : m_behavior(behavior)
{
    m_behavior->addReference();
    hkbBehaviorGraphData* data = m_behavior->m_data;
    if (data)
    {
        const int n = data->m_variableInfos.getSize();
        hkbBehaviorGraphStringData* strings = data->m_stringData;
        for (int i = 0; i < n; i++)
        {
            const char* name = (strings && strings->m_variableNames.getSize() > i) ? strings->m_variableNames[i].cString() : "<null>";
            switch (data->m_variableInfos[i].m_type.val())
            {
            case hkbVariableInfo::VARIABLE_TYPE_BOOL:
                {
                    BoolVariableInfo info;
                    info.m_name = name;
                    info.m_value = (m_behavior->m_variableValueSet->m_wordVariableValues[i].m_value != 0);
                    info.m_tweakOn = false;
                    m_boolVariableInfo.pushBack(info);
                    m_boolIndices.pushBack(i);
                }
                break;
            case hkbVariableInfo::VARIABLE_TYPE_INT8:
            case hkbVariableInfo::VARIABLE_TYPE_INT16:
            case hkbVariableInfo::VARIABLE_TYPE_INT32:
                {
                    IntVariableInfo info;
                    info.m_name = name;
                    info.m_value = m_behavior->m_variableValueSet->m_wordVariableValues[i].m_value;
                    info.m_tweakOn = false;
                    m_intVariableInfo.pushBack(info);
                    m_intIndices.pushBack(i);
                }
                break;
            case hkbVariableInfo::VARIABLE_TYPE_REAL:
                {
                    RealVariableInfo info;
                    info.m_name = name;
                    info.m_value = hkbVariableValue_getReal(m_behavior->m_variableValueSet->m_wordVariableValues[i]);
                    info.m_tweakOn = false;
                    m_realVariableInfo.pushBack(info);
                    m_realIndices.pushBack(i);
                }
                break;
            case hkbVariableInfo::VARIABLE_TYPE_VECTOR3:
            case hkbVariableInfo::VARIABLE_TYPE_VECTOR4:
            case hkbVariableInfo::VARIABLE_TYPE_QUATERNION:
                {
                    Vector4VariableInfo info;
                    info.m_name = name;
                    const hkVector4f& v = m_behavior->m_variableValueSet->m_quadVariableValues[m_behavior->m_variableValueSet->m_wordVariableValues[i].m_value];
                    info.m_x = v(0);
                    info.m_y = v(1);
                    info.m_z = v(2);
                    info.m_w = v(3);
                    info.m_tweakOn = false;
                    m_vector4VariableInfo.pushBack(info);
                    m_vector4Indices.pushBack(i);
                }
                break;
            default:
                break;
            }
        }
    }
}
}   // namespace f4m_141f54ed0
