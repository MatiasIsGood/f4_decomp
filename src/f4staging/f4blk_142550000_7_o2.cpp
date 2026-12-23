// src/f4staging/f4blk_142550000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x142557080
namespace f4m_142557080 {
void* FUN_141b11260(void*, void*, void*, int);

struct Node
{
    uint8_t data[0x48];
};

struct SmallAllocator
{
    uint32_t flags;
    uint32_t size;
    union
    {
        Node* data;
        Node buffer[8];
    };

    Node* GetData()
    {
        return (flags >> 31) ? buffer : data;
    }
};

struct Array
{
    SmallAllocator alloc;

    Node& operator[](uint32_t index)
    {
        return alloc.GetData()[index];
    }
};

void FUN_142557080(Array& arArray, uint32_t auiStart, uint32_t auiEnd)
{
    if (auiStart >= auiEnd)
        return;

    uint32_t start = auiStart;
    uint32_t end = auiEnd;

    while (start < end)
    {
        Node temp;
        FUN_141b11260(&arArray[start], &arArray[end], &temp, 0x48);
        ++start;
        --end;
    }
}
}   // namespace f4m_142557080

// @f4 0x142557120
namespace f4m_142557120 {
// src: reasoned name (BSTSmallArray fill shape): copy-constructs count items from a value starting at index, in a
// small array of 0x48-byte items (top bit of the capacity word = inline storage); the by-value argument is then
// destroyed.

struct CopyContext;
extern CopyContext DAT_145c08da0;

struct Item48;
Item48* FUN_1424cace0(Item48* item, const Item48& source, CopyContext* context) throw();   // copy with context
void FUN_1424891c0(Item48* item) throw();                                                  // ~Item48

struct Item48
{
    Item48(const Item48& rhs) { FUN_1424cace0(this, rhs, &DAT_145c08da0); }
    ~Item48() { FUN_1424891c0(this); }

    char unk00[0x48];
};

struct Item48SmallArray
{
    Item48* GetData() { return (capacity & 0x80000000) ? (Item48*)&inlineData : heapData; }
    void FillItems(uint32_t index, uint32_t count, Item48 value);

    uint32_t capacity;           // 00
    union {
        Item48* heapData;        // 08
        char inlineData[0x48];   // 08
    };
};

void Item48SmallArray::FillItems(uint32_t index, uint32_t count, Item48 value)
{
    Item48* item = GetData() + index;
    for (uint32_t i = 0; i < count; ++i) {
        ::new ((void*)item) Item48(value);
        ++item;
    }
}
}   // namespace f4m_142557120

// @f4 0x142557190
namespace f4m_142557190 {
class BSPathingLocation;
class BSPathingNode;
class MovementMessage {
public:
    virtual ~MovementMessage();
    volatile long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer(const BSTSmartPointer&);
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};
typedef BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> ActionPointer;

extern void FUN_1424891c0(BSPathingLocation*) throw();
extern void FUN_1424cadd0(BSPathingNode*, const BSPathingLocation&, const ActionPointer&, const NiPoint3&) throw();

class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation&);
    ~BSPathingLocation() throw() { FUN_1424891c0(this); }
private:
    NiPoint3 Location;
    const class BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    class BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};

extern const NiPoint3 DAT_145c08da0;

class BSPathingNode {
public:
    BSPathingNode(const BSPathingLocation& location, const ActionPointer& action, const NiPoint3& point = DAT_145c08da0) throw()
    {
        FUN_1424cadd0(this, location, action, point);
    }
private:
    unsigned __int64 nodeData[9];
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return (capacity & 0x80000000u) ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0, class P1>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1);
};

template <> template <>
// src: PC_PDB_2019 0x142557190
void BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576> >::ConstructItems<BSPathingLocation, ActionPointer>(unsigned aiStartIndex, unsigned aiCount, BSPathingLocation aP0, ActionPointer aP1)
{
    BSPathingNode* next = static_cast<BSPathingNode*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSPathingNode(aP0, aP1);
}
}   // namespace f4m_142557190

