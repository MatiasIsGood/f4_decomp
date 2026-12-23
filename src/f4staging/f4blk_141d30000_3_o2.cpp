// src/f4staging/f4blk_141d30000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141d33110
namespace f4m_141d33110 {
struct Object_141d33110
{
    uint32_t FUN_141d33110(int32_t index) const;

    uint8_t unk00[0xDC4];
    uint32_t values[1]; // 0xDC4
};

// Returns the value at the index.
uint32_t Object_141d33110::FUN_141d33110(int32_t index) const
{
    return values[index];
}
}   // namespace f4m_141d33110

// @f4 0x141d33130
namespace f4m_141d33130 {
struct Object_141d33130
{
    uint32_t FUN_141d33130(int32_t index) const;

    uint8_t unk00[0xF54];
    uint32_t values[1]; // 0xF54
};

// Returns the value at the index.
uint32_t Object_141d33130::FUN_141d33130(int32_t index) const
{
    return values[index];
}
}   // namespace f4m_141d33130

// @f4 0x141d33150
namespace f4m_141d33150 {
// Two flag bytes passed by value.
struct FUN_141d33150_Flags
{
    uint8_t mode;
    uint8_t forced;
};

// Reasoned: whether the mode is 1 or the forced flag is set.
bool FUN_141d33150(void* unused, FUN_141d33150_Flags flags)
{
    if (flags.mode == 1 || flags.forced)
        return true;
    return false;
}
}   // namespace f4m_141d33150

// @f4 0x141d33170
namespace f4m_141d33170 {
namespace BSGraphics {

struct TargetPersistency {
    uint8_t mode;
    uint8_t flags;
};

extern void* DAT_1465422d0[];
extern void* DAT_146542650;
extern void* DAT_146542658;
extern int64_t DAT_146542660[];
extern int64_t DAT_146542980[];
extern void* DAT_1465425f0[];
extern TargetPersistency DAT_1465429e0[];
extern TargetPersistency DAT_146542aa8[];
extern TargetPersistency DAT_146542ac0;

class RenderTargetManager {
public:
    void InitializeTargets();
private:
    uint8_t pRenderTargetDataA[3200];
    uint8_t pDepthStencilTargetDataA[288];
    uint8_t pCubeMapRenderTargetDataA[36];
    uint32_t RenderTargetIdA[100];
    uint32_t DepthStencilTargetIdA[12];
    uint32_t CubeMapRenderTargetIdA[1];
};

// src: PC_PDB_2019 0x141d33170
void RenderTargetManager::InitializeTargets()
{
    for (unsigned int i = 0; i < 99; i++) {
        RenderTargetIdA[i + 1] = 0xffffffff;
        DAT_146542660[i + 1] = 0;
        DAT_1465422d0[i + 1] = 0;
        DAT_1465429e0[i + 1].mode = 2;
        DAT_1465429e0[i + 1].flags = 0;
    }
    for (unsigned int i = 0; i < 11; i++) {
        DepthStencilTargetIdA[i + 1] = 0xffffffff;
        DAT_146542980[i + 1] = 0;
        DAT_1465425f0[i + 1] = 0;
        DAT_146542aa8[i + 1].mode = 2;
        DAT_146542aa8[i + 1].flags = 0;
    }
    CubeMapRenderTargetIdA[0] = 0xffffffff;
    DAT_146542658 = 0;
    DAT_146542650 = 0;
    DAT_146542ac0.mode = 2;
    DAT_146542ac0.flags = 0;
    RenderTargetIdA[0] = 0;
    DAT_146542660[0] = -1;
    DAT_1465429e0[0].mode = 1;
    DepthStencilTargetIdA[0] = 0;
    DAT_146542980[0] = -1;
    DAT_146542aa8[0].mode = 1;
}

}
}   // namespace f4m_141d33170

// @f4 0x141d33280
namespace f4m_141d33280 {
extern char DAT_1461e0900;
extern char DAT_142e37170;

void FUN_141d14e50(void* table, int index, void* key, void* arg);

void FUN_141d33280(void* unused, void* arg)
{
    FUN_141d14e50(&DAT_1461e0900, -1, &DAT_142e37170, arg);
}
}   // namespace f4m_141d33280

