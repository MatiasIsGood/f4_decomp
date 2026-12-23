// src/f4staging/f4blk_1425e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <algorithm>
#include <assert.h>

// @f4 0x1425ea050
namespace f4m_1425ea050 {
extern void* (*DAT_1465a34b8)(size_t);
extern void FreeDefaultAlignedAllocation(void*);
extern void FUN_1425ddfa0(void*);
extern void FUN_1425ddfc0(void*);
namespace bnet { namespace _impl {
class RefCount {
public:
 long count; unsigned int reserved;
 RefCount(long initial) { _InterlockedExchange(&count,0); _InterlockedExchange(&count,initial); }
 virtual ~RefCount() { _InterlockedOr(&count,0); }
static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
};
class MutexStorage { public: unsigned __int64 fields[5]; MutexStorage(){FUN_1425ddfa0(this);} ~MutexStorage(){FUN_1425ddfc0(this);} };
class SharedMutex:public RefCount { public: MutexStorage mutex; SharedMutex():RefCount(1),mutex(){} virtual ~SharedMutex(){} };
}}
bnet::_impl::SharedMutex* FUN_1425ea050() { return ::new(DAT_1465a34b8(sizeof(bnet::_impl::SharedMutex))) bnet::_impl::SharedMutex; }
}   // namespace f4m_1425ea050

// @f4 0x1425ea0c0
namespace f4m_1425ea0c0 {
struct PoolBlock
{
    uint64_t storage[54];
};

struct BlockPool
{
    void* (*allocate)(size_t bytes);
    void* (*reallocate)(void* block, size_t bytes);
    void (*release)(void* block);

    PoolBlock blocks[50];
    void* freeBlocks[50];
    int32_t nextBlock;
    int32_t freeCount;

    void FUN_1425ea0c0(void* block);
};

void BlockPool::FUN_1425ea0c0(void* block)
{
    const uintptr_t address = reinterpret_cast<uintptr_t>(block);
    if (address >= reinterpret_cast<uintptr_t>(blocks)
        && address < reinterpret_cast<uintptr_t>(blocks + 50))
    {
        freeBlocks[freeCount] = block;
        ++freeCount;
        if (freeCount >= 50)
            freeCount = 0;
    }
    else
    {
        release(block);
    }
}
}   // namespace f4m_1425ea0c0

// @f4 0x1425ea110
namespace f4m_1425ea110 {
void FUN_1425ea110(void *object, void *value) {
  char *bytes = static_cast<char *>(object);
  char *entry = static_cast<char *>(value);
  if (entry < bytes + 0x18 || entry >= bytes + 0x1dc8) {
    typedef void (*Release)(void *value);
    Release release = *reinterpret_cast<Release *>(bytes + 0x10);
    release(value);
    return;
  }
  int32_t &count = *reinterpret_cast<int32_t *>(bytes + 0x1f5c);
  *reinterpret_cast<void **>(bytes + 0x1dc8 + count * 8) = value;
  ++count;
  if (count >= 0x32) {
    count = 0;
  }
}
}   // namespace f4m_1425ea110