// @f4 0x142557240
namespace f4m_142557240 {
template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;

    const void* GetBuffer() const
    {
        return uiUsingInternalBuffer ? static_cast<const void*>(Data.cBuffer) : Data.pHeap;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

template <class T, uint32_t N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase {
public:
    struct const_iterator {
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? nullptr : static_cast<const T*>(this->GetBuffer()));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? nullptr : static_cast<const T*>(this->GetBuffer()) + size);
    }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arRHS);

private:
    char storage[0x30];
};

class MovementMessage {
public:
    virtual ~MovementMessage();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }

    volatile long iRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        Assign(arRHS.pObject);
        return *this;
    }

private:
    void Assign(T* const& arpSource)
    {
        T* const pNew = arpSource;
        T* const pOld = pObject;
        if (arpSource != pOld) {
            if (arpSource)
                pNew->IncRef();
            pObject = pNew;
            if (pOld)
                pOld->DecRef();
        }
    }

    T* pObject;
};

class BSPathingNode {
public:
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spMessage;
    NiPoint3 Tangent;
};

// src: PC_PDB_2019 0x142557240
template <class T, uint32_t N>
template <class T2, class Allocator2>
bool BSTArray<T, BSTSmallArrayHeapAllocator<N> >::CopyTo(BSTArray<T2, Allocator2>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<Allocator2>(&arDestArray), uiCapacity, size, sizeof(T2))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
template bool BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576> >::CopyTo<BSPathingNode, BSTArrayHeapAllocator>(
    BSTArray<BSPathingNode, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace f4m_142557240

// @f4 0x142557480
namespace f4m_142557480 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x248.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x244];
    Member member;

    Holder* FUN_142557480();
};

void FUN_141b10d00(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::FUN_142557480()
{
    count = 2147483648;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_142557480

// @f4 0x1425574d0
namespace f4m_1425574d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x248.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x244];
    Member member;

    Holder* FUN_1425574d0();
};

void FUN_141b10d00(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::FUN_1425574d0()
{
    count = 2147483648;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_1425574d0

// @f4 0x142557510
namespace f4m_142557510 {
extern "C" {
void FUN_1424cae30(void* elem);
void FUN_141b11be0(void* arr);
void FUN_141b10fc0(void* member);
}

struct _142557510_Elem {
    uint8_t bytes[72];
};

struct _SmallArr_142557510 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[576];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_142557510();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_142557510::Clear_142557510() {
    if (Data()) {
        uint32_t n = size;
        _142557510_Elem* p = (_142557510_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            FUN_1424cae30(&p[i]);
        }
        FUN_141b11be0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_142557510

// @f4 0x1425575c0
namespace f4m_1425575c0 {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_1425575c0(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xe0);
    }
}
}   // namespace f4m_1425575c0

// @f4 0x142557610
namespace f4m_142557610 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142557610(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142557610

// @f4 0x142557660
namespace f4m_142557660 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x2f];
    unsigned char m38; // +0x38
    uint8_t pad39[0x2f];
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_143036138[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1424891c0(void*);

void* FUN_142557660(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_143036138;
    if (apArg1->m68 != 0)
    {
        Object2* value = apArg1->m68;
        if (_InterlockedDecrement((long*)&apArg1->m68->m8) == 0)
        {
            value->vf0(1);
        }
    }
    FUN_1424891c0(&apArg1->m38);
    FUN_1424891c0(&apArg1->m8);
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
}   // namespace f4m_142557660

// @f4 0x1425576f0
namespace f4m_1425576f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_1400203f0(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* FUN_1425576f0(void* p, uint32_t flags) {
    FUN_1400203f0(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        r->m_heap->blockFree(p, 0xe0);
    }
    return p;
}
}   // namespace f4m_1425576f0

// @f4 0x142557750
namespace f4m_142557750 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x240>, public BSTArrayBase {
public:
    uint32_t FUN_142557750();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_142557750()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x240> > functor(this);
    return AddUninitialized(functor, oldCapacity, 72);
}
}   // namespace f4m_142557750

// @f4 0x142557790
namespace f4m_142557790 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_142557790(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 576); }
}   // namespace f4m_142557790

// @f4 0x1425577a0
namespace f4m_1425577a0 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_1425577a0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0x240);
}
}   // namespace f4m_1425577a0

