// src/f4staging/f4blk_142560000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x14256e320
namespace f4m_14256e320 {
extern bool FUN_140044040(void *, const char *, size_t);
extern void FUN_140021bd0(void *) throw();
extern void FUN_14256d590(void *);
extern void FUN_14256d790(void *);
extern const char DAT_142c4bb83[];

template <class Char, int MaxLength> class DynamicMemoryManagementPol {};
template <class Char, int MaxLength, template <class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  void clear() { FUN_140044040(this, DAT_142c4bb83, 0); }
  ~BSStringT() {
    if (pString) {
      FUN_140021bd0(pString);
      pString = 0;
    }
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> ContentString;
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Clear() {
    if (data) {
      unsigned count = size;
      if (count) {
        T *item = static_cast<T *>(data);
        for (size_t remaining = count; remaining; --remaining, ++item)
          item->~T();
      }
      Deallocate();
      size = 0;
    }
  }
};
namespace BSPlatform {
struct BNetImage {
  ContentString sImageURL;
  unsigned __int64 uiImageSize;
  void clear() {
    sImageURL.clear();
    uiImageSize = 0;
  }
};
class BSUserContent {
public:
  struct ReleaseNote {
    ContentString text1, text2, text3, text4, text5;
    unsigned __int64 releaseData;
  };
  bool bIsBrief;
  ContentString sTitle;
  ContentString sDescription;
  ContentString sAuthorName;
  ContentString sAuthorId;
  ContentString sContentId;
  int iContentId;
  int iEntitlementId;
  bool bIsPublished;
  bool bIsPublic;
  bool bIsWIP;
  ContentString sLastUpdated;
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  float fRating;
  int iRatingCount;
  int iViewCount;
  int iLikeCount;
  int iFollowerCount;
  int iTotalDownloadCount;
  int iWeekDownloadCount;
  BSPlatform::BNetImage PreviewImage;
  BSTArray<BNetImage> DetailedImages;
  BSTArray<int> Platforms;
  BSTArray<ContentString> Categories;
  BSTArray<ContentString> RequiredMods;
  BSTArray<int> RequiredDLC;
  BSTArray<ReleaseNote> ReleaseNotes;
  void Clear();
};

// src: PC_PDB_2019 0x14256e320
void BSUserContent::Clear() {
  bIsBrief = false;
  sTitle.clear();
  sDescription.clear();
  sAuthorName.clear();
  sAuthorId.clear();
  sContentId.clear();
  iContentId = 0;
  iEntitlementId = 0;
  bIsPublished = false;
  bIsPublic = false;
  bIsWIP = false;
  sLastUpdated.clear();
  iProjectId = -1;
  iBranchId = -1;
  iVersion = -1;
  uiFileSize = 0;
  fRating = 0;
  iRatingCount = 0;
  iViewCount = 0;
  iLikeCount = 0;
  iFollowerCount = 0;
  iTotalDownloadCount = 0;
  iWeekDownloadCount = 0;
  PreviewImage.clear();
  {
    BSTArray<BNetImage> &array = DetailedImages;
    if (array.data) {
      unsigned count = array.size;
      if (count) {
        BNetImage *item = static_cast<BNetImage *>(array.data);
        for (size_t remaining = count; remaining; --remaining, ++item)
          item->~BNetImage();
      }
      array.Deallocate();
      array.size = 0;
    }
  }
  Platforms.Clear();
  FUN_14256d590(this);
  FUN_14256d790(this);
  RequiredDLC.Clear();
  {
    BSTArray<ReleaseNote> &array = ReleaseNotes;
    if (array.data) {
      unsigned count = array.size;
      if (count) {
        ReleaseNote *item = static_cast<ReleaseNote *>(array.data);
        for (size_t remaining = count; remaining; --remaining, ++item)
          item->~ReleaseNote();
      }
      array.Deallocate();
      array.size = 0;
    }
  }
}
} // namespace BSPlatform
}   // namespace f4m_14256e320

// @f4 0x14256e550
namespace f4m_14256e550 {
extern unsigned char DAT_142c4bb83[];
void FUN_140044040(void*, const void*, uint64_t);
bool FUN_14256fae0(const void*, void*);
bool FUN_14256fde0(const void*, void*);
bool FUN_14256f970(const void*, void*);
bool FUN_14256ff60(const void*, void*);
bool FUN_14256fc90(const void*, void*);

struct BSString
{
    const char* data;
    uint32_t len;
    uint32_t cap;

