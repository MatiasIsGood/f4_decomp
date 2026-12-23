// src/f4staging/f4blk_141d30000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x141d34010
namespace f4m_141d34010 {
void FUN_141b10d00(void* pThis);
void FUN_141b10fd0(void* pThis);

namespace BSGraphics
{
struct DepthStencilTargetProperties;

class RenderTargetManager
{
public:
    template <class T>
    struct TTargetHandles
    {
    };
};
} // namespace BSGraphics

// The heap block base of the array, constructed first and destroyed if a later base throws.
struct ArrayHeapGuard : BSTArrayHeapAllocator
{
    __forceinline ArrayHeapGuard() { FUN_141b10fd0(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { FUN_141b10d00(this); }
};

typedef BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>* DepthTargetHandlesPtr;

template <class T, class Allocator>
class BSTArrayCopy : public ArrayHeapGuard, public ArrayBaseGuard
{
public:
    BSTArrayCopy() {}
};

// src: PC_PDB_2019 0x141d34010
template class BSTArrayCopy<DepthTargetHandlesPtr, BSTArrayHeapAllocator>;
}   // namespace f4m_141d34010

// @f4 0x141d34040
namespace f4m_141d34040 {
// src: PC_PDB_2019 0x141d34040

namespace BSGraphics
{
    struct RenderTargetProperties;

    class RenderTargetManager
    {
    public:
        template <class T>
        struct TTargetHandles
        {
        };
    };
}

// The two base parts of the array have constructors of their own, defined in their own units.
void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);

typedef BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties> TTargetHandles;

// The engine's dynamic array: the allocator's block first, then the element count of BSTArrayBase.
template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray();

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

// Builds both halves; a half that fails is left empty and the failure is passed on.
template <>
BSTArray<TTargetHandles*, BSTArrayHeapAllocator>::BSTArray()
{
    try
    {
        FUN_141b10fd0(&allocator);
    }
    catch (...)
    {
        allocator.data = 0;
        throw;
    }

    try
    {
        FUN_141b10d00(&base);
    }
    catch (...)
    {
        base.size = 0;
        throw;
    }
}
}   // namespace f4m_141d34040

// @f4 0x141d34170
namespace f4m_141d34170 {
// src: PC_PDB_2019 0x141d34170


// BSTArray<T, BSTArrayHeapAllocator>::~BSTArray(): free the heap block (clearing the element
// count), destroy the shared element-count base, then destroy the allocator base.

void FUN_141b111f0(void* apAllocator);   // BSTArrayHeapAllocator::Deallocate
void FUN_141b10fc0(void* apBase);        // BSTArrayBase destructor
void FUN_141b11250(void* apAllocator);   // BSTArrayHeapAllocator destructor

struct HeapAllocStub_141d34170
{
	void FUN_141b111f0();
	void FUN_141b11250();

	void*        m_pData;       // +0x00
	unsigned int m_iCapacity;   // +0x08
	unsigned int m_uiPad;       // +0x0c

	~HeapAllocStub_141d34170() { FUN_141b11250(); }
};

struct ArrayCountStub_141d34170
{
	void FUN_141b10fc0();

	int m_iSize;      // +0x10
	int m_iCapacity;  // +0x14

	~ArrayCountStub_141d34170() { FUN_141b10fc0(); }
};

class BSTArray_141d34170
{
public:
	~BSTArray_141d34170();

