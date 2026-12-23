// src/f4staging/f4blk_1425f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1425f02f0
namespace f4m_1425f02f0 {
struct Triplet_1425f02f0 {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

Triplet_1425f02f0* FUN_1425f02f0(Triplet_1425f02f0* result, uint64_t first, uint64_t second, uint64_t third)
{
    result->first = first;
    result->second = second;
    result->third = third;

    if (third > second)
        _invalid_parameter_noinfo_noreturn();

    return result;
}
}   // namespace f4m_1425f02f0

// @f4 0x1425f03e0
namespace f4m_1425f03e0 {
struct Elem
{
    uint8_t pad[0x118];
};

struct _Range_checked_iterator_tag
{
};

struct CIter
{
    Elem* _Myarray;
    uint64_t _Mysize;
    uint64_t _Myindex;
};

extern "C" Elem* FUN_1425ef2e0(Elem* first, Elem* last, Elem* dest, _Range_checked_iterator_tag tag);

static inline Elem* _Unchecked(CIter it)
{
    return it._Myarray + it._Myindex;
}

static inline CIter& _Rechecked(CIter& it, Elem* ptr)
{
    it._Myindex = (uint64_t)(ptr - it._Myarray);
    return it;
}

CIter FUN_1425f03e0(Elem* first, Elem* last, CIter dest)
{
    _Range_checked_iterator_tag tag;
    return _Rechecked(dest, FUN_1425ef2e0(first, last, _Unchecked(dest), tag));
}
}   // namespace f4m_1425f03e0

// @f4 0x1425f0590
namespace f4m_1425f0590 {
class Base_FUN_142643d80
{
public:
    Base_FUN_142643d80(const Base_FUN_142643d80& other);
    ~Base_FUN_142643d80();
    char pad[0xd028];
};

struct Header_1425f0590 : Base_FUN_142643d80
{
    uint32_t a;         // 0xd028
    uint32_t b;         // 0xd02c
    uint64_t c;         // 0xd030
    uint64_t d;         // 0xd038
    uint64_t e;         // 0xd040
};

class Object_1425f0590 : public Header_1425f0590
{
public:
    Object_1425f0590(void* owner, const Object_1425f0590& other);

    void* owner;        // 0xd048
    void* handle;       // 0xd050
};

void* FUN_1425f5270(Object_1425f0590* self, void* owner);

Object_1425f0590::Object_1425f0590(void* o, const Object_1425f0590& other)
    : Header_1425f0590(other), owner(o)
{
    handle = FUN_1425f5270(this, o);
}
}   // namespace f4m_1425f0590

// @f4 0x1425f0630
namespace f4m_1425f0630 {
extern void* FUN_1425f5320(void*,void*);
extern "C" void FUN_1425f1a20(void*,const void*);
struct MemberStore {  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; ~MemberStore(); };
struct EntryBase { unsigned __int64 field00,field08; MemberStore member; unsigned __int64 field80;
    EntryBase(const EntryBase& other) : field00(other.field00), field08(other.field08)
    {
        FUN_1425f1a20(&member, &other.member);
        field80 = other.field80;
    }
    ~EntryBase();
};
class FUN_1425f0630 : public EntryBase { public: void* owner; void* field90;
    FUN_1425f0630(void* owner, const FUN_1425f0630& other);
};
FUN_1425f0630::FUN_1425f0630(void* sourceOwner, const FUN_1425f0630& other) : EntryBase(other), owner(sourceOwner)
{
    field90 = FUN_1425f5320(this, sourceOwner);
}
}   // namespace f4m_1425f0630

// @f4 0x1425f08a0
namespace f4m_1425f08a0 {
// src: RTTI ConfigurationVariable<int> (vtable ??_7?$ConfigurationVariable@H@bnet@@6B@) and the assert text of ConfigurationVariable.h

// Stand-in declarations for the types this function needs; include/ does not define them yet.

extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* apMessage, const wchar_t* apFile, unsigned auiLine);

namespace bnet
{
// The shared count an entry hands to the observers that watch it.
struct SharedCount
{
    void* pVtbl;
    long iCount;   // 0x08
};

class ConfigurationEntry;

namespace _impl
{
template <class Subject>
class OneToManyObserver
{
public:
    explicit OneToManyObserver(Subject* apSubject);
    virtual ~OneToManyObserver();

    Subject* pSubject;       // 0x08
    SharedCount* pCount;     // 0x10
};
}

class ConfigurationEntry
{
public:
    virtual ~ConfigurationEntry();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual int GetIntValue(bool& arSuccess);   // 0x38

