#include "f4_common.h"

// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)
#include <pshpack1.h>

enum ENUM_FORM_ID;
class TESForm;

class BGSChangeFlags
{
public:
    uint32_t value;
};

class BGSNumericIDIndex
{
public:
    void SetNumericID(unsigned int id);
};

class BGSSaveLoadFormInfo
{
public:
    void SetFormType(ENUM_FORM_ID type);
};

class BGSSaveLoadFormHeader
{
public:
    BGSNumericIDIndex NumericIDIndex;
    uint8_t unknown001[2];
    BGSChangeFlags ChangeFlags;
    BGSSaveLoadFormInfo FormInfo;
    uint8_t Version;
};

class BGSSaveGameBuffer
{
public:
    uint8_t unknown000[0x18];
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveLoadFormHeader Header;
    uint8_t unknown021[7];
    TESForm* pForm;
};

#include <poppack.h>

void FUN_140d09510(BGSSaveFormBuffer* object, unsigned int formID, BGSChangeFlags changeFlags, ENUM_FORM_ID formType, uint8_t version)
{
    object->Header.NumericIDIndex.SetNumericID(formID);
    object->Header.ChangeFlags = changeFlags;
    object->Header.FormInfo.SetFormType(formType);
    object->Header.Version = version;
}
