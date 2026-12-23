// src/f4staging/f4blk_140330000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include <string.h>
#include <stdint.h>

// @f4 0x1403395d0
namespace f4m_1403395d0 {
struct TESFile;
struct TESForm;
struct BGSListForm;
struct BGSSoundDescriptorForm;

struct TESObjectCONT
{
    void* vftable;                    // 0x0
    unsigned char basePad[8];         // 0x8
    union
    {
        unsigned int iFormFlags;               // 0x10
        struct
        {
            unsigned int flagPad0 : 3;
            unsigned int bInitialized : 1;
            unsigned int flagPad1 : 28;
        };
    };
    unsigned char formPad[0x13C];     // 0x14
    BGSSoundDescriptorForm* pOpenSound;     // 0x150
    BGSSoundDescriptorForm* pCloseSound;    // 0x158
    BGSSoundDescriptorForm* pTakeAllSound;  // 0x160
    BGSListForm* pContainsOnlyList;         // 0x168
};

extern TESFile* FUN_140153690(TESObjectCONT* form, int fileIndex);
extern void FUN_1401549f0(unsigned int* formID, TESFile* file);
extern BGSSoundDescriptorForm* FUN_14082f6b0(unsigned int formID);
extern TESForm* FUN_140152c90(unsigned int formID);
extern void FUN_140153d70(TESObjectCONT* form, bool initialized);
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cfd00[];
extern __int64 FUN_142936c62(__int64 object, int vfOffset, __int64 fromType, __int64 toType, int isReference);

// src: PDB 1.10.155 - TESObjectCONT::InitItemImpl
void FUN_1403395d0(TESObjectCONT* self)
{
    unsigned char initByte = (unsigned char)(self->iFormFlags >> 3);
    if ((initByte & 1) == 0)
    {
        unsigned int tempint;

        tempint = (unsigned int)self->pOpenSound;
        if (tempint != 0)
        {
            TESFile* file = FUN_140153690(self, -1);
            FUN_1401549f0(&tempint, file);
            self->pOpenSound = FUN_14082f6b0(tempint);
        }

        tempint = (unsigned int)self->pCloseSound;
        if (tempint != 0)
        {
            TESFile* file = FUN_140153690(self, -1);
            FUN_1401549f0(&tempint, file);
            self->pCloseSound = FUN_14082f6b0(tempint);
        }

        tempint = (unsigned int)self->pTakeAllSound;
        if (tempint != 0)
        {
            TESFile* file = FUN_140153690(self, -1);
            FUN_1401549f0(&tempint, file);
            self->pTakeAllSound = FUN_14082f6b0(tempint);
        }

        tempint = (unsigned int)self->pContainsOnlyList;
        if (tempint != 0)
        {
            TESFile* file = FUN_140153690(self, -1);
            FUN_1401549f0(&tempint, file);
            TESForm* form = FUN_140152c90(tempint);
            self->pContainsOnlyList = (BGSListForm*)FUN_142936c62(
                (__int64)form, 0, (__int64)DAT_1436cb140, (__int64)DAT_1436cfd00, 0);
        }

        FUN_140153d70(self, true);
    }
}
}   // namespace f4m_1403395d0

