// src/f4staging/f4blk_140bc0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140bc0110
namespace f4m_140bc0110 {
// FUN_140bc0110: inserts a key and its value into a scatter table keyed by 64-bit values, growing the table while an
// attempt reports it full (0); the caller's out flag is passed on to each attempt. Returns whether the final attempt
// reported 1.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; 0 when it has none. The last argument is a one-byte out flag.
    uint32_t FUN_140bbffc0(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void FUN_1405504b0();  // grows the table
    bool FUN_140bc0110(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

bool ScatterTable::FUN_140bc0110(const uint64_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    uint32_t result;
    while ((result = FUN_140bbffc0(entries, hash, key, value, flag)) == 0)
        FUN_1405504b0();
    return result == 1;
}
}   // namespace f4m_140bc0110

// @f4 0x140bc02a0
namespace f4m_140bc02a0 {
struct OptionalByte_140bc02a0
{
	unsigned char m_value;  // 00
	volatile bool m_set;    // 01

	OptionalByte_140bc02a0* FUN_140bc02a0(unsigned char a_value);
};

OptionalByte_140bc02a0* OptionalByte_140bc02a0::FUN_140bc02a0(unsigned char a_value)
{
	m_value = a_value;
	m_set = true;
	return this;
}
}   // namespace f4m_140bc02a0

// @f4 0x140bc02b0
namespace f4m_140bc02b0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned char u18;
};



Object* FUN_140bc02b0(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4)
{
	apThis->u0 = auiArg1;
	apThis->u8 = (unsigned int)auiArg2;
	apThis->u18 = (unsigned char)((unsigned char)auiArg4);
	apThis->u10 = auiArg3;
	return apThis;
}
}   // namespace f4m_140bc02b0

// @f4 0x140bc02d0
namespace f4m_140bc02d0 {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
	volatile unsigned __int64 u20;
	volatile unsigned int u28;
	char pad2c[0x14];
	volatile unsigned __int64 u40;
	volatile unsigned int u48;
};
extern void* DAT_142d26008[];

Object* FUN_140bc02d0(Object* apThis)
{
	apThis->u8 = 0xffffffff;
	apThis->pVtable = DAT_142d26008;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_140bc02d0

// @f4 0x140bc0300
namespace f4m_140bc0300 {
// Does nothing (an empty override or callback).
void FUN_140bc0300()
{
}
}   // namespace f4m_140bc0300

// @f4 0x140bc0310
namespace f4m_140bc0310 {
// Does nothing (an empty override or callback).
void FUN_140bc0310()
{
}
}   // namespace f4m_140bc0310

// @f4 0x140bc0320
namespace f4m_140bc0320 {
// Does nothing (an empty override or callback).
void FUN_140bc0320()
{
}
}   // namespace f4m_140bc0320

// @f4 0x140bc0330
namespace f4m_140bc0330 {
// Does nothing (an empty override or callback).
void FUN_140bc0330()
{
}
}   // namespace f4m_140bc0330

// @f4 0x140bc0340
namespace f4m_140bc0340 {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void FUN_140bc0340();
};

// Clears the flag if it is set.
void Object::FUN_140bc0340()
{
    if (flag)
        flag = false;
}
}   // namespace f4m_140bc0340

