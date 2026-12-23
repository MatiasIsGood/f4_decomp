// src/f4staging/f4blk_140020000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14002a000
namespace f4m_14002a000 {
// Does nothing (an empty override or callback).
void FUN_14002a000()
{
}
}   // namespace f4m_14002a000

// @f4 0x14002a010
namespace f4m_14002a010 {
struct ActorHandle_14002a010
{
    uint32_t value;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return (T*)this->data; }
    uint32_t Find(const ActorHandle_14002a010& h) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
            if (GetData()[i].hActor.value == h.value)
                index = i;
        return index;
    }
};

struct BGSSceneFillerData_14002a010
{
    ActorHandle_14002a010 hActor;
    uint32_t unk04;
    bool bFlag;
};

struct BGSSceneFillerMatchFunctor_14002a010
{
};

class Actor;

class BGSSceneFillerSingleton
{
public:
    void UnRegisterSceneFiller(Actor& arActor);

    uint64_t unk00;
    BSTArray<BGSSceneFillerData_14002a010, BSTArrayHeapAllocator> SceneFillers;
};

ActorHandle_14002a010* FUN_140d89690(Actor* actor, ActorHandle_14002a010* result);
uint32_t FUN_14002a610(BSTArray<BGSSceneFillerData_14002a010, BSTArrayHeapAllocator>* array,
    const ActorHandle_14002a010* handle, const BGSSceneFillerMatchFunctor_14002a010* functor);

// src: PC_PDB_2019 0x14002a010
void BGSSceneFillerSingleton::UnRegisterSceneFiller(Actor& arActor)
{
    ActorHandle_14002a010 hActor;
    FUN_140d89690(&arActor, &hActor);
    uint32_t index = SceneFillers.Find(hActor);
    if (index != 0xffffffff && !SceneFillers.GetData()[index].bFlag)
    {
        BGSSceneFillerMatchFunctor_14002a010 functor;
        FUN_14002a610(&SceneFillers, &hActor, &functor);
    }
}
}   // namespace f4m_14002a010

// @f4 0x14002a210
namespace f4m_14002a210 {
// rewrite: select (insights buffy-p48)

// src: PC_PDB_2019 0x14002a210 (declaration types; members are read and written at byte offsets)

void FUN_140029f00(uint8_t*, uint8_t*);
void FUN_140d09c70(uint8_t*, uint32_t);

void FUN_14002a210(uint8_t* self, uint8_t* a1)
{
    uint32_t v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    v0 = ((((uint64_t)(self + 0x8) != (uint64_t)0)) ? (*(uint32_t*)(self + 0x18)) : (0));
    v1 = ((((uint64_t)(self + 0x8) != (uint64_t)0)) ? ((self + 0x8)) : (0));
    FUN_140d09c70(a1, v0);
    if ((v0 != 0)) {
        v2 = 0;
        v3 = (uint64_t)v0;
        do {
            FUN_140029f00((uint8_t*)(*(uint64_t*)(v1) + v2), a1);
            v2 = (v2 + (uint64_t)0xc);
            v3 = (v3 - (uint64_t)1);
        } while ((v3 != (uint64_t)0));
        v4 = v2;
        v5 = v3;
    } else {
        v4 = 0;
        v5 = 0;
    }
}
}   // namespace f4m_14002a210

// @f4 0x14002a290
namespace f4m_14002a290 {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A typed handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class Actor;

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    uint32_t LoadVariableSizedValue();

    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// A point in game time.  src: PC_PDB_2019 AITimeStamp
class AITimeStamp {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTimeStamp;
};

// An actor that fills a scene, and when it was last seen.  src: PC_PDB_2019 BGSSceneFillerData
class BGSSceneFillerData {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadFormID(hActor);
        LastOnScreenTime.LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&bSuspended, sizeof(bSuspended), sizeof(bSuspended));
    }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    AITimeStamp LastOnScreenTime;
    bool bSuspended;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (BSTArray::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiSize);

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// The singleton bases.  src: RTTI (BSTSingletonSDM, BSTSingletonSDMBase, BSTSDMTraits, BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, class Op>
struct BSTSDMTraits {
};

