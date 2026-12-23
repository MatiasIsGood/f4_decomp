// src/f4staging/f4blk_1404a0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>

// @f4 0x1404a2010
namespace f4m_1404a2010 {
struct CameraShot
{
    void* vtable;
    void* formSource;
    uint32_t flags;

    bool IsInitialized() const
    {
        return (flags & 8) ? true : false;
    }
};

void FUN_140152bc0(CameraShot* shot);
bool FUN_14049fd10(CameraShot* shot, bool linkNextShot);

struct CameraShotArray
{
    void* vtable;
    CameraShot** entries;
    uint16_t capacity;
    uint16_t length;
    uint16_t count;
    uint16_t growth;

    void ClearAt(uint32_t index)
    {
        if (index >= length)
            length = static_cast<uint16_t>(index + 1);
        else if (entries[index])
            count += static_cast<uint16_t>(-1);
        entries[index] = 0;
    }
};
void FUN_1404a2740(CameraShotArray* shots);

struct CameraRegistry
{
    void* vtable;
    void* pathData;
    void* shotData;
    void* sourceData;
    CameraShotArray shots;

    void FUN_1404a2010();
};

void CameraRegistry::FUN_1404a2010()
{
    const uint32_t length = shots.length;
    for (uint32_t index = 0; index < length; ++index)
    {
        CameraShot* shot = shots.entries[index];
        if (shot && !shot->IsInitialized())
        {
            FUN_140152bc0(shot);
            if (!FUN_14049fd10(shot, false))
                continue;
        }
        shots.ClearAt(index);
    }
    return FUN_1404a2740(&shots);
}
}   // namespace f4m_1404a2010

// @f4 0x1404a20e0
namespace f4m_1404a20e0 {
class BGSCameraPath : public TESForm
{
};

class TESObjectREFR;

// Gamebryo NiTArray (16-bit sizes)
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();

    unsigned short GetSize() const { return m_usSize; }
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void RemoveAll()
    {
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = 0;
        m_usSize = 0;
        m_usESize = 0;
    }

    T* m_pBase;                 // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// Gamebryo NiTLargeArray (32-bit sizes)
template <class T>
class NiTLargePrimitiveArray
{
public:
    virtual ~NiTLargePrimitiveArray();

    unsigned int GetSize() const { return m_uiSize; }
    void RemoveAll()
    {
        for (unsigned int i = 0; i < m_uiSize; i++)
            m_pBase[i] = 0;
        m_uiSize = 0;
        m_uiESize = 0;
    }

    T* m_pBase;                 // 0x08
    unsigned int m_uiMaxSize;   // 0x10
    unsigned int m_uiSize;      // 0x14
    unsigned int m_uiESize;     // 0x18
    unsigned int m_uiGrowBy;    // 0x1c
};

class NiFormArray : public NiTLargePrimitiveArray<TESForm*>
{
public:
    TESForm* GetFormAt(unsigned int uiIndex) const;
};

extern TESForm* DAT_1459d9848;

class BGSCameraPathManager
{
public:
    void DestroyRootPathArrayForms();

    NiFormArray PathArray;                              // 0x00
    NiTPrimitiveArray<BGSCameraPath*> LoadedPathArray;  // 0x20
    TESObjectREFR* pEvaluatingActionRef;                // 0x38
};

// src: PC_PDB_2019 0x1404a20e0
void BGSCameraPathManager::DestroyRootPathArrayForms()
{
    unsigned int uiCount = PathArray.GetSize();
    for (unsigned int i = 0; i < uiCount; i++)
    {
        BGSCameraPath* pPath = dynamic_cast<BGSCameraPath*>(PathArray.GetFormAt(i));
        if (pPath)
            delete pPath;
    }
    unsigned int uiLoaded = LoadedPathArray.GetSize();
    for (unsigned int i = 0; i < uiLoaded; i++)
    {
        BGSCameraPath* pPath = LoadedPathArray.GetAt(i);
        if (pPath)
            delete pPath;
    }
    LoadedPathArray.RemoveAll();
    DAT_1459d9848 = 0;
    PathArray.RemoveAll();
}
}   // namespace f4m_1404a20e0

// @f4 0x1404a21e0
namespace f4m_1404a21e0 {
// Returns the object itself.
void* FUN_1404a21e0(void* self) { return self; }
}   // namespace f4m_1404a21e0