// @f4 0x1425577b0
namespace f4m_1425577b0 {
int64_t FUN_141b158f0();  // the current tick count

// Answers whether the timer's limit (+0xB0) is set and has been exceeded since its start (+0xA8).
bool FUN_1425577b0(char* object)
{
    int64_t limit = *reinterpret_cast<int64_t*>(object + 0xB0);
    if (limit && FUN_141b158f0() - *reinterpret_cast<int64_t*>(object + 0xA8) > *reinterpret_cast<int64_t*>(object + 0xB0)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1425577b0

// @f4 0x1425577f0
namespace f4m_1425577f0 {
struct LargeItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

void FUN_1424cae30(LargeItem* item);

// A small array keeping up to 8 items inline; bit 31 of the first word marks inline storage.
struct SmallItemArray {
    bool IsLocal() const { return (capacityAndFlag >> 31) != 0; }
    LargeItem* Data() {
        return IsLocal() ? reinterpret_cast<LargeItem*>(&heapItems) : heapItems;
    }
    uint32_t& Size() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + 0x248); }

    uint32_t capacityAndFlag;
    uint32_t unk04;
    LargeItem* heapItems;
};

void FUN_141b11be0(SmallItemArray* array);

// Destroys all items; frees the heap block too when release is set.
void FUN_1425577f0(SmallItemArray* array, bool release) {
    if (array->Data()) {
        uint32_t count = array->Size();
        LargeItem* item = array->Data();
        for (uint32_t i = 0; i < count; ++i) {
            FUN_1424cae30(item);
            ++item;
        }
        if (release) {
            FUN_141b11be0(array);
        }
        array->Size() = 0;
    }
}
}   // namespace f4m_1425577f0

// @f4 0x142557880
namespace f4m_142557880 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_142557880();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_142557880()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_142557880

// @f4 0x142557890
namespace f4m_142557890 {
void FUN_141b11be0();

void FUN_142557890(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_142557890

// @f4 0x1425578a0
namespace f4m_1425578a0 {
struct ArrayElement48
{
	void FUN_1424cae30();  // destroy in place

	uint8_t storage[0x48];
};

// Small array: bit 31 of the header says the elements are stored inline.
struct SmallElementArray
{
	ArrayElement48* GetData()
	{
		return (header & 0x80000000) ? reinterpret_cast<ArrayElement48*>(&heapData) : heapData;
	}

	void FUN_1425578a0(uint32_t a_start, uint32_t a_count);

	uint32_t        header;    // 00
	uint32_t        unk04;     // 04
	ArrayElement48* heapData;  // 08 (or the first inline element)
};

// src: reasoned - destroys a_count elements starting at a_start.
void SmallElementArray::FUN_1425578a0(uint32_t a_start, uint32_t a_count)
{
	ArrayElement48* element = GetData() + a_start;
	for (uint32_t i = 0; i < a_count; ++i)
		element[i].FUN_1424cae30();
}
}   // namespace f4m_1425578a0

// @f4 0x142557910
namespace f4m_142557910 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation

// BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator>
struct BSNavmeshEdgeLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshEdgeLocationArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(BSNavmeshEdgeLocation) */);
}
}   // namespace f4m_142557910

// @f4 0x142557990
namespace f4m_142557990 {
struct Alloc_142557990 { char pad[8]; void* heap; };
void FUN_141b11a60(void* heap, void* a, void* b, void* c, uint32_t d, uint32_t e, uint32_t f) throw();

struct Functor_142557990 {
    char pad[8];
    void* heap;
    void FUN_142557990(void* a, void* b, void* c, uint32_t d, uint32_t e);
};

void Functor_142557990::FUN_142557990(void* a, void* b, void* c, uint32_t d, uint32_t e) {
    FUN_141b11a60(heap, a, b, c, d, e, 0x240);
}
}   // namespace f4m_142557990

