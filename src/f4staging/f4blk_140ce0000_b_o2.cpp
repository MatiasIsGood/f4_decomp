// src/f4staging/f4blk_140ce0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x140ceb030
namespace f4m_140ceb030 {
class TESObjectREFR;
class NiAVObject;
class BGSChangeFlags {
public:
  int iFlags;
  bool GetFlag(unsigned bit) const {
    return (static_cast<unsigned>(iFlags) >> bit) & 1;
  }
};
enum INITIAL_DATA_TYPE {
  NoData,
  ExteriorChar,
  ExteriorShort,
  Interior,
  Location,
  Created,
  Moved
};
enum ENUM_FORM_ID {};
class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual TESObjectREFR *AsReference();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual const char *GetFormEditorID() const;
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  void *pSourceFiles;
  unsigned uiFormFlags;
  unsigned uiFormID;
  unsigned short usInGameFormFlags;
  unsigned char cFormType;
  bool GetFormFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
  ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }
  unsigned GetFormID() const { return uiFormID; }
  static TESForm *GetFormByNumericID(unsigned aiSearchID);
  void SetInGameFormFlags(unsigned short ausFlags, bool abBool);
};

class TESObjectCELL : public TESForm {
public:
  char cellData[0x20];
  unsigned char cCellFlags;
  char cellState[0x87];
  TESForm *pWorldSpace;
  TESForm *GetWorldSpace() const { return cCellFlags & 1 ? 0 : pWorldSpace; }
};
class ExtraDataList;
struct LoadedRefData {
  char state[0x20];
  unsigned char flags;
  bool HasHavok() const { return flags & 1; }
};
class TESObjectREFR : public TESForm {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, void *);
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void Update3DPosition(bool abWarp);
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual void RefMethod92();
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual void RefMethod109();
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void Set3D(NiAVObject *apObject, bool abQueue3DTasks);
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual NiAVObject *Get3D() const;

  char referenceData[0xa0];
  NiPoint3 Angle;
  unsigned angleAlignment;
  NiPoint3 Location;
  unsigned locAlignment;
  TESForm *pBaseObject;
  void *renderState;
  LoadedRefData *pLoadedData;
  void *refState;
  ExtraDataList *pExtraList;
};
class BGSSaveGameBuffer {
public:
  void *vtable;
  unsigned char *pBuffer;
  unsigned uiBufferSize, uiPosition;
  void SaveDataEndian(const void *, unsigned, unsigned, unsigned);
  void EnsureCapacity(unsigned end) {
    if (end > uiBufferSize)
      ExpandBuffer(end);
  }

protected:
  void ExpandBuffer(unsigned);

public:
  template <class T> void SaveSimpleData(T value) {
    unsigned end = uiPosition + sizeof(T);
    EnsureCapacity(end);
    *reinterpret_cast<T *>(pBuffer + uiPosition) = value;
    uiPosition = end;
  }
  void SaveData(const unsigned char *data, unsigned count,
                unsigned metadata = 0) {
    if (count == 1)
      SaveSimpleData(*data);
    else
      SaveDataEndian(data, count, 1, metadata);
  }
  unsigned StartVariableSizedValue();
  void SaveVariableSizedValue(unsigned, unsigned);
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
  char fileData[8];
  unsigned char ucVersion;
};
class BGSSaveLoadFormIDMap {
public:
  unsigned AddFormID(unsigned);
  unsigned AddForm(const TESForm *form) { return AddFormID(form->GetFormID()); }
};
class BGSSaveLoadGame {
public:
  char saveState[0x30];
  BGSSaveLoadFormIDMap WorldspaceFormIDMap;
};
extern BGSSaveLoadGame *DAT_145a73360;
class BGSLoadGameSubBuffer {
public:
  void *pData;
  void SaveGame(BGSSaveGameBuffer *);
};
#pragma pack(push, 1)
class BGSNumericIDIndex {
public:
  unsigned char cData1, cData2, cData3;
  BGSNumericIDIndex() : cData1(0), cData2(0), cData3(0) {}
  void SetNumericID(unsigned);
};
template <class T> struct ExteriorCellData {
  unsigned short world;
  T x, y;
  unsigned detach;
};
struct RefLocationData {
  BGSNumericIDIndex location;
  NiPoint3 pos, angle;
};
struct CreatedRefData : RefLocationData {
  unsigned char flags;
  BGSNumericIDIndex base;
};
struct MovedRefData : RefLocationData {
  BGSNumericIDIndex original;
  short x, y;
};
#pragma pack(pop)
extern int FUN_1403b1040(TESObjectCELL const *);
extern int FUN_1403b1060(TESObjectCELL const *);
extern unsigned FUN_1403b32c0(TESObjectCELL *);
extern TESForm *FUN_140cebf80(TESObjectREFR *);
extern TESForm *FUN_14040bc80(TESObjectREFR const *);
extern bool FUN_1403f4da0(TESObjectREFR const *);
extern bool FUN_1403f4df0(TESObjectREFR const *);
extern int FUN_1400678c0(float);
extern bool FUN_1403f8980(TESObjectREFR *);
extern void SaveGameWarning(const char *, ...);
extern const char DAT_142d37840[];
extern BGSLoadGameSubBuffer const &FUN_140095d90(ExtraDataList const *);
extern void FUN_1403f05d0(TESObjectREFR *, BGSSaveFormBuffer *);
class BGSSaveLoadInitialData {
public:
  static INITIAL_DATA_TYPE GetInitialDataType(unsigned, ENUM_FORM_ID,
                                              BGSChangeFlags);
  static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer *, TESForm *,
                                           BGSChangeFlags);
};
// src: PC_PDB_2019 0x140ceb030
INITIAL_DATA_TYPE
BGSSaveLoadInitialData::SaveInitialData(BGSSaveFormBuffer *apSaveGameBuffer,
                                        TESForm *apForm,
                                        BGSChangeFlags aiChangeFlags) {
  INITIAL_DATA_TYPE eType = GetInitialDataType(
      apForm->GetFormID(), apForm->GetFormType(), aiChangeFlags);

  switch (eType) {
  case ExteriorChar: {
    TESObjectCELL *cell = static_cast<TESObjectCELL *>(apForm);
    ExteriorCellData<signed char> exteriorCellDataChar;
    exteriorCellDataChar.world =
        (unsigned short)DAT_145a73360->WorldspaceFormIDMap.AddForm(
            cell->GetWorldSpace());
    exteriorCellDataChar.x = (signed char)FUN_1403b1040(cell);
    exteriorCellDataChar.y = (signed char)FUN_1403b1060(cell);
    exteriorCellDataChar.detach = FUN_1403b32c0(cell);
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&exteriorCellDataChar),
        sizeof(exteriorCellDataChar));
    break;
  }
  case ExteriorShort: {
    TESObjectCELL *cell = static_cast<TESObjectCELL *>(apForm);
    ExteriorCellData<short> exteriorCellDataShort;
    exteriorCellDataShort.world =
        (unsigned short)DAT_145a73360->WorldspaceFormIDMap.AddForm(
            cell->GetWorldSpace());
    exteriorCellDataShort.x = (short)FUN_1403b1040(cell);
    exteriorCellDataShort.y = (short)FUN_1403b1060(cell);
    exteriorCellDataShort.detach = FUN_1403b32c0(cell);
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&exteriorCellDataShort),
        sizeof(exteriorCellDataShort));
    break;
  }
  case Interior: {
    TESObjectCELL *cell = static_cast<TESObjectCELL *>(apForm);
    unsigned interiorCellData = FUN_1403b32c0(cell);
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&interiorCellData),
        sizeof(interiorCellData));
    break;
  }
  case Location: {
    TESObjectREFR *ref = static_cast<TESObjectREFR *>(apForm);
    TESForm *location = FUN_140cebf80(ref);
    RefLocationData refLocationData;
    refLocationData.location.SetNumericID(location->uiFormID);
    refLocationData.pos = ref->Location;
    refLocationData.angle = ref->Angle;
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&refLocationData),
        sizeof(refLocationData));
    break;
  }
  case Created: {
    TESObjectREFR *ref = static_cast<TESObjectREFR *>(apForm);
    TESForm *location = FUN_140cebf80(ref);
    CreatedRefData createdRefData;
    createdRefData.location.SetNumericID(location->uiFormID);
    createdRefData.pos = ref->Location;
    createdRefData.angle = ref->Angle;
    createdRefData.base.SetNumericID(FUN_14040bc80(ref)->uiFormID);
    createdRefData.flags = 1;
    if (FUN_1403f4da0(ref)) {
      createdRefData.flags |= 2;
      if (FUN_1403f4df0(ref))
        createdRefData.flags |= 8;
    }
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&createdRefData),
        sizeof(createdRefData));
    break;
  }
  case Moved: {
    TESObjectREFR *ref = static_cast<TESObjectREFR *>(apForm);
    TESForm *location = FUN_140cebf80(ref);
    MovedRefData movedRefData;
    movedRefData.location.SetNumericID(location->uiFormID);
    movedRefData.pos = ref->Location;
    movedRefData.angle = ref->Angle;
    NiPoint3 editorLoc, editorAngle;
    TESForm *peditorLocationForm = 0;
    if (ref->GetEditorLocation(editorLoc, editorAngle, peditorLocationForm,
                               0)) {
      movedRefData.original.SetNumericID(peditorLocationForm->uiFormID);
      movedRefData.x = (short)FUN_1400678c0(editorLoc.x);
      movedRefData.y = (short)FUN_1400678c0(editorLoc.y);
    } else {
      movedRefData.x = 0;
      movedRefData.y = 0;
      TESForm *baseObject = ref->pBaseObject;
      unsigned refID = ref->GetFormID();
      unsigned baseID = baseObject->GetFormID();
      SaveGameWarning(DAT_142d37840, ref->GetFormEditorID(), refID,
                      baseObject->GetFormEditorID(), baseID,
                      FUN_1403f8980(ref) ? "true" : "false");
    }
    apSaveGameBuffer->SaveData(
        reinterpret_cast<const unsigned char *>(&movedRefData),
        sizeof(movedRefData));
    break;
  }
  }
  TESObjectREFR *ref = apForm->AsReference();
  if (ref && aiChangeFlags.GetFlag(2)) {
    BGSLoadGameSubBuffer savedHavokData = FUN_140095d90(ref->pExtraList);
    if ((ref->Get3D() &&
         (ref->pLoadedData ? ref->pLoadedData->HasHavok() : false)) ||
        !savedHavokData.pData) {
      unsigned char ucversion = apSaveGameBuffer->ucVersion;
      apSaveGameBuffer->SaveData(&ucversion, 1);
      unsigned pos = apSaveGameBuffer->StartVariableSizedValue();
      unsigned start = apSaveGameBuffer->uiPosition;
      FUN_1403f05d0(ref, apSaveGameBuffer);
      apSaveGameBuffer->SaveVariableSizedValue(
          apSaveGameBuffer->uiPosition - start, pos);
    } else
      savedHavokData.SaveGame(apSaveGameBuffer);
  }
  return eType;
}
}   // namespace f4m_140ceb030

