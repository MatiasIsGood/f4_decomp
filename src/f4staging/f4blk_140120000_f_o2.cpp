// src/f4staging/f4blk_140120000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>

// @f4 0x14012f470
namespace f4m_14012f470 {
struct Entry_14012f470 {
    uint32_t key;
    uint32_t value;
    uint32_t unk08;
};

struct Table_14012f470 {
    Entry_14012f470* data;
    uint64_t unk08;
    uint32_t size;
};

struct Holder_14012f470 {
    uint8_t unk00[0x3B8];
    Table_14012f470* table;
};

struct Query_14012f470 {
    uint8_t unk00[0x14];
    uint32_t key;
};

extern "C" uint32_t FUN_14012f470(Holder_14012f470* self, Query_14012f470* query)
{
    Table_14012f470* table = self->table;
    uint32_t result = 0;
    uint32_t count = table->size;
    uint32_t i = 0;
    do {
        if (i >= count) {
            break;
        }
        Entry_14012f470* entry = &table->data[i];
        if (entry->key == query->key) {
            result = entry->value;
        }
        ++i;
    } while (result == 0);
    return result;
}
}   // namespace f4m_14012f470

// @f4 0x14012f4d0
namespace f4m_14012f4d0 {
struct Entry_14012f4d0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Table_14012f4d0 {
    Entry_14012f4d0* data;
    uint64_t unk08;
    uint32_t count;
};

struct Cls_14012f4d0 {
    uint8_t unk00[0x3b8];
    Table_14012f4d0* table;
};

struct Arg_14012f4d0 {
    uint8_t unk00[0x14];
    uint32_t key;
};

extern "C" uint32_t FUN_14012f4d0(Cls_14012f4d0* self, Arg_14012f4d0* arg)
{
    Table_14012f4d0* table = self->table;
    uint32_t r8d = 0;
    uint32_t r10d = table->count;
    uint32_t ecx = r8d;
    do {
        if (ecx >= r10d) {
            break;
        }
        Entry_14012f4d0* r9 = &table->data[ecx];
        if (r9->unk00 == arg->key) {
            r8d = r9->unk08;
        }
        ++ecx;
    } while (r8d == 0);
    return r8d;
}
}   // namespace f4m_14012f4d0

// @f4 0x14012f530
namespace f4m_14012f530 {
// One cell's temporary offset inside the cell-offset table.  src: PC_PDB_2019
struct InteriorCellOffsetDataStruct
{
    uint32_t formID;      // 0x00  form the offset belongs to
    uint32_t uiOffset;    // 0x04  temporary file offset of that form
    uint32_t uiUnk08;     // 0x08  cleared when an entry is added
};

// The engine's dynamic array: allocator state first, then the element count.  src: reasoned (BSTArray.h layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class TESForm
{
public:
    unsigned char unk000[0x14];
    uint32_t formID;      // 0x14
};

class TESObjectCELL : public TESForm
{
};

class TESFile
{
public:
    // src: PC_PDB_2019 0x14012f530
    void SetTempOffsetForCell(TESObjectCELL* apCell, unsigned int auiOffset);

private:
    unsigned char unk000[0x3b8];
    BSTArray<InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>* pInteriorCellOffsetData;    // 0x3b8
};

// Records auiOffset as the temporary file offset of apCell: an existing entry for the cell is
// updated in place, otherwise a zeroed entry is appended to the cell-offset table.
void TESFile::SetTempOffsetForCell(TESObjectCELL* apCell, unsigned int auiOffset)
{
    bool bFound = false;
    uint32_t uiCount = pInteriorCellOffsetData->size;

    for (uint32_t i = 0; !bFound && i < uiCount; i++)
    {
        if (((InteriorCellOffsetDataStruct*)pInteriorCellOffsetData->data)[i].formID == apCell->formID)
        {
            bFound = true;
            ((InteriorCellOffsetDataStruct*)pInteriorCellOffsetData->data)[i].uiOffset = auiOffset;
        }
    }

    if (!bFound)
    {
        uint32_t uiFormID = apCell->formID;
        uint32_t uiCap = pInteriorCellOffsetData->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(pInteriorCellOffsetData);
        BSTArray<InteriorCellOffsetDataStruct, BSTArrayHeapAllocator>* pArray = pInteriorCellOffsetData;

        uint32_t uiIndex = pArray->AddUninitialized(functor, uiCap, sizeof(InteriorCellOffsetDataStruct));
        if (uiIndex != 0xFFFFFFFFu)
        {
            InteriorCellOffsetDataStruct* pItem = (InteriorCellOffsetDataStruct*)pArray->data + uiIndex;
            if (pItem)
            {
                pItem->formID = uiFormID;
                pItem->uiOffset = auiOffset;
                pItem->uiUnk08 = 0;
            }
        }
    }
}
}   // namespace f4m_14012f530