    const char* c_str() const
    {
        return data ? data : (const char*)DAT_142c4bb83;
    }

    BSString& operator=(const BSString& rhs)
    {
        FUN_140044040(this, rhs.c_str(), 0);
        return *this;
    }
};

struct BNetImage
{
    BSString sUrl;
    uint64_t unk10;
};

struct Arr : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct BSUserContent
{
    bool bIsBrief;
    BSString sTitle;
    BSString sDescription;
    BSString sAuthorName;
    BSString sAuthorId;
    BSString sContentId;
    int iContentId;
    int iEntitlementId;
    bool bIsPublished;
    bool bIsPublic;
    bool bIsWIP;
    BSString sLastUpdated;
    int iProjectId;
    int iBranchId;
    int iVersion;
    uint64_t uiFileSize;
    float fRating;
    int iRatingCount;
    int iViewCount;
    int iLikeCount;
    int iFollowerCount;
    int iTotalDownloadCount;
    int iWeekDownloadCount;
    BNetImage PreviewImage;
    Arr DetailedImages;
    Arr Platforms;
    Arr Categories;
    Arr RequiredMods;
    Arr RequiredDLC;
    Arr ReleaseNotes;

    BSUserContent& FUN_14256e550(const BSUserContent& rhs);
};

BSUserContent& BSUserContent::FUN_14256e550(const BSUserContent& rhs)
{
    if (this != &rhs)
    {
        bIsBrief = rhs.bIsBrief;
        sTitle = rhs.sTitle;
        sDescription = rhs.sDescription;
        sAuthorName = rhs.sAuthorName;
        sAuthorId = rhs.sAuthorId;
        sContentId = rhs.sContentId;
        iContentId = rhs.iContentId;
        iEntitlementId = rhs.iEntitlementId;
        bIsPublished = rhs.bIsPublished;
        bIsPublic = rhs.bIsPublic;
        bIsWIP = rhs.bIsWIP;
        sLastUpdated = rhs.sLastUpdated;
        iProjectId = rhs.iProjectId;
        iBranchId = rhs.iBranchId;
        iVersion = rhs.iVersion;
        uiFileSize = rhs.uiFileSize;
        fRating = rhs.fRating;
        iRatingCount = rhs.iRatingCount;
        iViewCount = rhs.iViewCount;
        iLikeCount = rhs.iLikeCount;
        iFollowerCount = rhs.iFollowerCount;
        iTotalDownloadCount = rhs.iTotalDownloadCount;
        iWeekDownloadCount = rhs.iWeekDownloadCount;
        PreviewImage = rhs.PreviewImage;
        FUN_14256fae0(&rhs.DetailedImages, &DetailedImages);
        FUN_14256fde0(&rhs.Platforms, &Platforms);
        FUN_14256f970(&rhs.Categories, &Categories);
        FUN_14256f970(&rhs.RequiredMods, &RequiredMods);
        FUN_14256ff60(&rhs.RequiredDLC, &RequiredDLC);
        FUN_14256fc90(&rhs.ReleaseNotes, &ReleaseNotes);
    }
    return *this;
}
}   // namespace f4m_14256e550

// @f4 0x14256e790
namespace f4m_14256e790 {
__declspec(dllimport) int __cdecl _stricmp(const char *s1, const char *s2);

extern const char DAT_1430371a8[];  // "automatron"
extern const char DAT_1430371b8[];  // "wasteland_workshop"
extern const char DAT_1430371d0[];  // "far_harbor"
extern const char DAT_1430371e0[];  // "contraptions"
extern const char DAT_1430371f0[];  // "vault-tec"
extern const char DAT_143037200[];  // "nuka-world"

struct BSUserContent;  // src: PDB 1.10.155

unsigned int __fastcall FUN_14256e790(BSUserContent *restrict /*this*/, const char *apDLC)  // src: PDB 1.10.155 (BSPlatform::BSUserContent::ConvertDLC)
{
    unsigned int result = 0;
    if (apDLC != nullptr && *apDLC != 0)
    {
        if (_stricmp(apDLC, DAT_1430371a8) == 0)
            return 1;
        if (_stricmp(apDLC, DAT_1430371b8) == 0)
            return 2;
        if (_stricmp(apDLC, DAT_1430371d0) == 0)
            return 3;
        if (_stricmp(apDLC, DAT_1430371e0) == 0)
            return 4;
        if (_stricmp(apDLC, DAT_1430371f0) == 0)
            return 5;
        if (_stricmp(apDLC, DAT_143037200) == 0)
            result = 6;
    }
    return result;
}
}   // namespace f4m_14256e790

