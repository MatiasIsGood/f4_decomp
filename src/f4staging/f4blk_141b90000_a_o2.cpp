// src/f4staging/f4blk_141b90000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <cstdint>
#include "BSFixedString.h"

// @f4 0x141b9a040
namespace f4m_141b9a040 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);
void  FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiAVObject;

// src: RTTI
template <class T>
class NiPointer;

// src: RTTI
template <class T>
class NiTNewInterface;

// src: RTTI
template <class T, class Allocator>
class NiTArray
{
public:
    // Only installs the vtable.
    NiTArray() {}
    virtual void unk00();

    void* data; // 0x08
    uint64_t unk10;
};

void FUN_1401c8800(void* block); // frees array storage

// src: RTTI
class NiNode
{
public:
    // Only installs the vtable: the base class is constructed and destroyed by address.
    NiNode() {}
    virtual void unk00();

    void  FUN_141b98df0();
    void  FUN_141ba3b50(); // base class destructor
    uint8_t unk08[0x118];
};

// NiNode with its child array, kept apart so that each vtable can be installed separately.
struct NiNodeLayout_141b9a040 : NiNode
{
    void* FUN_141b9a040(uint32_t flags);

    NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > children; // 0x120
};

// The deleting destructor, written out by hand.
void* NiNodeLayout_141b9a040::FUN_141b9a040(uint32_t flags)
{
    this->NiNode::NiNode();
    FUN_141b98df0();
    void* storage = children.data;
    children.NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::NiTArray();
    FUN_1401c8800(storage);
    FUN_141ba3b50();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, true);
    }
    return this;
}
}   // namespace f4m_141b9a040

// @f4 0x141b9a0d0
namespace f4m_141b9a0d0 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void FUN_1403de4c0(unsigned int capacity);
    void FUN_141b9a460(unsigned int index, char*& element);
    unsigned int FUN_141b9a0d0(char*& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::FUN_141b9a0d0(char*& element)
{
    unsigned int index = size;
    if (index >= capacity)
        FUN_1403de4c0(index + growth);
    FUN_141b9a460(index, element);
    return index;
}
}   // namespace f4m_141b9a0d0

// @f4 0x141b9a120
namespace f4m_141b9a120 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator==(const NiPointer& other) const { return object == other.object; }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);
    unsigned int AddFirstEmpty(const T& element);
    T RemoveAt(unsigned int index);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Puts the element in the first empty slot, or at the end (growing the block); returns its index.
// src: PC_PDB_2019 0x141b9a120
template <>
unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::AddFirstEmpty(const NiPointer<NiAVObject>& element)
{
    if (element == NiPointer<NiAVObject>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<NiAVObject>(0)) {
            base[i] = element;
            emptyCount++;
            return i;
        }
    }
    unsigned int index = size;
    if (index >= maxSize) {
        SetSize(index + growBy);
    }
    SetAt(index, element);
    return index;
}
}   // namespace f4m_141b9a120

// @f4 0x141b9a200
namespace f4m_141b9a200 {
extern char DAT_145c08ec0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b9a200() const;
};

const void* BGSProcedureRangeExecState::FUN_141b9a200() const
{
    return &DAT_145c08ec0;
}
}   // namespace f4m_141b9a200

// @f4 0x141b9a210
namespace f4m_141b9a210 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t FUN_141b9a210() const;
};

// The 1-bit field at bit 7.
uint32_t Flags::FUN_141b9a210() const
{
    return (bits >> 7) & 1;
}
}   // namespace f4m_141b9a210

// @f4 0x141b9a220
namespace f4m_141b9a220 {
class NiAVObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }

    T* m_pObject;
};

template <class T> class NiTNewInterface;

template <class T, class TAlloc>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int uiMaxSize);
    void SetAt(unsigned int uiIndex, const T& element);
    unsigned int InsertAt(unsigned int uiIndex, const T& element);

    T* m_pBase;                  // 0x08
    unsigned short m_usMaxSize;  // 0x10
    unsigned short m_usSize;     // 0x12
    unsigned short m_usESize;    // 0x14
    unsigned short m_usGrowBy;   // 0x16
};

typedef NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > NiAVObjectArray;

// src: PC_PDB_2019 0x141b9a220
template <>
unsigned int NiAVObjectArray::InsertAt(unsigned int uiIndex, const NiPointer<NiAVObject>& element)
{
    if (element == NiPointer<NiAVObject>(0))
        return 0xffffffff;

    unsigned int uiSize = m_usSize;
    for (unsigned int t = uiSize; t > uiIndex; t--) {
        // Q14: the moved element is held through a raw pointer and an uncounted holder, so the release does not reload it.
        NiAVObject* pObject = m_pBase[t - 1].m_pObject;
        if (pObject)
            pObject->IncRefCount();
        NiAVObject* pHeld = pObject;
        if (t == uiSize && t >= m_usMaxSize)
            SetSize(t + m_usGrowBy);
        SetAt(t, reinterpret_cast<const NiPointer<NiAVObject>&>(pHeld));
        if (pObject)
            pObject->DecRefCount();
    }

    if (uiIndex >= m_usMaxSize)
        SetSize(uiIndex + m_usGrowBy);
    SetAt(uiIndex, element);
    return uiIndex;
}
}   // namespace f4m_141b9a220

