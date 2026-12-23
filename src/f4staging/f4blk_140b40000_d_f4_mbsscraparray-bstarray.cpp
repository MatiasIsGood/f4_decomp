// src/f4staging/f4blk_140b40000_d_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x140b4df00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b4df00 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The kit's BSFixedString is data only, so its constructor, destructor and QString are called by address.
extern BSFixedString* FUN_141b41ca0(BSFixedString* self);
extern void FUN_141b41e60(BSFixedString* self);
extern const char* FUN_141b41fe0(const BSFixedString* self);
// A BSFixedString that runs the game's constructor and destructor (the kit class declares neither).
class BSFixedStringObject : public BSFixedString {
public:
  BSFixedStringObject() { FUN_141b41ca0(this); }
  ~BSFixedStringObject() { FUN_141b41e60(this); }
  const char* QString() const { return FUN_141b41fe0(this); }
};

// bscore/bstarray.h: the kit's BSTArray template is an empty shell and BSScrapArray is only forward-declared there,
// so the members this function inlines are written here.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  BSScrapArray() {}
  ~BSScrapArray() {
    if (QBuffer()) {
      DestructItems(0, size);
      Deallocate();
      size = 0;
    }
  }
  void DestructItems(unsigned auiStartIndex, unsigned auiCount) {
    T* pItem = static_cast<T*>(QBuffer()) + auiStartIndex;
    for (unsigned i = 0; i < auiCount; ++i, ++pItem)
      pItem->~T();
  }
  T* begin() { return size == 0 ? 0 : static_cast<T*>(QBuffer()); }
  T* end() { return size == 0 ? 0 : static_cast<T*>(QBuffer()) + size; }
};

// A heap string with a 16-bit length and capacity (bscore/bsstring.h); only c_str is used here.
template <class T>
class BSStringT {
public:
  const T* c_str() const { return pString ? pString : ""; }
  T* pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_Int = 3,
    VT_UInt = 4,
    VT_Number = 5,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  class ObjectInterface {
  public:
    virtual ~ObjectInterface();
    void ObjectRelease(Value* val, void* pobj);
    bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
    bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
    Movie* pMovieRoot;
  };
  union ValueUnion {
    int IValue;
    unsigned UIValue;
    double NValue;
    bool BValue;
    const char* pString;
    void* pData;
  };
  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
  Value(unsigned v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
  Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
  Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
  Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
  void ReleaseManagedValue() {
    pObjectInterface->ObjectRelease(this, mValue.pData);
    pObjectInterface = 0;
  }
  bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
  Movie* GetMovie() const { return pObjectInterface->pMovieRoot; }
  bool GetMember(const char* name, Value* pval) const {
    return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
  }
  bool SetMember(const char* name, const Value& val) {
    return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
  }
  ObjectInterface* pObjectInterface;
  unsigned Type;
  ValueUnion mValue;
  unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform
// Scaleform::GFx::Movie::CreateObject as the call site passes it (the map has no proven name for it).
extern void FUN_1420ff480(Scaleform::GFx::Movie* self, Scaleform::GFx::Value* pvalue, const char* className,
                          const Scaleform::GFx::Value* pargs, unsigned nargs);

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apDestVal, const char* apInputString);
}

class BSSystemFileStorage {
public:
  BSSystemFileStorage(const char* apFileName, unsigned auiMode, unsigned auiBufferSize);
  virtual ~BSSystemFileStorage();
  bool IsGood() const;
  char storage[0x38];
};

class TESFile {
public:
  bool GetChecked() const;
};
class TESDataHandler {
public:
  TESFile* GetListFile(const char* pname);
};
extern TESDataHandler* DAT_1458cf080;

extern char* BSstristr(char* apString1, const char* apString2);

// CreationClubPluginUtility::GetManifestFilepath and GetPluginFilesFromManifest, by address because their string
// arguments are declared with the constructing stand-in above.
extern void FUN_140b4af20(Scaleform::GFx::Value& arModDataObj, BSFixedStringObject& arManifestFile);
extern void FUN_140b4b130(const BSSystemFileStorage& arManifestFile, BSScrapArray<BSFixedStringObject>& aPluginFiles);

namespace BSPlatform {
// One Creation Club entry as this function reads it; offsets from the listing, names from the keys they feed.
class BSCreation {
public:
  bool bUnknown00;
  bool bOwned;
  bool bIsBundle;
  BSStringT<char> strTitle;
  char pad18[0x10];
  BSStringT<char> strAuthor;
  char pad38[0x10];
  BSStringT<char> strThumbnailURL;
  unsigned __int64 uiThumbnailSize;
  char pad60[0x38];
  BSStringT<char> strContentId;
  char padA8[0x30];
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  bool bOnSale;
  unsigned __int64 uiNormalPrice;
  unsigned __int64 uiPrice;
};
}  // namespace BSPlatform

