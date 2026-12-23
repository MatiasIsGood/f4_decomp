// src/f4staging/f4blk_1421a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <math.h>

// @f4 0x1421a7040
namespace f4m_1421a7040 {
extern double DAT_142c5ac18;
extern double DAT_142d1eee8;

extern "C" double __cdecl pow(double x, double y);

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}
namespace AS3
{
namespace Classes
{
namespace fl
{

class Math_1a7040
{
public:
    void pow(double& result, double x, double y);
};

// src: PC_PDB_2019 0x1421a7040
void Math_1a7040::pow(double& result, double x, double y)
{
    union DoubleBits
    {
        double value;
        uint64_t bits;
    };

    if (y == 0.0)
    {
        result = 1.0;
        return;
    }

    if (x == DAT_142c5ac18 || x == DAT_142d1eee8)
    {
        DoubleBits exponent;
        exponent.value = y;
        if ((exponent.bits & 0x7ff0000000000000ull) == 0x7ff0000000000000ull)
        {
            result = Scaleform::GFx::NumberUtil::POSITIVE_INFINITY();
            return;
        }
    }

    result = ::pow(x, y);
}

}
}
}
}
}
}   // namespace f4m_1421a7040

// @f4 0x1421a70c0
namespace f4m_1421a70c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1421a8200();

void FUN_1421a70c0(void)
{
    FUN_1421a8200();
    return;
}
}   // namespace f4m_1421a70c0

// @f4 0x1421a70d0
namespace f4m_1421a70d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1421a70f0(void*, Object*);

void* FUN_1421a70d0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_1421a70f0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_1421a70d0

// @f4 0x1421a70f0
namespace f4m_1421a70f0 {
struct VTab
{
    char gap[0x60];
    void* slot12;
};

struct InstanceTraits
{
    virtual void* v0() = 0;
    virtual void* v1() = 0;
    virtual void* v2() = 0;
    virtual void* v3() = 0;
    virtual void* v4() = 0;
    virtual void* v5() = 0;
    virtual void* v6() = 0;
    virtual void* v7() = 0;
    virtual void* v8() = 0;
    virtual void* v9() = 0;
    virtual void* v10() = 0;
    virtual void* v11() = 0;
    virtual void* getClassTraits() = 0;
};

struct TraitsWithIT
{
    char gap[0x38];
    InstanceTraits* it;
};

struct OuterWithTraits
{
    char gap[0x80];
    TraitsWithIT* traits;
};

struct Traits
{
    char gap[0xc8];
    Traits* allocatedTraits;
};

struct XMLList
{
    void* vptr;
    char gap1[0x18];
    int refcount;
    char gap2[0x1c];
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
};

struct SPtr
{
    XMLList* pObject;
};

struct XML
{
    char gap[0x28];
    OuterWithTraits* outer;
    void prototypeGet(SPtr& result);
};

extern "C" void* FUN_142080150(void* traits);
extern "C" void FUN_142060270(void* object, void* traits);
extern "C" void FUN_1420c6790(void* object);
extern "C" char DAT_142ec25a0;

inline XMLList* createList(Traits* traits)
{
    XMLList* p = (XMLList*)FUN_142080150(traits);
    if (p)
    {
        FUN_142060270(p, traits);
        p->vptr = &DAT_142ec25a0;
        p->f40 = 0;
        p->f48 = 0;
        p->f50 = 0;
        p->f58 = 0;
        p->f60 = 0;
        p->f68 = 0;
        return p;
    }
    return p;
}

// src: PC_PDB_2019 0x1421a70f0
void XML::prototypeGet(SPtr& result)
{
    InstanceTraits* it = outer->traits->it;
    Traits* source = (Traits*)it->getClassTraits();
    Traits* traits = source->allocatedTraits;
    XMLList* created = createList(traits);
    XMLList* old = result.pObject;
    if (created != old)
    {
        if (old)
        {
            if ((unsigned __int64)old & 1)
                result.pObject = (XMLList*)((char*)old - 1);
            else
            {
                int refs = old->refcount;
                if (refs & 0x3fffff)
                {
                    old->refcount = refs - 1;
                    FUN_1420c6790(old);
                }
            }
        }
        result.pObject = created;
    }
}
}   // namespace f4m_1421a70f0

