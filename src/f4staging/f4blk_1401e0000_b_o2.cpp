// src/f4staging/f4blk_1401e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"

// @f4 0x1401eb3c0
namespace f4m_1401eb3c0 {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Arr1401eb3c0 : BSTArrayHeapAllocator, BSTArrayBase {};

int FUN_1401eb3c0(const Arr1401eb3c0* self, const uint32_t* key, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < self->size && index == -1; ++i) {
        if (((const uint32_t*)self->data)[i] == *key)
            index = i;
    }
    return index;
}
}   // namespace f4m_1401eb3c0

// @f4 0x1401eb410
namespace f4m_1401eb410 {
void FUN_1401eb410(int64_t *argument1,int *argument2)



{

  uint32_t value1;

  uint32_t value2;

  int64_t value3;

  

  value1 = 0xffffffff;

  value2 = 0;

  if (*(uint32_t *)(argument1 + 2) != 0) {

    value3 = 0;

    do {

      if (value1 != 0xffffffff) {

        return;

      }

      if (*(int *)(value3 + *argument1) == *argument2) {

        value1 = value2;

      }

      value2 = value2 + 1;

      value3 = value3 + 4;

    } while (value2 < *(uint32_t *)(argument1 + 2));

  }

  return;

}
}   // namespace f4m_1401eb410

