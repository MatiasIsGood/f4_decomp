// src/f4staging/f4blk_1406a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <atomic>

// @f4 0x1406ab000
namespace f4m_1406ab000 {
extern unsigned char DAT_142cee638[];
extern unsigned char DAT_142cee6a8[];

struct BGSNamedPackageData
{
    void* unknown000;
    void* unknown008;
    uint64_t unknown010;
};

void FUN_141b41ca0(uint64_t* field);

BGSNamedPackageData* FUN_1406ab000(BGSNamedPackageData* object)
{
    object->unknown000 = DAT_142cee638;
    object->unknown008 = DAT_142cee6a8;
    object->unknown010 = 1;
    if (&object->unknown010)
        FUN_141b41ca0(&object->unknown010);
    return object;
}
}   // namespace f4m_1406ab000

// @f4 0x1406ab040
namespace f4m_1406ab040 {
uint64_t FUN_141b41ca0(uint64_t);

extern unsigned char DAT_142cee258[];

uint64_t FUN_1406ab040(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        return arg1;
    }
    FUN_141b41ca0((arg1 + 8));
    return arg1;
}
}   // namespace f4m_1406ab040

// @f4 0x1406ab070
namespace f4m_1406ab070 {
extern unsigned char DAT_142cee8d8[];
extern unsigned char DAT_142cee908[];

struct BGSNamedPackageData
{
    void* unknown000;
    void* unknown008;
    uint64_t unknown010;
};

void FUN_141b41ca0(uint64_t* field);

BGSNamedPackageData* FUN_1406ab070(BGSNamedPackageData* object)
{
    object->unknown000 = DAT_142cee8d8;
    object->unknown008 = DAT_142cee908;
    object->unknown010 = 1;
    if (&object->unknown010)
        FUN_141b41ca0(&object->unknown010);
    return object;
}
}   // namespace f4m_1406ab070

// @f4 0x1406ab110
namespace f4m_1406ab110 {
// src: RTTI - constructor of BGSPackageDataBasicTemplate<IPackageData, int,
// kPackageDataIntTypeName, iPackageDataIntDefault>.  The named base installs
// its vtable and reference first, then the derived template installs its own
// vtable and zero-initializes the integer value.

extern "C" char  DAT_142cee258[];   // vtable: BGSNamedPackageData<IPackageData>
extern "C" char  DAT_142cee4b8[];   // vtable: BGSPackageDataBasicTemplate<...>
extern "C" void  FUN_141b41ca0(void* reference);

struct IntPackageData
{
    void*    vtable;     // 0x00
    uint64_t reference;  // 0x08 - bound by the shared reference initializer
    uint32_t value;      // 0x10 - the package's integer value
};

// src: reasoned name from the RTTI vtable the function installs.
IntPackageData* ConstructIntPackageData(IntPackageData* self)
{
    self->vtable = DAT_142cee258;
    self->reference = 1;
    uint64_t* reference = &self->reference;
    if (reference)
        FUN_141b41ca0(reference);
    self->value = 0;
    self->vtable = DAT_142cee4b8;
    return self;
}
}   // namespace f4m_1406ab110

// @f4 0x1406ab150
namespace f4m_1406ab150 {
uint64_t FUN_141b41ca0(uint64_t);

extern unsigned char DAT_142cee258[];
extern unsigned char DAT_142cee338[];

uint64_t FUN_1406ab150(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee338);
        return arg1;
    }
    FUN_141b41ca0((arg1 + 8));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee338);
    return arg1;
}
}   // namespace f4m_1406ab150

// @f4 0x1406ab190
namespace f4m_1406ab190 {
class MemoryManager;
unsigned char * InitializeFields0And8And10(unsigned char *);
uint8_t * FUN_1406ab190(uint8_t *self);
class MemoryManager {
    friend uint8_t * FUN_1406ab190(uint8_t *self);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142cee258;
extern uint8_t DAT_142ceeb58;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

uint8_t FUN_141b41ca0(uint8_t *);

uint8_t * FUN_1406ab190(uint8_t *self)
{
    uint8_t *v1;
    uint8_t *this_00;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142cee258);
    this_00 = (uint8_t *)(self + 8);
    *(uint64_t *)this_00 = 1;
    if (this_00 > 0) {
        FUN_141b41ca0(this_00);
    }
    *(uint64_t *)(self + 0x10) = 0;
    *(uint8_t ***)self = (uint8_t **)(&DAT_142ceeb58);
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v1 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false)));
    if (v1 != (uint8_t *)0x0) {
        v1 = InitializeFields0And8And10(v1);
        *(uint8_t **)(self + 0x10) = v1;
        return self;
    }
    *(uint64_t *)(self + 0x10) = 0;
    return self;
}
}   // namespace f4m_1406ab190