// @f4 0x1421a71c0
namespace f4m_1421a71c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    void* traits;
    uint8_t pad30[0x10];
    void* TargetObject;
    Object2* TargetProperty;
    void* TargetNamespace;
};

struct Object2
{
    uint8_t pad0[0x18];
    int refCount;
};

struct Object3
{
    void* vtable;
    uint8_t pad8[0x38];
    void* TargetObject;
    Object4* TargetProperty;
    void* TargetNamespace;
    void* m58;
    void* m60;
    void* m68;
};

struct Object4
{
    uint8_t pad0[0x18];
    int refCount;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    uint8_t pad0[0x20];
    int refCount;
};

extern unsigned char DAT_142ec25a0[];
void FUN_1420c6790(void*);
void FUN_1421aca00(void*);
Object3* FUN_142080150(void*);
void FUN_142060270(Object3*, void*);
void* FUN_1420d1b30(void*, void*);
void* FUN_1420d1a30(void*, void*);

void FUN_1421a71c0(Object* apArg1, Object5* apArg2)
{
    void* traits = apArg1->traits;
    Object5* resultHolder = apArg2;
    void* targetNamespace = apArg1->TargetNamespace;
    Object3* result;

    if (targetNamespace != 0 && apArg1->TargetObject != 0 && apArg1->TargetProperty != 0)
    {
        Object2* targetProperty = apArg1->TargetProperty;
        ++targetProperty->refCount;
        void* targetObject = apArg1->TargetObject;
        result = FUN_142080150(traits);
        if (result != 0)
        {
            FUN_142060270(result, traits);
            result->vtable = DAT_142ec25a0;
            result->TargetObject = 0;
            result->TargetProperty = 0;
            result->TargetNamespace = 0;
            result->m58 = 0;
            result->m60 = 0;
            result->m68 = 0;
        }
        else
        {
            result = 0;
        }
        FUN_1420d1b30(&result->TargetObject, targetObject);
        Object4* oldProperty = result->TargetProperty;
        if (oldProperty != 0)
        {
            if (--oldProperty->refCount == 0)
            {
                FUN_1421aca00(oldProperty);
            }
        }
        result->TargetProperty = (Object4*)targetProperty;
        ++targetProperty->refCount;
        FUN_1420d1a30(&result->TargetNamespace, targetNamespace);
        if (--targetProperty->refCount == 0)
        {
            FUN_1421aca00(targetProperty);
        }
    }
    else
    {
        result = FUN_142080150(traits);
        if (result != 0)
        {
            FUN_142060270(result, traits);
            result->vtable = DAT_142ec25a0;
            result->TargetObject = 0;
            result->TargetProperty = 0;
            result->TargetNamespace = 0;
            result->m58 = 0;
            result->m60 = 0;
            result->m68 = 0;
        }
        else
        {
            result = 0;
        }
    }

    Object6* oldValue = resultHolder->m0;
    if (result != (Object3*)oldValue)
    {
        if (oldValue == 0)
        {
            resultHolder->m0 = (Object6*)result;
            return;
        }
        if (!(((uintptr_t)oldValue & 1) == 0)) {
            resultHolder->m0 = (Object6*)((uint8_t*)oldValue - 1);
        } else {
            if ((oldValue->refCount & 0x3fffff) != 0)
            {
                --oldValue->refCount;
                FUN_1420c6790(oldValue);
            }
        }
        resultHolder->m0 = (Object6*)result;
    }
}
}   // namespace f4m_1421a71c0

// @f4 0x1421a7330
namespace f4m_1421a7330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421a7330()
{
}
}   // namespace f4m_1421a7330

