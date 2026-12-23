// src/f4staging/f4blk_1403a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1403ae440
namespace f4m_1403ae440 {
struct Cell_1403ae440;
struct GroupForm_1403ae440;
struct RelatedForm_1403ae440;

extern uint32_t DAT_1436d6810;

bool FUN_1401546f0(Cell_1403ae440* cell, GroupForm_1403ae440* group, bool allow, bool currentOnly);
bool FUN_1401547e0(RelatedForm_1403ae440* form, uint32_t formID);
uint32_t FUN_1403ae720(Cell_1403ae440* cell);
uint32_t FUN_1403ae7b0(Cell_1403ae440* cell);

struct GroupForm_1403ae440 {
    uint32_t formType; 
    uint32_t unk04; 
    uint32_t formID; 
    uint32_t groupType; 
};

struct RelatedForm_1403ae440 {
    virtual void unk00_1403ae440() = 0;
    virtual void unk01_1403ae440() = 0;
    virtual void unk02_1403ae440() = 0;
    virtual void unk03_1403ae440() = 0;
    virtual void unk04_1403ae440() = 0;
    virtual void unk05_1403ae440() = 0;
    virtual void unk06_1403ae440() = 0;
    virtual void unk07_1403ae440() = 0;
    virtual void unk08_1403ae440() = 0;
    virtual void unk09_1403ae440() = 0;
    virtual void unk0a_1403ae440() = 0;
    virtual void unk0b_1403ae440() = 0;
    virtual void unk0c_1403ae440() = 0;
    virtual void unk0d_1403ae440() = 0;
    virtual void unk0e_1403ae440() = 0;
    virtual void unk0f_1403ae440() = 0;
    virtual void unk10_1403ae440() = 0;
    virtual void unk11_1403ae440() = 0;
    virtual void unk12_1403ae440() = 0;
    virtual void unk13_1403ae440() = 0;
    virtual void unk14_1403ae440() = 0;
    virtual void unk15_1403ae440() = 0;
    virtual void unk16_1403ae440() = 0;
    virtual void unk17_1403ae440() = 0;
    virtual void unk18_1403ae440() = 0;
    virtual void unk19_1403ae440() = 0;
    virtual void unk1a_1403ae440() = 0;
    virtual void unk1b_1403ae440() = 0;
    virtual void unk1c_1403ae440() = 0;
    virtual void unk1d_1403ae440() = 0;
    virtual void unk1e_1403ae440() = 0;
    virtual void unk1f_1403ae440() = 0;
    virtual void unk20_1403ae440() = 0;
    virtual void unk21_1403ae440() = 0;
    virtual void unk22_1403ae440() = 0;
    virtual void unk23_1403ae440() = 0;
    virtual void unk24_1403ae440() = 0;
    virtual void unk25_1403ae440() = 0;
    virtual void unk26_1403ae440() = 0;
    virtual void unk27_1403ae440() = 0;
    virtual void unk28_1403ae440() = 0;
    virtual void unk29_1403ae440() = 0;
    virtual void unk2a_1403ae440() = 0;
    virtual void unk2b_1403ae440() = 0;
    virtual void unk2c_1403ae440() = 0;
    virtual void unk2d_1403ae440() = 0;
    virtual void unk2e_1403ae440() = 0;
    virtual void unk2f_1403ae440() = 0;
    virtual void unk30_1403ae440() = 0;
    virtual void unk31_1403ae440() = 0;
    virtual void unk32_1403ae440() = 0;
    virtual void unk33_1403ae440() = 0;
    virtual void unk34_1403ae440() = 0;
    virtual void unk35_1403ae440() = 0;
    virtual void unk36_1403ae440() = 0;
    virtual bool matchesGroup_1403ae440(GroupForm_1403ae440* group, bool allow, bool currentOnly) = 0;
};

struct Cell_1403ae440 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint32_t formFlags; 
    uint32_t unk14; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint8_t cellFlagBits; 
    uint8_t unk41; 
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
    uint64_t unka0; 
    uint64_t unka8; 
    uint64_t unkb0; 
    uint64_t unkb8; 
    uint64_t unkc0; 
    RelatedForm_1403ae440* related; 
};