// @f4 0x14256e890
namespace f4m_14256e890 {
class DynamicMemoryManagementPol;
template<class C,int Limit,class Policy> class BSStringT {
    C* data;
    unsigned short size,capacity;
public:
    bool Set(const C*,size_t);
    BSStringT(const C* text) : data(0),size(0),capacity(0) { Set(text,0); }
    ~BSStringT();
};
typedef BSStringT<char,-1,DynamicMemoryManagementPol> BSString;
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase&);
template<class T> class ArrayStorage : public BSTArrayHeapAllocator {
public:
    ArrayStorage() { FUN_141b10fd0(this); }
    ~ArrayStorage();
};
template<class T,class A=BSTArrayHeapAllocator> class BSTArray : public ArrayStorage<T> {
    BSTArrayBase entries;
public:
    BSTArray() { FUN_141b10d00(entries); }
    ~BSTArray();
};
namespace BSPlatform {
enum BNetPlatform : int;
BNetPlatform GetCurrentPlatform();
struct BNetImage {
    BSString url;
    unsigned width,height;
    BNetImage() : url(""), width(0),height(0) {}
};
class BSCreation {
    bool bIsBrief,bIsOwned,bIsBundle;
    BSString sTitle,sDescription,sAuthorName,sAuthorEmail;
    BNetImage PreviewImage;
    BSTArray<BNetImage> DetailedImages;
    BNetPlatform Platform;
    BSTArray<BSString> Categories;
    BSString sContentId;
    int iContentId,iEntitlementId;
    BSString sCatalogItemId;
    bool bIsPublished,bIsPublic;
    BSString sLastUpdated;
    int iProjectId,iBranchId,iVersion;
    uint64_t uiFileSize;
    bool bOnSale;
    unsigned uiPriceId;
    uint64_t uiOriginalPrice,uiCurrentPrice;
public:
    BSCreation();
};
// src: PC_PDB_2019 0x14256e890
BSCreation::BSCreation() : bIsBrief(false),bIsOwned(false),bIsBundle(false),
    sTitle(""),sDescription(""),sAuthorName(""),sAuthorEmail(""),Platform(GetCurrentPlatform()),
    sContentId(""),iContentId(0),iEntitlementId(0),sCatalogItemId(""),bIsPublished(),
    bIsPublic(),sLastUpdated(""),iProjectId(-1),iBranchId(-1),iVersion(-1),uiFileSize(0),
    bOnSale(),uiPriceId(0),uiOriginalPrice(0),uiCurrentPrice(0) {}
}
}   // namespace f4m_14256e890

// @f4 0x14256ea40
namespace f4m_14256ea40 {
class DynamicMemoryManagementPol {};

template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(nullptr), usLen(0), usMax(0) { Set("", 0); }
    ~BSStringT() { Set("", 0); }

    bool Set(const T* apString, unsigned __int64 auiMaxLength);

    T* pString;
    unsigned short usLen;
    unsigned short usMax;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet).
void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);

// BSTArrayBase::~BSTArrayBase
void FUN_141b10fc0(BSTArrayBase* apBase);

// Stand-ins for the allocator and count base classes with their out-of-line constructors and destructors.
struct BSTArrayHeapAllocatorBase : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorBase() { FUN_141b10fd0(this); }
    ~BSTArrayHeapAllocatorBase() { FUN_141b11250(this); }
};
struct BSTArrayCountBase : BSTArrayBase {
    BSTArrayCountBase() { FUN_141b10d00(this); }
    ~BSTArrayCountBase() { FUN_141b10fc0(this); }
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocatorBase, public BSTArrayCountBase {
public:
    BSTArray() {}
};

namespace bnet {
class UgcContent;
}

namespace BSPlatform {

enum BNetPlatform {};
BNetPlatform GetCurrentPlatform();

struct BNetImage {
    BNetImage() : uiSize(0) {}
    BSString sUrl;
    unsigned __int64 uiSize;
};

class BSCreation {
public:
    BSCreation(const bnet::UgcContent& arContent);
    void SetCreation(const bnet::UgcContent& arContent);