// @f4 0x1421a7340
namespace f4m_1421a7340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421a7340()
{
}
}   // namespace f4m_1421a7340

// @f4 0x1421a7350
namespace f4m_1421a7350 {
extern double DAT_142d20df0;
extern uint64_t FUN_1423558d0(void);

void FUN_1421a7350(uint64_t argument1,double *argument2)
{
  uint32_t value1;

  value1 = (uint32_t)FUN_1423558d0();
  *argument2 = (double)value1 / DAT_142d20df0;
  return;
}
}   // namespace f4m_1421a7350

// @f4 0x1421a7380
namespace f4m_1421a7380 {
namespace Scaleform {
namespace GFx {

class ASString;

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;
class Class;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl {

class GlobalObjectCPP
{
public:
    void registerClassAlias(const Value& result, const ASString&, Class*);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::registerClassAlias() is not implemented"
void GlobalObjectCPP::registerClassAlias(const Value&, const ASString&, Class*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::registerClassAlias() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_1421a7380

// @f4 0x1421a73b0
namespace f4m_1421a73b0 {
extern double DAT_142c68000;

extern "C" double __cdecl FUN_142937abc(double value);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Classes
{
namespace fl
{

class Math
{
public:
    void round(double& result, double x);
};

// src: PC_PDB_2019 0x1421a73b0
void Math::round(double& result, double x)
{
    union DoubleBits
    {
        double value;
        uint64_t bits;
    };

    DoubleBits input;
    input.value = x;

    if ((input.bits & 0x7ff0000000000000ull) == 0x7ff0000000000000ull)
    {
        result = x;
        return;
    }

    x = x + DAT_142c68000;
    result = FUN_142937abc(x);
}

}
}
}
}
}
}   // namespace f4m_1421a73b0

// @f4 0x1421a7460
namespace f4m_1421a7460 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142175430();

void FUN_1421a7460(void)
{
    FUN_142175430();
    return;
}
}   // namespace f4m_1421a7460

// @f4 0x1421a7470
namespace f4m_1421a7470 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Value;

			namespace Instances
			{
				namespace fl
				{
					class Date
					{
					public:
						enum TimeEntry { Hour = 0, Minute = 1, Second = 2 };

						void secondsSet(const Value& result, double value);
						int GetLocalTZA() const;
						void applyTimeArg(TimeEntry entry, double value, double tza);
					};

					// src: PC_PDB_2019 0x1421a7470
					void Date::secondsSet(const Value&, double value)
					{
						applyTimeArg(Second, value, GetLocalTZA());
					}
				}
			}
		}
	}
}
}   // namespace f4m_1421a7470

// @f4 0x1421a74b0
namespace f4m_1421a74b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142175870();

void FUN_1421a74b0(void)
{
    FUN_142175870();
    return;
}
}   // namespace f4m_1421a74b0

// @f4 0x1421a74c0
#pragma push_macro("F4_DATE_DECL")
namespace f4m_1421a74c0 {
#ifndef F4_DATE_DECL
#define F4_DATE_DECL
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    enum DateEntry { FirstDate = 0, LastDate = 3 };
    enum TimeEntry { FirstTime = 0, LastTime = 3 };
    void applyDateArg(DateEntry, double, double);
    void applyTimeArg(TimeEntry, double, double);
};
}}}}}
#endif

void FUN_1421a74c0(Scaleform::GFx::AS3::Instances::fl::Date* self, void*, double value)
{
    self->applyTimeArg(static_cast<Scaleform::GFx::AS3::Instances::fl::Date::TimeEntry>(2), value, 0.0);
}
}   // namespace f4m_1421a74c0
#pragma pop_macro("F4_DATE_DECL")

// @f4 0x1421a7640
namespace f4m_1421a7640 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void v50() = 0;
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace {};
}
}
class NamespaceInstanceFactory {
public:
    class NamespaceHashFunc {};
};
}
}

