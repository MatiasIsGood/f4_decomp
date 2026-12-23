// src/f4staging/f4blk_141b10000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <string.h>

// @f4 0x141b111f0
namespace f4m_141b111f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

void FUN_141b111f0(BSTArrayHeapAllocator* allocator)
{
    void* data = allocator->data;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, data, false);
    allocator->data = 0;
    allocator->capacity = 0;
}
}   // namespace f4m_141b111f0

// @f4 0x141b11250
namespace f4m_141b11250 {
// Does nothing (an empty override or callback).
void FUN_141b11250()
{
}
}   // namespace f4m_141b11250

// @f4 0x141b11260
namespace f4m_141b11260 {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void*, size_t, const void*, size_t);

void FUN_141b11260(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	memmove_s((void*)auiArg2, (unsigned int)auiArg3, (const void*)auiArg0, (unsigned int)auiArg3);
	memmove_s((void*)auiArg0, (unsigned int)auiArg3, (const void*)auiArg1, (unsigned int)auiArg3);
	memmove_s((void*)auiArg1, (unsigned int)auiArg3, (const void*)auiArg2, (unsigned int)auiArg3);
}
}   // namespace f4m_141b11260

// @f4 0x141b112d0
namespace f4m_141b112d0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, uint32_t size, uint32_t align);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b112d0 {
    void* heap;
    void* data;
    uint32_t count;
};

extern "C" bool FUN_141b112d0(Cls_141b112d0* self, uint32_t count, uint32_t itemSize)
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    self->heap = heap;
    void* data = FUN_141b13f70(heap, count * itemSize, 8);
    self->data = data;
    if (data != nullptr) {
        self->count = count;
        return true;
    }
    return false;
}
}   // namespace f4m_141b112d0

// @f4 0x141b114b0
namespace f4m_141b114b0 {
class ScrapHeap;

// Frees a block back to its scrap heap.
void FUN_141b14580(ScrapHeap* pHeap, void* pBuffer);

// A scratch-pad array allocator that takes its blocks from a ScrapHeap.  src: PDB 1.10.155
struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;   // src: PDB 1.10.155
    void* pBuffer;           // src: PDB 1.10.155
    unsigned int uiAllocSize; // src: PDB 1.10.155

    void Deallocate();       // src: PDB 1.10.155
};

void BSScrapArrayAllocator::Deallocate()
{
    void* pBuffer = this->pBuffer;
    if (pBuffer != nullptr)
    {
        FUN_141b14580(this->pScrapHeap, pBuffer);
        this->pBuffer = nullptr;
        this->pScrapHeap = nullptr;
        this->uiAllocSize = 0;
    }
    else
    {
        this->uiAllocSize = 0;
    }
}
}   // namespace f4m_141b114b0

// @f4 0x141b114f0
namespace f4m_141b114f0 {
void** FUN_141b114f0(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace f4m_141b114f0

// @f4 0x141b11510
namespace f4m_141b11510 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint32_t, uint64_t, uint8_t);

bool FUN_141b11510(int64_t *argument1,uint8_t argument2,uint32_t argument3,int argument4)

{
  int64_t value1;
  uint32_t value2;
  
  value2 = 4;
  if (4 < argument3) {
    value2 = argument3;
  }
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value1 = FUN_141b0efd0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint32_t)(value2 * argument4),(uint64_t)(argument2),(uint8_t)(1));
  *argument1 = value1;
  if (value1 != 0) {
    *(uint32_t *)(argument1 + 1) = value2;
  }
  return value1 != 0;
}
}   // namespace f4m_141b11510

// @f4 0x141b115a0
namespace f4m_141b115a0 {
class MemoryManager {
public:
    void* Allocate(size_t aeSize, unsigned int aeAlignment, bool abAligned);
    void Deallocate(void* apMem, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apInitState);
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

struct MemoryManagerAccess : MemoryManager {
    static __forceinline void Init() { UpdateInitState(DAT_1438cc980, &DAT_1438cce00); }
};

static __forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManagerAccess::Init();
    }
    return *(MemoryManager*)DAT_1438cc980;
}

