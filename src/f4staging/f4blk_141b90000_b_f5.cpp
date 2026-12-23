// src/f4staging/f4blk_141b90000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <float.h>
#include <string.h>

// @f4 0x141b9b0a0
namespace f4m_141b9b0a0 {
// src: reasoned (Gamebryo NiBinaryStream: vftable slot 6 writes, +0x08 running position)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes);
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes);

    void Write(const void* pvBuffer, unsigned int uiBytes)
    {
        m_uiAbsoluteCurrentPos += DoWrite(pvBuffer, uiBytes);
    }

    unsigned __int64 m_uiAbsoluteCurrentPos;   // +0x08
};

class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// BSFixedString::QString (the shared header does not declare it)
const char* FUN_141b41fe0(const BSFixedString* pString);

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;   // +0x10
};

// NiObjectNET::ms_RTTI (no map name)
extern "C" const NiRTTI DAT_145c08f38;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 (NiStream layout)
class NiTLargeObjectArrayNiObject
{
public:
    virtual ~NiTLargeObjectArrayNiObject();

    NiPointer<NiObject>* m_pBase;   // +0x08
    unsigned int m_uiMaxSize;       // +0x10
    unsigned int m_uiSize;          // +0x14
    unsigned int m_uiESize;         // +0x18
    unsigned int m_uiGrowBy;        // +0x1c
};

// src: reasoned (export header strings; MaxFilePath lands at NiStream +0xcc)
struct BSStreamHeader
{
    unsigned int uiVersion;
    char acAuthor[64];
    char acProcessScript[64];
    char acExportScript[64];
    char acMaxFilePath[260];
};

class NiStream
{
public:
    virtual ~NiStream();

    BSStreamHeader m_BSStreamHeader;                      // +0x008
    unsigned char m_gapGroupsToObjects[0x358 - 0x1d0];    // m_kGroups .. m_kObjectSizes, not used here
    NiTLargeObjectArrayNiObject m_kTopObjects;            // +0x358
    unsigned char m_gapFixedStrings[0x20];                // m_kFixedStrings, not used here
    NiBinaryStream* m_pkIstr;                             // +0x398
    NiBinaryStream* m_pkOstr;                             // +0x3a0
};

// Gamebryo stream save templates (instantiations bound in the symbol map)
template <class T>
inline void NiBinaryStreamSave(NiBinaryStream& kBinStream, T* pValue, unsigned int uiNumValues)
{
    kBinStream.Write(pValue, uiNumValues * sizeof(T));
}

template <class T>
inline void NiStreamSaveBinary(NiStream& kStream, T* pValue, unsigned int uiNumValues)
{
    NiBinaryStreamSave(*kStream.m_pkOstr, pValue, uiNumValues);
}

template <class T>
inline void NiStreamSaveBinary(NiStream& kStream, T& value)
{
    NiBinaryStreamSave(*kStream.m_pkOstr, &value, 1);
}

const char* BSstristr(const char* pString, const char* pSubString);
int BSsprintf(char* pBuffer, unsigned __int64 uiBufferSize, const char* pFormat, ...);

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};

class BSGeometrySegmentFlagData
{
public:
    unsigned char ucData[56];
};

class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted
{
public:
    struct PerSegmentSharedData
    {
        unsigned int uiUserIndex;    // src: reasoned
        unsigned int uiBoneID;       // src: reasoned
        float fCutOffsets[8];        // src: reasoned (FLT_MAX ends the list)
    };

    void SaveBinary(NiStream& kStream);

    BSFixedString SSFFileName;                            // +0x08
    unsigned int uiNumSegments;                           // +0x10
    unsigned int uiTotalNumSegments;                      // +0x14
    unsigned int* pSegmentStarts;                         // +0x18
    PerSegmentSharedData* pPerSegmentSharedData;          // +0x20
    BSGeometrySegmentFlagData SegmentsEnabledData;        // +0x28
    bool bProcessedCutOffsets;                            // +0x60
};

// src: PC_PDB_2019 0x141b9b0a0
void BSGeometrySegmentSharedData::SaveBinary(NiStream& kStream)
{
    NiStreamSaveBinary(kStream, uiNumSegments);
    NiStreamSaveBinary(kStream, uiTotalNumSegments);
    NiStreamSaveBinary(kStream, pSegmentStarts, uiNumSegments);

    for (unsigned int i = 0; i < uiTotalNumSegments; ++i)
    {
        NiStreamSaveBinary(kStream, pPerSegmentSharedData[i].uiUserIndex);
        NiStreamSaveBinary(kStream, pPerSegmentSharedData[i].uiBoneID);

        unsigned int numValidCutOffsets = 0;
        for (unsigned int j = 0; j < 8; ++j)
        {
            if (pPerSegmentSharedData[i].fCutOffsets[j] == FLT_MAX)
                break;
            ++numValidCutOffsets;
        }
        NiStreamSaveBinary(kStream, numValidCutOffsets);
        for (unsigned int j = 0; j < numValidCutOffsets; ++j)
            NiStreamSaveBinary(kStream, pPerSegmentSharedData[i].fCutOffsets[j]);
    }

    const char* pPath = kStream.m_BSStreamHeader.acMaxFilePath;
    const char* pFileName = pPath ? BSstristr(pPath, "meshes\\") : NULL;
    if (!pFileName || !*pFileName)
    {
        if (kStream.m_kTopObjects.m_uiSize > 0)
        {
            NiObject* pkObject = kStream.m_kTopObjects.m_pBase[0].m_pObject;
            NiObjectNET* pkNET = NULL;
            if (pkObject)
            {
                for (const NiRTTI* pkRTTI = pkObject->GetRTTI(); pkRTTI; pkRTTI = pkRTTI->m_pkBaseRTTI)
                {
                    if (pkRTTI == &DAT_145c08f38)
                    {
                        pkNET = static_cast<NiObjectNET*>(pkObject);
                        break;
                    }
                }
            }
            pPath = pkNET ? FUN_141b41fe0(&pkNET->m_kName) : NULL;
            pFileName = pPath ? BSstristr(pPath, "meshes\\") : NULL;
        }
    }

    unsigned short nameLength;
    if (pFileName && *pFileName)
        nameLength = (unsigned short)strlen(pFileName);
    else
        nameLength = 0;
    NiStreamSaveBinary(kStream, nameLength);
    if (nameLength)
    {
        MemoryManager::AutoScrapBuffer buf(nameLength + 1, 8);
        char* pcName = (char*)buf.pPtr;
        BSsprintf(pcName, nameLength + 1, pFileName);
        pcName[nameLength - 3] = 's';
        pcName[nameLength - 2] = 's';
        pcName[nameLength - 1] = 'f';
        NiStreamSaveBinary(kStream, pcName, nameLength);
    }
}
}   // namespace f4m_141b9b0a0
