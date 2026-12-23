// src/f4staging/f4blk_140190000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140197ac0
namespace f4m_140197ac0 {
// The name half of an extra-data key: eight bytes, one pointer to the interned string. This
// unit builds one in storage it owns and releases it again, so both ends are explicit calls.
class BSFixedString
{
public:
    BSFixedString(const char* name);
    BSFixedString(const BSFixedString& copy);
    ~BSFixedString();

private:
    const char* m_str;
};

// The record the caller names the entry with: the form's own identity, and one bit per part of
// it the search should honour.
struct FormRecord
{
    uint32_t formId;
    uint32_t fileId;
    unsigned char formIdGiven : 1;
    unsigned char fileIdGiven : 1;
    unsigned char nameGiven : 1;
    unsigned char ownerGiven : 1;
    unsigned char countGiven : 1;
    unsigned char kindGiven : 1;
};

// What the extra-data searches take: that identity with the interned name built in the inline
// storage at +0x10, which the searches read through the pointer they are handed.
class ExtraKey
{
public:
    uint32_t formId;
    uint32_t fileId;
    unsigned char formIdGiven : 1;
    unsigned char fileIdGiven : 1;
    unsigned char nameGiven : 1;
    unsigned char ownerGiven : 1;
    unsigned char countGiven : 1;
    unsigned char kindGiven : 1;
    uint64_t name;
};

class ExtraDataList
{
public:
    char unknown00[0x8];
};

// The owner being searched; its extra-data list sits at +0x100.
class Owner
{
public:
    char unknown00[0x100];
    ExtraDataList extraDataList;
};

// The other half of the key: whatever the caller's record belongs to.
class OwnerKey
{
public:
    char unknown00[0xc];
    uint32_t kindFlags;
};

extern bool FUN_140198420(ExtraDataList* extraDataList, OwnerKey* key, uint32_t count, ExtraKey* search);
extern bool FUN_140197420(Owner* owner, uint32_t index, bool first);
extern void FUN_14000e330(Owner* owner, OwnerKey* key, ExtraKey* search, bool notify);

// FUN_140197ac0  // src: unknown
int FUN_140197ac0(Owner* owner, const char* name, OwnerKey* key, uint32_t count, const FormRecord* record)
{
    uint64_t nameStorage;
    ExtraKey entry;
    ExtraKey* search = &entry;

    BSFixedString* interned = new (&nameStorage) BSFixedString(name);

    search->formId = record->formId;
    search->fileId = record->fileId;
    search->formIdGiven = record->formIdGiven;
    search->fileIdGiven = record->fileIdGiven;
    search->nameGiven = record->nameGiven;
    search->ownerGiven = record->ownerGiven;
    search->countGiven = record->countGiven;
    search->kindGiven = record->kindGiven;

    new (&search->name) BSFixedString(*interned);
    ((BSFixedString*)&nameStorage)->~BSFixedString();

    uint32_t index = count != 0 ? count - 1 : 0;
    int result = 6;
    if (!FUN_140198420(&owner->extraDataList, key, count, search)) {
        while (FUN_140197420(owner, index, true)) {
            if (!FUN_140198420(&owner->extraDataList, key, count, search)) {
                continue;
            }
            goto found;
        }

        FUN_14000e330(owner, key, search, false);
        result = (key->kindFlags & 0x70000000) != 0x30000000;
    }

found:
    ((BSFixedString*)&search->name)->~BSFixedString();
    return result;
}
}   // namespace f4m_140197ac0