	HeapAllocStub_141d34170  m_alloc;   // +0x00
	ArrayCountStub_141d34170 m_base;    // +0x10
};

BSTArray_141d34170::~BSTArray_141d34170()
{
	if (m_alloc.m_pData)
	{
		m_alloc.FUN_141b111f0();
		m_base.m_iSize = 0;
	}
}
}   // namespace f4m_141d34170

// @f4 0x141d341b0
namespace f4m_141d341b0 {
// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>*, BSTArrayHeapAllocator>::~BSTArray
// src: PC_PDB_2019 0x141d341b0
void FUN_141b10fc0(BSTArrayBase* base);               // BSTArrayBase::~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

struct AllocatorPart_141d341b0
{
    BSTArrayHeapAllocator allocator;
    ~AllocatorPart_141d341b0() { FUN_141b11250(&allocator); }
};

struct BasePart_141d341b0
{
    BSTArrayBase base;
    ~BasePart_141d341b0() { FUN_141b10fc0(&base); }
};

struct Array_141d341b0 : AllocatorPart_141d341b0, BasePart_141d341b0
{
    ~Array_141d341b0()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

void FUN_141d341b0(Array_141d341b0* array)
{
    array->~Array_141d341b0();
}
}   // namespace f4m_141d341b0

// @f4 0x141d341f0
namespace f4m_141d341f0 {
// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*, BSTArrayHeapAllocator>::~BSTArray
// src: PC_PDB_2019 0x141d341f0
void FUN_141b10fc0(BSTArrayBase* base);               // BSTArrayBase::~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

struct AllocatorPart_141d341f0
{
    BSTArrayHeapAllocator allocator;
    ~AllocatorPart_141d341f0() { FUN_141b11250(&allocator); }
};

struct BasePart_141d341f0
{
    BSTArrayBase base;
    ~BasePart_141d341f0() { FUN_141b10fc0(&base); }
};

struct Array_141d341f0 : AllocatorPart_141d341f0, BasePart_141d341f0
{
    ~Array_141d341f0()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

void FUN_141d341f0(Array_141d341f0* array)
{
    array->~Array_141d341f0();
}
}   // namespace f4m_141d341f0

// @f4 0x141d34290
namespace f4m_141d34290 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141d34910(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141d34290(void* apArg1)
{
    FUN_141d34910(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_141d34290

// @f4 0x141d344e0
namespace f4m_141d344e0 {
extern unsigned char g_142c4a948[];
__int64 FUN_141b10d80(__int64, __int64, int, int);
extern unsigned char g_142c496c8[];

inline __int64 ehdtor_14001fcf0(__int64 a0)
{
    __int64 v1001;
    v1001 = (__int64)((__int64)g_142c496c8);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1001);
    return (__int64)(v1001);
}
struct LFrame { __int64 q[3]; ~LFrame() { ehdtor_14001fcf0((__int64)this); } };

__int64 FUN_141d344e0(__int64 a0, __int64 a1)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1014;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 t6;
    v1003 = (__int64)((__int64)(a1));
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)g_142c4a948);
    {
        LFrame lframe;
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)((__int64)(a0));
        v1006 = (__int64)((__int64)(a0) + (__int64)16);
        v1007 = (unsigned int)((int)8);
        v1008 = (unsigned int)(*(int*)((char*)(v1004) + 8));
        v1009 = (__int64)((__int64)&lframe);
        v1014 = (__int64)FUN_141b10d80((__int64)(v1006), (__int64)(v1009), (int)((int)(v1008)), (int)((int)(v1007)));
    }
    if ((unsigned int)(v1014) != (unsigned int)(-1)) {
        v1023 = (unsigned int)((unsigned int)(v1014));
        v1024 = (__int64)(*(__int64*)((char*)(v1004)));
        t6 = (__int64)(v1023 << (int)3);
        v1025 = (__int64)(v1024 + t6);
        if (v1025 != (__int64)0) {
            v1026 = (__int64)(*(__int64*)((char*)(v1003)));
            *(__int64*)((char*)(v1025)) = (__int64)(v1026);
        }
    }
    return (__int64)(v1014);
}
}   // namespace f4m_141d344e0

// @f4 0x141d34550
namespace f4m_141d34550 {
extern unsigned char g_142c4a948[];
__int64 FUN_141b10d80(__int64, __int64, int, int);
extern unsigned char g_142c496c8[];

inline __int64 ehdtor_14001fcf0(__int64 a0)
{
    __int64 v1001;
    v1001 = (__int64)((__int64)g_142c496c8);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1001);
    return (__int64)(v1001);
}
struct LFrame { __int64 q[3]; ~LFrame() { ehdtor_14001fcf0((__int64)this); } };

__int64 FUN_141d34550(__int64 a0, __int64 a1)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1014;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 t6;
    v1003 = (__int64)((__int64)(a1));
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)g_142c4a948);
    {
        LFrame lframe;
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)((__int64)(a0));
        v1006 = (__int64)((__int64)(a0) + (__int64)16);
        v1007 = (unsigned int)((int)8);
        v1008 = (unsigned int)(*(int*)((char*)(v1004) + 8));
        v1009 = (__int64)((__int64)&lframe);
        v1014 = (__int64)FUN_141b10d80((__int64)(v1006), (__int64)(v1009), (int)((int)(v1008)), (int)((int)(v1007)));
    }
    if ((unsigned int)(v1014) != (unsigned int)(-1)) {
        v1023 = (unsigned int)((unsigned int)(v1014));
        v1024 = (__int64)(*(__int64*)((char*)(v1004)));
        t6 = (__int64)(v1023 << (int)3);
        v1025 = (__int64)(v1024 + t6);
        if (v1025 != (__int64)0) {
            v1026 = (__int64)(*(__int64*)((char*)(v1003)));
            *(__int64*)((char*)(v1025)) = (__int64)(v1026);
        }
    }
    return (__int64)(v1014);
}
}   // namespace f4m_141d34550

// @f4 0x141d345c0
namespace f4m_141d345c0 {
extern unsigned char g_142c4a948[];
__int64 FUN_141b10d80(__int64, __int64, int, int);
extern unsigned char g_142c496c8[];

inline __int64 ehdtor_14001fcf0(__int64 a0)
{
    __int64 v1001;
    v1001 = (__int64)((__int64)g_142c496c8);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1001);
    return (__int64)(v1001);
}
struct LFrame { __int64 q[3]; ~LFrame() { ehdtor_14001fcf0((__int64)this); } };

__int64 FUN_141d345c0(__int64 a0, __int64 a1)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1014;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 t6;
    v1003 = (__int64)((__int64)(a1));
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)g_142c4a948);
    {
        LFrame lframe;
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)((__int64)(a0));
        v1006 = (__int64)((__int64)(a0) + (__int64)16);
        v1007 = (unsigned int)((int)8);
        v1008 = (unsigned int)(*(int*)((char*)(v1004) + 8));
        v1009 = (__int64)((__int64)&lframe);
        v1014 = (__int64)FUN_141b10d80((__int64)(v1006), (__int64)(v1009), (int)((int)(v1008)), (int)((int)(v1007)));
    }
    if ((unsigned int)(v1014) != (unsigned int)(-1)) {
        v1023 = (unsigned int)((unsigned int)(v1014));
        v1024 = (__int64)(*(__int64*)((char*)(v1004)));
        t6 = (__int64)(v1023 << (int)3);
        v1025 = (__int64)(v1024 + t6);
        if (v1025 != (__int64)0) {
            v1026 = (__int64)(*(__int64*)((char*)(v1003)));
            *(__int64*)((char*)(v1025)) = (__int64)(v1026);
        }
    }
    return (__int64)(v1014);
}
}   // namespace f4m_141d345c0

