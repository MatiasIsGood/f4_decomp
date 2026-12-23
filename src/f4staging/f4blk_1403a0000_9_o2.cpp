// src/f4staging/f4blk_1403a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1403a9110
namespace f4m_1403a9110 {
class NiNode;
class BSTriShape;
class TESLandTexture;
class TESObjectCELL;

struct CHAR_NORM
{
	int8_t x;
	int8_t y;
	int8_t z;
};

struct NiPoint2
{
	float x;
	float y;
};

struct LandShapeArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;
};

class TESObjectLAND
{
public:
	struct LoadedLandData
	{
		NiNode* ppMesh[4];
		float pfHeights[4][289];
		unsigned char pPercentArrays[4][289][12];
		unsigned char pColors[4][289][3];
		CHAR_NORM pNormals[4][289];
		LandShapeArray SaveLoadHfDataA;
		BSTriShape* spGeom[4];
		BSTriShape* spBorder;
		NiPoint2 HeightExtents;
		TESLandTexture* pDefQuadTexture[4];
		TESLandTexture* pQuadTextureArray[4][12];
		int iCellX;
		int iCellY;
		float fBaseHeight;
		LoadedLandData* pNext;
	};

	static void RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, LoadedLandData* apLoadedData, bool abUpdatePercents);
};

// src: PC_PDB_2019 0x1403a9110
void TESObjectLAND::RemoveTextureFromArrays(unsigned char acBlock, unsigned short asRemoveIndex, LoadedLandData* apLoadedData, bool abUpdatePercents)
{
	if (acBlock < 4 && asRemoveIndex < 12 && apLoadedData)
	{
		for (int i = asRemoveIndex; i < 11; ++i)
			apLoadedData->pQuadTextureArray[acBlock][i] = apLoadedData->pQuadTextureArray[acBlock][i + 1];
		apLoadedData->pQuadTextureArray[acBlock][11] = 0;
		if (abUpdatePercents)
		{
			for (int v = 0; v < 289; ++v)
			{
				for (unsigned int j = asRemoveIndex; j < 11; ++j)
					apLoadedData->pPercentArrays[acBlock][v][j] = apLoadedData->pPercentArrays[acBlock][v][j + 1];
				apLoadedData->pPercentArrays[acBlock][v][11] = 0;
			}
		}
	}
}
}   // namespace f4m_1403a9110

// @f4 0x1403a9200
namespace f4m_1403a9200 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void FUN_1403c3070(void* apThis);

void FUN_1403a9200(void* apThis)
{
	if (apThis)
		FUN_1403c3070(apThis);
}
}   // namespace f4m_1403a9200

// @f4 0x1403a93a0
namespace f4m_1403a93a0 {
// src: reasoned name for the four color channels selected for each line
struct LineColor
{
    float red;
    float green;
    float blue;
    float alpha;
};

// src: PC_PDB_2019 0x1403a93a0
struct lambda_b263f41a68e6cbde357721d9bf9f9d52
{
    // src: reasoned names from the captured line geometry and colors
    NiPoint3*& linePositions;
    const __m128& position;
    const __m128& origin;
    const unsigned int& raisedLineStart;
    const bool& alternateColors;
    const float& alternateHeight;
    const float& defaultHeight;
    LineColor*& lineColors;
    const LineColor& oddColor;
    const LineColor& evenColor;
    const LineColor& defaultColor;

    void operator()(unsigned int auiLineIdx) const;
};

void lambda_b263f41a68e6cbde357721d9bf9f9d52::operator()(unsigned int auiLineIdx) const
{
    const __m128 point = _mm_load_ps(position.m128_f32);
    const __m128 basePoint = _mm_load_ps(origin.m128_f32);
    const __m128 relativePosition = _mm_sub_ps(point, basePoint);
    NiPoint3& linePosition = linePositions[auiLineIdx];
    const float y = _mm_cvtss_f32(_mm_shuffle_ps(relativePosition, relativePosition, _MM_SHUFFLE(1, 1, 1, 1)));
    linePosition.x = _mm_cvtss_f32(relativePosition);
    const float z = _mm_cvtss_f32(_mm_shuffle_ps(relativePosition, relativePosition, _MM_SHUFFLE(2, 2, 2, 2)));
    linePosition.y = y;
    linePosition.z = z;
    if (auiLineIdx >= raisedLineStart) {
        linePosition.z = (alternateColors ? alternateHeight : defaultHeight) + z;
    }

    if (alternateColors) {
        if (auiLineIdx & 1) {
            lineColors[auiLineIdx] = oddColor;
        } else {
            lineColors[auiLineIdx] = evenColor;
        }
    } else {
        lineColors[auiLineIdx] = defaultColor;
    }
}
}   // namespace f4m_1403a93a0