// @f4 0x141d332a0
namespace f4m_141d332a0 {
extern char DAT_1461e0900[];
extern char DAT_142e37170[];
void FUN_141d15160(void*, unsigned int, void*, unsigned __int64);

void FUN_141d332a0(void*, unsigned __int64 auiArg1)
{
	FUN_141d15160(DAT_1461e0900, (unsigned int)auiArg1 | 0xffffffff, DAT_142e37170, auiArg1);
}
}   // namespace f4m_141d332a0

// @f4 0x141d332c0
namespace f4m_141d332c0 {
extern char DAT_1461e0900[];
extern char DAT_142e37170[];
void FUN_141d154c0(void*, unsigned int, void*, unsigned __int64);

void FUN_141d332c0(void*, unsigned __int64 auiArg1)
{
	FUN_141d154c0(DAT_1461e0900, (unsigned int)auiArg1 | 0xffffffff, DAT_142e37170, auiArg1);
}
}   // namespace f4m_141d332c0

// @f4 0x141d332e0
namespace f4m_141d332e0 {
extern uint8_t DAT_1461e0900;
void* FUN_141d15680(void*);

void* FUN_141d332e0(void) {
    return FUN_141d15680(&DAT_1461e0900);
}
}   // namespace f4m_141d332e0

// @f4 0x141d33300
namespace f4m_141d33300 {
extern uint8_t DAT_1461e0900;
void* FUN_141d157a0(void*);

void* FUN_141d33300(void) {
    return FUN_141d157a0(&DAT_1461e0900);
}
}   // namespace f4m_141d33300

// @f4 0x141d33320
namespace f4m_141d33320 {
extern uint8_t DAT_1461e0900;
void* FUN_141d158c0(void*);

void* FUN_141d33320(void) {
    return FUN_141d158c0(&DAT_1461e0900);
}
}   // namespace f4m_141d33320

// @f4 0x141d33340
namespace f4m_141d33340 {
// name: CAS on -1

// src: reasoned name (lock-free compare-and-swap on a reference count: claims the count if it is

bool TryAcquireOwner_141d33340(void* object, uint32_t owner, uint32_t* previousOwner, void** previousObject)
{
    uint32_t* count = reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 8);
    uint32_t observed = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(count), static_cast<long>(owner), -1));
    if (observed != owner && observed != 0xffffffff)
        return false;
    *previousOwner = *reinterpret_cast<uint32_t*>(object);
    *previousObject = object;
    return true;
}
}   // namespace f4m_141d33340

// @f4 0x141d33370
namespace f4m_141d33370 {
// Reasoned: marks the slot (0x08) as -1 if it still holds the expected value; reports -1.
struct FUN_141d33370_Slot
{
    long FUN_141d33370(long expected, uint32_t* result);

    uint64_t      unk00;
    volatile long value; // 0x08
};

long FUN_141d33370_Slot::FUN_141d33370(long expected, uint32_t* result)
{
    long previous = _InterlockedCompareExchange(&value, -1, expected);
    *result = 0xFFFFFFFF;
    return previous;
}
}   // namespace f4m_141d33370

// @f4 0x141d33390
namespace f4m_141d33390 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141d33390(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141d33390

// @f4 0x141d333b0
namespace f4m_141d333b0 {
struct Object;
struct Type1_0;
struct Arg1;
struct Type3_8;

struct Object
{
	Type1_0* p0;
	Type3_8* p8;
};

struct Type1_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
	unsigned char u11;
	unsigned char u12;
	unsigned char u13;
	unsigned int u14;
	unsigned int u18;
	unsigned char u1c;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned char u10;
	unsigned char u11;
	unsigned char u12;
	unsigned char u13;
	unsigned int u14;
	unsigned int u18;
	unsigned char u1c;
};

struct Type3_8
{
	Arg1* p0;
};



unsigned int FUN_141d333b0(Object* apThis, Arg1* apArg1)
{
	Type1_0* v0 = apThis->p0;
	if (apArg1->u0 == v0->u0)
	{
	if (apArg1->u4 == v0->u4)
	{
	if (apArg1->u8 == v0->u8)
	{
	if (apArg1->uc == v0->uc)
	{
	if (apArg1->u10 == (unsigned char)v0->u10)
	{
	if (apArg1->u11 == (unsigned char)v0->u11)
	{
	if (apArg1->u12 == (unsigned char)v0->u12)
	{
	if (apArg1->u13 == (unsigned char)v0->u13)
	{
	if (apArg1->u14 == v0->u14)
	{
	if (apArg1->u18 == v0->u18)
	{
	if (apArg1->u1c == (unsigned char)v0->u1c)
	{
	Type3_8* v1 = apThis->p8;
	apThis->p8->p0 = apArg1;
	return 0;
	}
	}
	}
	}
	}
	}
	}
	}
	}
	}
	}
	return 1;
}
}   // namespace f4m_141d333b0

