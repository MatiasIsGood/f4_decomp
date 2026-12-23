// src/f4staging/f4blk_142640000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <bitset>
#include <type_traits>
#include <vector>
#include <atomic>
#include <utility>
#include <stdexcept>
#include <new>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x142647040
namespace f4m_142647040 {
struct Obj { char m_pad[1]; };
Obj* FUN_142647040(Obj* self) { return (Obj*)((char*)self + 0xd2f4); }
}   // namespace f4m_142647040

// @f4 0x142647050
namespace f4m_142647050 {
struct Obj {
    char m_pad_0x0[0x244];
    int m_value;
};

int FUN_142647050(Obj* self) { return self->m_value; }
}   // namespace f4m_142647050

// @f4 0x142647060
namespace f4m_142647060 {
// Returns its argument unchanged.
void* FUN_142647060(void* object)
{
    return object;
}
}   // namespace f4m_142647060

// @f4 0x142647070
namespace f4m_142647070 {
// Returns its argument unchanged.
void* FUN_142647070(void* object)
{
    return object;
}
}   // namespace f4m_142647070

// @f4 0x142647080
namespace f4m_142647080 {
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;

void FUN_1425ee650(int level, const char* message);

namespace bnet {

struct Server {
    char data[0xa80];
};

class NetworkLoop {
public:
    virtual bool IsActive(int index);

    Server* first;              // 0x08
    Server* last;               // 0x10
    char pad18[0x28 - 0x18];
    Server inlineServer;        // 0x28
    char pad[0xd230 - 0x28 - sizeof(Server)];
    int64_t serverIndex[8];     // 0xd230

    Server* Begin() { return first == last ? &inlineServer : first; }

    Server* FUN_142647080(int index);
};

Server* NetworkLoop::FUN_142647080(int index)
{
    if (!IsActive(index)) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 5 && DAT_1438b09d8 >= 0)
            FUN_1425ee650(5, "Server not activated");
        return Begin();
    }
    int64_t slot = serverIndex[index];
    Server* base = first;
    return base != last ? base + slot : &inlineServer + slot;
}
}
}   // namespace f4m_142647080

// @f4 0x142647130
namespace f4m_142647130 {
struct Object_142647130
{
    bool FUN_142647130(int position) const;

    uint8_t        unk00[0xd228];
    std::bitset<20> flags; // 0xd228
};

// Tests one of the object's 20 flags (throws out_of_range past the end).
bool Object_142647130::FUN_142647130(int position) const
{
    return flags.test(position);
}
}   // namespace f4m_142647130

// @f4 0x142647180
namespace f4m_142647180 {
namespace bnet
{
// src: reasoned names from the connection reset and setup calls.
struct ConnectionSlot;

struct HttpConnectionState
{
    void* session;
    void* connection;
    bool secure;

    void FUN_14267d240();
    bool FUN_14267d280(ConnectionSlot& slot, const uint32_t* settings);
};

struct ConnectionSlot
{
    std::aligned_storage<0xa68, 8>::type connectionData;
    HttpConnectionState state;
};

struct ConnectionSlots
{
    std::vector<ConnectionSlot> heapSlots;
    size_t inlineSlotCount;
    ConnectionSlot inlineSlots[20];

    ConnectionSlot& operator[](size_t slot)
    {
        return !heapSlots.empty() ? heapSlots[slot] : inlineSlots[slot];
    }
};

// src: RTTI for NetworkLoop; reasoned name for its connection provider interface.
class NetworkLoopConnectionProvider
{
public:
    virtual bool FUN_142647180(void* request, int index);

private:
    ConnectionSlots slots;
    uint32_t activeSlots;
    int64_t slotIndices[20];
    std::aligned_storage<0x24, 4>::type connectionPolicy;
    uint32_t settings;
};
}

bool bnet::NetworkLoopConnectionProvider::FUN_142647180(void*, int index)
{
    ConnectionSlot& connection = slots[slotIndices[index]];
    HttpConnectionState& state = slots[slotIndices[index]].state;
    state.FUN_14267d240();
    return state.FUN_14267d280(connection, &settings);
}
}   // namespace f4m_142647180

// @f4 0x142647220
namespace f4m_142647220 {
struct OwnedPayload
{
    void* pObject;
    void (*pDeleter)(void*);

    OwnedPayload(OwnedPayload&& arOther)
        : pObject(arOther.pObject)
        , pDeleter(arOther.pDeleter)
    {
        arOther.pObject = nullptr;
        arOther.pDeleter = nullptr;
    }