    unsigned char pad08[0x70];
    SharedCount* pCount;     // 0x78
};

void FUN_1425f3400(ConfigurationEntry* apEntry, _impl::OneToManyObserver<ConfigurationEntry>* apObserver);

class Configuration
{
public:
    static Configuration* FUN_1425ea490();
    ConfigurationEntry* FindEntry(const char* apName);
    ConfigurationEntry* GetEntry(const char* apName, int aiDefault, _impl::OneToManyObserver<ConfigurationEntry>* apObserver);

    unsigned char pad00[0x168];
    unsigned char kEntries;  // 0x168
};

ConfigurationEntry* FUN_1425ea850(void* apEntries, const char* apName, int aiDefault);
void FUN_1425ea640(Configuration* apConfiguration, ConfigurationEntry* apEntry);

// The entry of a name; made with the default value when the configuration has none.
inline ConfigurationEntry* Configuration::GetEntry(const char* apName, int aiDefault, _impl::OneToManyObserver<ConfigurationEntry>* apObserver)
{
    ConfigurationEntry* pEntry = FindEntry(apName);
    if (!pEntry)
    {
        pEntry = FUN_1425ea850(&kEntries, apName, aiDefault);
        FUN_1425f3400(pEntry, apObserver);
        FUN_1425ea640(this, pEntry);
    }
    return pEntry;
}

namespace _impl
{
template <class Subject>
inline OneToManyObserver<Subject>::OneToManyObserver(Subject* apSubject) : pSubject(apSubject), pCount(apSubject->pCount)
{
    FUN_1425f3400(pSubject, this);
    _InterlockedExchangeAdd(&pCount->iCount, 1);
}
}

template <class T>
class ConfigurationVariable : public _impl::OneToManyObserver<ConfigurationEntry>
{
public:
    ConfigurationVariable(const char* apName, T aDefault);
    virtual ~ConfigurationVariable();

    const char* pName;   // 0x18
    T value;             // 0x20
};

template <>
ConfigurationVariable<int>::ConfigurationVariable(const char* apName, int aDefault)
    : _impl::OneToManyObserver<ConfigurationEntry>(Configuration::FUN_1425ea490()->GetEntry(apName, aDefault, this)), pName(apName)
{
    bool success;
    value = Configuration::FUN_1425ea490()->GetEntry(apName, aDefault, this)->GetIntValue(success);
    if (!(success && "type conversion not supported"))
        _wassert(L"success && \"type conversion not supported\"",
                 L"c:\\projects\\tools\\bethesdanet\\current\\bnet-sdk-cpp\\src\\network\\../configuration/ConfigurationVariable.h", 26);
}
}
}   // namespace f4m_1425f08a0

// @f4 0x1425f09e0
namespace f4m_1425f09e0 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
};

void FUN_14257a330(Object* object, uint8_t* data, uint64_t value);

Object* FUN_1425f09e0(Object* object, Object* source)
{
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_14257a330(object, &source->unknown010, source->unknown008);
    return object;
}
}   // namespace f4m_1425f09e0

// @f4 0x1425f0a10
namespace f4m_1425f0a10 {
struct FUN_1425f0a10;
void FUN_1425f35b0(FUN_1425f0a10* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_1425f0a10
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_1425f0a10();
};

FUN_1425f0a10::FUN_1425f0a10() :
	bFlag(false)
{
	FUN_1425f35b0(this);
}
}   // namespace f4m_1425f0a10

// @f4 0x1425f0a40
namespace f4m_1425f0a40 {
struct FUN_1425f0a40;
void FUN_1425f3620(FUN_1425f0a40* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_1425f0a40
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_1425f0a40();
};

FUN_1425f0a40::FUN_1425f0a40() :
	bFlag(false)
{
	FUN_1425f3620(this);
}
}   // namespace f4m_1425f0a40

// @f4 0x1425f0a70
namespace f4m_1425f0a70 {
void FUN_14257a330(void*, void*, void*);

void* FUN_1425f0a70(void* apArg1, void* apArg2)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    *(uint8_t*)((uint8_t*)apArg1 + 0x10) = 0;
    void* r8 = *(void**)((uint8_t*)apArg2 + 8);
    void* rdx = (uint8_t*)apArg2 + 0x10;
    FUN_14257a330(apArg1, rdx, r8);
    return apArg1;
}
}   // namespace f4m_1425f0a70

// @f4 0x1425f0aa0
namespace f4m_1425f0aa0 {
struct FUN_1425f0aa0;
void FUN_1425f35b0(FUN_1425f0aa0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_1425f0aa0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_1425f0aa0();
};

FUN_1425f0aa0::FUN_1425f0aa0() :
	bFlag(false)
{
	FUN_1425f35b0(this);
}
}   // namespace f4m_1425f0aa0