// @f4 0x141d33430
namespace f4m_141d33430 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141d33430(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141d33430

// @f4 0x141d33450
namespace f4m_141d33450 {
struct Object;
struct Type1_0;
struct Arg1;
struct Type3_8;

struct Object
{
	Type1_0* p0;
	Type3_8* p8;
};

struct Type1_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Type3_8
{
	Arg1* p0;
};



unsigned int FUN_141d33450(Object* apThis, Arg1* apArg1)
{
	Type1_0* v0 = apThis->p0;
	if (apArg1->u0 == v0->u0)
	{
	if (apArg1->u4 == v0->u4)
	{
	if (apArg1->u8 == v0->u8)
	{
	if (apArg1->uc == v0->uc)
	{
	if (apArg1->u10 == v0->u10)
	{
	if (apArg1->u14 == (unsigned char)v0->u14)
	{
	if (apArg1->u15 == (unsigned char)v0->u15)
	{
	if (apArg1->u16 == (unsigned char)v0->u16)
	{
	if (apArg1->u17 == (unsigned char)v0->u17)
	{
	Type3_8* v1 = apThis->p8;
	apThis->p8->p0 = apArg1;
	return 0;
	}
	}
	}
	}
	}
	}
	}
	}
	}
	return 1;
}
}   // namespace f4m_141d33450

// @f4 0x141d334c0
namespace f4m_141d334c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141d334c0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141d334c0

// @f4 0x141d334e0
namespace f4m_141d334e0 {
struct KeyData_141d334e0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10;
    uint8_t pad11[3];
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct KeyHolder_141d334e0 {
    KeyData_141d334e0* data;
    KeyData_141d334e0** out;
};

int FUN_141d334e0(KeyHolder_141d334e0* holder, KeyData_141d334e0* candidate)
{
    KeyData_141d334e0* data = holder->data;

    if (candidate->unk00 == data->unk00
        && candidate->unk04 == data->unk04
        && candidate->unk08 == data->unk08
        && candidate->unk0c == data->unk0c
        && candidate->unk10 == data->unk10
        && candidate->unk14 == data->unk14
        && candidate->unk18 == data->unk18
        && candidate->unk1c == data->unk1c
        && candidate->unk20 == data->unk20)
    {
        *holder->out = candidate;
        return 0;
    }
    return 1;
}
}   // namespace f4m_141d334e0

// @f4 0x141d33550
namespace f4m_141d33550 {
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
    friend MemoryManager& GetMemoryManager() throw();
protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
inline MemoryManager& GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)DAT_1438cc980;
}

template <class T>
class BSTListConstIterator
{
public:
    struct Node { Node* pNext; Node* pPrev; T kItem; };
    Node* pNode;
    BSTListConstIterator(const BSTListConstIterator& arOther) throw() : pNode(arOther.pNode) {}
    const T& operator*() const throw() { return pNode->kItem; }
    BSTListConstIterator& operator++() throw() { pNode = pNode->pNext; return *this; }
    bool operator!=(const BSTListConstIterator& arOther) const throw() { return pNode != arOther.pNode; }
};

class BSTListHeapAllocator;
template <class T, class A>
class BSTList
{
public:
    BSTListConstIterator<T> begin() const throw();
    BSTListConstIterator<T> end() const throw();
    bool AddBack(const T& aValue) throw();
};

namespace BSGraphics
{
    struct CubeMapRenderTargetProperties;
    class RenderTargetManager;