// @f4 0x1406ab2e0
namespace f4m_1406ab2e0 {
// Constructor of BGSPackageDataSaveableTemplate<IPackageData, int, ...> (src: RTTI vtable names).

class BSFixedString
{
public:
    void* data;
};

void FUN_141b41ca0(BSFixedString* a_name) throw();

// Registers a name in place; its storage already holds the initial flag bit.
class PackageName : public BSFixedString
{
public:
    PackageName() { FUN_141b41ca0(this); }
};

extern const BSFixedString kPackageDataIntTypeName;
extern const int iPackageDataIntDefault;

class IPackageData
{
public:
    virtual ~IPackageData() {}
    virtual void ResetValue();
};

template <class T>
class BGSNamedPackageData : public T
{
public:
    // The name starts out with only its flag bit set and is then registered.
    BGSNamedPackageData()
    {
        packageName.data = reinterpret_cast<void*>(static_cast<unsigned __int64>(1));
        new (&packageName) PackageName();
    }

    virtual void ResetValue();

    BSFixedString packageName;
};

template <class T, class V, const BSFixedString& TypeName, const int* Default>
class BGSPackageDataSaveableTemplate : public BGSNamedPackageData<T>
{
public:
    BGSPackageDataSaveableTemplate() :
        value(0)
    {
    }

    virtual void ResetValue();

    V value;
};

template BGSPackageDataSaveableTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::BGSPackageDataSaveableTemplate();
}   // namespace f4m_1406ab2e0

// @f4 0x1406ab320
namespace f4m_1406ab320 {
uint64_t FUN_141b41ca0(uint64_t);

extern unsigned char DAT_142cee258[];
extern unsigned char DAT_142cee3b8[];

uint64_t FUN_1406ab320(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee3b8);
        return arg1;
    }
    FUN_141b41ca0((arg1 + 8));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee3b8);
    return arg1;
}
}   // namespace f4m_1406ab320

// @f4 0x1406ab3d0
namespace f4m_1406ab3d0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1406ab3d0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1406ab3d0

// @f4 0x1406ab400
namespace f4m_1406ab400 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1406ab400(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1406ab400(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1406ab400

// @f4 0x1406ab450
namespace f4m_1406ab450 {
extern "C" void* DAT_142cee258;
extern "C" void* DAT_142cee2c8;
extern "C" void FUN_141b41ca0(void* self);

extern "C" void* FUN_1406ab450(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142cee258;
    *reinterpret_cast<uint64_t*>(p + 8) = 1;
    if (p + 8 != nullptr) {
        FUN_141b41ca0(p + 8);
    }
    *reinterpret_cast<void**>(p) = &DAT_142cee2c8;
    return self;
}
}   // namespace f4m_1406ab450

// @f4 0x1406ab490
namespace f4m_1406ab490 {
uint64_t FUN_141b41ca0(uint64_t);

extern unsigned char DAT_142cee258[];
extern unsigned char DAT_142cee438[];

uint64_t FUN_1406ab490(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee438);
        return arg1;
    }
    FUN_141b41ca0((arg1 + 8));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee438);
    return arg1;
}
}   // namespace f4m_1406ab490

// @f4 0x1406ab4d0
namespace f4m_1406ab4d0 {
uint64_t FUN_141b41ca0(uint64_t);

extern unsigned char DAT_142cee258[];
extern unsigned char DAT_142cee5b8[];

uint64_t FUN_1406ab4d0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee258);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = 1;
    if ((arg1 + 8) == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee5b8);
        return arg1;
    }
    FUN_141b41ca0((arg1 + 8));
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee5b8);
    return arg1;
}
}   // namespace f4m_1406ab4d0

// @f4 0x1406ab510
namespace f4m_1406ab510 {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* DAT_142ceea18[];
void FUN_1406ab230(Object* apThis);
extern void* DAT_142ceea48[];

Object* FUN_1406ab510(Object* apThis)
{
	FUN_1406ab230(apThis);
	apThis->pVtable = DAT_142ceea18;
	apThis->pVtable8 = DAT_142ceea48;
	return apThis;
}
}   // namespace f4m_1406ab510

// @f4 0x1406ab540
namespace f4m_1406ab540 {
extern "C" {
extern const unsigned char DAT_142cee638[];
extern const unsigned char DAT_142cee6a8[];
extern const unsigned char DAT_142cee7f8[];
extern const unsigned char DAT_142cee868[];
extern "C" void FUN_141b41ca0(void* name);
}

class BGSPackageDataRefOLD
{
public:
    const void* vftableWorld;
    const void* vftablePackage;
    uint64_t nameAndFlags;
    uint32_t iBits;