// @f4 0x140bc03d0
namespace f4m_140bc03d0 {
struct Object;
void FUN_14210ebf0(Object* object);
void FUN_142107210(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_140bc03d0(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::FUN_140bc03d0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    if (object)
        FUN_142107210(object);
    object = other;
    return this;
}
}   // namespace f4m_140bc03d0

// @f4 0x140bc0790
namespace f4m_140bc0790 {
void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);
void FUN_141b41ed0(void* dest, void* entry);

struct HashEntry_140bc0790 {
    const void* key;              
    HashEntry_140bc0790* next;    
};

struct HashTable_140bc0790 {
    uint32_t unk00;               
    uint32_t mask;                
    uint32_t unk08;               
    uint32_t unk0c;               
    HashEntry_140bc0790* end;     
    uint64_t unk18;               
    HashEntry_140bc0790* buckets; 
};

bool FUN_140bc0790(HashTable_140bc0790* table, const void** key, void* out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry_140bc0790* found = 0;
    HashEntry_140bc0790* buckets = table->buckets;
    if (buckets) {
        HashEntry_140bc0790* entry = &buckets[(table->mask - 1) & (uint64_t)hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_141b41ed0(out, found);

    return result;
}
}   // namespace f4m_140bc0790

// @f4 0x140bc08f0
namespace f4m_140bc08f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140bc08f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140bc08f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140bc08f0;
class Unknown140bc08f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140bc08f0 {
public:
    virtual ~UnknownSink140bc08f0();
    virtual int ProcessEvent(const UnknownEvent140bc08f0* event, Unknown140bc08f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140bc08f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140bc08f0*> sinks;
    BSTArray<UnknownSink140bc08f0*> pendingRegisters;
    BSTArray<UnknownSink140bc08f0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140bc08f0(const UnknownEvent140bc08f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140bc08f0::FUN_140bc08f0(const UnknownEvent140bc08f0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140bc08f0

// @f4 0x140bc0e10
namespace f4m_140bc0e10 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table (16 bytes, as FUN_140bbffc0 indexes them): the key and the next entry of the chain.
struct ScatterEntry_140bc0e10
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_140bc0e10* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_140bc0e10
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_140bc0e10* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_140bc0e10* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int FUN_140bbffc0(ScatterEntry_140bc0e10* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void FUN_1405504b0();  // grows the table

	bool FUN_140bc0e10(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_140bc0e10::FUN_140bc0e10(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = FUN_140bbffc0(m_entries, hash, a_key, a_value, &inserted)) == 0)
		FUN_1405504b0();
	return result == 1;
}
}   // namespace f4m_140bc0e10

// @f4 0x140bc0eb0
namespace f4m_140bc0eb0 {
namespace Scaleform
{
class RefCountVImpl_140bc0eb0
{
public:
    void FUN_14210ebf0() throw();       // AddRef
    void* vtable;
    int32_t refCount;
};

namespace GFx
{
class Movie : public RefCountVImpl_140bc0eb0
{
public:
    void Release() throw();
    void* pad[2];
};

class Value
{
public:
    const Value& operator=(const Value& other) throw();

    void* pObjectInterface;     // 0x00
    uint32_t Type;              // 0x08
    uint64_t mValue;            // 0x10
    uint64_t DataAux;           // 0x18
};
}

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* other) throw()
    {
        if (other)
            other->FUN_14210ebf0();
        if (pObject)
            pObject->Release();
        pObject = other;
        return *this;
    }

    C* pObject;
};
}

struct BSInputEventReceiver_140bc0eb0
{
    void* vtable;
    void* pad;
};

namespace nsStartMenu_InputMapping
{
class RemapHandler : public BSInputEventReceiver_140bc0eb0
{
public:
    void StartRemapMode(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arMenuObj, const char* astrRemapEventName, Scaleform::GFx::Value& arEntryList);

    Scaleform::Ptr<Scaleform::GFx::Movie> spMoviePtr;   // 0x10
    const char* strRemapEventName;                      // 0x18
    Scaleform::GFx::Value EntryList;                    // 0x20
    Scaleform::GFx::Value MenuObj;                      // 0x40
};

// src: PC_PDB_2019 0x140bc0eb0
void RemapHandler::StartRemapMode(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arMenuObj, const char* astrRemapEventName, Scaleform::GFx::Value& arEntryList)
{
    spMoviePtr = &arMovie;
    strRemapEventName = astrRemapEventName;
    EntryList = arEntryList;
    MenuObj = arMenuObj;
}
}
}   // namespace f4m_140bc0eb0

// @f4 0x140bc0f30
namespace f4m_140bc0f30 {
namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        T* pObject;

        T* operator=(T* p)
        {
            if (p) p->AddRef();
            if (pObject) pObject->Release();
            pObject = p;
            return pObject;
        }
    };

    namespace GFx
    {
        class Movie
        {
        public:
            void AddRef();
            void Release();
        };

        class Value
        {
        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* pval, void* pdata);
                void ObjectAddRef(Value* pval, void* pdata);
            };

            ObjectInterface* pObjectInterface;
            ValueType Type;
            void* mValue;
            uint64_t DataAux;

            Value() : pObjectInterface(0), Type(VT_Undefined) {}

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue);
                pObjectInterface = 0;
            }

            void ChangeType(ValueType type)
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = type;
            }

            void SetUndefined()
            {
                ChangeType(VT_Undefined);
            }
        };
    }
}

namespace nsStartMenu_InputMapping
{
    class BSInputEventReceiver
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
    };

    class RemapHandler : public BSInputEventReceiver
    {
    public:
        Scaleform::Ptr<Scaleform::GFx::Movie> spMoviePtr;
        const char* strRemapEventName;
        Scaleform::GFx::Value EntryList;
        Scaleform::GFx::Value MenuObj;

        void StopRemapMode();
    };

    // src: PC_PDB_2019 0x140bc0f30
    void RemapHandler::StopRemapMode()
    {
        if (spMoviePtr.pObject)
        {
            EntryList.SetUndefined();
            MenuObj.SetUndefined();
            spMoviePtr = nullptr;
        }
    }
}
}   // namespace f4m_140bc0f30