    class Renderer
    {
        friend class RenderTargetManager;
    protected:
        unsigned int CreateCubeMapRenderTarget(int aId, const wchar_t* apName, const CubeMapRenderTargetProperties& aProperties) throw();
    };

    class RenderTargetManager
    {
    public:
        struct Persistency
        {
            unsigned char eType;
            unsigned char ePad;
        };

        struct TargetHandle
        {
            unsigned int uiID;
            long lRefCount;
            long lOwner;

            TargetHandle() throw() : uiID(0xffffffff), lRefCount(0), lOwner(-1) {}
            static void* operator new(unsigned __int64 aSize) throw() { return GetMemoryManager().Allocate(aSize, 0, false); }

            bool TryReserve(int aTarget, unsigned int& arId, TargetHandle*& apReservation) throw()
            {
                long lPrev = _InterlockedCompareExchange(&lOwner, aTarget, -1);
                if (lPrev == aTarget || lPrev == -1)
                {
                    arId = uiID;
                    apReservation = this;
                    return true;
                }
                return false;
            }
        };

        template <class T>
        struct TTargetHandles
        {
            char pad00[0x28];
            BSTList<TargetHandle*, BSTListHeapAllocator> HandleList;
        };

    private:
        template <class T>
        void AcquireTarget(int aTarget, Persistency aPersistency, const T& arProperties, unsigned int& arId, TargetHandle*& apReservationA, TTargetHandles<T>* apTargetHandle);
    };
}

extern BSGraphics::Renderer DAT_1461e0900;
extern const wchar_t DAT_142e37170[];

// src: PC_PDB_2019 0x141d33550
template <class T>
void BSGraphics::RenderTargetManager::AcquireTarget(int aTarget, Persistency aPersistency, const T& arProperties, unsigned int& arId, TargetHandle*& apReservationA, TTargetHandles<T>* apTargetHandle)
{
    if (apReservationA == (TargetHandle*)-1)
        return;
    if (arId == 0xffffffff)
    {
        if (aPersistency.eType == 2)
        {
            arId = DAT_1461e0900.CreateCubeMapRenderTarget(-1, DAT_142e37170, arProperties);
        }
        else if (!apReservationA || !apReservationA->TryReserve(aTarget, arId, apReservationA))
        {
            bool bFound = false;
            for (TargetHandle* pHandle : apTargetHandle->HandleList)
            {
                if (pHandle->lOwner == -1 && pHandle->TryReserve(aTarget, arId, apReservationA))
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
            {
                TargetHandle* pNew = new TargetHandle;
                TargetHandle* handle = pNew;
                pNew->uiID = DAT_1461e0900.CreateCubeMapRenderTarget(-1, DAT_142e37170, arProperties);
                pNew->TryReserve(aTarget, arId, apReservationA);
                apTargetHandle->HandleList.AddBack(handle);
            }
        }
    }
    TargetHandle* pReservation = apReservationA;
    if (pReservation != (TargetHandle*)-1 && aPersistency.eType != 2)
        _InterlockedIncrement(&pReservation->lRefCount);
}

template void BSGraphics::RenderTargetManager::AcquireTarget<BSGraphics::CubeMapRenderTargetProperties>(int, Persistency, const BSGraphics::CubeMapRenderTargetProperties&, unsigned int&, TargetHandle*&, TTargetHandles<BSGraphics::CubeMapRenderTargetProperties>*);
}   // namespace f4m_141d33550

// @f4 0x141d33720
namespace f4m_141d33720 {
namespace BSGraphics
{
struct RenderTargetProperties
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    int eFormat;
    unsigned int uiMultiSample;
    bool bCopyable;
    bool bSupportUnorderedAccess;
    bool bAllowMipGeneration;
    bool bForceLinear;
    int iMipLevel;
    unsigned int uiTextureTarget;
    bool bEnableFastClear;
};

// src: PC_PDB_2019 for the name; only its size (0x18) matters here, as the stride to the handle list.
struct DepthStencilTargetProperties
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiArraySize;
    bool bCopyable;
    bool bSupportUnorderedAccess;
    bool bStencil;
    unsigned int uiMultiSample;
    unsigned int uiTextureTarget;
};