// @f4 0x1404a21f0
namespace f4m_1404a21f0 {
struct ConditionItem;
struct CameraTarget;
struct CameraContext;

struct FormHeader
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct BGSCameraPath
{
    FormHeader form;
    ConditionItem* conditions;
    BGSCameraPath* parentPath;
    BGSCameraPath* previousPath;
};

struct CameraPathCollection
{
    void* allocator;
    BGSCameraPath** paths;
    uint32_t capacity;
    uint32_t count;
    CameraContext* selectionContext;
    CameraTarget* dialogueSubject;
    CameraTarget* dialogueTarget;
    CameraTarget* previousTarget;
    CameraTarget* activeTarget;
};

BGSCameraPath* FUN_1401e21e0(CameraPathCollection* collection, uint32_t index);
BGSCameraPath* FUN_1404a0420(BGSCameraPath* path, CameraTarget* target, CameraContext* context);
bool FUN_1404a0340(const BGSCameraPath* path);

BGSCameraPath* FUN_1404a21f0(CameraPathCollection* collection, CameraTarget* target, CameraContext* context, uint32_t* selection)
{
    collection->activeTarget = target;
    BGSCameraPath* selected = nullptr;
    if (target)
    {
        const uint32_t count = collection->count;
        bool searching = true;
        for (uint32_t index = 0; index < count && searching; ++index)
        {
            BGSCameraPath* path = FUN_1401e21e0(collection, index);
            if (path)
            {
                selected = FUN_1404a0420(path, target, context);
            }
            if (selected)
            {
                searching = false;
            }
        }
        if (selected && FUN_1404a0340(selected) && (selected->previousPath || selected->parentPath))
        {
            selected = nullptr;
        }
    }
    if (!selected)
    {
        *selection = 0;
    }
    collection->activeTarget = nullptr;
    return selected;
}
}   // namespace f4m_1404a21f0

// @f4 0x1404a22e0
namespace f4m_1404a22e0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404a22e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a22e0

