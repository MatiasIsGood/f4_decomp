// src/f4staging/f4blk_140a30000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x140a37360
namespace f4m_140a37360 {
struct Object;

struct Memberb0_Object
{
	char data[0x38];
};

struct Membere8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0x58];
	Memberb0_Object kb0;
	Membere8_Object ke8;
	unsigned char uf0;
};

extern void* DAT_142d15ca8[];
extern void* DAT_142d15cc0[];
void FUN_1420f1ad0();
void FUN_140a38680(void*);
void FUN_141b426a0(void*);
void FUN_1420f1d40(Object*, unsigned int);

Object* FUN_140a37360(Object* apThis)
{
	FUN_1420f1ad0();
	apThis->pVtable = DAT_142d15ca8;
	apThis->pVtable50 = DAT_142d15cc0;
	FUN_140a38680(&apThis->kb0);
	FUN_141b426a0(&apThis->ke8);
	apThis->uf0 = 0;
	FUN_1420f1d40(apThis, 0);
	return apThis;
}
}   // namespace f4m_140a37360

// @f4 0x140a37520
namespace f4m_140a37520 {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void FUN_14210dbe0(DisplayObjectView* view, void* member);  // builds the view
void FUN_14210dd70(DisplayObjectView* view);                // destroys it

void FUN_14210def0(DisplayObjectView* view, float alpha);  // sets its alpha

// src: reasoned name. A display object with a fade counter at +0xd4.
struct FadedDisplay {
    char unk000[0xd4];
    uint32_t fadeTicks;  // D4
};

// src: reasoned name. Resets the fade and makes the display fully transparent through a temporary view.
void FUN_140a37520(FadedDisplay* display)
{
    display->fadeTicks = 0;
    DisplayObjectView view;
    FUN_14210dbe0(&view, display);
    FUN_14210def0(&view, 0.0f);
    FUN_14210dd70(&view);
}
}   // namespace f4m_140a37520

// @f4 0x140a375a0
namespace f4m_140a375a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a375a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a375a0

// @f4 0x140a37620
namespace f4m_140a37620 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a37620(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a37620

// @f4 0x140a376b0
namespace f4m_140a376b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a376b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a376b0

// @f4 0x140a37700
namespace f4m_140a37700 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a37700(ManagedObject* const& object)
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
}   // namespace f4m_140a37700

