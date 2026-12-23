// src/f4staging/f4blk_140090000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include "NiPoint3.h"
#include <cstdint>

// @f4 0x14009b1a0
namespace f4m_14009b1a0 {
struct Arg2;

struct Arg2
{
	char pad00[0x38];
	unsigned int u38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
unsigned __int64 FUN_1400436a0(unsigned __int64, unsigned char);
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1400a9af0(unsigned __int64);
void FUN_140042fa0(unsigned __int64, unsigned __int64);
void FUN_1400c80a0(unsigned __int64, unsigned __int64, Arg2*);
void FUN_140043ea0(unsigned __int64, unsigned char);

void FUN_14009b1a0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2)
{
	if (apArg2->u38)
	{
	unsigned __int64 r0 = FUN_1400436a0(auiArg0, 0xc7);
	unsigned __int64 v1;
	v1 = r0;
	if (!r0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x38, 0, false);
	unsigned __int64 v0;
	if (r2)
	{
	unsigned __int64 r3 = FUN_1400a9af0(r2);
	v0 = r3;
	}
	else
	{
	v0 = 0;
	}
	FUN_140042fa0(auiArg0, v0);
	v1 = v0;
	}
	FUN_1400c80a0(v1, auiArg1, apArg2);
	return;
	}
	FUN_140043ea0(auiArg0, 0xc7);
}
}   // namespace f4m_14009b1a0

// @f4 0x14009b270
namespace f4m_14009b270 {
extern "C" {
uint8_t* FUN_1400436a0(void* owner, uint8_t type);
void FUN_141b41ed0(void* destination, const void* source);
void FUN_1400a4ed0(void* record, void* output);
}

// src: reasoned name
bool ReadExtraDataC7(void* owner, void* firstOutput, void* secondOutput)
{
    uint8_t* entry = FUN_1400436a0(owner, 0xc7);
    if (entry) {
        FUN_141b41ed0(firstOutput, entry + 0x30);
        FUN_1400a4ed0(entry + 0x18, secondOutput);
        return true;
    }
    return false;
}
}   // namespace f4m_14009b270

// @f4 0x14009b2e0
namespace f4m_14009b2e0 {
// src: PC_PDB_2019 0x14009b2e0
// ExtraDataList::SetSavedUnrecoverableSubgraphs

struct SubGraphData;
struct BSTObjectArenaScrapAlloc {
    void* pScrap;                                   // 0x00
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc {
public:
    void* pHead;                                    // 0x08
    void** ppTail;                                  // 0x10
    void* pCurr;                                    // 0x18
    void* pAvail;                                   // 0x20
    char* pCurrAddPos;                              // 0x28
    char* pCurrHeadPos;                             // 0x30
    unsigned int Size;                              // 0x38
};

typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> SubgraphArena;

class ExtraDataList;

struct BSExtraData {
    virtual ~BSExtraData();

