#include "f4_common.h"
#include <string>

// src: PC_PDB_2019 0x14128ef00
// Inventory3DManager lambda (Game/Interface/Inventory3DManager.cpp): folds the name of each attached mod into a
// running hash, using the standard library's string hash.

extern char DAT_1438cc980[];          // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;    // its init state

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The game routes the global heap operators to its own heap.  src: PC_PDB_2019
inline void __cdecl operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

// src: modding community (BaseFormComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitializeData(void* apForm);
    virtual void CopyComponent(BaseFormComponent* apComponent);
    virtual void CopyComponent(BaseFormComponent* apComponent, void* apOwner);
};

// src: modding community (TESFullName)
class TESFullName : public BaseFormComponent
{
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;
};

// src: modding community (BGSMod::Attachment::Mod: TESForm, then TESFullName at +0x20)
class BGSModAttachmentMod
{
public:
    char formData[0x20];         // 00 (TESForm)
    TESFullName fullName;        // 20
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Reasoned: the lambda's captures (the running hash, by reference).
struct ModNameHashCaptures
{
    unsigned __int64& uiHash;
};

// src: PC_PDB_2019 0x14128ef00 (<lambda>::operator())
BSContainer::ForEachResult FUN_14128ef00(const ModNameHashCaptures* apCaptures, const BGSModAttachmentMod* apMod)
{
    std::string name(apMod->fullName.GetFullName());
    apCaptures->uiHash += std::hash<std::string>()(name);
    return BSContainer::kContinue;
}
