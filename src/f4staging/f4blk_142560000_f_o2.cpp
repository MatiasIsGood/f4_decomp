// src/f4staging/f4blk_142560000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x14256f2e0
namespace f4m_14256f2e0 {
extern bool FUN_140044040(void *, const char *, size_t);
extern void FUN_140021bd0(void *) throw();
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
  __forceinline void Clear() {
    if (data) {
      unsigned count = size;
      if (count) {
        T *item = static_cast<T *>(data);
        for (unsigned i = 0; i < count; ++i)
          item[i].~T();
      }
      Deallocate();
      size = 0;
    }
  }
};
namespace BSPlatform {
enum BNetPlatform {
  BNET_PLATFORM_INVALID = -1
};
BNetPlatform GetCurrentPlatform();
struct BNetImage {
  ContentString sImageURL;
  unsigned __int64 uiImageSize;
  void clear() {
    sImageURL.clear();
    uiImageSize = 0;
  }
};
class BSCreation {
public:
  bool bIsBrief;
  bool bIsOwned;
  bool bIsBundle;
  ContentString sTitle;
  ContentString sDescription;
  ContentString sAuthorName;
  ContentString sAuthorEmail;
  BNetImage PreviewImage;
  BSTArray<BNetImage> DetailedImages;
  BNetPlatform Platform;
  BSTArray<ContentString> Categories;
  ContentString sContentId;
  int iContentId;
  int iEntitlementId;
  ContentString sCatalogItemId;
  bool bIsPublished;
  bool bIsPublic;
  ContentString sLastUpdated;
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  bool bOnSale;
  unsigned int uiPriceId;
  unsigned __int64 uiOriginalPrice;
  unsigned __int64 uiCurrentPrice;
  void Clear();
};

// src: PC_PDB_2019 0x14256f2e0
void BSCreation::Clear() {
  bIsBrief = false;
  bIsOwned = false;
  bIsBundle = false;
  sTitle.clear();
  sDescription.clear();
  sAuthorName.clear();
  sAuthorEmail.clear();
  PreviewImage.clear();
  DetailedImages.Clear();
  Platform = GetCurrentPlatform();
  Categories.Clear();
  sContentId.clear();
  iContentId = 0;
  iEntitlementId = 0;
  sCatalogItemId.clear();
  bIsPublished = false;
  bIsPublic = false;
  sLastUpdated.clear();
  iProjectId = -1;
  iBranchId = -1;
  iVersion = -1;
  uiFileSize = 0;
  bOnSale = false;
  uiPriceId = 0;
  uiOriginalPrice = 0;
  uiCurrentPrice = 0;
}
} // namespace BSPlatform
}   // namespace f4m_14256f2e0

// @f4 0x14256f4a0
namespace f4m_14256f4a0 {
// src: PDB 1.10.155 (function name; members, the string's and the array's members, the enum, parameter names)
// src: RTTI (BSPlatform::BSCreation, BSPlatform::BNetImage, BSTArray, BSStringT, DynamicMemoryManagementPol)
// Private stand-ins until include/ has these types.

template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    bool Set(const Character* apString, unsigned __int64 auiLength);

    const Character* QString() const { return pString ? pString : ""; }

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template <class Item, class HeapAllocator>
class BSTArray : protected HeapAllocator, public BSTArrayBase
{
public:
    template <class DestItem, class DestHeapAllocator>
    bool CopyTo(BSTArray<DestItem, DestHeapAllocator>& arDest) const;

    const BSTArray& operator=(const BSTArray& arArray)
    {
        arArray.CopyTo(*this);
        return *this;
    }
};

namespace BSPlatform
{
    enum BNetPlatform
    {
        BNET_WINDOWS = 0,
        BNET_PS4 = 1,
        BNET_XB1 = 2
    };

    class BNetImage
    {
    public:
        BSStringT<char, -1, DynamicMemoryManagementPol> sImageURL;
        unsigned __int64 uiImageSize;
    };

    class BSCreation
    {
    public:
        BSCreation& operator=(const BSCreation& rhs);

        bool bIsBrief;
        bool bIsOwned;
        bool bIsBundle;
        BSStringT<char, -1, DynamicMemoryManagementPol> sTitle;
        BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorName;
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorEmail;
        BNetImage PreviewImage;
        BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
        BNetPlatform Platform;
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;
        BSStringT<char, -1, DynamicMemoryManagementPol> sContentId;
        int iContentId;
        int iEntitlementId;
        BSStringT<char, -1, DynamicMemoryManagementPol> sCatalogItemId;
        bool bIsPublished;
        bool bIsPublic;
        BSStringT<char, -1, DynamicMemoryManagementPol> sLastUpdated;
        int iProjectId;
        int iBranchId;
        int iVersion;
        unsigned __int64 uiFileSize;
        bool bOnSale;
        unsigned int uiPriceId;
        unsigned __int64 uiOriginalPrice;
        unsigned __int64 uiCurrentPrice;
    };

