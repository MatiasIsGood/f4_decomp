// src/f4staging/f4blk_140ce0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140cefc30
namespace f4m_140cefc30 {
struct SavefileMetadata
{
    char szFileName[260];                 // fixed path buffer (strcpy_s 0x104)
    uint32_t uiUnknown104;
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    uint32_t uiUnknown118;
    uint32_t uiUnknown11C;
    uint64_t uiUnknown120;
    void* pUnknown128;
    uint32_t uiUnknown130;
    uint32_t uiUnknown134;
    void* pUnknown138;
    uint32_t uiUnknown140;
    uint32_t uiUnknown144;
    void* pUnknown148;
    uint32_t uiUnknown150;
    uint32_t uiUnknown154;
    bool bUnknown158;
    bool bUnknown159;
    bool bUnknown15A;
    bool bModded;                         // guess: set from the file name
    bool bUnknown15C;

    SavefileMetadata()
        : uiUnknown110(0), uiUnknown118(0), uiUnknown11C(0), uiUnknown120(0), pUnknown128(0), uiUnknown130(0),
          pUnknown138(0), uiUnknown140(0), pUnknown148(0), uiUnknown150(0), bUnknown158(false),
          bUnknown159(false), bUnknown15A(false), bModded(false), bUnknown15C(false)
    {
        memset(szFileName, 0, sizeof(szFileName));
    }
    ~SavefileMetadata();
    void FillDataFromFileName(const char* apFileName);
};

class BGSSaveLoadManager
{
public:
    static bool IsSaveFileNameModded(char const* apSaveFileName);
};

// src: PC_PDB_2019 0x140cefc30
bool BGSSaveLoadManager::IsSaveFileNameModded(char const* apSaveFileName)
{
    if (apSaveFileName)
    {
        SavefileMetadata nameParser;
        nameParser.FillDataFromFileName(apSaveFileName);
        return nameParser.bModded;
    }
    return false;
}
}   // namespace f4m_140cefc30