// @f4 0x140339720
namespace f4m_140339720 {
struct TESForm {
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    TESForm* AsActor() { return formType == 0x41 ? this : 0; }
};

struct TargetData {
    uint8_t unk00[8];
    void* faction;
    uint8_t flags;
};

extern TESForm* DAT_1459d6fd0;
extern void* DAT_1459d6f60;

TargetData* FUN_14047fee0(void* target);
bool FUN_14047f770(void* target, TESForm* actor, bool first, bool second);
bool FUN_140d90410(TESForm* actor, void* faction, void* unknown, int count, int mode, uint32_t* result);

bool FUN_140339720(void* owner, void* target, TESForm* form, bool checkPlayerFaction)
{
    if (!form || !form->AsActor()) {
        return false;
    }
    TargetData* data = FUN_14047fee0(target);
    if (!data || !(data->flags & 1)) {
        return true;
    }
    TESForm* actor = form->AsActor();
    if (form != DAT_1459d6fd0 && FUN_14047f770(target, actor, true, true)) {
        return true;
    }
    uint32_t result = 0;
    if (data->faction && FUN_140d90410(actor, data->faction, 0, 1, 0, &result)) {
        return true;
    }
    if (checkPlayerFaction && FUN_140d90410(actor, DAT_1459d6f60, 0, 1, 0, &result)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140339720

// @f4 0x140339c60
namespace f4m_140339c60 {
class Actor;
class BGSLocalizedString;
class ExtraLock;
class PlayerCharacter;
class TESForm;
struct REFR_LOCK;
extern class ExtraLock *FUN_140480060(TESObjectREFR *self);
extern struct REFR_LOCK *FUN_14047fee0(TESObjectREFR const *self);
extern int FUN_1400b7d40(REFR_LOCK const *self, class TESObjectREFR *apOwner);
extern int FUN_1403fb4e0(TESObjectREFR const *self, bool abPlayableCount,
                         bool abEquippedCount);
extern bool FUN_140410140(TESObjectREFR *self);
extern class Actor *FUN_140eb5ce0(PlayerCharacter *self);
extern bool FUN_140eb7140(PlayerCharacter const *self,
                          class TESObjectREFR const *apRef);
extern class TESForm *FUN_14047eda0(TESObjectREFR const *self);
extern char const *FUN_14040b760(TESObjectREFR *self);
extern char const *FUN_1401599b0(class TESForm const *apObj);

extern bool FUN_1403fb1a0(TESObjectREFR const *self, unsigned int aId,
                          bool abSkipRefHandleCheck);
extern char const *FUN_1401b2e10(BGSLocalizedString const *self);
class BGSLocalizedString {
  const char *data;
};
class TESForm {
public:
  char record[20];
  unsigned formID;
};
class Key : public TESForm {
public:
  char properties[88];
  BGSLocalizedString fullName;
};
struct REFR_LOCK {
  unsigned char cBaseLevel;
  Key *pKey;
  unsigned char cFlags;
  bool IsLocked() const { return (cFlags & 1) != 0; }
};
class ExtraLock {
public:
  char extraData[24];
  REFR_LOCK *lock;
};
class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter *DAT_145aa4388;
extern const char *DAT_143730cd0, *DAT_14372f650, *DAT_14372fce0,
    *DAT_14372fb90, *DAT_14372f5c0, *DAT_143730148;
extern Setting *DAT_1436d2880[];
class DynamicMemoryManagementPol;
template <class T, int Max, class Policy> class BSStringT {
public:
  T *text;
  int SPrintF(const char *, ...);
  const char *c_str() const { return text ? text : ""; }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
class TESObjectCONT {
public:
  virtual bool GetActivateText(TESObjectREFR *, BSString &);
  char formState[0x141];
  struct {
    signed char cFlags;
  } Data;
};
// src: PC_PDB_2019 0x140339c60
bool TESObjectCONT::GetActivateText(TESObjectREFR *apItemActivated,
                                    BSString &arstrResultString) {
  REFR_LOCK *lock = FUN_140480060(apItemActivated)
                        ? FUN_140480060(apItemActivated)->lock
                        : FUN_14047fee0(apItemActivated);
  bool locked = lock && lock->IsLocked();
  int level = lock ? FUN_1400b7d40(lock, apItemActivated) : 9;
  bool empty = FUN_1403fb4e0(apItemActivated, false, false) == 0;
  bool crime = FUN_140410140(apItemActivated);
  bool command = FUN_140eb5ce0(DAT_145aa4388) &&
                 !FUN_140eb7140(DAT_145aa4388, apItemActivated) && !locked &&
                 !crime;
  TESForm *owner = FUN_14047eda0(apItemActivated);
  const char *ptargetString = FUN_14040b760(apItemActivated);
  char buffer[260] = {0};
  if (owner &&
      (static_cast<unsigned char>(static_cast<unsigned>(Data.cFlags) >> 2) &
       1)) {
    const char *ownerMarker = strstr(DAT_143730cd0, "[$OWNER]");
    const char *containerMarker = strstr(DAT_143730cd0, "[$CONTAINER]");
    size_t length = strlen(DAT_143730cd0);
    unsigned i = 0;
    for (const char *cursor = DAT_143730cd0;
         size_t(cursor - DAT_143730cd0) < length;) {
      if (cursor == ownerMarker) {
        const char *name = FUN_1401599b0(owner);
        strcpy_s(buffer + i, 260 - i, name);
        i += static_cast<unsigned>(strlen(name));
        cursor += 8;
      } else if (cursor == containerMarker) {
        const char *name = FUN_14040b760(apItemActivated);
        strcpy_s(buffer + i, 260 - i, name);
        i += static_cast<unsigned>(strlen(name));
        cursor += 12;
      } else
        buffer[i++] = *cursor++;
    }
    buffer[i] = '\0';
    ptargetString = buffer;
  }
  if (command)
    arstrResultString.SPrintF("%s\n%s", ptargetString, DAT_14372f650);
  else if (crime)
    arstrResultString.SPrintF("%s\n%s", ptargetString, DAT_14372fce0);
  else if (locked)
    arstrResultString.SPrintF("%s\n%s", ptargetString, DAT_14372fb90);
  else
    arstrResultString.SPrintF("%s\n%s", ptargetString, DAT_14372f5c0);
  if (empty)
    arstrResultString.SPrintF("%s\n%s", arstrResultString.c_str(),
                              DAT_143730148);
  else if (locked) {
    const char *description =
        lock->pKey && FUN_1403fb1a0(DAT_145aa4388, lock->pKey->formID, true)
            ? FUN_1401b2e10(&lock->pKey->fullName)
            : DAT_1436d2880[level]->uValue.str;
    arstrResultString.SPrintF("%s\n[%s]", arstrResultString.c_str(),
                              description);
  }
  return true;
}
}   // namespace f4m_140339c60

// @f4 0x140339ff0
namespace f4m_140339ff0 {
uint64_t FUN_1404108a0(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_140339ff0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(static_cast<uint8_t>(arg4) != 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
        if (!(value1 == 0)) {
            if (!(arg2 == 0)) {
                return FUN_1404108a0(arg2, value1, arg3, arg4);
            }
            return arg2;
        }
        return arg2;
    }
    return arg2;
}
}   // namespace f4m_140339ff0
