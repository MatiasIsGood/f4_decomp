// src/f4staging/f4blk_140b50000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140b57500
namespace f4m_140b57500 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b57500(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b57500

// @f4 0x140b57580
namespace f4m_140b57580 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b57580(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b57580

// @f4 0x140b57610
namespace f4m_140b57610 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b57610(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b57610

// @f4 0x140b57630
namespace f4m_140b57630 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b57630(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b57630

// @f4 0x140b57680
namespace f4m_140b57680 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b57680(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b57680

// @f4 0x140b576d0
namespace f4m_140b576d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b576d0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b576d0

// @f4 0x140b57c90
namespace f4m_140b57c90 {
// FUN_140b57c90: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Item
{
public:
    virtual ~Item();
};

struct ItemArray
{
    Item** begin() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    void FUN_140b57c90(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::FUN_140b57c90(bool release)
{
    for (Item* item : *this)
        delete item;
    if (allocator.data)
    {
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140b57c90

// @f4 0x140b57d20
namespace f4m_140b57d20 {
struct FUN_140b57d20_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140b58640(FUN_140b57d20_Array* array, void* scratch);

// Destroys the elements, then clears the array, freeing its storage when requested.
void FUN_140b57d20(FUN_140b57d20_Array* array, bool release)
{
    void* scratch;
    FUN_140b58640(array, &scratch);
    if (array->allocator.data) {
        if (release) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140b57d20

// @f4 0x140b57dc0
namespace f4m_140b57dc0 {
template<class Char, int MaxLength> class DynamicMemoryManagementPol {};

template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
    void FUN_140044040(const Char*, unsigned) throw();
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        FUN_140044040(other.pString ? other.pString : "", 0);
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140b57dc0
void BSTArray<String, BSTArrayHeapAllocator>::ConstructItems<const String&>(
    unsigned aiStartIndex, unsigned aiCount, const String& aP0)
{
    String* next = static_cast<String*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) String(aP0);
}
}   // namespace f4m_140b57dc0

// @f4 0x140b57e40
namespace f4m_140b57e40 {
template<class Char, int MaxLength> class DynamicMemoryManagementPol {};

template<class Char, int MaxLength, template<class, int> class Policy>
class BSStringT : public Policy<Char, MaxLength> {
    Char* pString;
    unsigned short sLen, sMaxLen;
    void FUN_140044040(const Char*, unsigned) throw();
public:
    BSStringT(const BSStringT& other) : pString(0), sLen(0), sMaxLen(0) {
        FUN_140044040(other.pString ? other.pString : "", 0);
    }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

namespace BSPlatform {
class BNetImage {
    String imageName;
    unsigned __int64 imageData;
};
}

using BSPlatform::BNetImage;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140b57e40
void BSTArray<BNetImage, BSTArrayHeapAllocator>::ConstructItems<const BNetImage&>(
    unsigned aiStartIndex, unsigned aiCount, const BNetImage& aP0)
{
    BNetImage* next = static_cast<BNetImage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BNetImage(aP0);
}
}   // namespace f4m_140b57e40

// @f4 0x140b57ec0
namespace f4m_140b57ec0 {
struct CreationText {
  char *data;
  unsigned short length, capacity;
  void FUN_140044040(const char *value, unsigned length);
  CreationText(const CreationText &other) throw()
      : data(0), length(0), capacity(0) {
    FUN_140044040(other.data ? other.data : "", 0);
  }
};

struct CreationFileList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void FUN_140b59cf0(const CreationFileList &other);
  CreationFileList(const CreationFileList &other) throw() {
    FUN_140b59cf0(other);
  }
};
struct CreationCategoryList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void FUN_140b59bb0(const CreationCategoryList &other);
  CreationCategoryList(const CreationCategoryList &other) throw() {
    FUN_140b59bb0(other);
  }
};

namespace BSPlatform {
struct BSCreation {
  unsigned char owned, installed, enabled;
  CreationText title, description, author, identifier, thumbnail;
  unsigned __int64 contentID;
  CreationFileList files;
  unsigned revision;
  CreationCategoryList categories;
  CreationText platform;
  unsigned rating, ratingCount;
  CreationText displayPrice;
  unsigned char available, featured;
  CreationText version;
  unsigned size, price, credits;
  unsigned __int64 published;
  unsigned char status;
  unsigned flags;
  unsigned __int64 created, modified;
};
} // namespace BSPlatform

void FUN_140b57ec0(BSTArrayHeapAllocator &storage, unsigned index,
                   unsigned count, const BSPlatform::BSCreation &source) {
  BSPlatform::BSCreation *element =
      static_cast<BSPlatform::BSCreation *>(storage.data) + index;
  for (unsigned i = 0; i < count; ++i, ++element)
    new (element) BSPlatform::BSCreation(source);
}
}   // namespace f4m_140b57ec0
