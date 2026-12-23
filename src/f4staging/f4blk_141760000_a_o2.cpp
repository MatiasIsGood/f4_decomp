// src/f4staging/f4blk_141760000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x14176a030
namespace f4m_14176a030 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14176a030(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14176a030

// @f4 0x14176a090
namespace f4m_14176a090 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    uint8_t pad50[0x8];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    uint8_t pad78[0x8];
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    uint8_t pad98[0x10];
    void* ma8; // +0xa8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

void FUN_14176a480();
void FUN_14176a4f0();
void FUN_1418ea9b0();
void FUN_1418eab50();
void FUN_1418eb170();
void FUN_1418eb9f0();

Object* FUN_14176a090(Object* apArg1)
{
    apArg1->m0 = 0x70;
    Object2* cur = (Object2*)&apArg1->m10;
    __int64 cur2 = 5;
    do
    {
        ((Object2*)((uint8_t*)cur - 0x8))->m0 = (void*)FUN_14176a480;
        ((Object2*)((uint8_t*)cur - 0x8))->m8 = (void*)FUN_14176a480;
        ((Object2*)((uint8_t*)cur - 0x8))->m10 = (void*)FUN_14176a480;
        ((Object2*)((uint8_t*)cur - 0x8))->m18 = (void*)FUN_14176a480;
        ((Object2*)((uint8_t*)cur - 0x8))->m20 = (void*)FUN_14176a480;
        cur = (Object2*)((uint8_t*)cur + 0x28);
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    apArg1->m8 = (void*)FUN_14176a4f0;
    apArg1->m10 = (void*)FUN_14176a4f0;
    apArg1->m30 = (void*)FUN_14176a4f0;
    apArg1->m18 = (void*)FUN_14176a4f0;
    apArg1->m58 = (void*)FUN_14176a4f0;
    apArg1->m20 = (void*)FUN_14176a4f0;
    apArg1->m80 = (void*)FUN_14176a4f0;
    apArg1->m28 = (void*)FUN_14176a4f0;
    apArg1->ma8 = (void*)FUN_14176a4f0;
    apArg1->m38 = (void*)FUN_1418eb170;
    apArg1->m40 = (void*)FUN_1418ea9b0;
    apArg1->m60 = (void*)FUN_1418ea9b0;
    apArg1->m68 = (void*)FUN_1418eab50;
    apArg1->m48 = (void*)FUN_1418eb9f0;
    apArg1->m88 = (void*)FUN_1418eb9f0;
    apArg1->m70 = (void*)FUN_1418eb9f0;
    apArg1->m90 = (void*)FUN_1418eb9f0;
    return apArg1;
}
}   // namespace f4m_14176a090

// @f4 0x14176a150
namespace f4m_14176a150 {
class hknpThreadSafetyCheck {
public:
  struct Accessor {
    hknpThreadSafetyCheck &owner;
    Accessor(hknpThreadSafetyCheck &check) : owner(check) {
      owner.acquireReadAccess();
    }
    ~Accessor() { owner.releaseReadAccess(); }
  };
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
};
struct hknpBodyIdPair {
  hknpBodyId m_bodyA, m_bodyB;
};

class hknpShape {
public:
  char referenceState[16];
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits;
  unsigned char m_dispatchType;
};

class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id, m_nextAttachedBodyId;
  unsigned m_motionId, m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  hkHalf m_radiusOfComCenteredBoundingSphere;
  unsigned char m_spuFlags, m_shapeSizeDiv16;
  hkPackedUnitVector<4> m_motionToBodyRotation;
  hkUlong m_userData;
};

class hknpMaterial {
public:
  const char *m_name;
  unsigned m_isExclusive, m_flags;
  unsigned char m_triggerType;
  char contactProperties[63];
};

class hknpMaterialLibrary {
public:
  char libraryState[40];
  hknpMaterial *m_entries;
};

class hknpWorld {
public:
  char worldBase[16];
  struct {
    void *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
  } m_bodyManager;
  char managers[0x598];
  hknpMaterialLibrary *m_materialLibrary;
  char services[0xc0];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.m_bodies[static_cast<int>(id.value())];
    return body;
  }
  __forceinline const hknpMaterialLibrary *getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor read(m_threadSafetyCheck);
    const hknpMaterialLibrary *lib = m_materialLibrary;
    return lib;
  }
};

