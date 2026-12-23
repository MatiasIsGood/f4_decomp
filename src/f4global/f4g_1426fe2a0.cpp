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

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

inline void* operator new[](size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

class BSFixedString
{
public:
    BSFixedString();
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
        SimpleValue()
        {
            eType = 0;
            eDiffType = kUnchanged;
            data[1] = 0;
            data[0] = 0;
        }
        ~SimpleValue() { DestructValue(); }

    private:
        void ConstructArray(unsigned int auiSize);
        void DestructValue();
        unsigned int eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];  // pdb field (16 bytes): string, or element count and array pointer.
    };
};
}

// src: PC_PDB_2019 0x1426fe2a0
void BSScript::BoundScript::SimpleValue::ConstructArray(unsigned int auiSize)
{
    data[0] = auiSize;
    if (auiSize)
    {
        // Type codes read as the Papyrus array types (guess from the element types built).
        if (eType == 11)  // object array: 8-byte handles, zeroed
        {
            __int64* pArray = new __int64[auiSize];
            memset(pArray, 0, auiSize * sizeof(__int64));
            data[1] = reinterpret_cast<__int64>(pArray);
        }
        else if (eType == 17)  // struct array
        {
            data[1] = reinterpret_cast<__int64>(new SimpleValue[auiSize]);
        }
        else if (eType == 12)  // string array
        {
            data[1] = reinterpret_cast<__int64>(new BSFixedString[auiSize]);
        }
        else  // int, float, bool and other 8-byte values
        {
            __int64* pArray = new __int64[auiSize];
            memset(pArray, 0, auiSize * sizeof(__int64));
            data[1] = reinterpret_cast<__int64>(pArray);
        }
    }
    else
    {
        data[1] = 0;
    }
}