// @f4 0x1403a9460
namespace f4m_1403a9460 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1403a9460(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1403a9460

// @f4 0x1403a9470
namespace f4m_1403a9470 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403a9470(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403a9470

// @f4 0x1403a94f0
namespace f4m_1403a94f0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403a94f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403a94f0

// @f4 0x1403a9580
namespace f4m_1403a9580 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1403a9580(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403a9580

// @f4 0x1403a95d0
namespace f4m_1403a95d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403a95d0(ManagedObject* const& object)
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
}   // namespace f4m_1403a95d0

// @f4 0x1403a9650
namespace f4m_1403a9650 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1403a9650(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403a9650

// @f4 0x1403a9670
namespace f4m_1403a9670 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1403a9670(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1403a9670

// @f4 0x1403a9740
namespace f4m_1403a9740 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_1403a9740(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_1403a9740

// @f4 0x1403a97f0
namespace f4m_1403a97f0 {
class ScrapHeap;

struct BSScrapArrayOfPointers_1403a97f0 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_1403a97f0::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_1403a97f0

// @f4 0x1403a9900
namespace f4m_1403a9900 {
int32_t FUN_1403a9900(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1403a9900

// @f4 0x1403a9950
namespace f4m_1403a9950 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_1403a9950(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1403a9950

// @f4 0x1403a99a0
namespace f4m_1403a99a0 {
int32_t FUN_1403a99a0(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1403a99a0

// @f4 0x1403a99f0
namespace f4m_1403a99f0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_1403a99f0(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1403a99f0

// @f4 0x1403a9a40
namespace f4m_1403a9a40 {
// The element's virtual table; slot 0 clears it.  src: reasoned name
struct VTable {
    void (*m_pMethod0)(void* self, int a2);   // +0x00
};

// A 0x18-byte element.  src: reasoned name
struct Element {
    VTable* m_pVTable;   // +0x00
    uint8_t m_pad008[0x10];
};

// Clears the elements from the last down to the first.  src: reasoned name
void FUN_1403a9a40(Element* self, int count)
{
    for (int i = count - 1; i >= 0; i--)
        self[i].m_pVTable->m_pMethod0(&self[i], 0);
}
}   // namespace f4m_1403a9a40

// @f4 0x1403a9aa0
namespace f4m_1403a9aa0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403a9aa0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403a9aa0* FUN_1403a9aa0();
};

extern void FUN_141b10d00(void*);

Cls1403a9aa0* Cls1403a9aa0::FUN_1403a9aa0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1403a9aa0

// @f4 0x1403a9ad0
namespace f4m_1403a9ad0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403a9ad0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403a9ad0* FUN_1403a9ad0();
};

extern void FUN_141b10d00(void*);

Cls1403a9ad0* Cls1403a9ad0::FUN_1403a9ad0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1403a9ad0

// @f4 0x1403a9b00
namespace f4m_1403a9b00 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403a9b00 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403a9b00* FUN_1403a9b00();
};

extern void FUN_141b10d00(void*);

Cls1403a9b00* Cls1403a9b00::FUN_1403a9b00()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1403a9b00

// @f4 0x1403a9b30
namespace f4m_1403a9b30 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403a9b30 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403a9b30* FUN_1403a9b30();
};

extern void FUN_141b10d00(void*);

Cls1403a9b30* Cls1403a9b30::FUN_1403a9b30()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1403a9b30

// @f4 0x1403a9b60
namespace f4m_1403a9b60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1403a9b60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1403a9b60

// @f4 0x1403a9ba0
namespace f4m_1403a9ba0 {
class TESForm;
class TESObjectLAND;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectLAND, 75>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(75, this);
}
}   // namespace f4m_1403a9ba0

// @f4 0x1403a9cc0
namespace f4m_1403a9cc0 {
struct BGSTextureSet;  // BGSTextureSet
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BGSTextureSet*, BSScrapArrayAllocator>
struct BGSTextureSetPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1403a9cc0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSTextureSetPtrArrayScrap::FUN_1403a9cc0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1403a9cc0

// @f4 0x1403a9cf0
namespace f4m_1403a9cf0 {
struct TESGrass;  // TESGrass
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESGrass*, BSScrapArrayAllocator>
struct TESGrassPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1403a9cf0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESGrassPtrArrayScrap::FUN_1403a9cf0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1403a9cf0

// @f4 0x1403a9d20
namespace f4m_1403a9d20 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1403a9d20();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1403a9d20()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1403a9d20

// @f4 0x1403a9d50
namespace f4m_1403a9d50 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1403a9d50();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1403a9d50()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1403a9d50

// @f4 0x1403a9d80
namespace f4m_1403a9d80 {
void FUN_1403aa540(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_1403a9d80(void* apArg1)
{
    FUN_1403aa540(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_1403a9d80

// @f4 0x1403a9db0
namespace f4m_1403a9db0 {
class TESForm;
class TESObjectLAND;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory()
{
    FUN_140151c30(75);
    FUN_140151af0(this);
}
}   // namespace f4m_1403a9db0

// @f4 0x1403a9e20
namespace f4m_1403a9e20 {
// A 24-byte polymorphic array element. Only the virtual destructor participates here: it is
// invoked without deleting (flags 0), so the array clears elements before the block is freed.
// The two pointer members are the element's own payload; the clear loop never touches them.
struct Element {
    virtual ~Element();
    void* owner;   // +0x08
    void* next;    // +0x10
};

// A dynamic array of Element: block pointer at +0x0, element count at +0x8, and a capacity
// word at +0xC whose two high bits are flags (0x80000000 marks the array as holding no block).
struct Container {
    Element* elements; // +0x00
    int size;          // +0x08
    int capacity;      // +0x0C
};

// The global memory manager, laid out as the game stores it until the shared headers define
// its class: the first field points to the dispatch table, whose fifth entry releases a block.
struct MemManager;
struct MemManagerVtbl {
    void (*slot0)(MemManager*);
    void (*slot1)(MemManager*);
    void (*slot2)(MemManager*);
    void (*slot3)(MemManager*);
    void (*Free)(MemManager* self, void* block, unsigned int byteSize); // vtable +0x20
};
struct MemManager {
    MemManagerVtbl* vfptr;
};
extern MemManager DAT_14382a4d0;

// Runs each element's destructor from the last one down to the first, releases the element
// block when the capacity word says one was allocated, and resets the array to empty.
void FUN_1403a9e20(Container* a1) {
    Element* elements = a1->elements;
    for (int i = a1->size - 1; i >= 0; i--) {
        elements[i].~Element();
    }
    int capacity = a1->capacity;
    a1->size = 0;
    if (capacity >= 0) {
        DAT_14382a4d0.vfptr->Free(&DAT_14382a4d0, a1->elements, (capacity & 0x3FFFFFFF) * 24);
    }
    a1->elements = 0;
    a1->capacity = 0x80000000;
}
}   // namespace f4m_1403a9e20

// @f4 0x1403a9fa0
namespace f4m_1403a9fa0 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_1403a9fa0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1403a9fa0

// @f4 0x1403a9fe0
namespace f4m_1403a9fe0 {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long DAT_145b02960;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget_1403a9fe0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls1403a9fe0 {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void FUN_1403a9fe0(uint64_t a2);
};

void Cls1403a9fe0::FUN_1403a9fe0(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(DAT_145b02960);
    DispatchTarget_1403a9fe0* tgt = *(DispatchTarget_1403a9fe0**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace f4m_1403a9fe0
