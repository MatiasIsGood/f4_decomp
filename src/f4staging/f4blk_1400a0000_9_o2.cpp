// src/f4staging/f4blk_1400a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x1400a9140
namespace f4m_1400a9140 {
// The BSTArray constructors, called by placeholder as BSTArray.h says (not declared there yet).
void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);
void FUN_141b10d00(BSTArrayBase* a_array);

// The class's vtable. src: RTTI (??_7ExtraCulledBone@@6B@ at DAT_142c52048)
extern const void* DAT_142c52048;

// A BSTArray: its heap block and its count, each built by its own constructor.
struct ExtraArray104
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase          m_base;       // 10

	ExtraArray104* Init()
	{
		FUN_141b10fd0(&m_allocator);
		FUN_141b10d00(&m_base);
		return this;
	}
};

// ExtraCulledBone's layout: BSExtraData (vtable, next, flags, type) then a BSTArray at +0x18.
struct ExtraCulledBoneLayout
{
	const void*           m_vtable;     // 00
	void*                 m_next;       // 08
	uint16_t              m_flags;      // 10
	uint8_t               m_type;       // 12
	ExtraArray104         m_array;      // 18

	ExtraCulledBoneLayout* FUN_1400a9140();
};

// ExtraCulledBone's constructor, written out because the target must carry the FUN_ name: the BSExtraData part
// (no next, no flags, type 0xC1), the class's vtable, then the empty array.
ExtraCulledBoneLayout* ExtraCulledBoneLayout::FUN_1400a9140()
{
	m_type = 0xC1;
	m_next = 0;
	m_flags = 0;
	m_vtable = &DAT_142c52048;
	m_array.Init();
	return this;
}
}   // namespace f4m_1400a9140

// @f4 0x1400a9290
namespace f4m_1400a9290 {
struct HeapAllocator_FUN_141b10fd0 {
    HeapAllocator_FUN_141b10fd0() throw();
    void* data;
    uint32_t capacity;
};

struct ArrayBase_FUN_141b10d00 {
    ArrayBase_FUN_141b10d00() throw();
    uint32_t size;
};

struct NodeArray {
    HeapAllocator_FUN_141b10fd0 allocator;
    ArrayBase_FUN_141b10d00 base;
};

struct BSExtraData {
    BSExtraData() throw()
    {
        type = 0xcc;
        next = 0;
        flags = 0;
    }
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// src: RTTI (class name)
class ExtraFXPickNodes : public BSExtraData {
public:
    ExtraFXPickNodes() throw();
    virtual ~ExtraFXPickNodes();
    NodeArray first;
    NodeArray second;
    NodeArray third;
    NodeArray fourth;
};

ExtraFXPickNodes::ExtraFXPickNodes() throw()
{
}
}   // namespace f4m_1400a9290

// @f4 0x1400a95f0
namespace f4m_1400a95f0 {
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
class BSTArray_1400a95f0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1400a95f0() throw() {}
};
class ExtraDataBase_1400a95f0
{
public:
    explicit ExtraDataBase_1400a95f0(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual ~ExtraDataBase_1400a95f0();
    ExtraDataBase_1400a95f0* next;   // 0x08
    uint16_t flags;                  // 0x10
    uint8_t type;                    // 0x12
};
class ExtraIgnoredAttractKeywords : public ExtraDataBase_1400a95f0
{
public:
    ExtraIgnoredAttractKeywords();
    virtual ~ExtraIgnoredAttractKeywords();
    BSTArray_1400a95f0<void*> keywords;      // 0x18
};
ExtraIgnoredAttractKeywords::ExtraIgnoredAttractKeywords() : ExtraDataBase_1400a95f0(0xc8)
{
}
}   // namespace f4m_1400a95f0

// @f4 0x1400a98a0
namespace f4m_1400a98a0 {
struct MemoryManager;
struct LockKey;

struct LockData
{
    uint8_t level;
    LockKey* key;
    uint8_t flags;
    uint32_t attemptCount;

    LockData() : level(0), key(0), flags(0), attemptCount(0) {}
};

struct ExtraLock
{
    const void* vtable;

    ExtraLock* next;
    uint16_t linkFlags;
    uint8_t type;
    LockData* lock;
};

extern const void* DAT_142c52088[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, uint32_t size, uint32_t alignment, bool aligned);

ExtraLock* FUN_1400a98a0(ExtraLock* extra)
{
    extra->type = 0x2a;
    extra->vtable = DAT_142c52088;
    extra->next = 0;
    extra->linkFlags = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(LockData), 0, false);
    if (memory)
    {
        extra->lock = new (memory) LockData();
        return extra;
    }
    extra->lock = 0;
    return extra;
}
}   // namespace f4m_1400a98a0

// @f4 0x1400a9950
namespace f4m_1400a9950 {
extern uint8_t DAT_142c52748[];
void FUN_141b10d00(uint64_t);

uint64_t * FUN_1400a9950(uint64_t *argument1)

{
  *(uint8_t *)((int64_t)argument1 + 0x12) = 0xb3;
  *argument1 = (uint64_t)DAT_142c52748;
  argument1[1] = 0;
  *(uint16_t *)(argument1 + 2) = 0;
  *(uint32_t *)(argument1 + 3) = 0x80000000;
  FUN_141b10d00((uint64_t)(argument1 + 5));
  argument1[6] = 0;
  return argument1;
}
}   // namespace f4m_1400a9950

// @f4 0x1400a9db0
namespace f4m_1400a9db0 {
extern "C" char DAT_142c51fc8[];
extern "C" void FUN_1400a84e0(void* p);

struct S {
    void* vtbl;    // +0
    void* f8;      // +8
    uint16_t f10;  // +0x10
    uint8_t type;  // +0x12
    char pad[0xd]; // +0x13
};

S* FUN_1400a9db0(S* self)
{
    self->type = 0x15;
    self->f8 = nullptr;
    self->f10 = 0;
    self->vtbl = DAT_142c51fc8;
    FUN_1400a84e0((char*)self + 0x20);
    return self;
}
}   // namespace f4m_1400a9db0
