// src/f4staging/f4blk_140230000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>

// @f4 0x1402350a0
namespace f4m_1402350a0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1402350a0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402350a0

// @f4 0x140235140
namespace f4m_140235140 {
void FUN_141b10d00(void*);

void* FUN_140235140(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_140235140

// @f4 0x1402359f0
namespace f4m_1402359f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hknpShapeInstance {
    uint8_t data[0x80];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpShapeInstance>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpShapeInstance>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1402359f0

// @f4 0x140235a70
namespace f4m_140235a70 {
// Lifo allocator state.  src: PDB 1.10.155
struct hkLifoAllocator
{
    char  pad0[0x10];
    int   m_slabSize;  // +0x10
    char  pad14[4];
    char* m_cur;       // +0x18
    char* m_end;       // +0x20
};

// Array element type (32 bytes).  src: PDB 1.10.155
struct hkAabb
{
    char data[0x20];
};

// Local array with inline storage from the thread's lifo allocator.  src: PDB 1.10.155
struct hkLocalArray_hkAabb
{
    hkAabb* m_data;          // +0x00
    int     m_size;          // +0x08
    int     m_capacityAndFlags; // +0x0c
    hkAabb* m_localMemory;   // +0x10
    int     m_initialCapacity; // +0x18

    hkLocalArray_hkAabb* FUN_140235a70(int capacity);
};

extern unsigned DAT_145b02960;  // hkMemoryRouter::s_memoryRouter.m_slotID  src: PDB 1.10.155
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);

hkAabb* FUN_141506f20(hkLifoAllocator* allocator, int sizeInBytes, char* current);  // allocateFromNewSlab  src: PDB 1.10.155

hkLocalArray_hkAabb* hkLocalArray_hkAabb::FUN_140235a70(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = nullptr;
    m_size = 0;

    hkAabb* current = nullptr;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
        current = (hkAabb*)allocator->m_cur;
        int sizeInBytes = (32 * capacity + 127) & 0xFFFFFF80;
        char* newCurrent = (char*)current + sizeInBytes;
        if (sizeInBytes > allocator->m_slabSize || newCurrent > allocator->m_end)
            current = (hkAabb*)FUN_141506f20(allocator, sizeInBytes, newCurrent);
        else
            allocator->m_cur = newCurrent;
    }
    m_data = current;
    m_localMemory = current;
    m_capacityAndFlags = capacity | 0x80000000;
    return this;
}
}   // namespace f4m_140235a70

// @f4 0x140235ba0
namespace f4m_140235ba0 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    uint8_t pad66[0x2];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    void* __restrict m78; // +0x78
    unsigned char m80; // +0x80
    uint8_t pad81[0xf];
    void* m90; // +0x90
    void* m98; // +0x98
};


extern __m128 DAT_143828670;
extern unsigned char DAT_142c4a7d8[];
extern unsigned char DAT_142c4a818[];
extern unsigned char DAT_142c65b68[];

Object* FUN_140235ba0(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = DAT_142c4a7d8;
    apArg1->m8 = 0;
    apArg1->m10 = DAT_143828670;
    apArg1->m0 = DAT_142c4a818;
    apArg1->m78 = 0;
    (&apArg1->m40)[0] = 0x7f7fffee;
    apArg1->m20 = _mm_setzero_ps();
    apArg1->m30 = _mm_setzero_ps();
    (&apArg1->m48)[0] = 0x7fffffff;
    apArg1->m50 = 0xffffffff;
    (&apArg1->m4c)[0] = 0xffff;
    apArg1->m54 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0x7fffffff;
    apArg1->m68 = 0xffffffff;
    (&apArg1->m64)[0] = 0xffff;
    apArg1->m6c = 0;
    apArg1->m70 = 0;
    apArg1->m10 = DAT_143828670;
    (&apArg1->m78)[0] = 0;
    apArg1->m20 = _mm_setzero_ps();
    (&apArg1->m40)[0] = 0x7f7fffee;
    apArg1->m30 = _mm_setzero_ps();
    (&apArg1->m48)[0] = 0x7fffffff;
    apArg1->m50 = 0xffffffff;
    (&apArg1->m4c)[0] = 0xffff;
    apArg1->m54 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0x7fffffff;
    apArg1->m68 = 0xffffffff;
    (&apArg1->m64)[0] = 0xffff;
    apArg1->m6c = 0;
    apArg1->m70 = 0;
    apArg1->m80 = 0;
    (&apArg1->m8)[0] |= 1;
    apArg1->m90 = apArg3;
    (&apArg1->m0)[0] = DAT_142c65b68;
    (&apArg1->m98)[0] = apArg2;
    return apArg1;
}
}   // namespace f4m_140235ba0

