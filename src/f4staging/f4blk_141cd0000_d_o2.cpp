// src/f4staging/f4blk_141cd0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x141cdd000
namespace f4m_141cdd000 {
struct BSProceduralGeometry_Lightning_Instance_BranchInfo;  // BSProceduralGeometry::Lightning::Instance::BranchInfo

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSProceduralGeometry_Lightning_Instance_BranchInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSProceduralGeometry::Lightning::Instance::BranchInfo) */);
}
}   // namespace f4m_141cdd000

// @f4 0x141cdd040
namespace f4m_141cdd040 {
struct BSProceduralGeometry_Lightning_Instance_BranchInfo;  // BSProceduralGeometry::Lightning::Instance::BranchInfo

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSProceduralGeometry_Lightning_Instance_BranchInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cdd040

// @f4 0x141cdd0b0
namespace f4m_141cdd0b0 {
// Does nothing (an empty override or callback).
void FUN_141cdd0b0()
{
}
}   // namespace f4m_141cdd0b0

// @f4 0x141cdd0c0
namespace f4m_141cdd0c0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141cdd0c0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141cdd0c0

// @f4 0x141cdd0d0
namespace f4m_141cdd0d0 {
// lea rax, [rcx + 0x30]. // src: reasoned name

void* FUN_141cdd0d0(void* self)
{
    return (char*)self + 0x30;
}
}   // namespace f4m_141cdd0d0

// @f4 0x141cdd0e0
namespace f4m_141cdd0e0 {
// lea rax, [rcx + 0x50]. // src: reasoned name

void* FUN_141cdd0e0(void* self)
{
    return (char*)self + 0x50;
}
}   // namespace f4m_141cdd0e0

// @f4 0x141cdd0f0
namespace f4m_141cdd0f0 {
// Returns its argument unchanged.
void* FUN_141cdd0f0(void* object)
{
    return object;
}
}   // namespace f4m_141cdd0f0

// @f4 0x141cdd100
namespace f4m_141cdd100 {
// An eight-byte value returned through memory.
struct Value_141cdd100
{
    Value_141cdd100(const Value_141cdd100& other) : value(other.value) {}

    uint64_t value;
};

struct Object_141cdd100
{
    Value_141cdd100 FUN_141cdd100() const;

    uint8_t unk00[0x28];
    Value_141cdd100 value; // 0x28
};

// Returns a copy of the value.
Value_141cdd100 Object_141cdd100::FUN_141cdd100() const
{
    return value;
}
}   // namespace f4m_141cdd100

// @f4 0x141cdd110
namespace f4m_141cdd110 {
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned short unk02;
};

unsigned short FUN_141cdd110(C* self)
{
    return self->unk02;
}
}   // namespace f4m_141cdd110

// @f4 0x141cdd120
namespace f4m_141cdd120 {
unsigned short FUN_141cdd120(const unsigned short* value)
{
    return *value;
}
}   // namespace f4m_141cdd120

// @f4 0x141cdd130
namespace f4m_141cdd130 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    unsigned char pad40;
    unsigned char unk41;
};

unsigned char FUN_141cdd130(C* self)
{
    return self->unk41;
}
}   // namespace f4m_141cdd130

// @f4 0x141cdd140
namespace f4m_141cdd140 {
// lea rax, [rcx + 0x10]. // src: reasoned name

void* FUN_141cdd140(void* self)
{
    return (char*)self + 0x10;
}
}   // namespace f4m_141cdd140

// @f4 0x141cdd150
namespace f4m_141cdd150 {
// mov rax, qword ptr [rcx + 0x18]. // src: reasoned name

void* FUN_141cdd150(void* self, void* a2)
{
    return *(void**)((char*)self + 0x18);
}
}   // namespace f4m_141cdd150

// @f4 0x141cdd160
namespace f4m_141cdd160 {
// lea rax, [rcx + 0x20]. // src: reasoned name

void* FUN_141cdd160(void* self)
{
    return (char*)self + 0x20;
}
}   // namespace f4m_141cdd160