template <class T, int SID>
struct AllocatorLH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void SetEmpty() { NextInChain = -2; }
    void Clear() { NextInChain = -2; }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return pTable->Entries[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

typedef GFx::AS3::Instances::fl::Namespace* NsPtr;
typedef GFx::AS3::NamespaceInstanceFactory::NamespaceHashFunc NsHash;
typedef HashSetBase<NsPtr, NsHash, NsHash, AllocatorLH<NsPtr, 2>, HashsetEntry<NsPtr, NsHash> > NsHashSet;

// src: PC_PDB_2019 0x1421a7640
template <>
void NsHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    NsHashSet newHash;
    newHash.pTable = static_cast<TableType*>(
        DAT_146577eb0->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(HashsetEntry<NsPtr, NsHash>) * (newSize - 1), &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            HashsetEntry<NsPtr, NsHash>& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        DAT_146577eb0->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421a7640

// @f4 0x1421a7760
namespace f4m_1421a7760 {
struct AllocInfo {
    uint32_t StatId;
};

class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void v68() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            DAT_146577eb0->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

namespace GFx { namespace AS3 {
struct ClassInfo {};
namespace Instances { namespace fl {
struct ConstStringKey {
    const char* pStr;
};
class ConstStringHashFn {
public:
    __forceinline uint64_t operator()(const ConstStringKey& k) const {
        return String::BernsteinHashFunction(k.pStr, strlen(k.pStr), 5381);
    }
};
}}}}

typedef GFx::AS3::Instances::fl::ConstStringKey KeyT;
typedef GFx::AS3::Instances::fl::ConstStringHashFn HashFnT;
typedef HashNode<KeyT, const GFx::AS3::ClassInfo*, HashFnT> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<KeyT, 0x148>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421a7760
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 0x148;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(DAT_146577eb0->Alloc(sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        if (pTable) { DAT_146577eb0->Free(pTable); }
    }

    pTable = newHash.pTable;
}
}
}   // namespace f4m_1421a7760

// @f4 0x1421a78c0
namespace f4m_1421a78c0 {
// src: PC_PDB_2019 0x1421a78c0
// Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;
        }
    }
}

// Value::ReleaseInternal (not in the symbol map).
void FUN_1420c6890(Scaleform::GFx::AS3::Value* pValue);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            FUN_1420c6890(this);
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

            private:
                void ReleaseWeakRef();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    unsigned __int64 VU64[2];
                    void* VPtr[2];
                } value;
            };
        }
    }
}

typedef Scaleform::HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorDH<NodeType, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1421a78c0

// @f4 0x1421a7a50
namespace f4m_1421a7a50 {
// src: PC_PDB_2019 0x1421a7a50
// Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;
        }
    }
}

// Value::ReleaseInternal (not in the symbol map).
void FUN_1420c6890(Scaleform::GFx::AS3::Value* pValue);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            FUN_1420c6890(this);
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

                struct HashFunctor
                {
                    UPInt operator()(const Value& v) const;
                };

            private:
                void ReleaseWeakRef();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    unsigned __int64 VU64[2];
                    void* VPtr[2];
                } value;
            };
        }
    }
}

// Value::HashFunctor::operator() was folded into another instantiation's name (0x142074ea0).
Scaleform::UPInt FUN_142074ea0(const void* pHash, const void* pData);

inline Scaleform::UPInt Scaleform::GFx::AS3::Value::HashFunctor::operator()(const Value& v) const
{
    return FUN_142074ea0(this, &v);
}

typedef Scaleform::GFx::AS3::Value NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::HashFunctor, NodeType::HashFunctor, Scaleform::AllocatorGH<NodeType, 2>,
                               Scaleform::HashsetCachedEntry<NodeType, NodeType::HashFunctor> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1421a7a50

// @f4 0x1421a7bd0
namespace f4m_1421a7bd0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142179f90();

void FUN_1421a7bd0(void)
{
    FUN_142179f90();
    return;
}
}   // namespace f4m_1421a7bd0