    ~OwnedPayload()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = nullptr;
    }

private:
    OwnedPayload(const OwnedPayload&);
};

void FUN_1425ecd40(void* apSelf, OwnedPayload aPayload);

void FUN_142647220(void* apSelf, OwnedPayload aPayload)
{
    std::atomic<int>* pState = reinterpret_cast<std::atomic<int>*>(reinterpret_cast<char*>(apSelf) - 4);
    if (pState->load() != 0)
        return;
    FUN_1425ecd40(apSelf, std::move(aPayload));
}
}   // namespace f4m_142647220

// @f4 0x1426472e0
namespace f4m_1426472e0 {
void FUN_14267d1d0(void* handles);
void FUN_1425f24f0(void* request);

struct RequestBase
{
    char m_requestData[0xa68];   // three buffers at 0x0, 0x120 and 0x248, freed by its dtor
    ~RequestBase() { FUN_1425f24f0(this); }
};

// WinHTTP handles, closed by its dtor
struct HttpHandles
{
    void* m_connection;
    void* m_request;
    void* m_session;
    ~HttpHandles() { FUN_14267d1d0(this); }
};

struct Request : RequestBase
{
    HttpHandles m_handles;
};

// Destroys the elements in [first, last) of an allocator-owned array (std _Destroy_range shape).
void FUN_1426472e0(void* allocator, Request* first, Request* last)
{
    for (Request* p = first; p != last; ++p)
        if (p)
            p->~Request();
}
}   // namespace f4m_1426472e0

// @f4 0x142647350
namespace f4m_142647350 {
struct EntryVectorStorage
{
    const char* begin;
    const char* end;
    const char* storageEnd;
};

size_t FUN_142647350(const EntryVectorStorage* storage, size_t requestedCapacity)
{
    const size_t entrySize = 2688;
    const size_t maxCapacity = static_cast<size_t>(-1) / entrySize;
    size_t capacity = (storage->storageEnd - storage->begin) / static_cast<ptrdiff_t>(entrySize);
    const size_t half = capacity / 2;
    capacity = maxCapacity - half < capacity ? 0 : capacity + half;
    if (capacity < requestedCapacity)
        capacity = requestedCapacity;
    return capacity;
}
}   // namespace f4m_142647350

// @f4 0x1426473b0
namespace f4m_1426473b0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426473b0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426473b0

// @f4 0x1426473d0
namespace f4m_1426473d0 {
// Does nothing (an empty override or callback).
void FUN_1426473d0()
{
}
}   // namespace f4m_1426473d0

// @f4 0x1426473e0
namespace f4m_1426473e0 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);