class hkBlockStreamBase {
public:
  class Block;
  struct Stream {
    char state[8];
    int m_numTotalElements;
  };
  class Writer {
  public:
    Stream *m_blockStream;
    Block *m_currentBlock;
    int m_currentByteLocation, m_currentBlockNumElems;
  };
  class Range {
  public:
    Block *m_startBlock;
    unsigned short m_startByteLocation, m_startBlockNumElements;
    int m_numElements;
    Range() : m_numElements(0) {}
    __forceinline void setStartPoint(const Writer *__restrict it) {
      Block *block = it->m_currentBlock;
      unsigned short byteOffset =
          static_cast<unsigned short>(it->m_currentByteLocation);
      unsigned short blockCount =
          static_cast<unsigned short>(it->m_currentBlockNumElems);
      int numElements =
          -(it->m_blockStream->m_numTotalElements + it->m_currentBlockNumElems);
      m_startBlock = block;
      m_startByteLocation = byteOffset;
      m_startBlockNumElements = blockCount;
      m_numElements = numElements;
    }
    void setEndPoint(const Writer *__restrict it);
  };
  class Reader {
  public:
    Block *m_currentBlock;
    const hknpBodyIdPair *m_currentByteLocation;
    int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
    void setToRange(const Range *);

  protected:
    const void *advanceToNewBlock();

  public:
    __forceinline const hknpBodyIdPair *advance() {
      if (--m_numElementsToReadInThisBlock > 0)
        return ++m_currentByteLocation;
      return static_cast<const hknpBodyIdPair *>(advanceToNewBlock());
    }
  };
};

class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer {};

class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};

class hknpTriggerCollisionCache {
public:
  static void construct(const hknpWorld &, const hknpBody &, const hknpBody &,
                        hknpCollisionCacheWriter *);
};

class hknpCollisionDispatcher {
  unsigned m_keyframeCacheCreationMask;
  typedef void (*CacheConstructor)(const hknpWorld &, const hknpBody &,
                                   const hknpBody &,
                                   hknpCollisionCacheWriter *);
  CacheConstructor m_dispatchTable[5][5];

public:
  void dispatchBodyPairs(const hknpWorld *__restrict,
                         const hkBlockStreamBase::Range &,
                         hknpCollisionCacheWriter *,
                         hkArray<hknpCollisionCacheRange> *) const;
};