// src: PC_PDB_2019 0x1403ae440
bool FUN_1403ae440(Cell_1403ae440* cell, GroupForm_1403ae440* group, bool allowParentGroups, bool currentOnly)
{
    bool result = false;

    if (group != 0 && group->formType == DAT_1436d6810)
    {
        uint8_t cellFlag = cell->cellFlagBits & 1;
        RelatedForm_1403ae440* related = cellFlag ? 0 : cell->related;

        switch (group->groupType)
        {
        case 0:
            if (!allowParentGroups)
                break;
            if (cellFlag)
                result = FUN_1401546f0(cell, group, allowParentGroups, currentOnly);
            else
                result = related->matchesGroup_1403ae440(group, allowParentGroups, currentOnly);
            break;
        case 1:
            if (cellFlag)
                break;
            if (!FUN_1401547e0(related, group->formID))
                break;
            if (allowParentGroups || (cell->formFlags & 0x400))
                result = true;
            break;
        case 2:
        case 4:
            if (!(cell->formFlags & 0x400) && allowParentGroups && group->formID == FUN_1403ae720(cell))
                result = true;
            break;
        case 3:
        case 5:
            if (!(cell->formFlags & 0x400))
            {
                if (group->formID == FUN_1403ae7b0(cell))
                    result = true;
            }
            break;
        }
    }

    return result;
}
}   // namespace f4m_1403ae440

// @f4 0x1403ae580
namespace f4m_1403ae580 {
extern uint32_t DAT_1436d6810;
extern uint32_t DAT_1436d6ed0;
extern uint32_t DAT_1436d6dc8;

struct CellKey_1403ae580 {
    uint32_t formID;    // 0x00
    uint32_t unk04;     // 0x04
    uint32_t id;        // 0x08
    uint32_t type;      // 0x0c
    uint32_t unk10;     // 0x10
};

struct ExteriorData_1403ae580 {
    char pad00[0x14];
    uint32_t id;        // 0x14
};

class TESObjectCELL {   // src: RTTI (owner of virtual slot 56)
public:
    void FUN_1403ae580(CellKey_1403ae580* out, const CellKey_1403ae580* in);
    uint32_t FUN_1403ae720();
    uint32_t FUN_1403ae7b0();

    bool IsInterior() const { return (cellFlags & 1) != 0; }
    ExteriorData_1403ae580* GetExterior() const { return IsInterior() ? 0 : exterior; }

    char pad00[0x10];
    uint32_t formFlags;     // 0x10
    char pad14[0x40 - 0x14];
    uint16_t cellFlags;     // 0x40
    char pad42[0xc8 - 0x42];
    ExteriorData_1403ae580* exterior;   // 0xc8
};

void TESObjectCELL::FUN_1403ae580(CellKey_1403ae580* out, const CellKey_1403ae580* in) {
    if (!out)
        return;
    out->formID = 0;
    if (!IsInterior()) {
        if (!in)
            return;
        switch (in->type) {
        case 0:
            if (in->id == DAT_1436d6ed0) {
                out->formID = DAT_1436d6810;
                out->type = 1;
                out->id = GetExterior()->id;
                out->unk04 = 0;
                out->unk10 = 0;
            }
            break;
        case 1:
            if (in->id == GetExterior()->id && !(formFlags & 0x400)) {
                out->formID = DAT_1436d6810;
                out->type = 4;
                out->id = FUN_1403ae720();
                out->unk04 = 0;
                out->unk10 = 0;
            }
            break;
        case 4:
            if (in->id == FUN_1403ae720() && !(formFlags & 0x400)) {
                out->formID = DAT_1436d6810;
                out->type = 5;
                out->id = FUN_1403ae7b0();
                out->unk04 = 0;
                out->unk10 = 0;
            }
            break;
        }
    } else if (!in) {
        out->formID = DAT_1436d6810;
        out->type = 0;
        out->id = DAT_1436d6dc8;
        out->unk04 = 0;
        out->unk10 = 0;
    } else {
        switch (in->type) {
        case 0:
            if (in->id == DAT_1436d6dc8) {
                out->formID = DAT_1436d6810;
                out->type = 2;
                out->id = FUN_1403ae720();
                out->unk04 = 0;
                out->unk10 = 0;
            }
            break;
        case 2:
            if (in->id == FUN_1403ae720()) {
                out->formID = DAT_1436d6810;
                out->type = 3;
                out->id = FUN_1403ae7b0();
                out->unk04 = 0;
                out->unk10 = 0;
            }
            break;
        }
    }
}
}   // namespace f4m_1403ae580

