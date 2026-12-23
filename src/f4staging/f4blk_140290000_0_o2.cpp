// src/f4staging/f4blk_140290000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1402902f0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMusicType_DEFINED")
namespace f4m_1402902f0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMusicType_DEFINED
#define F4_FORM_REFERENCE_BGSMusicType_DEFINED
class BGSMusicType : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1402902f0(FormReference<BGSMusicType>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSMusicType*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402902f0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMusicType_DEFINED")

// @f4 0x140290370
namespace f4m_140290370 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140290370(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140290370

// @f4 0x1402903d0
namespace f4m_1402903d0 {
struct TESRegionSound;  // TESRegionSound
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1402903d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESRegionSoundPtrArray::FUN_1402903d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1402903d0

// @f4 0x140290470
namespace f4m_140290470 {
// src: RTTI
class BGSMusicType : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSMusicType.
BGSMusicType* FUN_140290470(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSMusicType*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140290470

// @f4 0x1402904a0
namespace f4m_1402904a0 {
// FUN_1402904a0: TESRegionDataSound, virtual function slot 0 (the deleting destructor). Clears
// the region sounds, destroys the sound array, runs the TESRegionData teardown, then returns the
// object to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);
void FUN_141b10fc0(BSTArrayBase* a_base);
void FUN_141b11250(BSTArrayHeapAllocator* a_allocator);

class TESRegionDataSound;

void FUN_14028c4d0(TESRegionDataSound* a_data);

class TESRegionDataSound
{
public:
    virtual ~TESRegionDataSound() {}

    void FUN_14028fa80();
    TESRegionDataSound* FUN_1402904a0(unsigned int a_flags);

    unsigned char pad08[0x10];
    BSTArrayHeapAllocator soundsAllocator;
    BSTArrayBase soundsBase;
};

TESRegionDataSound* TESRegionDataSound::FUN_1402904a0(unsigned int a_flags)
{
    this->TESRegionDataSound::~TESRegionDataSound();
    FUN_14028fa80();
    if (soundsAllocator.data) {
        soundsAllocator.Deallocate();
        soundsBase.size = 0;
    }
    FUN_141b10fc0(&soundsBase);
    FUN_141b11250(&soundsAllocator);
    FUN_14028c4d0(this);
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1402904a0

// @f4 0x140290540
namespace f4m_140290540 {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140290540(TESRegionSound* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t TESRegionSoundPtrArray::FUN_140290540(TESRegionSound* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(TESRegionSound*));
    if (index != (uint32_t)-1) {
        new (&static_cast<TESRegionSound**>(data)[index]) TESRegionSound*(item);
    }
    return index;
}
}   // namespace f4m_140290540

// @f4 0x1402905a0
namespace f4m_1402905a0 {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESRegionSoundPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESRegionSound*));
}
}   // namespace f4m_1402905a0

// @f4 0x1402905e0
namespace f4m_1402905e0 {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESRegionSoundPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402905e0

// @f4 0x140290640
namespace f4m_140290640 {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESRegionSoundPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESRegionSound*));
}
}   // namespace f4m_140290640

// @f4 0x140290680
namespace f4m_140290680 {
void FUN_140290680(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140290680

// @f4 0x1402906e0
namespace f4m_1402906e0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1402906e0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1402906e0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1402906e0

// @f4 0x140290780
namespace f4m_140290780 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_140290780(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_140290780(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140290780

// @f4 0x140290810
namespace f4m_140290810 {
struct TESRegionSound;  // TESRegionSound

// BSTArray<TESRegionSound*, BSTArrayHeapAllocator>
struct TESRegionSoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140290810(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESRegionSoundPtrArray::FUN_140290810(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(TESRegionSound*));
    size -= count;
}
}   // namespace f4m_140290810

// @f4 0x140290870
namespace f4m_140290870 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140290870(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140290870(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140290870

// @f4 0x140290900
namespace f4m_140290900 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
void FUN_14028c480(Object* apThis);
extern void* DAT_142c6a358[];
void FUN_14048f3c0(void* apThis);

Object* FUN_140290900(Object* apThis)
{
	FUN_14028c480(apThis);
	apThis->pVtable = DAT_142c6a358;
	FUN_14048f3c0(&apThis->k10);
	return apThis;
}
}   // namespace f4m_140290900

// @f4 0x140290930
namespace f4m_140290930 {
struct WeatherList
{
    void* entries;
    uint32_t count;
    uint32_t capacity;
};

class RegionData;
void FUN_14028c4a0(RegionData* data, const RegionData& source) throw();
void FUN_14048f3c0(WeatherList* list) throw();
void FUN_14048f420(WeatherList* list, const WeatherList& source, uint32_t startIndex) throw();

class __declspec(novtable) RegionData
{
public:
    virtual ~RegionData();
    RegionData(const RegionData& source) throw() { FUN_14028c4a0(this, source); }

    uint8_t flags;
    uint8_t priority;
    bool overrideData;
    uint32_t regionMask;
};

class TESRegionDataWeather : public RegionData
{
public:
    virtual ~TESRegionDataWeather();
    TESRegionDataWeather(const TESRegionDataWeather& source) throw() : RegionData(source)
    {
        FUN_14048f3c0(&weather);
        FUN_14048f420(&weather, source.weather, 0);
    }

    TESRegionDataWeather* FUN_140290930(const TESRegionDataWeather& source);
    WeatherList weather;
};

TESRegionDataWeather* TESRegionDataWeather::FUN_140290930(const TESRegionDataWeather& source)
{
    this->TESRegionDataWeather::TESRegionDataWeather(source);
    return this;
}
}   // namespace f4m_140290930

// @f4 0x140290990
namespace f4m_140290990 {
uint64_t FUN_14028c4a0();
uint64_t FUN_14048f3c0(uint64_t);
class DispatchInterface140290990_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14048f420(uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_142c6a358[];

uint64_t FUN_140290990(uint64_t arg1, uint64_t arg2)
{
    FUN_14028c4a0();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6a358);
    FUN_14048f3c0(arg1 + 0x10);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg2 + 0xa);
    *reinterpret_cast<uint8_t*>(arg1 + 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface140290990_41*>(arg2)->Invoke();
    if (static_cast<uint32_t>(callResult3) != 3) {
        return arg1;
    }
    FUN_14048f420(arg1 + 0x10, arg2 + 0x10, 0);
    return arg1;
}
}   // namespace f4m_140290990

// @f4 0x140290a10
namespace f4m_140290a10 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_14048f7f0(void*);

void FUN_140290a10(Object* apArg1)
{
    FUN_14048f7f0(&apArg1->m10);
}
}   // namespace f4m_140290a10

// @f4 0x140290a20
namespace f4m_140290a20 {
class TESRegionDataWeather;

unsigned int FUN_140290a20(const TESRegionDataWeather*)
{
    return 0x3u;
}
}   // namespace f4m_140290a20

// @f4 0x140290a30
namespace f4m_140290a30 {
struct Result1;
struct Object;

struct Member10_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x8];
	Member10_Result1 k10;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c6a358[];
void FUN_141b0f450(void*, void*);
void FUN_14028c4a0(Result1*, Object*);
void FUN_14048f3c0(void*);
void FUN_14048f420(void*, void*, unsigned int);

Result1* FUN_140290a30(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	if (r1)
	{
	FUN_14028c4a0(r1, apThis);
	r1->pVtable = DAT_142c6a358;
	FUN_14048f3c0(&r1->k10);
	FUN_14048f420(&r1->k10, &apThis->k10, 0);
	return r1;
	}
	return r1;
}
}   // namespace f4m_140290a30

// @f4 0x140290ad0
namespace f4m_140290ad0 {
struct FUN_14028c980_Object;

typedef FUN_14028c980_Object* (*FUN_14028c980_Vfunc20)(FUN_14028c980_Object*);
typedef void (*FUN_14028c980_Vfunc30)(FUN_14028c980_Object*, void*, uint32_t);

struct FUN_14028c980_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    FUN_14028c980_Vfunc20 func20;
    uint64_t unk28;
    FUN_14028c980_Vfunc30 func30;
};

struct FUN_14028c980_Object {
    FUN_14028c980_Vtable* vtable;
};

extern "C" FUN_14028c980_Object* FUN_140290ad0(FUN_14028c980_Object* self, void* param)
{
    FUN_14028c980_Object* result = self->vtable->func20(self);
    FUN_14028c980_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}
}   // namespace f4m_140290ad0

// @f4 0x140290c70
namespace f4m_140290c70 {
struct S {
    char pad00[0x10];
    uint64_t a10;
    uint64_t a18;
};

bool FUN_140290c70(S* self)
{
    int empty = (self->a18 == 0) && (self->a10 == 0);
    return !((unsigned char)empty);
}
}   // namespace f4m_140290c70

// @f4 0x140290c90
namespace f4m_140290c90 {
extern "C" {
    void FUN_14048f3f0(void* param);
    void FUN_14028c4d0(void* param);
}

extern "C" {
    const void* DAT_142c6a358[];
}

void FUN_140290c90(void* param) {
    *(const void**)param = DAT_142c6a358;
    FUN_14048f3f0((uint8_t*)param + 0x10);
    FUN_14028c4d0(param);
}
}   // namespace f4m_140290c90

// @f4 0x140290cc0
namespace f4m_140290cc0 {
class TESRegionDataWeather;
struct RegionWeatherList;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14048f3f0(RegionWeatherList* weather);
void FUN_14028c4d0(TESRegionDataWeather* regionData);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct RegionWeatherList
{
    void* first;
};

class TESRegionDataWeather
{
    void* regionDataState;
    RegionWeatherList weather;

public:
    virtual ~TESRegionDataWeather()
    {
        FUN_14048f3f0(&weather);
        FUN_14028c4d0(this);
    }
};

TESRegionDataWeather* FUN_140290cc0(TESRegionDataWeather* regionData, unsigned int flags)
{
    regionData->TESRegionDataWeather::~TESRegionDataWeather();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, regionData, false);
    }
    return regionData;
}
}   // namespace f4m_140290cc0

// @f4 0x140290d70
namespace f4m_140290d70 {
struct SourceFile;

// Game form; only the type is read here.
struct Form
{
    void* vtable;
    void* unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

// Loader of the file currently being read.
class FileLoader
{
public:
    virtual ~FileLoader();
    virtual SourceFile* GetCurrentFile();
};

// Owner of the loaded data; only the active loader is used here.
struct DataHandler
{
    char unk0000[0x1018];
    FileLoader* loader;
};

extern DataHandler* DAT_1458cf080;

void* FUN_140153690(SourceFile* file, int32_t index);
void FUN_1401549f0(uint32_t* formID, void* fileInfo);
Form* FUN_140152c90(uint32_t formID);

// Saved form ids of a region grass object.
struct RegionGrassData
{
    uint32_t grassID;
    uint32_t modelID;
};

// Grass object of a region: the grass form and, when the grass is valid, its model form.
class TESRegionGrassObject
{
public:
    virtual ~TESRegionGrassObject();

    Form* grass;
    Form* model;

    TESRegionGrassObject() {}
    TESRegionGrassObject* FUN_140290d70(const RegionGrassData* data);

};

// Constructs the grass object in place from its saved form ids.
TESRegionGrassObject* TESRegionGrassObject::FUN_140290d70(const RegionGrassData* data)
{
    this->TESRegionGrassObject::TESRegionGrassObject(); // installs the vtable
    Form* grassForm;
    Form* modelForm;
    if (DAT_1458cf080 && DAT_1458cf080->loader && DAT_1458cf080->loader->GetCurrentFile())
    {
        SourceFile* file = DAT_1458cf080->loader->GetCurrentFile();
        uint32_t formID = data->grassID;
        void* fileInfo = FUN_140153690(file, -1);
        FUN_1401549f0(&formID, fileInfo);
        grassForm = FUN_140152c90(formID);
        formID = data->modelID;
        FUN_1401549f0(&formID, fileInfo);
        modelForm = FUN_140152c90(formID);
    }
    else
    {
        grassForm = FUN_140152c90(data->grassID);
        modelForm = FUN_140152c90(data->modelID);
    }
    grass = 0;
    if (grassForm && grassForm->formType == 0x27)
        grass = grassForm;
    else
        DAT_1458cf080->loader->GetCurrentFile(); // only the file lookup of the warning remains
    model = 0;
    if (grass && modelForm && modelForm->formType == 0x17)
        model = modelForm;
    return this;
}
}   // namespace f4m_140290d70

// @f4 0x140290ef0
namespace f4m_140290ef0 {
// addr: 0x140290ef0
// src: reasoned from disassembly of region grass object factory

class RegionSource_140290ef0 {
public:
    virtual void V00();
    virtual void V01();
    virtual void* GetFirst();
    virtual void* GetSecond();
};

struct GrassObject_140290ef0 {
    void* vtable;
    void* first;
    void* second;
};

extern "C" {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_142c6a3d8[];
void FUN_141b0f450(char* name, uint32_t* state);
void* FUN_141b0efd0(char* manager, uint64_t size, uint32_t alignment, bool aligned);
}

void* FUN_140290ef0(RegionSource_140290ef0* source, void* existing)
{
    if (existing)
        return existing;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    GrassObject_140290ef0* obj = (GrassObject_140290ef0*)FUN_141b0efd0(DAT_1438cc980, 0x18, 0, false);
    if (obj) {
        void* second = source->GetSecond();
        void* first = source->GetFirst();
        obj->vtable = DAT_142c6a3d8;
        obj->second = second;
        obj->first = first;
        return obj;
    }
    return 0;
}
}   // namespace f4m_140290ef0
