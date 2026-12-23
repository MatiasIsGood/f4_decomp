// src/f4staging/f4blk_141cc0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x141cc22c0
namespace f4m_141cc22c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cc1880();

void FUN_141cc22c0(void)
{
    FUN_141cc1880();
    return;
}
}   // namespace f4m_141cc22c0

// @f4 0x141cc22d0
namespace f4m_141cc22d0 {
// NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>> (Gamebryo array of 8-byte NiPointer<NiAVObject> elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_NiPointer_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>> (src: RTTI)
extern const void* const DAT_142e2feb0[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>>(maxSize, growBy)
NiTArray_NiPointer_NiAVObject* ConstructNiTArray_NiPointer_NiAVObject(NiTArray_NiPointer_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e2feb0;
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
}   // namespace f4m_141cc22d0

// @f4 0x141cc2320
namespace f4m_141cc2320 {
// NiTPrimitiveArray<NiPointer<NiAVObject>>, a NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_NiPointer_NiAVObject {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject>>> base and of NiTPrimitiveArray<NiPointer<NiAVObject>> (src: RTTI)
extern const void* const DAT_142e2feb0[];
extern const void* const DAT_142e2fec0[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<NiPointer<NiAVObject>>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_NiPointer_NiAVObject* ConstructNiTPrimitiveArray_NiPointer_NiAVObject(NiTPrimitiveArray_NiPointer_NiAVObject* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142e2feb0;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142e2fec0;
    return array;
}
}   // namespace f4m_141cc2320

// @f4 0x141cc2380
namespace f4m_141cc2380 {
struct Object;

struct Object
{
	void** pVtable;
};

extern char DAT_146098cf8[];
extern void* DAT_142e2fd48[];
void FUN_141b96610(Object*, void*);

Object* FUN_141cc2380(Object* apThis)
{
	FUN_141b96610(apThis, DAT_146098cf8);
	apThis->pVtable = DAT_142e2fd48;
	return apThis;
}
}   // namespace f4m_141cc2380

// @f4 0x141cc23f0
namespace f4m_141cc23f0 {
uint64_t FUN_141b3d920(uint64_t);
uint64_t FUN_141c65250(uint64_t);

extern unsigned char DAT_142e2feb0[];

uint64_t FUN_141cc23f0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = reinterpret_cast<uintptr_t>(DAT_142e2feb0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x88);
    FUN_141b3d920(value2);
    return FUN_141c65250(arg1);
}
}   // namespace f4m_141cc23f0

// @f4 0x141cc2430
namespace f4m_141cc2430 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2feb0[];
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

void* FUN_141cc2430(void** self, uint32_t flags) {
    self[0] = DAT_142e2feb0;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cc2430

// @f4 0x141cc24a0
namespace f4m_141cc24a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2feb0[];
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

void* FUN_141cc24a0(void** self, uint32_t flags) {
    self[0] = DAT_142e2feb0;
    FUN_141b3d920(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cc24a0

// @f4 0x141cc2510
namespace f4m_141cc2510 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiAVObject;
template <class T> class NiPointer;
template <class T> class NiTMallocInterface;

void FUN_141b3d920(void* block) throw(); // NiFree

// src: RTTI
template <class T, class Alloc>
class NiTArray
{
public:
    virtual ~NiTArray() { FUN_141b3d920(base); }

    T* base; // 0x08
};

class BSPSysArrayEmitter;
void FUN_141c65250(BSPSysArrayEmitter* emitter) throw(); // base class destructor (NiPSysEmitter)

// src: RTTI
class BSPSysArrayEmitter
{
public:
    BSPSysArrayEmitter* FUN_141cc2510(uint32_t flags);

    uint8_t                                                                     unk00[0x80];
    NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > > objects; // 0x80
};

// Virtual slot 0, the scalar deleting destructor: frees the object array, destroys the base part and frees the
// block when asked.
BSPSysArrayEmitter* BSPSysArrayEmitter::FUN_141cc2510(uint32_t flags)
{
    objects.NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > >::~NiTArray();
    FUN_141c65250(this);
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_141cc2510

// @f4 0x141cc2590
namespace f4m_141cc2590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b96670(void*, int);

void* FUN_141cc2590(void* apArg1, int apArg2)
{
    FUN_141b96670(apArg1, apArg2);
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
}   // namespace f4m_141cc2590

// @f4 0x141cc25f0
namespace f4m_141cc25f0 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void FUN_141cc2a50(unsigned int capacity);
    void FUN_141cc2930(unsigned int index, char*& element);
    unsigned int FUN_141cc25f0(char*& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::FUN_141cc25f0(char*& element)
{
    unsigned int index = size;
    if (index >= capacity)
        FUN_141cc2a50(index + growth);
    FUN_141cc2930(index, element);
    return index;
}
}   // namespace f4m_141cc25f0

// @f4 0x141cc2650
namespace f4m_141cc2650 {
void* NiMalloc(size_t size);
void NiFree(void* pMemory);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    long uiRefCount;
};

class NiObject : public NiRefObject
{
};

class NiAVObject : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& aPointer)
    {
        if (m_pObject != aPointer.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = aPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator!=(const NiPointer& aPointer) const { return m_pObject != aPointer.m_pObject; }

private:
    T* m_pObject;
};

template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int uiCount) { return static_cast<T*>(NiMalloc(sizeof(T) * uiCount)); }
    static void Deallocate(T* pArray) { NiFree(pArray); }
};

template <class T, class TAlloc>
class NiTArray
{
public:
    virtual ~NiTArray();

    void Compact();

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 0x141cc2650
template <class T, class TAlloc>
void NiTArray<T, TAlloc>::Compact()
{
    if (m_usESize == m_usSize)
        return;

    // Move the non-null entries to the front.
    if (m_usESize)
    {
        for (unsigned short i = 0, j = 0; i < m_usSize; i++)
        {
            if (m_pBase[i] != T(0))
            {
                if (m_pBase[j] != m_pBase[i])
                    m_pBase[j] = m_pBase[i];
                j++;
            }
        }
    }

    // Shrink the storage to the used size.
    T* pOldBase = m_pBase;
    m_usSize = m_usESize;
    m_usMaxSize = m_usSize;
    if (m_usMaxSize > 0)
    {
        m_pBase = TAlloc::Allocate(m_usMaxSize);
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = pOldBase[i];
    }
    else
    {
        m_pBase = 0;
    }
    TAlloc::Deallocate(pOldBase);
}

template void NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > >::Compact();
}   // namespace f4m_141cc2650

// @f4 0x141cc27d0
namespace f4m_141cc27d0 {
struct NiRTTI;
extern const NiRTTI DAT_146098cd8;

class BSPSysArrayEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysArrayEmitter::GetRTTI() const
{
    return &DAT_146098cd8;
}
}   // namespace f4m_141cc27d0

// @f4 0x141cc27e0
namespace f4m_141cc27e0 {
struct NiRTTI;
extern const NiRTTI DAT_146098ce8;

class PArrayPoint {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* PArrayPoint::GetRTTI() const
{
    return &DAT_146098ce8;
}
}   // namespace f4m_141cc27e0

// @f4 0x141cc27f0
namespace f4m_141cc27f0 {
// Stand-in for the object layout this getter reads: a 16-bit field at offset 0x12.
struct S {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint16_t unk0C;
    uint16_t unk0E;
    uint16_t unk10;
    uint16_t unk12;
};

static_assert(offsetof(S, unk12) == 0x12, "");

// Reads the 16-bit field at offset 0x12 and returns it zero-extended to 32 bits.
int FUN_141cc27f0(S *obj) {
    return obj->unk12;
}
}   // namespace f4m_141cc27f0

// @f4 0x141cc2800
namespace f4m_141cc2800 {
// Reference-counted base object; slot 1 of its vtable is the self-delete entry.
struct UnkRefObject {
    virtual void Unk00();
    virtual void DeleteThis();
    long refCount;      // 0x08

    bool DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        return count == 0;
    }
};

// Pointer array with a 16-bit element count.
struct UnkPointerArray {
    uint64_t unk00;         // 0x00
    UnkRefObject** data;    // 0x08
    uint16_t capacity;      // 0x10
    uint16_t size;          // 0x12
    uint16_t growBy;        // 0x14
};

// FUN_141cc2800: releases every element, then marks the array empty.
void FUN_141cc2800(UnkPointerArray* self) {
    for (uint16_t i = 0; i < self->size; ++i) {
        UnkRefObject* item = self->data[i];
        if (item) {
            self->data[i] = 0;
            if (item->DecRefCount())
                item->DeleteThis();
        }
    }
    self->size = 0;
    self->growBy = 0;
}
}   // namespace f4m_141cc2800

// @f4 0x141cc2860
namespace f4m_141cc2860 {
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
    NiPointer FUN_141cc2860(uint32_t index) throw();

    void* vtable;        // 0x00
    NiPointer* base;     // 0x08
    uint16_t maxSize;    // 0x10
    uint16_t size;       // 0x12
    uint16_t usedSize;   // 0x14
    uint16_t growBy;     // 0x16
};

NiPointer NiTArrayAV::FUN_141cc2860(uint32_t index) throw()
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
}   // namespace f4m_141cc2860

// @f4 0x141cc2930
namespace f4m_141cc2930 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
    volatile long m_uiRefCount;  // 08
};

class NiAVObject : public NiRefObject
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
    extern unsigned int DAT_146098d08;
    extern NiPointer<NiAVObject> DAT_146098d00;
    void FUN_142bfe540();
    int FUN_142936bcc(void (*)());
}

template <class Element> class NiTMallocInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > >
{
public:
    virtual ~NiTArray();
    NiPointer<NiAVObject>* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void SetAt(unsigned int uiIndex, const NiPointer<NiAVObject>& element);
};

// src: PC_PDB_2019 0x141cc2930
void NiTArray<NiPointer<NiAVObject>, NiTMallocInterface<NiPointer<NiAVObject> > >::SetAt(unsigned int uiIndex, const NiPointer<NiAVObject>& element)
{
    if (!(DAT_146098d08 & 1)) {
        DAT_146098d08 |= 1;
        DAT_146098d00.m_pObject = 0;
        FUN_142936bcc(FUN_142bfe540);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != DAT_146098d00)
            ++m_usESize;
    } else if (element != DAT_146098d00) {
        if (m_pBase[uiIndex] == DAT_146098d00)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != DAT_146098d00) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace f4m_141cc2930

// @f4 0x141cc2a00
namespace f4m_141cc2a00 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void FUN_141cc2a50(unsigned int capacity);
    void FUN_141cc2930(unsigned int index, char* const& element);
    unsigned int FUN_141cc2a00(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::FUN_141cc2a00(unsigned int index, char* const& element)
{
    if (index >= capacity)
        FUN_141cc2a50(index + growth);
    FUN_141cc2930(index, element);
    return index;
}
}   // namespace f4m_141cc2a00

// @f4 0x141cc2bb0
namespace f4m_141cc2bb0 {
void FUN_141b94a40();

void FUN_141cc2bb0(void)
{
    FUN_141b94a40();
    return;
}
}   // namespace f4m_141cc2bb0

// @f4 0x141cc2bc0
namespace f4m_141cc2bc0 {
void FUN_141b94a50();

void FUN_141cc2bc0(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141cc2bc0

// @f4 0x141cc2bd0
namespace f4m_141cc2bd0 {
struct Object_141cc2bd0
{
    bool FUN_141cc2bd0();
    bool FUN_141b94a60(); // the base class test
};

// Forwards to the base class test.
bool Object_141cc2bd0::FUN_141cc2bd0()
{
    return FUN_141b94a60() != false;
}
}   // namespace f4m_141cc2bd0

// @f4 0x141cc2bf0
namespace f4m_141cc2bf0 {
void FUN_141b94a80();

void FUN_141cc2bf0(void)
{
    FUN_141b94a80();
    return;
}
}   // namespace f4m_141cc2bf0

// @f4 0x141cc2c00
namespace f4m_141cc2c00 {
void FUN_141b94a90();

void FUN_141cc2c00(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141cc2c00

// @f4 0x141cc2c10
namespace f4m_141cc2c10 {
class BSMultiBoundShape;

BSMultiBoundShape* FUN_141cc2c10(BSMultiBoundShape* self)
{
    return self;
}
}   // namespace f4m_141cc2c10

// @f4 0x141cc2c20
namespace f4m_141cc2c20 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

void FUN_141b949a0();

void FUN_141cc2c20(Object* apThis, Arg1* apArg1)
{
	FUN_141b949a0();
	unsigned int v0 = apThis->u10;
	apArg1->u10 = v0;
}
}   // namespace f4m_141cc2c20

// @f4 0x141cc2c50
namespace f4m_141cc2c50 {
// The constructor of BSMultiBoundShape: builds the base part, sets its own vtable and clears the 32-bit value at +0x10.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141b94ee0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_141cc2c50 {
public:
    Base_141cc2c50() { FUN_141b94ee0(); }
    virtual ~Base_141cc2c50();

    void FUN_141b94ee0();  // the base part's constructor body

    uint64_t unk08;  // 08
};

// src: RTTI
class BSMultiBoundShape : public Base_141cc2c50 {
public:
    BSMultiBoundShape();
    virtual ~BSMultiBoundShape();

    uint32_t value;  // 10
};

BSMultiBoundShape::BSMultiBoundShape() : value(0)
{
}
}   // namespace f4m_141cc2c50

// @f4 0x141cc2c80
namespace f4m_141cc2c80 {
class BSMultiBoundShape;

bool FUN_141cc2c80(const BSMultiBoundShape*)
{
    return false;
}
}   // namespace f4m_141cc2c80

// @f4 0x141cc2c90
namespace f4m_141cc2c90 {
class BSMultiBoundShape;

void FUN_141cc2c90(BSMultiBoundShape*)
{
}
}   // namespace f4m_141cc2c90

// @f4 0x141cc2ca0
namespace f4m_141cc2ca0 {
class BSMultiBoundShape;

bool FUN_141cc2ca0(const BSMultiBoundShape*)
{
    return true;
}
}   // namespace f4m_141cc2ca0

// @f4 0x141cc2cb0
namespace f4m_141cc2cb0 {
class NiPlane
{
public:
    NiPoint3 normal;  // 00
    float constant;   // 0C
};

class NiFrustumPlanes
{
public:
    NiPlane cullingPlanes[6];  // 00
    uint32_t activePlanes;     // 60
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();

    uint32_t refCount;  // 08
};

class NiCamera : public NiObject
{
public:
    uint64_t unk10;            // 10
    uint64_t unk18;            // 18
    uint64_t unk20;            // 20
    uint64_t unk28;            // 28
    uint64_t unk30;            // 30
    uint64_t unk38;            // 38
    uint64_t unk40;            // 40
    uint64_t unk48;            // 48
    uint64_t unk50;            // 50
    uint64_t unk58;            // 58
    uint64_t unk60;            // 60
    uint64_t unk68;            // 68
    uint64_t unk70;            // 70
    uint64_t unk78;            // 78
    uint64_t unk80;            // 80
    uint64_t unk88;            // 88
    uint64_t unk90;            // 90
    uint64_t unk98;            // 98
    NiPoint3 worldTranslate;   // A0
};

class NiCullingProcess
{
public:
    virtual ~NiCullingProcess();

    uint64_t unk08;               // 08
    uint64_t unk10;               // 10
    NiCamera* camera;             // 18
    uint64_t unk20;               // 20
    uint64_t unk28;               // 28
    uint64_t unk30;               // 30
    uint32_t unk38;               // 38
    NiFrustumPlanes frustumPlanes;  // 3C
    uint64_t unkA0;               // A0
    uint64_t unkA8;               // A8
    uint64_t unkB0;               // B0
    uint64_t unkB8;               // B8
    uint64_t unkC0;               // C0
    uint64_t unkC8;               // C8
    uint64_t unkD0;               // D0
    uint64_t unkD8;               // D8
    uint64_t unkE0;               // E0
    uint64_t unkE8;               // E8
    uint64_t unkF0;               // F0
    uint64_t unkF8;               // F8
    uint64_t unk100;              // 100
    uint64_t unk108;              // 108
    uint64_t unk110;              // 110
    uint64_t unk118;              // 118
    uint64_t unk120;              // 120
    uint64_t unk128;              // 128
    uint64_t unk130;              // 130
    uint64_t unk138;              // 138
    uint64_t unk140;              // 140
    uint64_t unk148;              // 148
    uint64_t unk150;              // 150
    int32_t cullMode;             // 158
};

class BSOcclusionShape : public NiObject
{
public:
    virtual bool GetIsPlane();  // src: reasoned name (BSOcclusionPlane returns true)
    virtual bool GetIsBox();

    uint64_t unk10;          // 10
    uint64_t unk18;          // 18
    uint64_t unk20;          // 20
    uint64_t unk28;          // 28
    uint64_t unk30;          // 30
    uint64_t unk38;          // 38
    uint64_t unk40;          // 40
    uint64_t unk48;          // 48
    uint32_t frustumState;   // 50
};

class BSOcclusionPlane : public BSOcclusionShape
{
public:
    bool WithinAdjustedFrustum(const NiPoint3& viewPoint);
    const NiFrustumPlanes& GetFrustumPlanes(const NiPoint3& viewPoint);
};

class BSOcclusionBox : public BSOcclusionShape
{
public:
    bool WithinFrustum(const NiCamera& camera, const NiFrustumPlanes& planes);
    bool UpdateFrustumPlanes(const NiCamera& camera);

    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    uint64_t unk68;                 // 68
    NiFrustumPlanes frustumPlanes;  // 70
    uint32_t unkD4;                 // D4
    uint64_t unkD8;                 // D8
    NiFrustumPlanes viewPlanes;     // E0
};

class BSMultiBoundShape : public NiObject
{
public:
    virtual void Unk40() = 0;
    virtual void Unk41() = 0;
    virtual void Unk42() = 0;
    virtual void Unk43() = 0;
    virtual bool WithinFrustum(const NiFrustumPlanes& planes) const = 0;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes& planes) const = 0;

    bool VisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSOcclusionShape* apOccluder);

    uint32_t cullResult;  // 10
};

// src: PC_PDB_2019 0x141cc2cb0
bool BSMultiBoundShape::VisibleAgainstActiveOccluders(const NiPoint3& akViewPoint, NiCullingProcess& akCuller, BSOcclusionShape* apOccluder)
{
    if (akCuller.cullMode == 1 || akCuller.cullMode == 3 || !apOccluder)
        return true;

    if (apOccluder->GetIsPlane()) {
        BSOcclusionPlane* plane = static_cast<BSOcclusionPlane*>(apOccluder);
        if (plane->frustumState == 0) {
            bool withinFrustum = plane->WithinAdjustedFrustum(akCuller.camera->worldTranslate);
            plane->frustumState = withinFrustum ? 1 : 3;
            if (!withinFrustum)
                return true;
        } else if (plane->frustumState != 1) {
            return true;
        }
        const NiFrustumPlanes& occluderPlanes = plane->GetFrustumPlanes(akViewPoint);
        if (CompletelyWithinFrustum(occluderPlanes)) {
            cullResult = 2;
            return false;
        }
    } else {
        BSOcclusionBox* box = static_cast<BSOcclusionBox*>(apOccluder);
        if (box->frustumState == 0) {
            bool withinFrustum = box->WithinFrustum(*akCuller.camera, akCuller.frustumPlanes);
            box->frustumState = withinFrustum ? 1 : 3;
            if (!withinFrustum)
                return true;
        } else if (box->frustumState != 1) {
            return true;
        }
        box->UpdateFrustumPlanes(*akCuller.camera);
        if (CompletelyWithinFrustum(box->frustumPlanes) && CompletelyWithinFrustum(box->viewPlanes)) {
            cullResult = 2;
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141cc2cb0

// @f4 0x141cc2df0
namespace f4m_141cc2df0 {
extern volatile long DAT_145c08e70;

class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long referenceCount;
};

inline NiRefObject::~NiRefObject() {
    _InterlockedDecrement(&DAT_145c08e70);
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int32_t* state);
extern void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

NiRefObject* FUN_141cc2df0(NiRefObject* object,
                                           uint32_t deletionFlags) {
    object->NiRefObject::~NiRefObject();
    if (deletionFlags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_141cc2df0

// @f4 0x141cc2e70
namespace f4m_141cc2e70 {
struct NiRTTI;
extern const NiRTTI DAT_146098d10;

class BSMultiBoundShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundShape::GetRTTI() const
{
    return &DAT_146098d10;
}
}   // namespace f4m_141cc2e70

// @f4 0x141cc2e80
namespace f4m_141cc2e80 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
};
int FUN_141cc2e80(const UnknownRecord* record)
{
    return record->unk50;
}
}   // namespace f4m_141cc2e80

// @f4 0x141cc2f80
namespace f4m_141cc2f80 {
extern "C" void FUN_141bb6090(void* self, void* other);

struct Cls_141cc2f80 {
    uint8_t unk00[0x188];
    uint32_t f188;
    uint32_t f18c;
    uint32_t f190;
};

extern "C" void FUN_141cc2f80(Cls_141cc2f80* self, Cls_141cc2f80* other)
{
    FUN_141bb6090(self, other);
    other->f188 = self->f188;
    other->f18c = self->f18c;
    other->f190 = self->f190;
}
}   // namespace f4m_141cc2f80

// @f4 0x141cc2fd0
namespace f4m_141cc2fd0 {
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern "C" void FUN_141b10d00(BSTArrayBase*);

template <class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&count); }
};

class NiObject {
public:
    virtual ~NiObject();
    uint32_t refCount;
};

struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct InstanceGroup;
    BSMultiStreamInstanceTriShape();
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

// src: PC_PDB_2019 0x141cc2fd0
BSMultiStreamInstanceTriShape::BSMultiStreamInstanceTriShape() :
    uiNumTrianglesPerInstance(0), uiMaxInstancesPerGroup(0), fMaxFar(0),
    pfInstanceDataBuffer(0), uiCurrentGroupInstanceCount(0),
    uiCurrentGroupFloatsPerInstance(0), uiActiveGroupCount(0)
{
    type = 10;
}
}   // namespace f4m_141cc2fd0
