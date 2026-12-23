// src/f4staging/f4blk_140b50000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140b5a240
namespace f4m_140b5a240 {
extern "C" void FUN_140044040(void* self, const char* str, uint32_t flags);
extern "C" const char DAT_142c4bb83;

struct FUN_140b5a240_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

extern "C" FUN_140b5a240_Struct* FUN_140b5a240(FUN_140b5a240_Struct* self, FUN_140b5a240_Struct* src)
{
    self->unk00 = 0;
    self->unk08 = 0;
    const char* str = reinterpret_cast<const char*>(src->unk00);
    if (str == nullptr) {
        str = &DAT_142c4bb83;
    }
    FUN_140044040(self, str, 0);
    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_140b5a240

// @f4 0x140b5a290
namespace f4m_140b5a290 {
// src: PC_PDB_2019 0x140b5a290 (function name)
// src: PDB 1.10.155 (members, the string's and the array's members, the enum)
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

    BSStringT(const BSStringT& arString) : pString(0), sLen(0), sMaxLen(0) { Set(arString.QString(), 0); }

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
    BSTArray(const BSTArray& arArray);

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
        BSCreation(const BSCreation& rhs);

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

    // The copy constructor, compiler-generated in the original (the PDB marks it so), written out member-wise as the
    // compiler builds it, because the checker binds only a definition.
    BSCreation::BSCreation(const BSCreation& rhs)
        : bIsBrief(rhs.bIsBrief), bIsOwned(rhs.bIsOwned), bIsBundle(rhs.bIsBundle), sTitle(rhs.sTitle),
          sDescription(rhs.sDescription), sAuthorName(rhs.sAuthorName), sAuthorEmail(rhs.sAuthorEmail),
          PreviewImage(rhs.PreviewImage), DetailedImages(rhs.DetailedImages), Platform(rhs.Platform),
          Categories(rhs.Categories), sContentId(rhs.sContentId), iContentId(rhs.iContentId),
          iEntitlementId(rhs.iEntitlementId), sCatalogItemId(rhs.sCatalogItemId), bIsPublished(rhs.bIsPublished),
          bIsPublic(rhs.bIsPublic), sLastUpdated(rhs.sLastUpdated), iProjectId(rhs.iProjectId),
          iBranchId(rhs.iBranchId), iVersion(rhs.iVersion), uiFileSize(rhs.uiFileSize), bOnSale(rhs.bOnSale),
          uiPriceId(rhs.uiPriceId), uiOriginalPrice(rhs.uiOriginalPrice), uiCurrentPrice(rhs.uiCurrentPrice)
    {
    }
}
}   // namespace f4m_140b5a290

// @f4 0x140b5a4d0
namespace f4m_140b5a4d0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

class BSTArray_140b5a4d0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_140b5a4d0() throw() {}
};

struct Span_140b5a4d0
{
    void* data;
    uint32_t count;
    Span_140b5a4d0() throw() : data(0), count(0) {}
};

struct Limits_140b5a4d0
{
    uint32_t mode;
    uint32_t limit;
    uint32_t reserved;
    Limits_140b5a4d0() throw() : mode(1), limit(0x1f4), reserved(0) {}
};

class Config_140b5a4d0
{
public:
    Config_140b5a4d0() throw();

    Limits_140b5a4d0 limits;                        // 0x00
    Span_140b5a4d0 first;                           // 0x10
    Span_140b5a4d0 second;                          // 0x20
    BSTArray_140b5a4d0 items;                       // 0x30
};

Config_140b5a4d0::Config_140b5a4d0() throw()
{
}
}   // namespace f4m_140b5a4d0

// @f4 0x140b5a520
namespace f4m_140b5a520 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_140b5a520 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_140b5a520() throw() {}
};

struct MemberC_FUN_14256e890 { MemberC_FUN_14256e890() throw(); char data[8]; };

namespace CreationClub
{
    class CreationListRequest
    {
    public:
        CreationListRequest(uint32_t type, void* owner, void* extra) throw()
            : owner(owner), type(type), code(0x145), extra(extra) {}
        virtual ~CreationListRequest() throw() {}

        void* owner;
        uint32_t type;
        uint32_t code;
        void* extra;
        BSTArray_140b5a520<void*> items;    // 0x20
    };

    class BundleChildrenRequest : public CreationListRequest
    {
    public:
        BundleChildrenRequest(uint32_t type, void* owner, void* extra) throw();
        virtual ~BundleChildrenRequest() throw() {}

        MemberC_FUN_14256e890 c;
    };

}

CreationClub::BundleChildrenRequest::BundleChildrenRequest(uint32_t type, void* owner, void* extra) throw()
    : CreationListRequest(type, owner, extra)
{
}
}   // namespace f4m_140b5a520

// @f4 0x140b5a650
namespace f4m_140b5a650 {
extern "C" void __fastcall FUN_1420b9c30(void* p, void* dst, uint64_t f10);

struct _140b5a650_Tail {
    uint64_t f10;
    uint64_t f18;
};

struct _140b5a650_Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    _140b5a650_Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    _140b5a650_Obj(const _140b5a650_Obj& o);
};

_140b5a650_Obj::_140b5a650_Obj(const _140b5a650_Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        FUN_1420b9c30(p, this, a3);
    }
}
}   // namespace f4m_140b5a650