// @f4 0x140a37780
namespace f4m_140a37780 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a37780(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a37780

// @f4 0x140a377a0
namespace f4m_140a377a0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a377a0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a377a0

// @f4 0x140a377d0
namespace f4m_140a377d0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140a377d0(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a377d0

// @f4 0x140a37830
namespace f4m_140a37830 {
struct ArrayEntry;
extern const void* const DAT_142c4a948[];

struct EntryArray;
struct ArrayAllocatorCall
{
    const void* const* vtable;
    EntryArray* array;
};

struct ArrayCount
{
    uint32_t value;
};

uint32_t FUN_141b10d80(ArrayCount* count, ArrayAllocatorCall* allocator, uint32_t capacity, uint32_t stride);

struct EntryArray
{
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    ArrayCount count;

    uint32_t FUN_140a37830(ArrayEntry* entry);
};

uint32_t EntryArray::FUN_140a37830(ArrayEntry* entry)
{
    ArrayAllocatorCall allocator = { DAT_142c4a948, this };
    uint32_t index = FUN_141b10d80(&count, &allocator, capacity, sizeof(*entries));
    if (index != uint32_t(-1))
    {
        ArrayEntry** slot = entries + index;
        if (slot)
            *slot = entry;
    }
    return index;
}
}   // namespace f4m_140a37830

// @f4 0x140a37890
namespace f4m_140a37890 {
// Globals used by the function.
extern "C" unsigned int DAT_1438cce00;            // MemoryManager init fence
extern "C" unsigned char DAT_1438cc980[];         // MemoryManager instance
extern "C" const unsigned char DAT_142c4a948[];   // allocator functor vtable
extern "C" const unsigned char DAT_142d15ca8[];   // QuestMarker display-object vtable
extern "C" const unsigned char DAT_142d15cc0[];   // QuestMarker event-sink vtable

// Callees.  src: PDB 1.10.155
void FUN_141b0f450(unsigned char* instance, unsigned int* pFence);            // MemoryManager::UpdateInitState
void* FUN_141b0efd0(unsigned char* instance, uint32_t size, uint32_t align, bool zeroed);  // MemoryManager::Allocate
void FUN_1420f1ad0(void* object, void* parent, const void* arInit);           // BSGFxShaderFXTarget::BSGFxShaderFXTarget
void FUN_140a38680(void* markerData);                                        // HUDMarkerData::HUDMarkerData
void FUN_141b426a0(void* string);                                            // BSFixedStringCS::BSFixedStringCS
void FUN_1420f1d40(void* object, bool useHUDColor);                          // BSGFxShaderFXTarget::SetToHUDColor

// The marker data block embedded in a quest marker.  src: PDB 1.10.155
struct HUDMarkerData {
    unsigned char data[0x38];
};

// A Scaleform string handle.  src: PDB 1.10.155
struct BSFixedStringCS {
    void* data;
};

// HUDFloatingQuestMarkers::QuestMarker: a shader FX target with marker data, a frame label and a colour flag.
// src: PDB 1.10.155
struct QuestMarker {
    const void* pVtblDisplayObject;   // +0x00  BSGFxDisplayObject vtable
    unsigned char pad008[0x48];       // +0x08  Scaleform value and display state
    const void* pVtblEventSink;       // +0x50  BSTEventSink<ApplyColorUpdateEvent> vtable
    unsigned char pad058[0x58];       // +0x58  shader colours and child array
    HUDMarkerData CompassMarkerData;  // +0xB0
    BSFixedStringCS MajorFrameLabel;  // +0xE8
    bool bShowHUDWarningColor;        // +0xF0
};

// The engine's dynamic array; data at +0, capacity at +8, size at +0x10.  src: PDB 1.10.155
template <class T, class Alloc>
struct BSTArray : Alloc, BSTArrayBase {
};

// Creates a quest marker, appends it to the array and returns the array's last marker.
// BSGFxDisplayObject::AddChild<...>  src: PDB 1.10.155
QuestMarker* FUN_140a37890(void* parent, BSTArray<QuestMarker*, BSTArrayHeapAllocator>* arArray, const void* arInit)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    QuestMarker* marker = (QuestMarker*)FUN_141b0efd0(DAT_1438cc980, 0xF8, 0, false);
    if (marker != nullptr)
    {
        FUN_1420f1ad0(marker, parent, arInit);
        marker->pVtblDisplayObject = DAT_142d15ca8;
        marker->pVtblEventSink = DAT_142d15cc0;
        FUN_140a38680(&marker->CompassMarkerData);
        FUN_141b426a0(&marker->MajorFrameLabel);
        marker->bShowHUDWarningColor = false;
        FUN_1420f1d40(marker, false);
    }
    else
    {
        marker = nullptr;
    }

    unsigned int capacity = arArray->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> arFunctor(arArray);
    unsigned int index = arArray->AddUninitialized(arFunctor, capacity, 8);
    if (index != 0xFFFFFFFF)
    {
        QuestMarker** slot = (QuestMarker**)arArray->data + index;
        if (slot != nullptr)
            *slot = marker;
    }

    unsigned int count = arArray->size;
    QuestMarker** pBuffer = (QuestMarker**)arArray->data;
    return pBuffer[count - 1];
}
}   // namespace f4m_140a37890

// @f4 0x140a37a20
namespace f4m_140a37a20 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_140a37a20(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140a37a20

// @f4 0x140a37a90
namespace f4m_140a37a90 {
// Scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray of pointers.
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
    ScrapPointerArray* FUN_140a37a90(uint32_t count);
};

// Builds an empty array, then sizes it to count pointers.
ScrapPointerArray* ScrapPointerArray::FUN_140a37a90(uint32_t count)
{
    allocator = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(void*));
    return this;
}
}   // namespace f4m_140a37a90