    void* pNext;                                    // 0x08
    uint16_t usUnk10;                               // 0x10
    unsigned char type;                             // 0x12
    unsigned char ucUnk13;                          // 0x13
    uint32_t uiUnk14;                               // 0x14
};

struct BaseExtraList {
    BSExtraData* pExtraData;                        // 0x00
    uint32_t uiUnk08;                               // 0x08
    uint64_t uiUnk10;                               // 0x10
};

struct BSReadWriteLock {
    uint32_t uiUnk00;                               // 0x00
    uint32_t uiUnk04;                               // 0x04
};

struct ExtraObjectSavedUnrecoverableSubgraphs : BSExtraData {
};

extern "C" BSExtraData* FUN_1400436a0(ExtraDataList* pList, unsigned char aType);
extern "C" BSExtraData* FUN_140080530(BaseExtraList* pList, unsigned char aType);
extern "C" void FUN_1400c80e0(ExtraObjectSavedUnrecoverableSubgraphs* pExtra,
    const SubgraphArena& ar1, const SubgraphArena& ar2);
extern "C" void* FUN_1400a9b40(void* pMem);
extern "C" void FUN_140042fa0(ExtraDataList* pList, BSExtraData* pExtra);
extern "C" void FUN_141b0f450(char* pBuffer, unsigned int* pFence);
extern "C" void* FUN_141b0efd0(void* pManager, unsigned __int64 aSize, unsigned int aAlign, bool aFlag);
extern "C" void FUN_141b109b0(BSReadWriteLock* pLock);
extern "C" void FUN_141b10c00(BSReadWriteLock* pLock);

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class ExtraDataList {
public:
    void SetSavedUnrecoverableSubgraphs(const SubgraphArena& arSaved, const SubgraphArena& arReplaced);

    uint32_t uiRefCount;                            // 0x00
    uint32_t uiUnk04;                               // 0x04
    BaseExtraList ExtraData;                        // 0x08
    BSReadWriteLock ExtraRWLock;                    // 0x20
};

void ExtraDataList::SetSavedUnrecoverableSubgraphs(
    const SubgraphArena& arSaved, const SubgraphArena& arReplaced)
{
    BSExtraData* pExtra = FUN_1400436a0(this, 0xd1);
    if (pExtra)
    {
        if (arSaved.Size == 0 && arReplaced.Size == 0)
        {
            BSReadWriteLock* pLock = &ExtraRWLock;
            FUN_141b109b0(pLock);
            BSExtraData* pRemoved = FUN_140080530(&ExtraData, pExtra->type);
            if (pRemoved)
                delete pRemoved;
            if (pLock)
                FUN_141b10c00(pLock);
            return;
        }
        FUN_1400c80e0((ExtraObjectSavedUnrecoverableSubgraphs*)pExtra, arSaved, arReplaced);
        return;
    }
    if (arSaved.Size == 0 && arReplaced.Size == 0)
        return;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* pMem = FUN_141b0efd0(&DAT_1438cc980, 0x130, 0, false);
    ExtraObjectSavedUnrecoverableSubgraphs* pNew = pMem
        ? (ExtraObjectSavedUnrecoverableSubgraphs*)FUN_1400a9b40(pMem)
        : 0;
    FUN_1400c80e0(pNew, arSaved, arReplaced);
    FUN_140042fa0(this, pNew);
}
}   // namespace f4m_14009b2e0

// @f4 0x14009b3f0
namespace f4m_14009b3f0 {
extern "C" {
uint8_t* FUN_1400436a0(void* object, uint8_t type);
void FUN_1400b1ec0(void* destination, uint32_t mode);
void FUN_1400a3e70(void* source, void* destination);
}

// src: reasoned name
bool CopyObjectDataToOutputs(void* object, void* firstOutput, void* secondOutput)
{
    uint8_t* source = FUN_1400436a0(object, 0xD1);
    if (source) {
        FUN_1400b1ec0(firstOutput, 0);
        FUN_1400a3e70(source + 0x18, firstOutput);
        FUN_1400b1ec0(secondOutput, 0);
        FUN_1400a3e70(source + 0xB0, secondOutput);
        return true;
    }
    return false;
}
}   // namespace f4m_14009b3f0

// @f4 0x14009b470
namespace f4m_14009b470 {
extern "C" {
    void* FUN_1400436a0(void* a, uint8_t id);
    void FUN_1400c8120(void* a, void* b);
}
void FUN_14009b470(void* unused, void* out)
{
    void* p = FUN_1400436a0(unused, 0xd1);
    if (p) FUN_1400c8120(p, out);
}
}   // namespace f4m_14009b470

// @f4 0x14009b4b0
namespace f4m_14009b4b0 {
// FUN_14009b4b0: when the extra-data list holds an entry of type 0xD1, hands its payload to
// the output; returns whether one was found.

struct ExtraEntryD1
{
    unsigned char pad00[0x98];
    unsigned char payload[1];
};

void FUN_1400a4d50(void* a_payload, void* a_out);

struct ExtraDataHolder
{
    bool FUN_14009b4b0(void* a_out);
    ExtraEntryD1* FUN_1400436a0(unsigned char a_type);
};

bool ExtraDataHolder::FUN_14009b4b0(void* a_out)
{
    ExtraEntryD1* extra = FUN_1400436a0(0xd1);
    if (extra) {
        FUN_1400a4d50(extra->payload, a_out);
        return true;
    }
    return false;
}
}   // namespace f4m_14009b4b0

// @f4 0x14009b4f0
namespace f4m_14009b4f0 {
// Base of every extra-data entry attached to a reference.
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* next;  // 0x08
    uint8_t pad10[2];
    uint8_t type;       // 0x12
};

void FUN_141b109b0(BSSpinLock* lock);
void FUN_141b10c00(BSSpinLock* lock);

// Holds a spin lock for its lifetime.
struct BSSpinLockGuard
{
    BSSpinLockGuard(BSSpinLock* lock) : lock(lock) { FUN_141b109b0(lock); }
    ~BSSpinLockGuard()
    {
        if (lock)
            FUN_141b10c00(lock);
    }