// @f4 0x140b5a710
namespace f4m_140b5a710 {
// A texture the game gives to Scaleform movies by name.  src: PC_PDB_2019 (class name)
class BSScaleformExternalTexture {
public:
    // src: PC_PDB_2019 (bound names)
    BSScaleformExternalTexture();
    ~BSScaleformExternalTexture();

    void* pad00[3];
};

// The Creation Club menu's functions.  src: PC_PDB_2019 (namespace name)
namespace CreationClub {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE {
            kFreed = 3,
        };

        // src: PC_PDB_2019 (bound name)
        DownloadedTextureData();

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };
}

// An empty texture slot, not used by anything.  src: PC_PDB_2019 0x140b5a710
CreationClub::DownloadedTextureData::DownloadedTextureData() : _Usage(kFreed), _UserCount(0), _CurrAge(0)
{
}
}   // namespace f4m_140b5a710

// @f4 0x140b5a740
namespace f4m_140b5a740 {
extern void* DAT_142d1f520[]; // ??_7GetCreationRequest@CreationClub@@6B@

void FUN_14256e890(void* member); // constructor

// src: RTTI (CreationClub::GetCreationRequest)
struct GetCreationRequest_140b5a740
{
    GetCreationRequest_140b5a740* FUN_140b5a740(uint32_t id, void* a, void* b); // constructor

    void**   vtable; // 0x00
    struct Request
    {
        void Init(uint32_t i, void* x, void* y)
        {
            a = x;
            id = i;
            tag = 0x145;
            b = y;
        }
        void*    a;   // 0x08
        uint32_t id;  // 0x10
        uint32_t tag; // 0x14
        void*    b;   // 0x18
    } request;
    void*    unk20;  // 0x20
    uint32_t unk28;  // 0x28
    uint8_t  unk2C[4];
    uint8_t  member[8]; // 0x30
};

GetCreationRequest_140b5a740* GetCreationRequest_140b5a740::FUN_140b5a740(uint32_t i, void* x, void* y)
{
    request.Init(i, x, y);
    vtable = DAT_142d1f520;
    unk20 = NULL;
    unk28 = 0;
    FUN_14256e890(member);
    return this;
}
}   // namespace f4m_140b5a740

// @f4 0x140b5a880
namespace f4m_140b5a880 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140b5a880(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140b5a880

// @f4 0x140b5a8c0
namespace f4m_140b5a8c0 {
struct CreationClub_DownloadCreationData;  // CreationClub::DownloadCreationData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CreationClub::DownloadCreationData*, BSTArrayHeapAllocator>
struct CreationClub_DownloadCreationDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b5a8c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CreationClub_DownloadCreationDataPtrArray::FUN_140b5a8c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b5a8c0

// @f4 0x140b5a900
namespace f4m_140b5a900 {
struct CreationClub_DownloadImageRequest;  // CreationClub::DownloadImageRequest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CreationClub::DownloadImageRequest*, BSTArrayHeapAllocator>
struct CreationClub_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140b5a900();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CreationClub_DownloadImageRequestPtrArray::FUN_140b5a900()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140b5a900

// @f4 0x140b5a940
namespace f4m_140b5a940 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_140b5a940(uint64_t *argument1)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  destination2 = (int64_t *)*argument1;
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 2;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140b5a940

// @f4 0x140b5a9f0
namespace f4m_140b5a9f0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_140b5a9f0(uint64_t *argument1)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  destination2 = (int64_t *)*argument1;
  if (destination2 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 3;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140b5a9f0

// @f4 0x140b5aaa0
namespace f4m_140b5aaa0 {
extern void FUN_140b5b210(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140b5aaa0(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_140b5b210(data);
                data += 0x108;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140b5aaa0

// @f4 0x140b5ab10
namespace f4m_140b5ab10 {
extern void FUN_140b5b440(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140b5ab10(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_140b5b440(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140b5ab10

// @f4 0x140b5acb0
namespace f4m_140b5acb0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140b5acb0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5acb0

// @f4 0x140b5ace0
namespace f4m_140b5ace0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140b5ace0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ace0

// @f4 0x140b5ad10
namespace f4m_140b5ad10 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140b5ad10(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ad10

// @f4 0x140b5ad40
namespace f4m_140b5ad40 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140b5ad40(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ad40

// @f4 0x140b5ad70
namespace f4m_140b5ad70 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140b5ad70(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ad70

// @f4 0x140b5ada0
namespace f4m_140b5ada0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140b5ada0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5ada0

// @f4 0x140b5add0
namespace f4m_140b5add0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_140b5add0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140b5add0

// @f4 0x140b5ae70
namespace f4m_140b5ae70 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140b5ae70();
};

void ObjectStub::FUN_140b5ae70()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5ae70

// @f4 0x140b5aec0
namespace f4m_140b5aec0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140b5aec0();
};

void ObjectStub::FUN_140b5aec0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5aec0

// @f4 0x140b5af10
namespace f4m_140b5af10 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140b5af10();
};

void ObjectStub::FUN_140b5af10()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5af10

// @f4 0x140b5af60
namespace f4m_140b5af60 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140b5af60();
};

void ObjectStub::FUN_140b5af60()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5af60

// @f4 0x140b5afb0
namespace f4m_140b5afb0 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_140b5afb0();
};

void ObjectStub::FUN_140b5afb0()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_140b5afb0
