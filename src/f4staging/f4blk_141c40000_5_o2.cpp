// src/f4staging/f4blk_141c40000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141c45150
namespace f4m_141c45150 {
struct Context_141c45150 {
    uint8_t unk00[0x700];               
};

struct Frame_141c45150 {
    uint8_t pad[0x10];                  
    Context_141c45150 context;          
};

struct RefObject_141c45150 {
    virtual void unk00() = 0;           
    virtual void unk08() = 0;           
    long refCount;                      
};

void FUN_141bb8f90(Context_141c45150* context);
bool FUN_141bb9540(Context_141c45150* context, void* arg1);
void FUN_141c451f0(Context_141c45150* context, uint32_t arg2, RefObject_141c45150** arg3, void* arg4);
void FUN_141bb91c0(Context_141c45150* context);

void FUN_141c45150(void* arg1, uint32_t arg2, RefObject_141c45150** arg3, void* arg4)
{
    Frame_141c45150 frame;
    FUN_141bb8f90(&frame.context);

    if (!FUN_141bb9540(&frame.context, arg1))
    {
        RefObject_141c45150* object = *arg3;
        if (object != 0)
        {
            *arg3 = 0;
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->unk08();
        }
    }
    else
        FUN_141c451f0(&frame.context, arg2, arg3, arg4);

    FUN_141bb91c0(&frame.context);
}
}   // namespace f4m_141c45150

// @f4 0x141c45310
namespace f4m_141c45310 {
// src: PC_PDB_2019 0x141c45310

void* NiMalloc(size_t size);

class NiObject {
protected:
    NiObject() throw();
    virtual ~NiObject() throw();
    char pad0[8];
};

class NiTransformController;

class RefCounted {
public:
    virtual void unk00();
    virtual void Release() = 0;
    volatile long m_refCount;
};

class NiTextKeyExtraData : public RefCounted {
public:
    void Release();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
};

template <class T>
class NiTMallocInterface {};

template <class T>
class NiTNewInterface {};

template <class T, class Alloc>
class NiTArray {
public:
    virtual ~NiTArray() throw();
    void SetSize(unsigned int size);

    NiTArray() throw()
    {
        m_usMaxSize = 0;
        m_usSize = 0;
        m_usESize = 0;
        m_usGrowBy = 1;
        m_pBase = 0;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray() throw() {}
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
public:
    NiTObjectArray() throw() {}
};

class NiSequence : public NiObject {
public:
    char* m_pcName;
    NiTPrimitiveArray<char*> m_kObjectName;
    NiTObjectArray<NiPointer<NiTransformController> > m_kCtrl;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    unsigned int m_uiTextKeyReference;

protected:
    NiSequence(char const* apcName, unsigned int auiInitSize, unsigned int auiGrowBy) throw();

    static void ReleaseKeys(NiPointer<NiTextKeyExtraData>* sp) throw()
    {
        NiTextKeyExtraData* previous = sp->m_pObject;
        if (previous) {
            sp->m_pObject = 0;
            if (_InterlockedDecrement(&previous->m_refCount) == 0)
                previous->Release();
        }
    }
};

NiSequence::NiSequence(char const* apcName, unsigned int auiInitSize, unsigned int auiGrowBy) throw()
{
    size_t length;
    if (apcName) {
        length = (size_t)-1;
        do {
            ++length;
        } while (apcName[length]);
        char* copy = (char*)NiMalloc(length + 1);
        m_pcName = copy;
        strcpy_s(copy, length + 1, apcName);
    } else {
        m_pcName = 0;
    }

    m_kObjectName.SetSize(auiInitSize);
    m_kObjectName.m_usGrowBy = (unsigned short)auiGrowBy;
    m_kCtrl.SetSize(auiInitSize);
    m_kCtrl.m_usGrowBy = (unsigned short)auiGrowBy;

    ReleaseKeys(&m_spTextKeys);

    m_uiTextKeyReference = 0;
}
}   // namespace f4m_141c45310

// @f4 0x141c45440
namespace f4m_141c45440 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

// Counted reference passed to the array; it has no destructor, so the caller drops its reference by hand.
struct NiObjectPointer
{
    NiRefObject* object;

    NiObjectPointer(NiRefObject* incoming) : object(incoming)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
};

void* FUN_141b3d6c0(size_t size);

// Array of heap-copied names that tracks how many slots are set.
struct NameArray
{
    const void* const* vtable;
    char** base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;

