// src/f4staging/f4blk_140110000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"

// @f4 0x140119d70
namespace f4m_140119d70 {
struct FORM_140119d70 {
    uint8_t unk00[8];
    uint32_t formID;
    uint32_t groupType;
};

struct TESForm_140119d70 {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0xbd];
    uint64_t unkD8;
    uint8_t unkE0[0x14];
    uint16_t flags;
};

extern "C" TESForm_140119d70* FUN_140152c90(uint32_t formID);
extern "C" bool FUN_140131f50(void* target);

class TESDataHandler {
public:
    bool FormGroupLoadsInGame(void* apFile, FORM_140119d70* apFormGroup);
};

// src: PC_PDB_2019 0x140119d70
bool TESDataHandler::FormGroupLoadsInGame(void* apFile, FORM_140119d70* apFormGroup)
{
    bool result = true;
    if (apFormGroup != 0) {
        uint32_t groupType = apFormGroup->groupType;
        if (groupType >= 4) {
            if (groupType <= 5 || groupType == 9) {
                if (apFile != 0 && !FUN_140131f50(apFile))
                    result = true;
                else
                    result = false;
            } else if (groupType == 10) {
                TESForm_140119d70* form = FUN_140152c90(apFormGroup->formID);
                if (form != 0 && form->formType == 0x50) {
                    uint16_t flags = form->flags;
                    uint8_t bit = static_cast<uint8_t>(flags >> 4);
                    if (result && (bit & 1) && form->unkD8 == 0)
                        form->flags = static_cast<uint16_t>(flags | 0x8000);
                    else
                        result = false;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140119d70

// @f4 0x140119e80
namespace f4m_140119e80 {
class TESFile {
public:
    bool GetMaster() const;
    bool GetChecked() const;
    void ChangeBufferSize(int aiSize);
};

// Thread's memory-context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext {
    uint32_t value;
};

class TESDataHandler {
public:
    uint8_t unk000[0xfb0];
    BSSimpleList<TESFile*> listFiles;

    void SetMasterFileLargeBuffer(int aiLargeBuffer);
};

// Applies the large read buffer size to every checked master file.
// src: PC_PDB_2019 0x140119e80
void TESDataHandler::SetMasterFileLargeBuffer(int aiLargeBuffer)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x61;
    for (BSSimpleList<TESFile*>* node = &listFiles; node && node->m_item; node = node->m_pkNext) {
        TESFile* file = node->m_item;
        if (file->GetMaster() && file->GetChecked())
            file->ChangeBufferSize(aiLargeBuffer);
    }
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_140119e80

// @f4 0x140119f50
namespace f4m_140119f50 {
struct NamedEntry;
struct NamedEntryArray
{
    NamedEntry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    void Sort(uint32_t first, uint32_t last);
};

typedef int (*EntryCompare)(const NamedEntry* left, const NamedEntry* right);
int FUN_14011eec0(const NamedEntry* left, const NamedEntry* right);
uint32_t FUN_14011f850(NamedEntryArray* array, EntryCompare compare, uint32_t first, uint32_t last);
void FUN_14011f940(NamedEntryArray* array, EntryCompare compare, uint32_t first, uint32_t last);

__forceinline void NamedEntryArray::Sort(uint32_t first, uint32_t last)
{
    if (first < last)
    {
        uint32_t pivot = FUN_14011f850(this, FUN_14011eec0, first, last);
        if (pivot > first)
            FUN_14011f940(this, FUN_14011eec0, first, pivot - 1);
        if (pivot < count - 1)
            FUN_14011f940(this, FUN_14011eec0, pivot + 1, last);
    }
}

struct NamedEntryCatalog
{
    NamedEntryArray& Entries()
    {
        return *reinterpret_cast<NamedEntryArray*>(reinterpret_cast<uint8_t*>(this) + 0x200);
    }

    void FUN_140119f50();
};

void NamedEntryCatalog::FUN_140119f50()
{
    NamedEntryArray& array = Entries();
    if (array.count > 1)
        array.Sort(0, array.count - 1);
}
}   // namespace f4m_140119f50