// @f4 0x1425f0ad0
namespace f4m_1425f0ad0 {
struct FUN_1425f0ad0;
void FUN_1425f3620(FUN_1425f0ad0* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_1425f0ad0
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_1425f0ad0();
};

FUN_1425f0ad0::FUN_1425f0ad0() :
	bFlag(false)
{
	FUN_1425f3620(this);
}
}   // namespace f4m_1425f0ad0

// @f4 0x1425f0b00
namespace f4m_1425f0b00 {
// src: PC_PDB_2019 0x1425f0b00
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1425f0b00 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1425f0b00(void* apFirst, void* apLast);
};

void FUN_1425f2680(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1425f0b00::FixedVectorImpl_1425f0b00(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_1425f2680(this, apFirst, apLast);
}
}   // namespace f4m_1425f0b00

// @f4 0x1425f0b80
namespace f4m_1425f0b80 {
// src: PC_PDB_2019 0x1425f0b80
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_1425f0b80 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_1425f0b80(void* apFirst, void* apLast);
};

void FUN_1425f2700(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1425f0b80::FixedVectorImpl_1425f0b80(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_1425f2700(this, apFirst, apLast);
}
}   // namespace f4m_1425f0b80

// @f4 0x1425f0c10
namespace f4m_1425f0c10 {
struct ObserverCounter
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct ConfigurationEntry
{
    uint8_t unk00[0x78];
    ObserverCounter* counter;
};

struct OneToManyObserver
{
    const void* const* vtable;
    ConfigurationEntry* source;
    ObserverCounter* counter;
};

extern const void* const DAT_14304cae0[];

void FUN_1425f3400(ConfigurationEntry* source, OneToManyObserver* observer);

OneToManyObserver* FUN_1425f0c10(OneToManyObserver* self, ConfigurationEntry* source)
{
    self->source = source;
    self->vtable = DAT_14304cae0;
    self->counter = source->counter;

    FUN_1425f3400(source, self);
    _InterlockedExchangeAdd(&self->counter->refCount, 1);
    return self;
}
}   // namespace f4m_1425f0c10

// @f4 0x1425f0ce0
namespace f4m_1425f0ce0 {
// Constructs count elements of the given size in place, destroying the built ones if a constructor throws.
void FUN_142937244(void* apArray, size_t auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));

// Constructor and destructor of one 64-byte job slot.
void FUN_1425f1af0(void* apSlot);
void FUN_1425f2650(void* apSlot);

// Vtable of bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>.
extern const void* DAT_14304cb88[];

struct JobSlot {
    uint64_t unk00[8];
};

struct JobQueueBase {
    const void* const* vtable;

    JobQueueBase() {}
    ~JobQueueBase();
};

namespace FUN_1425f0ce0 {

struct JobQueue : JobQueueBase {
    uint32_t uiCount;
    JobSlot Slots[2];

    JobQueue();
};

// Thread-safe job queue constructor: empty, with both slots constructed.
JobQueue::JobQueue()
{
    vtable = DAT_14304cb88;
    uiCount = 0;
    FUN_142937244(Slots, sizeof(JobSlot), 2, FUN_1425f1af0, FUN_1425f2650);
}

}
}   // namespace f4m_1425f0ce0

// @f4 0x1425f0d40
namespace f4m_1425f0d40 {
// Constructs count elements of the given size in place, destroying the built ones if a constructor throws.
void FUN_142937244(void* apArray, size_t auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));

// Constructor and destructor of one 64-byte job slot.
void FUN_1425f1b20(void* apSlot);
void FUN_1425afd50(void* apSlot);

// Vtable of bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>.
extern const void* DAT_14304cbc0[];

struct JobSlot {
    uint64_t unk00[8];
};

struct JobQueueBase {
    const void* const* vtable;

    JobQueueBase() {}
    ~JobQueueBase();
};

namespace FUN_1425f0d40 {

struct JobQueue : JobQueueBase {
    uint32_t uiCount;
    JobSlot Slots[2];

    JobQueue();
};

// Thread-safe job queue constructor: empty, with both slots constructed.
JobQueue::JobQueue()
{
    vtable = DAT_14304cbc0;
    uiCount = 0;
    FUN_142937244(Slots, sizeof(JobSlot), 2, FUN_1425f1b20, FUN_1425afd50);
}

}
}   // namespace f4m_1425f0d40

// @f4 0x1425f0da0
namespace f4m_1425f0da0 {
extern "C" {
    void FUN_1425ddfd0(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* FUN_1425f0da0(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        FUN_1425ddfd0(value);
    }
    return self;
}
}   // namespace f4m_1425f0da0
