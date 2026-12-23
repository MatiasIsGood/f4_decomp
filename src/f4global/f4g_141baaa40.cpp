#include "f4_common.h"

// src: PC_PDB_2019 0x141baaa40

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class NiBinaryStream;
class NiStream;

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(unsigned __int64 uiSize, unsigned int uiAlignment, bool bZero);

protected:
    static void UpdateInitState(char* pStorage, unsigned int* puiState);
};

inline void* operator new[](size_t uiSize)
{
    return MemoryManager::GetInstance()->Allocate(uiSize, 0, false);
}

// A binary stream's virtual read, wrapped so the position advances by the bytes read.
class NiBinaryStream
{
public:
    unsigned __int64 Read(void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiRead = DoRead(pvBuffer, uiBytes);
        m_uiPosition += uiRead;
        return uiRead;
    }

private:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes);

    unsigned __int64 m_uiPosition;              // 0x08
};

class NiStream
{
public:
    uint8_t m_reserved[0x398];
    NiBinaryStream* m_pkIstr;                   // 0x398
};

class NiExtraData
{
public:
    virtual ~NiExtraData();

private:
    uint8_t m_reserved[0x10];
};

class BSPositionData : public NiExtraData
{
protected:
    void LoadData(NiStream& arStream, unsigned int auiSize);

private:
    unsigned short* pData;                      // 0x18
    unsigned short* pSkinningData;              // 0x20
    unsigned int uiSize;                        // 0x28
    unsigned int uiSkinningDataSize;            // 0x2C
    unsigned int uiUsers;                       // 0x30
};

void BSPositionData::LoadData(NiStream& arStream, unsigned int auiSize)
{
    uiSize = auiSize;
    if (auiSize == 0)
        return;

    pData = new unsigned short[auiSize];

    arStream.m_pkIstr->Read(pData, sizeof(unsigned short) * auiSize);
}
