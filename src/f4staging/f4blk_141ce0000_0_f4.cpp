// src/f4staging/f4blk_141ce0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x141ce0980
namespace f4m_141ce0980 {
class NiAVObject;
class NiObjectGroup;
class NiSearchPath;
class NiBinaryStream;
class NiObjectNET;

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject
{
protected:
    NiObject();
};

template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    NiTArray(uint16_t ausInitialSize = 0, uint16_t ausGrowBy = 1)
    {
        m_usMaxSize = ausInitialSize;
        m_usSize = 0;
        m_usESize = 0;
        m_usGrowBy = ausGrowBy;
        m_pBase = 0;
    }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T>
{
public:
    virtual ~NiTPrimitiveArray();

    NiTPrimitiveArray(uint16_t ausInitialSize = 0, uint16_t ausGrowBy = 1)
        : NiTArray<T>(ausInitialSize, ausGrowBy)
    {
    }
};

class BSNodeReferences : public NiObject
{
public:
    virtual ~BSNodeReferences();

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

    BSNodeReferences() : RefNodeA(0, 1) {}

    NiTPrimitiveArray<NiAVObject*> RefNodeA;
};

struct BSStreamHeader
{
    unsigned int uiVersion;
    char pAuthor[64];
    char pProcessScript[64];
    char pExportScript[64];
    char pMaxFilePath[260];
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    uint32_t capacity;
    union
    {
        T* pData;
        T local[N];
    };
    uint32_t size;
};

template <class T>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    uint32_t m_uiGrowBy;
};

template <class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
    uint32_t m_uiCount;
};

class NiStream
{
public:
    virtual ~NiStream();
    void InsertObject(NiObject* apkObject);

protected:
    virtual bool SaveStream();

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeArray<NiPointer<NiObject> > m_kObjects;
    NiTLargeArray<unsigned int> m_kObjectSizes;
    NiTLargeArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned int m_uiLinkIndex;
    unsigned int m_uiLinkBlockIndex;
    NiTMapBase<const NiObject*, unsigned int> m_kRegisterMap;
    unsigned short m_usNiAVObjectFlags;
    unsigned short m_usNiTimeControllerFlags;
    unsigned short m_usNiPropertyFlags;
    unsigned short StreamFlags;
    unsigned int m_uiLoad;
    unsigned int m_uiLink;
    unsigned int m_uiPostLink;
    char m_acLastLoadedRTTI[260];
    unsigned int m_uiLastError;
    char m_acLastErrorMessage[260];
    char m_acFilePath[260];
};

class BSStream : public NiStream
{
protected:
    virtual bool SaveStream();

    void* pObjectRefMap;
    NiPointer<BSNodeReferences> spNodeReferences;
};

// src: PC_PDB_2019 0x141ce0980
bool BSStream::SaveStream()
{
    if (pObjectRefMap)
    {
        spNodeReferences = new BSNodeReferences();
        InsertObject(spNodeReferences);
    }

    bool bResult = NiStream::SaveStream();
    if (spNodeReferences)
    {
        spNodeReferences = 0;
    }
    return bResult;
}
}   // namespace f4m_141ce0980