namespace bnet {
struct ConnectionSettings {
    unsigned long long storage[333];
    void FUN_1425f24f0();
    ~ConnectionSettings() { FUN_1425f24f0(); }
};
struct ConnectionHandle {
    void* object;
    void* owner;
    bool active;
    void FUN_14267d1d0();
    ~ConnectionHandle() { FUN_14267d1d0(); }
};
struct NetworkLoop {
    struct Connection {
        ConnectionSettings settings;
        ConnectionHandle handle;
    };
};
}
typedef bnet::NetworkLoop::Connection Element;
static_assert(sizeof(Element) == 0xa80, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* FUN_142646000(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return FUN_142646000(begin, end, out, alloc, nullptr, tag);
}
struct Vector_1426473e0 {
    Element* first;
    Element* last;
    Element* limit;
    void FUN_1426473e0(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1426473e0::FUN_1426473e0(size_t count) {
    Element* replacement = static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_1426473e0

// @f4 0x1426474f0
namespace f4m_1426474f0 {
// std::vector<bnet::NetworkLoop::Connection,bnet::_impl::StdAllocator<bnet::NetworkLoop::Connection>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_NetworkLoop_Connection_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_Vector {
    // bnet::NetworkLoop::Connection,bnet::_impl::StdAllocator<bnet::NetworkLoop::Connection>: 2688 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[2688];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t FUN_142647350(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_1426473e0(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_NetworkLoop_Connection_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_1426473e0(FUN_142647350(size() + count));
    }
}
}   // namespace f4m_1426474f0

// @f4 0x142647590
namespace f4m_142647590 {
extern "C" extern void (*DAT_1465a34c0)(void*);

void FUN_1425f24f0(void*);
void FUN_14267d1d0(void*);

struct HttpHandles {
    void* handles[3];
    ~HttpHandles() {
        FUN_14267d1d0(this);
    }
};

struct HttpRequestItemBase {
    uint8_t data[0xa68];
    ~HttpRequestItemBase() {
        FUN_1425f24f0(this);
    }
};

struct HttpRequestItem : HttpRequestItemBase {
    HttpHandles httpHandles;
};

struct HttpRequestArray {
    HttpRequestItem* first;
    HttpRequestItem* last;
    HttpRequestItem* end;
};

// src: reasoned name 0x142647590
void ClearHttpRequestArray(HttpRequestArray* arr) {
    if (arr->first) {
        HttpRequestItem* end = arr->last;
        for (HttpRequestItem* it = arr->first; it != end; ++it) {
            if (it) {
                it->~HttpRequestItem();
            }
        }
        DAT_1465a34c0(arr->first);
        arr->first = 0;
        arr->last = 0;
        arr->end = 0;
    }
}
}   // namespace f4m_142647590

// @f4 0x142647650
namespace f4m_142647650 {
// FUN_142647650: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142647650()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142647650

// @f4 0x142647730
namespace f4m_142647730 {
void FUN_142646790();
void FUN_142647770(void* a1);

void FUN_142647730(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        FUN_142646790();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        FUN_142647770(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_142647730

// @f4 0x142647770
namespace f4m_142647770 {
struct EntryDetails {
    uint64_t detailState[3];
    void FUN_14267d1d0();
};

struct Entry {
    std::aligned_storage<0xa68, 8>::type entryState;
    EntryDetails details;

    void FUN_1425f24f0();
};

struct EntryArray {
    Entry* begin;
    Entry* end;
    Entry* allocationEnd;

    void FUN_142647770();
};

void EntryArray::FUN_142647770()
{
    Entry* last = end;
    Entry* entry = begin;
    while (entry != last) {
        if (entry) {
            entry->details.FUN_14267d1d0();
            entry->FUN_1425f24f0();
        }
        ++entry;
    }
    end = begin;
}
}   // namespace f4m_142647770

// @f4 0x1426477e0
namespace f4m_1426477e0 {
class Base_FUN_142643f80
{
public:
    Base_FUN_142643f80(const Base_FUN_142643f80& other);
    ~Base_FUN_142643f80();
    char data[0xa68];
};

class Member_FUN_14267d190
{
public:
    Member_FUN_14267d190(const Member_FUN_14267d190& other);
    char data[0x20];
};

class Object_1426477e0 : public Base_FUN_142643f80
{
public:
    Object_1426477e0(const Object_1426477e0& other) : Base_FUN_142643f80(other), member(other.member) {}
    Member_FUN_14267d190 member;    // 0xa68
};

void FUN_1426477e0(void* unused, Object_1426477e0* dest, const Object_1426477e0& source)
{
    ::new ((void*)dest) Object_1426477e0(source);
}
}   // namespace f4m_1426477e0

// @f4 0x142647870
namespace f4m_142647870 {
void FUN_14267d1d0(void* arg);
void FUN_1425f24f0(void* arg);

void FUN_142647870(void* arg1, void* arg2)
{
	if (arg2) {
		try {
			FUN_14267d1d0((char*)arg2 + 0xa68);
		}
		catch (...) {
			FUN_1425f24f0(arg2);
			throw;
		}
		FUN_1425f24f0(arg2);
	}
}
}   // namespace f4m_142647870

// @f4 0x142647920
namespace f4m_142647920 {
namespace bnet {
struct ConnectionSettings;
void FUN_142643f80(ConnectionSettings*, const ConnectionSettings*);
struct ConnectionSettings {
    unsigned char storage[0xa68];
    ConnectionSettings(const ConnectionSettings& source) { FUN_142643f80(this, &source); }
    ~ConnectionSettings();
};
struct ConnectionHandle;
void FUN_14267d190(ConnectionHandle*, const ConnectionHandle*);
struct ConnectionHandle {
    ConnectionHandle() {}
    void* object;
    void* owner;
    bool active;
    ConnectionHandle(const ConnectionHandle& source) { FUN_14267d190(this, &source); }
};
struct NetworkLoop {
    struct Connection {
        ConnectionSettings settings;
        ConnectionHandle handle;
        Connection(Connection&& source)
            : settings(source.settings)
        {
            const ConnectionHandle* srcHandle = &source.handle;
            ConnectionHandle* dstHandle = &handle;
            FUN_14267d190(dstHandle, srcHandle);
        }
    };
};
}
static_assert(sizeof(bnet::NetworkLoop::Connection) == 0xa80, "connection stride");

typedef bnet::NetworkLoop::Connection Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicVector {
public:
    void FUN_142647a00(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray_142646870 {
public:
    void MigrateToDynamic(size_t capacity);
    void FUN_142647920(Element&& item);
private:
    DynamicVector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[20];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray_142646870::FUN_142647920(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.FUN_142647a00(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 20) {
            MigrateToDynamic(required);
            dynamic.FUN_142647a00(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_142647920

// @f4 0x142647a00
namespace f4m_142647a00 {
// src: vector reserve symbol and element constructors in the target.

namespace bnet {
struct ConnectionSettings {
    unsigned char storage[0xa68];
    void FUN_142643f80(const ConnectionSettings& source);
    ConnectionSettings(const ConnectionSettings& source) { FUN_142643f80(source); }
    void FUN_1425f24f0();
    ~ConnectionSettings() { FUN_1425f24f0(); }
};
struct ConnectionHandle {
    void* object;
    void* owner;
    bool active;
    void FUN_14267d190(ConnectionHandle& source);

};
struct NetworkLoop {
    struct Connection {
        ConnectionSettings settings;
        ConnectionHandle handle;
        Connection(Connection&& source)
            : settings(source.settings) { handle.FUN_14267d190(source.handle); }
    };
};
}
static_assert(sizeof(bnet::NetworkLoop::Connection) == 0xa80, "connection stride");

class bnet_NetworkLoop_Connection_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_Vector {
public:
    bnet::NetworkLoop::Connection* first;
    bnet::NetworkLoop::Connection* last;
    bnet::NetworkLoop::Connection* limit;

    void _Reserve(size_t extra);
    void push_back(bnet::NetworkLoop::Connection&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void bnet_NetworkLoop_Connection_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_Vector::push_back(bnet::NetworkLoop::Connection&& entry)
{
    std::allocator<bnet::NetworkLoop::Connection> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<bnet::NetworkLoop::Connection> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<bnet::NetworkLoop::Connection> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace f4m_142647a00

// @f4 0x142647b10
namespace f4m_142647b10 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// Element size 2688 (0xa80): the span is divided by sizeof(T).
struct T179 {
    char pad1[2688];        // Q4 debt (element)
};

// Holder: element pointers at +0x00 and +0x10.
struct H179 {
    T179* f00;              // +0x00
    char pad1[8];           // Q4 debt (0x08-0x0f)
    T179* f10;              // +0x10
};

extern void FUN_1426473e0(void*, uint64_t);

void FUN_142647b10(H179* p1, uint64_t count)
{
    uint64_t n = (uint64_t)(p1->f10 - p1->f00);
    if (n >= count) {
        return;
    }
    if (count > 0x18618618618618ull) {
        std::_Xlength_error("vector<T> too long");
    }
    FUN_1426473e0(p1, count);
}
}   // namespace f4m_142647b10

// @f4 0x142647be0
namespace f4m_142647be0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142647c50(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142647be0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142647c50);
}
}   // namespace f4m_142647be0

// @f4 0x142647c20
namespace f4m_142647c20 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142647c20(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142647c20

// @f4 0x142647c50
namespace f4m_142647c50 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142647c50(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142647c50

// @f4 0x142647c80
namespace f4m_142647c80 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_1426b69f0 {
struct Obj {
    Obj(void* a1, void* a2, void* local);
};
}

namespace {
struct Stack {
    unsigned __int64 value;
    unsigned char flag;
};
}

// FUN_142647c80: allocate a 0x3030-byte object, build a conditional stack
// argument from the source, and construct the object in place.
// src: reasoned
void* FUN_142647c80(void* a1, void* a2, Stack* src)
{
    Stack s;
    return new (DAT_1465a34b8(0x3030)) FUN_1426b69f0::Obj(
        a1, a2, (s.flag = src->flag, s.flag ? (s.value = src->value, &s) : &s));
}
}   // namespace f4m_142647c80

// @f4 0x142647d40
namespace f4m_142647d40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142647d40(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142647d40

// @f4 0x142647e00
namespace f4m_142647e00 {
extern void* (*DAT_1465a34b8)(size_t);   // allocation hook
extern void (*DAT_1465a34c0)(void*);     // matching free hook

template <class T>
struct Optional
{
    Optional(const Optional& o) { bHas = o.bHas; if (bHas) kValue = o.kValue; }
    T kValue;
    bool bHas;
};

template <class T>
class Handle
{
public:
    Handle(Handle&& o) { p = o.p; pfnDelete = o.pfnDelete; o.p = 0; o.pfnDelete = 0; }
    ~Handle() { if (pfnDelete) pfnDelete(p); }
    T* p;
    void (*pfnDelete)(void*);
};

class Base {};

// bnet::UniquePtr<bnet::HttpTransport>, named after its destructor.
class FUN_1425f20a0
{
public:
    template <class U>
    FUN_1425f20a0(Handle<U>&& arOther)
    {
        m_ptr = arOther.p;
        m_deleter = arOther.pfnDelete;
        arOther.p = 0;
        arOther.pfnDelete = 0;
    }
    ~FUN_1425f20a0();

    void* m_ptr;                    // 0x00
    void (*m_deleter)(void*);       // 0x08
};


class Obj_FUN_1426b69f0 : public Base
{
public:
    Obj_FUN_1426b69f0(void* apOwner, const uint64_t& arKey, Optional<uint64_t> aOpt);
    uint64_t aData[0x606];
};

Handle<Obj_FUN_1426b69f0> FUN_142647be0(Obj_FUN_1426b69f0* p);

namespace bnet
{
class TransportFactory
{
public:
    // The request is taken over; the callback is one pointer-sized value; the timeout is optional.
    static FUN_1425f20a0 Create(void* apRequest, uint64_t aOnCompleted, const Optional<uint64_t>& arTimeout);
};
}

// src: PDB 1.10.155 0x142647e00
FUN_1425f20a0 bnet::TransportFactory::Create(void* apRequest, uint64_t aOnCompleted, const Optional<uint64_t>& arTimeout)
{
    return FUN_142647be0(new (DAT_1465a34b8(sizeof(Obj_FUN_1426b69f0))) Obj_FUN_1426b69f0(apRequest, aOnCompleted, arTimeout));
}
}   // namespace f4m_142647e00

// @f4 0x142647ee0
namespace f4m_142647ee0 {
struct SettingValueResult
{
    unsigned __int64 value;
    unsigned char flag;
    unsigned char pad[7];
};

struct SettingValueSource
{
    unsigned char pad[0x440];
    unsigned __int64 value;
    unsigned char flag;
};

struct ZeroCell
{
    volatile int value;
    int a;
    int b;
};

// src: FUN_142647ee0
SettingValueResult* FUN_142647ee0(SettingValueSource* source, SettingValueResult* result)
{
    ZeroCell cell;
    cell.value = 0;
    result->flag = source->flag;
    if (source->flag != 0)
        result->value = source->value;
    return result;
}
}   // namespace f4m_142647ee0

// @f4 0x142647f10
namespace f4m_142647f10 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142647f10(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142647f10

// @f4 0x142647f50
namespace f4m_142647f50 {
// src: PC_PDB_2019 0x142647f50
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142647f50 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142647f50();
};

void FUN_1426485c0(void* apThis);

FixedVectorImpl2_142647f50::FixedVectorImpl2_142647f50()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1426485c0(this);
}
}   // namespace f4m_142647f50

// @f4 0x142647f90
namespace f4m_142647f90 {
// src: PC_PDB_2019 0x142647f90
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142647f90 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142647f90();
};

void FUN_1426485c0(void* apThis);

FixedVectorImpl2_142647f90::FixedVectorImpl2_142647f90()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1426485c0(this);
}
}   // namespace f4m_142647f90

// @f4 0x142647fd0
namespace f4m_142647fd0 {
// src: PDB 1.10.155 0x1426480b0
// Constructor: zero the fixed header, point the write cursor at the start,
// then append the initial text.


extern void FUN_1426487b0(void* self, const wchar_t* text);

template <typename T>
class StdAllocator {
public:
    ~StdAllocator() { m_empty = 0; }

private:
    int m_empty;
};

class FUN_142647fd0 {
public:
    FUN_142647fd0(const wchar_t* text);

private:
    wchar_t* m_data;                   // 0x00
    wchar_t* m_end;                    // 0x08
    wchar_t* m_limit;                  // 0x10
    wchar_t* m_capacity;               // 0x18
    unsigned short m_length;           // 0x20
    StdAllocator<wchar_t> m_allocator; // 0x22
};

FUN_142647fd0::FUN_142647fd0(const wchar_t* text)
{
    memset(this, 0, 0x22);
    m_end = m_data;
    FUN_1426487b0(this, text);
}
}   // namespace f4m_142647fd0
