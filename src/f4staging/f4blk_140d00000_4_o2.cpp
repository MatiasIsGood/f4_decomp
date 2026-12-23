// src/f4staging/f4blk_140d00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdint.h>

// @f4 0x140d04110
namespace f4m_140d04110 {
class TESForm {
public:
	static TESForm* GetFormByNumericID(uint32_t aiID);
	uint8_t pad[0x1A];
	uint8_t cFormType;
};

class BGSChangeFlags {
public:
	uint32_t uiFlags;
};

class BGSSaveFormBuffer {
public:
	uint32_t GetOverhead();
	uint8_t pad[0x14];
	uint32_t uiUncompressedSize;
	uint8_t pad2[0x20 - 0x18];
	uint8_t ucVersion;
};

class BGSUnloadedFormBuffer {
public:
	uint32_t GetOverhead() const;
	uint32_t GetDataSize() const;
	uint32_t GetUncompressedSize() const;
	const uint8_t* pData;
};

class BGSFormChanges {
public:
	BGSChangeFlags iChangeFlags;
	BGSUnloadedFormBuffer UnloadedFormBuffer;
};

enum ENUM_FORM_ID { kFormIDDummy = 0x7FFFFFFF };

namespace BGSSaveLoadGameUtil { struct BuildStatsFunctor; }

class BGSSaveLoadStatsMap {
public:
	friend struct BGSSaveLoadGameUtil::BuildStatsFunctor;
protected:
	void AddForm(uint32_t aiFormID, TESForm* apForm, ENUM_FORM_ID aeFormType, BGSChangeFlags aChangeFlags, uint32_t auiUncompressedSize, uint32_t auiDataSize, uint32_t auiOverhead, uint32_t auiExtra, uint8_t aucVersion, bool abFlag);
	void SaveForm(TESForm* apForm, BGSChangeFlags aChangeFlags, BGSSaveFormBuffer* apBuffer);
	uint32_t GetCompressedSize(const BGSSaveFormBuffer& arBuffer);
public:
	uint8_t pad[0x38];
	uint32_t uiFlags;
};

extern uint32_t DAT_145a73690;
extern uint32_t DAT_143789f10[];

namespace BSContainer {
	enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BGSSaveLoadGameUtil {
	struct BuildStatsFunctor {
		BSContainer::ForEachResult operator()(uint32_t aiFormID, const BGSFormChanges& arChanges) const;
		BGSSaveLoadStatsMap* pMap;
		BGSSaveFormBuffer* pBuffer;
	};
}

// src: PC_PDB_2019 0x140d04110
BSContainer::ForEachResult BGSSaveLoadGameUtil::BuildStatsFunctor::operator()(uint32_t aiFormID, const BGSFormChanges& arChanges) const
{
	const uint8_t* pData = arChanges.UnloadedFormBuffer.pData;
	if (pData && ((uint8_t)(pMap->uiFlags >> 1) & 1) == 0) {
		uint8_t ucType = pData[0];
		ucType &= 0x3F;
		uint8_t ucVersion = pData[1];
		ENUM_FORM_ID eFormType = (ENUM_FORM_ID)(ucType < DAT_145a73690 ? DAT_143789f10[ucType] : 0);
		uint32_t uiOverhead = arChanges.UnloadedFormBuffer.GetOverhead();
		uint32_t uiDataSize = arChanges.UnloadedFormBuffer.GetDataSize();
		uint32_t uiUncompressed = arChanges.UnloadedFormBuffer.GetUncompressedSize();
		pMap->AddForm(aiFormID, 0, eFormType, arChanges.iChangeFlags, uiUncompressed, uiDataSize, uiOverhead, 0, ucVersion, false);
	} else if (!arChanges.UnloadedFormBuffer.pData) {
		TESForm* pForm = TESForm::GetFormByNumericID(aiFormID);
		if (pForm) {
			pMap->SaveForm(pForm, arChanges.iChangeFlags, pBuffer);
			uint32_t uiCompressed = pMap->GetCompressedSize(*pBuffer);
			ENUM_FORM_ID eFormType = (ENUM_FORM_ID)pForm->cFormType;
			uint8_t ucVersion = pBuffer->ucVersion;
			uint32_t uiUncompressed = pBuffer->uiUncompressedSize;
			uint32_t uiOverhead = pBuffer->GetOverhead();
			pMap->AddForm(aiFormID, pForm, eFormType, arChanges.iChangeFlags, uiUncompressed, uiCompressed, uiOverhead, 0, ucVersion, false);
		}
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_140d04110

// @f4 0x140d04270
namespace f4m_140d04270 {
// addr: 0x140d04270
// src: public symbol PC_PDB_2019 0x140d04270 (BGSSaveLoadGameUtil::GatherUnloadedFormsFunctor::operator())

void FUN_141b107a0(uint32_t& result, uint32_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

class BGSFormChanges_140d04270
{
public:
    char pad0[8];
    void* pData;   // 0x08
};

struct Entry_140d04270;

struct NoOpPreviousValueFunctor_140d04270
{
};

struct Kernel_140d04270
{
    char pad0[0x20];
    Entry_140d04270* entries;   // 0x20

    bool FUN_140d02e60(Entry_140d04270* apEntries, uint32_t auiHash, const uint32_t& akKey, const BGSFormChanges_140d04270& akValue, NoOpPreviousValueFunctor_140d04270& arFunctor) throw();   // SetAt
    void FUN_140d058a0() throw();   // Rehash

    static __forceinline uint32_t CalcHash(const uint32_t& akKey)
    {
        uint32_t hash;
        FUN_141b107a0(hash, akKey, 0);
        return hash;
    }

    __forceinline void Insert(const uint32_t& akKey, const BGSFormChanges_140d04270& akValue)
    {
        const uint32_t hash = CalcHash(akKey);
        NoOpPreviousValueFunctor_140d04270 functor;
        while (!FUN_140d02e60(entries, hash, akKey, akValue, functor))
            FUN_140d058a0();
    }
};

enum ForEachResult_140d04270
{
    FER_STOP_140d04270 = 0,
    FER_CONTINUE_140d04270 = 1
};

class GatherUnloadedFormsFunctor_140d04270
{
public:
    char pad0[8];
    Kernel_140d04270 kUnloadedForms;   // 0x08

    ForEachResult_140d04270 FUN_140d04270(unsigned int aiFormID, const BGSFormChanges_140d04270& arChanges);
};

ForEachResult_140d04270 GatherUnloadedFormsFunctor_140d04270::FUN_140d04270(unsigned int aiFormID, const BGSFormChanges_140d04270& arChanges)
{
    if (arChanges.pData)
        kUnloadedForms.Insert(aiFormID, arChanges);
    return FER_CONTINUE_140d04270;
}
}   // namespace f4m_140d04270

// @f4 0x140d04320
namespace f4m_140d04320 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d05af0(void*, int, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d04320(void* apArg1, int apArg2)
{
    FUN_140d05af0(apArg1, 0, 0);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d04320

// @f4 0x140d04380
namespace f4m_140d04380 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140d04380(void** self, uint32_t flags) {
    self[4] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d04380

// @f4 0x140d043d0
namespace f4m_140d043d0 {
void FUN_140d05bc0(void* map);
void FUN_141b3d920(void* storage);
extern const void* const DAT_142d386f8[];
extern const void* const DAT_142d386b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapENUM_FORM_IDBSSimpleListSavedFormData; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapENUM_FORM_IDBSSimpleListSavedFormData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d386f8;
    FUN_140d05bc0(object);
    *static_cast<const void* const**>(object) = DAT_142d386b8;
    FUN_140d05bc0(object);
    FUN_141b3d920(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140d043d0

// @f4 0x140d04450
namespace f4m_140d04450 {
void FUN_140d05bc0(void* map);
void FUN_141b3d920(void* storage);
extern const void* const DAT_142d386b8[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemENUM_FORM_IDBSSimpleListSavedFormDataENUM_FORM_IDBSSimpleListSavedFormData; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemENUM_FORM_IDBSSimpleListSavedFormDataENUM_FORM_IDBSSimpleListSavedFormData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d386b8;
    FUN_140d05bc0(object);
    FUN_141b3d920(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140d04450

// @f4 0x140d044c0
namespace f4m_140d044c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140cffae0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140d044c0(void* apArg1, int apArg2)
{
    FUN_140cffae0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d044c0

// @f4 0x140d04520
namespace f4m_140d04520 {
extern "C" uint32_t FUN_141b10d80(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" void* DAT_142c4a948;

struct Element_14027eb10 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Array_14027eb10 {
    Element_14027eb10* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

extern "C" uint32_t FUN_140d04520(Array_14027eb10* self, Element_14027eb10* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    *reinterpret_cast<void**>(&functor) = &DAT_142c4a948;
    uint32_t index = FUN_141b10d80(&self->base, functor, self->capacity, 0xc);
    Element_14027eb10* dest = reinterpret_cast<Element_14027eb10*>(
        reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 0xc);
    if (dest != nullptr) {
        dest->unk00 = item->unk00;
        dest->unk04 = item->unk04;
        dest->unk08 = item->unk08;
    }
    return index;
}
}   // namespace f4m_140d04520

// @f4 0x140d04590
namespace f4m_140d04590 {
// BGSSaveLoadBaseObjectStats
struct BGSSaveLoadBaseObjectStats {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};
class ScrapHeap;

// BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>
struct BGSSaveLoadBaseObjectStatsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BGSSaveLoadBaseObjectStats& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSSaveLoadBaseObjectStatsArrayScrap::Add(const BGSSaveLoadBaseObjectStats& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSSaveLoadBaseObjectStats));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSSaveLoadBaseObjectStats*>(data)[index]) BGSSaveLoadBaseObjectStats(item);
    }
    return index;
}
}   // namespace f4m_140d04590

// @f4 0x140d04610
namespace f4m_140d04610 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140d04610(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140d04610

// @f4 0x140d046b0
namespace f4m_140d046b0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140d046b0(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140d046b0

// @f4 0x140d04780
namespace f4m_140d04780 {
struct BGSChangeFlagStats;  // BGSChangeFlagStats

// BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>
struct BGSChangeFlagStatsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSChangeFlagStatsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BGSChangeFlagStats) */);
}
}   // namespace f4m_140d04780

// @f4 0x140d047c0
namespace f4m_140d047c0 {
struct BGSSaveLoadBaseObjectStats;  // BGSSaveLoadBaseObjectStats
class ScrapHeap;

// BSTArray<BGSSaveLoadBaseObjectStats, BSScrapArrayAllocator>
struct BGSSaveLoadBaseObjectStatsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSSaveLoadBaseObjectStatsArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSSaveLoadBaseObjectStats) */);
}
}   // namespace f4m_140d047c0

// @f4 0x140d04800
namespace f4m_140d04800 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140d04800(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 40;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140d04800

// @f4 0x140d04870
namespace f4m_140d04870 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140d04870()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_140d04870

// @f4 0x140d048d0
namespace f4m_140d048d0 {
struct ZlibWorkBuffer
{
    char* memory;           // 0x00
    unsigned int capacity;  // 0x08
    unsigned int used;      // 0x0c
};

// Allocation callback given to zlib: takes the next piece of the work buffer.
void* FUN_140d048d0(void* opaque, unsigned int itemCount, unsigned int itemSize)
{
    ZlibWorkBuffer* buffer = static_cast<ZlibWorkBuffer*>(opaque);
    void* piece = buffer->memory + buffer->used;
    buffer->used += itemCount * itemSize;
    return piece;
}
}   // namespace f4m_140d048d0

// @f4 0x140d04a10
namespace f4m_140d04a10 {
struct BGSChangeFlagStats;  // BGSChangeFlagStats

// BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator>
struct BGSChangeFlagStatsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSChangeFlagStatsArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d04a10

// @f4 0x140d04a40
namespace f4m_140d04a40 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140d04a40(bool enable);
};

void NiCamera::FUN_140d04a40(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140d04a40

// @f4 0x140d04a70
namespace f4m_140d04a70 {
enum ENUM_FORM_ID : int;

struct SavedFormData;

template <class T> class BSSimpleList;

template <class T> class DFALL;

template <class T0, class T1, class T2> class NiTMapBase;

template <class T0, class T1> class NiTMapItem;

// src: RTTI (slot 4 of NiTMapBase<DFALL<NiTMapItem<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>>, ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>'s vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140d04a70(NiTMapBase<DFALL<NiTMapItem<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>>, ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>* object)
{
}
}   // namespace f4m_140d04a70

// @f4 0x140d04a80
namespace f4m_140d04a80 {
void FUN_140d04a80(uint32_t *argument1,uint64_t argument2,uint32_t *argument3,uint32_t *argument4)



{

  if (argument1 != (uint32_t *)0x0) {

    *argument1 = *argument3;

    argument1[2] = *argument4;

    *(uint64_t *)(argument1 + 4) = 0;

    *(uint64_t *)(argument1 + 4) = *(uint64_t *)(argument4 + 2);

    *(uint64_t *)(argument1 + 6) = argument2;

  }

  return;

}
}   // namespace f4m_140d04a80

// @f4 0x140d04ab0
namespace f4m_140d04ab0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d04ab0(char* arg0, char* arg1, char* arg2, char* arg3)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg2);
        *reinterpret_cast<char**>(arg0) = value1;
        char* value2 = *reinterpret_cast<char**>(arg3);
        *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
        char* value3 = *reinterpret_cast<char**>((arg3 + 0x8));
        *reinterpret_cast<char**>((arg0 + 0x10)) = value3;
        char* value4 = *reinterpret_cast<char**>((arg3 + 0x10));
        *reinterpret_cast<char**>((arg0 + 0x20)) = arg1;
        *reinterpret_cast<char**>((arg0 + 0x18)) = value4;
    }
}
}   // namespace f4m_140d04ab0

// @f4 0x140d04ae0
namespace f4m_140d04ae0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140d04ae0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140d04ae0

// @f4 0x140d04b30
namespace f4m_140d04b30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140d04b30(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140d04b30

// @f4 0x140d04b70
namespace f4m_140d04b70 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14049c970_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_140d04b70(void* self, FUN_14049c970_Struct* ptr)
{
    ptr->unk10 = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_140d04b70

// @f4 0x140d04cc0
namespace f4m_140d04cc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_140d04cc0()
{
}
}   // namespace f4m_140d04cc0

// @f4 0x140d04d10
namespace f4m_140d04d10 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_140d02a20(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_140d02a20(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_140d04d10(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_140d04d10

// @f4 0x140d04dc0
namespace f4m_140d04dc0 {
struct Entry
{
    void* key;
    uint8_t unknown008[0x18];
    Entry* next;
};

struct Table
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    void* endMarker;
};

struct KeyReference
{
    void* pointer;
};

Entry* FUN_140d04dc0(Table* table, Entry* buckets, uint32_t hash, KeyReference* key)
{
    Entry* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        Entry* entry = &buckets[bucket];
        if (entry != NULL && entry->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (entry->key == target)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != table->endMarker);
        }
    }
    return found;
}
}   // namespace f4m_140d04dc0

// @f4 0x140d04e20
namespace f4m_140d04e20 {
// src: New Vegas Hash-map lookup by key reference.

struct CombatThreatRecord
{
    void* m_pThreatActor;
    float fRadius;
    void* m_fStartTime;
};

struct NiTMapItem
{
    NiTMapItem* pkNext;
    unsigned int uiHash;
    CombatThreatRecord* pkData;
};

struct NiTMapBase
{
    int m_uiHashSize;
    NiTMapItem** m_ppkHashTable;
    virtual ~NiTMapBase();
    virtual unsigned int __thiscall GetHash(unsigned int key);
    virtual bool __thiscall Matches(unsigned int key, unsigned int uiHash);
    bool __thiscall FUN_140d04e20(unsigned int key, CombatThreatRecord*& value);
};


bool __thiscall NiTMapBase::FUN_140d04e20(unsigned int key, CombatThreatRecord*& value)
{
    NiTMapItem* item;
    unsigned int index = GetHash(key);
    item = m_ppkHashTable[index];
    while (item)
    {
        if (Matches(key, item->uiHash))
        {
            value = item->pkData;
            return true;
        }
        item = item->pkNext;
    }
    return false;
}
}   // namespace f4m_140d04e20

// @f4 0x140d04ed0
namespace f4m_140d04ed0 {
// Hash helper: writes the CRC32 of a key into a_crc.
void FUN_141b107a0(uint32_t* a_crc, uint32_t a_key, uint32_t a_initial);

// src: PDB 1.10.155
struct BGSFormChanges
{
	struct ChangeFlags
	{
		uint64_t iFlags;
	};
	ChangeFlags iChangeFlags;
	struct UnloadedFormBufferState
	{
		struct BufferState
		{
			void* pBuffer;
		};
		BufferState Buffer;
	};
	UnloadedFormBufferState UnloadedFormBuffer;
};

// src: PDB 1.10.155
struct BSTScatterTableEntry
{
	uint32_t Key;
	BGSFormChanges Value;
	BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155
struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	void* unk08;
	BSTScatterTableEntry* pTerminator;
	void* unk18;
	BSTScatterTableEntry* pTable;
};

bool FUN_140d04ed0(BSTScatterTableBase* a_this, const uint32_t& a_key, BGSFormChanges& a_value)
{
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);

	BSTScatterTableEntry* found = nullptr;
	if (a_this->pTable != nullptr)
	{
		BSTScatterTableEntry* entry = &a_this->pTable[hash & (a_this->uiSize - 1)];
		if (entry != nullptr && entry->pNext != nullptr)
		{
		scan:
			if (entry->Key == a_key)
			{
				found = entry;
			}
			else
			{
				entry = entry->pNext;
				if (entry != nullptr && entry != a_this->pTerminator)
				{
					goto scan;
				}
			}
		}
	}

	const bool result = found != nullptr;
	if (result)
	{
		a_value = found->Value;
	}
	return result;
}
}   // namespace f4m_140d04ed0

// @f4 0x140d04f70
namespace f4m_140d04f70 {
// FUN_140d04f70: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140d04f70
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140d02a20(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_140d04f70(void* const& a_key, void* a_value);
};

void Table_140d04f70::FUN_140d04f70(void* const& a_key, void* a_value)
{
	Table_140d04f70* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_140d02a20(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140d04f70