template <class Traits, class Op>
struct BSTSingletonSDMBase : Traits, Op {
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> >, Op<T> > {
};

// The actors that fill scenes.  src: PC_PDB_2019 BGSSceneFillerSingleton
class BGSSceneFillerSingleton : public BSTSingletonSDM<BGSSceneFillerSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator> SceneFillers;
};

// Reads the scene fillers from a save game, then drops them again.  src: PC_PDB_2019 0x14002a290
void BGSSceneFillerSingleton::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    SceneFillers.SetSize(count);
    for (uint32_t i = 0; i < count; ++i) {
        SceneFillers[i].LoadGame(apLoadGameBuffer);
    }
    SceneFillers.Clear();
}
}   // namespace f4m_14002a290

// @f4 0x14002a350
namespace f4m_14002a350 {
extern "C" void FUN_14002a350(void* self)
{
    BSTArrayHeapAllocator* allocator =
        reinterpret_cast<BSTArrayHeapAllocator*>(static_cast<char*>(self) + 8);

    if (allocator->data) {
        allocator->Deallocate();
        reinterpret_cast<BSTArrayBase*>(allocator + 1)->size = 0;
    }
}
}   // namespace f4m_14002a350

// @f4 0x14002a390
namespace f4m_14002a390 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14002a390(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14002a390

// @f4 0x14002a410
namespace f4m_14002a410 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14002a410(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14002a410

// @f4 0x14002a4a0
namespace f4m_14002a4a0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14002a4a0(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14002a4a0

// @f4 0x14002a4c0
namespace f4m_14002a4c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14002a4c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14002a4c0

// @f4 0x14002a510
namespace f4m_14002a510 {
struct ResourceStreamEntry {
    char pad00[0xc];
    volatile uint32_t stateFlags;

    uint32_t GetState() const { return stateFlags & 0x70000000; }
};

extern char* DAT_1438ccfd0;

void FUN_1400041b0(void* queue, ResourceStreamEntry* entry);

struct ResourceStreamRequeueFunctor {
    bool operator()(ResourceStreamEntry** entryRef);
};

// src: reasoned name (requeues an entry whose state is 1 or 2)
bool ResourceStreamRequeueFunctor::operator()(ResourceStreamEntry** entryRef)
{
    ResourceStreamEntry* entry = *entryRef;
    char* manager = DAT_1438ccfd0;
    uint32_t state = entry->GetState();
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, entry);
        entry->GetState(); // the state is re-read after requeueing
    }
    return true;
}
}   // namespace f4m_14002a510

// @f4 0x14002a560
namespace f4m_14002a560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14002a560(ManagedObject* const& object)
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
}   // namespace f4m_14002a560

// @f4 0x14002a5c0
namespace f4m_14002a5c0 {
// src: Fallout 4 1.10.163 disassembly
uint32_t FindArrayElementByFirstWord(const BSTArrayHeapAllocator* allocator,
                                    const uint32_t* key, uint32_t index)
{
    const uint32_t size = reinterpret_cast<const BSTArrayBase*>(allocator + 1)->size;
    uint32_t result = UINT32_MAX;

    for (; index < size && result == UINT32_MAX; ++index)
    {
        const uint32_t* words = static_cast<const uint32_t*>(allocator->data);
        if (words[static_cast<size_t>(index) * 3] == *key)
            result = index;
    }

    return result;
}
}   // namespace f4m_14002a5c0

// @f4 0x14002a610
namespace f4m_14002a610 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class Actor;

class BGSSceneFillerData {
public:
    struct MatchFunctor {
        bool operator()(const BGSSceneFillerData& arData, const BSPointerHandle<Actor>& arHandle) const {
            return arData.hActor.uiHandle == arHandle.uiHandle;
        }
    };