class BSTAlignedHeapArrayAllocatorBase {
public:
    bool Reallocate(unsigned char aucAlignment, unsigned int aiMinNewSizeInItems, unsigned int aiFrontCopyCount,
                    unsigned int aiShiftCount, unsigned int aiBackCopyCount, unsigned int aiElemSize);

    void* pBuffer;
    unsigned int iAllocSize;
};

// src: PC_PDB_2019 0x141b115a0
bool BSTAlignedHeapArrayAllocatorBase::Reallocate(unsigned char aucAlignment, unsigned int aiMinNewSizeInItems,
                                                   unsigned int aiFrontCopyCount, unsigned int aiShiftCount,
                                                   unsigned int aiBackCopyCount, unsigned int aiElemSize)
{
    unsigned int iNewSize = aiMinNewSizeInItems;
    if (iAllocSize * 2 > iNewSize)
        iNewSize = iAllocSize * 2;

    bool bSuccess;
    if (!pBuffer) {
        unsigned int iInitialSize = 4;
        if (iNewSize > iInitialSize)
            iInitialSize = iNewSize;
        pBuffer = GetMemoryManager().Allocate(iInitialSize * aiElemSize, aucAlignment, true);
        if (pBuffer)
            iAllocSize = iInitialSize;
        bSuccess = pBuffer != 0;
    } else {
        char* pNewBuffer = (char*)GetMemoryManager().Allocate(iNewSize * aiElemSize, aucAlignment, true);
        bSuccess = pNewBuffer != 0;
        if (bSuccess) {
            if (aiFrontCopyCount)
                memmove_s(pNewBuffer, aiFrontCopyCount * aiElemSize, pBuffer, aiFrontCopyCount * aiElemSize);
            if (aiBackCopyCount)
                memmove_s(pNewBuffer + (aiFrontCopyCount + aiShiftCount) * aiElemSize, aiBackCopyCount * aiElemSize,
                          (char*)pBuffer + aiFrontCopyCount * aiElemSize, aiBackCopyCount * aiElemSize);
            void* pOldBuffer = pBuffer;
            if (pOldBuffer)
                GetMemoryManager().Deallocate(pOldBuffer, true);
            pBuffer = pNewBuffer;
            iAllocSize = iNewSize;
        }
    }
    return bSuccess;
}
}   // namespace f4m_141b115a0

// @f4 0x141b11720
namespace f4m_141b11720 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_141b11720(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, true);
	apThis->u0 = 0;
	apThis->u8 = 0;
	return;
	}
	apThis->u0 = 0;
	apThis->u8 = 0;
}
}   // namespace f4m_141b11720

// @f4 0x141b11790
namespace f4m_141b11790 {
// Does nothing (an empty override or callback).
void FUN_141b11790()
{
}
}   // namespace f4m_141b11790