// src: PC_PDB_2019 0x14176a150
void hknpCollisionDispatcher::dispatchBodyPairs(
    const hknpWorld *__restrict world,
    const hkBlockStreamBase::Range &newPairsRange,
    hknpCollisionCacheWriter *cacheWriter,
    hkArray<hknpCollisionCacheRange> *cacheRangesOut) const {
  const hknpMaterial *materials = world->getMaterialLibrary()->m_entries;
  hkBlockStreamBase::Reader newPairsReader;
  newPairsReader.setToRange(&newPairsRange);
  if (cacheRangesOut)
    cacheRangesOut->reserveExactly(cacheRangesOut->getSize() +
                                   newPairsRange.m_numElements);
  for (const hknpBodyIdPair *__restrict pair =
           newPairsReader.m_currentByteLocation;
       pair; pair = newPairsReader.advance()) {
    const hknpBody *a = &world->getBody(pair->m_bodyA);
    const hknpBody *b = &world->getBody(pair->m_bodyB);
    if (materials[a->m_materialId].m_triggerType == 1 ||
        materials[b->m_materialId].m_triggerType == 1) {
      if (!((a->m_flags | b->m_flags) & 16))
        continue;
      hknpCollisionCacheRange *range = 0;
      if (cacheRangesOut) {
        range = cacheRangesOut->expandByUnchecked(1);
        range->setStartPoint(cacheWriter);
      }
      if (pair->m_bodyA < pair->m_bodyB)
        hknpTriggerCollisionCache::construct(*world, *a, *b, cacheWriter);
      else
        hknpTriggerCollisionCache::construct(*world, *b, *a, cacheWriter);
      if (range)
        range->setEndPoint(cacheWriter);
    } else {
      if ((a->m_flags & 5) && (b->m_flags & 5) &&
          !((a->m_flags | b->m_flags) & m_keyframeCacheCreationMask))
        continue;
      const int typeA = a->m_shape->m_dispatchType;
      const int typeB = b->m_shape->m_dispatchType;

      if (typeB < typeA || (typeB == typeA && pair->m_bodyB < pair->m_bodyA)) {
        const hknpBody *tmp = a;
        a = b;
        b = tmp;
      }
      hknpCollisionCacheRange *range = 0;
      if (cacheRangesOut) {
        range = cacheRangesOut->expandByUnchecked(1);
        range->setStartPoint(cacheWriter);
      }
      m_dispatchTable[typeA][typeB](*world, *a, *b, cacheWriter);
      if (range)
        range->setEndPoint(cacheWriter);
    }
  }
}
}   // namespace f4m_14176a150

// @f4 0x14176a480
namespace f4m_14176a480 {
void FUN_1416de070(void* buffer, void* message, int size);
void FUN_14174d030(void* message, const char* text);
int FUN_1416de030(uint32_t id, void* message, const char* file, int line);
void FUN_1416de130(void* message);

extern const char DAT_142dc4770[];
extern const char DAT_142dc4798[];

void FUN_14176a480()
{
    uint8_t message[0x20];
    uint8_t buffer[0x200];

    FUN_1416de070(message, buffer, 0x200);
    FUN_14174d030(message, DAT_142dc4770);

    if (FUN_1416de030(0x30ff763a, buffer, DAT_142dc4798, 0x1b))
        __debugbreak();

    FUN_1416de130(message);
}
}   // namespace f4m_14176a480

// @f4 0x14176a4f0
namespace f4m_14176a4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_14176a4f0()
{
}
}   // namespace f4m_14176a4f0

// @f4 0x14176a560
namespace f4m_14176a560 {
struct HashSlot_141763e10;
struct HashTable_141763e10;

struct HashSlot_14176a560
{
    uint32_t value;
};

struct HashTable_14176a560
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141763e10*,void*,HashTable_141763e10*,int,int);

HashSlot_14176a560* FUN_14176a560(HashTable_14176a560* table, HashSlot_14176a560* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
        FUN_1414d7140((HashSlot_141763e10*)slot, key, (HashTable_141763e10*)table, capacity, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace f4m_14176a560

// @f4 0x14176a5c0
namespace f4m_14176a5c0 {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_14176a5c0(int64_t argument1,int argument2,int argument3,uint64_t argument4,uint64_t argument5, uint64_t argument6,uint64_t argument7)
{
                     ((Callback4V)(*(uint64_t *)(argument1 + 8 + ((int64_t)argument2 * 5 + (int64_t)argument3) * 8)))((uint64_t)(argument4), (uint64_t)(argument5), (uint64_t)(argument6), (uint64_t)(argument7));
  return;
}
}   // namespace f4m_14176a5c0

// @f4 0x14176a670
namespace f4m_14176a670 {
// src: PDB 1.10.155
struct hkResult {
    int32_t m_enum;
};

// src: PDB 1.10.155
struct hknpCollisionCacheRange;

// src: PDB 1.10.155
struct hkContainerHeapAllocator;

// src: PDB 1.10.155
template <typename T, typename Alloc> class hkArray;

template <> class hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> {
public:
    hknpCollisionCacheRange* m_data;           // offset 0
    int32_t m_size;                            // offset 8
    int32_t m_capacityAndFlags;                // offset 0xC

    hkResult* reserveExactly(hkResult* result, int size);
};

extern "C" void FUN_1414d7140(hkResult* result, void* allocator, void* array, int reqElem, int sizeElem);

extern hkContainerHeapAllocator DAT_14382a4d0;

// hkArray<hknpCollisionCacheRange,hkContainerHeapAllocator>::reserveExactly  // src: PC_PDB_2019 0x14176a670
hkResult* hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::reserveExactly(hkResult* result, int size)
{
    if ((this->m_capacityAndFlags & 0x3FFFFFFF) < size) {
        FUN_1414d7140(result, &DAT_14382a4d0, this, size, 16);
        return result;
    }
    result->m_enum = 0;
    return result;
}
}   // namespace f4m_14176a670

// @f4 0x14176a6d0
namespace f4m_14176a6d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142dc4808[];

Object* FUN_14176a6d0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142dc4808;
    return apArg1;
}
}   // namespace f4m_14176a6d0