// @f4 0x141cdd170
namespace f4m_141cdd170 {
// lea rax, [rcx + 8]. // src: reasoned name

void* FUN_141cdd170(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_141cdd170

// @f4 0x141cdd180
namespace f4m_141cdd180 {
struct ScrapHeap;
struct ArrayOperations;

struct ScrapWordArray
{
    ScrapHeap* heap;
    uint16_t* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct ArrayAllocation
{
    const ArrayOperations* operations;
    ScrapWordArray* array;

    explicit ArrayAllocation(ScrapWordArray* array);
};

extern const ArrayOperations DAT_142c49db8;

inline ArrayAllocation::ArrayAllocation(ScrapWordArray* storage)
    : operations(&DAT_142c49db8), array(storage) {}

bool FUN_141b10f40(uint32_t* count, ArrayAllocation* allocation, uint32_t capacity,
                  uint32_t requested, uint32_t elementSize);

bool FUN_141cdd180(ScrapWordArray* array, uint32_t requested)
{
    const uint32_t capacity = array->capacity;
    ArrayAllocation allocation(array);
    return FUN_141b10f40(&array->count, &allocation, capacity,
                        requested, sizeof(*array->entries));
}
}   // namespace f4m_141cdd180

// @f4 0x141cdd1c0
namespace f4m_141cdd1c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141cdd1c0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_141cdd1c0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_141cdd1c0

// @f4 0x141cdd200
namespace f4m_141cdd200 {
extern const unsigned char DAT_142c49db8[];

// ScrapHeap  // src: PDB 1.10.155
struct ScrapHeap;

// BSTArray<NiPoint3,BSScrapArrayAllocator> : BSScrapArrayAllocator, BSTArrayBase  // src: PDB 1.10.155
struct NiPoint3Array : BSScrapArrayAllocator, BSTArrayBase
{
    bool FUN_141cdd200(unsigned int aiAllocSize);
};

// ScrapArrayFunctor  // src: PDB 1.10.155
struct ScrapArrayFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize  // src: modding community
bool FUN_141b10f40(BSTArrayBase* base, ScrapArrayFunctor* functor, uint32_t uiAllocSize, uint32_t aiAllocSize, uint32_t itemSize);

// BSTArray<NiPoint3,BSScrapArrayAllocator>::SetAllocSize  // src: PDB 1.10.155
bool NiPoint3Array::FUN_141cdd200(unsigned int aiAllocSize)
{
    unsigned int uiAllocSize = this->capacity;
    ScrapArrayFunctor functor;
    functor.vftable = DAT_142c49db8;
    functor.allocator = this;
    return FUN_141b10f40(this, &functor, uiAllocSize, aiAllocSize, sizeof(NiPoint3));
}
}   // namespace f4m_141cdd200

// @f4 0x141cdd270
namespace f4m_141cdd270 {
struct BSProceduralGeometry_Lightning_Instance_BranchInfo;  // BSProceduralGeometry::Lightning::Instance::BranchInfo
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_141cdd070(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSProceduralGeometry_Lightning_Instance_BranchInfoArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 12  /* sizeof(BSProceduralGeometry::Lightning::Instance::BranchInfo) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 12  /* sizeof(BSProceduralGeometry::Lightning::Instance::BranchInfo) */);
        }
        if (result) {
            FUN_141cdd070(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_141cdd070(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141cdd270

// @f4 0x141cdd430
namespace f4m_141cdd430 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
extern void* DAT_14609a098[];extern void* DAT_142e32178[];extern void* DAT_14384965c[];struct Clone;struct Object{void* vtable;void* field08;void* field10;void* field18;unsigned field20;float x,y,z;void* field30;void* field38;void* field40;void FUN_141b96610(void*);void FUN_141b963c0(Object*,Clone*);Object* FUN_141cdd430(Clone&);};Object* Object::FUN_141cdd430(Clone& clone){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);Object* result=(Object*)DAT_1438cc980.FUN_141b0efd0(0x48,0,false);if(result){result->FUN_141b96610(DAT_14609a098);result->vtable=DAT_142e32178;result->x=0;result->y=0;result->z=0;result->field30=DAT_14384965c;result->field40=0;}else result=0;FUN_141b963c0(result,&clone);return result;}
}   // namespace f4m_141cdd430

// @f4 0x141cdd4f0
namespace f4m_141cdd4f0 {
void FUN_141b96400();

void FUN_141cdd4f0(void)
{
    FUN_141b96400();
    return;
}
}   // namespace f4m_141cdd4f0

// @f4 0x141cdd500
namespace f4m_141cdd500 {
void FUN_141b96440();

void FUN_141cdd500(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141cdd500

// @f4 0x141cdd510
namespace f4m_141cdd510 {
void FUN_141b96450();

void FUN_141cdd510(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_141cdd510

// @f4 0x141cdd520
namespace f4m_141cdd520 {
void FUN_141b964a0();

void FUN_141cdd520(void)
{
    FUN_141b964a0();
    return;
}
}   // namespace f4m_141cdd520

// @f4 0x141cdd530
namespace f4m_141cdd530 {
class NiAVObject;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class NiObject : public NiRefObject
{
public:
    virtual bool IsEqual(NiObject* apObject);
};

class NiExtraData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* apObject);

    BSFixedString m_kName;
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key first;
    Value second;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    class ConstIterator
    {
    public:
        explicit ConstIterator(const BSTHashMap* apMap)
            : pEntry(0), pEnd(0)
        {
            if (apMap->pEntries)
            {
                pEntry = apMap->pEntries;
                pEnd = apMap->pEntries + apMap->uiCapacity;
                while (!Done())
                {
                    ++pEntry;
                }
            }
        }

        explicit ConstIterator(const Entry* apEntry)
            : pEntry(apEntry), pEnd(apEntry)
        {
        }

        bool Done() const { return pEntry >= pEnd || pEntry->pNext != 0; }
        const Entry* operator->() const { return pEntry; }

        ConstIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

        bool operator!=(const ConstIterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const Entry* pEntry;
        const Entry* pEnd;
    };

    ConstIterator begin() const { return ConstIterator(this); }
    ConstIterator end() const { return ConstIterator(pEntries ? pEntries + uiCapacity : 0); }

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pCurrent = &pEntries[uiHash & (uiCapacity - 1)];
            if (pCurrent && pCurrent->pNext)
            {
                do
                {
                    if (pCurrent->first.pData == arKey.pData)
                    {
                        pFound = pCurrent;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent && pCurrent != pSentinel);
            }
        }
        const bool bFound = pFound != 0;
        if (bFound)
        {
            arValue = pFound->second;
        }
        return bFound;
    }

    template <class Func>
    void ForEach(Func& arFunc) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        {
            eResult = arFunc(it->first, it->second);
        }
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;
};

namespace
{
    class BoneMapCompareFunc
    {
    public:
        explicit BoneMapCompareFunc(const BSTHashMap<BSFixedString, NiAVObject*>& arOther)
            : rOtherMap(arOther), bEqual(false)
        {
        }

        BSContainer::ForEachResult operator()(const BSFixedString& arName, NiAVObject* apObject)
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            NiAVObject* pOtherObject;
            bEqual = rOtherMap.GetAt(arName, pOtherObject) && pOtherObject == apObject;
            if (!bEqual)
            {
                eResult = BSContainer::kStop;
            }
            return eResult;
        }

        const BSTHashMap<BSFixedString, NiAVObject*>& rOtherMap;
        bool bEqual;
    };
}

class BSBoneMap : public NiExtraData
{
public:
    virtual bool IsEqual(NiObject* apObject);

    BSTHashMap<BSFixedString, NiAVObject*> mBoneNames;
};

// src: PC_PDB_2019 0x141cdd530
bool BSBoneMap::IsEqual(NiObject* apObject)
{
    bool bEqual = NiExtraData::IsEqual(apObject);
    if (bEqual)
    {
        BoneMapCompareFunc kCompare(static_cast<BSBoneMap*>(apObject)->mBoneNames);
        mBoneNames.ForEach(kCompare);
        bEqual = kCompare.bEqual;
    }
    return bEqual;
}
}   // namespace f4m_141cdd530

// @f4 0x141cdd680
namespace f4m_141cdd680 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern const char DAT_14384965c[];

void FUN_141b0f450(void* manager, int* state) throw();

extern BSFixedString DAT_14609a098;

class NiExtraData_FUN_141b96610
{
public:
    NiExtraData_FUN_141b96610(const BSFixedString& name) throw();
    virtual ~NiExtraData_FUN_141b96610() throw();

    char pad08[0x18 - 0x8];
};

class NiObject;

// src: RTTI
class BSBoneMap : public NiExtraData_FUN_141b96610
{
public:
    BSBoneMap() throw() : NiExtraData_FUN_141b96610(DAT_14609a098), traits(DAT_14384965c), count(0), count2(0), pad2c(0), tail(0) {}
    virtual ~BSBoneMap() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    static NiObject* CreateObject();

    char pad18[0xc];
    uint32_t count;             // 0x24
    uint32_t count2;            // 0x28
    uint32_t pad2c;
    const char* traits;         // 0x30
    char pad38[8];
    void* tail;                 // 0x40
};

// src: PC_PDB_2019 0x141cdd680
NiObject* BSBoneMap::CreateObject()
{
    return (NiObject*)new BSBoneMap;
}
}   // namespace f4m_141cdd680

// @f4 0x141cdd710
namespace f4m_141cdd710 {
// vftable of BSBoneMap.  src: RTTI
extern const void* const DAT_142e32178[];
// The base class's type record and the shared empty bone list.
extern char DAT_14609a098[];
extern char DAT_14384965c[];

// Stand-in for BSBoneMap.
struct BoneMap141cdd710 {
    const void* const* vftable;  // 00
    char pad08[0x1c];
    uint32_t boneCount;          // 24
    uint32_t mapped;             // 28
    uint32_t flags;              // 2C
    void* bones;                 // 30
    char pad38[8];
    void* skin;                  // 40

    BoneMap141cdd710* FUN_141cdd710();
};
// Base class constructor.
void FUN_141b96610(BoneMap141cdd710* object, void* type);

// src: RTTI - BSBoneMap constructor.
BoneMap141cdd710* BoneMap141cdd710::FUN_141cdd710()
{
    FUN_141b96610(this, DAT_14609a098);
    vftable = DAT_142e32178;
    boneCount = 0;
    mapped = 0;
    bones = DAT_14384965c;
    flags = 0;
    skin = NULL;
    return this;
}
}   // namespace f4m_141cdd710

// @f4 0x141cdd760
namespace f4m_141cdd760 {
class NiAVObject;
class BSFixedString;

extern "C" {
    extern const BSFixedString DAT_14609a098;
    extern char DAT_14384965c;
}

class NiExtraData {
public:
    virtual ~NiExtraData();
    NiExtraData(const BSFixedString& name);
    uint64_t m_pad08;
    uint64_t m_pad10;
};

struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint64_t padAlloc;
    void* pEntries;
    BSTScatterTableBase() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&DAT_14384965c), pEntries(0) {}
};

struct MapType {
    void* pad00;
    BSTScatterTableBase table;
};

struct FillBoneMapFunctor {
    void* m_pMap;
    bool m_bFlag;
    FillBoneMapFunctor(void* map) : m_pMap(map), m_bFlag(false) {}
};

extern "C" void FUN_141cddcb0(NiAVObject* ap3D, FillBoneMapFunctor& functor);

class BSBoneMap : public NiExtraData {
public:
    virtual ~BSBoneMap();
    BSBoneMap(NiAVObject* ap3D);

    MapType mBoneNames;
};

// src: PC_PDB_2019 0x141cdd760
BSBoneMap::BSBoneMap(NiAVObject* ap3D) : NiExtraData(DAT_14609a098) {
    FillBoneMapFunctor functor(&mBoneNames);
    FUN_141cddcb0(ap3D, functor);
}
}   // namespace f4m_141cdd760

// @f4 0x141cdd880
namespace f4m_141cdd880 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_141bc1f00(void*);

void FUN_141cdd880(Object* apArg1)
{
    FUN_141bc1f00(&apArg1->m20);
}
}   // namespace f4m_141cdd880

// @f4 0x141cdd890
namespace f4m_141cdd890 {
struct BoneMap;
struct ScatterTable;
struct Name;

struct Name
{
    void* m0; // +0x0
};

struct ScatterTable
{
    uint8_t pad0[0x20]; // +0x0
    void* m20; // +0x20
};

struct BoneMap
{
    uint8_t pad0[0x20]; // +0x0
    ScatterTable m20; // +0x20
};

void FUN_141b10830(void*, void*, int);
bool FUN_141cdda90(void*, void*, int, void*, void*);

bool FUN_141cdd890(BoneMap* apArg1, Name* apArg2)
{
    uint64_t tmp;
    ScatterTable* table = &apArg1->m20;
    FUN_141b10830((uint32_t*)((uint8_t*)&tmp + 0x10), apArg2->m0, 0);
    bool result = FUN_141cdda90(table, table->m20, *(uint32_t*)((uint8_t*)&tmp + 0x10), apArg2, &tmp);
    return result;
}
}   // namespace f4m_141cdd890

// @f4 0x141cdd8e0
namespace f4m_141cdd8e0 {
struct ChildSet;

// What the visitor collects into, and whether it should recurse.
struct ChildCollector {
    ChildSet* children;
    bool recursive;
};

class SceneNode;
void FUN_141cddcb0(SceneNode* node, ChildCollector* collector);

struct ChildOwner {
    uint8_t unk00[0x18];
    uint8_t children[8];
};

// Collects node's children (recursively) into the owner's set.
void FUN_141cdd8e0(ChildOwner* owner, SceneNode* node) {
    ChildCollector collector = { reinterpret_cast<ChildSet*>(owner->children), true };
    FUN_141cddcb0(node, &collector);
}
}   // namespace f4m_141cdd8e0

// @f4 0x141cdd910
namespace f4m_141cdd910 {
struct TableEntry_141cdd910 {
    void* key;       
    void* value;     
    void* next;      
};

struct Table_141cdd910 {
    uint8_t unk00[0x18];
    uint32_t unk18;         
    uint32_t unk1c;         
    uint32_t unk20;         
    uint32_t count;         
    uint32_t unk28;         
    uint32_t unk2c;         
    uint8_t unk30[0x10];    
    TableEntry_141cdd910* buckets; 
};

struct IterState_141cdd910 {
    Table_141cdd910* table;  
    uint8_t done;            
};

void FUN_141bc21d0(TableEntry_141cdd910* entry, void** value);
void FUN_141b41e60(TableEntry_141cdd910* entry);
void FUN_141cddcb0(void* out, IterState_141cdd910* state);

void FUN_141cdd910(Table_141cdd910* table, void* out)
{
    TableEntry_141cdd910* entry = table->buckets;
    uint32_t remaining;
    if (entry != 0) {
        remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_141bc21d0(entry, &entry->value);
                    entry->next = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        remaining = 0;
        table->count = 0;
    }
    table->unk28 = table->count;
    table->unk2c = table->count;

    IterState_141cdd910 state;
    state.table = (Table_141cdd910*)&table->unk18;
    state.done = 0;
    FUN_141cddcb0(out, &state);
}
}   // namespace f4m_141cdd910

// @f4 0x141cdd9c0
namespace f4m_141cdd9c0 {
extern "C" void* FUN_141b97a10(void* self, void* name);
extern "C" void FUN_141b0f450(void* owner, void* lock);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t flags, bool a4);
extern "C" void* FUN_141cdd760(void* entry, void* self);
extern "C" bool FUN_141b97830(void* self, void* name, void* entry);
extern "C" void FUN_141cdd910(void* entry, void* self);

extern "C" uint8_t DAT_14609a098[];
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// src: reasoned name — adds the object to the named table, creating the entry on demand.
void FUN_141cdd9c0(void* self)
{
    if (!self)
        return;

    void* entry = FUN_141b97a10(self, DAT_14609a098);
    if (entry)
    {
        FUN_141cdd910(entry, self);
        return;
    }

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* created = FUN_141b0efd0(DAT_1438cc980, 0x48, 0, false);
    if (created)
        created = FUN_141cdd760(created, self);

    FUN_141b97830(self, DAT_14609a098, created);
}
}   // namespace f4m_141cdd9c0

