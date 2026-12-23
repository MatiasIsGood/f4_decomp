#include "f4_common.h"

extern char DAT_1438cc980[];  // cbuffer
extern unsigned int DAT_1438cce00;  // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

inline void operator delete[](void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

class BSFixedString
{
public:
    ~BSFixedString();

private:
    const char* data;
};

namespace BSScript
{
class BoundScript
{
public:
    enum DiffType { kUnchanged = 1 };  // enumerator name guessed; 1 is the constructed value

    class SimpleValue
    {
    public:
        ~SimpleValue() { DestructValue(); }

    private:
        void DestructValue();
        unsigned int eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];  // pdb field (16 bytes): string, or element count and array pointer.
    };
};
}

// Struct member name inferred from its key and value.
struct StructMember
{
    BSFixedString name;
    BSScript::BoundScript::SimpleValue value;
};

// src: PC_PDB_2019 0x1426fe570
void BSScript::BoundScript::SimpleValue::DestructValue()
{
    // Type numbers as stored; their meanings (2 string, 7 struct, 11-17 arrays) are inferred from the element types.
    if (eType == 2)
    {
        reinterpret_cast<BSFixedString*>(&data[0])->~BSFixedString();
    }
    else if (eType == 7)
    {
        unsigned int uiCount = static_cast<unsigned int>(data[0]);
        StructMember* pMembers = reinterpret_cast<StructMember*>(data[1]);
        for (unsigned int i = 0; i < uiCount; ++i)
            pMembers[i].~StructMember();
        delete[] pMembers;
    }
    else if (eType >= 11 && eType <= 17)
    {
        if (eType == 11)
            delete[] reinterpret_cast<__int64*>(data[1]);
        else if (eType == 17)
            delete[] reinterpret_cast<SimpleValue*>(data[1]);
        else if (eType == 12)
            delete[] reinterpret_cast<BSFixedString*>(data[1]);
        else
            delete[] reinterpret_cast<__int64*>(data[1]);
    }
    data[1] = 0;
    data[0] = 0;
}