// @f4 0x140a37b00
namespace f4m_140a37b00 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* FUN_140a37b00(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    FUN_141b10d00(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10d50(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_140a37b00

// @f4 0x140a37b70
namespace f4m_140a37b70 {
// Constructors and array helpers that are not declared in the shared headers yet.
void FUN_141b10d00(BSTArrayBase* array);
uint32_t FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                       uint32_t capacity, uint32_t itemSize);

// Scrap allocator with an embedded array of eight-byte elements.
class BSScrapArrayAllocator {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase array;
};

// Constructs a scrap allocator with room for capacity elements.  src: RTTI
BSScrapArrayAllocator* FUN_140a37b70(BSScrapArrayAllocator* self, uint32_t capacity) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b10d00(&self->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    FUN_141b10d50(&self->array, functor, capacity, 8);
    return self;
}
}   // namespace f4m_140a37b70

// @f4 0x140a37be0
namespace f4m_140a37be0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a37be0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a37be0

// @f4 0x140a37c90
namespace f4m_140a37c90 {
struct HUDMarkerData;  // HUDMarkerData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<HUDMarkerData*, BSScrapArrayAllocator>
struct HUDMarkerDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140a37c90();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void HUDMarkerDataPtrArrayScrap::FUN_140a37c90()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140a37c90

// @f4 0x140a37cc0
namespace f4m_140a37cc0 {
struct HUDFloatingQuestMarkers_QuestMarker;  // HUDFloatingQuestMarkers::QuestMarker
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<HUDFloatingQuestMarkers::QuestMarker*, BSScrapArrayAllocator>
struct HUDFloatingQuestMarkers_QuestMarkerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140a37cc0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void HUDFloatingQuestMarkers_QuestMarkerPtrArrayScrap::FUN_140a37cc0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140a37cc0

// @f4 0x140a37cf0
namespace f4m_140a37cf0 {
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

    void FUN_140a37cf0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140a37cf0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140a37cf0

// @f4 0x140a37d20
namespace f4m_140a37d20 {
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

    void FUN_140a37d20();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140a37d20()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140a37d20

// @f4 0x140a37d50
namespace f4m_140a37d50 {
struct Object_140a37d50
{
    virtual ~Object_140a37d50();
};

void FUN_141b10fc0(BSTArrayBase* base);               // destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // destructor

// An array of owned objects.
struct Array_140a37d50 : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_140a37d50();
};

// Destructor: deletes every element and frees the storage.
void Array_140a37d50::FUN_140a37d50()
{
    if (data)
    {
        Object_140a37d50** element = static_cast<Object_140a37d50**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                if (*element)
                {
                    delete *element;
                }
                ++element;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a37d50

// @f4 0x140a37e40
namespace f4m_140a37e40 {
// src: reasoned name. A part embedded at +0xf8 that is handled first.
class EmbeddedPartF8 {
public:
    void FUN_140a37d50();
};

// src: reasoned name. An object that handles its embedded part and then itself.
class PartOwnerF8 {
public:
    void FUN_140a04fa0();  // handles the object itself
    void FUN_140a37e40();

    char unk00[0xf8];
    EmbeddedPartF8 part;  // f8
};

// Handles the part at +0xf8, then the object.
void PartOwnerF8::FUN_140a37e40()
{
    part.FUN_140a37d50();
    FUN_140a04fa0();
}
}   // namespace f4m_140a37e40

// @f4 0x140a37e70
namespace f4m_140a37e70 {
// FUN_140a37e70: runs FUN_141b427e0 on its part at +0xE8, then FUN_1420f16d0 on itself.
// src: reasoned (name unknown)
struct Inner_140a37e70 {
    uint64_t unk00;  // 00

    void FUN_141b427e0();
};

struct Object_140a37e70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    Inner_140a37e70 part;  // E8

    void FUN_1420f16d0();
    void FUN_140a37e70();
};

void Object_140a37e70::FUN_140a37e70()
{
    part.FUN_141b427e0();
    FUN_1420f16d0();
}
}   // namespace f4m_140a37e70

// @f4 0x140a37f70
namespace f4m_140a37f70 {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class OwnedPolymorphicObject {
public:
    virtual ~OwnedPolymorphicObject();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    OwnedPolymorphicObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* FUN_140a37f70(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a37f70

// @f4 0x140a37fe0
namespace f4m_140a37fe0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (HUDFloatingQuestMarkers), seen only as the member destroyed at +0xf8.
struct HUDFloatingQuestMarkersView {
    char unk000[0xf8];
    char member[8];  // f8
};

void FUN_140a37d50(void* member);  // the member's destructor
void FUN_140a04fa0(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDFloatingQuestMarkers's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0xf8 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* FUN_140a37fe0(HUDFloatingQuestMarkersView* object, unsigned int flags)
{
    FUN_140a37d50(object->member);
    FUN_140a04fa0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140a37fe0
