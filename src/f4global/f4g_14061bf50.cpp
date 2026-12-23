#include "f4_common.h"

extern char DAT_1438cc980[]; // cbuffer
extern unsigned DAT_1438cce00; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t, unsigned, bool);
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned*);
};

inline void* operator new[](size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

inline void operator delete[](void* ptr)
{
    MemoryManager::GetSingleton().Deallocate(ptr, false);
}

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; }; // name inferred
class TESForm : public BaseFormComponent
{
    TESFileContainer SourceFiles;
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSStringPool { public: class Entry; };
class BSFixedStringCS { BSStringPool::Entry* pData; };
class BGSLocalizedString { BSFixedStringCS StringData; };
class TESFullName : public BaseFormComponent { BGSLocalizedString uiUnknown08; }; // meaning unknown

class BGSDialogueBranch;
class TESQuest;
class BGSKeyword;
class TESTopicInfo;
struct DIALOGUE_DATA
{
    unsigned char ucUnknown00; // meaning unknown
    unsigned char ucUnknown01; // meaning unknown
    unsigned short usSubtype; // name inferred
};

class TESTopic : public TESForm, public TESFullName
{
    class InfoTree;
    DIALOGUE_DATA m_Data;
    unsigned m_uiPriorityAndJournalIndex;
    BGSDialogueBranch* pOwnerBranch;
    TESQuest* pOwnerQuest;
    BGSKeyword* pSubtypeKeyword;
    TESTopicInfo** pTopicInfosA;
    InfoTree* pInfoTree;
    unsigned uiNumTopicInfos;
    unsigned uiTopicInfoAllocSize;

    void Compact(bool abForceReallocate);
};

// src: PC_PDB_2019 0x14061bf50
void TESTopic::Compact(bool abForceReallocate)
{
    const unsigned invalidIndex = ~0u;
    unsigned firstFree = invalidIndex;
    unsigned count = 0;
    for (unsigned i = 0; i < uiNumTopicInfos && firstFree == invalidIndex; ++i)
    {
        if (!pTopicInfosA[i])
            firstFree = i;
        else
            ++count;
    }
    if (firstFree != invalidIndex)
    {
        for (unsigned i = firstFree + 1; i < uiNumTopicInfos; ++i)
        {
            TESTopicInfo* info = pTopicInfosA[i];
            if (info)
            {
                pTopicInfosA[firstFree++] = info;
                ++count;
            }
        }
        uiNumTopicInfos = count;
        abForceReallocate |= count <= uiTopicInfoAllocSize / 2;
    }
    if (abForceReallocate && count < uiTopicInfoAllocSize)
    {
        uiTopicInfoAllocSize = count;
        TESTopicInfo** infos = 0;
        if (count)
        {
            infos = new TESTopicInfo*[count];
            for (unsigned i = 0; i < count; ++i)
                infos[i] = pTopicInfosA[i];
        }
        delete[] pTopicInfosA;
        pTopicInfosA = infos;
    }
}
