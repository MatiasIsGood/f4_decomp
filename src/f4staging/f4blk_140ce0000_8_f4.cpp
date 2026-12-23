// src/f4staging/f4blk_140ce0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSFixedString.h"
#include "Actor.h"
#include <string.h>

// @f4 0x140ce84e0
namespace f4m_140ce84e0 {
class NiNode;
class NiRTTI;
class TESObjectCELL;
class BGSInventoryList;
class ExtraDataList;
struct LOADED_REF_DATA;

// src: PC_PDB_2019 (BSFixedString: a pooled string handle); the constructor and destructor are out of line
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;
};

// src: PC_PDB_2019 (NiObject: GetRTTI and the IsNode pair follow the NiRefObject slots)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_name;   // 0x10
};

class NiAVObject : public NiObjectNET
{
};

// src: PC_PDB_2019 (NiNode: the child array NiTObjectArray<NiPointer<NiAVObject> > at 0x120)
class NiNode : public NiAVObject
{
public:
    unsigned int GetEffectiveSize() const { return m_usESize; }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    char cPad018[0x108];
    void* m_kChildren_vtbl;     // 0x120
    NiAVObject** m_pBase;       // 0x128
    unsigned short m_usMaxSize; // 0x130
    unsigned short m_usSize;    // 0x132
    unsigned short m_usESize;   // 0x134
    unsigned short m_usGrowBy;  // 0x136
};

// src: PC_PDB_2019 (NiPoint3A / OBJ_REFR)
class __declspec(align(16)) NiPoint3A
{
public:
    float x, y, z, w;
};

struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;                     // 0x00
    NiPoint3A Location;                  // 0x10
    class TESBoundObject* pObjectReference;   // 0x20
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 vtable bases of TESObjectREFR
class BSHandleRefObject : public NiRefObject {};
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

// src: PC_PDB_2019 inheritance and vtable size, with unresolved slots retained
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual bool IsDismembermentExempt() const; // src: reasoned from the dismemberment exclusion
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460), reasoned name
    virtual void UnresolvedSlot141();
    virtual void UnresolvedSlot142();
    virtual void UnresolvedSlot143();
    virtual void UnresolvedSlot144();
    virtual void UnresolvedSlot145();
    virtual void UnresolvedSlot146();
    virtual void UnresolvedSlot147();
    virtual void UnresolvedSlot148();
    virtual void UnresolvedSlot149();
    virtual void UnresolvedSlot150();
    virtual void UnresolvedSlot151();
    virtual void UnresolvedSlot152();
    virtual void UnresolvedSlot153();
    virtual void UnresolvedSlot154();
    virtual void UnresolvedSlot155();
    virtual void UnresolvedSlot156();
    virtual void UnresolvedSlot157();
    virtual void UnresolvedSlot158();
    virtual void UnresolvedSlot159();
    virtual void UnresolvedSlot160();
    virtual void UnresolvedSlot161();
    virtual void UnresolvedSlot162();
    virtual void UnresolvedSlot163();
    virtual void UnresolvedSlot164();
    virtual void UnresolvedSlot165();
    virtual void UnresolvedSlot166();
    virtual void UnresolvedSlot167();
    virtual void UnresolvedSlot168();
    virtual void UnresolvedSlot169();
    virtual void UnresolvedSlot170();
    virtual void UnresolvedSlot171();
    virtual void UnresolvedSlot172();
    virtual void UnresolvedSlot173();
    virtual void UnresolvedSlot174();
    virtual void UnresolvedSlot175();
    virtual void UnresolvedSlot176();
    virtual void UnresolvedSlot177();
    virtual void UnresolvedSlot178();
    virtual void UnresolvedSlot179();
    virtual void UnresolvedSlot180();
    virtual void UnresolvedSlot181();
    virtual void UnresolvedSlot182();
    virtual void UnresolvedSlot183();
    virtual void UnresolvedSlot184();
    virtual void UnresolvedSlot185();
    virtual void UnresolvedSlot186();
    virtual void UnresolvedSlot187();
    virtual void UnresolvedSlot188();
    virtual void UnresolvedSlot189();
    virtual void UnresolvedSlot190();
    virtual void UnresolvedSlot191();
    virtual bool IsDead(bool countEssentialDown) const; // src: PC_PDB_2019 0x14040f520
    virtual void UnresolvedSlot193();
    virtual void UnresolvedSlot194();
    virtual void UnresolvedSlot195();
    virtual void UnresolvedSlot196();
    virtual void UnresolvedSlot197();