    // src: PC_PDB_2019 0x1406ab540
    BGSPackageDataRefOLD();
};

// src: PC_PDB_2019 0x1406ab540
BGSPackageDataRefOLD::BGSPackageDataRefOLD()
{
    uint64_t* name = &this->nameAndFlags;
    char* base = reinterpret_cast<char*>(name);
    *reinterpret_cast<const void**>(base - 0x10) = DAT_142cee638;
    *name = 1;
    *reinterpret_cast<const void**>(base - 8) = DAT_142cee6a8;
    void* pv = (void*)((char*)this + 0x10);
    if (pv)
        FUN_141b41ca0(pv);
    this->vftableWorld = DAT_142cee7f8;
    this->iBits = 0;
    this->vftablePackage = DAT_142cee868;
}
}   // namespace f4m_1406ab540

// @f4 0x1406ab5a0
namespace f4m_1406ab5a0 {
struct BGSPackageDataTargetSelector {
    const void* const* dispatch;
    BGSPackageDataTargetSelector* FUN_1406ab190();
    BGSPackageDataTargetSelector* FUN_1406ab5a0();
};

extern const void* const DAT_142ceebd8[];

BGSPackageDataTargetSelector* BGSPackageDataTargetSelector::FUN_1406ab5a0()
{
    FUN_1406ab190();
    dispatch = DAT_142ceebd8;
    return this;
}
}   // namespace f4m_1406ab5a0

// @f4 0x1406ab710
namespace f4m_1406ab710 {
// The vftable symbols in the target name the class and both of its bases.
// src: RTTI (??_7?$BGSNamedPackageData@VIAITarget@@@@, ??_7IPackageData@@6B@,
//             ??_7IAIWorldLocationHandle@@6B@)
class IAITarget
{
};

// src: RTTI (??1BSFixedString@@QEAA@XZ in the target's call)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    uintptr_t data;
};

class IAIWorldLocationHandle
{
public:
    ~IAIWorldLocationHandle() {}

    virtual void Unused0();
};

class IPackageData
{
public:
    ~IPackageData() {}

    virtual void Unused1();
};

template <class T>
class BGSNamedPackageData : public IAIWorldLocationHandle, public IPackageData
{
public:
    ~BGSNamedPackageData()
    {
        name.data &= ~static_cast<uintptr_t>(3);
    }

private:
    BSFixedString name;  // 0x10
};

typedef BGSNamedPackageData<IAITarget> NamedPackageData;

// FUN_1406ab710: 71 bytes.
void FUN_1406ab710(NamedPackageData* self)
{
    self->~NamedPackageData();
}
}   // namespace f4m_1406ab710

// @f4 0x1406ab7a0
namespace f4m_1406ab7a0 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    uint64_t bits;
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle() {}
};

class IPackageData
{
public:
    virtual ~IPackageData() {}
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

template <class Base>
class BGSNamedPackageData : public Base
{
public:
    virtual ~BGSNamedPackageData() throw();
    void FUN_1406ab7a0() { this->BGSNamedPackageData::~BGSNamedPackageData(); }

    BSFixedString name;         // 0x10
};

template <class Base>
BGSNamedPackageData<Base>::~BGSNamedPackageData() throw()
{
    name.bits &= 0xfffffffffffffffcULL;
}

template class BGSNamedPackageData<IPackageDataAIWorldLocationHandle>;
}   // namespace f4m_1406ab7a0

// @f4 0x1406ab880
namespace f4m_1406ab880 {
// Destructor of the named package data wrapper: clears the tag bits of the name, which then releases itself, and
// falls back to the base interface.

class IPackageData
{
public:
	virtual ~IPackageData() {}
};

struct PackageDataName
{
	~PackageDataName() { FUN_141b41e60(); }

	void FUN_141b41e60() throw();

	uint64_t bits;  // 00
};

template <class T>
class BGSNamedPackageData : public T
{
public:
	virtual ~BGSNamedPackageData();

	PackageDataName name;  // 08
};

// src: RTTI (BGSNamedPackageData<IPackageData> vtable)
template <>
BGSNamedPackageData<IPackageData>::~BGSNamedPackageData()
{
	name.bits &= ~static_cast<uint64_t>(3);
}
}   // namespace f4m_1406ab880