// @f4 0x1425579f0
namespace f4m_1425579f0 {
void FUN_1425579f0(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 40);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1425579f0

// @f4 0x142557a50
namespace f4m_142557a50 {
struct Entry
{
    uint8_t value[72];
};

void FUN_141b11260(void* first, void* second, void* scratch, size_t size);

struct InlineEntryArray
{
    uint32_t capacityAndFlags;
    union
    {
        Entry* allocation;
        Entry inlineEntries[1];
    };

    Entry* Data()
    {
        const uint32_t inlineFlag = capacityAndFlags >> 31;
        return inlineFlag ? inlineEntries : allocation;
    }

    void FUN_142557a50(uint32_t first, uint32_t second);
};

void InlineEntryArray::FUN_142557a50(uint32_t first, uint32_t second)
{
    Entry scratch;
    FUN_141b11260(&Data()[first], &Data()[second], &scratch, sizeof(scratch));
}
}   // namespace f4m_142557a50

// @f4 0x142557aa0
namespace f4m_142557aa0 {
void FUN_141b11260(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls FUN_141b11260 for 0x48-byte items, giving it room for one item on the stack.
void FUN_142557aa0(void* target, void* source)
{
    char scratch[0x48];
    FUN_141b11260(target, source, scratch, 0x48);
}
}   // namespace f4m_142557aa0

// @f4 0x142557b50
namespace f4m_142557b50 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};

struct Source
{
	char pad00[0x88];
	unsigned int u88;
};

extern void* DAT_1430361f8[];

Object* FUN_142557b50(Object* apThis, Source* apOther)
{
	apThis->pVtable = DAT_1430361f8;
	apThis->u8 = apOther->u88;
	return apThis;
}
}   // namespace f4m_142557b50

// @f4 0x142557b70
namespace f4m_142557b70 {
extern float DAT_1438ad1b0;  // default maximum Z step

struct BSPathSmootherPOV
{
	uint32_t eType;  // 00
	float x;         // 04
	float y;         // 08
	float z;         // 0C
};

class GroundPathRayValidator
{
public:
	virtual bool ValidateZDelta(const BSPathSmootherPOV& arParentPOV, const BSPathSmootherPOV& arThisPOV);

	float fMaxZStep;  // 08
};

// src: PC_PDB_2019 0x142557b70
bool GroundPathRayValidator::ValidateZDelta(const BSPathSmootherPOV& arParentPOV, const BSPathSmootherPOV& arThisPOV)
{
	const float dx = arThisPOV.x - arParentPOV.x;
	const float dy = arThisPOV.y - arParentPOV.y;
	const float dz = arThisPOV.z - arParentPOV.z;
	const float horiz = dy * dy + dx * dx;
	const float dzSq = dz * dz;
	const float step = (arThisPOV.eType == 3) ? fMaxZStep : DAT_1438ad1b0;
	const float slope = horiz * 2.0f * 2.0f;
	const float stepSq = step * step;
	const float allowed = (stepSq > slope) ? stepSq : slope;
	return allowed >= dzSq;
}
}   // namespace f4m_142557b70

// @f4 0x142557c10
namespace f4m_142557c10 {
struct DispatchObject142557c10 { const void* dispatch; };
extern const char DAT_143036218[];

DispatchObject142557c10* FUN_142557c10(DispatchObject142557c10* self)
{
    self->dispatch = DAT_143036218;
    return self;
}
}   // namespace f4m_142557c10

// @f4 0x142557c30
namespace f4m_142557c30 {
class WaterPathRayValidator;

bool FUN_142557c30(const WaterPathRayValidator*)
{
    return true;
}
}   // namespace f4m_142557c30

// @f4 0x142557c40
namespace f4m_142557c40 {
class WaterPathRayValidator;

bool FUN_142557c40(const WaterPathRayValidator*)
{
    return true;
}
}   // namespace f4m_142557c40