// The Creation Club menu's root object and its map of mod entries by content id.
extern Scaleform::GFx::Value DAT_145a67600;
extern Scaleform::GFx::Value DAT_145a67660;

namespace CreationClub {
void AddCreationInfoToMap(const BSPlatform::BSCreation& arModInfo);
}

// src: PC_PDB_2019 0x140b4df00
void CreationClub::AddCreationInfoToMap(const BSPlatform::BSCreation& arModInfo) {
  using Scaleform::GFx::Value;
  Value newObject;
  Value newValue;
  if (!DAT_145a67660.GetMember(arModInfo.strContentId.c_str(), &newObject)) {
    FUN_1420ff480(DAT_145a67600.GetMovie(), &newObject, 0, 0, 0);
    DAT_145a67660.SetMember(arModInfo.strContentId.c_str(), newObject);
  }
  char strTitle[260];
  memset(strTitle, 0, sizeof(strTitle));
  strcpy_s(strTitle, sizeof(strTitle), arModInfo.strTitle.c_str());
  char* pPlatformTag = BSstristr(strTitle, " [PS4]");
  if (!pPlatformTag)
    pPlatformTag = BSstristr(strTitle, " [XB1]");
  if (pPlatformTag)
    *pPlatformTag = 0;
  newObject.SetMember("IsBundle", Value(arModInfo.bIsBundle));
  UIUtils::CreateManagedString(*DAT_145a67600.GetMovie(), &newValue, strTitle);
  newObject.SetMember("text", newValue);
  UIUtils::CreateManagedString(*DAT_145a67600.GetMovie(), &newValue, arModInfo.strAuthor.c_str());
  newObject.SetMember("author", newValue);
  UIUtils::CreateManagedString(*DAT_145a67600.GetMovie(), &newValue, arModInfo.strContentId.c_str());
  newObject.SetMember("contentId", newValue);
  newObject.SetMember("imageTextureName", newValue);
  newObject.SetMember("projectId", Value(arModInfo.iProjectId));
  newObject.SetMember("branchId", Value(arModInfo.iBranchId));
  newObject.SetMember("version", Value(arModInfo.iVersion));
  newObject.SetMember("fileSizeDisplay", Value(static_cast<double>(arModInfo.uiFileSize)));
  newObject.SetMember("fileSizeUpper", Value(static_cast<unsigned>(arModInfo.uiFileSize >> 32)));
  newObject.SetMember("fileSizeLower", Value(static_cast<unsigned>(arModInfo.uiFileSize)));
  if (!newObject.GetMember("imageLoadState", &newValue)) {
    newObject.SetMember("imageLoadState", Value(0.0));
    newObject.SetMember("thumbnailURL", Value(arModInfo.strThumbnailURL.c_str()));
    newObject.SetMember("thumbnailSize", Value(static_cast<double>(arModInfo.uiThumbnailSize)));
  }
  newObject.SetMember("owned", Value(arModInfo.bOwned));
  newObject.SetMember("onSale", Value(arModInfo.bOnSale));
  newObject.SetMember("price", Value(static_cast<double>(arModInfo.uiPrice)));
  newObject.SetMember("normalPrice", Value(static_cast<double>(arModInfo.uiNormalPrice)));
  BSFixedStringObject strmanifestName;
  FUN_140b4af20(newObject, strmanifestName);
  BSSystemFileStorage manifestFile(strmanifestName.QString(), 0, 0);
  if (manifestFile.IsGood()) {
    newObject.SetMember("downloaded", Value(true));
    BSScrapArray<BSFixedStringObject> pluginFiles;
    FUN_140b4b130(manifestFile, pluginFiles);
    for (BSFixedStringObject* pFile = pluginFiles.begin(), *pEnd = pluginFiles.end(); pFile != pEnd; ++pFile) {
      TESFile* pListFile = DAT_1458cf080->GetListFile(pFile->QString());
      if (pListFile && pListFile->GetChecked())
        newObject.SetMember("installed", Value(true));
    }
  } else {
    newObject.SetMember("downloaded", Value(false));
    newObject.SetMember("installed", Value(false));
  }
}
}   // namespace f4m_140b4df00
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