struct Renderer
{
    uint8_t pad0[0x1000];
};

struct RenderTargetManager
{
    struct Persistency
    {
        unsigned char m_Persistency;
        bool m_KeepTarget;
    };

    struct TargetHandle
    {
        unsigned int TargetId;
        long AcquireCount;
        long Reserved;
    };

    struct TTargetHandles
    {
        DepthStencilTargetProperties Properties;
        uint8_t pad18[8];
    };

    void AcquireTarget(int aTarget, Persistency aPersistency,
                       const DepthStencilTargetProperties& arProperties, unsigned int& arId,
                       TargetHandle*& apReservationA, TTargetHandles* apTargetHandle);
};
}

extern BSGraphics::Renderer DAT_1461e0900;
extern const char DAT_142e37170[];
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// BSGraphics::Renderer::CreateDepthStencilTarget
extern int FUN_141d15160(BSGraphics::Renderer* renderer, int id, const char* name,
                         const BSGraphics::DepthStencilTargetProperties& properties);

struct Node
{
    Node* pNext;
    unsigned char pad8[8];
    BSGraphics::RenderTargetManager::TargetHandle* pHandle;
};

struct Iter
{
    Node* pNode;
    void next() { pNode = pNode->pNext; }
};

extern void FUN_141d35630(void* list, Iter* iter);
extern void FUN_141d356e0(void* list, Iter* iter);
extern void FUN_141d34660(void* list, BSGraphics::RenderTargetManager::TargetHandle* const& handle);
extern void FUN_141b0f450(char* allocator, unsigned int* state);
extern void* FUN_141b0efd0(char* allocator, unsigned long long size, unsigned int align, bool threadScrap);

// src: PC_PDB_2019 0x141d33720 (the depth-stencil instance; sibling 0x141d338f0 is the render-target one)
void BSGraphics::RenderTargetManager::AcquireTarget(int aTarget, Persistency aPersistency,
                                                    const DepthStencilTargetProperties& arProperties,
                                                    unsigned int& arId, TargetHandle*& apReservationA,
                                                    TTargetHandles* apTargetHandle)
{
    TargetHandle* handle = apReservationA;
    if (handle == (TargetHandle*)-1)
        return;

    if (arId == 0xffffffff)
    {
        if (aPersistency.m_Persistency == 2)
        {
            arId = FUN_141d15160(&DAT_1461e0900, -1, DAT_142e37170, arProperties);
        }
        else
        {
            if (handle)
            {
                long oldReserved = -1;
                oldReserved = _InterlockedCompareExchange(&handle->Reserved, aTarget, oldReserved);
                if (oldReserved == aTarget || oldReserved == -1)
                {
                    arId = handle->TargetId;
                    apReservationA = handle;
                    goto acquired;
                }
            }

            {
                uint8_t* list = (uint8_t*)apTargetHandle + sizeof(DepthStencilTargetProperties);
                Iter beginIter;
                Iter endIter;
                FUN_141d35630(list, &beginIter);
                FUN_141d356e0(list, &endIter);

                while (beginIter.pNode != endIter.pNode)
                {
                    TargetHandle* candidate = beginIter.pNode->pHandle;
                    if (candidate->Reserved == -1)
                    {
                        long oldReserved = -1;
                        oldReserved = _InterlockedCompareExchange(&candidate->Reserved, aTarget, oldReserved);
                        if (oldReserved == aTarget || oldReserved == -1)
                        {
                            arId = candidate->TargetId;
                            apReservationA = candidate;
                            goto acquired;
                        }
                    }
                    beginIter.next();
                }

                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

                TargetHandle* newHandle = (TargetHandle*)FUN_141b0efd0(DAT_1438cc980, 0xc, 0, 0);
                if (newHandle)
                {
                    newHandle->TargetId = 0xffffffff;
                    newHandle->AcquireCount = 0;
                    newHandle->Reserved = -1;
                }
                else
                {
                    newHandle = 0;
                }

                TargetHandle* addHandle = newHandle;
                newHandle->TargetId = FUN_141d15160(&DAT_1461e0900, -1, DAT_142e37170, arProperties);

                long oldReserved = -1;
                oldReserved = _InterlockedCompareExchange(&newHandle->Reserved, aTarget, oldReserved);
                if (oldReserved == aTarget || oldReserved == -1)
                {
                    arId = newHandle->TargetId;
                    apReservationA = newHandle;
                }

                FUN_141d34660(list, addHandle);
            }
        }
    }

acquired:
    handle = apReservationA;
    if (handle != (TargetHandle*)-1 && aPersistency.m_Persistency != 2)
        _InterlockedIncrement(&handle->AcquireCount);
}
}   // namespace f4m_141d33720

