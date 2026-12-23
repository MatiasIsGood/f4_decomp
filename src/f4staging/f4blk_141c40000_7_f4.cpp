// src/f4staging/f4blk_141c40000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x141c475f0
namespace f4m_141c475f0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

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
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// Inferred name for the thread's allocation context guard.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
private:
    uint32_t previous;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
private:
    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject
{
protected:
    NiObject();
};

class NiFloatKey;

class NiAnimationKey
{
public:
    enum KeyType { NOINTERP };
};

class NiUVData : public NiObject
{
public:
    static NiObject* CreateObject();
protected:
    NiUVData();
    unsigned int m_uiNumUOffsetKeys;
    NiFloatKey* m_pkUOffsetKeys;
    NiAnimationKey::KeyType m_eUOffsetType;
    unsigned int m_uiNumVOffsetKeys;
    NiFloatKey* m_pkVOffsetKeys;
    NiAnimationKey::KeyType m_eVOffsetType;
    unsigned int m_uiNumUTilingKeys;
    NiFloatKey* m_pkUTilingKeys;
    NiAnimationKey::KeyType m_eUTilingType;
    unsigned int m_uiNumVTilingKeys;
    NiFloatKey* m_pkVTilingKeys;
    NiAnimationKey::KeyType m_eVTilingType;
    float m_fLastUOffset;
    float m_fLastVOffset;
    float m_fLastUTiling;
    float m_fLastVTiling;
    unsigned char m_ucUOffsetSize;
    unsigned char m_ucVOffsetSize;
    unsigned char m_ucUTilingSize;
    unsigned char m_ucVTilingSize;
};

inline NiUVData::NiUVData()
{
    m_uiNumUOffsetKeys = 0;
    m_pkUOffsetKeys = 0;
    m_eUOffsetType = NiAnimationKey::NOINTERP;
    m_uiNumVOffsetKeys = 0;
    m_pkVOffsetKeys = 0;
    m_eVOffsetType = NiAnimationKey::NOINTERP;
    m_uiNumUTilingKeys = 0;
    m_pkUTilingKeys = 0;
    m_eUTilingType = NiAnimationKey::NOINTERP;
    m_uiNumVTilingKeys = 0;
    m_pkVTilingKeys = 0;
    m_eVTilingType = NiAnimationKey::NOINTERP;
    m_fLastUOffset = 0.0f;
    m_fLastVOffset = 0.0f;
    m_fLastUTiling = 1.0f;
    m_fLastVTiling = 1.0f;
    m_ucUOffsetSize = 0;
    m_ucVOffsetSize = 0;
    m_ucUTilingSize = 0;
    m_ucVTilingSize = 0;
}

// src: PC_PDB_2019 0x141c475f0
NiObject* NiUVData::CreateObject()
{
    MemoryContextScope context(0x74);
    return new NiUVData;
}
}   // namespace f4m_141c475f0