    bool bIsBrief;
    bool bIsOwned;
    bool bIsBundle;
    BSString sTitle;
    BSString sDescription;
    BSString sAuthorName;
    BSString sAuthorEmail;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BNetPlatform Platform;
    BSTArray<BSString, BSTArrayHeapAllocator> Categories;
    BSString sContentId;
    int iContentId;
    int iEntitlementId;
    BSString sCatalogItemId;
    bool bIsPublished;
    bool bIsPublic;
    BSString sLastUpdated;
    int iProjectId;
    int iBranchId;
    int iVersion;
    unsigned __int64 uiFileSize;
    bool bOnSale;
    unsigned int uiPriceId;
    unsigned __int64 uiOriginalPrice;
    unsigned __int64 uiCurrentPrice;
};

// src: PC_PDB_2019 0x14256ea40
BSCreation::BSCreation(const bnet::UgcContent& arContent)
    : bIsBrief(false), bIsOwned(false), bIsBundle(false),
      Platform(GetCurrentPlatform()),
      iContentId(0), iEntitlementId(0),
      bIsPublished(false), bIsPublic(false),
      iProjectId(-1), iBranchId(-1), iVersion(-1),
      uiFileSize(0), bOnSale(false), uiPriceId(0),
      uiOriginalPrice(0), uiCurrentPrice(0) {
    SetCreation(arContent);
}

}  // namespace BSPlatform
}   // namespace f4m_14256ea40

// @f4 0x14256ec00
namespace f4m_14256ec00 {
extern const char DAT_142c4bb83[];  // an empty string

struct Entry_14256ec00 {
    const char* name;
    void* data;
    void* value;
};

// Returns the name of entry `index` of the 0x18-byte entry table at +0x60; the empty string for a missing name or an
// index past the count at +0x70.
const char* FUN_14256ec00(char* object, uint32_t index)
{
    const char* name = DAT_142c4bb83;
    if (index < *reinterpret_cast<uint32_t*>(object + 0x70)) {
        const char* entry = (*reinterpret_cast<Entry_14256ec00**>(object + 0x60))[index].name;
        if (entry) {
            name = entry;
        }
    }
    return name;
}
}   // namespace f4m_14256ec00

// @f4 0x14256ec30
namespace f4m_14256ec30 {
struct Entry_14256ec30 {
    void* key;
    void* data;
    void* value;
};

// Returns the value (+0x10) of entry `index` of the 0x18-byte entry table at +0x60, or null past the count at +0x70.
void* FUN_14256ec30(char* object, uint32_t index)
{
    if (index < *reinterpret_cast<uint32_t*>(object + 0x70)) {
        return (*reinterpret_cast<Entry_14256ec30**>(object + 0x60))[index].value;
    }
    return 0;
}
}   // namespace f4m_14256ec30

// @f4 0x14256ec50
namespace f4m_14256ec50 {
extern const char DAT_142c4bb83[];      // empty string

struct Entry_14256ec50
{
    const char* name;       // 0x00
    void* extra;            // 0x08
};

struct List_14256ec50
{
    char unknown[1];
};

void FUN_140b7a4a0(List_14256ec50* list, Entry_14256ec50** begin);
Entry_14256ec50** FUN_140b7a660(List_14256ec50* list, Entry_14256ec50** end);
void FUN_14256f840(List_14256ec50* list, const char* name);

class Registry_14256ec50
{
public:
    void FUN_14256ec50(const char* name);

    char pad00[0x80];
    List_14256ec50 names;               // 0x80
};

// Adds the name to the list unless an entry with the same name (case-insensitive) exists.
void Registry_14256ec50::FUN_14256ec50(const char* name)
{
    if (name && *name)
    {
        Entry_14256ec50* first;
        Entry_14256ec50* end;
        FUN_140b7a4a0(&names, &first);
        Entry_14256ec50** last = FUN_140b7a660(&names, &end);
        Entry_14256ec50* it = first;
        while (it != *last)
        {
            const char* entryName = it->name ? it->name : "";
            if (_stricmp(entryName, name) == 0)
                return;
            ++it;
            last = FUN_140b7a660(&names, &end);
        }
        FUN_14256f840(&names, name);
    }
}
}   // namespace f4m_14256ec50