// @f4 0x141d338f0
namespace f4m_141d338f0 {
namespace BSGraphics
{
struct RenderTargetProperties
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    int eFormat;
    unsigned int uiMultiSample;
    bool bCopyable;
    bool bSupportUnorderedAccess;
    bool bAllowMipGeneration;
    bool bForceLinear;
    int iMipLevel;
    unsigned int uiTextureTarget;
    bool bEnableFastClear;
};

struct Renderer
{
    uint8_t pad0[0x1000];
};

struct RenderTargetManager
{
    struct Persistency
    {
        unsigned char m_Persistency;
        bool m_KeepTarget;
    };

    struct TargetHandle
    {
        unsigned int TargetId;
        long AcquireCount;
        long Reserved;
    };

    struct TTargetHandles
    {
        RenderTargetProperties Properties;
        uint8_t pad20[8];
    };

    void AcquireTarget(int aTarget, Persistency aPersistency,
                       const RenderTargetProperties& arProperties, unsigned int& arId,
                       TargetHandle*& apReservationA, TTargetHandles* apTargetHandle);
};
}

extern BSGraphics::Renderer DAT_1461e0900;
extern const char DAT_142e37170[];
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern int FUN_141d14e50(BSGraphics::Renderer* renderer, int id, const char* name,
                         const BSGraphics::RenderTargetProperties& properties);

struct Node
{
    Node* pNext;
    unsigned char pad8[8];
    BSGraphics::RenderTargetManager::TargetHandle* pHandle;
};

struct Iter
{
    Node* pNode;
    void next() { pNode = pNode->pNext; }
};

extern void FUN_141d35630(void* list, Iter* iter);
extern void FUN_141d356e0(void* list, Iter* iter);
extern void FUN_141d34660(void* list, BSGraphics::RenderTargetManager::TargetHandle* const& handle);
extern void FUN_141b0f450(char* allocator, unsigned int* state);
extern void* FUN_141b0efd0(char* allocator, unsigned long long size, unsigned int align, bool threadScrap);

// src: PC_PDB_2019 0x141d338f0
void BSGraphics::RenderTargetManager::AcquireTarget(int aTarget, Persistency aPersistency,
                                                    const RenderTargetProperties& arProperties,
                                                    unsigned int& arId, TargetHandle*& apReservationA,
                                                    TTargetHandles* apTargetHandle)
{
    TargetHandle* handle = apReservationA;
    if (handle == (TargetHandle*)-1)
        return;

    if (arId == 0xffffffff)
    {
        if (aPersistency.m_Persistency == 2)
        {
            arId = FUN_141d14e50(&DAT_1461e0900, -1, DAT_142e37170, arProperties);
        }
        else
        {
            if (handle)
            {
                long oldReserved = -1;
                oldReserved = _InterlockedCompareExchange(&handle->Reserved, aTarget, oldReserved);
                if (oldReserved == aTarget || oldReserved == -1)
                {
                    arId = handle->TargetId;
                    apReservationA = handle;
                    goto acquired;
                }
            }

            {
                uint8_t* list = (uint8_t*)apTargetHandle + 0x20;
                Iter beginIter;
                Iter endIter;
                FUN_141d35630(list, &beginIter);
                FUN_141d356e0(list, &endIter);

                while (beginIter.pNode != endIter.pNode)
                {
                    TargetHandle* candidate = beginIter.pNode->pHandle;
                    if (candidate->Reserved == -1)
                    {
                        long oldReserved = -1;
                        oldReserved = _InterlockedCompareExchange(&candidate->Reserved, aTarget, oldReserved);
                        if (oldReserved == aTarget || oldReserved == -1)
                        {
                            arId = candidate->TargetId;
                            apReservationA = candidate;
                            goto acquired;
                        }
                    }
                    beginIter.next();
                }

                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

                TargetHandle* newHandle = (TargetHandle*)FUN_141b0efd0(DAT_1438cc980, 0xc, 0, 0);
                if (newHandle)
                {
                    newHandle->TargetId = 0xffffffff;
                    newHandle->AcquireCount = 0;
                    newHandle->Reserved = -1;
                }
                else
                {
                    newHandle = 0;
                }

                TargetHandle* addHandle = newHandle;
                newHandle->TargetId = FUN_141d14e50(&DAT_1461e0900, -1, DAT_142e37170, arProperties);

                long oldReserved = -1;
                oldReserved = _InterlockedCompareExchange(&newHandle->Reserved, aTarget, oldReserved);
                if (oldReserved == aTarget || oldReserved == -1)
                {
                    arId = newHandle->TargetId;
                    apReservationA = newHandle;
                }

                FUN_141d34660(list, addHandle);
            }
        }
    }

acquired:
    handle = apReservationA;
    if (handle != (TargetHandle*)-1 && aPersistency.m_Persistency != 2)
        _InterlockedIncrement(&handle->AcquireCount);
}
}   // namespace f4m_141d338f0