    BSSpinLock* lock;
};

// The list of entries with its presence bitfield.
struct ExtraDataData
{
    BSExtraData* head;
};

// A reference's extra data: the entries at 0x08, the lock at 0x20.
struct ExtraDataList
{
    uint64_t unk00;
    ExtraDataData data;  // 0x08
    uint8_t pad10[0x10];
    BSSpinLock lock;     // 0x20

    void FUN_14009b4f0() throw();
};

BSExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type);
BSExtraData* FUN_140080530(ExtraDataData* data, uint8_t type);

// Removes and deletes the entry of type 0xd1, if present.
void ExtraDataList::FUN_14009b4f0() throw()
{
    BSExtraData* extra = FUN_1400436a0(this, 0xd1);
    if (extra)
    {
        BSSpinLockGuard guard(&lock);
        BSExtraData* removed = FUN_140080530(&data, extra->type);
        if (removed)
            delete removed;
    }
}
}   // namespace f4m_14009b4f0

// @f4 0x14009b560
namespace f4m_14009b560 {
class BGSKeyword;

// One entry of an extra data list (only its size matters here).
struct BSExtraData
{
    virtual ~BSExtraData();

    BSExtraData* pNext;   // 0x08
    char cData10[0x18 - 0x10];
};

// A heap array of keywords.
template <class T>
class KeywordArray
{
public:
    unsigned int GetSize() const { return uiSize; }
    const T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }

    template <class K>
    unsigned int Find(const K& arKey) const
    {
        const unsigned int uiCount = uiSize;
        unsigned int uiIndex = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < uiCount && uiIndex == static_cast<unsigned int>(-1); ++i)
        {
            if ((*this)[i] == arKey)
                uiIndex = i;
        }
        return uiIndex;
    }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0C;
    unsigned int uiSize;       // 0x10
};

// The extra (type 0xc8) holding the attraction keywords to ignore; the class name is not in the published symbols.
struct ExtraIgnoredAttractionKeywords : public BSExtraData
{
    KeywordArray<const BGSKeyword*> kKeywords;   // 0x18
};

enum
{
    EXTRA_IGNORED_ATTRACTION_KEYWORDS = 0xc8,
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType);
    bool QAttractionKeywordIgnored(const BGSKeyword* apKeyword) const;
};

// Whether the given keyword is on the list of attraction keywords to ignore.
// src: PC_PDB_2019 0x14009b560
bool ExtraDataList::QAttractionKeywordIgnored(const BGSKeyword* apKeyword) const
{
    const ExtraIgnoredAttractionKeywords* pExtra
        = static_cast<const ExtraIgnoredAttractionKeywords*>(const_cast<ExtraDataList*>(this)->GetByType(EXTRA_IGNORED_ATTRACTION_KEYWORDS));
    bool bIgnored = false;
    if (pExtra)
        bIgnored = pExtra->kKeywords.Find(apKeyword) != static_cast<unsigned int>(-1);
    return bIgnored;
}
}   // namespace f4m_14009b560