// @f4 0x1406ab8c0
namespace f4m_1406ab8c0 {
extern uint8_t DAT_142cee048[];
extern uint8_t DAT_142cee258[];
extern uint8_t DAT_142ceeb58[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_1407293e0(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_141b41e60(uint64_t);

void FUN_1406ab8c0(uint64_t *argument1)

{
  int64_t value1;
  
  value1 = argument1[2];
  *argument1 = (uint64_t)DAT_142ceeb58;
  if (value1 != 0) {
    FUN_1407293e0((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  argument1[1] = argument1[1] & 0xfffffffffffffffc;
  *argument1 = (uint64_t)DAT_142cee258;
  FUN_141b41e60((uint64_t)(argument1 + 1));
  *argument1 = (uint64_t)DAT_142cee048;
  return;
}
}   // namespace f4m_1406ab8c0

// @f4 0x1406ab950
namespace f4m_1406ab950 {
uint64_t FUN_141b41e60(uint64_t);
class DispatchInterface1406ab950_2f {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cee978[];
extern unsigned char DAT_142cee9a8[];
extern unsigned char DAT_142cee8d8[];
extern unsigned char DAT_142cee908[];
extern unsigned char DAT_142cee048[];
extern unsigned char DAT_142cee0b8[];

uint64_t FUN_1406ab950(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee978);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee9a8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value3 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x10) & 0xfffffffffffffffcULL);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee8d8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee908);
        const uint64_t callResult1 = FUN_141b41e60(arg1 + 0x10);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee048);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee0b8);
        return reinterpret_cast<uintptr_t>(DAT_142cee0b8);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1406ab950_2f*>(value3)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x10) & 0xfffffffffffffffcULL);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee8d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee908);
    FUN_141b41e60(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142cee048);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cee0b8);
    return reinterpret_cast<uintptr_t>(DAT_142cee0b8);
}
}   // namespace f4m_1406ab950

// @f4 0x1406abb90
namespace f4m_1406abb90 {
// The vftable symbols in the target name the class and both of its bases.
// src: RTTI (??_7?$BGSNamedPackageData@VIAITarget@@@@, ??_7IPackageData@@6B@,
//             ??_7IAIWorldLocationHandle@@6B@)
class IAITarget
{
};

// src: RTTI (??1BSFixedString@@QEAA@XZ in the target's call)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    uintptr_t data;
};

class IAIWorldLocationHandle
{
public:
    ~IAIWorldLocationHandle() {}

    virtual void Unused0();
};

class IPackageData
{
public:
    ~IPackageData() {}

    virtual void Unused1();
};

template <class T>
class BGSNamedPackageData : public IAIWorldLocationHandle, public IPackageData
{
public:
    ~BGSNamedPackageData()
    {
        name.data &= ~static_cast<uintptr_t>(3);
    }

private:
    BSFixedString name;  // 0x10
};

typedef BGSNamedPackageData<IAITarget> NamedPackageData;

// FUN_1406abb90: 71 bytes.
void FUN_1406abb90(NamedPackageData* self)
{
    self->~NamedPackageData();
}
}   // namespace f4m_1406abb90

// @f4 0x1406abd30
namespace f4m_1406abd30 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataBool, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataBool_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406abd30

// @f4 0x1406abd80
namespace f4m_1406abd80 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataFloat, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataFloat_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406abd80

// @f4 0x1406abdd0
namespace f4m_1406abdd0 {
class IPackageData;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataInt, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataInt_BSTCreateFactoryManager_BSFixedString_IPackageData_256_ScalarDeletingDestructor(IBSTCreator<IPackageData>* object, uint32_t flags)
{
    object->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406abdd0

// @f4 0x1406abe20
namespace f4m_1406abe20 {
extern void FUN_141b0f450(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState // src: PDB 1.10.155
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, int zero);  // MemoryManager::Deallocate // src: PDB 1.10.155

extern void *DAT_142ceec90;  // IBSTCreator<IPackageData> vtable
extern unsigned char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;           // MemoryManager initFence

// Deleting destructor for AutoRegisterCreator<BGSPackageDataLocation,
// BSTCreateFactoryManager<BSFixedString, IPackageData, 256>> (virtual slot 0).
// src: PDB 1.10.155
void *FUN_1406abe20(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<void **>(thisPtr) = &DAT_142ceec90;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, 0);
    }

    return thisPtr;
}
}   // namespace f4m_1406abe20

// @f4 0x1406abe70
namespace f4m_1406abe70 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataLocationWrapper, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataLocationWrapper_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406abe70

// @f4 0x1406abec0
namespace f4m_1406abec0 {
class IPackageData;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataRefOLD, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataRefOLD_BSTCreateFactoryManager_BSFixedString_IPackageData_256_ScalarDeletingDestructor(IBSTCreator<IPackageData>* object, uint32_t flags)
{
    object->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406abec0

// @f4 0x1406abf10
namespace f4m_1406abf10 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataTargetSelector, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataTargetSelector_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406abf10

// @f4 0x1406abf60
namespace f4m_1406abf60 {
class IPackageData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataBool_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406abf60

// @f4 0x1406abfb0
namespace f4m_1406abfb0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class IPackageData;

// Creator interface of a factory.  src: RTTI
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Auto-registering creator of BGSPackageDataFloat.
class PackageDataFloatFactory : public IBSTCreator<IPackageData>
{
public:
    PackageDataFloatFactory* FUN_1406abfb0(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
PackageDataFloatFactory* PackageDataFloatFactory::FUN_1406abfb0(uint32_t flags)
{
    this->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1406abfb0