    void FUN_141c45ff0(unsigned int newMaxSize);

    void SetAt(unsigned int index, char* const& element)
    {
        if (index >= size)
        {
            size = static_cast<uint16_t>(index + 1);
            if (element)
                ++effectiveSize;
        }
        else if (element)
        {
            if (!base[index])
                ++effectiveSize;
        }
        else if (base[index])
        {
            --effectiveSize;
        }
        base[index] = element;
    }

    void SetAtGrow(unsigned int index, char* const& element)
    {
        if (index >= maxSize)
            FUN_141c45ff0(index + growBy);
        SetAt(index, element);
    }
};

// Array of counted object references.
struct ObjectArray
{
    const void* const* vtable;
    NiObjectPointer* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;

    void FUN_141c460e0(unsigned int newMaxSize);
    void FUN_141c45e60(unsigned int index, const NiObjectPointer& element);

    void SetAtGrow(unsigned int index, const NiObjectPointer& element)
    {
        if (index >= maxSize)
            FUN_141c460e0(index + growBy);
        FUN_141c45e60(index, element);
    }
};

struct NamedObjectList
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    NameArray names;
    ObjectArray objects;

    unsigned int FUN_141c45440(const char* name, NiRefObject* object);
};

unsigned int NamedObjectList::FUN_141c45440(const char* name, NiRefObject* object)
{
    unsigned int index = names.size;
    size_t length = strlen(name) + 1;
    char* copy = static_cast<char*>(FUN_141b3d6c0(length));
    strcpy_s(copy, length, name);
    names.SetAtGrow(index, copy);
    objects.SetAtGrow(index, NiObjectPointer(object));
    // Drop the reference the temporary took; the array holds its own.
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis();
    return index;
}
}   // namespace f4m_141c45440

// @f4 0x141c45570
namespace f4m_141c45570 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141c45310(void*, int, int, int);

void FUN_141c45570()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 88, 0, 0);
    if (result != 0) {
        FUN_141c45310(result, 0, 12, 12);
    }
}
}   // namespace f4m_141c45570