// @f4 0x14009b5d0
namespace f4m_14009b5d0 {
struct BGSKeyword {};
struct ExtraIgnoredAttractKeywords {
    void* IgnoredKeywordsA; // offset 0x18 (BSTArray-like)
};

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern void* FUN_1400436a0(void* aList, unsigned char aType);
extern void FUN_140042fa0(void* aList, void* aExtra);
extern void FUN_141b0f450(void* aBuffer, void* aFence);
extern void* FUN_141b0efd0(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
extern void* FUN_1400a95f0(void* aMemory);
extern void FUN_1400a3c40(void* aArray, void* aKeyword);

void FUN_14009b5d0(void* self, const BGSKeyword* apKeyword) // src: PDB 1.10.155
{
    if (apKeyword == nullptr) return;
    void* extraData = FUN_1400436a0(self, 0xC8);
    if (extraData == nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* allocated = FUN_141b0efd0(DAT_1438cc980, 0x30, 0, false);
        if (allocated != nullptr) {
            extraData = FUN_1400a95f0(allocated);
        } else {
            extraData = nullptr;
        }
        FUN_140042fa0(self, extraData);
    }
    FUN_1400a3c40((void*)((char*)extraData + 0x18), &apKeyword);
}
}   // namespace f4m_14009b5d0

// @f4 0x14009b700
namespace f4m_14009b700 {
class ExtraDataList;

bool FUN_140043ea0(ExtraDataList* list, unsigned char type);

// src: CommonLibF4 kIgnoredAttractKeywords type and the extra-data removal (FUN_140043ea0 takes the write lock and unlinks the record).
bool RemoveIgnoredAttractKeywordsExtraData(ExtraDataList* list)
{
    const unsigned char ignoredAttractKeywordsType = 0xc8;
    return FUN_140043ea0(list, ignoredAttractKeywordsType);
}
}   // namespace f4m_14009b700

// @f4 0x14009b710
namespace f4m_14009b710 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
void* FUN_14009b710(void* unused)
{
    void* p = FUN_1400436a0(unused, 0xca);
    return p ? *(void**)((char*)p + 0x18) : nullptr;
}
}   // namespace f4m_14009b710

// @f4 0x14009b740
namespace f4m_14009b740 {
class TESWorldSpace;

// NiPoint3::ZERO
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// Shared header of every extra-data record: vtable, the next record, flags, then its type id.
class BSExtraData
{
public:
    BSExtraData(unsigned char ucExtraType) : pNext(0), usFlags(0), ucType(ucExtraType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char ucType;
};

// Extra data record 0xca: the interior LOD worldspace a reference is standing in, plus its offset.
class ExtraInteriorLODWorldspace : public BSExtraData
{
public:
    ExtraInteriorLODWorldspace() : BSExtraData(0xca), pLODWorldspace(0) {}

    TESWorldSpace* pLODWorldspace;
    NiPoint3 kOffset;
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(unsigned char ucType) const;
    BSExtraData* AddExtra(BSExtraData* pExtra);
    bool RemoveExtra(unsigned char ucType);

    void SetInteriorLODWorldSpace(TESWorldSpace* apWorldSpace);
};

// src: PC_PDB_2019 0x14009b740
void ExtraDataList::SetInteriorLODWorldSpace(TESWorldSpace* apWorldSpace)
{
    if (apWorldSpace)
    {
        ExtraInteriorLODWorldspace* pLODWorldspace = static_cast<ExtraInteriorLODWorldspace*>(GetExtraData(0xca));
        if (!pLODWorldspace)
        {
            void* pMemory = MemoryManager::Instance().Allocate(sizeof(ExtraInteriorLODWorldspace), 0, false);
            if (pMemory)
            {
                pLODWorldspace = ::new (pMemory) ExtraInteriorLODWorldspace();
                pLODWorldspace->kOffset.x = DAT_145c08da0;
                pLODWorldspace->kOffset.y = DAT_145c08da4;
                pLODWorldspace->kOffset.z = DAT_145c08da8;
            }
            else
            {
                pLODWorldspace = nullptr;
            }
            AddExtra(pLODWorldspace);
        }
        pLODWorldspace->pLODWorldspace = apWorldSpace;
    }
    else
    {
        RemoveExtra(0xca);
    }
}
}   // namespace f4m_14009b740

// @f4 0x14009b830
namespace f4m_14009b830 {
extern "C" {
const uint32_t* FUN_1400436a0(const void* object, uint8_t type);
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
}

// src: reasoned name based on the type 0xCA lookup and default vector.
void GetExtraDataVector(const void* object, void* output)
{
    const uint32_t* extra = FUN_1400436a0(object, 0xca);
    if (extra) {
        uint32_t* components = static_cast<uint32_t*>(output);
        components[0] = extra[8];
        components[1] = extra[9];
        components[2] = extra[10];
    } else {
        float* components = static_cast<float*>(output);
        components[0] = DAT_145c08da0;
        components[1] = DAT_145c08da4;
        components[2] = DAT_145c08da8;
    }
}
}   // namespace f4m_14009b830

// @f4 0x14009b890
namespace f4m_14009b890 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
void FUN_14009b890(void* unused, uint32_t* src)
{
    void* p = FUN_1400436a0(unused, 0xca);
    if (p) {
        *(uint32_t*)((char*)p + 0x20) = src[0];
        *(uint32_t*)((char*)p + 0x24) = src[1];
        *(uint32_t*)((char*)p + 0x28) = src[2];
    }
}
}   // namespace f4m_14009b890