    // Copies every field of another creation (a user-content entry of the Bethesda.net catalog) into this one.
    BSCreation& BSCreation::operator=(const BSCreation& rhs)
    {
        if (this != &rhs)
        {
            bIsBrief = rhs.bIsBrief;
            bIsOwned = rhs.bIsOwned;
            bIsBundle = rhs.bIsBundle;
            sTitle = rhs.sTitle;
            sDescription = rhs.sDescription;
            sAuthorName = rhs.sAuthorName;
            sAuthorEmail = rhs.sAuthorEmail;
            PreviewImage = rhs.PreviewImage;
            DetailedImages = rhs.DetailedImages;
            Platform = rhs.Platform;
            Categories = rhs.Categories;
            sContentId = rhs.sContentId;
            iContentId = rhs.iContentId;
            iEntitlementId = rhs.iEntitlementId;
            sCatalogItemId = rhs.sCatalogItemId;
            bIsPublished = rhs.bIsPublished;
            bIsPublic = rhs.bIsPublic;
            sLastUpdated = rhs.sLastUpdated;
            iProjectId = rhs.iProjectId;
            iBranchId = rhs.iBranchId;
            iVersion = rhs.iVersion;
            uiFileSize = rhs.uiFileSize;
            bOnSale = rhs.bOnSale;
            uiPriceId = rhs.uiPriceId;
            uiOriginalPrice = rhs.uiOriginalPrice;
            uiCurrentPrice = rhs.uiCurrentPrice;
        }
        return *this;
    }
}
}   // namespace f4m_14256f4a0

// @f4 0x14256f6c0
namespace f4m_14256f6c0 {
extern const char DAT_142c4bb83[];      // empty string

struct Entry_14256f6c0
{
    const char* name;       // 0x00
    void* extra;            // 0x08
};

struct List_14256f6c0
{
    char unknown[1];
};

void FUN_140b7a4a0(List_14256f6c0* list, Entry_14256f6c0** begin);
Entry_14256f6c0** FUN_140b7a660(List_14256f6c0* list, Entry_14256f6c0** end);
void FUN_14256f840(List_14256f6c0* list, const char* name);

class Registry_14256f6c0
{
public:
    void FUN_14256f6c0(const char* name);

    char pad00[0x30];
    List_14256f6c0 names;               // 0x30
};

// Adds the name to the list unless an entry with the same name (case-insensitive) exists.
void Registry_14256f6c0::FUN_14256f6c0(const char* name)
{
    if (name && *name)
    {
        Entry_14256f6c0* first;
        Entry_14256f6c0* end;
        FUN_140b7a4a0(&names, &first);
        Entry_14256f6c0** last = FUN_140b7a660(&names, &end);
        Entry_14256f6c0* it = first;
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
}   // namespace f4m_14256f6c0

// @f4 0x14256f770
namespace f4m_14256f770 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_14256f970(void*);

void FUN_14256f770(Object* apArg1)
{
    FUN_14256f970(&apArg1->m30);
}
}   // namespace f4m_14256f770

// @f4 0x14256f780
namespace f4m_14256f780 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
};

void FUN_140021bd0(void*);
void FUN_141b111f0(Object2*);

void FUN_14256f780(Object* apArg1)
{
    Object3* value7 = (Object3*)apArg1->m30;
    Object2* value8 = (Object2*)&apArg1->m30;
    if (apArg1->m30 != 0)
    {
        Object2* sub = (Object2*)&apArg1->m30;
        Object3* value6 = (Object3*)apArg1->m30;
        if (sub->m10 != 0)
        {
            void* value2 = apArg1->m30;
            int value3 = sub->m10;
            Object3* cur = (Object3*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    FUN_140021bd0(cur->m0);
                    cur->m0 = 0;
                }
                cur = (Object3*)((uint8_t*)cur + 0x10);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value7 = value6;
        value8 = sub;
    }
}
}   // namespace f4m_14256f780

// @f4 0x14256f7f0
namespace f4m_14256f7f0 {
extern "C" void FUN_140044040(void* self, const char* name, uint32_t flags);
extern "C" void FUN_14256f780(void* self);
extern "C" const char DAT_142c4bb83;

extern "C" void FUN_14256f7f0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p) = 0;
    *reinterpret_cast<uint32_t*>(p + 8) = 0;
    FUN_140044040(p + 0x10, &DAT_142c4bb83, 0);
    FUN_140044040(p + 0x20, &DAT_142c4bb83, 0);
    FUN_14256f780(p);
}
}   // namespace f4m_14256f7f0

// @f4 0x14256f8e0
namespace f4m_14256f8e0 {
class DynamicMemoryManagementPol;

template <class Char, int N, class Pol>
class BSStringT
{
public:
    BSStringT(const Char* s) : pString(0), sLen(0) { Set(s, 0); }
    bool Set(const Char* s, size_t maxLen);

    Char* pString;      // 0x00
    uint32_t sLen;      // 0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    template <class U>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0);
};

// src: PC_PDB_2019 0x14256f8e0
template <class T, class Allocator>
template <class U>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0)
{
    T* ploc = (T*)this->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (ploc) T(aP0);
        ++ploc;
    }
}

template void BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::ConstructItems<const char*>(uint32_t, uint32_t, const char*);
}   // namespace f4m_14256f8e0
