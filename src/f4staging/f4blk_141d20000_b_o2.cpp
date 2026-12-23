// src/f4staging/f4blk_141d20000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>

// @f4 0x141d2b380
namespace f4m_141d2b380 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static __forceinline MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignmentRequired);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSFixedString
{
    const char* m_data;
};

class NiObject : public NiRefObject {};

class NiExtraData : public NiObject
{
public:
    NiExtraData();

private:
    BSFixedString m_name;
};

class NiBinaryExtraData : public NiExtraData
{
public:
    __forceinline NiBinaryExtraData(unsigned int size, unsigned char* bytes)
    {
        m_size = size;
        m_data = bytes;
    }
    virtual ~NiBinaryExtraData();

    static __forceinline void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);

    unsigned char* m_data;
    unsigned int m_size;
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    bool AddExtraData(NiExtraData* extraData);
};

class BSTriShape : public NiObjectNET
{
public:
    unsigned char m_geometryState[0x154];
    unsigned short m_numVertices;
};

extern const BSFixedString DAT_1465422b8;

// Assigns the extra data's BSFixedString name.
extern "C" void FUN_141b966c0(NiExtraData* extraData, const BSFixedString& name);

namespace BSGraphics
{
namespace Utility
{
    bool CreateCustomizationRemapData(BSTriShape* source, BSTriShape* target, unsigned char* remapData);
    void AttachCustomizationRemapExtraData(BSTriShape* source, BSTriShape* target);
}
}

// src: PC_PDB_2019 0x141d2b380
void BSGraphics::Utility::AttachCustomizationRemapExtraData(BSTriShape* source, BSTriShape* target)
{
    const NiBinaryExtraData* existing = static_cast<const NiBinaryExtraData*>(target->GetExtraData(DAT_1465422b8));
    if (existing && existing->m_data)
        return;

    const unsigned int size = target->m_numVertices * 3 * sizeof(float);
    if (!size)
        return;

    unsigned char* remapData = static_cast<unsigned char*>(MemoryManager::GetSingleton().Allocate(size, 0, false));
    NiBinaryExtraData* extraData = new NiBinaryExtraData(size, remapData);
    FUN_141b966c0(extraData, DAT_1465422b8);
    CreateCustomizationRemapData(source, target, remapData);
    target->AddExtraData(extraData);
}
}   // namespace f4m_141d2b380

// @f4 0x141d2b4b0
namespace f4m_141d2b4b0 {
uint64_t FUN_141b97a10(uint64_t, uint64_t);

extern unsigned char DAT_1465422b8[];

uint64_t FUN_141d2b4b0(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_141b97a10(arg1, reinterpret_cast<uintptr_t>(DAT_1465422b8));
    if (!(callResult1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x18);
        return value2;
    }
    return callResult1;
}
}   // namespace f4m_141d2b4b0

// @f4 0x141d2b4e0
namespace f4m_141d2b4e0 {
struct NiExtraData141d2b4e0
{
    void* unk00; // +0x00
    void* unk08; // +0x08
    void* unk10; // +0x10
    void* unk18; // +0x18
    unsigned int unk20; // +0x20
};

extern uint8_t DAT_1465422c0;
extern "C" void* FUN_141b97a10(void* apTriShape, void* apName);

unsigned char* FUN_141d2b4e0(void* apSrcTriShape, unsigned int& auiNewBones)
{
    unsigned char* result = 0;
    NiExtraData141d2b4e0* pData = static_cast<NiExtraData141d2b4e0*>(FUN_141b97a10(apSrcTriShape, &DAT_1465422c0));
    if (pData)
    {
        unsigned long long count = (&pData->unk20)[0];
        unsigned char* pointer = static_cast<unsigned char*>((&pData->unk18)[0]);
        const unsigned long long& value = count;
        unsigned long long quotient = value / 0xd0;
        unsigned long long remainder = value % 0xd0;
        if (remainder != 0)
        {
            (&auiNewBones)[0] = 0;
        }
        else
        {
            (&auiNewBones)[0] = static_cast<unsigned int>(quotient);
            result = pointer;
        }
    }
    return result;
}
}   // namespace f4m_141d2b4e0