// @f4 0x14009b8d0
namespace f4m_14009b8d0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t id);
bool FUN_14009b8d0(void* unused)
{
    void* p = FUN_1400436a0(unused, 0xce);
    return p && *(uint8_t*)((char*)p + 0x156) != 0;
}
}   // namespace f4m_14009b8d0

// @f4 0x14009b900
namespace f4m_14009b900 {
extern "C" const uint8_t* FUN_1400436a0(void* owner, uint8_t type);

// src: reasoned name
bool TryGetFlagFromExtraData17(void* owner, bool* flag)
{
    const uint8_t* extra = FUN_1400436a0(owner, 0x17);
    uintptr_t value = reinterpret_cast<uintptr_t>(extra);
    if (extra)
        value = extra[0x18];

    const uint8_t state = static_cast<uint8_t>(value);
    const bool hasValue = state != 0;
    if (hasValue)
        *flag = state == 1;

    return hasValue;
}
}   // namespace f4m_14009b900

// @f4 0x14009b940
namespace f4m_14009b940 {
// src: reasoned name unknown; kept as the placeholder.
struct Entry14009b940 {
    uint8_t unk00[0x19];
    uint8_t unk19;
};

Entry14009b940* FUN_1400436a0(void* owner, uint8_t kind);

// Looks up entry kind 0x17; reports whether its state byte is set and, if so, whether it equals 1.
bool FUN_14009b940(void* owner, bool* isOne)
{
    Entry14009b940* entry = FUN_1400436a0(owner, 0x17);
    uint64_t wide = entry ? entry->unk19 : 0;
    uint8_t state = (uint8_t)wide;
    bool found = state != 0;
    if (found)
        *isOne = state == 1;
    return found;
}
}   // namespace f4m_14009b940

// @f4 0x14009b980
namespace f4m_14009b980 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct BSExtraData
{
    virtual ~BSExtraData() throw();
    BSExtraData* next;   // 0x08
    uint16_t flags;      // 0x10
    uint8_t type;        // 0x12
    BSExtraData(uint8_t t) throw() : next(0), flags(0), type(t) {}
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void OverrideEssential(bool aEssential);
};

// src: RTTI
class ExtraEssentialProtected : public BSExtraData
{
public:
    ExtraEssentialProtected() throw() : BSExtraData(0x17), state(0), other(0) { }
    uint8_t state;       // 0x18
    uint8_t other;       // 0x19
};
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

// src: PC_PDB_2019 0x14009b980
void ExtraDataList::OverrideEssential(bool aEssential)
{
    ExtraEssentialProtected* extra = (ExtraEssentialProtected*)GetByType(0x17);
    if (!extra)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
        extra = memory ? new (memory) ExtraEssentialProtected() : 0;
        FUN_140042fa0(this, extra);
    }
    extra->state = aEssential ? 1 : 2;
}
}   // namespace f4m_14009b980

// @f4 0x14009ba30
namespace f4m_14009ba30 {
class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

    static MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[1];
extern "C" uint32_t DAT_1438cce00;

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
    uint8_t pad13[5];

    BSExtraData(uint8_t t) : next(nullptr), pad10(0), type(t) {}
};

class ExtraEssentialProtected : public BSExtraData {
public:
    uint8_t f18;
    uint8_t f19;
    uint8_t pad1A[6];

    ExtraEssentialProtected() : BSExtraData(0x17), f18(0), f19(0) {}
};

class ExtraDataList;
extern "C" BSExtraData* FUN_1400436a0(ExtraDataList* self, uint8_t type);

class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* extra);
};

struct MemHelper : public MemoryManager {
    static void* Alloc32() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(0x20, 0, false);
    }
};