// @f4 0x141b117a0
namespace f4m_141b117a0 {
extern "C" void FUN_141b0f450(void* self, void* arg);
extern "C" void* FUN_141b0e470(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Result_141b117a0 {
    void* heap;
    void* unk08;
    uint32_t unk10;
};

extern "C" Result_141b117a0* FUN_141b117a0(Result_141b117a0* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    self->heap = FUN_141b0e470(&DAT_1438cc980);
    self->unk08 = nullptr;
    self->unk10 = 0;
    return self;
}
}   // namespace f4m_141b117a0

// @f4 0x141b117f0
namespace f4m_141b117f0 {
uint64_t FUN_141b13f70(uint64_t, uint64_t, uint64_t);

bool FUN_141b117f0(uint64_t *argument1,uint8_t argument2,uint32_t argument3,int argument4)



{

  int64_t value1;

  uint32_t value2;

  

  value2 = 4;

  if (4 < argument3) {

    value2 = argument3;

  }

  value1 = FUN_141b13f70((uint64_t)(*argument1),(uint64_t)(value2 * argument4),(uint64_t)(argument2));

  argument1[1] = value1;

  if (value1 != 0) {

    *(uint32_t *)(argument1 + 2) = value2;

  }

  return value1 != 0;

}
}   // namespace f4m_141b117f0

// @f4 0x141b11850
namespace f4m_141b11850 {
extern "C" {
__declspec(dllimport) int __cdecl memmove_s(void* dest, size_t numberOfElements, const void* src, size_t count);
void* FUN_141b13f70(void*, size_t, size_t);
void FUN_141b14580(void*, void*);
}

struct ScrapAlloc {
    void* heap;
    void* data;
    uint32_t capacity;
};

extern "C" bool FUN_141b11850(ScrapAlloc* self, uint8_t align, uint32_t minCap, uint32_t frontCount, uint32_t gapCount, uint32_t backCount, uint32_t elemSize) {
    uint32_t doubled = 2 * self->capacity;
    uint32_t newCap = (doubled > minCap) ? doubled : minCap;
    bool result;

    if (!self->data) {
        uint32_t allocCap = (newCap > 4) ? newCap : 4;
        self->data = FUN_141b13f70(self->heap, allocCap * elemSize, align);
        if (self->data) {
            self->capacity = allocCap;
        }
        result = (self->data != 0);
    } else {
        void* newData = FUN_141b13f70(self->heap, newCap * elemSize, align);
        result = (newData != 0);
        if (result) {
            if (frontCount) {
                uint32_t bytes = frontCount * elemSize;
                memmove_s(newData, bytes, self->data, bytes);
            }
            if (backCount) {
                uint32_t bytes = backCount * elemSize;
                memmove_s((char*)newData + (frontCount + gapCount) * elemSize, bytes, (char*)self->data + frontCount * elemSize, bytes);
            }
            FUN_141b14580(self->heap, self->data);
            self->data = newData;
            self->capacity = newCap;
        }
    }
    return result;
}
}   // namespace f4m_141b11850

// @f4 0x141b11960
namespace f4m_141b11960 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

void FUN_141b14580(unsigned __int64, unsigned __int64);

void FUN_141b11960(Object* apThis)
{
	FUN_141b14580(apThis->u0, apThis->u8);
	apThis->u8 = 0;
	apThis->u10 = 0;
}
}   // namespace f4m_141b11960

// @f4 0x141b11990
namespace f4m_141b11990 {
// Does nothing (an empty override or callback).
void FUN_141b11990()
{
}
}   // namespace f4m_141b11990

// @f4 0x141b119a0
namespace f4m_141b119a0 {
class BSTSmallArrayHeapAllocatorCore
{
public:
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        void* pHeapBuffer;
        char cInternalBuffer[8];
    } Buffer;
};

// src: PC_PDB_2019 0x141b119a0
bool BSTSmallArrayHeapAllocatorCore::Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize)
{
    bool bResult = true;
    if (auiMinNewSize * auiElemSize <= auiActualInternalBufferSize)
    {
        uiAllocSize = auiActualInternalBufferSize / auiElemSize;
    }
    else
    {
        unsigned int uiNewSize = (16 + auiElemSize - 1) / auiElemSize;
        if (auiMinNewSize > uiNewSize)
            uiNewSize = auiMinNewSize;
        const unsigned int uiBytes = uiNewSize * auiElemSize;
        void* pBuffer = MemoryManager::Instance().Allocate(uiBytes, 0, false);
        Buffer.pHeapBuffer = pBuffer;
        if (pBuffer)
        {
            uiAllocSize = uiNewSize;
            uiUsingInternalBuffer = 0;
        }
        else
        {
            bResult = false;
        }
    }
    return bResult;
}
}   // namespace f4m_141b119a0

// @f4 0x141b11a60
namespace f4m_141b11a60 {
void ourFree(void* memory);

// src: PC_PDB_2019 (BSCore/BSTSmallArray.cpp)
class BSTSmallArrayHeapAllocatorCore
{
public:
    bool Allocate(unsigned int auiMinNewSizeInItems, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);
    bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char cInternal[8];
        void* pExternal;
    } Buffer;
};