// @f4 0x141c45600
namespace f4m_141c45600 {
// NiTArray<char*, NiTMallocInterface<char*>> (Gamebryo array of 8-byte char* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_char {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<char*, NiTMallocInterface<char*>> (src: RTTI)
extern const void* const DAT_142e23be8[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<char*, NiTMallocInterface<char*>>(maxSize, growBy)
NiTArray_char* ConstructNiTArray_char(NiTArray_char* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e23be8;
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
}   // namespace f4m_141c45600

// @f4 0x141c45650
namespace f4m_141c45650 {
// NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>> (Gamebryo array: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_NiTransformController {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>> (src: RTTI)
extern const void* const DAT_142e23c08[];
// NiTNewInterface allocation (count elements)
void* FUN_141c45b60(size_t count);

// src: RTTI: constructor of NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController>>>(maxSize, growBy)
NiTArray_NiPointer_NiTransformController* ConstructNiTArray_NiPointer_NiTransformController(NiTArray_NiPointer_NiTransformController* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e23c08;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141c45b60(maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_141c45650

// @f4 0x141c456a0
namespace f4m_141c456a0 {
struct NiTObjectArray_NiPointer_NiTransformController { const void* const* vtable; void** m_pBase; uint16_t m_usMaxSize; uint16_t m_usSize; uint16_t m_usESize; uint16_t m_usGrowBy; };
extern const void* const DAT_142e23c08[]; extern const void* const DAT_142e23c18[];
void* FUN_141c45b60(size_t count);
NiTObjectArray_NiPointer_NiTransformController* ConstructNiTObjectArray_NiPointer_NiTransformController(NiTObjectArray_NiPointer_NiTransformController* a, uint16_t maxSize, uint16_t growBy) { a->vtable = DAT_142e23c08; a->m_usMaxSize = maxSize; a->m_usGrowBy = growBy; a->m_usSize = 0; a->m_usESize = 0; if (maxSize) a->m_pBase = (void**)FUN_141c45b60(maxSize); else a->m_pBase = nullptr; a->vtable = DAT_142e23c18; return a; }
}   // namespace f4m_141c456a0

// @f4 0x141c45700
namespace f4m_141c45700 {
// NiTPrimitiveArray<char*>, a NiTArray<char*, NiTMallocInterface<char*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_char {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<char*, NiTMallocInterface<char*>> base and of NiTPrimitiveArray<char*> (src: RTTI)
extern const void* const DAT_142e23be8[];
extern const void* const DAT_142e23bf8[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<char*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_char* ConstructNiTPrimitiveArray_char(NiTPrimitiveArray_char* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e23be8;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142e23bf8;
    return array;
}
}   // namespace f4m_141c45700

// @f4 0x141c457e0
namespace f4m_141c457e0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c457e0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141c457e0

// @f4 0x141c45840
namespace f4m_141c45840 {
// src: PC_PDB_2019 0x14282c700

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* FUN_141c45840(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_141c45840

// @f4 0x141c45930
namespace f4m_141c45930 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e23be8;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141c45930(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e23be8;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c45930

// @f4 0x141c459a0
namespace f4m_141c459a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e23c08;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141c45c10(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141c459a0(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e23c08;
    FUN_141c45c10(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c459a0

// @f4 0x141c45a10
namespace f4m_141c45a10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e23c08;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141c45c10(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141c45a10(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e23c08;
    FUN_141c45c10(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c45a10

// @f4 0x141c45a80
namespace f4m_141c45a80 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142e23be8;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_141c45a80(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_142e23be8;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_141c45a80

// @f4 0x141c45af0
namespace f4m_141c45af0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c44fb0(void*, int);

void* FUN_141c45af0(void* apArg1, int apArg2)
{
    FUN_141c44fb0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c45af0

// @f4 0x141c45c10
namespace f4m_141c45c10 {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void FUN_141c45c10(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, header, false);
    }
}
}   // namespace f4m_141c45c10

// @f4 0x141c45cb0
namespace f4m_141c45cb0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bb48;

class NiSequence {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSequence::GetRTTI() const
{
    return &DAT_145c0bb48;
}
}   // namespace f4m_141c45cb0

// @f4 0x141c45cc0
namespace f4m_141c45cc0 {
// Stand-in for the object that owns a pointer array and a 16-bit element count.
class Unk_141c45cc0 {
public:
    void* unk00;
    void* unk08;
    unsigned short unk10;
    unsigned short unk12;

    unsigned short FUN_141c45cc0();
};

static_assert(offsetof(Unk_141c45cc0, unk12) == 0x12, "element count offset");

// Returns the number of elements currently held.
unsigned short Unk_141c45cc0::FUN_141c45cc0()
{
    return unk12;
}
}   // namespace f4m_141c45cc0

// @f4 0x141c45cd0
namespace f4m_141c45cd0 {
class NiObject;

// An NiTArray of object pointers.  src: modding community (NiTArray)
struct NiObjectArray {
    NiObject* FUN_141c45cd0(uint32_t index);

    uint64_t vtable;
    NiObject** data;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;
};

// Removes and returns the element at index; shrinks the size when it was the last one.
NiObject* NiObjectArray::FUN_141c45cd0(uint32_t index) {
    if (index >= size) {
        return 0;
    }
    NiObject* element = data[index];
    data[index] = 0;
    if (element) {
        --effectiveSize;
    }
    if (index == static_cast<uint32_t>(static_cast<uint16_t>(size - 1))) {
        --size;
    }
    return element;
}
}   // namespace f4m_141c45cd0

// @f4 0x141c45d20
namespace f4m_141c45d20 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        unsigned int newRefCount = (unsigned int)_InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    long refCount; // 0x08
};

class NiAVObject : public NiRefObject
{
};

class NiPointer
{
public:
    NiPointer() throw() : object(0) {}

    NiPointer(NiAVObject* p) throw() : object(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }

    NiPointer(const NiPointer& other) throw()
    {
        object = other.object;
        NiAVObject* p = other.object;
        if (p)
            _InterlockedIncrement(&p->refCount);
        object = p;
    }

    ~NiPointer() throw()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other) throw()
    {
        object = other.object;
        if (object)
            _InterlockedIncrement(&object->refCount);
        return *this;
    }

    void Reset() throw()
    {
        NiAVObject* p = object;
        if (p)
        {
            object = 0;
            p->DecRefCount();
        }
    }

    NiAVObject* object;
};

class NiTArrayAV
{
public:
    NiPointer FUN_141c45d20(uint32_t index) throw();

    void* vtable;        // 0x00
    NiPointer* base;     // 0x08
    uint16_t maxSize;    // 0x10
    uint16_t size;       // 0x12
    uint16_t usedSize;   // 0x14
    uint16_t growBy;     // 0x16
};

NiPointer NiTArrayAV::FUN_141c45d20(uint32_t index) throw()
{
    if (index >= size)
        return NiPointer();

    NiPointer element = base[index];
    base[index].Reset();
    if (element.object)
        --usedSize;

    uint32_t last = (uint16_t)(size - 1);
    if (index == last)
        size = (uint16_t)last;

    return element;
}
}   // namespace f4m_141c45d20

// @f4 0x141c45df0
namespace f4m_141c45df0 {
// Stores a pointer into a slot of a sparse pointer array, growing the used size and keeping the occupied count.

struct SlotArray
{
    void*           owner;
    void**          slots;
    unsigned short  capacity;
    unsigned short  size;
    unsigned short  occupied;
};

void FUN_141c45df0(SlotArray* array, unsigned int index, void** value)
{
    if (index >= array->size) {
        array->size = (unsigned short)(index + 1);
        if (*value) {
            ++array->occupied;
        }
    } else if (*value) {
        if (!array->slots[index]) {
            ++array->occupied;
        }
    } else if (array->slots[index]) {
        --array->occupied;
    }
    array->slots[index] = *value;
}
}   // namespace f4m_141c45df0

// @f4 0x141c45e60
namespace f4m_141c45e60 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class NiTransformController : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
    T* m_pObject;

    bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
    bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
    NiPointer& operator=(const NiPointer& p)
    {
        T* old = m_pObject;
        T* next = p.m_pObject;
        if (old != next) {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

extern "C" {
    extern unsigned int DAT_145c0bb60;
    extern NiPointer<NiTransformController> DAT_145c0bb58;
    void FUN_142bfe220();
    int FUN_142936bcc(void (*)());
}

template <class Element> class NiTNewInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController> > >
{
public:
    virtual ~NiTArray();
    NiPointer<NiTransformController>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<NiTransformController>& element);
};

// src: PC_PDB_2019 0x141c45e60
void NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController> > >::SetAt(unsigned int uiIndex, const NiPointer<NiTransformController>& element)
{
    if (!(DAT_145c0bb60 & 1)) {
        DAT_145c0bb60 |= 1;
        DAT_145c0bb58.m_pObject = 0;
        FUN_142936bcc(FUN_142bfe220);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != DAT_145c0bb58)
            ++m_usESize;
    } else if (element != DAT_145c0bb58) {
        if (m_pBase[uiIndex] == DAT_145c0bb58)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != DAT_145c0bb58) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace f4m_141c45e60

// @f4 0x141c45f30
namespace f4m_141c45f30 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void FUN_141c45ff0(Object* object, uint32_t index);
void FUN_141c45df0(Object* object, uint32_t index, void* context);

uint32_t FUN_141c45f30(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        FUN_141c45ff0(object, object->offset + index);
    }
    FUN_141c45df0(object, index, context);
    return index;
}
}   // namespace f4m_141c45f30

// @f4 0x141c45f80
namespace f4m_141c45f80 {
struct ArrayEntry;

struct IndexedArray
{
    ArrayEntry* entries;
    void* allocator;
    uint16_t capacity;
    uint16_t count;
    uint16_t firstFree;
    uint16_t growth;

    uint32_t FUN_141c45f80(uint32_t index, const ArrayEntry& entry);
};

void FUN_141c460e0(IndexedArray* array, uint32_t capacity);
void FUN_141c45e60(IndexedArray* array, uint32_t index, const ArrayEntry& entry);

uint32_t IndexedArray::FUN_141c45f80(uint32_t index, const ArrayEntry& entry)
{
    if (index >= static_cast<uint32_t>(capacity))
        FUN_141c460e0(this, index + growth);
    FUN_141c45e60(this, index, entry);
    return index;
}
}   // namespace f4m_141c45f80

// @f4 0x141c45ff0
namespace f4m_141c45ff0 {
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

void FUN_141c45ff0(PointerArray* array, uint16_t newSize)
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
}   // namespace f4m_141c45ff0