// @f4 0x14012f600
namespace f4m_14012f600 {
// addr: 0x14012f600
// src: PC_PDB_2019 0x14012f600
// src: reasoned from disassembly

struct TESObjectCELL_14012f600 {
    char pad0[0x14];
    unsigned int iFormID;  // +0x14
};

struct InteriorCellOffsetDataStruct_14012f600 {
    unsigned int uiFormID;  // +0x00
    unsigned int uiUnused;  // +0x04
    unsigned int uiOffset;  // +0x08
};

struct InteriorCellOffsetArray_14012f600 : public BSTArrayHeapAllocator {
    BSTArrayBase base;  // +0x10
};

class TESFile_14012f600 {
public:
    void FUN_14012f600(TESObjectCELL_14012f600* apCell, unsigned int auiOffset);

    char pad0[0x3b8];
    InteriorCellOffsetArray_14012f600* pInteriorCellOffsetData;  // +0x3b8
};

void TESFile_14012f600::FUN_14012f600(TESObjectCELL_14012f600* apCell, unsigned int auiOffset)
{
    bool bFound = false;
    unsigned int uiCount = pInteriorCellOffsetData->base.size;
    for (unsigned int i = 0; !bFound && i < uiCount; ++i) {
        InteriorCellOffsetDataStruct_14012f600& kData = static_cast<InteriorCellOffsetDataStruct_14012f600*>(pInteriorCellOffsetData->data)[i];
        if (kData.uiFormID == apCell->iFormID) {
            bFound = true;
            kData.uiOffset = auiOffset;
        }
    }
    if (!bFound) {
        InteriorCellOffsetDataStruct_14012f600 kEntry;
        kEntry.uiFormID = apCell->iFormID;
        kEntry.uiUnused = 0;
        kEntry.uiOffset = auiOffset;
        InteriorCellOffsetArray_14012f600* pArray = pInteriorCellOffsetData;
        uint32_t uiCapacity = pArray->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(pArray);
        uint32_t uiIndex = pArray->base.AddUninitialized(kFunctor, uiCapacity, sizeof(InteriorCellOffsetDataStruct_14012f600));
        if (uiIndex != 0xFFFFFFFF) {
            InteriorCellOffsetDataStruct_14012f600* pSlot = static_cast<InteriorCellOffsetDataStruct_14012f600*>(pArray->data) + uiIndex;
            if (pSlot)
                *pSlot = kEntry;
        }
    }
}
}   // namespace f4m_14012f600

// @f4 0x14012f6f0
namespace f4m_14012f6f0 {
struct FileTimeHolder
{
    uint8_t unknown000[0x318];
    FILETIME fileTime;
};

void FUN_14012f6f0(FileTimeHolder* object, SYSTEMTIME* systemTime)
{
    FILETIME localTime;
    FileTimeToLocalFileTime(&object->fileTime, &localTime);
    FileTimeToSystemTime(&localTime, systemTime);
}
}   // namespace f4m_14012f6f0

// @f4 0x14012f730
namespace f4m_14012f730 {
struct FileTimeHolder
{
    uint8_t unknown000[0x310];
    FILETIME fileTime;
};

void FUN_14012f730(FileTimeHolder* object, SYSTEMTIME* systemTime)
{
    FILETIME localTime;
    FileTimeToLocalFileTime(&object->fileTime, &localTime);
    FileTimeToSystemTime(&localTime, systemTime);
}
}   // namespace f4m_14012f730