    BSPointerHandle<Actor> hActor;   // name is a guess
    uint32_t uiUnknown04;            // meaning unknown
    uint32_t uiUnknown08;            // meaning unknown
};

template<class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pEntry != rhs.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }

    T* pEntry;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(data); }

    BSTArrayIterator<T> begin() { return size == 0 ? 0 : GetData(); }
    BSTArrayIterator<T> end() { return size == 0 ? 0 : GetData() + size; }

    BSTArrayIterator<T> IteratorAt(unsigned int index) {
        return size == 0 ? 0 : GetData() + index;
    }

    unsigned int IndexOf(BSTArrayIterator<T> item) {
        return static_cast<unsigned int>(item.pEntry - GetData());
    }

    void Remove(unsigned int index, unsigned int count) {
        if (count == size) {
            if (GetData())
                size = 0;
        } else {
            unsigned int trailingCount = size - index - count;
            MoveItems(GetData(), index, index + count, trailingCount, sizeof(T));
            size -= count;
        }
    }
};

// src: PC_PDB_2019 0x14002a610
template<class T, class Functor, class Allocator, class Value>
unsigned int RemoveAllEqual(BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor)
{
    unsigned int originalSize = arArray.size;
    for (BSTArrayIterator<T> item = arArray.begin(); item != arArray.end();) {
        if (arFunctor(*item, arValue)) {
            unsigned int index = arArray.IndexOf(item);
            arArray.Remove(index, 1);
            item = arArray.IteratorAt(index);
        } else
            ++item;
    }
    return originalSize - arArray.size;
}

template unsigned int RemoveAllEqual<BGSSceneFillerData, BGSSceneFillerData::MatchFunctor, BSTArrayHeapAllocator,
    BSPointerHandle<Actor> >(BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>&, const BSPointerHandle<Actor>&,
    const BGSSceneFillerData::MatchFunctor&);
}   // namespace f4m_14002a610

// @f4 0x14002a810
namespace f4m_14002a810 {
struct BGSSceneFillerData;  // BGSSceneFillerData

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSSceneFillerDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14002a810

// @f4 0x14002a840
namespace f4m_14002a840 {
struct ObjectHandle {
    unsigned int value;
    ObjectHandle(const ObjectHandle& other) : value(other.value) {}
};
extern ObjectHandle DAT_1438cce04;

class BGSSceneFillerData {
    ObjectHandle handle;
    float value;
    bool active;

public:
    BGSSceneFillerData() : handle(DAT_1438cce04), value(0.0f), active(false) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x14002a840
void BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BGSSceneFillerData* next = static_cast<BGSSceneFillerData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        new (next + i) BGSSceneFillerData;
}
}   // namespace f4m_14002a840

// @f4 0x14002a880
namespace f4m_14002a880 {
// Does nothing (an empty override or callback).
void FUN_14002a880()
{
}
}   // namespace f4m_14002a880

// @f4 0x14002a890
namespace f4m_14002a890 {
struct Object;

struct Object
{
	float f0;
};

extern float DAT_145ac7a08;

float FUN_14002a890(Object* apThis)
{

	return DAT_145ac7a08 - apThis->f0;
}
}   // namespace f4m_14002a890

// @f4 0x14002a8a0
namespace f4m_14002a8a0 {
int64_t FUN_0(const int64_t* first, const int64_t* last)
{
    return (*last - *first) / 12;
}
}   // namespace f4m_14002a8a0

// @f4 0x14002a8d0
namespace f4m_14002a8d0 {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned FUN_14002a8d0(Obj* self) { return (self->m_value >> 21) & 1; }
}   // namespace f4m_14002a8d0

// @f4 0x14002a8e0
namespace f4m_14002a8e0 {
struct BGSSceneFillerData;  // BGSSceneFillerData

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSSceneFillerDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(BGSSceneFillerData) */);
}
}   // namespace f4m_14002a8e0