// @f4 0x140cebf80
namespace f4m_140cebf80 {
// src: reasoned (field offset only)
class TESForm {
public:
    bool GetFlag13() const { return (formFlags >> 13) & 1; }  // src: reasoned

    char pad[0x10];
    uint32_t formFlags;
};

class TESWorldSpace : public TESForm {
};

class TESObjectCELL : public TESForm {
};

// src: PC_PDB_2019 0x140cebf80
class TESObjectREFR {
public:
    TESWorldSpace* GetWorldspace();

    char pad[0xb8];
    TESObjectCELL* pParentCell;
};

namespace {

// src: PC_PDB_2019 0x140cebf80
TESForm* GetSaveLocationFormForRef(TESObjectREFR* apRef)
{
    if (apRef) {
        TESWorldSpace* worldSpace = apRef->GetWorldspace();
        TESObjectCELL* cell = apRef->pParentCell;
        if (worldSpace) {
            if (!cell)
                return worldSpace;
            if (!cell->GetFlag13())
                return worldSpace;
        }
        return cell;
    }
    return NULL;
}

}
}   // namespace f4m_140cebf80

// @f4 0x140cebff0
namespace f4m_140cebff0 {
struct Resource;
struct ResourceCache;

struct ResourceManager
{
    ResourceCache* Cache()
    {
        return reinterpret_cast<ResourceCache*>(reinterpret_cast<char*>(this) + 0x200);
    }
};

struct RequestPriority
{
    uint32_t value;
};

extern ResourceManager* DAT_1438ccfd8;

void FUN_140006840(ResourceCache* cache, Resource* resource, uint32_t priority);

bool FUN_140cebff0(const RequestPriority& priority, Resource* const& reference)
{
    Resource* resource = reference;
    if (resource)
        FUN_140006840(DAT_1438ccfd8->Cache(), resource, priority.value);
    return false;
}
}   // namespace f4m_140cebff0