// @f4 0x1421a7d50
namespace f4m_1421a7d50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14217a5a0();

void FUN_1421a7d50(void)
{
    FUN_14217a5a0();
    return;
}
}   // namespace f4m_1421a7d50

// @f4 0x1421a7d60
namespace f4m_1421a7d60 {
// src: PC_PDB_2019 0x1421a7d60
// Scaleform::GFx::AS3::Classes::fl::Math::sin

extern "C" double sin(double x);

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl {

class Math
{
public:
    void sin(double& result, double x);
};

} } } } } // namespace Scaleform::GFx::AS3::Classes::fl

void Scaleform::GFx::AS3::Classes::fl::Math::sin(double& result, double x)
{
    result = ::sin(x);
}
}   // namespace f4m_1421a7d60

// @f4 0x1421a7db0
namespace f4m_1421a7db0 {
struct Inner_1421a7db0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t refCount;           
    uint8_t unk1c[0x1ec];        
    void* unk208;                
};

struct Mid_1421a7db0 {
    uint64_t unk00;              
    uint64_t unk08;              
    Inner_1421a7db0* unk10;      
};

struct Outer_1421a7db0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    Mid_1421a7db0* unk80;        
};

struct Holder_1421a7db0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    Outer_1421a7db0* unk28;      
};

struct Result_1421a7db0 {
    Inner_1421a7db0* ptr;        
};

void FUN_1421a7df0(Holder_1421a7db0* self, Result_1421a7db0* result);

Result_1421a7db0* FUN_1421a7db0(Holder_1421a7db0* self, Result_1421a7db0* result)
{
    Outer_1421a7db0* outer = self->unk28;
    Mid_1421a7db0* mid = outer->unk80;
    Inner_1421a7db0* inner = mid->unk10;
    Inner_1421a7db0* target = (Inner_1421a7db0*)((uint8_t*)inner->unk208 + 0x40);
    result->ptr = target;
    ++target->refCount;
    FUN_1421a7df0(self, result);
    return result;
}
}   // namespace f4m_1421a7db0

// @f4 0x1421a7df0
namespace f4m_1421a7df0 {
struct Counted_1421a7df0
{
    char pad00[0x18];
    int32_t refCount;               // 0x18
};

struct Buffer_1421a7df0
{
    uint64_t length;                // 0x00 (top bit is a flag)
    uint32_t pad08;
    char data[1];                   // 0x0c
};

struct Pool_1421a7df0
{
    char pad00[0x208];
    void* strings;                  // 0x208
};

struct Level2_1421a7df0
{
    char pad00[0x10];
    Pool_1421a7df0* pool;           // 0x10
};

struct Level1_1421a7df0
{
    char pad00[0x80];
    Level2_1421a7df0* inner;        // 0x80
};

struct Owner_1421a7df0
{
    char pad00[0x28];
    Level1_1421a7df0* context;      // 0x28
    char pad30[0x20];
    uint64_t pattern;               // 0x50 (tagged String data)
};

Counted_1421a7df0* FUN_1421ac390(void* strings, const char* data, uint64_t length);
void FUN_1421aca00(Counted_1421a7df0* object);

void FUN_1421a7df0(Owner_1421a7df0* self, Counted_1421a7df0** dst)
{
    void* strings = self->context->inner->pool->strings;
    Buffer_1421a7df0* buf = (Buffer_1421a7df0*)(self->pattern & ~3ull);
    Counted_1421a7df0* created = FUN_1421ac390(strings, buf->data, buf->length & 0x7fffffffffffffffull);
    created->refCount += 2;
    Counted_1421a7df0* old = *dst;
    if (--old->refCount == 0)
        FUN_1421aca00(old);
    *dst = created;
    if (--created->refCount == 0)
        FUN_1421aca00(created);
}
}   // namespace f4m_1421a7df0