// @f4 0x140235c90
namespace f4m_140235c90 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140235c90(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140235c90

// @f4 0x140235ca0
namespace f4m_140235ca0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140235ca0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140235ca0

// @f4 0x140235cb0
namespace f4m_140235cb0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140235cb0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140235cb0

// @f4 0x140235cc0
namespace f4m_140235cc0 {
// A pair of 32-bit values at +0x0 and +0x4.
struct IntPair_140235cc0
{
	int m_first;   // 00
	int m_second;  // 04

	IntPair_140235cc0* FUN_140235cc0(int a_first, int a_second);
};

// Sets both values and returns the pair.
IntPair_140235cc0* IntPair_140235cc0::FUN_140235cc0(int a_first, int a_second)
{
	m_first = a_first;
	m_second = a_second;
	return this;
}
}   // namespace f4m_140235cc0

// @f4 0x140235cd0
namespace f4m_140235cd0 {
struct Object
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};


Object* FUN_140235cd0(Object* apThis)
{
	apThis->u0 = 0xffff;
	apThis->u4 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_140235cd0

// @f4 0x140235cf0
namespace f4m_140235cf0 {
extern uint32_t DAT_1438cce04; // the default value

struct Object_140235cf0
{
    Object_140235cf0* FUN_140235cf0();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object_140235cf0* Object_140235cf0::FUN_140235cf0()
{
    value = DAT_1438cce04;
    return this;
}
}   // namespace f4m_140235cf0

// @f4 0x140235d00
namespace f4m_140235d00 {
extern uint32_t DAT_1438cce04;
struct DefaultedRecord { uint32_t identifier; uint32_t value; uint32_t flags; };
DefaultedRecord *FUN_140235d00(DefaultedRecord *record, const uint32_t *identifier) {
  record->identifier = *identifier; record->value = DAT_1438cce04; uint32_t *f = &record->flags; *f = 0;
  return record;
}
}   // namespace f4m_140235d00

// @f4 0x140235d20
namespace f4m_140235d20 {
// addr: 0x140235d20
// src: public symbol name, PC_PDB_2019 0x140235d20 (Workshop::ForwardCastCollector::ForwardCastCollector, param arWorld)

extern void* DAT_142c4a7d8[];            // hknpCollisionQueryCollector vftable
extern void* DAT_142c4a818[];            // hknpClosestHitCollector vftable
extern void* DAT_142c66128[];            // Workshop::ForwardCastCollector vftable
extern "C" const __m128 DAT_143828670;   // early out hit fraction reset value

struct hknpBSWorld_140235d20;

struct hknpBodyInfo_140235d20
{
    uint32_t bodyId[1];       // 0x00
    uint16_t shapeTag[1];     // 0x04
    uint32_t shapeKey;        // 0x08
    uint32_t filterInfo;      // 0x0c
    void* userData;           // 0x10
};

struct hknpCollisionResult_140235d20
{
    __m128 position;                      // 0x00
    __m128 normal;                        // 0x10
    float fraction;                       // 0x20
    hknpBodyInfo_140235d20 queryBodyInfo; // 0x28
    hknpBodyInfo_140235d20 hitBodyInfo;   // 0x40
    void* hitResult;                      // 0x58

    void clear()
    {
        hitResult = 0;
        position = _mm_setzero_ps();
        fraction = 3.402820018375656e+38f;
        normal = _mm_setzero_ps();
        queryBodyInfo.bodyId[0] = 0x7fffffff;
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.shapeTag[0] = 0xffff;
        queryBodyInfo.filterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId[0] = 0x7fffffff;
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.shapeTag[0] = 0xffff;
        hitBodyInfo.filterInfo = 0;
        hitBodyInfo.userData = 0;
    }
};

struct hkBool_140235d20
{
    char value;

    hkBool_140235d20& operator=(bool aValue)
    {
        value = aValue;
        return *this;
    }
};

struct ForwardCastCollector_140235d20
{
    void* vftable;                              // 0x00
    uint32_t hints;                             // 0x08
    __m128 earlyOutHitFraction;                 // 0x10
    hknpCollisionResult_140235d20 hit;          // 0x20
    hkBool_140235d20 hasHit;                    // 0x80
    uint8_t pad81[0x90 - 0x81];
    const hknpBSWorld_140235d20* pPhysicsWorld; // 0x90

    void reset()
    {
        earlyOutHitFraction = DAT_143828670;
        hit.clear();
        hasHit = false;
    }

    ForwardCastCollector_140235d20* FUN_140235d20(const hknpBSWorld_140235d20& arWorld);
};

ForwardCastCollector_140235d20* ForwardCastCollector_140235d20::FUN_140235d20(const hknpBSWorld_140235d20& arWorld)
{
    vftable = DAT_142c4a7d8;
    hints = 0;
    earlyOutHitFraction = DAT_143828670;
    vftable = DAT_142c4a818;
    hit.clear();
    reset();
    vftable = DAT_142c66128;
    pPhysicsWorld = &arWorld;
    return this;
}
}   // namespace f4m_140235d20

// @f4 0x140235e10
namespace f4m_140235e10 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140235e10 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140235e10* FUN_140235e10();
};

extern void FUN_141b10d00(void*);

Cls140235e10* Cls140235e10::FUN_140235e10()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140235e10

// @f4 0x140235e80
namespace f4m_140235e80 {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

class TESObjectREFR;

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct RefArray {
    RefArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

class NiPoint3 {
public:
    NiPoint3() {}

    float x;
    float y;
    float z;
};

struct hknpBodyId {
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}

    uint32_t m_serialAndIndex;
};

namespace Workshop {

struct GroundInfo {
    GroundInfo();

    RefArray SupportingRefsA;            // 00
    NiPoint3 ForwardClampPosWS;          // 18
    TESObjectREFR* pSettledRef;          // 28
    TESObjectREFR* pCeilingRef;          // 30
    float GroundHeight;                  // 38
    float GroundHeightAtCenter;          // 3C
    float CeilingHeight;                 // 40
    float DepthSunk;                     // 44
    float BoundHeight;                   // 48
    float BoundMaxZ;                     // 4C
    hknpBodyId SettledBody;              // 50
    hknpBodyId CeilingBody;              // 54
    bool SinkValid;                      // 58
    bool IsGround;                       // 59
    bool Unsupported;                    // 5A
    bool Intersects;                     // 5B
};

// src: PC_PDB_2019 0x140235e80
GroundInfo::GroundInfo()
    : pSettledRef(0), pCeilingRef(0), GroundHeight(-FLT_MAX), GroundHeightAtCenter(-FLT_MAX), CeilingHeight(-FLT_MAX),
      DepthSunk(-FLT_MAX), BoundHeight(0.0f), BoundMaxZ(0.0f), SinkValid(true), IsGround(false), Unsupported(false),
      Intersects(false)
{
}

}
}   // namespace f4m_140235e80

// @f4 0x140235ee0
namespace f4m_140235ee0 {
struct GroundIntersectCollector;

struct GroundIntersectCollector
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    __m128 m10;
    __m128 m20;
    __m128 m30;
    int m40;
    uint8_t pad44[0x4];
    int m48;
    unsigned short m4c;
    uint8_t pad4e[0x2];
    unsigned int m50;
    int m54;
    void* m58;
    int m60;
    unsigned short m64;
    uint8_t pad66[0x2];
    unsigned int m68;
    int m6c;
    void* m70;
    void* m78;
    unsigned char m80;
    uint8_t pad81[0xf];
    void* m90;
    void* m98;
};

extern __m128 DAT_143828670;
extern unsigned char DAT_142c4a7d8[];
extern unsigned char DAT_142c4a818[];
extern unsigned char DAT_142c66228[];

GroundIntersectCollector* FUN_140235ee0(GroundIntersectCollector* apThis, void* arWorld, void* apIgnore)
{
    apThis->m0 = DAT_142c4a7d8;
    apThis->m8 = 0;
    apThis->m10 = DAT_143828670;
    apThis->m0 = DAT_142c4a818;
    apThis->m78 = 0;
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m20 = _mm_setzero_ps();
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m10 = DAT_143828670;
    (&apThis->m78)[0] = 0;
    apThis->m20 = _mm_setzero_ps();
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m80 = 0;
    (&apThis->m8)[0] |= 1;
    (&apThis->m90)[0] = arWorld;
    (&apThis->m0)[0] = DAT_142c66228;
    (&apThis->m98)[0] = apIgnore;
    return apThis;
}
}   // namespace f4m_140235ee0

// @f4 0x140235fd0
namespace f4m_140235fd0 {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char DAT_142c632e0;
Obj* FUN_140235fd0(Obj* self, void* v) { self->m_arg = v; self->m_vt = &DAT_142c632e0; return self; }
}   // namespace f4m_140235fd0

// @f4 0x140235ff0
namespace f4m_140235ff0 {
extern void* DAT_142c632f8[];

void** FUN_140235ff0(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_142c632f8;
	return apThis;
}
}   // namespace f4m_140235ff0