// @f4 0x1425ea160
namespace f4m_1425ea160 {
struct VTable_1425ea160 {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj_1425ea160 {
    VTable_1425ea160* vtable;
    VTable_1425ea160* vtable2;
};

extern "C" void FUN_1425ea160(Obj_1425ea160* self, Obj_1425ea160* other)
{
    VTable_1425ea160* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable_1425ea160* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace f4m_1425ea160

// @f4 0x1425ea1a0
namespace f4m_1425ea1a0 {
struct VTable_1425ea160 {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj_1425ea160 {
    VTable_1425ea160* vtable;
    VTable_1425ea160* vtable2;
};

extern "C" void FUN_1425ea1a0(Obj_1425ea160* self, Obj_1425ea160* other)
{
    VTable_1425ea160* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable_1425ea160* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace f4m_1425ea1a0

// @f4 0x1425ea1e0
namespace f4m_1425ea1e0 {
struct VTable_1425ea160 {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj_1425ea160 {
    VTable_1425ea160* vtable;
    VTable_1425ea160* vtable2;
};

extern "C" void FUN_1425ea1e0(Obj_1425ea160* self, Obj_1425ea160* other)
{
    VTable_1425ea160* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable_1425ea160* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace f4m_1425ea1e0

// @f4 0x1425ea220
namespace f4m_1425ea220 {
struct VTable_1425ea160 {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj_1425ea160 {
    VTable_1425ea160* vtable;
    VTable_1425ea160* vtable2;
};

extern "C" void FUN_1425ea220(Obj_1425ea160* self, Obj_1425ea160* other)
{
    VTable_1425ea160* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable_1425ea160* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace f4m_1425ea220

// @f4 0x1425ea260
namespace f4m_1425ea260 {
struct VTable_1425ea160 {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj_1425ea160 {
    VTable_1425ea160* vtable;
    VTable_1425ea160* vtable2;
};

extern "C" void FUN_1425ea260(Obj_1425ea160* self, Obj_1425ea160* other)
{
    VTable_1425ea160* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable_1425ea160* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace f4m_1425ea260

// @f4 0x1425ea2a0
namespace f4m_1425ea2a0 {
namespace bnet {
class ConfigurationEntry;
namespace _impl {
class SharedMutex;
template<class T> class OneToManyObserver;

template<class T> class StdAllocator;

// Member names are inferred. Local elements move to heap storage on overflow.
template<class T, size_t N, bool Grow = true, class Allocator = StdAllocator<T> >
class FixedVector {
public:
    T* heapFirst;
    T* heapLast;
    T* heapLimit;
    size_t count;
    T local[N];  // Inline elements used before the vector grows.

    T* begin() { return heapFirst != heapLast ? heapFirst : local; }
    T* end() { return heapFirst != heapLast ? heapFirst + count : local + count; }
};

template<class T> class OneToManyObservable {
public:
    virtual ~OneToManyObservable();
private:
    FixedVector<OneToManyObserver<T>*, 10> observers;  // Ten inline observer pointers.
    SharedMutex* mutex;
};
}

class ConfigurationEntry : public _impl::OneToManyObservable<ConfigurationEntry> {
    const char* name;
public:
    const char* GetName() const { return name; }
};

class Configuration {
public:
    ConfigurationEntry* FindEntry(const char* name);
private:
    bool needsSort;
    _impl::FixedVector<ConfigurationEntry*, 40> entries;  // Forty inline entry pointers.
};
}

int FUN_14259b780(const char*, const char*);
bool FUN_1425ea6e0(bnet::ConfigurationEntry*, bnet::ConfigurationEntry*);
// The out-of-line std::_Sort that std::sort calls; the symbol map does not bind it yet.
void FUN_1425e8210(bnet::ConfigurationEntry**, bnet::ConfigurationEntry**, ptrdiff_t,
                    bool (*)(bnet::ConfigurationEntry*, bnet::ConfigurationEntry*));

// src: reasoned from SetFloat looking up a configuration entry by name.
bnet::ConfigurationEntry* bnet::Configuration::FindEntry(const char* name)
{
    if (needsSort) {
        ConfigurationEntry** last = entries.end();
        ConfigurationEntry** first = entries.begin();
        FUN_1425e8210(first, last, last - first, FUN_1425ea6e0);
        needsSort = false;
    }

    ConfigurationEntry** found = std::lower_bound(entries.begin(), entries.end(), name,
        [](ConfigurationEntry* entry, const char* key) {
            return FUN_14259b780(entry->GetName(), key) < 0;
        });
    return found != entries.end() && FUN_14259b780((*found)->GetName(), name) == 0
        ? *found : 0;
}
}   // namespace f4m_1425ea2a0

// @f4 0x1425ea400
namespace f4m_1425ea400 {
char FUN_1425ea400(void* self, char* out) { *out = 0; return 0; }
}   // namespace f4m_1425ea400

// @f4 0x1425ea410
namespace f4m_1425ea410 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	unsigned char u90;
};



unsigned int FUN_1425ea410(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace f4m_1425ea410

// @f4 0x1425ea420
namespace f4m_1425ea420 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* FUN_1425ea420(Obj* self) { return self->m_value; }
}   // namespace f4m_1425ea420

// @f4 0x1425ea430
namespace f4m_1425ea430 {
// Returns the fixed value 0x1b0; what the value means is not known yet.
int FUN_1425ea430()
{
    return 0x1b0;
}
}   // namespace f4m_1425ea430

// @f4 0x1425ea440
namespace f4m_1425ea440 {
// bnet::_impl::FixedPool<152,50>::GetElementSize  // src: reasoned
// Returns the fixed element size used by the pool.
int FUN_1425ea440()
{
    return 152;
}
}   // namespace f4m_1425ea440

// @f4 0x1425ea450
namespace f4m_1425ea450 {
float FUN_1425ea450(const void* context, unsigned char* value)
{
    *value = 0x0u;
    return 0.0f;
}
}   // namespace f4m_1425ea450

// @f4 0x1425ea460
namespace f4m_1425ea460 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	float f90;
};



float FUN_1425ea460(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->f90;
}
}   // namespace f4m_1425ea460

// @f4 0x1425ea470
namespace f4m_1425ea470 {
// An object with a 32-bit integer at +0x90 (the pack places the function in bnet's configuration entries;
// written here as a plain member of a stand-in).
struct IntAt90_1425ea470
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	int m_value;  // 90

	float FUN_1425ea470(bool* a_valid) const;
};

// Reports success and returns the integer as a float.
float IntAt90_1425ea470::FUN_1425ea470(bool* a_valid) const
{
	*a_valid = true;
	return (float)m_value;
}
}   // namespace f4m_1425ea470

// @f4 0x1425ea480
namespace f4m_1425ea480 {
// An object with a 64-bit integer at +0x90 (the pack places the function in bnet's configuration entries;
// written here as a plain member of a stand-in).
struct Int64At90_1425ea480
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	long long m_value;  // 90

	float FUN_1425ea480(bool* a_valid) const;
};

// Reports success and returns the integer as a float.
float Int64At90_1425ea480::FUN_1425ea480(bool* a_valid) const
{
	*a_valid = true;
	return (float)m_value;
}
}   // namespace f4m_1425ea480

// @f4 0x1425ea490
namespace f4m_1425ea490 {
extern "C" void* DAT_1466a3960;
extern "C" const wchar_t DAT_14304ba00[];
extern "C" const wchar_t DAT_14304ba50[];
extern "C" __declspec(dllimport) void __stdcall _wassert(const wchar_t*, const wchar_t*, unsigned int);

extern "C" void* FUN_1425ea490()
{
    void* result = DAT_1466a3960;
    if (result == nullptr) {
        _wassert(DAT_14304ba50, DAT_14304ba00, 0x24);
        result = DAT_1466a3960;
    }
    return result;
}
}   // namespace f4m_1425ea490

// @f4 0x1425ea4d0
namespace f4m_1425ea4d0 {
int FUN_1425ea4d0(void* self, char* out) { *out = 0; return 0; }
}   // namespace f4m_1425ea4d0

// @f4 0x1425ea4e0
namespace f4m_1425ea4e0 {
// Reasoned: the float at 0x90 as an integer; always reports success.
struct FUN_1425ea4e0_Object
{
    int32_t FUN_1425ea4e0(bool* ok) const;

    uint8_t unk00[0x90];
    float   value; // 0x90
};

int32_t FUN_1425ea4e0_Object::FUN_1425ea4e0(bool* ok) const
{
    *ok = true;
    return (int32_t)value;
}
}   // namespace f4m_1425ea4e0

// @f4 0x1425ea4f0
namespace f4m_1425ea4f0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	unsigned int u90;
};



unsigned int FUN_1425ea4f0(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace f4m_1425ea4f0

// @f4 0x1425ea500
namespace f4m_1425ea500 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	unsigned int u90;
};



unsigned int FUN_1425ea500(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace f4m_1425ea500

// @f4 0x1425ea510
namespace f4m_1425ea510 {
int FUN_1425ea510(void* self, char* out) { *out = 0; return 0; }
}   // namespace f4m_1425ea510

// @f4 0x1425ea520
namespace f4m_1425ea520 {
// An object with a float at +0x90 (the pack places the function in bnet::ConfigurationEntryFloat, virtual slot 8;
// written here as a plain member of a stand-in).
struct FloatAt90_1425ea520
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	float m_value;  // 90

	unsigned int FUN_1425ea520(bool* a_valid) const;
};

// Reports success and returns the float truncated to an unsigned integer.
unsigned int FloatAt90_1425ea520::FUN_1425ea520(bool* a_valid) const
{
	*a_valid = true;
	return (unsigned int)m_value;
}
}   // namespace f4m_1425ea520

// @f4 0x1425ea530
namespace f4m_1425ea530 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	int u90;
};



unsigned __int64 FUN_1425ea530(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace f4m_1425ea530

// @f4 0x1425ea540
namespace f4m_1425ea540 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
};



unsigned __int64 FUN_1425ea540(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace f4m_1425ea540

// @f4 0x1425ea550
namespace f4m_1425ea550 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_1425ea550(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1425ea550

// @f4 0x1425ea560
namespace f4m_1425ea560 {
void* FUN_1425ea560(void* value)
{
    return value;
}
}   // namespace f4m_1425ea560

// @f4 0x1425ea570
namespace f4m_1425ea570 {
// Returns its argument unchanged.
void* FUN_1425ea570(void* object)
{
    return object;
}
}   // namespace f4m_1425ea570

// @f4 0x1425ea580
namespace f4m_1425ea580 {
void* FUN_1425ea580(void* value)
{
    return value;
}
}   // namespace f4m_1425ea580

// @f4 0x1425ea590
namespace f4m_1425ea590 {
void* FUN_1425ea590(void* value)
{
    return value;
}
}   // namespace f4m_1425ea590

// @f4 0x1425ea5a0
namespace f4m_1425ea5a0 {
extern const char DAT_142c4bb83[]; // ""

// Reasoned: a name provider with no name: empties the buffer and returns "".
struct FUN_1425ea5a0_Provider
{
    const char* FUN_1425ea5a0(char* buffer) const;
};

const char* FUN_1425ea5a0_Provider::FUN_1425ea5a0(char* buffer) const
{
    buffer[0] = 0;
    return DAT_142c4bb83;
}
}   // namespace f4m_1425ea5a0

// @f4 0x1425ea5b0
namespace f4m_1425ea5b0 {
class ConfigurationEntryString;

// src: RTTI (slot 10 of bnet::ConfigurationEntryString's vtable); the function's name is not known. Reports that the
// entry has a value and returns its text: the heap block (+0x90) while one is in use, else the inline buffer at +0xB0.
const char* FUN_1425ea5b0(ConfigurationEntryString* object, bool* found)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    *found = true;
    const char* text = *reinterpret_cast<const char* const*>(bytes + 0x90);
    if (*reinterpret_cast<const char* const*>(bytes + 0xA0) == text) {
        return bytes + 0xB0;
    }
    return text;
}
}   // namespace f4m_1425ea5b0

// @f4 0x1425ea5d0
namespace f4m_1425ea5d0 {
// Advances a counter that wraps to 0 at 50; the first argument is not read.
void FUN_1425ea5d0(void* a_unused, int* a_counter)
{
	++*a_counter;
	*a_counter = (*a_counter >= 50) ? 0 : *a_counter;
}
}   // namespace f4m_1425ea5d0

// @f4 0x1425ea5e0
namespace f4m_1425ea5e0 {
// Advances a counter that wraps to 0 at 50; the first argument is not read.
void FUN_1425ea5e0(void* a_unused, int* a_counter)
{
	++*a_counter;
	*a_counter = (*a_counter >= 50) ? 0 : *a_counter;
}
}   // namespace f4m_1425ea5e0

// @f4 0x1425ea5f0
namespace f4m_1425ea5f0 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_1425e8f00 { public: _FUN_1425e8f00(); };
extern _FUN_1425e8f00* DAT_1466a3960;
void FUN_1425ea5f0() { DAT_1466a3960=new(DAT_1465a34b8(0xd520)) _FUN_1425e8f00; }
}   // namespace f4m_1425ea5f0

// @f4 0x1425ea640
namespace f4m_1425ea640 {
class _1425e9f60_Holder
{
public:
    void ReserveAndCopy(uint64_t count);

    uint64_t* begin;
    uint64_t* end;
    uint64_t unk10;
    uint64_t slots[0x29];
};

class Collector
{
public:
    void FUN_1425ea640(uint64_t value);

    uint8_t active;
    _1425e9f60_Holder holder;
};

void FUN_1425eb6d0(_1425e9f60_Holder* holder, uint64_t* value);

void Collector::FUN_1425ea640(uint64_t value)
{
    _1425e9f60_Holder* h = &holder;
    active = 1;
    if (h->begin == h->end) {
        uint64_t n = h->slots[0] + 1;
        if (n > 0x28)
            h->ReserveAndCopy(n);
        else {
            uint64_t* slot = &h->slots[n];
            if (slot)
                *slot = value;
            ++h->slots[0];
            return;
        }
    }
    FUN_1425eb6d0(h, &value);
    h->slots[0] = h->end - h->begin;
}
}   // namespace f4m_1425ea640

// @f4 0x1425ea6c0
namespace f4m_1425ea6c0 {
int FUN_14259b780(const void* first, const void* second);

// Answers whether the object's value (+0x80) orders before the other value (FUN_14259b780 is negative).
bool FUN_1425ea6c0(const char* object, const void* other)
{
    return FUN_14259b780(*reinterpret_cast<void* const*>(object + 0x80), other) < 0;
}
}   // namespace f4m_1425ea6c0

// @f4 0x1425ea6e0
namespace f4m_1425ea6e0 {
struct FUN_1425ea6e0_Key;
int32_t FUN_14259b780(FUN_1425ea6e0_Key* a, FUN_1425ea6e0_Key* b);

struct FUN_1425ea6e0_Item
{
    uint8_t            unk00[0x80];
    FUN_1425ea6e0_Key* key; // 0x80
};

// Reasoned: orders items by key (0x80).
bool FUN_1425ea6e0(const FUN_1425ea6e0_Item* a, const FUN_1425ea6e0_Item* b)
{
    return FUN_14259b780(a->key, b->key) < 0;
}
}   // namespace f4m_1425ea6e0

// @f4 0x1425ea740
namespace f4m_1425ea740 {
extern void FUN_1425e8d60(void*);
namespace bnet {
class EntryAllocator { public: virtual void* Allocate(); };
class IDynamicVariableDeleter { public: virtual ~IDynamicVariableDeleter(); EntryAllocator allocator; };
class __declspec(novtable) ConfigurationEntryStorage { public:  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; ConfigurationEntryStorage(){FUN_1425e8d60(this);} virtual ~ConfigurationEntryStorage(); };
class __declspec(novtable) ConfigurationEntry:public ConfigurationEntryStorage { public: const char* name; IDynamicVariableDeleter* deleter; ConfigurationEntry(const char* n,IDynamicVariableDeleter* d):name(n),deleter(d){} virtual ~ConfigurationEntry(){} };
class ConfigurationEntryBoolean:public ConfigurationEntry { public: bool value; ConfigurationEntryBoolean(const char* n,IDynamicVariableDeleter* d,bool v):ConfigurationEntry(n,d),value(v){} virtual ~ConfigurationEntryBoolean(){} };
}
bnet::ConfigurationEntryBoolean* FUN_1425ea740(bnet::IDynamicVariableDeleter* factory,const char* name,bool value) {
 return new(factory->allocator.Allocate()) bnet::ConfigurationEntryBoolean(name,factory,value);
}
}   // namespace f4m_1425ea740

// @f4 0x1425ea7c0
namespace f4m_1425ea7c0 {
namespace bnet {

class ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntryBase_FUN_1425e8d60();
    virtual ~ConfigurationEntryBase_FUN_1425e8d60();

    char pad08[0x78];
};

class ConfigurationEntry : public ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntry(void* name, void* owner) : name(name), owner(owner) {}
    virtual ~ConfigurationEntry();

    void* name;     // 0x80
    void* owner;    // 0x88
};

class ConfigurationEntryFloat : public ConfigurationEntry
{
public:
    ConfigurationEntryFloat(void* name, void* owner, float value) : ConfigurationEntry(name, owner), value(value) {}
    virtual ~ConfigurationEntryFloat();

    float value;      // 0x90
};

class EntryAllocator
{
public:
    virtual void* Allocate();
};

class ConfigurationEntryFactory_1425ea7c0
{
public:
    virtual ~ConfigurationEntryFactory_1425ea7c0();
    ConfigurationEntryFloat* FUN_1425ea7c0(void* name, float value);

    EntryAllocator allocator;       // 0x08
};

ConfigurationEntryFloat* ConfigurationEntryFactory_1425ea7c0::FUN_1425ea7c0(void* name, float value)
{
    return new (allocator.Allocate()) ConfigurationEntryFloat(name, this, value);
}

}
}   // namespace f4m_1425ea7c0

// @f4 0x1425ea850
namespace f4m_1425ea850 {
namespace bnet {

class ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntryBase_FUN_1425e8d60();
    virtual ~ConfigurationEntryBase_FUN_1425e8d60();

    char pad08[0x78];
};

class ConfigurationEntry : public ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntry(void* name, void* owner) : name(name), owner(owner) {}
    virtual ~ConfigurationEntry();

    void* name;     // 0x80
    void* owner;    // 0x88
};

class ConfigurationEntryInteger : public ConfigurationEntry
{
public:
    ConfigurationEntryInteger(void* name, void* owner, int value) : ConfigurationEntry(name, owner), value(value) {}
    virtual ~ConfigurationEntryInteger();

    int value;      // 0x90
};

class EntryAllocator
{
public:
    virtual void* Allocate();
};

class ConfigurationEntryFactory_1425ea850
{
public:
    virtual ~ConfigurationEntryFactory_1425ea850();
    ConfigurationEntryInteger* FUN_1425ea850(void* name, int value);

    EntryAllocator allocator;       // 0x08
};

ConfigurationEntryInteger* ConfigurationEntryFactory_1425ea850::FUN_1425ea850(void* name, int value)
{
    return new (allocator.Allocate()) ConfigurationEntryInteger(name, this, value);
}

}
}   // namespace f4m_1425ea850

// @f4 0x1425ea8d0
namespace f4m_1425ea8d0 {
extern void FUN_1425e8d60(void*);
namespace bnet {
class EntryAllocator { public: virtual void* Allocate(); };
class IDynamicVariableDeleter { public: virtual ~IDynamicVariableDeleter(); EntryAllocator allocator; };
class __declspec(novtable) ConfigurationEntryStorage { public:  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; ConfigurationEntryStorage(){FUN_1425e8d60(this);} virtual ~ConfigurationEntryStorage(); };
class __declspec(novtable) ConfigurationEntry:public ConfigurationEntryStorage { public: const char* name; IDynamicVariableDeleter* deleter; ConfigurationEntry(const char* n,IDynamicVariableDeleter* d):name(n),deleter(d){} virtual ~ConfigurationEntry(){} };
class ConfigurationEntryLong:public ConfigurationEntry { public: __int64 value; ConfigurationEntryLong(const char* n,IDynamicVariableDeleter* d,__int64 v):ConfigurationEntry(n,d),value(v){} virtual ~ConfigurationEntryLong(){} };
}
bnet::ConfigurationEntryLong* FUN_1425ea8d0(bnet::IDynamicVariableDeleter* factory,const char* name,__int64 value) {
 return new(factory->allocator.Allocate()) bnet::ConfigurationEntryLong(name,factory,value);
}
}   // namespace f4m_1425ea8d0

// @f4 0x1425ea950
namespace f4m_1425ea950 {
namespace bnet
{
class IDynamicVariableDeleter
{
};

struct ConfigurationEntryString
{
    ConfigurationEntryString(char* a, char const* b, IDynamicVariableDeleter* deleter);
};
}

struct Provider_1425ea950
{
    virtual void* allocate() { return nullptr; }
};

struct Pool_1425ea950
{
    uint64_t field0;
    Provider_1425ea950 provider; // allocation source at offset 8
};

// bnet::ConfigurationEntryPool<bnet::ConfigurationEntryString,char*>::New(char*, char*)  // src: PDB 1.10.155
bnet::ConfigurationEntryString* FUN_1425ea950(Pool_1425ea950* pool, char* a, char const* b)
{
    return new (pool->provider.allocate()) bnet::ConfigurationEntryString(a, b, (bnet::IDynamicVariableDeleter*)pool);
}
}   // namespace f4m_1425ea950

// @f4 0x1425ea9b0
namespace f4m_1425ea9b0 {
void FUN_1425ddfd0(void* lock);
void FUN_1425ddfe0(void* lock);

struct LockHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t lock;
};

struct LockGuard {
    LockHolder* holder;

    explicit LockGuard(LockHolder* h) : holder(h) {
        if (holder) {
            FUN_1425ddfd0(&holder->lock);
        }
    }

    ~LockGuard() {
        if (holder) {
            FUN_1425ddfe0(&holder->lock);
        }
    }
};

struct EventSender;

struct EventListener {
    virtual void v0();
    virtual void OnEvent(EventSender* sender);
};

struct EventSender {
    uint64_t unk00;
    EventListener** data;
    EventListener** inlineSentinel;
    uint64_t unk18;
    size_t count;
    EventListener* inlineBuf[10];
    LockHolder* lockHolder;

    EventListener** begin() {
        return (data != inlineSentinel) ? data : inlineBuf;
    }

    EventListener** end() {
        return (data != inlineSentinel) ? &data[count] : &inlineBuf[count];
    }

    void FUN_1425ea9b0();
};

// src: reasoned
void EventSender::FUN_1425ea9b0() {
    LockGuard guard(lockHolder);

    EventListener** it = begin();
    EventListener** endIt = end();
    for (; it != endIt; ++it) {
        (*it)->OnEvent(this);
    }
}
}   // namespace f4m_1425ea9b0

// @f4 0x1425eaa60
namespace f4m_1425eaa60 {
extern "C" void FUN_1425ddfd0(void* self);
extern "C" void FUN_1425ddfe0(void* self);

struct Cls_1425eaa60 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
};

extern "C" void FUN_1425eaa60(Cls_1425eaa60* self)
{
    void* p = self->ptr10;
    if (p != nullptr) {
        FUN_1425ddfd0(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    self->ptr08 = nullptr;
    if (p != nullptr) {
        FUN_1425ddfe0(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
}
}   // namespace f4m_1425eaa60

// @f4 0x1425eaac0
namespace f4m_1425eaac0 {
// Always false (a trivial override).
bool FUN_1425eaac0()
{
    return false;
}
}   // namespace f4m_1425eaac0

// @f4 0x1425eaad0
namespace f4m_1425eaad0 {
// Always false (a trivial override).
bool FUN_1425eaad0()
{
    return false;
}
}   // namespace f4m_1425eaad0

// @f4 0x1425eaae0
namespace f4m_1425eaae0 {
// Always false (a trivial override).
bool FUN_1425eaae0()
{
    return false;
}
}   // namespace f4m_1425eaae0

// @f4 0x1425eaaf0
namespace f4m_1425eaaf0 {
// Always false (a trivial override).
bool FUN_1425eaaf0()
{
    return false;
}
}   // namespace f4m_1425eaaf0

// @f4 0x1425eab00
namespace f4m_1425eab00 {
// Always false (a trivial override).
bool FUN_1425eab00()
{
    return false;
}
}   // namespace f4m_1425eab00

// @f4 0x1425eab10
namespace f4m_1425eab10 {
extern "C" {
    void FUN_1425ea9b0(void* param);
}

struct FUN_1425eab10_Param {
    uint8_t unk00[0x90];
    uint8_t flag;
    uint8_t unk91[0x1F];
};

bool FUN_1425eab10(FUN_1425eab10_Param* self, uint8_t param_dl)
{
    self->flag = param_dl;
    FUN_1425ea9b0(self);
    return true;
}
}   // namespace f4m_1425eab10

// @f4 0x1425eab30
namespace f4m_1425eab30 {
struct UnkStruct_1425eab30 {
    uint8_t unk00[0x90];
    float unk90;
};

extern "C" {
    void FUN_1425ea9b0(UnkStruct_1425eab30* self);
}

bool FUN_1425eab30(UnkStruct_1425eab30* self, int32_t param_edx)
{
    self->unk90 = (float)param_edx;
    FUN_1425ea9b0(self);
    return true;
}
}   // namespace f4m_1425eab30

// @f4 0x1425eab50
namespace f4m_1425eab50 {
struct UnkStruct_1425eab50 {
    uint8_t unk00[0x90];
    float unk90;
};

extern "C" {
    void FUN_1425ea9b0(UnkStruct_1425eab50* self);
}

bool FUN_1425eab50(UnkStruct_1425eab50* self, float param_xmm1)
{
    self->unk90 = param_xmm1;
    FUN_1425ea9b0(self);
    return true;
}
}   // namespace f4m_1425eab50

// @f4 0x1425eab70
namespace f4m_1425eab70 {
struct Object;

struct Object
{
	char pad00[0x90];
	float f90;
};

void FUN_1425ea9b0(float);

unsigned char FUN_1425eab70(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->f90 = (float)((__int64)auiArg1);
	FUN_1425ea9b0((float)((__int64)auiArg1));
	return 1;
}
}   // namespace f4m_1425eab70

// @f4 0x1425eab90
namespace f4m_1425eab90 {
extern "C" void FUN_1425ea9b0(void* self);

extern "C" bool FUN_1425eab90(void* self, uint32_t value)
{
    ((uint32_t*)((uint8_t*)self + 0x90))[0] = value;
    FUN_1425ea9b0(self);
    return true;
}
}   // namespace f4m_1425eab90

// @f4 0x1425eabb0
namespace f4m_1425eabb0 {
extern "C" {
    void FUN_1425ea9b0(void* param_rcx);
}

struct FUN_1425eabb0_Struct {
    uint8_t unk00[0x90];
    int32_t val;
    uint8_t unk94[0x1c];
};

uint8_t FUN_1425eabb0(FUN_1425eabb0_Struct* self, float param_xmm1)
{
    int32_t val = (int32_t)param_xmm1;
    self->val = val;

    FUN_1425ea9b0(self);

    return 1;
}
}   // namespace f4m_1425eabb0

// @f4 0x1425eabd0
namespace f4m_1425eabd0 {
extern "C" void FUN_1425ea9b0(void* self);

extern "C" bool FUN_1425eabd0(void* self, uint32_t value)
{
    ((uint32_t*)((uint8_t*)self + 0x90))[0] = value;
    FUN_1425ea9b0(self);
    return true;
}
}   // namespace f4m_1425eabd0

// @f4 0x1425eabf0
namespace f4m_1425eabf0 {
// Reasoned: stores a value (widened to 64 bits) and refreshes.
struct FUN_1425eabf0_Object
{
    void FUN_1425ea9b0(); // refreshes
    bool FUN_1425eabf0(int32_t value);

    uint8_t unk00[0x90];
    int64_t value; // 0x90
};

bool FUN_1425eabf0_Object::FUN_1425eabf0(int32_t v)
{
    value = v;
    FUN_1425ea9b0();
    return true;
}
}   // namespace f4m_1425eabf0

// @f4 0x1425eac10
namespace f4m_1425eac10 {
extern "C" {
    void FUN_1425ea9b0(void* param);
}

struct FUN_1425eac10_Struct {
    uint8_t unk00[0x90];
    int64_t val;
    uint8_t unk98[0x18];
};

uint8_t FUN_1425eac10(FUN_1425eac10_Struct* self, float param_xmm1)
{
    int64_t val = (int64_t)param_xmm1;
    self->val = val;

    FUN_1425ea9b0(self);

    return 1;
}
}   // namespace f4m_1425eac10

// @f4 0x1425eac30
namespace f4m_1425eac30 {
// bnet::_impl::OneToManyObservable<bnet::ConfigurationEntry>::NotifyObservers // src: PDB 1.10.155
void FUN_1425ea9b0(void* self);

// bnet::ConfigurationEntryLong // src: PDB 1.10.155
struct ConfigurationEntryLong
{
    char pad0[0x90];
    __int64 value;
};

// bnet::ConfigurationEntryLong::SetValue(__int64) // src: PDB 1.10.155
bool FUN_1425eac30(ConfigurationEntryLong* self, __int64 value)
{
    self->value = value;
    FUN_1425ea9b0(self);
    return true;
}
}   // namespace f4m_1425eac30

// @f4 0x1425eac50
namespace f4m_1425eac50 {
struct Cursor_1425eac50;
void FUN_1425e9d50(Cursor_1425eac50* cursor);

// A read cursor over a buffer.
struct Cursor_1425eac50
{
    void Rewind()
    {
        unk18 = NULL;
        unk20 = false;
        range.Reset();
        FUN_1425e9d50(this);
    }

    // The buffer and the read position in it.
    struct Range
    {
        void Reset() { current = begin; }
        void* begin;   // 0x00
        void* current; // 0x08
    } range;
    void* unk10;
    void* unk18;   // 0x18
    bool  unk20;   // 0x20
};

struct Object_1425eac50;
void FUN_1425ea9b0(Object_1425eac50* object);

struct Object_1425eac50
{
    bool FUN_1425eac50();

    uint8_t          unk00[0x90];
    Cursor_1425eac50 cursor; // 0x90
};

bool Object_1425eac50::FUN_1425eac50()
{
    cursor.Rewind();
    FUN_1425ea9b0(this);
    return true;
}
}   // namespace f4m_1425eac50

// @f4 0x1425eac90
namespace f4m_1425eac90 {
#undef NDEBUG

namespace bnet
{
class IDynamicVariableDeleter
{
public:
    virtual void Delete(void* apVariable);
};

class ConfigurationEntry
{
public:
    virtual ~ConfigurationEntry();
    virtual bool SetValue(const char* apValue);
};

class ConfigurationEntryString : public ConfigurationEntry
{
public:
    ConfigurationEntryString(char* apName, const char* apValue, IDynamicVariableDeleter* apDeleter);
};

class ConfigurationEntryAllocator
{
public:
    virtual void* Allocate();
    virtual void Free(void* apEntry);
};

template <class T, class V>
class ConfigurationEntryPool : public IDynamicVariableDeleter
{
public:
    T* Create(const char* apName, V aValue)
    {
        return new (kAllocator.Allocate()) T(const_cast<char*>(apName), aValue, this);
    }

    ConfigurationEntryAllocator kAllocator;
};

class Configuration
{
public:
    ConfigurationEntry* FindEntry(const char* apName);
    void FUN_1425ea640(ConfigurationEntry* apEntry);
    void SetVariable(const char* apName, const char* apValue);

    char cUnk0000[0x7f08];
    ConfigurationEntryPool<ConfigurationEntryString, const char*> kStringPool;
};

// src: PDB symbol ?SetVariable@Configuration@bnet@@QEAAXPEBD0@Z; assert string "src\configuration\Configuration.cpp"
void Configuration::SetVariable(const char* apName, const char* apValue)
{
    ConfigurationEntry* pEntry = FindEntry(apName);
    if (pEntry)
    {
        bool success = pEntry->SetValue(apValue);
#line 86 "src\\configuration\\Configuration.cpp"
        assert(success && "type conversion not supported!");
    }
    else
    {
        FUN_1425ea640(kStringPool.Create(apName, apValue));
    }
}
}
}   // namespace f4m_1425eac90

// @f4 0x1425ead40
namespace f4m_1425ead40 {
extern const wchar_t DAT_14304bb40[];
extern const wchar_t DAT_14304ba00[];

class ValueSlot {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool SetValue(uint32_t value);
};

struct SlotKey;
struct NewSlot;

struct SlotFactory {
    NewSlot* FUN_1425ea850(const SlotKey* key, uint32_t value);
};

struct SlotRegistry {
    void FUN_1425ead40(const SlotKey* key, uint32_t value);
    ValueSlot* FUN_1425ea2a0(const SlotKey* key);
    void FUN_1425ea640(NewSlot* slot);

    uint8_t unk00[0x168];
    SlotFactory factory;
};

// Sets the slot for key to value, creating the slot when it does not exist.
void SlotRegistry::FUN_1425ead40(const SlotKey* key, uint32_t value) {
    ValueSlot* slot = FUN_1425ea2a0(key);
    if (slot) {
        if (!slot->SetValue(value)) {
            _wassert(DAT_14304bb40, DAT_14304ba00, 0x2c);
        }
    } else {
        FUN_1425ea640(factory.FUN_1425ea850(key, value));
    }
}
}   // namespace f4m_1425ead40

// @f4 0x1425eadd0
namespace f4m_1425eadd0 {
namespace bnet
{
    // src: RTTI (class bnet::ConfigurationEntry)
    class ConfigurationEntry
    {
    public:
        virtual ~ConfigurationEntry();
        virtual int GetType() const;                 // reasoned: slot 1
        virtual bool SetValue(float value);          // slot 2 (ConfigurationEntryFloat stores the value and returns true)
    };

    // src: RTTI (class bnet::ConfigurationEntryFloat)
    class ConfigurationEntryFloat : public ConfigurationEntry
    {
    };

    // src: RTTI (class bnet::ConfigurationEntryPool<ConfigurationEntryFloat, float>)
    template <class Entry, class Value>
    class ConfigurationEntryPool
    {
    public:
        // Takes an entry from the pool and builds it with the name and value.
        Entry* FUN_1425ea7c0(char* name, Value value);
    };

    // The configuration: a table of named entries (src\configuration\Configuration.cpp, string in the exe).
    class Configuration
    {
    public:
        // Looks an entry up by name.
        ConfigurationEntry* FUN_1425ea2a0(char* name);
        // Appends an entry to the table.
        void FUN_1425ea640(ConfigurationEntry* entry);

        void SetFloat(char* name, float value);

        char pad0[0x4038];
        ConfigurationEntryPool<ConfigurationEntryFloat, float> FloatPool;   // 0x4038
    };

    // src: reasoned (sets a float entry, creating it from the float pool when missing; assert text in the exe)
    void Configuration::SetFloat(char* name, float value)
    {
        ConfigurationEntry* entry = FUN_1425ea2a0(name);
        if (entry)
        {
            bool success = entry->SetValue(value);
            // The original source position of this check (src\configuration\Configuration.cpp, line 64; strings in the exe).
#line 64 "src\\configuration\\Configuration.cpp"
            assert(success && "type conversion not supported!");
        }
        else
        {
            FUN_1425ea640(FloatPool.FUN_1425ea7c0(name, value));
        }
    }
}
}   // namespace f4m_1425eadd0

// @f4 0x1425eae60
namespace f4m_1425eae60 {
extern "C" void* FUN_1425ea2a0(void* self);
extern "C" void* FUN_1425ea8d0(void* self, void* a, void* b);
extern "C" void FUN_1425ea640(void* self, void* a);
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* expr, const wchar_t* file, unsigned line);
extern "C" const wchar_t DAT_14304bb40;
extern "C" const wchar_t DAT_14304ba00;

struct Cls_1425eae60 {
    uint8_t unk00[0x20d0];
};

extern "C" void FUN_1425eae60(Cls_1425eae60* self, void* a, void* b)
{
    void* obj = FUN_1425ea2a0(self);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        bool r = reinterpret_cast<bool(*)(void*, void*)>(vtbl[3])(obj, b);
        if (!r) {
            _wassert(&DAT_14304bb40, &DAT_14304ba00, 0x36);
        }
        return;
    }
    void* r = FUN_1425ea8d0(reinterpret_cast<uint8_t*>(self) + 0x20d0, a, b);
    FUN_1425ea640(self, r);
}
}   // namespace f4m_1425eae60

// @f4 0x1425eaef0
namespace f4m_1425eaef0 {
extern "C" void* FUN_1425ea2a0(void* self);
extern "C" void* FUN_1425ea740(void* self, void* a, uint8_t b);
extern "C" void FUN_1425ea640(void* self, void* a);
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* msg, const wchar_t* file, unsigned line);
extern "C" const wchar_t DAT_14304bb40;
extern "C" const wchar_t DAT_14304ba00;
extern "C" void* DAT_142c17b18;

struct Cls_1425eaef0 {
    uint8_t unk00[0x5fa0];
    uint8_t unk5fa0[0x10];
};

extern "C" void FUN_1425eaef0(Cls_1425eaef0* self, void* a, uint8_t b)
{
    void* obj = FUN_1425ea2a0(self);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        bool r = reinterpret_cast<bool(*)(void*, uint8_t)>(vtbl[5])(obj, b);
        if (!r) {
            _wassert(&DAT_14304bb40, &DAT_14304ba00, 0x4b);
        }
        return;
    }
    void* v = FUN_1425ea740(&self->unk5fa0, a, b);
    FUN_1425ea640(self, v);
}
}   // namespace f4m_1425eaef0

// @f4 0x1425eafb0
namespace f4m_1425eafb0 {
struct ConfigurationEntry;
struct Configuration;

void FUN_1425e95c0(Configuration* self);
extern void (*DAT_1465a34c0)(void*);
extern Configuration* DAT_1466a3960;

// src: reasoned - per-entry callback interface reached through ConfigurationEntry::m_callback.
struct EntryCallback
{
    virtual void OnTerminate(ConfigurationEntry* entry);
};

// src: PDB 1.10.155 bnet::ConfigurationEntry
struct ConfigurationEntry
{
    char m_unknown[0x88];       // +0x00
    EntryCallback* m_callback;  // +0x88
};

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::ConfigurationEntry *, 40, 1, bnet::_impl::StdAllocator<bnet::ConfigurationEntry *>>
struct ConfigurationEntries
{
    ConfigurationEntry** m_first;       // +0x00 first element of the Dynamic block
    ConfigurationEntry** m_last;        // +0x08 one past the last live element of the Dynamic block
    ConfigurationEntry** m_capacityEnd; // +0x10 end of the Dynamic block
    unsigned __int64 m_count;           // +0x18 number of live entries
    ConfigurationEntry* m_fixed[40];    // +0x20 inline storage, used while no Dynamic block exists

    ConfigurationEntry** begin()
    {
        if (m_first == m_last)
            return m_fixed;
        return m_first;
    }

    ConfigurationEntry** end()
    {
        if (m_first != m_last)
            return m_first + m_count;
        return m_fixed + m_count;
    }
};

// src: PDB 1.10.155 bnet::Configuration
struct Configuration
{
    void** m_vtable;                 // +0x00
    ConfigurationEntries m_entries;  // +0x08

    void Terminate();
};

// src: PDB 1.10.155 bnet::Configuration::Terminate(void)
void Configuration::Terminate()
{
    ConfigurationEntry** it = DAT_1466a3960->m_entries.begin();
    ConfigurationEntry** last = DAT_1466a3960->m_entries.end();

    for (; it != last; ++it)
    {
        ConfigurationEntry* entry = *it;
        entry->m_callback->OnTerminate(entry);
    }

    Configuration* configuration = DAT_1466a3960;
    if (configuration)
    {
        FUN_1425e95c0(configuration);
        DAT_1465a34c0(configuration);
    }
}
}   // namespace f4m_1425eafb0
