// src/f4staging/f4blk_1403c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403c19d0
namespace f4m_1403c19d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

void* AllocateDefaultAlignedBytes(size_t size);

class SeenData {
public:
    virtual ~SeenData();

protected:
    uint32_t seenBits[8];
};

class IntSeenData : public SeenData {
public:
    IntSeenData(char x, char y);
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }

    char sectionX;
    char sectionY;
    IntSeenData* nextSection;
};

class ExtraDataList {
public:
    SeenData* GetSeenData() const;
    void SetSeenData(SeenData* data);
};

class BaseFormComponent;
class TESFile;

enum CellChangeFlags { kSeenDataChanged = static_cast<int>(0x80000000u) };

class TESForm {
public:
    virtual ~TESForm();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual bool LoadPartial(TESFile* file);
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool copyEditorId, void* formMap);
    virtual bool AddChange(int flags);
};

class TESObjectCELL : public TESForm {
public:
    IntSeenData* GetIntSeenSection(char x, char y, bool create);

private:
    enum { kInterior = 1 };
    unsigned char cellState[0x38];
    uint8_t cellFlags;
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x1403c19d0
IntSeenData* TESObjectCELL::GetIntSeenSection(char x, char y, bool create)
{
    AutoMemContext memoryContext(0x67);
    IntSeenData* section = nullptr;
    if (cellFlags & kInterior) {
        section = dynamic_cast<IntSeenData*>(extraList->GetSeenData());
        IntSeenData* previous = nullptr;
        while (section && (section->sectionX != x || section->sectionY != y)) {
            previous = section;
            section = section->nextSection;
        }
        if (!section && create) {
            if (previous) {
                section = new IntSeenData(x, y);
                previous->nextSection = section;
            } else {
                section = new IntSeenData(x, y);
                extraList->SetSeenData(section);
                AddChange(kSeenDataChanged);
            }
        }
    }
    return section;
}
}   // namespace f4m_1403c19d0
