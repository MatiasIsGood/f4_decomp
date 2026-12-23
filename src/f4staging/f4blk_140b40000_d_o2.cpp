// src/f4staging/f4blk_140b40000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140b4dbc0
namespace f4m_140b4dbc0 {
namespace Scaleform
{
namespace GFx
{

class Value
{
public:
    class ObjectInterface
    {
    public:
        // Q14: declared nothrow so the value locals need no unwind state.
        bool GetElement(void* pdata, unsigned int idx, Value* pval) const throw();
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
        void ObjectRelease(Value* val, void* pobj) throw();
    };

    enum ValueType
    {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 0xA
    };

    union ValueUnion
    {
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    explicit Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }

    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == VT_DisplayObject; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool GetElement(unsigned int idx, Value* pval) const
    {
        return pObjectInterface->GetElement(mValue.pData, idx, pval);
    }

    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}

class FixedLengthMemoryManagementPol;

template <class T, unsigned int N, class Pol>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const T* c_str() const { return pString ? pString : reinterpret_cast<const T*>(DAT_142c4bb83); }

    int SPrintF(const char* apFormat, ...) throw();

    T acBuffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

int BSsprintf(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...) throw();

class BSGameDataSystemUtility
{
public:
    static BSGameDataSystemUtility& QInstance() throw();

    void* pVftable;
    bool bBootCheck;
    bool bIsActive;
    bool bNewGameData;
    int eGameDataStatus;
    char cGameDataDir[1055];
    unsigned int uiTotalModSpaceKB;
    unsigned int uiErrNeedSizeKB;
    const char** pcCacheDrivePartitionPrefixesA;
    unsigned int uiNumCacheDrivePartitions;
    unsigned int uiAppType;
    unsigned int uiAttributes;
    char cModsStagingDirectory[260];
};

class BSSystemFile
{
public:
    enum ErrorCode
    {
        kErrorNone = 0
    };

    static ErrorCode DeleteFileA(const char* apPath) throw();
};

struct Win32FindDataA
{
    unsigned int dwFileAttributes;
    unsigned int ftCreationTime[2];
    unsigned int ftLastAccessTime[2];
    unsigned int ftLastWriteTime[2];
    unsigned int nFileSizeHigh;
    unsigned int nFileSizeLow;
    unsigned int dwReserved0;
    unsigned int dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
};

// Q14: nothrow declarations, as the engine's; a caller then needs no unwind state.
struct BSSystemDir
{
    BSSystemDir(const char* apPath) throw();
    ~BSSystemDir() throw();
    BSSystemFile::ErrorCode NextEntry(bool& abIsComplete) throw();

    char DirPath_[260];
    void* Handle_;
    Win32FindDataA FindData_;
    bool bFirstFile;
    BSSystemFile::ErrorCode eLastError;
    unsigned __int64 uiEntryPos;
};

enum BSContainer_ForEachResult
{
    kStop = 0,
    kContinue = 1
};

extern const unsigned char DAT_142c4bb83[];
extern const char DAT_142c57a60[];
extern const char DAT_142d1f844[];
extern const char DAT_142d1f8b4[];
extern const char DAT_142d20044[];
extern unsigned __int64 DAT_14377e808;
extern Scaleform::GFx::Value DAT_145a67640;
extern const char* DAT_145a676d0;

// src: reasoned
struct CreationInfoCollector
{
    CreationInfoCollector(char* apstrTemp, bool* apwaitingOnInfo)
        : pstrTemp(apstrTemp), pwaitingOnInfo(apwaitingOnInfo) {}

    BSContainer_ForEachResult FUN_140b54f60(const char* apPath) throw();
    BSContainer_ForEachResult operator()(const char* apPath) { return FUN_140b54f60(apPath); }

    char* pstrTemp;
    bool* pwaitingOnInfo;
};

// src: reasoned
struct StaleModFileRemover
{
    BSContainer_ForEachResult operator()(const char* apPath)
    {
        const char* pext = strrchr(apPath, '.');
        if (pext && !_stricmp(pext, DAT_142d1f8b4))
            BSSystemFile::DeleteFileA(apPath);
        return kContinue;
    }

    bool bUnused;
};

template <class F>
__forceinline void ForEachFileInDir(const char* apPath, F&& arFunctor)
{
    BSContainer_ForEachResult eresult = kContinue;
    BSSystemDir kdir(apPath);
    if (kdir.eLastError == BSSystemFile::kErrorNone)
    {
        bool bisComplete = false;
        while (eresult == kContinue && !bisComplete && kdir.eLastError == BSSystemFile::kErrorNone)
        {
            if (kdir.NextEntry(bisComplete) == BSSystemFile::kErrorNone && !bisComplete &&
                (kdir.FindData_.dwFileAttributes & 0x2A0))
            {
                char acFullPath[260];
                BSsprintf(acFullPath, 0x104, DAT_142d20044, apPath, kdir.FindData_.cFileName);
                eresult = arFunctor(acFullPath);
            }
        }
    }
}

namespace CreationClub
{
// src: PC_PDB_2019 0x140b4dbc0
void RefreshDownloadedCreationsInfo()
{
    bool waitingOnInfo = false;
    // Q14: the scratch buffer is cleared from its second byte, as the code does.
    char strTemp[260];
    strTemp[0] = 0;
    memset(&strTemp[1], 0, sizeof(strTemp) - 1);

    BSStringT<char, 260, FixedLengthMemoryManagementPol> strPath;
    const char* pcreationsFolder = reinterpret_cast<const char*>(DAT_14377e808);
    strPath.SPrintF(DAT_142c57a60, BSGameDataSystemUtility::QInstance().cModsStagingDirectory, pcreationsFolder);

    ForEachFileInDir(strPath.c_str(), CreationInfoCollector(strTemp, &waitingOnInfo));

    // Q14: the stopper functor is value-initialised through an alias so that it keeps
    // a stack slot of its own, as the code does.
    StaleModFileRemover kRemover;
    StaleModFileRemover* apRemovers[1] = { &kRemover };
    *apRemovers[0] = StaleModFileRemover();
    const char* pckmFolder = DAT_145a676d0 ? DAT_145a676d0 : reinterpret_cast<const char*>(DAT_142c4bb83);
    ForEachFileInDir(pckmFolder, StaleModFileRemover());

    if (!waitingOnInfo)
    {
        Scaleform::GFx::Value entryArray;
        Scaleform::GFx::Value categoryObj;
        DAT_145a67640.GetElement(1, &categoryObj);
        categoryObj.SetMember(DAT_142d1f844, Scaleform::GFx::Value(true));
        categoryObj.SetUndefined();
    }
}
}
}   // namespace f4m_140b4dbc0