// @f4 0x141cdda60
namespace f4m_141cdda60 {
// Registers the sink for the owner.  src: reasoned name
extern "C" void FUN_141cddcb0(void* aOwner, void* aSink);

// The sink record passed to the call.  src: reasoned name
struct SinkRecord
{
    void* m_pOwner;        // 0x00
    unsigned char m_bEnd;  // 0x08
};

// Registers a sink that points at the owner's sub-object.
// src: reasoned name
void FUN_141cdda60(void* self, void* a2)
{
    SinkRecord record;
    record.m_pOwner = (char*)self + 0x18;
    record.m_bEnd = 0;
    FUN_141cddcb0(a2, &record);
}
}   // namespace f4m_141cdda60

// @f4 0x141cdda90
namespace f4m_141cdda90 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry141cdda90
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry141cdda90* next;
};

struct ScatterTable141cdda90
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141cdda90* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_141cdda90(ScatterTable141cdda90* table, ScatterTableEntry141cdda90* entries, uint32_t hash, const BSFixedString* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141cdda90* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141cdda90* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry141cdda90* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141cdda90

// @f4 0x141cddba0
namespace f4m_141cddba0 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int FUN_141cdde70(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void FUN_141cddba0(Table* table, void* visitor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = FUN_141cdde70(visitor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace f4m_141cddba0

// @f4 0x141cddc40
namespace f4m_141cddc40 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141cddc40
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_141cddc40(HashTableHeader_141cddc40* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_141cddc40

// @f4 0x141cddcb0
namespace f4m_141cddcb0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_141cddf30(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_141cddcb0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_141cddf30(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_141cddcb0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141cddcb0

// @f4 0x141cdde70
namespace f4m_141cdde70 {
struct HashEntry_141cdde70
{
    uint64_t key;
    uint64_t value;
    HashEntry_141cdde70* next;
};

struct HashTable_141cdde70
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t pad0c;
    HashEntry_141cdde70* sentinel;
    uint64_t pad18;
    HashEntry_141cdde70* entries;
};

extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

inline HashEntry_141cdde70* Find_141cdde70(HashTable_141cdde70* table, HashEntry_141cdde70* entries, uint32_t hash, const uint64_t* key)
{
    HashEntry_141cdde70* result = 0;
    if (entries)
    {
        HashEntry_141cdde70* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct Map_141cdde70
{
    uint64_t pad00;
    HashTable_141cdde70 table;
};

// src: PC_PDB_2019 0x141cdde70
struct BoneMapCompareFunc
{
    Map_141cdde70* rmBoneNames;
    bool bIsEqual;

    int operator()(const uint64_t& arObjName, uint64_t apObj);
};

int BoneMapCompareFunc::operator()(const uint64_t& arObjName, uint64_t apObj)
{
    HashTable_141cdde70* table = &rmBoneNames->table;
    int result = 1;
    uint32_t hash;
    FUN_141b10830(&hash, arObjName, 0);
    HashEntry_141cdde70* found = Find_141cdde70(table, table->entries, hash, &arObjName);
    bool ok = found != 0;
    uint64_t v = 0;
    if (ok)
        v = found->value;
    bIsEqual = ok && v == apObj;
    if (!bIsEqual)
        result = 0;
    return result;
}
}   // namespace f4m_141cdde70

// @f4 0x141cddf30
namespace f4m_141cddf30 {
void FUN_141b10830(__int64, __int64, int);
unsigned char FUN_141bc0c50(__int64, __int64, int, __int64, __int64, __int64);
void FUN_141bc2270(__int64);
unsigned char FUN_141cde170(__int64, __int64);

int FUN_141cddf30(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1012;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    unsigned char v1028;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    unsigned int v1041;
    __int64 v1042;
    unsigned int v1056;
    int v_lh3;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    unsigned int v1061;
    __int64 v1062;
    unsigned char v1067;
    __int64 v1076;
    __int64 v1090;
    __int64 v1091;
    __int64 v1092;
    __int64 v1093;
    unsigned int v1094;
    __int64 v1095;
    unsigned char v1100;
    unsigned int v1110;
    __int64 v_lh2;
    v1004 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a0));
    if ((__int64)(a1) != (__int64)0) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
        v1007 = (__int64)((__int64)(a1));
        v1012 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1006) + 64)))((__int64)(v1007));
        if (v1012 == (__int64)0) {
            if ((unsigned char)*(unsigned char*)((char*)(v1005) + 8) != (unsigned char)(v1012)) {
                v1021 = (__int64)(*(__int64*)((char*)(v1005)));
                v1022 = (__int64)(v1004 + (__int64)16);
                v1023 = (__int64)(v1021 + (__int64)8);
                v1028 = (unsigned char)FUN_141cde170((__int64)(v1023), (__int64)(v1022));
                if (v1028 != (unsigned char)0) goto L141cddfff;
            }
            v1037 = (__int64)(*(__int64*)((char*)(v1004) + 16));
            v1038 = (__int64)(v1004 + (__int64)16);
            v1039 = (__int64)(*(__int64*)((char*)(v1005)));
            v1040 = (__int64)((__int64)((char*)&v_lh3 + 0x18));
            v1041 = (unsigned int)((unsigned int)0);
            v1042 = (__int64)(v1039 + (__int64)8);
            FUN_141b10830((__int64)(v1040), (__int64)(v1037), (int)((int)(v1041)));
            v1056 = *(unsigned int*)((char*)&v_lh3 + 0x18);
            v1057 = (__int64)(*(__int64*)((char*)(v1042) + 32));
            v1058 = (__int64)((__int64)&v_lh2);
            v1059 = (__int64)(v1038);
            v1060 = (__int64)((__int64)&a1);
            v1061 = (unsigned int)(v1056);
            v1062 = (__int64)(v1042);
            v1067 = (unsigned char)FUN_141bc0c50((__int64)(v1062), (__int64)(v1057), (int)((int)(v1061)), (__int64)(v1059), (__int64)(v1060), (__int64)(v1058));
            if (v1067 == (unsigned char)0) {
                do {
                    v1076 = (__int64)(v1042);
                    FUN_141bc2270((__int64)(v1076));
                    v1090 = (__int64)(*(__int64*)((char*)(v1042) + 32));
                    v1091 = (__int64)((__int64)&v_lh2);
                    v1092 = (__int64)((__int64)&a1);
                    v1093 = (__int64)(v1038);
                    v1094 = (unsigned int)(v1056);
                    v1095 = (__int64)(v1042);
                    v1100 = (unsigned char)FUN_141bc0c50((__int64)(v1095), (__int64)(v1090), (int)((int)(v1094)), (__int64)(v1093), (__int64)(v1092), (__int64)(v1091));
                } while (v1100 == (unsigned char)0);
            }
        }
    }
    L141cddfff:;
    v1110 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1110));
}
}   // namespace f4m_141cddf30