// @f4 0x142557c50
namespace f4m_142557c50 {
// Allocator half of the object's array: the heap it draws from, then its block and capacity.
struct ScrapAllocator142557c50
{
    ScrapAllocator142557c50() : heap(0), data(0), capacity(0) {}

    void* heap;
    void* data;
    uint32_t capacity;
};

extern float DAT_1438ad198;   // scale applied to the stored rate

extern const void* const DAT_142c49db8[];   // vtable of the allocator functor for this allocator type

// The array's allocator functor: the functor vtable for this allocator type and the allocator it serves.
struct ScrapFunctor142557c50
{
    ScrapFunctor142557c50(ScrapAllocator142557c50* allocator) : vtbl(DAT_142c49db8), allocator(allocator) {}

    const void* const* vtbl;
    ScrapAllocator142557c50* allocator;
};

void FUN_141b10d00(BSTArrayBase* array);
uint32_t FUN_141b10d50(BSTArrayBase* array, ScrapFunctor142557c50& allocator, uint32_t capacity, uint32_t itemSize);

// An array of 0x28-byte entries reserved for 0x20 of them, followed by the construction arguments.
struct Object142557c50
{
    Object142557c50(void* owner, void* first, void* second, void* third, float value, float rate, uint8_t flag);

    ScrapAllocator142557c50 allocator;   // +0x00
    BSTArrayBase array;                  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    float unk38;
    uint8_t unk3c;
    float unk40;
    void* unk48;
};

// src: reasoned name unknown; kept as the placeholder.
// Builds the array, reserves room for 0x20 entries, then stores the arguments (the rate scaled by a constant).
Object142557c50::Object142557c50(void* owner, void* first, void* second, void* third, float value, float rate, uint8_t flag)
{
    FUN_141b10d00(&array);
    ScrapFunctor142557c50 functor(&allocator);
    FUN_141b10d50(&array, functor, 0x20, 0x28);
    unk20 = first;
    unk28 = second;
    unk30 = third;
    unk38 = value;
    unk3c = flag;
    unk40 = DAT_1438ad198 * rate;
    unk48 = owner;
}
}   // namespace f4m_142557c50

// @f4 0x142557d20
namespace f4m_142557d20 {
struct Position_142557d20
{
    float x, y, z;
};

struct Element_142557d20
{
    Element_142557d20(void* t, uint16_t i, uint32_t c, float x, float y, float z) : target(t), id(i), count(c) { pos.x = x; pos.y = y; pos.z = z; }
    Element_142557d20(const Element_142557d20& o)
        : target(o.target), id(o.id), count(o.count)
    {
        pos.x = o.pos.x;
        pos.y = o.pos.y;
        pos.z = o.pos.z;
    }

    void* target;               // 0x00
    uint16_t id;                // 0x08
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t count;             // 0x10
    uint32_t pad14;
    Position_142557d20 pos;     // 0x18
};

typedef Element_142557d20 Request_142557d20;

// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Element_142557d20* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_142557d20 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18

    bool FUN_142557d20(const Request_142557d20* request);
};

void FUN_1424b3360(void* target, uint16_t id, const Position_142557d20* pos, float* z);

bool ScrapArray_142557d20::FUN_142557d20(const Request_142557d20* request)
{
    const Position_142557d20* pp = &request->pos;
    Element_142557d20 element(request->target, request->id, request->count, pp->x, pp->y, pp->z);
    FUN_1424b3360(element.target, element.id, pp, &element.pos.z);
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Element_142557d20));
    if (index != 0xffffffff)
        new (data + index) Element_142557d20(element);
    return true;
}
}   // namespace f4m_142557d20