// src: PC_PDB_2019 0x141b11a60
bool BSTSmallArrayHeapAllocatorCore::Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize)
{
    if (!uiAllocSize)
        return Allocate(auiMinNewSizeInItems, auiElemSize, auiActualInternalBufferSize);

    char* pOldBuffer = reinterpret_cast<char*>(&Buffer);
    if (!uiUsingInternalBuffer)
        pOldBuffer = static_cast<char*>(Buffer.pExternal);

    char* pNewBuffer;
    if (auiMinNewSizeInItems * auiElemSize <= auiActualInternalBufferSize)
    {
        pNewBuffer = reinterpret_cast<char*>(&Buffer);
        uiAllocSize = auiActualInternalBufferSize / auiElemSize;
        uiUsingInternalBuffer = 1;
    }
    else
    {
        unsigned int uiNewSize = (auiElemSize + 15) / auiElemSize;
        unsigned int uiMinSize = auiMinNewSizeInItems > uiNewSize ? auiMinNewSizeInItems : uiNewSize;
        uiNewSize = uiMinSize > uiAllocSize * 2 ? uiMinSize : uiAllocSize * 2;
        pNewBuffer = static_cast<char*>(MemoryManager::Instance().Allocate(uiNewSize * auiElemSize, 0, false));
        if (!pNewBuffer)
            return false;
        uiAllocSize = uiNewSize;
        uiUsingInternalBuffer = 0;
    }

    if (auiFrontCopyCount && pOldBuffer != pNewBuffer)
    {
        unsigned int uiFrontBytes = auiElemSize * auiFrontCopyCount;
        memmove_s(pNewBuffer, uiFrontBytes, pOldBuffer, uiFrontBytes);
    }
    if (auiBackCopyCount && (pOldBuffer != pNewBuffer || auiShiftCount))
    {
        unsigned int uiBackBytes = auiElemSize * auiBackCopyCount;
        memmove_s(pNewBuffer + auiElemSize * (auiFrontCopyCount + auiShiftCount), uiBackBytes,
                  pOldBuffer + auiElemSize * auiFrontCopyCount, uiBackBytes);
    }

    // Q14: split the external-pointer update across both free/no-free paths with explicit returns
    char* pInternalBuffer = reinterpret_cast<char*>(&Buffer);
    if (pOldBuffer != pInternalBuffer)
    {
        ourFree(pOldBuffer);
        if (pNewBuffer != pInternalBuffer)
        {
            Buffer.pExternal = pNewBuffer;
            return true;
        }
        return true;
    }
    else if (pNewBuffer != pInternalBuffer)
    {
        Buffer.pExternal = pNewBuffer;
        return true;
    }
    return true;
}
}   // namespace f4m_141b11a60

// @f4 0x141b11be0
namespace f4m_141b11be0 {
struct Object;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_141b11be0(Object* apThis)
{
	if (!(apThis->u0 & 0x80000000))
	{
	unsigned __int64 v0 = apThis->u8;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u0 = 0x80000000;
	return;
	}
	apThis->u0 = 0x80000000;
}
}   // namespace f4m_141b11be0

// @f4 0x141b11c50
namespace f4m_141b11c50 {
struct InlineBuffer;

void FUN_140027330(void* data);
void FUN_141b11a60(InlineBuffer* buffer, uint32_t count, size_t size, uint32_t alignment,
                   uint32_t options, uint32_t stride, uint32_t inlineCapacity);
void FUN_141b11be0(InlineBuffer* buffer);

struct InlineBuffer
{
    static const uint32_t usingInlineStorage = 0x80000000u;

    uint32_t capacityAndFlags;
    union
    {
        void* allocation;
        uint64_t inlineStorage;
    };

    void* Data() { return (capacityAndFlags & usingInlineStorage) ? &inlineStorage : allocation; }

    void FUN_141b11c50(InlineBuffer& source, uint32_t count, uint32_t stride, uint32_t inlineCapacity);
};

void InlineBuffer::FUN_141b11c50(InlineBuffer& source, uint32_t count, uint32_t stride, uint32_t inlineCapacity)
{
    if (!(source.capacityAndFlags & usingInlineStorage) && count * stride > inlineCapacity)
    {
        if (!(capacityAndFlags & usingInlineStorage))
            FUN_140027330(allocation);
        capacityAndFlags = source.capacityAndFlags & ~usingInlineStorage;
        allocation = source.allocation;
        source.capacityAndFlags = usingInlineStorage;
    }
    else
    {
        FUN_141b11a60(this, count, 0, 0, 0, stride, inlineCapacity);
        memcpy(Data(), source.Data(), count * stride);
        FUN_141b11be0(&source);
    }
}
}   // namespace f4m_141b11c50