// @f4 0x1404a2360
namespace f4m_1404a2360 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404a2360(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a2360

// @f4 0x1404a23f0
namespace f4m_1404a23f0 {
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

bool FUN_1404a23f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404a23f0

// @f4 0x1404a2440
namespace f4m_1404a2440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404a2440(ManagedObject* const& object)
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
}   // namespace f4m_1404a2440

// @f4 0x1404a24c0
namespace f4m_1404a24c0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404a24c0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404a24c0

// @f4 0x1404a24e0
namespace f4m_1404a24e0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404a24e0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404a24e0

// @f4 0x1404a2510
namespace f4m_1404a2510 {
// NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> (Gamebryo array of 8-byte BGSCameraPath* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_BGSCameraPath {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> (src: RTTI)
extern const void* const DAT_142c8b690[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>>(maxSize, growBy)
NiTArray_BGSCameraPath* ConstructNiTArray_BGSCameraPath(NiTArray_BGSCameraPath* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142c8b690;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_1404a2510

// @f4 0x1404a2560
namespace f4m_1404a2560 {
// NiTPrimitiveArray<BGSCameraPath*>, a NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_BGSCameraPath {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*>> base and of NiTPrimitiveArray<BGSCameraPath*> (src: RTTI)
extern const void* const DAT_142c8b690[];
extern const void* const DAT_142c8b6a0[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<BGSCameraPath*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_BGSCameraPath* ConstructNiTPrimitiveArray_BGSCameraPath(NiTPrimitiveArray_BGSCameraPath* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142c8b690;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142c8b6a0;
    return array;
}
}   // namespace f4m_1404a2560

// @f4 0x1404a2600
namespace f4m_1404a2600 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c8b690[];
void FUN_141b3d920(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1404a2600(void** self, uint32_t flags) {
    self[0] = DAT_142c8b690;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1404a2600

// @f4 0x1404a2670
namespace f4m_1404a2670 {
// NiTPrimitiveArray<BGSCameraPath *> scalar deleting destructor // src: PDB 1.10.155

extern const void *DAT_142c8b690[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void *FUN_141b3d920(void *ptr);
void FUN_141b0f450(unsigned char *cbuffer, unsigned int *uiinitFence);
void FUN_141b0f2e0(unsigned char *cbuffer, void *ptr, int a3);

void *FUN_1404a2670(void *pThis, int a2)
{
    *(const void **)(pThis) = DAT_142c8b690;
    FUN_141b3d920(*(void **)((char *)pThis + 8));
    if ((a2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, pThis, 0);
    }
    return pThis;
}
}   // namespace f4m_1404a2670

// @f4 0x1404a26e0
namespace f4m_1404a26e0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void FUN_1404a29d0(Object* object, uint32_t count, uint16_t capacity);
void FUN_1404a2910(Object* object, uint32_t count, void* source);

uint32_t FUN_1404a26e0(Object* object, void* source)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        FUN_1404a29d0(object, count + object->unknown016, capacity);
    FUN_1404a2910(object, count, source);
    return count;
}
}   // namespace f4m_1404a26e0

// @f4 0x1404a2740
namespace f4m_1404a2740 {
extern "C" void* FUN_141b3d6c0(uint64_t size);
extern "C" void FUN_141b3d920(void* ptr);

struct Cls_140127b50 {
    uint8_t unk00[8];
    void** data;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t unk14;
};

extern "C" void FUN_1404a2740(Cls_140127b50* self)
{
    uint16_t ax = self->unk14;
    uint16_t dx = self->unk12;
    if (ax == dx) {
        return;
    }
    uint16_t di = 0;
    if (ax != 0) {
        uint16_t cx = di;
        uint16_t r8w = di;
        if (di < dx) {
            do {
                void** r9 = self->data;
                void* rdx = r9[cx];
                if (rdx != nullptr) {
                    if (r9[r8w] != rdx) {
                        r9[r8w] = rdx;
                    }
                    ++r8w;
                }
                ++cx;
            } while (cx < self->unk12);
        }
    }
    uint16_t ax2 = self->unk14;
    void** rsi = self->data;
    self->unk12 = ax2;
    self->unk10 = ax2;
    if (ax2 != 0) {
        void** rax = static_cast<void**>(FUN_141b3d6c0(static_cast<uint64_t>(ax2) << 3));
        self->data = rax;
        if (di < self->unk12) {
            do {
                uint16_t idx = di;
                ++di;
                self->data[idx] = rsi[idx];
            } while (di < self->unk12);
        }
    } else {
        self->data = nullptr;
    }
    FUN_141b3d920(rsi);
}
}   // namespace f4m_1404a2740

// @f4 0x1404a2910
namespace f4m_1404a2910 {
// src: New Vegas Pointer-array FUN_1404a2910 with occupied-entry count reference.
struct PointerArray {
    virtual ~PointerArray();
    char** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    void FUN_1404a2910(unsigned int uiIndex, char* const& element);
};
void PointerArray::FUN_1404a2910(unsigned int uiIndex, char* const& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != 0)
                m_usESize++;
        }
        else
        {
            if (element != 0)
            {
                if (m_pBase[uiIndex] == 0)
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != 0)
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
}   // namespace f4m_1404a2910

// @f4 0x1404a2980
namespace f4m_1404a2980 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void FUN_1404a29d0(unsigned int capacity);
    void FUN_1404a2910(unsigned int index, char* const& element);
    unsigned int FUN_1404a2980(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::FUN_1404a2980(unsigned int index, char* const& element)
{
    if (index >= capacity)
        FUN_1404a29d0(index + growth);
    FUN_1404a2910(index, element);
    return index;
}
}   // namespace f4m_1404a2980

// @f4 0x1404a29d0
namespace f4m_1404a29d0 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* FUN_141b3d6c0(size_t size);
void FUN_141b3d920(void* memory);

void FUN_1404a29d0(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(FUN_141b3d6c0(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    FUN_141b3d920(oldData);
}
}   // namespace f4m_1404a29d0

// @f4 0x1404a2b30
namespace f4m_1404a2b30 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404a2b30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a2b30

// @f4 0x1404a2b80
namespace f4m_1404a2b80 {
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

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1404a2b80(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404a2b80

// @f4 0x1404a2bf0
namespace f4m_1404a2bf0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1404a2bf0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1404a2bf0

// @f4 0x1404a2c50
namespace f4m_1404a2c50 {
// FUN_1404a2c50: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1404a2c50;

class Checker_1404a2c50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1404a2c50* a_item);  // 20
};

struct Callback_1404a2c50 {
    bool*              result;   // 00
    Checker_1404a2c50* checker;  // 08

    uint32_t FUN_1404a2c50(void* a_key, Item_1404a2c50* a_item);
};

uint32_t Callback_1404a2c50::FUN_1404a2c50(void* a_key, Item_1404a2c50* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1404a2c50

// @f4 0x1404a2c90
namespace f4m_1404a2c90 {
uint64_t FUN_140151e30();
uint64_t FUN_14015fd20(uint64_t);
uint64_t FUN_14015af70(uint64_t);
uint64_t FUN_14072aa00(uint64_t);

extern unsigned char DAT_142c8b828[];
extern unsigned char DAT_142c8ba88[];
extern unsigned char DAT_142c8bae8[];

uint64_t FUN_1404a2c90(uint64_t arg1)
{
    FUN_140151e30();
    FUN_14015fd20(arg1 + 0x20);
    FUN_14015af70(arg1 + 0x50);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c8b828);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142c8ba88);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142c8bae8);
    FUN_14072aa00(arg1 + 0xa0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x63;
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = 2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x7c) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x84) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8c) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x94) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x9c) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x64) = 2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x78) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x6c) = 3;
    return arg1;
}
}   // namespace f4m_1404a2c90