// @f4 0x141d33b50
namespace f4m_141d33b50 {
uint64_t FUN_141d33be0(uint64_t, uint64_t);

uint64_t FUN_141d33b50(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    localState1.value2 = arg1;
    const uint64_t callResult1 = FUN_141d33be0(arg3, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_141d33b50

// @f4 0x141d33b80
namespace f4m_141d33b80 {
struct Key;

// Carries the key being searched for and receives the matching entry.
struct LookupRequest {
    Key* key;
    void** result;
};

bool FUN_141d33d90(void* container, LookupRequest* request);

void FUN_141d33b80(void** out, Key* key, void* container) {
    LookupRequest request;
    request.key = key;
    *out = nullptr;
    request.result = out;
    FUN_141d33d90(container, &request);
}
}   // namespace f4m_141d33b80

// @f4 0x141d33bb0
namespace f4m_141d33bb0 {
extern "C" void FUN_141d33cb0(void* self, void* args);

extern "C" void FUN_141d33bb0(void* self, void* arg2, void* arg3)
{
    void* args[2];
    args[0] = arg2;
    *(void**)self = nullptr;
    args[1] = self;
    FUN_141d33cb0(arg3, args);
}
}   // namespace f4m_141d33bb0

// @f4 0x141d33be0
namespace f4m_141d33be0 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// BSGraphics::CubeMapRenderTargetProperties  // src: PDB 1.10.155
struct CubeMapRenderTargetProperties
{
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int eFormat;
    unsigned int uiMultiSample;
    bool bSampleable;
    int iAlias;
    int i360Alias;
    int i360Group;
    int i360TileHeight;

    bool operator==(const CubeMapRenderTargetProperties& other) const
    {
        return uiWidth == other.uiWidth && uiHeight == other.uiHeight && eFormat == other.eFormat &&
               uiMultiSample == other.uiMultiSample && bSampleable == other.bSampleable && iAlias == other.iAlias &&
               i360Alias == other.i360Alias && i360Group == other.i360Group && i360TileHeight == other.i360TileHeight;
    }
};

// BSGraphics::RenderTargetManager::TTargetHandles<CubeMapRenderTargetProperties>: only the properties are read.
struct CubeMapTargetHandles
{
    CubeMapRenderTargetProperties Properties;
};

// Captures of the finder lambda: the wanted properties and the slot receiving the match.
struct FindCubeMapHandles
{
    const CubeMapRenderTargetProperties& arProps;
    CubeMapTargetHandles*& aprHandles;

    BSContainer::ForEachResult operator()(CubeMapTargetHandles* handles) const
    {
        if (handles->Properties == arProps)
        {
            aprHandles = handles;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

// BSTArray<TTargetHandles<CubeMapRenderTargetProperties>*, BSTArrayHeapAllocator>
struct CubeMapTargetArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        CubeMapTargetHandles** pCurrent;

        CubeMapTargetHandles*& operator*() const { return *pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const iterator& other) const { return pCurrent != other.pCurrent; }
    };

    iterator FUN_141d355d0();
    iterator FUN_141d35650();

    iterator begin() { return FUN_141d355d0(); }
    iterator end() { return FUN_141d35650(); }

    BSContainer::ForEachResult FUN_141d33be0(const FindCubeMapHandles& functor);
};

BSContainer::ForEachResult CubeMapTargetArray::FUN_141d33be0(const FindCubeMapHandles& functor)
{
    CubeMapTargetArray& range = *this;
    iterator first = range.begin();
    iterator last = range.end();
    for (iterator it = first; it != last; ++it)
    {
        if (functor(*it) == BSContainer::kStop)
        {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_141d33be0

// @f4 0x141d33e60
namespace f4m_141d33e60 {
extern int DAT_1461e0900;
int FUN_141d158c0(int*, uint32_t);

struct Mode {
    uint8_t state;
    uint8_t flag;
};

struct Block {
    long first;
    long count;
    long owner;
};

void FUN_141d33e60(void* unused, long expected, Mode mode, uint32_t* slot, Block* blk)
{
    long remaining = 0;
    if ((uintptr_t)blk != (uintptr_t)-1)
    {
        if (mode.state != 2)
        {
            remaining = _InterlockedExchangeAdd(&blk->count, -1) - 1;
        }
        if (mode.state != 1 && mode.flag == 0 && remaining == 0)
        {
            if (mode.state == 2)
            {
                FUN_141d158c0(&DAT_1461e0900, *slot);
                *slot = 0xffffffffu;
                return;
            }
            _InterlockedCompareExchange(&blk->owner, -1, expected);
            *slot = 0xffffffffu;
        }
    }
}
}   // namespace f4m_141d33e60

// @f4 0x141d33ee0
namespace f4m_141d33ee0 {
struct Obj {
    uint32_t pad0;
    volatile long refs;
    volatile long slot;
};

struct Mode {
    uint8_t kind;
    uint8_t extra;
};

extern uint8_t DAT_1461e0900;
void FUN_141d157a0(void*, int);

void FUN_141d33ee0(void* a, int b, Mode m, uint32_t* handle, Obj* obj)
{
    long count = 0;
    if (obj != (Obj*)(intptr_t)-1)
    {
        if (m.kind != 2)
        {
            count = _InterlockedExchangeAdd(&obj->refs, -1) - 1;
        }
        if (m.kind != 1 && m.extra == 0 && count == 0)
        {
            if (m.kind == 2)
            {
                FUN_141d157a0(&DAT_1461e0900, (int)*handle);
            }
            else
            {
                _InterlockedCompareExchange(&obj->slot, -1, b);
            }
            *handle = 0xFFFFFFFFu;
        }
    }
}
}   // namespace f4m_141d33ee0

// @f4 0x141d33f60
namespace f4m_141d33f60 {
struct Block {
    uint32_t id;
    long refCount;
    long state;
};

struct Flags {
    uint8_t mode;
    uint8_t extra;
};

extern uint8_t DAT_1461e0900;
void FUN_141d15680(void*, uint32_t);

void FUN_141d33f60(void* unused, long expected, Flags flags, uint32_t* handle, Block* block)
{
    long count = 0;
    if (block != (Block*)-1)
    {
        if (flags.mode != 2)
        {
            count = _InterlockedExchangeAdd(&block->refCount, -1) - 1;
        }
        if (flags.mode != 1 && flags.extra == 0 && count == 0)
        {
            if (flags.mode == 2)
            {
                FUN_141d15680(&DAT_1461e0900, *handle);
                *handle = 0xffffffff;
                return;
            }
            _InterlockedCompareExchange(&block->state, -1, expected);
            *handle = 0xffffffff;
        }
    }
}
}   // namespace f4m_141d33f60

// @f4 0x141d33fe0
namespace f4m_141d33fe0 {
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
class BSTArray : public ArrayHeapGuard, public ArrayBaseGuard
{
public:
    BSTArray() {}
};

// src: PC_PDB_2019 0x141d33fe0
template class BSTArray<DepthTargetHandlesPtr, BSTArrayHeapAllocator>;
}   // namespace f4m_141d33fe0