// @f4 0x14176a6f0
namespace f4m_14176a6f0 {
class hkBaseObject {
public:
    virtual void FUN_14176a6f0();
};

// src: PC_PDB_2019 0x14176a6f0
void hkBaseObject::FUN_14176a6f0() {}
}   // namespace f4m_14176a6f0

// @f4 0x14176a700
namespace f4m_14176a700 {
struct Obj_14176a700 { unsigned char f; Obj_14176a700(int e); };
Obj_14176a700::Obj_14176a700(int e) { f = (unsigned char)e; }
}   // namespace f4m_14176a700

// @f4 0x14176a710
namespace f4m_14176a710 {
// src: PC_PDB_2019 0x14176a710 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char
{
    hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char(uint8_t aunk00) : unk00(aunk00) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};
    hknpShapeTagCodec(hknpShapeTagCodec::Type);

    hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char m_type;   // 10 hkEnum<enum hknpShapeTagCodec::Type,unsigned char>
};

hknpShapeTagCodec::hknpShapeTagCodec(hknpShapeTagCodec::Type type)
    : m_type((uint8_t)type)
{
}
}   // namespace f4m_14176a710

// @f4 0x14176a730
namespace f4m_14176a730 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_14176a730(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14176a730

// @f4 0x14176a740
namespace f4m_14176a740 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_14176a740(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_14176a740

// @f4 0x14176a750
namespace f4m_14176a750 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_14176a750(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14176a750

// @f4 0x14176a7a0
namespace f4m_14176a7a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_14176a7a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14176a7a0

// @f4 0x14176a7f0
namespace f4m_14176a7f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14176a7f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14176a7f0

// @f4 0x14176a850
namespace f4m_14176a850 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14176a850(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14176a850

// @f4 0x14176a8b0
namespace f4m_14176a8b0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned char u10;
	char pad11[0x1f];
	unsigned __int64 u30;
};
extern void* DAT_142dc4848[];
void FUN_1418ebb20(Object* apThis);

Object* FUN_14176a8b0(Object* apThis)
{
	FUN_1418ebb20(apThis);
	apThis->pVtable = DAT_142dc4848;
	apThis->u10 = 1;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_14176a8b0

// @f4 0x14176a8f0
namespace f4m_14176a8f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142dc4848[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14176a8f0();
};
// Base class constructor.
void FUN_1418ebb90(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14176a8f0()
{
    FUN_1418ebb90(this);
    vftable = DAT_142dc4848;
    return this;
}
}   // namespace f4m_14176a8f0

// @f4 0x14176a920
namespace f4m_14176a920 {
extern void* DAT_142dc4848[];
void FUN_14176aab0(void* apThis);
void FUN_14176ade0(void* apThis);

void FUN_14176a920(void** apThis)
{
	*apThis = DAT_142dc4848;
	FUN_14176aab0(apThis);
	FUN_14176ade0(apThis);
}
}   // namespace f4m_14176a920

// @f4 0x14176a950
namespace f4m_14176a950 {
struct Block64 {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
};

struct Block256 {
    Block64 b00, b40, b80, bc0;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpConstraint {
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
    uint16_t m_flags;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class hknpConstraintManager {
public:
    struct Iterator {
        Iterator(const hknpConstraintManager& manager);

        bool isValid() const { return m_index != 0x7fffffff; }
        const hknpConstraint& getConstraint() const { return m_entries[m_index]; }

        void next() {
            while (++m_index < m_count) {
                if (m_entries[m_index].m_bodyIdA.m_serialAndIndex != 0x7fffffff) {
                    return;
                }
            }
            m_index = 0x7fffffff;
        }

        const hknpConstraint* m_entries;
        uint32_t m_count;
        uint32_t m_index;
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class hknpWorld {
public:
    Block256 b000;
    uint64_t f100, f108, f110, f118;
    hknpConstraintManager m_constraintManager;
    Block256 b150, b250, b350, b450, b550;
    Block64 b650;
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpConstraintManager::Iterator getConstraintIterator() {
        m_threadSafetyCheck.acquireReadAccess();
        hknpConstraintManager::Iterator it(m_constraintManager);
        m_threadSafetyCheck.releaseReadAccess();
        return it;
    }
};

class hknpPairCollisionFilter {
public:
    void clearAll();
    int disableCollisionsBetween(hknpWorld* world, hknpBodyId bodyA, hknpBodyId bodyB);
};

class hknpConstraintCollisionFilter : public hknpPairCollisionFilter {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    hknpWorld* m_subscribedWorld;

    void updateFromWorld(hknpWorld* world);
};

// src: PC_PDB_2019 0x14176a950
void hknpConstraintCollisionFilter::updateFromWorld(hknpWorld* world)
{
    clearAll();

    hknpConstraintManager::Iterator it = world->getConstraintIterator();
    while (it.isValid()) {
        if (!(it.getConstraint().m_flags & 4)) {
            disableCollisionsBetween(world, it.getConstraint().m_bodyIdA, it.getConstraint().m_bodyIdB);
        }
        it.next();
    }
}
}   // namespace f4m_14176a950

// @f4 0x14176aa40
namespace f4m_14176aa40 {
struct Arg1;
struct Object;

struct Member560_Arg1
{
	char data[0x8];
};

struct Member568_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x560];
	Member560_Arg1 k560;
	Member568_Arg1 k568;
};

struct Object
{
	char pad00[0x30];
	Arg1* p30;
};

extern char DAT_142dc4890[];
void FUN_14176aab0();
void FUN_14176ab00();
unsigned __int64 FUN_14176ac60(void*, Object*, void*, void*);
void FUN_14176ab90();

void FUN_14176aa40(Object* apThis, Arg1* apArg1)
{
	FUN_14176aab0();
	unsigned __int64 r1 = FUN_14176ac60(&apArg1->k560, apThis, FUN_14176ab00, DAT_142dc4890);
	unsigned __int64 v0 = r1;
	unsigned __int64 r2 = FUN_14176ac60(&apArg1->k568, apThis, FUN_14176ab90, DAT_142dc4890);
	unsigned __int64 v1 = r2;
	apThis->p30 = apArg1;
}
}   // namespace f4m_14176aa40

// @f4 0x14176aab0
namespace f4m_14176aab0 {
extern "C" void FUN_1416a5250(void* self, void* owner);

extern "C" void FUN_14176aab0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x30);
    if (ptr != nullptr) {
        FUN_1416a5250(reinterpret_cast<uint8_t*>(ptr) + 0x560, self);
        FUN_1416a5250(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(p + 0x30)) + 0x568, self);
        *reinterpret_cast<void**>(p + 0x30) = nullptr;
    }
}
}   // namespace f4m_14176aab0

// @f4 0x14176ac60
namespace f4m_14176ac60 {
// FUN_14176ac60: subscribes a member function of a hknpConstraintCollisionFilter to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *DAT_145b02960.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* FUN_14176ac60(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: RTTI (class name)
class __single_inheritance hknpConstraintCollisionFilter;

typedef hkSignal2<hknpWorld*, hknpConstraintId> SignalType;
typedef void (hknpConstraintCollisionFilter::*SlotMethod)(hknpWorld*, hknpConstraintId);

template SignalType::Slot* SignalType::FUN_14176ac60<hknpConstraintCollisionFilter, SlotMethod>(hknpConstraintCollisionFilter* object, SlotMethod method, const char* name);
}   // namespace f4m_14176ac60

// @f4 0x14176ad40
namespace f4m_14176ad40 {
extern unsigned char DAT_14382a4d0[];
void FUN_1418ec120(void*);
void FUN_1418ec360(void*, void*);

void FUN_14176ad40(void* apArg1)
{
    FUN_1418ec360(apArg1, DAT_14382a4d0);
    FUN_1418ec120(apArg1);
}
}   // namespace f4m_14176ad40

// @f4 0x14176ad70
namespace f4m_14176ad70 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void FUN_14176ad70(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_14176ad70

// @f4 0x14176ade0
namespace f4m_14176ade0 {
// A Havok memory allocator.  src: modding community (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

// The Havok base object.  src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// A Havok reference-counted object.  src: modding community (hkReferencedObject)
class hkReferencedObject : public hkBaseObject {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject();

    void removeReference() {
        if (memSizeAndFlags != 0) {
            long old;
            long updated;
            do {
                old = referenceCount;
                updated = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&referenceCount, updated, old) != old);
            if (static_cast<uint16_t>(updated) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        volatile long referenceCount;
        struct {
            uint16_t count;
            uint16_t memSizeAndFlags;
        };
    };
};

struct HavokMemberArray {
    uint64_t unk00;
    uint64_t unk08;
};

void FUN_1418ec360(HavokMemberArray* array, hkMemoryAllocator* allocator);
void FUN_1418ec120(HavokMemberArray* array);

// A Havok object holding a referenced child and an array.
class HavokHolder : public hkBaseObject {
public:
    void FUN_14176ade0();

    uint64_t unk08;
    uint64_t unk10;
    HavokMemberArray array;
    hkReferencedObject* child;
};

// Releases the child and the array, then runs the base destructor.
void HavokHolder::FUN_14176ade0() {
    if (child) {
        child->removeReference();
    }
    child = 0;
    FUN_1418ec360(&array, &DAT_14382a4d0);
    FUN_1418ec120(&array);
    this->hkBaseObject::~hkBaseObject();
}
}   // namespace f4m_14176ade0

// @f4 0x14176ae60
namespace f4m_14176ae60 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_14176ae60()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_14176ae60

// @f4 0x14176ae90
namespace f4m_14176ae90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_14176ae90(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_14176ae90

// @f4 0x14176aed0
namespace f4m_14176aed0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_14176aed0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_14176aed0

// @f4 0x14176af10
namespace f4m_14176af10 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_14176af10(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_14176af10

// @f4 0x14176af70
namespace f4m_14176af70 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpConstraintCollisionFilter; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpConstraintCollisionFilter(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14176af70

// @f4 0x14176afb0
namespace f4m_14176afb0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHkHandleUnsignedInt2147483647HknpConstraintIdDiscriminantSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHkHandleUnsignedInt2147483647HknpConstraintIdDiscriminantSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14176afb0

// @f4 0x14176aff0
namespace f4m_14176aff0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14176a920(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14176aff0(hkObj* self, uint32_t flags) {
    FUN_14176a920(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14176aff0
