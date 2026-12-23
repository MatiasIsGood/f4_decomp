// src/f4staging/f4blk_1400a0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1400a9190
namespace f4m_1400a9190 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

namespace Workshop {
// The workshop data of a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraData : public BSExtraData {
public:
    ExtraData();

    ~ExtraData();
    void* workshop;
    BSTArray items;
    BSTArray links;
    uint32_t count;
    bool dirty;
};

// src: modding community (Buffout 4 PDB)
ExtraData::ExtraData() : BSExtraData(0xbf), workshop(0), count(0), dirty(false)
{
}
}
}   // namespace f4m_1400a9190

// @f4 0x1400a9390
namespace f4m_1400a9390 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraFollower : BSExtraData { Arr arr; ExtraFollower(); virtual ~ExtraFollower(); };
ExtraFollower::ExtraFollower() : BSExtraData(0x1d) {}
}   // namespace f4m_1400a9390

// @f4 0x1400a96b0
namespace f4m_1400a96b0 {
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&arrayBase);
    }

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

enum EXTRA_DATA_TYPE : uint8_t { kExtraKeywords = 0x0c };

class BSExtraData {
public:
    virtual ~BSExtraData();

protected:
    explicit BSExtraData(EXTRA_DATA_TYPE extraType) : next(nullptr), flags(0), type(extraType) {}

private:
    BSExtraData* next;
    uint16_t flags;
    EXTRA_DATA_TYPE type;
};

class BGSKeyword;
class ExtraKeywords : public BSExtraData {
public:
    ExtraKeywords();
    virtual ~ExtraKeywords();

private:
    struct Override {
        const BGSKeyword* keyword;
        bool disabled;
    };

    BSTArray<Override> overrides;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x1400a96b0
ExtraKeywords::ExtraKeywords() : BSExtraData(kExtraKeywords), lock(BSReadWriteLock()) {}
}   // namespace f4m_1400a96b0

// @f4 0x1400a9710
namespace f4m_1400a9710 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraLargeRefOwnerCells : BSExtraData { Arr arr; ExtraLargeRefOwnerCells(); virtual ~ExtraLargeRefOwnerCells(); };
ExtraLargeRefOwnerCells::ExtraLargeRefOwnerCells() : BSExtraData(0xa5) {}
}   // namespace f4m_1400a9710

// @f4 0x1400a9a50
namespace f4m_1400a9a50 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraObjectBreakable : BSExtraData { Arr arr; ExtraObjectBreakable(); virtual ~ExtraObjectBreakable(); };
ExtraObjectBreakable::ExtraObjectBreakable() : BSExtraData(0xc6) {}
}   // namespace f4m_1400a9a50

// @f4 0x1400a9af0
namespace f4m_1400a9af0 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};
void FUN_141b41ca0(void*);
struct Unk { void* p; Unk() { FUN_141b41ca0(this); } };
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraObjectSavedDynamicIdles : BSExtraData { Arr arr; Unk u; ExtraObjectSavedDynamicIdles(); virtual ~ExtraObjectSavedDynamicIdles(); };
ExtraObjectSavedDynamicIdles::ExtraObjectSavedDynamicIdles() : BSExtraData(0xc7) {}
}   // namespace f4m_1400a9af0

// @f4 0x1400a9b40
namespace f4m_1400a9b40 {
// ExtraObjectSavedUnrecoverableSubgraphs's constructor: an extra-data entry of type 0xd1 holding three empty
// small arrays (their inline storage flagged in use).
// src: RTTI (??_7ExtraObjectSavedUnrecoverableSubgraphs@@6B@)

class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), unk10(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

void FUN_141b10d00(BSTArrayBase* base);   // BSTArrayBase's constructor

// A small array's allocator: the capacity word (high bit set while the inline buffer is used), then the buffer.
template <uint32_t Count>
struct SmallAllocator1400a9b40 {
    SmallAllocator1400a9b40() : capacity(0x80000000) {}

    uint32_t capacity;
    uint32_t pad04;
    void* buffer[Count];
};

template <uint32_t Count>
struct SmallArray1400a9b40 {
    SmallArray1400a9b40() { FUN_141b10d00(&base); }

    SmallAllocator1400a9b40<Count> allocator;
    BSTArrayBase base;
};

class ExtraObjectSavedUnrecoverableSubgraphs : public BSExtraData {
public:
    ExtraObjectSavedUnrecoverableSubgraphs();

    SmallArray1400a9b40<14> unk18;
    SmallArray1400a9b40<1> unk98;
    SmallArray1400a9b40<14> unkb0;
};

ExtraObjectSavedUnrecoverableSubgraphs::ExtraObjectSavedUnrecoverableSubgraphs() : BSExtraData(0xd1)
{
}
}   // namespace f4m_1400a9b40

// @f4 0x1400a9cd0
namespace f4m_1400a9cd0 {
class BSExtraData {
public:
  virtual ~BSExtraData();

protected:
  explicit BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
  BSExtraData *next;
  uint16_t flags;
  uint8_t type;
};
class ExtraPoison : public BSExtraData {
public:
  ExtraPoison(void *poison, uint32_t count);
  uint32_t count;
  void *poison;
};
extern void FUN_1400bc470(ExtraPoison *extra, void *poison);

// src: RTTI ExtraPoison and the extra-data type tag.
ExtraPoison::ExtraPoison(void *poison, uint32_t count)
    : BSExtraData(0x3E), count(count), poison(0) {
  FUN_1400bc470(this, poison);
}
}   // namespace f4m_1400a9cd0

// @f4 0x1400a9d60
namespace f4m_1400a9d60 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPowerLinks : BSExtraData { Arr arr; ExtraPowerLinks(); virtual ~ExtraPowerLinks(); };
ExtraPowerLinks::ExtraPowerLinks() : BSExtraData(0xd0) {}
}   // namespace f4m_1400a9d60

// @f4 0x1400a9fa0
namespace f4m_1400a9fa0 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraReflectedRefs : BSExtraData { Arr arr; ExtraReflectedRefs(); virtual ~ExtraReflectedRefs(); };
ExtraReflectedRefs::ExtraReflectedRefs() : BSExtraData(0x61) {}
}   // namespace f4m_1400a9fa0

// @f4 0x1400a9ff0
namespace f4m_1400a9ff0 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
struct A1 : BSTArrayHeapAllocator { A1() { FUN_141b10fd0(this); } };
struct B1 : BSTArrayBase { B1() { FUN_141b10d00(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraReflectorRefs : BSExtraData { Arr arr; ExtraReflectorRefs(); virtual ~ExtraReflectorRefs(); };
ExtraReflectorRefs::ExtraReflectorRefs() : BSExtraData(0x62) {}
}   // namespace f4m_1400a9ff0