extern "C" void FUN_14009ba30(ExtraDataList* self, bool flag) {
    ExtraEssentialProtected* ed = static_cast<ExtraEssentialProtected*>(FUN_1400436a0(self, 0x17));
    if (!ed) {
        void* mem = MemHelper::Alloc32();
        ed = mem ? ::new (mem) ExtraEssentialProtected() : nullptr;
        self->AddExtra(ed);
    }
    ed->f19 = flag ? 1 : 2;
}
}   // namespace f4m_14009ba30

// @f4 0x14009bae0
namespace f4m_14009bae0 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

uint64_t FUN_14009bae0(void* a)
{
    void* p = FUN_1400436a0(a, 0xd3);
    if (p)
        return *(uint32_t*)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_14009bae0

// @f4 0x14009bb10
namespace f4m_14009bb10 {
struct ExtraDataList;
struct MemoryManager;

class ExtraRecord
{
public:
    explicit ExtraRecord(uint8_t recordType)
        : next(0), flags(0), type(recordType)
    {
    }

    virtual ~ExtraRecord();

    ExtraRecord* next;
    uint16_t flags;
    uint8_t type;
    uint8_t state;
    uint32_t recordFlags;
};

class ExtraInvestedGold : public ExtraRecord
{
public:
    ExtraInvestedGold() : ExtraRecord(0xd3), gold(0) {}
    virtual ~ExtraInvestedGold();

    int32_t gold;
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

ExtraInvestedGold* FUN_1400436a0(ExtraDataList* extras, uint8_t type);
void FUN_140042fa0(ExtraDataList* extras, ExtraInvestedGold* entry);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

void FUN_14009bb10(ExtraDataList* extras, int32_t amount)
{
    if (amount)
    {
        ExtraInvestedGold* entry = FUN_1400436a0(extras, 0xd3);
        if (!entry)
        {
            void* memory = AllocateExtra(sizeof(ExtraInvestedGold));
            entry = memory ? new (memory) ExtraInvestedGold : 0;
            FUN_140042fa0(extras, entry);
        }
        entry->gold += amount;
    }
}
}   // namespace f4m_14009bb10

// @f4 0x14009bbc0
namespace f4m_14009bbc0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Source_14009bbc0
{
    char pad00[0xf];
    uint8_t type;           // 0x0f
};

class Node_FUN_1400c91c0
{
public:
    Node_FUN_1400c91c0(uint8_t type, void* name, Source_14009bbc0* source) throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    char pad[0x20];
};

class Owner_14009bbc0
{
public:
    bool FUN_140023f30(uint8_t type);
    void FUN_140042fa0(Node_FUN_1400c91c0* node);
    void FUN_14009bbc0(void* name, Source_14009bbc0* source);
};

void Owner_14009bbc0::FUN_14009bbc0(void* name, Source_14009bbc0* source)
{
    if (!FUN_140023f30(0xd4))
    {
        Node_FUN_1400c91c0* node = new Node_FUN_1400c91c0(source->type, name, source);
        FUN_140042fa0(node);
    }
}
}   // namespace f4m_14009bbc0

// @f4 0x14009bc50
namespace f4m_14009bc50 {
// The global memory manager instance.  src: reasoned name
extern "C" MemoryManager DAT_1438cc980;
// Its one-time-init state.  src: reasoned name
extern "C" int DAT_1438cce00;

// The one-time initialiser.  src: reasoned name
extern "C" void FUN_141b0f450(void* aOnce, void* aState);

// Tests the object kind.  src: reasoned name
extern "C" bool FUN_140023f30(void* aObject, unsigned char aKind);

// Constructs the object in the allocated memory.  src: reasoned name
extern "C" void* FUN_1400c91c0(void* aMemory, unsigned int aA3, void* aA2, unsigned int aZero);

// Stores the result on the target.  src: reasoned name
extern "C" void FUN_140042fa0(void* aTarget, void* aValue);

// Creates the 0x20-byte object unless the target already has one.
// src: reasoned name
void FUN_14009bc50(void* aTarget, void* a2, unsigned int a3)
{
    if (FUN_140023f30(aTarget, 0xD4))
        return;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = DAT_1438cc980.Allocate(0x20, 0, false);
    if (memory)
        memory = FUN_1400c91c0(memory, a3, a2, 0);

    FUN_140042fa0(aTarget, memory);
}
}   // namespace f4m_14009bc50

// @f4 0x14009bce0
namespace f4m_14009bce0 {
struct MemoryManager;
struct VoiceType;

// Common header of every extra-data record.
struct BSExtraData
{
    BSExtraData(uint8_t recordType) : next(0), linkFlags(0), type(recordType) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t linkFlags;
    uint8_t type;
};

// Extra-data record of type 0xd5 that names the voice type of a reference.
struct ExtraVoiceType : BSExtraData
{
    ExtraVoiceType() : BSExtraData(0xd5), voiceType(0) {}
    virtual ~ExtraVoiceType();

    VoiceType* voiceType;
};

struct ExtraDataList
{
    void* typePresence;
    BSExtraData* head;
    BSExtraData** tailLink;
    uint32_t presenceFlags;
    uint32_t recordCount;
    uint64_t lockState;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

ExtraVoiceType* FUN_1400436a0(ExtraDataList* list, uint8_t type);
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra);
BSExtraData* FUN_140080530(BSExtraData** head, uint8_t type);
void FUN_141b109b0(uint64_t* lockState);
void FUN_141b10c00(uint64_t* lockState);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateExtra(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline ExtraVoiceType* ConstructVoiceType(void* memory)
{
    return new (memory) ExtraVoiceType();
}

// Holds the list's write lock between Enter and Leave.
struct ExtraDataWriteLock
{
    uint64_t* state;

    void Enter(uint64_t* target)
    {
        state = target;
        FUN_141b109b0(state);
    }
    void Leave()
    {
        if (state)
            FUN_141b10c00(state);
    }
};

// Sets the voice type stored in the list, creating the record when missing; a null voice type removes it.
void FUN_14009bce0(ExtraDataList* list, VoiceType* voiceType)
{
    ExtraVoiceType* extra = FUN_1400436a0(list, 0xd5);
    if (voiceType)
    {
        if (!extra)
        {
            void* memory = AllocateExtra(sizeof(ExtraVoiceType));
            extra = memory ? ConstructVoiceType(memory) : 0;
            FUN_140042fa0(list, extra);
        }
        extra->voiceType = voiceType;
    }
    else if (extra)
    {
        ExtraDataWriteLock lock;
        lock.Enter(&list->lockState);
        delete FUN_140080530(&list->head, extra->type);
        lock.Leave();
    }
}
}   // namespace f4m_14009bce0

// @f4 0x14009be00
namespace f4m_14009be00 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_14009be00(void* a)
{
    void* p = FUN_1400436a0(a, 0xd5);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_14009be00

// @f4 0x14009be30
namespace f4m_14009be30 {
extern "C" void* FUN_1400436a0(void* a, uint8_t type);

void* FUN_14009be30(void* a)
{
    void* p = FUN_1400436a0(a, 0xcb);
    if (p)
        return *(void**)((char*)p + 0x18);
    return 0;
}
}   // namespace f4m_14009be30

// @f4 0x14009be60
namespace f4m_14009be60 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* manager, void* state);

struct BSExtraData {
    BSExtraData(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

struct BoneScaleMap {
    uint64_t unk00;
    uint8_t table[0x30];
};

// src: RTTI
class ExtraBoneScaleMap : public BSExtraData {
public:
    ExtraBoneScaleMap() : BSExtraData(0xcb), boneScaleMap(0) {}
    virtual ~ExtraBoneScaleMap();

    BoneScaleMap* boneScaleMap;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t type);
};

void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra);
void FUN_140043ea0(ExtraDataList* list, uint8_t type);
void FUN_1400ab530(void* table);

void FUN_14009be60(ExtraDataList* list, BoneScaleMap* boneScaleMap)
{
    if (boneScaleMap) {
        ExtraBoneScaleMap* extra = static_cast<ExtraBoneScaleMap*>(list->GetByType(0xcb));
        if (!extra) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* memory = DAT_1438cc980.Allocate(sizeof(ExtraBoneScaleMap), 0, false);
            extra = memory ? new (memory) ExtraBoneScaleMap : 0;
            FUN_140042fa0(list, extra);
        } else {
            BoneScaleMap* old = extra->boneScaleMap;
            if (old != boneScaleMap && old) {
                FUN_1400ab530(old->table);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        extra->boneScaleMap = boneScaleMap;
    } else {
        FUN_140043ea0(list, 0xcb);
    }
}
}   // namespace f4m_14009be60