// @f4 0x14002a910
namespace f4m_14002a910 {
struct Array12 : BSTArrayHeapAllocator, BSTArrayBase
{
};

void FUN_14002a910(Array12* array, uint32_t index, uint32_t count)
{
    if (count == array->size) {
        if (array->data)
            array->size = 0;
    } else {
        array->MoveItems(array->data, index, index + count,
                         array->size - index - count, 12);
        array->size -= count;
    }
}
}   // namespace f4m_14002a910

// @f4 0x14002a970
namespace f4m_14002a970 {
struct BGSSceneFillerData_14002a970
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct BSTArrayIterator_14002a970
{
    explicit BSTArrayIterator_14002a970(BGSSceneFillerData_14002a970* p) : ptr(p) {}
    BSTArrayIterator_14002a970(const BSTArrayIterator_14002a970& other) : ptr(other.ptr) {}
    BGSSceneFillerData_14002a970* ptr;
};

struct BSTArray_14002a970
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BSTArrayIterator_14002a970 FUN_14002a970(BSTArrayIterator_14002a970 aWhere);
};

BSTArrayIterator_14002a970 BSTArray_14002a970::FUN_14002a970(BSTArrayIterator_14002a970 aWhere)
{
    BSTArrayIterator_14002a970 where(aWhere);
    BGSSceneFillerData_14002a970*& pos = where.ptr;
    BGSSceneFillerData_14002a970* data = (BGSSceneFillerData_14002a970*)allocator.data;
    uint32_t index = (uint32_t)(pos - data);
    if (base.size == 1) {
        if (allocator.data)
            base.size = 0;
    } else {
        base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, 12);
        base.size--;
    }
    if (base.size == 0)
        return BSTArrayIterator_14002a970(0);
    return BSTArrayIterator_14002a970((BGSSceneFillerData_14002a970*)allocator.data + index);
}
}   // namespace f4m_14002a970