// @f4 0x1401eb460
namespace f4m_1401eb460 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1401eb460(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401eb460

// @f4 0x1401eb4b0
namespace f4m_1401eb4b0 {
// src: PC_PDB_2019
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (0x141d11c50, 0x141d11cd0)
namespace BSGraphics
{
    class OcclusionQuery;

    class Renderer
    {
    public:
        uint32_t GetOcclusionQueryResults(OcclusionQuery* apQuery, bool abWait, bool abFlush);
        void DestroyOcclusionQuery(OcclusionQuery* apQuery);
    };
}

// src: reasoned from BSGraphics::Renderer singleton usage
extern BSGraphics::Renderer DAT_1461e0900;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PC_PDB_2019 (VatsEffectTarget occlusion query fields at +0x88 / +0x98)
class VatsEffectTarget
{
public:
    uint8_t uiLeadingFields[0x88];
    BSGraphics::OcclusionQuery* pOcclusionQueries[2];
    uint32_t uiOcclusionQueryResults[2];
};

typedef BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> VatsEffectTargetPtr;

// src: PC_PDB_2019 (lambda functor in VATS occlusion query polling)
struct lambda_0194d087f5da2f5649dfee8077d6979d
{
};

// src: PC_PDB_2019 (BSTArrayIterator)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x1401eb4b0
template <>
template <>
BSContainer::ForEachResult
BSTArray<VatsEffectTargetPtr, BSTArrayHeapAllocator>::ForEach<lambda_0194d087f5da2f5649dfee8077d6979d>(
    const lambda_0194d087f5da2f5649dfee8077d6979d& functor)
{
    (void)functor;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        VatsEffectTarget* pTarget = (*it).pPtr;
        for (int i = 0; i < 2; ++i)
        {
            if (pTarget->pOcclusionQueries[i])
            {
                pTarget->uiOcclusionQueryResults[i] =
                    DAT_1461e0900.GetOcclusionQueryResults(pTarget->pOcclusionQueries[i], false, false);
            }
            if (pTarget->uiOcclusionQueryResults[i] < 0xFFFFFFFFu)
            {
                DAT_1461e0900.DestroyOcclusionQuery(pTarget->pOcclusionQueries[i]);
                pTarget->pOcclusionQueries[i] = 0;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1401eb4b0

// @f4 0x1401eb580
namespace f4m_1401eb580 {
int FUN_1401ea3c0(void* visitor, void** item);

// An object holding an array of pointers after its first field.
struct ItemList {
    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Visits every item in turn; stops at the first visit that does not return 1 and returns its result.
int FUN_1401eb580(ItemList* list, void* visitor)
{
    void** it = 0;
    if (list->base.size)
        it = (void**)list->allocator.data;
    void** end = 0;
    if (list->base.size)
        end = (void**)list->allocator.data + list->base.size;
    int result = 1;
    for (; it != end; ++it) {
        result = FUN_1401ea3c0(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401eb580

// @f4 0x1401eb5f0
namespace f4m_1401eb5f0 {
// src: reasoned name unknown; kept as the placeholder.

class BSGeometrySegmentData {
public:
    uint8_t unk00[0x28];
    uint32_t uiTriangles;
    uint8_t unk2c[0x34 - 0x2c];
    uint32_t uiSubSegments;
    uint8_t unk38[0x3d - 0x38];
    bool bSingle;
};

class BSGeometrySegmentFlagData {
public:
    void ApplyTo(BSGeometrySegmentData& arData) const;
    uint8_t unk00[0x38];
};

// The state of one geometry segment.
struct SegmentState1401eb5f0 {
    BSGeometrySegmentData* pData;
    BSGeometrySegmentFlagData Flags;
};

struct Target1401eb5f0 {
    uint8_t unk00[0xa0];
    bool bApplyFlags;
};

// Applies the segment flags when asked and counts the triangles (a single-segment entry counts once).
struct CountSegments1401eb5f0 {
    Target1401eb5f0* pTarget;
    uint32_t* puiCount;

    void operator()(SegmentState1401eb5f0& arState) const
    {
        if (pTarget->bApplyFlags)
            arState.Flags.ApplyTo(*arState.pData);
        BSGeometrySegmentData* pData = arState.pData;
        *puiCount += (pData->bSingle && pData->uiSubSegments > 0) ? 1 : pData->uiTriangles;
    }
};

struct SegmentArray1401eb5f0 {
    SegmentState1401eb5f0* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;

    SegmentState1401eb5f0* begin() { return uiSize == 0 ? 0 : pData; }
    SegmentState1401eb5f0* end() { return uiSize == 0 ? 0 : pData + uiSize; }

    uint32_t FUN_1401eb5f0(const CountSegments1401eb5f0& arFunctor);
};

// Calls the functor on every element; always continues.
uint32_t SegmentArray1401eb5f0::FUN_1401eb5f0(const CountSegments1401eb5f0& arFunctor)
{
    for (SegmentState1401eb5f0& rState : *this)
        arFunctor(rState);
    return 1;
}
}   // namespace f4m_1401eb5f0

// @f4 0x1401eb680
namespace f4m_1401eb680 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1401ead40(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1401eb680(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1401ead40(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401eb680

// @f4 0x1401eb6f0
namespace f4m_1401eb6f0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1401eac20(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1401eb6f0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1401eac20(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401eb6f0

// @f4 0x1401eb760
namespace f4m_1401eb760 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1401eae20(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1401eb760(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1401eae20(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401eb760

// @f4 0x1401eb7d0
namespace f4m_1401eb7d0 {
struct FixedString
{
    const char* text;
};

struct TableValue
{
    void* object;
};

struct TableEntry
{
    TableValue value;
    FixedString key;
    TableEntry* next;
};

struct StringTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b41e60(FixedString* string);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

typedef void (*EntryCleanup)(TableValue* value, FixedString* key);

void FUN_1401eb7d0(StringTable* table, EntryCleanup cleanup, bool releaseStorage)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->next)
                {
                    cleanup(&entry->value, &entry->key);
                    entry->next = 0;
                    FUN_141b41e60(&entry->key);
                }
                ++entry;
            } while (remaining);
        }
        if (releaseStorage)
        {
            TableEntry* entries = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, entries, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace f4m_1401eb7d0

// @f4 0x1401eb8b0
namespace f4m_1401eb8b0 {
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

void FUN_1401ed660(SearchArray* array, uint32_t index, uint32_t count);

bool FUN_1401eb8b0(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    if (found != -1)
        FUN_1401ed660(array, (uint32_t)found, 1);
    return found != -1;
}
}   // namespace f4m_1401eb8b0

// @f4 0x1401eb920
namespace f4m_1401eb920 {
template <class T>
class PointerArray
{
public:
	void FUN_1401ed660(uint32_t a_index, uint32_t a_count);  // remove range
	bool FUN_1401eb920(T* const& a_item);

	T**      data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
};

struct ArrayItem;

template <>
bool PointerArray<ArrayItem>::FUN_1401eb920(ArrayItem* const& a_item)
{
	uint32_t index = static_cast<uint32_t>(-1);
	for (uint32_t i = 0; i < size && index == static_cast<uint32_t>(-1); ++i) {
		if (data[i] == a_item)
			index = i;
	}
	if (index != static_cast<uint32_t>(-1))
		FUN_1401ed660(index, 1);
	return index != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1401eb920

// @f4 0x1401eb990
namespace f4m_1401eb990 {
class NiNode;
class NiGeometry;

class Prop
{
public:
    char unk00[0x2C];
    unsigned int uiValue;
    char unk30[0xD];
    unsigned char ucFlag;
};

class NiAVObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* GetAsNiNode();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual NiGeometry* GetAsNiGeometry();
};

class NiGeometry : public NiAVObject
{
public:
    virtual void g09();
    virtual void g0a();
    virtual void g0b();
    virtual void g0c();
    virtual void g0d();
    virtual void g0e();
    virtual void g0f();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void g17();
    virtual void g18();
    virtual void g19();
    virtual void g1a();
    virtual void g1b();
    virtual void g1c();
    virtual void g1d();
    virtual void g1e();
    virtual void g1f();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void g2a();
    virtual void g2b();
    virtual void g2c();
    virtual void g2d();
    virtual void g2e();
    virtual void g2f();
    virtual void g30();
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void g37();
    virtual void g38();
    virtual void g39();
    virtual void g3a();
    virtual Prop* GetProp();
};

class NiNode : public NiAVObject
{
public:
    char unk08[0x120];
    NiAVObject** ppChildren;
    unsigned short usCapacity;
    unsigned short usChildCount;
};

namespace BSVisit
{
enum BSVisitControl
{
    CONTINUE = 0,
    STOP = 1
};

template <class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const Visitor& visitor);
}

struct VatsLambda
{
    unsigned int* pMax;

    BSVisit::BSVisitControl operator()(NiGeometry* apGeom) const
    {
        Prop* pProp = apGeom->GetProp();
        if (pProp)
        {
            unsigned int uiValue = 1;
            if (!pProp->ucFlag)
            {
                uiValue = pProp->uiValue;
            }
            *pMax = (*pMax > uiValue) ? *pMax : uiValue;
        }
        return BSVisit::CONTINUE;
    }
};

// src: PC_PDB_2019 0x1401eb990
template <>
BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<VatsLambda>(NiAVObject* apAVObject, const VatsLambda& visitor)
{
    BSVisit::BSVisitControl eControl = BSVisit::CONTINUE;
    if (apAVObject)
    {
        NiGeometry* pGeom = apAVObject->GetAsNiGeometry();
        if (pGeom)
        {
            eControl = visitor(pGeom);
        }
        else
        {
            NiNode* pNode = apAVObject->GetAsNiNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->usChildCount;
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    if (eControl == BSVisit::STOP)
                        break;
                    NiAVObject* pChild = pNode->ppChildren[i];
                    eControl = TraverseScenegraphGeometries(pChild, visitor);
                }
            }
        }
    }
    return eControl;
}
}   // namespace f4m_1401eb990

// @f4 0x1401eba60
namespace f4m_1401eba60 {
struct NiNode;
struct BSGeometry;
struct BSGeometrySegmentData;
struct BSScrapArray;

enum BSVisitControl : uint32_t {
    BSVisitControl_Continue = 0,
    BSVisitControl_Stop = 1,
};

struct NiAVObject {
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual NiNode* IsNode();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual BSGeometry* IsGeometry();
};

struct BSGeometry {
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual void VFunc50();
    virtual void VFunc58();
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void VFunc70();
    virtual void VFunc78();
    virtual void VFunc80();
    virtual void VFunc88();
    virtual void VFunc90();
    virtual void VFunc98();
    virtual void VFuncA0();
    virtual void VFuncA8();
    virtual void VFuncB0();
    virtual void VFuncB8();
    virtual void VFuncC0();
    virtual void VFuncC8();
    virtual void VFuncD0();
    virtual void VFuncD8();
    virtual void VFuncE0();
    virtual void VFuncE8();
    virtual void VFuncF0();
    virtual void VFuncF8();
    virtual void VFunc100();
    virtual void VFunc108();
    virtual void VFunc110();
    virtual void VFunc118();
    virtual void VFunc120();
    virtual void VFunc128();
    virtual void VFunc130();
    virtual void VFunc138();
    virtual void VFunc140();
    virtual void VFunc148();
    virtual void VFunc150();
    virtual void VFunc158();
    virtual void VFunc160();
    virtual void VFunc168();
    virtual void VFunc170();
    virtual void VFunc178();
    virtual void VFunc180();
    virtual void VFunc188();
    virtual void VFunc190();
    virtual void VFunc198();
    virtual void VFunc1A0();
    virtual void VFunc1A8();
    virtual void VFunc1B0();
    virtual void VFunc1B8();
    virtual void VFunc1C0();
    virtual void VFunc1C8();
    virtual void VFunc1D0();
    virtual BSGeometrySegmentData* GetSegmentData();
};

template <class T>
struct NiPointer {
    T* object;
    operator T*() const { return object; }
};

struct NiNode {
    uint8_t baseData[0x128];
    NiPointer<NiAVObject>* children;
    uint16_t arraySize;
    uint16_t childCount;

    NiAVObject* GetAt(uint32_t index) const {
        return children[index];
    }
};

extern uint32_t FUN_1401eaf00(BSScrapArray* array, BSGeometrySegmentData* segmentData);

struct SegmentCollectorVisitor {
    BSScrapArray* segments;

    BSVisitControl operator()(BSGeometry* geometry) const {
        BSGeometrySegmentData* segmentData = geometry->GetSegmentData();
        if (segmentData) {
            FUN_1401eaf00(segments, segmentData);
        }
        return BSVisitControl_Continue;
    }
};

BSVisitControl FUN_1401eba60(NiAVObject* avObject, const SegmentCollectorVisitor& visitor)
{
    BSVisitControl result = BSVisitControl_Continue;
    if (avObject) {
        BSGeometry* geometry = avObject->IsGeometry();
        if (geometry) {
            result = visitor(geometry);
        } else {
            NiNode* node = avObject->IsNode();
            if (node) {
                uint32_t count = node->childCount;
                for (uint32_t i = 0; i < count && result != BSVisitControl_Stop; ++i) {
                    NiAVObject* child = node->GetAt(i);
                    result = FUN_1401eba60(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401eba60

// @f4 0x1401ebb20
namespace f4m_1401ebb20 {
struct Node_1401ebb20;
struct Leaf_1401ebb20;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401ebb20 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401ebb20* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401ebb20* AsLeaf();
};

struct Node_1401ebb20 {
    uint8_t unk00[0x128];
    Object_1401ebb20** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1401ea6a0(void* visitor, Leaf_1401ebb20* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1401ebb20(Object_1401ebb20* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401ebb20* leaf = object->AsLeaf()) {
            result = FUN_1401ea6a0(visitor, leaf);
        } else if (Node_1401ebb20* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401ebb20* child = node->children[i];
                result = FUN_1401ebb20(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401ebb20

// @f4 0x1401ebbe0
namespace f4m_1401ebbe0 {
struct Node_1401ebbe0;
struct Leaf_1401ebbe0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401ebbe0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401ebbe0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401ebbe0* AsLeaf();
};

struct Node_1401ebbe0 {
    uint8_t unk00[0x128];
    Object_1401ebbe0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1401ea0e0(void* visitor, Leaf_1401ebbe0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1401ebbe0(Object_1401ebbe0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401ebbe0* leaf = object->AsLeaf()) {
            result = FUN_1401ea0e0(visitor, leaf);
        } else if (Node_1401ebbe0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401ebbe0* child = node->children[i];
                result = FUN_1401ebbe0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401ebbe0

// @f4 0x1401ebca0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401ebca0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1401ebca0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401ebca0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401ebd10
namespace f4m_1401ebd10 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401ebd10(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401ebd10

// @f4 0x1401ebd30
namespace f4m_1401ebd30 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401ebd30(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401ebd30

// @f4 0x1401ebd50
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401ebd50 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1401ebd50(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401ebd50
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401ebdc0
namespace f4m_1401ebdc0 {
void FUN_141b10d00(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x24];
    uint8_t unknown028;
};

Object* FUN_1401ebdc0(Object* object)
{
    object->unknown000 = 0x80000000;
    FUN_141b10d00(&object->unknown028);
    return object;
}
}   // namespace f4m_1401ebdc0

// @f4 0x1401ebf60
namespace f4m_1401ebf60 {
void FUN_141b10d00(void*);

void* FUN_1401ebf60(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_1401ebf60