// @f4 0x1404a2d50
namespace f4m_1404a2d50 {
uint64_t FUN_1404a6370(uint64_t);
uint64_t FUN_14072aa20(uint64_t);
uint64_t FUN_14015fd60(uint64_t);
uint64_t FUN_140152030(uint64_t);

extern unsigned char DAT_142c8b828[];
extern unsigned char DAT_142c8ba88[];
extern unsigned char DAT_142c8bae8[];
extern uint64_t DAT_1436eb8d0;
extern unsigned char DAT_142c4bf38[];

uint64_t FUN_1404a2d50(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c8b828);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_142c8ba88);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142c8bae8);
    const uint64_t value4 = DAT_1436eb8d0;
    FUN_1404a6370(value4);
    FUN_14072aa20(arg1 + 0xa0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_142c4bf38);
    FUN_14015fd60(arg1 + 0x20);
    return FUN_140152030(arg1);
}
}   // namespace f4m_1404a2d50

// @f4 0x1404a2dd0
namespace f4m_1404a2dd0 {
// Reset a record to its defaults; returns 0. src: reasoned name

struct Set1404a2dd0 {
    uint64_t u00, u08, u10, u18, u20, u28;
    uint64_t u30, u38, u40, u48, u50, u58;   // up to 0x60
    uint32_t count;                          // 0x60
};

int FUN_1404a2dd0(Set1404a2dd0* self)
{
    char* base = (char*)self;

    self->count = 2;
    *(uint64_t*)(base + 0x64) = 2;
    *(float*)(base + 0x78) = 1.0f;
    *(uint32_t*)(base + 0x6c) = 3;
    *(uint64_t*)(base + 0x70) = 0;
    *(uint64_t*)(base + 0x7c) = 0;
    *(uint64_t*)(base + 0x84) = 0;
    *(uint64_t*)(base + 0x8c) = 0;
    *(uint64_t*)(base + 0x94) = 0;
    *(uint32_t*)(base + 0x9c) = 0;
    return 0;
}
}   // namespace f4m_1404a2dd0

// @f4 0x1404a2e20
namespace f4m_1404a2e20 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char m8; // +0x8
};

void FUN_14072aec0(void*);

void FUN_1404a2e20(Object* apArg1)
{
    FUN_14072aec0(&apArg1->m8);
}
}   // namespace f4m_1404a2e20

// @f4 0x1404a2e40
namespace f4m_1404a2e40 {
extern "C" void FUN_14072aae0(void* self, void* obj);
extern "C" void FUN_140153d70(void* self, uint8_t flag);

extern "C" void FUN_1404a2e40(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t flags = *reinterpret_cast<uint32_t*>(p + 0x10);
    uint8_t bit = static_cast<uint8_t>(flags >> 3);
    if ((bit & 1) != 0) {
        return;
    }
    FUN_14072aae0(p + 0xA0, self);
    FUN_140153d70(self, 1);
}
}   // namespace f4m_1404a2e40

// @f4 0x1404a2e80
namespace f4m_1404a2e80 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CTDA = 0x41445443,
};

class TESFile
{
public:
    uint32_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};


// src: symbol map (TESCondition::Load)
class TESCondition
{
public:
    void Load(TESFile* file);

    void* m_head;       // 00
};

class TESImageSpaceModifier;

// DATA of a camera shot.  src: reasoned name (0x40 bytes, 8-aligned: cleared with qword stores before every read)
struct CameraShotData
{
    uint64_t m_values[0x40 / 8];
};

// src: RTTI (BGSCameraShot)
class BGSCameraShot : public TESForm, public TESModel
{
public:
    virtual bool Load(TESFile* file);

    uint8_t pad50[0x58 - 0x50];
    TESImageSpaceModifier* m_imageSpaceModifier;    // 58 MNAM
    CameraShotData m_data;                          // 60 DATA
    TESCondition m_conditions;                      // a0 CTDA
};

// src: symbol map (BGSCameraShot::Load)
bool BGSCameraShot::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x63)
        return false;
    FUN_140154520(file);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_MODL:
        case CHUNK_MODT:
            static_cast<TESModel*>(this)->FUN_1401600f0(file);
            break;
        case CHUNK_DATA:
            memset(&m_data, 0, sizeof(m_data));
            file->FUN_1401317f0(&m_data, sizeof(m_data));
            break;
        case CHUNK_MNAM: {
            uint32_t formID = 0;
            file->FUN_1401317f0(&formID, sizeof(formID));
            m_imageSpaceModifier = (TESImageSpaceModifier*)(uintptr_t)formID;
            break;
        }
        case CHUNK_CTDA:
            m_conditions.Load(file);
            break;
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_1404a2e80