// @f4 0x14012f770
namespace f4m_14012f770 {
struct Node_14012f770 {
    char pad[0x334];
    unsigned int flags;
    bool Flag2() const { return (flags >> 2) & 1; }
};

struct Owner_14012f770 {
    char pad[0x358];
    unsigned int count;
    unsigned int pad2;
    Node_14012f770** items;
    bool FUN_14012f7e0(void* a, int b);
    bool FUN_14012f770(void* a);
};

bool Owner_14012f770::FUN_14012f770(void* a)
{
    if (!FUN_14012f7e0(a, 0))
        return false;
    if (!items)
        return false;
    bool result = true;
    for (long long i = 0; i < (long long)count; i++) {
        Node_14012f770* n = items[i];
        if (!n || !n->Flag2())
            result = false;
    }
    return result;
}
}   // namespace f4m_14012f770

// @f4 0x14012f980
namespace f4m_14012f980 {
struct Node14012f980 {
    uint8_t unk000[0x358];
    uint32_t childCount;
    uint32_t unk35C;
    Node14012f980** children;
};

// Index 0 is the node itself, 1..childCount its children; anything else gives nothing.
Node14012f980* FUN_14012f980(Node14012f980* node, uint32_t index)
{
    if (index > node->childCount)
        return nullptr;
    if (index == 0)
        return node;
    Node14012f980** children = node->children;
    if (!children)
        return nullptr;
    return children[index - 1];
}
}   // namespace f4m_14012f980

// @f4 0x14012f9b0
namespace f4m_14012f9b0 {
struct ReferenceListNode {
  void *value;
  ReferenceListNode *next;
};

// src: reasoned lookup in a list whose first node is embedded in its owner.
void *GetEmbeddedReferenceListValue(const void *owner, uint32_t index) {
  const ReferenceListNode *node = reinterpret_cast<const ReferenceListNode *>(
      static_cast<const uint8_t *>(owner) + 0x338);
  if (!node->value)
    return 0;
  for (uint32_t position = 1; position < index; ++position) {
    node = node->next;
    if (!node)
      return 0;
  }
  return node->value;
}
}   // namespace f4m_14012f9b0

// @f4 0x14012f9f0
namespace f4m_14012f9f0 {
uint32_t FUN_14012f9f0(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uint32_t*>(data + 0x358);
}
}   // namespace f4m_14012f9f0

// @f4 0x14012fa00
namespace f4m_14012fa00 {
struct TableObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8, ue0, ue8, uf0, uf8;
    uint64_t u100, u108, u110, u118, u120, u128, u130, u138;
    uint64_t u140, u148, u150, u158, u160, u168, u170, u178;
    uint64_t u180, u188, u190, u198, u1a0, u1a8, u1b0, u1b8;
    uint64_t u1c0, u1c8, u1d0, u1d8, u1e0, u1e8, u1f0, u1f8;
    uint64_t u200, u208, u210, u218, u220, u228, u230, u238;
    uint64_t u240, u248, u250, u258, u260, u268, u270, u278;
    uint64_t u280, u288, u290, u298, u2a0, u2a8, u2b0, u2b8;
    uint64_t u2c0, u2c8, u2d0, u2d8, u2e0, u2e8, u2f0, u2f8;
    uint64_t u300, u308, u310, u318, u320, u328, u330, u338;
    uint64_t u340, u348, u350;
    uint32_t count;
    uint32_t pad35c;
    const void** items;

    uint32_t FUN_14012fa00(const void* target);
};

uint32_t TableObj::FUN_14012fa00(const void* target) {
    const void** arr = items;
    uint32_t n = count;
    uint32_t i = 0;
    if (!arr) {
        return i;
    }
    for (; i < n; ++i) {
        if (arr[i] == target) {
            return i + 1;
        }
    }
    return 0;
}
}   // namespace f4m_14012fa00

// @f4 0x14012fa40
namespace f4m_14012fa40 {
extern "C" void FUN_140132930(void* self);
// src: PC_PDB_2019 0x14012fa40
void FUN_14012fa40(void* self) { FUN_140132930(self); }
}   // namespace f4m_14012fa40