// @f4 0x141d34660
namespace f4m_141d34660 {
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void FUN_141b0f450(void* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

namespace BSGraphics {
namespace RenderTargetManager {
    struct TargetHandle;
}
}

struct BSTListHeapAllocator {
    static void* Allocate(uint64_t size) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
    }
};

template <typename T, typename Allocator>
class BSTList {
public:
    struct Node {
        Node* pNext;
        Node* pPrev;
        T kItem;
    };
    Node* AllocNode() { return static_cast<Node*>(Allocator::Allocate(sizeof(Node))); }
    bool AddBack(T const& aValue);
    Node* pHead;
};

// src: PC_PDB_2019 0x141d34660
bool BSTList<BSGraphics::RenderTargetManager::TargetHandle*, BSTListHeapAllocator>::AddBack(BSGraphics::RenderTargetManager::TargetHandle* const& aValue) {
    bool bResult = false;
    if (!pHead) {
        pHead = AllocNode();
        if (pHead) {
            pHead->pNext = pHead;
            pHead->pPrev = pHead;
        }
    }
    if (pHead) {
        Node* pNode = AllocNode();
        if (pNode) {
            new (&pNode->kItem) BSGraphics::RenderTargetManager::TargetHandle*(aValue);
            pNode->pNext = pHead;
            pNode->pPrev = pHead->pPrev;
            pHead->pPrev->pNext = pNode;
            pHead->pPrev = pNode;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141d34660

// @f4 0x141d34750
namespace f4m_141d34750 {
// src: PC_PDB_2019 0x141d2f7c0 (BSGraphics/BSGraphicsUtility.cpp)
// BSTArray<NiAVObject const*, BSTArrayHeapAllocator>::AddUninitialized()

// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class NiAVObject;

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int FUN_141d34750()
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template unsigned int BSTArray<const NiAVObject*, BSTArrayHeapAllocator>::FUN_141d34750();
}   // namespace f4m_141d34750

// @f4 0x141d34790
namespace f4m_141d34790 {
// src: PC_PDB_2019 0x141d34790 (BSGraphics/BSGraphicsRenderTargetManager.cpp)
// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>*,
// BSTArrayHeapAllocator>::AddUninitialized


namespace BSGraphics
{
	struct DepthStencilTargetProperties
	{
	};

	class RenderTargetManager
	{
	public:
		template <class T>
		struct TTargetHandles
		{
			unsigned long long m_handleMask;
		};
	};
}

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int FUN_141d34790()
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template unsigned int BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>*,
								BSTArrayHeapAllocator>::FUN_141d34790();
}   // namespace f4m_141d34790

// @f4 0x141d347d0
namespace f4m_141d347d0 {
// src: PC_PDB_2019 0x141d347d0 (BSGraphics/BSGraphicsRenderTargetManager.cpp)
// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*,
// BSTArrayHeapAllocator>::AddUninitialized()


namespace BSGraphics
{
	struct RenderTargetProperties
	{
	};

	class RenderTargetManager
	{
	public:
		template <class T>
		struct TTargetHandles
		{
			unsigned long long m_handleMask;
		};
	};
}

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int FUN_141d347d0()
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template unsigned int BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*,
								BSTArrayHeapAllocator>::FUN_141d347d0();
}   // namespace f4m_141d347d0

// @f4 0x141d34810
namespace f4m_141d34810 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141d34810()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_141d34810

// @f4 0x141d34850
namespace f4m_141d34850 {
struct Holder_141d34850 {
    void** pointer;  // 00
};

// src: reasoned; copies the value the held pointer points to into *result (null without one) and returns result. Name unknown.
void** FUN_141d34850(const Holder_141d34850* holder, void** result)
{
    void** pointer = holder->pointer;
    if (pointer) {
        *result = *pointer;
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace f4m_141d34850

// @f4 0x141d34870
namespace f4m_141d34870 {
// src: REASONED conditionally replaces the shared 32-bit value and returns its previous value.
long CompareExchangeAgainstValue(volatile long* target, long expected, long replacement) {
    return _InterlockedCompareExchange(target, replacement, expected);
}
}   // namespace f4m_141d34870

// @f4 0x141d34880
namespace f4m_141d34880 {
struct BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_CubeMapRenderTargetProperties;  // BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties>

// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::CubeMapRenderTargetProperties>*, BSTArrayHeapAllocator>
struct BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_CubeMapRenderTargetPropertiesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_CubeMapRenderTargetPropertiesPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d34880

// @f4 0x141d348b0
namespace f4m_141d348b0 {
struct BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_DepthStencilTargetProperties;  // BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>

// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::DepthStencilTargetProperties>*, BSTArrayHeapAllocator>
struct BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_DepthStencilTargetPropertiesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_DepthStencilTargetPropertiesPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d348b0

// @f4 0x141d348e0
namespace f4m_141d348e0 {
struct BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_RenderTargetProperties;  // BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>

// BSTArray<BSGraphics::RenderTargetManager::TTargetHandles<BSGraphics::RenderTargetProperties>*, BSTArrayHeapAllocator>
struct BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_RenderTargetPropertiesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_RenderTargetManager_TTargetHandlesBSGraphics_RenderTargetPropertiesPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141d348e0

// @f4 0x141d34910
namespace f4m_141d34910 {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);

extern MemoryPool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141d34910(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace f4m_141d34910

// @f4 0x141d349a0
namespace f4m_141d349a0 {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* initState);

bool FUN_141d349a0(ListNode** result)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ListNode* node = (ListNode*)DAT_1438cc980.Allocate(0x18, 0, false);
    *result = node;
    if (node != NULL)
    {
        node->next = node;
        (*result)->prev = *result;
    }
    return *result != NULL;
}
}   // namespace f4m_141d349a0

// @f4 0x141d34a00
namespace f4m_141d34a00 {
// FUN_141d34a00: makes a new 24-byte node on the heap and builds a copy of the given value in it; returns the node (or
// null). The list's own fields are not used. The list, its node and the value are private stand-ins in own words;
// MemoryManager::Allocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct NodeValue
{
    void* data;
};

struct ListNode
{
    ListNode* links[2];
    NodeValue value;
};

struct NodeList
{
    ListNode* FUN_141d34a00(const NodeValue& value);
};

ListNode* NodeList::FUN_141d34a00(const NodeValue& value)
{
    ListNode* node = static_cast<ListNode*>(GetMemoryManager().Allocate(sizeof(ListNode), 0, false));
    if (node)
        new (&node->value) NodeValue(value);
    return node;
}
}   // namespace f4m_141d34a00

// @f4 0x141d34a60
namespace f4m_141d34a60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d34a60(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d34a60

// @f4 0x141d34ab0
namespace f4m_141d34ab0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141d34ab0(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_141d34ab0

// @f4 0x141d34b10
namespace f4m_141d34b10 {
// Does nothing (an empty override or callback).
void FUN_141d34b10()
{
}
}   // namespace f4m_141d34b10

// @f4 0x141d34b20
namespace f4m_141d34b20 {
// Does nothing (an empty override or callback).
void FUN_141d34b20()
{
}
}   // namespace f4m_141d34b20

// @f4 0x141d34b30
namespace f4m_141d34b30 {
// Does nothing (an empty override or callback).
void FUN_141d34b30()
{
}
}   // namespace f4m_141d34b30

// @f4 0x141d34b40
namespace f4m_141d34b40 {
void* FUN_141d34b40(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_141d34b40

// @f4 0x141d34b50
namespace f4m_141d34b50 {
// src: reasoned; atomically increments the count and returns the new value. Name unknown.
long FUN_141d34b50(volatile long* count)
{
    return _InterlockedIncrement(count);
}
}   // namespace f4m_141d34b50

// @f4 0x141d34b60
namespace f4m_141d34b60 {
// FUN_141d34b60: whether the 32-bit value at +0xFB4 is zero.
// src: reasoned (name unknown)
struct Object_141d34b60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    uint64_t unkE08;  // E08
    uint64_t unkE10;  // E10
    uint64_t unkE18;  // E18
    uint64_t unkE20;  // E20
    uint64_t unkE28;  // E28
    uint64_t unkE30;  // E30
    uint64_t unkE38;  // E38
    uint64_t unkE40;  // E40
    uint64_t unkE48;  // E48
    uint64_t unkE50;  // E50
    uint64_t unkE58;  // E58
    uint64_t unkE60;  // E60
    uint64_t unkE68;  // E68
    uint64_t unkE70;  // E70
    uint64_t unkE78;  // E78
    uint64_t unkE80;  // E80
    uint64_t unkE88;  // E88
    uint64_t unkE90;  // E90
    uint64_t unkE98;  // E98
    uint64_t unkEA0;  // EA0
    uint64_t unkEA8;  // EA8
    uint64_t unkEB0;  // EB0
    uint64_t unkEB8;  // EB8
    uint64_t unkEC0;  // EC0
    uint64_t unkEC8;  // EC8
    uint64_t unkED0;  // ED0
    uint64_t unkED8;  // ED8
    uint64_t unkEE0;  // EE0
    uint64_t unkEE8;  // EE8
    uint64_t unkEF0;  // EF0
    uint64_t unkEF8;  // EF8
    uint64_t unkF00;  // F00
    uint64_t unkF08;  // F08
    uint64_t unkF10;  // F10
    uint64_t unkF18;  // F18
    uint64_t unkF20;  // F20
    uint64_t unkF28;  // F28
    uint64_t unkF30;  // F30
    uint64_t unkF38;  // F38
    uint64_t unkF40;  // F40
    uint64_t unkF48;  // F48
    uint64_t unkF50;  // F50
    uint64_t unkF58;  // F58
    uint64_t unkF60;  // F60
    uint64_t unkF68;  // F68
    uint64_t unkF70;  // F70
    uint64_t unkF78;  // F78
    uint64_t unkF80;  // F80
    uint64_t unkF88;  // F88
    uint64_t unkF90;  // F90
    uint64_t unkF98;  // F98
    uint64_t unkFA0;  // FA0
    uint64_t unkFA8;  // FA8
    uint32_t unkFB0;  // FB0
    uint32_t value;  // FB4

    bool FUN_141d34b60();
};

bool Object_141d34b60::FUN_141d34b60()
{
    return value == 0;
}
}   // namespace f4m_141d34b60

// @f4 0x141d34b70
namespace f4m_141d34b70 {
// Does nothing (an empty override or callback).
void FUN_141d34b70()
{
}
}   // namespace f4m_141d34b70

// @f4 0x141d34b80
namespace f4m_141d34b80 {
struct ID3D11Texture2D;
struct ID3D11DepthStencilView;
struct ID3D11ShaderResourceView;

struct RenderThreadState
{
    uint32_t dirtyFlags;
    unsigned char otherMasks[0x18];
    uint32_t computeDepthStencilDirty;
    uint32_t computeDepthStencilCountsDirty;
    unsigned char otherState[4];
    bool needsUpdate;
    unsigned char otherBindings[0x4f7];
    ID3D11ShaderResourceView* computeDepthStencil[16];
    uint32_t computeDepthStencilCount[16];
};

struct RenderThreadData
{
    unsigned char otherThreadState[0x1b70];
    RenderThreadState state;
};

extern __declspec(thread) RenderThreadData* DAT_146a8cb20;
extern RenderThreadData* DAT_1461ddc68;

namespace BSGraphics
{
    // src: CommonLibF4, RE/B/BSGraphics.h
    class DepthStencilTarget
    {
    public:
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* views[4];
        ID3D11DepthStencilView* readOnlyDepthViews[4];
        ID3D11DepthStencilView* readOnlyStencilViews[4];
        ID3D11DepthStencilView* readOnlyDepthStencilViews[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };

    struct RendererData
    {
        unsigned char precedingTargets[0x1d48];
        DepthStencilTarget depthStencilTargets[13];
    };

    class Renderer
    {
    protected:
        void SetCSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget);

    private:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };

    // src: PC_PDB_2019 0x141d34b80
    void Renderer::SetCSTextureDepthStencil(unsigned int auiStage, int aiDepthStencilTarget)
    {
        ID3D11ShaderResourceView* texture = Data.depthStencilTargets[aiDepthStencilTarget].srViewDepth;
        RenderThreadData* threadData = DAT_146a8cb20;
        RenderThreadState& state = threadData ? threadData->state : DAT_1461ddc68->state;
        if (state.computeDepthStencil[auiStage] != texture)
        {
            state.computeDepthStencil[auiStage] = texture;
            state.dirtyFlags |= 1;
            state.needsUpdate = true;
            const uint32_t stageMask = 1u << auiStage;
            state.computeDepthStencilDirty |= stageMask;
            if (state.computeDepthStencilCount[auiStage] != 0)
            {
                state.computeDepthStencilCount[auiStage] = 0;
                state.computeDepthStencilCountsDirty |= stageMask;
            }
        }
    }
}
}   // namespace f4m_141d34b80

// @f4 0x141d34c10
namespace f4m_141d34c10 {
struct Object_141d34c10 {
    char unk00[0x1c];
    unsigned int mask;  // 1c
};

// src: reasoned; sets bit n of the +0x1c mask. Name unknown.
void FUN_141d34c10(Object_141d34c10* object, unsigned int n)
{
    object->mask |= 1 << n;
}
}   // namespace f4m_141d34c10

// @f4 0x141d34c30
namespace f4m_141d34c30 {
// The renderer's shadow copy of the device state.
struct ShadowState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t textureDirty;
    uint32_t samplerDirty;
    uint32_t unk24;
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
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    void* textures[16];
    uint32_t samplerModes[16];
};

struct RenderContext {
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
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint64_t unkE00;
    uint64_t unkE08;
    uint64_t unkE10;
    uint64_t unkE18;
    uint64_t unkE20;
    uint64_t unkE28;
    uint64_t unkE30;
    uint64_t unkE38;
    uint64_t unkE40;
    uint64_t unkE48;
    uint64_t unkE50;
    uint64_t unkE58;
    uint64_t unkE60;
    uint64_t unkE68;
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
    uint64_t unkE88;
    uint64_t unkE90;
    uint64_t unkE98;
    uint64_t unkEA0;
    uint64_t unkEA8;
    uint64_t unkEB0;
    uint64_t unkEB8;
    uint64_t unkEC0;
    uint64_t unkEC8;
    uint64_t unkED0;
    uint64_t unkED8;
    uint64_t unkEE0;
    uint64_t unkEE8;
    uint64_t unkEF0;
    uint64_t unkEF8;
    uint64_t unkF00;
    uint64_t unkF08;
    uint64_t unkF10;
    uint64_t unkF18;
    uint64_t unkF20;
    uint64_t unkF28;
    uint64_t unkF30;
    uint64_t unkF38;
    uint64_t unkF40;
    uint64_t unkF48;
    uint64_t unkF50;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint64_t unkFA0;
    uint64_t unkFA8;
    uint64_t unkFB0;
    uint64_t unkFB8;
    uint64_t unkFC0;
    uint64_t unkFC8;
    uint64_t unkFD0;
    uint64_t unkFD8;
    uint64_t unkFE0;
    uint64_t unkFE8;
    uint64_t unkFF0;
    uint64_t unkFF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    ShadowState state;
};

// The calling thread's render context, when it has its own.
extern __declspec(thread) RenderContext* DAT_146a8cb20;
// The default render context.
extern RenderContext* DAT_1461ddc68;

// A texture slot of the table: the texture and its alternate.
struct TextureEntry {
    void* texture;
    void* alternate;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct TextureTable {
    void FUN_141d34c30(uint32_t slot, uint32_t index, bool alternate);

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
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    TextureEntry entries[1];
};

// Binds texture `index` (or its alternate) to slot `slot` of the current context's shadow state, marking the slot
// dirty and resetting its sampler mode.
void TextureTable::FUN_141d34c30(uint32_t slot, uint32_t index, bool alternate)
{
    void* texture = alternate ? entries[index].alternate : entries[index].texture;
    RenderContext* context = DAT_146a8cb20;
    ShadowState* state = context ? &context->state : &DAT_1461ddc68->state;
    if (state->textures[slot] != texture) {
        state->textures[slot] = texture;
        uint32_t mask = 1u << slot;
        state->textureDirty |= mask;
        if (state->samplerModes[slot] != 0) {
            state->samplerModes[slot] = 0;
            state->samplerDirty |= mask;
        }
    }
}
}   // namespace f4m_141d34c30

// @f4 0x141d34cd0
namespace f4m_141d34cd0 {
struct Object_141d34cd0 {
    char unk00[0x20];
    unsigned int mask;  // 20
};

// src: reasoned; sets bit n of the +0x20 mask. Name unknown.
void FUN_141d34cd0(Object_141d34cd0* object, unsigned int n)
{
    object->mask |= 1 << n;
}
}   // namespace f4m_141d34cd0

// @f4 0x141d34cf0
namespace f4m_141d34cf0 {
struct Object_141d34cf0 {
    char unk00[0x24];
    unsigned int mask;  // 24
};

// src: reasoned; sets bit n of the +0x24 mask. Name unknown.
void FUN_141d34cf0(Object_141d34cf0* object, unsigned int n)
{
    object->mask |= 1 << n;
}
}   // namespace f4m_141d34cf0

// @f4 0x141d34d10
namespace f4m_141d34d10 {
struct Inner {
    uint8_t pad0[0x24];
    uint32_t flags;
    uint8_t pad28[0x5b8];
    uint64_t slots[64];
};

struct Context {
    uint8_t pad0[0x1b70];
    Inner inner;
};

extern Context* DAT_1461ddc68;
extern __declspec(thread) Context* DAT_146a8cb20;

void FUN_141d1ebb0();

class Renderer {
public:
    void FUN_141d34d10(uint32_t index, int slot);
};

void Renderer::FUN_141d34d10(uint32_t index, int slot)
{
    FUN_141d1ebb0();
    uint64_t value = 0;
    if (slot != -1) {
        value = *(uint64_t*)((uint8_t*)this + (int64_t)slot * 48 + 0xa90);
    }
    Context* ctx = DAT_146a8cb20;
    Inner* in;
    if (ctx != 0) {
        in = (Inner*)((uint8_t*)ctx + 0x1b70);
    } else {
        in = (Inner*)((uint8_t*)DAT_1461ddc68 + 0x1b70);
    }
    if (in->slots[index] != value) {
        in->slots[index] = value;
        in->flags |= (1u << index);
    }
}
}   // namespace f4m_141d34d10

// @f4 0x141d34e50
namespace f4m_141d34e50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_146541f8c;
extern __declspec(thread) uint32_t DAT_146a8cb18;
extern void FUN_141d1ebb0(void);

void FUN_141d34e50(int64_t argument1,uint32_t *argument2,uint32_t argument3,uint32_t argument4,uint32_t argument5)
{
  int64_t *value1;

  FUN_141d1ebb0();
  if (argument5 == 4) {
    argument5 = 3;
    value1 = *(int64_t **)
              &DAT_146a8cb18;
    ((Callback3V)(*(uint64_t *)(*value1 + 0x178)))((uint64_t)(value1), (uint64_t)(*(uint64_t *)(argument1 + 0xa70 + (int64_t)(int)argument4 * 0x30)), (uint64_t)(*(uint64_t *)(argument1 + 0xa68 + (int64_t)(int)argument4 * 0x30)));
  }
  if (((argument2[(uint64_t)argument3 + 0xb] != argument4) ||
      (argument2[(uint64_t)argument3 + 0x17] != argument5)) || (argument5 != 3)) {
    argument2[(uint64_t)argument3 + 0xb] = argument4;
    argument2[0x15] = 0xffffffff;
    argument2[(uint64_t)argument3 + 0x17] = argument5;
    *argument2 = *argument2 | 1;
  }
  if (argument3 == 0) {
    DAT_146541f8c = DAT_146541f8c + 1;
  }
  return;
}
}   // namespace f4m_141d34e50

// @f4 0x141d34ff0
namespace f4m_141d34ff0 {
namespace BSGraphics
{
    // src: modding community
    enum TextureAddressMode
    {
        TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_CLAMP_T,
        TEXTURE_ADDRESS_MODE_CLAMP_S_WRAP_T,
        TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T
    };

    // src: modding community
    enum SetRenderTargetMode
    {
        SRTM_CLEAR,
        SRTM_CLEAR_DEPTH,
        SRTM_CLEAR_STENCIL,
        SRTM_RESTORE,
        SRTM_NO_CLEAR,
        SRTM_FORCE_COPY_RESTORE,
        SRTM_INIT
    };

// Cached per-context pipeline state; changed slots are marked in the modified-bit masks.
struct RendererShadowState
{
    uint32_t stateUpdateFlags;                 // 000
    uint32_t vsResourceModifiedBits;           // 004
    uint32_t vsSamplerModifiedBits;            // 008
    uint32_t unk00C;
    uint32_t unk010;
    uint32_t psResourceModifiedBits;           // 014
    uint32_t psSamplerModifiedBits;            // 018
    uint32_t csResourceModifiedBits;           // 01C
    uint32_t csSamplerModifiedBits;            // 020
    uint32_t csUnorderedAccessModifiedBits;    // 024
    bool depthTextureBound;                    // 028
    bool stencilTextureBound;                  // 029
    uint16_t unk02A;
    uint32_t unk02C, unk030, unk034, unk038, unk03C, unk040, unk044, unk048;
    int depthStencilTarget;                    // 04C
    int depthStencilSlice;                     // 050
    int cubeMapRenderTarget;                   // 054
    int cubeMapRenderTargetView;               // 058
    uint32_t unk05C, unk060, unk064, unk068, unk06C, unk070, unk074, unk078;
    SetRenderTargetMode depthStencilTargetMode;     // 07C
    SetRenderTargetMode cubeMapRenderTargetMode;    // 080
    uint32_t unk084;
    int currentDepthStencilTarget;             // 088
    int currentCubeMapRenderTarget;            // 08C
    uint32_t unk090, unk094, unk098, unk09C, unk0A0, unk0A4, unk0A8, unk0AC;
    uint32_t unk0B0, unk0B4, unk0B8, unk0BC, unk0C0, unk0C4, unk0C8, unk0CC;
    uint32_t unk0D0, unk0D4, unk0D8;
    uint32_t vsTextureAddressMode[16];         // 0DC
    uint32_t unk11C, unk120, unk124, unk128, unk12C, unk130, unk134, unk138;
    uint32_t unk13C, unk140, unk144, unk148, unk14C, unk150, unk154, unk158;
    uint32_t unk15C;
    void* vsTexture[16];                       // 160
    uint32_t vsTextureMinLodMode[16];          // 1E0
    uint32_t unk220, unk224, unk228, unk22C, unk230, unk234, unk238, unk23C;
    uint32_t unk240, unk244, unk248, unk24C, unk250, unk254, unk258, unk25C;
    uint32_t unk260, unk264, unk268, unk26C, unk270, unk274, unk278, unk27C;
    uint32_t unk280, unk284, unk288, unk28C, unk290, unk294, unk298, unk29C;
    uint32_t unk2A0, unk2A4, unk2A8, unk2AC, unk2B0, unk2B4, unk2B8, unk2BC;
    uint32_t unk2C0, unk2C4, unk2C8, unk2CC, unk2D0, unk2D4, unk2D8, unk2DC;
    uint32_t unk2E0, unk2E4, unk2E8, unk2EC, unk2F0, unk2F4, unk2F8, unk2FC;
    uint32_t unk300, unk304, unk308, unk30C, unk310, unk314, unk318, unk31C;
    uint32_t unk320, unk324, unk328, unk32C, unk330, unk334, unk338, unk33C;
    uint32_t unk340, unk344, unk348, unk34C, unk350, unk354, unk358, unk35C;
    uint32_t psTextureAddressMode[16];         // 360
    uint32_t psTextureFilterMode[16];          // 3A0
    void* psTexture[16];                       // 3E0
    uint32_t psTextureMinLodMode[16];          // 460
    uint32_t unk4A0, unk4A4, unk4A8, unk4AC, unk4B0, unk4B4, unk4B8, unk4BC;
    uint32_t unk4C0, unk4C4, unk4C8, unk4CC, unk4D0, unk4D4, unk4D8, unk4DC;
    uint32_t unk4E0, unk4E4, unk4E8, unk4EC, unk4F0, unk4F4, unk4F8, unk4FC;
    uint32_t unk500, unk504, unk508, unk50C, unk510, unk514, unk518, unk51C;
    void* csTexture[16];                       // 520
    uint32_t csTextureMinLodMode[16];          // 5A0
    void* csUnorderedAccessView[8];            // 5E0
};
}

// src: reasoned name
// A rendering context; each thread may have its own, otherwise the default one is used.
struct RenderThreadContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    uint64_t unkA80, unkA88, unkA90, unkA98, unkAA0, unkAA8, unkAB0, unkAB8;
    uint64_t unkAC0, unkAC8, unkAD0, unkAD8, unkAE0, unkAE8, unkAF0, unkAF8;
    uint64_t unkB00, unkB08, unkB10, unkB18, unkB20, unkB28, unkB30, unkB38;
    uint64_t unkB40, unkB48, unkB50, unkB58, unkB60, unkB68, unkB70, unkB78;
    uint64_t unkB80, unkB88, unkB90, unkB98, unkBA0, unkBA8, unkBB0, unkBB8;
    uint64_t unkBC0, unkBC8, unkBD0, unkBD8, unkBE0, unkBE8, unkBF0, unkBF8;
    uint64_t unkC00, unkC08, unkC10, unkC18, unkC20, unkC28, unkC30, unkC38;
    uint64_t unkC40, unkC48, unkC50, unkC58, unkC60, unkC68, unkC70, unkC78;
    uint64_t unkC80, unkC88, unkC90, unkC98, unkCA0, unkCA8, unkCB0, unkCB8;
    uint64_t unkCC0, unkCC8, unkCD0, unkCD8, unkCE0, unkCE8, unkCF0, unkCF8;
    uint64_t unkD00, unkD08, unkD10, unkD18, unkD20, unkD28, unkD30, unkD38;
    uint64_t unkD40, unkD48, unkD50, unkD58, unkD60, unkD68, unkD70, unkD78;
    uint64_t unkD80, unkD88, unkD90, unkD98, unkDA0, unkDA8, unkDB0, unkDB8;
    uint64_t unkDC0, unkDC8, unkDD0, unkDD8, unkDE0, unkDE8, unkDF0, unkDF8;
    uint64_t unkE00, unkE08, unkE10, unkE18, unkE20, unkE28, unkE30, unkE38;
    uint64_t unkE40, unkE48, unkE50, unkE58, unkE60, unkE68, unkE70, unkE78;
    uint64_t unkE80, unkE88, unkE90, unkE98, unkEA0, unkEA8, unkEB0, unkEB8;
    uint64_t unkEC0, unkEC8, unkED0, unkED8, unkEE0, unkEE8, unkEF0, unkEF8;
    uint64_t unkF00, unkF08, unkF10, unkF18, unkF20, unkF28, unkF30, unkF38;
    uint64_t unkF40, unkF48, unkF50, unkF58, unkF60, unkF68, unkF70, unkF78;
    uint64_t unkF80, unkF88, unkF90, unkF98, unkFA0, unkFA8, unkFB0, unkFB8;
    uint64_t unkFC0, unkFC8, unkFD0, unkFD8, unkFE0, unkFE8, unkFF0, unkFF8;
    uint64_t unk1000, unk1008, unk1010, unk1018, unk1020, unk1028, unk1030, unk1038;
    uint64_t unk1040, unk1048, unk1050, unk1058, unk1060, unk1068, unk1070, unk1078;
    uint64_t unk1080, unk1088, unk1090, unk1098, unk10A0, unk10A8, unk10B0, unk10B8;
    uint64_t unk10C0, unk10C8, unk10D0, unk10D8, unk10E0, unk10E8, unk10F0, unk10F8;
    uint64_t unk1100, unk1108, unk1110, unk1118, unk1120, unk1128, unk1130, unk1138;
    uint64_t unk1140, unk1148, unk1150, unk1158, unk1160, unk1168, unk1170, unk1178;
    uint64_t unk1180, unk1188, unk1190, unk1198, unk11A0, unk11A8, unk11B0, unk11B8;
    uint64_t unk11C0, unk11C8, unk11D0, unk11D8, unk11E0, unk11E8, unk11F0, unk11F8;
    uint64_t unk1200, unk1208, unk1210, unk1218, unk1220, unk1228, unk1230, unk1238;
    uint64_t unk1240, unk1248, unk1250, unk1258, unk1260, unk1268, unk1270, unk1278;
    uint64_t unk1280, unk1288, unk1290, unk1298, unk12A0, unk12A8, unk12B0, unk12B8;
    uint64_t unk12C0, unk12C8, unk12D0, unk12D8, unk12E0, unk12E8, unk12F0, unk12F8;
    uint64_t unk1300, unk1308, unk1310, unk1318, unk1320, unk1328, unk1330, unk1338;
    uint64_t unk1340, unk1348, unk1350, unk1358, unk1360, unk1368, unk1370, unk1378;
    uint64_t unk1380, unk1388, unk1390, unk1398, unk13A0, unk13A8, unk13B0, unk13B8;
    uint64_t unk13C0, unk13C8, unk13D0, unk13D8, unk13E0, unk13E8, unk13F0, unk13F8;
    uint64_t unk1400, unk1408, unk1410, unk1418, unk1420, unk1428, unk1430, unk1438;
    uint64_t unk1440, unk1448, unk1450, unk1458, unk1460, unk1468, unk1470, unk1478;
    uint64_t unk1480, unk1488, unk1490, unk1498, unk14A0, unk14A8, unk14B0, unk14B8;
    uint64_t unk14C0, unk14C8, unk14D0, unk14D8, unk14E0, unk14E8, unk14F0, unk14F8;
    uint64_t unk1500, unk1508, unk1510, unk1518, unk1520, unk1528, unk1530, unk1538;
    uint64_t unk1540, unk1548, unk1550, unk1558, unk1560, unk1568, unk1570, unk1578;
    uint64_t unk1580, unk1588, unk1590, unk1598, unk15A0, unk15A8, unk15B0, unk15B8;
    uint64_t unk15C0, unk15C8, unk15D0, unk15D8, unk15E0, unk15E8, unk15F0, unk15F8;
    uint64_t unk1600, unk1608, unk1610, unk1618, unk1620, unk1628, unk1630, unk1638;
    uint64_t unk1640, unk1648, unk1650, unk1658, unk1660, unk1668, unk1670, unk1678;
    uint64_t unk1680, unk1688, unk1690, unk1698, unk16A0, unk16A8, unk16B0, unk16B8;
    uint64_t unk16C0, unk16C8, unk16D0, unk16D8, unk16E0, unk16E8, unk16F0, unk16F8;
    uint64_t unk1700, unk1708, unk1710, unk1718, unk1720, unk1728, unk1730, unk1738;
    uint64_t unk1740, unk1748, unk1750, unk1758, unk1760, unk1768, unk1770, unk1778;
    uint64_t unk1780, unk1788, unk1790, unk1798, unk17A0, unk17A8, unk17B0, unk17B8;
    uint64_t unk17C0, unk17C8, unk17D0, unk17D8, unk17E0, unk17E8, unk17F0, unk17F8;
    uint64_t unk1800, unk1808, unk1810, unk1818, unk1820, unk1828, unk1830, unk1838;
    uint64_t unk1840, unk1848, unk1850, unk1858, unk1860, unk1868, unk1870, unk1878;
    uint64_t unk1880, unk1888, unk1890, unk1898, unk18A0, unk18A8, unk18B0, unk18B8;
    uint64_t unk18C0, unk18C8, unk18D0, unk18D8, unk18E0, unk18E8, unk18F0, unk18F8;
    uint64_t unk1900, unk1908, unk1910, unk1918, unk1920, unk1928, unk1930, unk1938;
    uint64_t unk1940, unk1948, unk1950, unk1958, unk1960, unk1968, unk1970, unk1978;
    uint64_t unk1980, unk1988, unk1990, unk1998, unk19A0, unk19A8, unk19B0, unk19B8;
    uint64_t unk19C0, unk19C8, unk19D0, unk19D8, unk19E0, unk19E8, unk19F0, unk19F8;
    uint64_t unk1A00, unk1A08, unk1A10, unk1A18, unk1A20, unk1A28, unk1A30, unk1A38;
    uint64_t unk1A40, unk1A48, unk1A50, unk1A58, unk1A60, unk1A68, unk1A70, unk1A78;
    uint64_t unk1A80, unk1A88, unk1A90, unk1A98, unk1AA0, unk1AA8, unk1AB0, unk1AB8;
    uint64_t unk1AC0, unk1AC8, unk1AD0, unk1AD8, unk1AE0, unk1AE8, unk1AF0, unk1AF8;
    uint64_t unk1B00, unk1B08, unk1B10, unk1B18, unk1B20, unk1B28, unk1B30, unk1B38;
    uint64_t unk1B40, unk1B48, unk1B50, unk1B58, unk1B60, unk1B68;
    BSGraphics::RendererShadowState shadowState;  // 1B70
};

extern __declspec(thread) RenderThreadContext* DAT_146a8cb20;
extern RenderThreadContext* DAT_1461ddc68;

namespace BSGraphics
{
struct RenderTargetData
{
    void* resourceView;            // 00
    void* copyResourceView;        // 08
    void* unorderedAccessView;     // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct DepthStencilTargetData
{
    void* depthResourceView;       // 00
    void* stencilResourceView;     // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint64_t unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088;
    uint64_t unk090;
};

struct CubeMapRenderTargetData
{
    uint64_t unk00;
    void* resourceView;            // 08
    uint64_t unk010, unk018, unk020, unk028, unk030, unk038;
};

class Renderer
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990, unk998, unk9A0, unk9A8, unk9B0, unk9B8;
    uint64_t unk9C0, unk9C8, unk9D0, unk9D8, unk9E0, unk9E8, unk9F0, unk9F8;
    uint64_t unkA00, unkA08, unkA10, unkA18, unkA20, unkA28, unkA30, unkA38;
    uint64_t unkA40, unkA48, unkA50, unkA58, unkA60, unkA68, unkA70, unkA78;
    RenderTargetData renderTargets[103];               // A80
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    DepthStencilTargetData depthStencilTargets[12];    // 1DE0
    uint64_t unk2500, unk2508, unk2510, unk2518, unk2520, unk2528, unk2530, unk2538;
    CubeMapRenderTargetData cubeMapRenderTargets[1];   // 2540
    uint64_t unk2580;

protected:
    // src: PC_PDB_2019 0x141d34ff0
    void SetTextureDepth(uint32_t slot, int target);
};

// src: PC_PDB_2019 0x141d34ff0
void Renderer::SetTextureDepth(uint32_t slot, int target)
{
    void* view = depthStencilTargets[target].depthResourceView;
    RenderThreadContext* context = DAT_146a8cb20;
    RendererShadowState* state;
    if (context) {
        state = &context->shadowState;
    } else {
        state = &DAT_1461ddc68->shadowState;
    }
    if (state->psTexture[slot] != view) {
        state->psTexture[slot] = view;
        state->stateUpdateFlags |= 1;
        state->depthTextureBound = true;
        state->psResourceModifiedBits |= 1 << slot;
        if (state->psTextureMinLodMode[slot] != 0) {
            state->psTextureMinLodMode[slot] = 0;
            state->psSamplerModifiedBits |= 1 << slot;
        }
    }
}
}
}   // namespace f4m_141d34ff0