// @f4 0x14002aa30
namespace f4m_14002aa30 {
struct BGSSceneFillerData;  // BGSSceneFillerData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_14002a840(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BGSSceneFillerDataArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 12  /* sizeof(BGSSceneFillerData) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 12  /* sizeof(BGSSceneFillerData) */);
        }
        if (result) {
            FUN_14002a840(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_14002a840(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14002aa30

// @f4 0x14002ab20
namespace f4m_14002ab20 {
// src: PC_PDB_2019 0x14002ab20 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here and
// SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size to
// SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// bool 0x140006c00; SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (QString)
class BSFixedString
{
public:
    const char* QString() const;

private:
    void* pData;
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 22, QType and SaveGame in slots 23 and 24)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
};

namespace IAIWorldLocationSaveLoadUtils
{
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const IAIWorldLocation* apLocation);
}

// Saves whether there is a location and, when there is, its type's name and then the location itself. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void IAIWorldLocationSaveLoadUtils::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const IAIWorldLocation* apLocation)
{
    bool bhasLocation = apLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
    {
        apSaveGameBuffer->SaveString(apLocation->QType().QString(), 0);
        apLocation->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_14002ab20

// @f4 0x14002abc0
namespace f4m_14002abc0 {
// src: PC_PDB_2019 0x14002abc0
// IAIWorldLocationSaveLoadUtils::LoadGame (Shared/AI/IAIWorldLocation.cpp): reads the saved location's factory name,
// creates the location through the IAIWorldLocation factory and lets it load itself.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

    const char* data;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

// src: PC_PDB_2019 (BGSLoadGameBuffer, reduced)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);
};

// BGSLoadGameBuffer::LoadString (src: PC_PDB_2019)
void FUN_140d06d40(BGSLoadGameBuffer* apBuffer, BSFixedString& arString);

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class BGSSaveFormBuffer;
class TESObjectREFR;
class TESWorldSpace;
class BGSWorldLocation;

// src: PC_PDB_2019 (IAIWorldLocation; slot names from the BGSAIWorldLocationRefRadius vtable)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();                                         // 00
    virtual IAIWorldLocation* Clone() const = 0;                         // 01
    virtual void RecycleChildren() const = 0;                            // 02
    virtual void Unk_03() = 0;                                           // 03
    virtual void Unk_04() = 0;                                           // 04
    virtual bool IsRefAt(TESObjectREFR* apRef) const = 0;                // 05
    virtual void Unk_06() = 0;                                           // 06
    virtual void Unk_07() = 0;                                           // 07
    virtual void Unk_08() = 0;                                           // 08
    virtual TESWorldSpace* GetWorldSpace() const = 0;                    // 09
    virtual float GetOuterBoundRadius() const = 0;                       // 0a
    virtual void Unk_0B() = 0;                                           // 0b
    virtual bool IsMobile() const = 0;                                   // 0c
    virtual bool GetPathingShouldOrientAtEnd() const = 0;                // 0d
    virtual void Unk_0E() = 0;                                           // 0e
    virtual void Unk_0F() = 0;                                           // 0f
    virtual bool GetWorldLocation(BGSWorldLocation& arLocation) const = 0;   // 10
    virtual void Unk_11() = 0;                                           // 11
    virtual void Unk_12() = 0;                                           // 12
    virtual bool IsValid() const = 0;                                    // 13
    virtual void Unk_14() = 0;                                           // 14
    virtual float GetHeight() const = 0;                                 // 15
    virtual void Unk_16();                                               // 16
    virtual void Unk_17() = 0;                                           // 17
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;    // 18
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;      // 19
};

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, const IBSTCreator<T>*>)
template <class T>
struct CreatorMapEntry
{
    BSFixedString key;                  // 00
    const IBSTCreator<T>* value;        // 08
    CreatorMapEntry* next;              // 10
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<BSFixedString, const IBSTCreator<T>*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef CreatorMapEntry<IAIWorldLocation> Entry;

    Entry* find(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.data, 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->next)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->next;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(const Key& akKey, const Creator*& arValue) const
    {
        Entry* pEntry = find(akKey);
        if (pEntry)
        {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    char pad00[0xc];                    // 00
    unsigned int uiCapacity;            // 0c
    char pad10[0x8];                    // 10
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 1a0
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> IAIWorldLocationFactory;

namespace IAIWorldLocationSaveLoadUtils
{
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, const IAIWorldLocation*& apLocation);
}

void IAIWorldLocationSaveLoadUtils::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, const IAIWorldLocation*& apLocation) throw()
{
    bool bhasLocation = false;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, 1, 1);
    if (bhasLocation) {
        BSFixedString string;
        FUN_140d06d40(apLoadGameBuffer, string);
        IAIWorldLocation* pLocation = 0;
        const IBSTCreator<IAIWorldLocation>* pCreator;
        if (BSTSingletonImplicit<IAIWorldLocationFactory>::QInstance().GetAt(string, pCreator) && pCreator)
            pLocation = pCreator->Create();
        pLocation->LoadGame(apLoadGameBuffer);
        apLocation = pLocation;
    }
}
}   // namespace f4m_14002abc0

// @f4 0x14002acc0
namespace f4m_14002acc0 {
void FUN_141b41ca0(void*);
void FUN_141b10d00(void*);

void* FUN_14002acc0(void* self)
{
    FUN_141b41ca0(self);
    *(uint32_t*)((char*)self + 8) = 0x80000000;
    FUN_141b10d00((char*)self + 0x18);
    *(char*)((char*)self + 0x20) = 0;
    return self;
}
}   // namespace f4m_14002acc0

// @f4 0x14002ad00
namespace f4m_14002ad00 {
void FUN_141b41d40(void*);
void FUN_141b10d00(void*);

void* FUN_14002ad00(void* self)
{
    FUN_141b41d40(self);
    *(uint32_t*)((char*)self + 8) = 0x80000000;
    FUN_141b10d00((char*)self + 0x18);
    *(char*)((char*)self + 0x20) = 0;
    return self;
}
}   // namespace f4m_14002ad00

// @f4 0x14002ad40
namespace f4m_14002ad40 {
void FUN_141b41d70(void*);
void FUN_14002cec0(void*, void*);

void* FUN_14002ad40(void* dst, void* src)
{
    FUN_141b41d70(dst);
    FUN_14002cec0((char*)dst + 8, (char*)src + 8);
    *(char*)((char*)dst + 0x20) = *(char*)((char*)src + 0x20);
    return dst;
}
}   // namespace f4m_14002ad40

// @f4 0x14002ad80
namespace f4m_14002ad80 {
// src: PC_PDB_2019 (class name).  Equal strings share one pool entry, so equality compares the entries.
class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

// src: PC_PDB_2019 (class name).  Reasoned layout: the items live in the object itself while the high bit of the
// capacity word is set, otherwise on the heap.
template <class T, unsigned int N>
class BSTSmallArray {
public:
    enum { LOCAL_STORAGE = 0x80000000 };

    unsigned int size() const { return uiSize; }

    const T& operator[](unsigned int auiIndex) const
    {
        return ((uiCapacity & LOCAL_STORAGE) ? kStorage.aLocal : kStorage.pHeap)[auiIndex];
    }

    unsigned int Find(const T& arItem) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xffffffff; ++i) {
            if (((uiCapacity & LOCAL_STORAGE) ? kStorage.aLocal : kStorage.pHeap)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    unsigned int uiCapacity;  // 00
    union Storage {
        T* pHeap;
        T aLocal[N];
    } kStorage;               // 08
    unsigned int uiSize;      // 10
};

// src: PC_PDB_2019 (class and member names, layout)
class ImportantEventData {
public:
    bool operator==(const ImportantEventData& arOther) const;

    BSFixedString EventName;                          // 00
    BSTSmallArray<BSFixedString, 1> ClipGeneratorNameA;  // 08
    bool bMotionDriven;                               // 20
};

// src: PC_PDB_2019 0x14002ad80
bool ImportantEventData::operator==(const ImportantEventData& arOther) const
{
    bool bEqual;
    if (EventName != arOther.EventName || ClipGeneratorNameA.size() != arOther.ClipGeneratorNameA.size() ||
        bMotionDriven != arOther.bMotionDriven) {
        bEqual = false;
    } else {
        bEqual = true;
        for (unsigned int i = 0; bEqual && i < ClipGeneratorNameA.size(); ++i)
            bEqual = arOther.ClipGeneratorNameA.Find(ClipGeneratorNameA[i]) != 0xffffffff;
    }
    return bEqual;
}
}   // namespace f4m_14002ad80

// @f4 0x14002ae50
namespace f4m_14002ae50 {
class NiObject {
public:
    bool FUN_14002ae50(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_14002ae50(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_14002ae50

// @f4 0x14002ae60
namespace f4m_14002ae60 {
extern void* DAT_1458cec20;
extern unsigned char DAT_1458cec30[];

void* FUN_14002b030(void* source);

void FUN_14002ae60()
{
    if (DAT_1458cec20 == NULL)
    {
        DAT_1458cec20 = FUN_14002b030(DAT_1458cec30);
    }
}
}   // namespace f4m_14002ae60

// @f4 0x14002ae90
namespace f4m_14002ae90 {
extern void* DAT_1458cec20;

void FUN_14002ae90()
{
    void* p = DAT_1458cec20;
    if (p) {
        void** vt = *(void***)p;
        ((void (*)(void*, int))vt[0])(p, 0);
        DAT_1458cec20 = nullptr;
    }
}
}   // namespace f4m_14002ae90

// @f4 0x14002aec0
namespace f4m_14002aec0 {
extern void* DAT_1458cec20;
void FUN_14002b3f0(void*, void*, void*, void*);

void FUN_14002aec0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14002b3f0(DAT_1458cec20, apArg1, apArg2, apArg3);
}
}   // namespace f4m_14002aec0

// @f4 0x14002aee0
namespace f4m_14002aee0 {
extern void* DAT_1458cec20;
void FUN_14002b530(void*, void*, void*);

void FUN_14002aee0(void* apArg1, void* apArg2)
{
    FUN_14002b530(DAT_1458cec20, apArg1, apArg2);
}
}   // namespace f4m_14002aee0

// @f4 0x14002af00
namespace f4m_14002af00 {
// src: the AnimEventInfoDirectory string literal returned by this getter.
const char* GetAnimEventInfoDirectory()
{
    return "Meshes/AnimTextData/AnimEventInfo/";
}
}   // namespace f4m_14002af00

// @f4 0x14002af10
namespace f4m_14002af10 {
namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString: a pooled string, compared by its entry)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;
    unsigned int QLength() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

namespace BSSubBehaviorUtils
{
    bool DoesBehaviorWrap(const char* apBehaviorName);
}

namespace
{
    // src: PC_PDB_2019 (the behavior graph data of one behavior: the name it is remapped to at 0x18; name assumed)
    struct BehaviorGraphSpecificData
    {
        char cData00[0x18];
        BSFixedString sRemappedName;   // 0x18
    };

    // src: PC_PDB_2019 (BSTHashMap<BSFixedString, BehaviorGraphSpecificData*>: the capacity at 0x0c, the end marker at
    // 0x18, the entries at 0x28)
    class BehaviorDataMap
    {
    public:
        struct Entry
        {
            BSFixedString kKey;                  // 0x00
            BehaviorGraphSpecificData* pValue;   // 0x08
            Entry* pNext;                        // 0x10
        };

        const Entry* Find(const BSFixedString& arKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                    do
                    {
                        if (pEntry->kKey == arKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pEndMarker);
            }
            return pFound;
        }

        bool GetAt(const BSFixedString& arKey, BehaviorGraphSpecificData*& arpValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
            const Entry* pEntry = Find(arKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                arpValue = pEntry->pValue;
            return bFound;
        }

        char cData00[0x0c];
        unsigned int uiCapacity;   // 0x0c
        char cData10[0x18 - 0x10];
        Entry* pEndMarker;         // 0x18
        char cData20[0x28 - 0x20];
        Entry* pEntries;           // 0x28
    };

    // src: PC_PDB_2019 (BehaviorGraphSpecificDataLookupSingleton: its data by behavior name at 0x18)
    class BehaviorGraphSpecificDataLookupSingleton
    {
    public:
        bool GetRemappedBehaviorName(BSFixedString& arName);

        char cData00[0x18];
        BehaviorDataMap kDataByName;   // 0x18
    };
}

extern BehaviorGraphSpecificDataLookupSingleton* DAT_1458cec20;   // the lookup singleton

namespace BehaviorNameRemappingSingleton
{
    bool GetRemappedBehaviorName(BSFixedString& arRootBehaviorName);
}

// Follows one remap of a wrapping behavior: true when the name was replaced by the next one in the chain.
inline bool FollowWrappedBehavior(BSFixedString& arName)
{
    BehaviorGraphSpecificDataLookupSingleton* pLookup = DAT_1458cec20;
    if (!BSSubBehaviorUtils::DoesBehaviorWrap(arName.QString()))
        return false;
    BehaviorGraphSpecificData* pData;
    if (!pLookup->kDataByName.GetAt(arName, pData) || !pData || !pData->sRemappedName.QLength())
        return false;
    arName = pData->sRemappedName;
    return true;
}

// Remaps a behavior name, then follows the remapped names of wrapping behaviors to the end of the chain.
// src: PC_PDB_2019 0x14002af10
bool BehaviorNameRemappingSingleton::GetRemappedBehaviorName(BSFixedString& arRootBehaviorName)
{
    const bool bRemapped = DAT_1458cec20->GetRemappedBehaviorName(arRootBehaviorName);
    while (bRemapped && FollowWrappedBehavior(arRootBehaviorName))
    {
    }
    return bRemapped;
}
}   // namespace f4m_14002af10