// @f4 0x14256ed00
namespace f4m_14256ed00 {
struct CategoryString_14256ed00 {
    char* text;        
    uint16_t length;   
    uint16_t capacity; 
    uint32_t unk0c;    
};

struct CategoriesArray_14256ed00 {
    uint64_t unk00; 
    uint64_t unk08; 
};

struct Creation_14256ed00 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    CategoriesArray_14256ed00 categories; 
};

void FUN_140b7a4a0(CategoriesArray_14256ed00* array, CategoryString_14256ed00** beginOut);
CategoryString_14256ed00** FUN_140b7a660(CategoriesArray_14256ed00* array, CategoryString_14256ed00** endOut);
void FUN_1425712d0(CategoriesArray_14256ed00* array, CategoryString_14256ed00** end, CategoryString_14256ed00** iter);

// src: PC_PDB_2019 0x14256ed00
void FUN_14256ed00(Creation_14256ed00* creation, const char* category)
{
    if (!category || !*category)
        return;

    CategoriesArray_14256ed00* categories = &creation->categories;
    CategoryString_14256ed00* iterator;
    CategoryString_14256ed00* end;
    FUN_140b7a4a0(categories, &iterator);
    CategoryString_14256ed00** endPtr = FUN_140b7a660(categories, &end);

    CategoryString_14256ed00* current = iterator;
    while (current != *endPtr) {
        char* text = current->text;
        if (_stricmp(text ? text : "", category) == 0) {
            iterator = current;
            FUN_1425712d0(categories, &end, &iterator);
            return;
        }
        ++current;
        endPtr = FUN_140b7a660(categories, &end);
    }
}
}   // namespace f4m_14256ed00

// @f4 0x14256edc0
namespace f4m_14256edc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_14256f970(void*);

void FUN_14256edc0(Object* apArg1)
{
    FUN_14256f970(&apArg1->m80);
}
}   // namespace f4m_14256edc0

// @f4 0x14256edd0
namespace f4m_14256edd0 {
void FUN_140021bd0(void* block) throw();

struct BSStringT
{
    ~BSStringT() throw() { Free(); }
    void Free() throw() { if (pString) { FUN_140021bd0(pString); pString = 0; } }
    char* pString;
    uint16_t sLen;
};

template <class T>
struct BSTArrayOf : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear() throw()
    {
        if (data)
        {
            T* items = (T*)data;
            for (uint32_t i = 0; i < size; i++)
                items[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {
class BSCreation
{
public:
    void ClearCategories();
    char pad[0x80];
    BSTArrayOf<BSStringT> Categories;
};

// src: PC_PDB_2019 0x14256edd0
void BSCreation::ClearCategories()
{
    BSTArrayOf<BSStringT>* array = &Categories;
    BSStringT* items = (BSStringT*)array->data;
    if (items)
    {
        uint32_t n = array->size;
        if (n != 0)
        {
            size_t count = n;
            for (BSStringT* it = items; count != 0; --count, ++it)
                it->~BSStringT();
        }
        array->Deallocate();
        array->size = 0;
    }
}
}
}   // namespace f4m_14256edd0

// @f4 0x14256ee40
namespace f4m_14256ee40 {
struct BSFixedString;
void FUN_140044040(BSFixedString* string, const char* text, bool caseSensitive);

struct IntSetting {
    void FUN_14256ee40(const char* text);

    uint8_t unk00[0x98];
    uint8_t name[0x10];
    int32_t value;
};

// Stores the text and its integer value.
void IntSetting::FUN_14256ee40(const char* text) {
    if (text && *text) {
        FUN_140044040(reinterpret_cast<BSFixedString*>(name), text, false);
        value = static_cast<int32_t>(_strtoi64(text, 0, 10));
    } else {
        FUN_140044040(reinterpret_cast<BSFixedString*>(name), "", false);
        value = 0;
    }
}
}   // namespace f4m_14256ee40

// @f4 0x14256eec0
namespace f4m_14256eec0 {
struct Unknown
{
    uint8_t unknown000[0xd8];
    uint32_t unknown0d8;
    uint32_t unknown0dc;
    uint8_t unknown0e0[8];
    uint64_t unknown0e8;
};

bool FUN_14256eec0(Unknown* object)
{
    bool result = false;
    if (object->unknown0d8 != -1 && object->unknown0dc != -1 && object->unknown0e8 > 0)
        result = true;
    return result;
}
}   // namespace f4m_14256eec0