// @f4 0x142557e00
namespace f4m_142557e00 {
class ScrapHeap;
class NiPoint3;
class BSPathingNode;
struct BSFastNavmeshEdgeLocation;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool Insert(uint32_t index, const T& value);
    uint32_t Add(const T& value);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

typedef BSScrapArray<BSFastNavmeshEdgeLocation> EdgeLocations;
typedef BSScrapArray<BSPathingNode> PathNodes;

// Both callees append nodes with scaled tangents. Only the first also
// consults the heights of the triangles between the endpoints.
extern "C" bool FUN_142558ae0(const EdgeLocations&, PathNodes&, const NiPoint3&, float, float);
extern "C" bool FUN_142558890(const EdgeLocations&, PathNodes&, const NiPoint3&, float, float);

class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    bool GenerateLocationsAndTangents();

    EdgeLocations locations;
    const BSFastNavmeshEdgeLocation& start;
    const BSFastNavmeshEdgeLocation& end;
    const NiPoint3& tangent;
    float tangentScale;
    bool checkTriangleHeights;
    float maxDeviation;
    PathNodes& nodes;
};

// src: PC_PDB_2019 0x142557e00
bool PathSmootherAddNodeForLargeZDeltaFunctor::GenerateLocationsAndTangents()
{
    bool generated = locations.size != 0;
    if (generated) {
        locations.Insert(0, start);
        locations.Add(end);
        if (checkTriangleHeights)
            generated = FUN_142558ae0(locations, nodes, tangent, maxDeviation, tangentScale);
        else
            generated = FUN_142558890(locations, nodes, tangent, maxDeviation, tangentScale);
    }
    return generated;
}
}   // namespace f4m_142557e00

// @f4 0x142557e70
namespace f4m_142557e70 {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

// Stand-in for the array base; its default constructor is FUN_141b10d00.
class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00();

    uint32_t size;
};

bool FUN_141b10d50(ArrayBase_FUN_141b10d00* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    explicit BSScrapArray(uint32_t aiInitialReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(&base, functor, aiInitialReserve, sizeof(T));
    }

    ArrayBase_FUN_141b10d00 base;   // 0x18
};

class BSPathingNode
{
public:
    char data[0x28];
};

struct BSFastNavmeshEdgeLocation
{
    uint64_t handle[3];
    NiPoint3 Location;      // 0x18
};

extern const float DAT_1438ad198;

class PathSmootherAddNodeForWaterPath
{
public:
    PathSmootherAddNodeForWaterPath(const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal, BSScrapArray<BSPathingNode>& arOutNodes, const BSFastNavmeshEdgeLocation& arStart, const BSFastNavmeshEdgeLocation& arEnd, const NiPoint3& arUnitDelta, float afActorRadius, float afActorHeight);

    BSScrapArray<BSFastNavmeshEdgeLocation> Intersections;  // 0x00
    const BSFastNavmeshEdgeLocation& rStart;                // 0x20
    const BSFastNavmeshEdgeLocation& rEnd;                  // 0x28
    const NiPoint3& rUnitDelta;                             // 0x30
    float fActorRadius;                                     // 0x38
    float fMaxDistanceFromNavmesh;                          // 0x3c
    const NiPoint3& rPointOnPlane;                          // 0x40
    const NiPoint3& rPlaneNormal;                           // 0x48
    BSScrapArray<BSPathingNode>& rOutNodes;                 // 0x50
};

// src: PC_PDB_2019 0x142557e70
PathSmootherAddNodeForWaterPath::PathSmootherAddNodeForWaterPath(const NiPoint3& arPointOnPlane, const NiPoint3& arPlaneNormal, BSScrapArray<BSPathingNode>& arOutNodes, const BSFastNavmeshEdgeLocation& arStart, const BSFastNavmeshEdgeLocation& arEnd, const NiPoint3& arUnitDelta, float afActorRadius, float afActorHeight)
    : Intersections(32)
    , rStart(arStart)
    , rEnd(arEnd)
    , rUnitDelta(arUnitDelta)
    , fActorRadius(afActorRadius)
    , fMaxDistanceFromNavmesh(DAT_1438ad198 * afActorHeight)
    , rPointOnPlane(arPointOnPlane)
    , rPlaneNormal(arPlaneNormal)
    , rOutNodes(arOutNodes)
{
}
}   // namespace f4m_142557e70