// @f4 0x1421a7e70
namespace f4m_1421a7e70 {
// src: PC_PDB_2019 0x1421a7e70
// Scaleform::GFx::AS3::Classes::fl::Math::sqrt
// Writes the square root of a double into the result reference.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Classes
{
namespace fl
{
    class Math
    {
    public:
        void sqrt(double& result, double x);
    };
}
}
}
}
}

void Scaleform::GFx::AS3::Classes::fl::Math::sqrt(double& result, double x)
{
    result = ::sqrt(x);
}
}   // namespace f4m_1421a7e70

// @f4 0x1421a7e90
namespace f4m_1421a7e90 {
extern "C" double tan(double x);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl {

class Math {
public:
    void tan(double& result, double x);
};

} // namespace fl
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1421a7e90
void Scaleform::GFx::AS3::Classes::fl::Math::tan(double& result, double x)
{
    result = ::tan(x);
}
}   // namespace f4m_1421a7e90

// @f4 0x1421a7eb0
namespace f4m_1421a7eb0 {
// void Scaleform::GFx::AS3::Classes::fl::Error::throwError(Scaleform::GFx::AS3::Value& result, unsigned int argc, Scaleform::GFx::AS3::Value const* cons
// src: PC_PDB_2019 0x1421a7eb0
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    char pad[0x18];
    int RefCount;
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};

namespace AS3 {

class Value;

class VM
{
public:
    enum ErrorID { eNotImplementedYetError = 1001 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void FUN_1420d83f0(const Error& e) throw(); // VM::ThrowError (records the error in the VM; no C++ exception)
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM;
};

class Class
{
public:
    char pad[0x28];
    Traits* pTraits;
    VM& GetVM() const { return *pTraits->pVM; }
};

namespace Classes { namespace fl {

class Error : public Class
{
public:
    void throwError(Value& result, unsigned int argc, const Value* const argv);
};

// src: PC_PDB_2019 0x1421a7eb0
void Error::throwError(Value& result, unsigned int argc, const Value* const argv)
{
    VM& vm = GetVM();
    vm.FUN_1420d83f0(VM::Error(VM::eNotImplementedYetError, vm));
}

}}}}}
}   // namespace f4m_1421a7eb0

// @f4 0x1421a7f00
namespace f4m_1421a7f00 {
struct Record_1421a7f00
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void FUN_1421a7f00(const Record_1421a7f00* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1421a7f00

// @f4 0x1421a7f10
namespace f4m_1421a7f10 {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
    double POSITIVE_INFINITY();

    static bool IsNaNOrInfinity(double v) {
        union {
            unsigned __int64 I;
            double D;
        } u;
        u.D = v;
        return (u.I & 0x7FF0000000000000ull) == 0x7FF0000000000000ull;
    }
}

class Date_1421a7f10 {
public:
    char pad00[0x44];
    bool Flag44; // +0x44
    char pad45[3];
    double TimeValue; // +0x48

    static double TimeClip(double t) {
        if (NumberUtil::IsNaNOrInfinity(t) || fabs(t) > 8.64e15) {
            return NumberUtil::POSITIVE_INFINITY();
        }
        return (t > 0.0) ? floor(t) : ceil(t);
    }

    void SetTimeClip_1421a7f10(void* result, double t);
};

void Date_1421a7f10::SetTimeClip_1421a7f10(void*, double t) {
    TimeValue = TimeClip(t);
    Flag44 = false;
}

}
}
}   // namespace f4m_1421a7f10

// @f4 0x1421a7fa0
namespace f4m_1421a7fa0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1421754f0();

void FUN_1421a7fa0(void)
{
    FUN_1421754f0();
    return;
}
}   // namespace f4m_1421a7fa0

// @f4 0x1421a7fb0
namespace f4m_1421a7fb0 {
extern const double DAT_142d857a0;

double FUN_1421a7fb0(double value)
{
    if (value > 0.0)
        return floor(value);

    return -floor(-value);
}
}   // namespace f4m_1421a7fb0