// @f4 0x1403ae720
namespace f4m_1403ae720 {
struct TESFile;
struct TESObjectCELL;

TESFile* FUN_140153690(TESObjectCELL* form, int index);
bool FUN_140131f80(TESFile* file);

struct CellCoordinates
{
    int32_t x;
    int32_t y;
};

struct TESObjectCELL
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint64_t unk18;
    void* fullNameVtable;
    void* fullName;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t cellFlags;
    uint16_t unk42;
    uint32_t unk44;
    uint64_t unk48;
    CellCoordinates* coordinates;

    uint32_t FUN_1403ae720();
};

// Exterior cells: the grid coordinates divided by 32, packed as x in the high word and y in the low word.
// Interior cells: the form index within its file (12 bits for small files, 24 otherwise) modulo 10.
uint32_t TESObjectCELL::FUN_1403ae720()
{
    if (!(cellFlags & 1)) {
        int32_t x;
        int32_t y;
        if (coordinates) {
            x = coordinates->x;
            y = coordinates->y;
        } else {
            x = 0;
            y = 0;
        }
        return ((uint32_t)(int16_t)(x >> 5) << 16) | (uint16_t)(y >> 5);
    }
    uint32_t mask = (FUN_140153690(this, 0) && FUN_140131f80(FUN_140153690(this, 0))) ? 0xFFF : 0xFFFFFF;
    return (formID & mask) % 10;
}
}   // namespace f4m_1403ae720

// @f4 0x1403ae7b0
namespace f4m_1403ae7b0 {
// Packs a form's grid position, or (for forms stored in a plugin) derives a small digit from its id.

class TESFile;

class TESForm {
public:
    virtual void Unknown00();
    TESFile* GetFile(int index);
    uint32_t unknown_08[3];
    uint32_t formID;                // 0x14
    char     unknown_18[0x28];
    uint8_t  flags;                 // 0x40
    char     unknown_41[0xf];
    int32_t* position;              // 0x50
};

bool FUN_140131f80(TESFile* file);

int32_t FUN_1403ae7b0(TESForm* form)
{
    if (!(form->flags & 1))
    {
        int32_t x;
        int32_t y;
        if (form->position)
        {
            x = form->position[0];
            y = form->position[1];
        }
        else
        {
            x = 0;
            y = 0;
        }
        return ((int16_t)(x >> 3) << 16) | (uint16_t)(y >> 3);
    }
    uint32_t mask;
    if (form->GetFile(0) && FUN_140131f80(form->GetFile(0)))
        mask = 0xfff;
    else
        mask = 0xffffff;
    uint32_t id = form->formID & mask;
    return (id % 100) / 10;
}
}   // namespace f4m_1403ae7b0

// @f4 0x1403ae840
namespace f4m_1403ae840 {
// src: groups signed cell coordinates in 32-cell intervals and packs the resulting pair.
uint32_t PackCellBlockCoordinates(int x, int y)
{
    int16_t column = static_cast<int16_t>(x >> 5);
    uint16_t row = static_cast<uint16_t>(y >> 5);
    return (static_cast<uint32_t>(column) << 16) | row;
}
}   // namespace f4m_1403ae840