// @f4 0x141b9a330
namespace f4m_141b9a330 {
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

// FUN_141b9a330: releases every element, then marks the array empty.
void FUN_141b9a330(UnkPointerArray* self) {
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
}   // namespace f4m_141b9a330

// @f4 0x141b9a390
namespace f4m_141b9a390 {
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
    NiPointer FUN_141b9a390(uint32_t index) throw();

    void* vtable;        // 0x00
    NiPointer* base;     // 0x08
    uint16_t maxSize;    // 0x10
    uint16_t size;       // 0x12
    uint16_t usedSize;   // 0x14
    uint16_t growBy;     // 0x16
};

NiPointer NiTArrayAV::FUN_141b9a390(uint32_t index) throw()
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
}   // namespace f4m_141b9a390

// @f4 0x141b9a460
namespace f4m_141b9a460 {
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
    extern unsigned int DAT_145c08ed8;
    extern NiPointer<NiAVObject> DAT_145c08ed0;
    void FUN_142bfdfb0();
    int FUN_142936bcc(void (*)());
}

template <class Element> class NiTNewInterface;
template <class Element, class Allocator> class NiTArray;

template <>
class NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >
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

// src: PC_PDB_2019 0x141b9a460
void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::SetAt(unsigned int uiIndex, const NiPointer<NiAVObject>& element)
{
    if (!(DAT_145c08ed8 & 1)) {
        DAT_145c08ed8 |= 1;
        DAT_145c08ed0.m_pObject = 0;
        FUN_142936bcc(FUN_142bfdfb0);
    }
    if (uiIndex >= m_usSize) {
        m_usSize = (unsigned short)(uiIndex + 1);
        if (element != DAT_145c08ed0)
            ++m_usESize;
    } else if (element != DAT_145c08ed0) {
        if (m_pBase[uiIndex] == DAT_145c08ed0)
            ++m_usESize;
    } else if (m_pBase[uiIndex] != DAT_145c08ed0) {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}
}   // namespace f4m_141b9a460

// @f4 0x141b9a530
namespace f4m_141b9a530 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void FUN_1403de4c0(unsigned int capacity);
    void FUN_141b9a460(unsigned int index, char* const& element);
    unsigned int FUN_141b9a530(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::FUN_141b9a530(unsigned int index, char* const& element)
{
    if (index >= capacity)
        FUN_1403de4c0(index + growth);
    FUN_141b9a460(index, element);
    return index;
}
}   // namespace f4m_141b9a530

// @f4 0x141b9a580
namespace f4m_141b9a580 {
// FUN_141b9a580: when the update context has bit 0 set, passes it to every controller in the
// object's controller chain (slot 42).

struct UpdateContext
{
    unsigned char pad00[0x10];
    unsigned char flags;
};

class ChainedController
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Update(UpdateContext* a_context);

    unsigned char pad08[0x38];
    ChainedController* next;
};

struct ControlledObject
{
    void FUN_141b9a580(UpdateContext* a_context);

    unsigned char pad00[0x18];
    ChainedController* controllers;
};

void ControlledObject::FUN_141b9a580(UpdateContext* a_context)
{
    if (a_context->flags & 1) {
        for (ChainedController* controller = controllers; controller; controller = controller->next) {
            controller->Update(a_context);
        }
    }
}
}   // namespace f4m_141b9a580

// @f4 0x141b9a610
namespace f4m_141b9a610 {
extern unsigned char DAT_145c08ef8[];
extern unsigned char DAT_145c08f00[];
extern "C" void FUN_141b41ed0(__int64, __int64);
extern "C" __declspec(noalias) void FUN_141b9edd0(__int64, __int64);
extern "C" __declspec(noalias) void FUN_141b9ef40(__int64, __int64);

static __forceinline void Help_1(__int64& v1019, __int64& v1003, __int64& v1020, __int64& v_lh0)
{
    v1019 = (__int64)(v1003 + (__int64)8);
    v1020 = (__int64)((__int64)&v_lh0);
}

void FUN_141b9a610(__int64 a0)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1019;
    
