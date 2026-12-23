// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders. Here it is a pointer that starts at zero, so there is
// no guard bit, construction or registration to write: the function reads and writes its placeholder.
#include "f4_common.h"
#include "BSTArray.h"

// src: PC_PDB_2019 0x14031e300 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names, the function-local static's name, slots, bases,
//      layouts)

class TESGlobal;
class TESForm;

// src: PDB 1.10.155 (the form type this function reads, with its literal value)
enum ENUM_FORM_ID
{
    LVSP_ID = 0x55
};

// src: PDB 1.10.155 (the chunks this function reads, with their literal values)
enum CHUNK_ID
{
    CIDA_ID = 0x41445443,
    LLKC_ID = 0x434B4C4C,
    VMAD_ID = 0x44414D56,
    COED_ID = 0x44454F43,
    EDID_ID = 0x44494445,
    LVLD_ID = 0x444C564C,
    OBND_ID = 0x444E424F,
    OBTE_ID = 0x4554424F,
    LVLF_ID = 0x464C564C,
    LLOF_ID = 0x464F4C4C,
    LVSG_ID = 0x4753564C,
    LVLG_ID = 0x474C564C,
    OBML_ID = 0x4C4D424F,
    LVLM_ID = 0x4D4C564C,
    PTRN_ID = 0x4E525450,
    LVLO_ID = 0x4F4C564C,
    STCP_ID = 0x50435453,
    OBLT_ID = 0x544C424F,
    LLCT_ID = 0x54434C4C
};

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_FORMS = 0x62
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (the
// verified form of 0x141c95bc0 and 0x1400fccb0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PDB 1.10.155 (Instance, Allocate, UpdateInitState, AutoScrapBuffer with its member, constructor, destructor and
// QPtr, and their parameters); the main heap's instance buffer and init fence are the placeholders of Instance's
// statics
class MemoryManager
{
public:
    struct AutoScrapBuffer
    {
        AutoScrapBuffer(unsigned __int64 aSize, unsigned __int64 aAlignment);
        ~AutoScrapBuffer();
        void* QPtr() const { return pPtr; }

        void* pPtr;
    };

    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (members)
struct FORM
{
    uint8_t unknown000[0x14];
    unsigned short sFormVersion;
    uint8_t unknown016[0x2];
};

// src: PDB 1.10.155 (members, GetTESForm, GetTESChunk, NextChunk, GetChunkSize, GetChunkData, GetFormVersion; the two
// accessors as the game's code reads them, GetFormVersion as its own copy 0x140052970); a private stand-in until
// include/ has it
class TESFile
{
public:
    ENUM_FORM_ID GetTESForm();
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    unsigned int GetChunkSize() { return m_actualChunkSize; }
    bool GetChunkData(void*, unsigned int);
    unsigned short GetFormVersion() { return m_currentform.sFormVersion; }

private:
    uint8_t unknown000[0x29C];
    FORM m_currentform;
    uint8_t unknown2b4[0x4];
    unsigned int m_actualChunkSize;
};

// src: PDB 1.10.155 (the constructor, the destructor, Load; the size, 0x18)
class ContainerItemExtra
{
public:
    ContainerItemExtra();
    ~ContainerItemExtra();
    bool Load(TESFile*);

private:
    uint8_t unknown000[0x18];
};

// src: PDB 1.10.155 (members)
struct LEVELED_OBJECT
{
    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (members)
struct LEVELED_OBJECT_FILE
{
    unsigned short sLevel;
    unsigned int iFormID;
    unsigned short sCount;
    unsigned char cChanceNone;
};

template <class T, class BlockAllocator>
class BSTArray;

template <class FirstType, class SecondType>
struct BSTTuple;

// src: PDB 1.10.155 (SharedVal, Load)
namespace BGSTypedFormValuePair
{
    union SharedVal;

    void Load(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>*&, TESFile*);
}

// src: PDB 1.10.155 (Items, Load)
namespace BGSMod
{
    namespace Template
    {
        class Items
        {
        public:
            void Load(TESFile*);
        };
    }
}

// src: PDB 1.10.155 (the primary vtable, slots 0-68, the members' range, LoadForm, LoadVMData, LoadSoundTagComponent,
// SetInitialized); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual bool Load(TESFile*);  // slot 9
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void LoadObjectBound(TESFile*);  // slot 43
    virtual void unknown160();
    virtual void LoadPreviewTransform(TESFile*);  // slot 45
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual bool SetFormEditorID(const char*);  // slot 59
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual BGSMod::Template::Items* GetObjectTemplate();  // slot 68

    void LoadForm(TESFile*);
    void LoadVMData(TESFile*) const;
    void LoadSoundTagComponent(TESFile*);
    void SetInitialized(bool);

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESForm
{
private:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (slot 0, members, SetChanceNone, SetSpecialGlobal, AllocateNewLeveledListArray, AddLeveledObject);
// a private stand-in until include/ has it
class TESLeveledList
{
public:
    virtual ~TESLeveledList();

    void SetChanceNone(unsigned char);
    void SetSpecialGlobal(TESGlobal*);
    LEVELED_OBJECT* AddLeveledObject(unsigned short, unsigned short, unsigned char, TESForm*, ContainerItemExtra*);

protected:
    void AllocateNewLeveledListArray(unsigned char);

    TESGlobal* pChanceGlobal;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pKeywordChanceA;
    uint8_t unknown018[0x13];
    unsigned char cLLFlags;
    unsigned char cMaxUseAllCount;
};

// src: PDB 1.10.155 (bases, Load)
class TESLevSpell : public TESBoundObject, public TESLeveledList
{
public:
    virtual bool Load(TESFile* apFile);
};

// plastload (src: PDB 1.10.155), Load's own static: the entry read last, which a following COED chunk's extra data
// belongs to; it starts at zero
extern LEVELED_OBJECT* DAT_1458e3730;

// Reads a leveled spell list from its plugin record: the editor ID (in the forms' memory context), the bound, preview
// and sound components, the object templates and script data, the chance none, flags, globals and keyword chances,
// and the list itself (its size, each entry, and an entry's extra data, which follows the entry it belongs to).
bool TESLevSpell::Load(TESFile* apFile)
{
    unsigned char formType = apFile->GetTESForm();
    if (formType != LVSP_ID)
        return false;

    LoadForm(apFile);
    do
    {
        switch (apFile->GetTESChunk())
        {
        case EDID_ID:
            {
                AutoMemContext memContext(MC_GAME_FORMS, false, __FILE__, __LINE__);
                MemoryManager::AutoScrapBuffer buffer(apFile->GetChunkSize(), 8);
                char* editorID = static_cast<char*>(buffer.QPtr());
                apFile->GetChunkData(editorID, apFile->GetChunkSize());
                SetFormEditorID(editorID);
            }
            break;
        case OBND_ID:
            LoadObjectBound(apFile);
            break;
        case PTRN_ID:
            LoadPreviewTransform(apFile);
            break;
        case VMAD_ID:
            LoadVMData(apFile);
            break;
        case STCP_ID:
            LoadSoundTagComponent(apFile);
            break;
        case OBTE_ID:
        case OBML_ID:
        case OBLT_ID:
            if (BGSMod::Template::Items* pTemplate = GetObjectTemplate())
                pTemplate->Load(apFile);
            break;
        case LVLD_ID:
            {
                unsigned char cdata = 0;
                apFile->GetChunkData(&cdata, 1);
                SetChanceNone(cdata);
            }
            break;
        case LVLM_ID:
            apFile->GetChunkData(&cMaxUseAllCount, 1);
            break;
        case LVLF_ID:
            apFile->GetChunkData(&cLLFlags, 1);
            break;
        case LVLG_ID:
            {
                // the global's form ID, kept in the pointer until the form is resolved
                unsigned int itempint = 0;
                apFile->GetChunkData(&itempint, 4);
                pChanceGlobal = reinterpret_cast<TESGlobal*>(static_cast<uintptr_t>(itempint));
            }
            break;
        case LVSG_ID:
            {
                unsigned int itempint = 0;
                apFile->GetChunkData(&itempint, 4);
                SetSpecialGlobal(reinterpret_cast<TESGlobal*>(static_cast<uintptr_t>(itempint)));
            }
            break;
        case LLKC_ID:
            BGSTypedFormValuePair::Load(pKeywordChanceA, apFile);
            break;
        case CIDA_ID:
        case LLOF_ID:
        case LLCT_ID:
        case LVLO_ID:
        case COED_ID:
            {
                switch (apFile->GetTESChunk())
                {
                case LLCT_ID:
                    {
                        unsigned char uccount = 0;
                        apFile->GetChunkData(&uccount, 1);
                        AllocateNewLeveledListArray(uccount);
                    }
                    break;
                case LVLO_ID:
                    {
                        LEVELED_OBJECT_FILE fileLevObj;
                        memset((void*)&fileLevObj, 0, sizeof(fileLevObj));
                        apFile->GetChunkData(&fileLevObj, sizeof(fileLevObj));
                        if (apFile->GetFormVersion() < 0x45)
                            fileLevObj.cChanceNone = 0;
                        DAT_1458e3730 = AddLeveledObject(fileLevObj.sLevel, fileLevObj.sCount, fileLevObj.cChanceNone,
                                                     reinterpret_cast<TESForm*>(static_cast<uintptr_t>(fileLevObj.iFormID)),
                                                     0);
                    }
                    break;
                case COED_ID:
                    if (DAT_1458e3730)
                    {
                        AutoMemContext memContext(MC_GAME_FORMS, false, __FILE__, __LINE__);
                        ContainerItemExtra* pExtra = new ContainerItemExtra;
                        pExtra->Load(apFile);
                        DAT_1458e3730->pItemExtra = pExtra;
                    }
                    break;
                }
            }
            break;
        }
    } while (apFile->NextChunk());

    SetInitialized(false);
    return true;
}