// @f4 0x1403ae860
namespace f4m_1403ae860 {
// src: groups signed cell coordinates in 8-cell intervals and packs the resulting pair.
uint32_t PackCellSubBlockCoordinates(int x, int y)
{
    int16_t column = static_cast<int16_t>(x >> 3);
    uint16_t row = static_cast<uint16_t>(y >> 3);
    return (static_cast<uint32_t>(column) << 16) | row;
}
}   // namespace f4m_1403ae860

// @f4 0x1403aef00
namespace f4m_1403aef00 {
struct Cell;
struct LoadedCellData;
class UpdateParameters;
typedef uint32_t ReferenceHandle;

extern float DAT_145b5b6d0;

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

struct CellReferenceVisitor
{
    Cell* cell;
    float* distance;
    UpdateParameters* parameters;
};

VisitResult FUN_1403c9730(CellReferenceVisitor* visitor, const ReferenceHandle* reference, bool* erase);
void FUN_141b10d10(uint32_t* count, ReferenceHandle* entries, uint32_t index,
                   uint32_t end, uint32_t shift, uint32_t elementSize);

struct HandleIterator
{
    ReferenceHandle* current;

    explicit HandleIterator(ReferenceHandle* reference) throw() : current(reference) {}
    ~HandleIterator() throw() {}
    bool operator!=(const HandleIterator& other) const throw() { return current != other.current; }
};

struct HandleArray
{
    ReferenceHandle* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    __forceinline ReferenceHandle* At(uint32_t index)
    {
        if (!count)
            return 0;
        return entries + index;
    }

    __forceinline ReferenceHandle* Erase(const HandleIterator& iterator) throw()
    {
        uint32_t index = static_cast<uint32_t>(iterator.current - entries);
        const uint32_t tail = count - index - 1;
        const uint32_t shift = tail < 1 ? tail : 1;
        FUN_141b10d10(&count, entries, index, count - shift, shift, sizeof(*entries));
        --count;
        return At(index);
    }
};


struct CellSpinLock
{
    uint32_t threadId;
    uint32_t lockCount;
};

struct CellReferenceArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorPadding;
    uint32_t count;
};

struct CellWaterSet
{
    uint64_t tableReserved;
    uint32_t hashReserved;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t lastFreeSlot;
    const void* chainEnd;
    uint64_t allocatorReserved;
    void* entries;
};

struct Cell
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t inGameFormFlags;
    uint8_t formType;
    void* fullNameVtable;
    const char* fullName;
    CellSpinLock grassCreateLock;
    CellSpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool detached;
    void* extraData;
    void* cellData;
    void* land;
    float waterHeight;
    void* navMeshes;
    CellReferenceArray references;
    void* autoWater;
    CellWaterSet waterSet;
    CellSpinLock waterLock;
    void* worldSpace;
    LoadedCellData* loadedData;
};

static_assert(offsetof(Cell, cellState) == 0x44, "cell state offset");
static_assert(offsetof(Cell, loadedData) == 0xd0, "loaded data offset");

struct LoadedCellData
{
    __forceinline HandleArray& UpdateHandles()
    {
        return *reinterpret_cast<HandleArray*>(reinterpret_cast<char*>(this) + 0x120);
    }
};

void FUN_1403aef00(Cell* cell, UpdateParameters* parameters)
{
    bool erase;

    const uint8_t attachedState = 8;
    if (cell->cellState == attachedState)
    {
        LoadedCellData* loadedData = cell->loadedData;
        if (loadedData)
        {
            float distance = DAT_145b5b6d0;
            CellReferenceVisitor visitor = { cell, &distance, parameters };
            HandleArray& references = loadedData->UpdateHandles();
            HandleIterator iterator(references.At(0));
            VisitResult result = Continue;

            while (iterator != HandleIterator(references.At(references.count)) && result == Continue)
            {
                erase = false;
                result = FUN_1403c9730(&visitor, iterator.current, &erase);
                if (erase)
                    iterator.current = references.Erase(iterator);
                else
                    ++iterator.current;
            }
        }
    }
}
}   // namespace f4m_1403aef00