    __int64 v1022;
    __int64 v1023;
    __int64 v_lh0;
    v1002 = (__int64)((__int64)(*(__int64*)DAT_145c08f00));
    v1003 = (__int64)((__int64)(a0));
    v1004 = (__int64)((__int64)(a0) + (__int64)48);
    __int64 v1020;
    if ((__int64)*(__int64*)((char*)(v1004)) == v1002) {
        v1005 = (__int64)((__int64)DAT_145c08ef8);
        FUN_141b41ed0((__int64)(v1004), (__int64)(v1005));
        Help_1(v1019, v1003, v1020, v_lh0);
        FUN_141b9edd0((__int64)(v1019), (__int64)(v1020));
        return;
    } else {
      v1022 = (__int64)(v1003 + (__int64)8);
      v1023 = (__int64)((__int64)&v_lh0);
      FUN_141b9ef40((__int64)(v1022), (__int64)(v1023));
      return;
    }
}
}   // namespace f4m_141b9a610

// @f4 0x141b9a840
namespace f4m_141b9a840 {
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pString == arRHS.pString; }
    bool operator!=(const BSFixedString& arRHS) const { return pString != arRHS.pString; }
    const char* pString;
};
// A static BSFixedString (unnamed in the symbol map; the same one the segment functors compare against).
extern BSFixedString DAT_145c08f00;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// The GetAllSegmentsAreEnabled lambda (captures the result by reference): stop at the first disabled segment.
struct FindDisabledSegmentFunctor
{
    BSContainer::ForEachResult operator()(const unsigned int&, const BSFixedString& arName) const
    {
        if (arName == DAT_145c08f00)
            rbResult = false;
        return rbResult ? BSContainer::kContinue : BSContainer::kStop;
    }
    bool& rbResult;
};

class BSGeometrySegmentFlagData
{
public:
    bool GetAllSegmentsAreEnabled() const;

    BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> SegmentDeltas;
    BSFixedString BaseBoneName;
};

// src: PC_PDB_2019 0x141b9a840
bool BSGeometrySegmentFlagData::GetAllSegmentsAreEnabled() const
{
    bool bResult = BaseBoneName != DAT_145c08f00;
    if (bResult)
    {
        FindDisabledSegmentFunctor kFunctor = {bResult};
        SegmentDeltas.ForEachImpl(kFunctor);
    }
    return bResult;
}
}   // namespace f4m_141b9a840

// @f4 0x141b9a900
namespace f4m_141b9a900 {
class BSGeometrySegmentSharedData;

class BSGeometrySegmentData {
public:
    struct Segment {
        unsigned int startIndex;
        unsigned int triangleCount;
        unsigned int mapping;
        unsigned int childCount;
        unsigned char disableCount;
    };
    char niObjectStorage[16];
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    struct DrawData;
    DrawData* pSegmentDrawData;
    unsigned int uiNumDraws, uiNumSegments, uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives, uiSegToZeroMap;
    bool bSegmentsChanged, bIgnoreSegments;

    void UpdateDrawData();
};

struct SegmentDeltaMap {
    char prefix[8];
    char table[40];
};

class BSGeometrySegmentFlagData {
public:
    SegmentDeltaMap SegmentDeltas;
    BSFixedString BaseBoneName;
    void ApplyTo(BSGeometrySegmentData& arData) const;
};

struct SegmentVisitor { BSGeometrySegmentData& data; };
extern "C" void FUN_141b9f660(const void*, const SegmentVisitor&);
extern "C" void FUN_141b9f4a0(const void*, const SegmentVisitor&);
extern "C" BSFixedString DAT_145c08f00;

// src: PC_PDB_2019 0x141b9a900
void BSGeometrySegmentFlagData::ApplyTo(BSGeometrySegmentData& arData) const
{
    if (BaseBoneName.pData != DAT_145c08f00.pData) {
        for (unsigned i = 0; i < arData.uiTotalNumSegments; ++i) {
            BSGeometrySegmentData::Segment& s = arData.pSegments[i];
            if (s.disableCount >= 1) {
                s.disableCount = 0;
                arData.bSegmentsChanged = true;
            }
        }
        SegmentVisitor visitor = { arData };
        FUN_141b9f660(SegmentDeltas.table, visitor);
    } else {
        for (unsigned i = 0; i < arData.uiTotalNumSegments; ++i) {
            BSGeometrySegmentData::Segment& s = arData.pSegments[i];
            const unsigned char previousCount = s.disableCount;
            if (previousCount == 0) {
                const unsigned char nextCount = s.disableCount + 1;
                s.disableCount = nextCount;
                if (s.disableCount > 0)
                    arData.bSegmentsChanged = true;

            }
        }
        SegmentVisitor visitor = { arData };
        FUN_141b9f4a0(SegmentDeltas.table, visitor);
    }
    arData.UpdateDrawData();
}
}   // namespace f4m_141b9a900

// @f4 0x141b9a9c0
namespace f4m_141b9a9c0 {
void FUN_141b41ed0(unsigned __int64, unsigned __int64);
void FUN_141b9f0b0(unsigned __int64, unsigned __int64);

unsigned __int64 FUN_141b9a9c0(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	FUN_141b41ed0(auiArg0 + 0x30, auiArg1 + 0x30);
	FUN_141b9f0b0(auiArg1, auiArg0);
	return auiArg0;
}
}   // namespace f4m_141b9a9c0