public:
    TESObjectCELL* pParentCell;                   // 0xb8
    OBJ_REFR data;                                // 0xc0
    LOADED_REF_DATA* pLoadedData;                 // 0xf0
    BGSInventoryList* pInventoryList;             // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;   // 0x100
    unsigned short usRefScale;                    // 0x108
    unsigned char eModelState;                    // 0x10a
    bool bPredestroyed;                           // 0x10b
};


class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize);
    bool LoadFormID(unsigned int& arFormID);
    void FUN_140d06d40(BSFixedString& arString);   // BGSLoadGameBuffer::LoadString (no map name)
};

TESForm* FUN_140152c90(unsigned int auiFormID);   // TESForm::GetFormByNumericID
int GetObjectCountInSceneGraph(NiAVObject* apObject, bool abIgnoreDecal, bool abIgnoreSkinnedDecal);
NiAVObject* GetObjectByIndexInSceneGraph(NiAVObject* apObject, int aiIndex, bool abIgnoreDecal, bool abIgnoreSkinnedDecal);

// src: PC_PDB_2019 0x140ce84e0
bool BSLoadGameAVObject(BGSLoadGameBuffer* apLoadGameBuffer, NiAVObject*& aprObject, bool aIgnoreDecal, bool aIgnoreSkinnedDecal)
{
    bool valid;
    apLoadGameBuffer->LoadDataEndian(&valid, 1, 1);
    if (valid)
    {
        unsigned int uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        TESObjectREFR* pRef = dynamic_cast<TESObjectREFR*>(FUN_140152c90(uiFormID));
        BSFixedString childName;
        apLoadGameBuffer->FUN_140d06d40(childName);
        int itemCount = 0;
        apLoadGameBuffer->LoadDataEndian(&itemCount, 4, 4);
        int index = 0;
        apLoadGameBuffer->LoadDataEndian(&index, 4, 4);

        if (pRef)
        {
            NiAVObject* p3D = pRef->Get3D();
            if (p3D)
            {
                if (index < 0)
                {
                    aprObject = p3D;
                }
                else
                {
                    // Find the one child of the root with the saved name, then the saved object under it.
                    bool bUnique = true;
                    NiAVObject* pFound = 0;
                    NiNode* pNode = p3D->IsNode();
                    if (pNode)
                    {
                        for (unsigned int i = 0; i < pNode->GetEffectiveSize(); ++i)
                        {
                            NiAVObject* pChild = pNode->GetAt(i);
                            if (pChild && pChild->m_name == childName)
                            {
                                if (pFound)
                                    bUnique = false;
                                pFound = pChild;
                            }
                        }
                    }
                    if (!bUnique)
                        aprObject = 0;
                    else if (pFound)
                    {
                        if (GetObjectCountInSceneGraph(pFound, aIgnoreDecal, aIgnoreSkinnedDecal) == itemCount)
                            aprObject = GetObjectByIndexInSceneGraph(pFound, index, aIgnoreDecal, aIgnoreSkinnedDecal);
                        else
                            aprObject = 0;
                    }
                }
            }
            else
            {
                aprObject = 0;
            }
        }
        else
        {
            aprObject = 0;
        }
    }
    else
    {
        aprObject = 0;
    }
    return aprObject == 0;
}
}   // namespace f4m_140ce84e0

