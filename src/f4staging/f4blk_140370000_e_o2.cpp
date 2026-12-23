// src/f4staging/f4blk_140370000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14037eb00
namespace f4m_14037eb00 {
class DispatchInterface14037eb00_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_14037eb00(uint64_t arg1)
{
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14037eb00_13*>(arg1)->Invoke();
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value2;
    return callResult1;
}
}   // namespace f4m_14037eb00

// @f4 0x14037eff0
namespace f4m_14037eff0 {
// Forward declarations
struct TESFile;
struct BGSLocation;

enum ENUM_FORM_ID : __int32
{
    LCTN_ID = 0x6B
};

// Minimal TESFile - only what this function needs
struct TESFile
{
    char _pad[0x2A8];
    unsigned int m_currentform_iFormID; // FORM::iFormID at offset 0x2A8
};

// Minimal BGSLocation - only what this function needs
struct BGSLocation
{
    char _pad[0x14];
    unsigned int iFormID;          // offset 0x14 (from TESForm) // src: PDB 1.10.155
    char _pad2[0xF4];
    unsigned int uiFileOffset;     // offset 0x10C // src: PDB 1.10.155
};

// Callee declarations // src: PDB 1.10.155
bool __fastcall FUN_140131f50(TESFile *apFile);           // TESFile::GetMaster
void __fastcall FUN_140131330(TESFile *apFile, unsigned int uiOffset); // TESFile::SetOffset
ENUM_FORM_ID __fastcall FUN_1401312a0(TESFile *apFile);  // TESFile::GetTESForm

// BGSLocation::FindInFileFast // src: PDB 1.10.155
unsigned __int8 __fastcall FUN_14037eff0(BGSLocation *thisPtr, TESFile *apFile)
{
    unsigned __int8 result = 0;
    if (apFile != nullptr
        && FUN_140131f50(apFile)
        && (thisPtr->uiFileOffset != 0)
        && (FUN_140131330(apFile, thisPtr->uiFileOffset), FUN_1401312a0(apFile) == LCTN_ID)
        && (apFile->m_currentform_iFormID == thisPtr->iFormID))
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_14037eff0
