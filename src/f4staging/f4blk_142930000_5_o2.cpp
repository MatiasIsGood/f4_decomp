// src/f4staging/f4blk_142930000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1429359e0
namespace f4m_1429359e0 {
void FUN_142935a50(void* apThis);

void* FUN_1429359e0(void* apThis)
{
	FUN_142935a50(apThis);
	return apThis;
}
}   // namespace f4m_1429359e0

// @f4 0x142935a00
namespace f4m_142935a00 {
void FUN_142935b10(void* apThis);

void* FUN_142935a00(void* apThis)
{
	FUN_142935b10(apThis);
	return apThis;
}
}   // namespace f4m_142935a00

// @f4 0x142935a20
namespace f4m_142935a20 {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* FUN_142935a20();
};

void FUN_141b10d00(Member* member);

// Starts empty and constructs the member.
Holder* Holder::FUN_142935a20()
{
    first = 0;
    second = 0;
    count = 0;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_142935a20

// @f4 0x142935ba0
namespace f4m_142935ba0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_142935ba0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_142935ba0

// @f4 0x142935bd0
namespace f4m_142935bd0 {
void FUN_141b10d00(void* pThis);
void FUN_141b10fd0(void* pThis);

// The heap block base of the array, constructed first and destroyed if a later base throws.
struct ArrayHeapGuard : BSTArrayHeapAllocator
{
    __forceinline ArrayHeapGuard() { FUN_141b10fd0(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { FUN_141b10d00(this); }
};

template <class T>
class CSArray : public ArrayHeapGuard, public ArrayBaseGuard
{
public:
    CSArray() {}
};

// src: PC_PDB_2019 0x142935bd0
template class CSArray<unsigned int>;
}   // namespace f4m_142935bd0

// @f4 0x142935c00
namespace f4m_142935c00 {
void FUN_141b10d00(void* pThis);
void FUN_141b10fd0(void* pThis);

// The heap block base of the array, constructed first and destroyed if a later base throws.
struct ArrayHeapGuard : BSTArrayHeapAllocator
{
    __forceinline ArrayHeapGuard() { FUN_141b10fd0(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { FUN_141b10d00(this); }
};

template <class T>
class CSArrayCopy : public ArrayHeapGuard, public ArrayBaseGuard
{
public:
    CSArrayCopy() {}
};

// src: PC_PDB_2019 0x142935c00
template class CSArrayCopy<unsigned int>;
}   // namespace f4m_142935c00

// @f4 0x142935c70
namespace f4m_142935c70 {
// src: PC_PDB_2019 0x142935c70


// Constructor: it runs the shared base constructor, marks the object's state byte, builds the
// element-count and heap allocator of the array member, then clears the state byte.  Neither
// BSTArrayBase constructor is declared in include/BSTArray.h yet, so both are called by
// placeholder, as that header asks.

void FUN_141b41ca0(void* apThis);        // shared base constructor

struct BaseCtor_142935c70
{
	void FUN_141b41ca0();

	unsigned char m_auPad00[0x08];
	unsigned char m_ucState;      // +0x08
	unsigned char m_auPad09[0x07];

	BaseCtor_142935c70()
	{
		FUN_141b41ca0();
		m_ucState = 2;
	}
	~BaseCtor_142935c70();     // the base is destructible, so the object needs a cleanup frame
};

struct ArrayCountCtor_142935c70
{
	void FUN_141b10fd0();
	int m_iSize;       // +0x00
	int m_iCapacity;   // +0x04
	int m_auPad0[2];   // +0x08
	ArrayCountCtor_142935c70() { FUN_141b10fd0(); }
	~ArrayCountCtor_142935c70();   // destructible: the array member needs its address for cleanup
};

struct HeapCtor_142935c70
{
	void FUN_141b10d00();
	void*        m_pData;      // +0x00
	unsigned int m_iCapacity;  // +0x08
	unsigned int m_uiPad;      // +0x0c
	HeapCtor_142935c70() { FUN_141b10d00(); }
};

struct ArrayPair_142935c70
{
	ArrayCountCtor_142935c70 m_count;   // +0x00
	HeapCtor_142935c70       m_alloc;   // +0x10
};

class C_142935c70 : public BaseCtor_142935c70
{
public:
	C_142935c70();

	ArrayPair_142935c70 m_arr;        // +0x10
};

C_142935c70::C_142935c70()
{
	m_ucState = 0;
}
}   // namespace f4m_142935c70

// @f4 0x142935d00
namespace f4m_142935d00 {
struct Object_142935d00 {
    char pad00[8];
    uint8_t kind;  // 08
};
void FUN_141b41ca0(Object_142935d00* object);

// Initializes through FUN_141b41ca0 and sets the kind at +8 to 2.
Object_142935d00* FUN_142935d00(Object_142935d00* object)
{
    FUN_141b41ca0(object);
    object->kind = 2;
    return object;
}
}   // namespace f4m_142935d00

// @f4 0x142935d20
namespace f4m_142935d20 {
// src: PC_PDB_2019 0x142935d20


// Constructor: it runs the shared base constructor, marks the object's state byte, builds the
// element-count and heap allocator of the array member, then clears the state byte.  Neither
// BSTArrayBase constructor is declared in include/BSTArray.h yet, so both are called by
// placeholder, as that header asks.

void FUN_141b41ca0(void* apThis);        // shared base constructor

struct BaseCtor_142935d20
{
	void FUN_141b41ca0();

	unsigned char m_auPad00[0x08];
	unsigned char m_ucState;      // +0x08
	unsigned char m_auPad09[0x0f];

	BaseCtor_142935d20()
	{
		FUN_141b41ca0();
		m_ucState = 2;
	}
	~BaseCtor_142935d20();     // the base is destructible, so the object needs a cleanup frame
};

struct ArrayCountCtor_142935d20
{
	void FUN_141b10fd0();
	int m_iSize;       // +0x00
	int m_iCapacity;   // +0x04
	int m_auPad0[2];   // +0x08
	ArrayCountCtor_142935d20() { FUN_141b10fd0(); }
	~ArrayCountCtor_142935d20();   // destructible: the array member needs its address for cleanup
};

struct HeapCtor_142935d20
{
	void FUN_141b10d00();
	void*        m_pData;      // +0x00
	unsigned int m_iCapacity;  // +0x08
	unsigned int m_uiPad;      // +0x0c
	HeapCtor_142935d20() { FUN_141b10d00(); }
};

struct ArrayPair_142935d20
{
	ArrayCountCtor_142935d20 m_count;   // +0x00
	HeapCtor_142935d20       m_alloc;   // +0x10
};

class C_142935d20 : public BaseCtor_142935d20
{
public:
	C_142935d20();

	ArrayPair_142935d20 m_arr;        // +0x18
};

C_142935d20::C_142935d20()
{
	m_ucState = 1;
}
}   // namespace f4m_142935d20

// @f4 0x142935d80
namespace f4m_142935d80 {
// src: PC_PDB_2019 0x142935d80


// BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray<FR2Vect3TC<float> >()
// TriFileIO.obj
//
// The array's destructor: free the allocator's block (clearing the element count), then run the
// shared BSTArrayBase destructor.  Neither callee is declared in include/BSTArray.h yet, so both are
// called by placeholder, exactly as the header asks.

void FUN_141b114b0(void* apAllocator);   // BSScrapArrayAllocator::Deallocate
void FUN_141b10fc0(void* apBase);        // BSTArrayBase destructor

// The element count and the code every element type shares.  Its destructor is declared here and
// defined inline so that the array's own destructor runs it as a subobject destruction.
struct BSTArrayBaseStub
{
	void FUN_141b10fc0();   // BSTArrayBase destructor (0x141b10fc0)

	int m_iSize;      // +0x18
	int m_iCapacity;  // +0x1c

	~BSTArrayBaseStub() { FUN_141b10fc0(); }
};

class BSScrapArray
{
public:
	~BSScrapArray();

	unsigned char    m_auPad00[0x08];
	void*            m_pBlock;   // +0x08
	unsigned char    m_auPad10[0x08];
	BSTArrayBaseStub m_base;     // +0x18
};

BSScrapArray::~BSScrapArray()
{
	if (m_pBlock)
	{
		FUN_141b114b0(this);
		m_base.m_iSize = 0;
	}
}
}   // namespace f4m_142935d80

// @f4 0x142935dc0
namespace f4m_142935dc0 {
struct BSTArrayBase_FUN_141b10fc0 : BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0();
};

template <class T>
class FR2Vect3TC
{
public:
    T x, y, z;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    ~BSScrapArray();

    BSTArrayBase_FUN_141b10fc0 base;    // 0x18
};

// src: PC_PDB_2019 0x142935dc0
template <>
BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray()
{
    if (data)
    {
        Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_142935dc0

// @f4 0x142935e00
namespace f4m_142935e00 {
// src: PC_PDB_2019 0x142935e00


// BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray<FR2Vect3TC<float> >() twin at 0x142935e00.
// Frees the allocator's block (clearing the element count), then runs the shared element-count
// destructor.  Neither callee is declared in include/BSTArray.h yet, so both are called by
// placeholder, as that header asks.

void FUN_141b114b0(void* apAllocator);   // BSScrapArrayAllocator::Deallocate

struct BSTArrayBaseStub_142935e00
{
	void FUN_141b10fc0();   // BSTArrayBase destructor (0x141b10fc0)

	int m_iSize;      // +0x18
	int m_iCapacity;  // +0x1c

	~BSTArrayBaseStub_142935e00() { FUN_141b10fc0(); }
};

class BSScrapArray_142935e00
{
public:
	~BSScrapArray_142935e00();

	unsigned char              m_auPad00[0x08];
	void*                      m_pBlock;   // +0x08
	unsigned char              m_auPad10[0x08];
	BSTArrayBaseStub_142935e00 m_base;     // +0x18
};

BSScrapArray_142935e00::~BSScrapArray_142935e00()
{
	if (m_pBlock)
	{
		FUN_141b114b0(this);
		m_base.m_iSize = 0;
	}
}
}   // namespace f4m_142935e00

// @f4 0x142935ef0
namespace f4m_142935ef0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142935ef0(bool enable);
};

void NiCamera::FUN_142935ef0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142935ef0

// @f4 0x142935f20
namespace f4m_142935f20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_142935f20(bool enable);
};

void NiCamera::FUN_142935f20(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_142935f20

// @f4 0x142935f70
namespace f4m_142935f70 {
void FUN_141b41ca0(void* name);
void FUN_141b10fd0(void* allocator);
void FUN_141b10d00(void* base);

// Interned name handle.
struct MorphName {
    MorphName() { FUN_141b41ca0(this); }
    void* entry;
};

// Heap block of a morph's vertex array.
struct MorphAllocator : BSTArrayHeapAllocator {
    MorphAllocator() { FUN_141b10fd0(this); }
    ~MorphAllocator();
};

// Element count of a morph's vertex array.
struct MorphCount : BSTArrayBase {
    MorphCount() { FUN_141b10d00(this); }
    ~MorphCount();
};

// Vertex offsets of one morph.
struct MorphVertexArray : MorphAllocator, MorphCount {
};

// One difference morph read from a tri file.
struct MorphHead {
    MorphHead() : state(2) {}
    ~MorphHead();

    MorphName name;
    uint8_t state;
};

struct FffTriDiffMorphS : MorphHead {
    FffTriDiffMorphS() { state = 0; }

    MorphVertexArray vertices;
    float scale;
    uint32_t vertexCount;
    void* vertexIndices;
};

// Array of difference morphs.
struct FffTriDiffMorphArray : MorphAllocator, MorphCount {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x142935f70
void FffTriDiffMorphArray::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    FffTriDiffMorphS* ploc = static_cast<FffTriDiffMorphS*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        new (ploc) FffTriDiffMorphS;
        ++ploc;
    }
}
}   // namespace f4m_142935f70