// @f4 0x140ce86b0
namespace f4m_140ce86b0 {
class BGSSaveGameBuffer;
extern void FUN_140d0a110(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void FUN_140d09aa0(BGSSaveGameBuffer *self, const TESForm *apForm,
                          unsigned int aiUnusuedMetaDataArg);
extern void FUN_140d09eb0(BGSSaveGameBuffer *self, const void *apData,
                          unsigned auiSize, unsigned auiElementSize,
                          unsigned aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *Buffer;
  unsigned iBufferSize, iBufferPosition;
  template <class T>
  void Save(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes != sizeof(T)) {
      FUN_140d09eb0(this, source, bytes, sizeof(T), flags);
      return;
    }
    T value = *source;
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      FUN_140d0a110(this, end);
    *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
    iBufferPosition = end;
  }
};
class NiNode;
class NiAVObject {
public:
  char objectHeader[0x10];
  BSFixedString m_kName;
  char objectData[0x10];
  NiNode *m_pkParent;
};
class NiNode : public NiAVObject {
public:
  char nodeData[0x128 - 0x30];
  NiAVObject **children;
  unsigned short capacity;
  unsigned short used;
};
class TESObjectREFR : public TESForm {
  struct SceneMethods {
    void *referenceMethods[140];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
  };

public:
  NiAVObject *Get3D() const {
    return (*reinterpret_cast<SceneMethods *const *>(this))->Get3D(this);
  }
  bool IsDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }
};
extern TESObjectREFR *FUN_140408580(NiAVObject *);
extern bool FUN_1403f4d70(const TESObjectREFR *);
extern int FUN_1401cf010(NiAVObject *, const NiAVObject *, bool, bool);
extern int FUN_1401cef00(NiAVObject *, bool, bool);
extern const char *FUN_141b41fe0(const BSFixedString *) throw();
extern void FUN_141b41d40(BSFixedString *, const char *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
extern void FUN_140d09b30(BGSSaveGameBuffer *, const char *, unsigned);
extern const char DAT_142c4bb83[];
static inline bool ValidReference(const TESObjectREFR *ref) {
  struct State {
    bool attached, enabled;
  };
  State state = {FUN_1403f4d70(ref), !ref->IsDisabled()};
  return state.attached && state.enabled;
}
struct SceneName : BSFixedString {
  SceneName(const char *name) { FUN_141b41d40(this, name); }
  ~SceneName() { FUN_141b41e60(this); }
};
// src: PC_PDB_2019 0x140ce86b0
void BSSaveGameAVObject(BGSSaveGameBuffer *apSaveGameBuffer,
                        const NiAVObject *apObject, bool aIgnoreDecal,
                        bool aIgnoreSkinnedDecal,
                        unsigned aiUnusuedMetaDataArg) {
  TESObjectREFR *ref =
      apObject ? FUN_140408580(const_cast<NiAVObject *>(apObject)) : 0;
  bool valid = ref && ValidReference(ref);
  int itemCount = -1, index = -1;
  NiAVObject *first = 0;
  int rootIndex = ref ? FUN_1401cf010(ref->Get3D(), apObject, true, true) : -1;
  if (rootIndex > 0) {
    first = const_cast<NiAVObject *>(apObject);
    NiAVObject *root = ref->Get3D();
    while (first) {
      NiNode *parent = first->m_pkParent;
      if (parent == root) {
        SceneName firstName(FUN_141b41fe0(&first->m_kName));
        for (unsigned i = 0; i < parent->used; ++i) {
          NiAVObject *sibling = parent->children[i];
          if (sibling && sibling != first &&
              sibling->m_kName.pData == firstName.pData) {
            first = 0;
            break;
          }
        }
        break;
      }
      first = parent;
    }
    if (first) {
      itemCount = FUN_1401cef00(first, aIgnoreDecal, aIgnoreSkinnedDecal);
      index = FUN_1401cf010(first, apObject, aIgnoreDecal, aIgnoreSkinnedDecal);
    }
    valid &= itemCount >= 0 && index >= 0;
  } else {
    valid &= rootIndex == 0;
  }
  apSaveGameBuffer->Save(&valid, sizeof(valid), aiUnusuedMetaDataArg);
  if (valid) {
    FUN_140d09aa0(apSaveGameBuffer, ref, aiUnusuedMetaDataArg);
    SceneName str(first ? FUN_141b41fe0(&first->m_kName) : DAT_142c4bb83);
    FUN_140d09b30(apSaveGameBuffer, FUN_141b41fe0(&str), aiUnusuedMetaDataArg);
    apSaveGameBuffer->Save(&itemCount, sizeof(itemCount), aiUnusuedMetaDataArg);
    apSaveGameBuffer->Save(&index, sizeof(index), aiUnusuedMetaDataArg);
  }
}
}   // namespace f4m_140ce86b0

// @f4 0x140ce8d40
namespace f4m_140ce8d40 {
class PlayerCharacter : public Actor {};
// Only slot 58 (+0x1d0) is called; the other slots stand in so it lands at that offset.
class TESRace {
public:
  virtual void Slot00();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void Slot48();
  virtual void Slot49();
  virtual void Slot50();
  virtual void Slot51();
  virtual void Slot52();
  virtual void Slot53();
  virtual void Slot54();
  virtual void Slot55();
  virtual void Slot56();
  virtual void Slot57();
  virtual const char *GetName();
};
// Only the race pointer at +0x1b8 is read (the listing loads it from the player's base object).
class TESNPC {
public:
  char pad[0x1b8];
  TESRace *pRace;
};
class BGSSaveLoadFile;
// The save number is read at +0x28 of the manager.
class BGSSaveLoadManager {
public:
  char pad[0x28];
  int iSaveGameNumber;
};
// Height and width are read at +0x28 and +0x2a of the renderer texture hanging off the NiTexture at +0x38.
class ScreenTexture {
public:
  char pad[0x28];
  unsigned short usHeight, usWidth;
};
class NiTexture : public NiRefObject {
public:
  char pad[0x28];
  ScreenTexture *pRendererTexture;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  // The temporary passed to SaveScreenShot is stored twice in the listing (before and after the
  // reference increment), so the pointer is held in a local and stored again after the increment.
  NiPointer(const NiPointer &arOther) {
    T *p = arOther.m_pObject;
    m_pObject = p;
    if (p)
      p->IncRefCount();
    m_pObject = p;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

struct SYSTEMTIME {
  unsigned short wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds;
};
struct FILETIME {
  unsigned long dwLowDateTime, dwHighDateTime;
};
extern "C" __declspec(dllimport) void __stdcall GetLocalTime(SYSTEMTIME *);
extern "C" __declspec(dllimport) int __stdcall SystemTimeToFileTime(const SYSTEMTIME *, FILETIME *);
extern "C" __declspec(dllimport) int __stdcall LocalFileTimeToFileTime(const FILETIME *, FILETIME *);

class BGSSaveGameBuffer {
public:
  BGSSaveGameBuffer();
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void SaveString(const char *apString, unsigned aiUnusuedMetaDataArg);
  void Save(BGSSaveLoadFile *apFile);
  void SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize, unsigned flags);
  template <class T> void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
protected:
  void ExpandBuffer(unsigned auiMinSize);
};

extern const char *DAT_143789a38;
extern BGSSaveLoadManager *DAT_145a735c8;
extern PlayerCharacter *DAT_145aa4388;
extern unsigned DAT_145b5bc10, DAT_145b5bc14;
extern unsigned __int64 FUN_140cda410(BGSSaveLoadFile *self, void const *apBuffer, unsigned __int64 aiBytes);
extern int FUN_140ceea50(BGSSaveLoadManager *self);
extern char const *FUN_14040bc60(TESObjectREFR const *self);
extern unsigned short FUN_140d79e90(Actor const *self);
extern void FUN_140cefd50(BGSSaveLoadManager const *self, char *apLocationName);
extern void FUN_140cefd90(BGSSaveLoadManager *self, char *apPlayTimeString, bool __formal);
// The listing calls the TESNPC spelling of GetSex (same code as TESActorBase::GetSex), so the receiver is a TESNPC.
extern int FUN_1405a2560(TESNPC const *self);
extern float FUN_140ea18b0(PlayerCharacter const *self);
extern float FUN_140ea19d0(PlayerCharacter const *self);
namespace ScreenShot {
void SaveScreenShot(BGSSaveLoadFile *apFile, NiPointer<NiTexture> aspScreenshot);
}

class BGSSaveLoadHeader {
public:
  static void SaveHeader(BGSSaveLoadFile *apFile, NiPointer<NiTexture> aspScreenshot);
};

// src: PC_PDB_2019 0x140ce8d40
void BGSSaveLoadHeader::SaveHeader(BGSSaveLoadFile *apFile, NiPointer<NiTexture> aspScreenshot) {
  unsigned int uiLength = static_cast<unsigned int>(strlen(DAT_143789a38));
  FUN_140cda410(apFile, DAT_143789a38, uiLength);
  BGSSaveGameBuffer saveBuffer;
  int iversion = FUN_140ceea50(DAT_145a735c8);
  saveBuffer.SaveData(&iversion, sizeof(iversion));
  int isaveGameNumber = DAT_145a735c8->iSaveGameNumber;
  saveBuffer.SaveData(&isaveGameNumber, sizeof(isaveGameNumber));
  saveBuffer.SaveString(FUN_14040bc60(DAT_145aa4388), 0);
  unsigned iplayerLevel = FUN_140d79e90(DAT_145aa4388);
  saveBuffer.SaveData(&iplayerLevel, sizeof(iplayerLevel));
  char pplayTime[260];
  char plocation[260];
  FUN_140cefd50(DAT_145a735c8, plocation);
  saveBuffer.SaveString(plocation, 0);
  FUN_140cefd90(DAT_145a735c8, pplayTime, true);
  saveBuffer.SaveString(pplayTime, 0);
  TESNPC *pNPC = reinterpret_cast<TESNPC *>(DAT_145aa4388->data.pObjectReference);
  saveBuffer.SaveString(pNPC->pRace->GetName(), 0);
  unsigned short isex = static_cast<unsigned short>(FUN_1405a2560(pNPC));
  saveBuffer.SaveData(&isex, sizeof(isex));
  float fprogress = FUN_140ea18b0(DAT_145aa4388);
  float fthreshold = FUN_140ea19d0(DAT_145aa4388);
  saveBuffer.SaveData(&fprogress, sizeof(fprogress));
  saveBuffer.SaveData(&fthreshold, sizeof(fthreshold));
  SYSTEMTIME localTime;
  FILETIME localFileTime, UTCFileTime;
  GetLocalTime(&localTime);
  SystemTimeToFileTime(&localTime, &localFileTime);
  LocalFileTimeToFileTime(&localFileTime, &UTCFileTime);
  unsigned uiHighTime = UTCFileTime.dwHighDateTime;
  unsigned uilowTime = UTCFileTime.dwLowDateTime;
  saveBuffer.SaveData(&uilowTime, sizeof(uilowTime));
  saveBuffer.SaveData(&uiHighTime, sizeof(uiHighTime));
  unsigned screenShotDims[2] = {DAT_145b5bc10, DAT_145b5bc14};
  {
    // A reference-counted copy that lives only while the dimensions are read (the listing increments
    // and decrements around the reads).
    NiPointer<NiTexture> spScreenshot(aspScreenshot);
    if (spScreenshot.m_pObject && spScreenshot.m_pObject->pRendererTexture) {
      screenShotDims[0] = spScreenshot.m_pObject->pRendererTexture->usWidth;
      screenShotDims[1] = spScreenshot.m_pObject->pRendererTexture->usHeight;
    }
  }
  saveBuffer.SaveData(&screenShotDims[0], sizeof(unsigned));
  saveBuffer.SaveData(&screenShotDims[1], sizeof(unsigned));
  saveBuffer.Save(apFile);
  if (screenShotDims[0] != DAT_145b5bc10 || screenShotDims[1] != DAT_145b5bc14)
    ScreenShot::SaveScreenShot(apFile, aspScreenshot);
}
}   // namespace f4m_140ce8d40
