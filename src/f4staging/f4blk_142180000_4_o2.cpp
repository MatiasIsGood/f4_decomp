// src/f4staging/f4blk_142180000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <new>

// @f4 0x142184040
namespace f4m_142184040 {
struct RefCounted_142184040 {
    uint8_t pad[0x18];
    long refCount;
};

struct Owner_142184040 {
    uint8_t pad[0x208];
    RefCounted_142184040* table;
};

RefCounted_142184040* FUN_1421ac390(RefCounted_142184040* table, const char* str, intptr_t length);

RefCounted_142184040** FUN_142184040(RefCounted_142184040** out, Owner_142184040* owner, const char* str, const char* end)
{
    int length;
    if (end == 0)
        length = (int)strlen(str);
    else
        length = (int)(end - str);
    if (length >= 1)
    {
        RefCounted_142184040* result = FUN_1421ac390(owner->table, str, length);
        *out = result;
        ++result->refCount;
        return out;
    }
    RefCounted_142184040* empty = reinterpret_cast<RefCounted_142184040*>(reinterpret_cast<uint8_t*>(owner->table) + 0x40);
    *out = empty;
    ++empty->refCount;
    return out;
}
}   // namespace f4m_142184040

// @f4 0x1421843a0
namespace f4m_1421843a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned __int64 m0;
    uint8_t pad8[0x8];
    unsigned __int64 m10;
    uint8_t pad18[0x20];
    unsigned __int64 m38;
    unsigned __int64 m40;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x27];
    unsigned char m38;
    uint8_t pad39[0x7];
    void* __restrict m40;
    uint8_t pad48[0x10];
    unsigned char m58;
    uint8_t pad59[0x7];
    void* __restrict m60;
};

struct Object3
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    unsigned __int64 m8;
};

extern "C" void FUN_1420c2820(void*, unsigned __int64);
extern "C" void FUN_1421613a0(void*, void*, void*);
extern "C" void FUN_1421840c0(Object*, void*, void*, void*);
extern "C" void FUN_14219b6b0(void*, void*, unsigned __int64);

void FUN_1421843a0(Object* __restrict apArg1, unsigned __int64 apArg2, unsigned __int64 apArg3, Object2* apArg4)
{
    StackObj20 tmp;
    if (apArg3)
    {
        if (apArg2 < apArg1->m40)
        {
            auto t2 = apArg1->m40;
            auto t1 = apArg1->m40;
            unsigned __int64 value11 = apArg3 < t1 - apArg2 ? apArg3 : t2 - apArg2;
            if (0 != apArg4)
            {
                unsigned __int64 value9;
                value9 = value11;
                unsigned __int64 value10 = value11 + apArg2;
                if (apArg2 < value10)
                {
                    unsigned __int64 value = value11;
                    unsigned __int64 cur = apArg2 << 5;
                    unsigned __int64 value2 = value10 - apArg2;
                    unsigned __int64 cur2 = value2;
                    do
                    {
                        void* old = apArg4->m0;
                        unsigned __int64 item;
                        item = (apArg1->m38) + cur;
                        if (old == apArg4->m40)
                        {
                            FUN_1420c2820(&apArg4->m38, item);
                        }
                        else
                        {
                            Object3* sub = (Object3*)&apArg4->m10;
                            (&sub->m0)[0] = old;
                            tmp.m8 = item;
                            tmp.m0 = sub;
                            FUN_1421613a0(&apArg4->m58, (apArg4->m60), &tmp);
                        }
                        ++(*(__int64*)&apArg4->m0);
                        cur = cur + 0x20;
                        cur2 = cur2 - 1;
                    } while (0 != cur2);
                    value9 = value;
                }
                value11 = value9;
            }
            FUN_14219b6b0(&apArg1->m38, (void *)(apArg2), value11);
        }
        FUN_1421840c0(apArg1, (void *)(apArg2), (void *)(apArg3), apArg4);
        apArg1->m0 = apArg1->m10 != 0 ? apArg1->m10 + 1 : apArg1->m40;
    }
}
}   // namespace f4m_1421843a0

// @f4 0x1421844c0
namespace f4m_1421844c0 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class Date
{
public:
    static double YearFromTime(double time);
    static int MonthFromYearDay(int year, int day);
    static int DateFromTime(double time);
    static bool IsLeapYear(int year)
    {
        return (year % 4 == 0) && ((year % 100 != 0) || (year % 400 == 0));
    }
};
}}}}}

// Cumulative day counts at the end of each month, normal year then leap year
// (read-only table in the executable, not bound to a name).
extern const int DAT_142ebd610[2][12];

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

// src: PC_PDB_2019 0x1421844c0
int Date::DateFromTime(double time)
{
    double year = YearFromTime(time);
    double day = floor(time / 86400000.0);
    double dayFromYear = 365.0 * (year - 1970.0) + floor((year - 1969.0) * 0.25)
                       - floor((year - 1901.0) / 100.0) + floor((year - 1601.0) / 400.0);
    int dayInYear = (int)(day - dayFromYear);
    int y = (int)year;
    int leap = IsLeapYear(y);
    int month = MonthFromYearDay(y, dayInYear);
    dayInYear++;
    if (month > 0)
        dayInYear -= DAT_142ebd610[leap != 0][month - 1];
    return dayInYear;
}

}}}}}
}   // namespace f4m_1421844c0

// @f4 0x142184620
namespace f4m_142184620 {
double FUN_142184620(double year)
{
    double a = floor((year - 1969.0) * 0.25);
    double b = (year - 1970.0) * 365.0;
    double c = floor((year - 1901.0) / 100.0);
    double d = floor((year - 1601.0) / 400.0);
    return a + b - c + d;
}
}   // namespace f4m_142184620

// @f4 0x1421846c0
namespace f4m_1421846c0 {
namespace Scaleform { namespace GFx { namespace AS3 { class XMLParser { public: enum Kind { Kind4 = 4 }; void SetKind4() { SetNodeKind(Kind4); } private: void SetNodeKind(Kind); }; }}}

void FUN_1421846c0(Scaleform::GFx::AS3::XMLParser* parser)
{
    parser->SetKind4();
}
}   // namespace f4m_1421846c0

// @f4 0x1421846d0
namespace f4m_1421846d0 {
extern void FUN_142197680(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_1421846d0(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  FUN_142197680((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(argument1 + 0x40), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_1421846d0

// @f4 0x142184700
namespace f4m_142184700 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    void* m50; // +0x50
    unsigned char m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30; // +0x30
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

struct Object5
{
    void* m0; // +0x0
};

void* FUN_142168130(void*, void*, void*, void*, void*, void*);

void* FUN_142184700(Object* apArg1, Object5* apArg2, void* apArg3)
{
    void* value = apArg1->m28;
    void* value2 = apArg1->m50;
    void* result = apArg1->m28->m80->m30->vf10(0 + 0x60, 0);
    if (result != 0)
    {
        void* result2 = FUN_142168130(result, value, value2, &apArg1->m40, &apArg1->m58, apArg3);
        apArg2->m0 = result2;
    }
    else
    {
        apArg2->m0 = 0;
    }
    return apArg2;
}
}   // namespace f4m_142184700

// @f4 0x1421847a0
namespace f4m_1421847a0 {
// src: PC_PDB_2019 type names and XML layout, with inferred fields for the allocator and reference counts.
namespace Scaleform
{
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;
    struct RootStats;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void getUserDebugStats(RootStats* stats) const;
    virtual void releaseCachedMem();
    virtual void ultimateCheck();
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
};

class ASString
{
public:
    ASString(const ASString& text) : pNode(text.pNode)
    {
        ++pNode->RefCount;
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class VM
{
    uintptr_t VMFlags;
    void* File;
    void* Movie;
    void* UI;
    void* StringManager;
    void* Collector;

public:
    MemoryHeap* pHeap;
};

namespace InstanceTraits
{
class Traits
{
    void* VirtualMethods;
    void* GCNext;
    void* GCPrev;
    void* Collector;
    uintptr_t RefCount;
    void* Parent;
    void* Name;
    void* Namespace;
    void* Constructor;
    void* Slots;
    void* VTable;
    void* Interfaces;
    void* TypeInfo;
    uintptr_t Flags;
    uintptr_t FixedMemSize;
    void* Class;

public:
    VM* pVM;
};
}

class Instance
{
public:
    Instance(InstanceTraits::Traits& traits) throw();
    virtual ~Instance();

    void AddRef() const
    {
        const unsigned refCountMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & refCountMask;
    }

protected:
    void* GCNext;
    void* GCPrev;
    void* Collector;
    mutable unsigned RefCount;
    InstanceTraits::Traits* pTraits;
    void* Prototype;
    void* DynamicSlots;
};

template <class T>
class SPtr
{
public:
    explicit SPtr(T* value) : pObject(value)
    {
        if (pObject)
            pObject->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: XML and XMLComment dispatch tables.
extern const void* const DAT_142ec1950[];
extern const void* const DAT_142ec23d0[];

class Object : public Instance
{
protected:
    Object(InstanceTraits::Traits& traits) : Instance(traits) {}
};

class XML : public Object
{
public:
    virtual Pickable<XML> DeepCopy(XML* parent);

protected:
    XML(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : Object(traits), Text(InitializeText(text)), Parent(parent)
    {
    }

    const ASString& InitializeText(const ASString& text)
    {
        const void* table = DAT_142ec1950;
        memcpy(static_cast<void*>(this), &table, sizeof(table));
        return text;
    }

    ASString Text;
    SPtr<XML> Parent;
};

class XMLComment : public XML
{
public:
    XMLComment(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : XML(traits, text, parent)
    {
        const void* table = DAT_142ec23d0;
        memcpy(static_cast<void*>(this), &table, sizeof(table));
    }

    virtual Pickable<XML> DeepCopy(XML* parent);

    static void operator delete(void* memory, MemoryHeap* heap);

    static void* operator new(size_t size, MemoryHeap* heap) throw()
    {
        return heap->Alloc(size, nullptr);
    }
};

// src: PC_PDB_2019 0x1421847a0
Pickable<XML> XMLComment::DeepCopy(XML* parent)
{
    InstanceTraits::Traits& traits = *pTraits;
    return Pickable<XML>(new (traits.pVM->pHeap) XMLComment(traits, Text, parent));
}
}
}
}
}
}
}   // namespace f4m_1421847a0

// @f4 0x142184860
namespace f4m_142184860 {
namespace Scaleform {

// src: PC_PDB_2019 0x142184860
template <class T>
class Pickable {
public:
    Pickable(T* pointer) : pV(pointer) {}
    T* GetPtr() const { return pV; }

private:
    T* pV;
};

// src: PC_PDB_2019 0x14210ebf0
class RefCountVImpl {
public:
    void AddRef();
    void Release();
};

struct AllocInfo;
struct HeapDesc;
class MemoryHeap {
public:
    // src: reasoned names for heap services and unconfirmed virtual slots
    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimit(size_t);
    virtual void SetLimitHandler(void*);
    virtual void AddRef();
    virtual void Release();
    virtual void HeapService6();
    virtual void HeapService7();
    virtual void HeapService8();
    virtual void HeapService9();
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    size_t Capacity; // src: size policy follows the array's data and size
};

// src: PC_PDB_2019 0x1420cbbf0
template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    void ResizeNoConstruct(const void* heapAddress, size_t size);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

template <class T, int Stat, class SizePolicy>
class ArrayLH {
public:
    size_t GetSize() const { return Storage.Size; }
    const T& operator[](size_t index) const { return Storage.Data[index]; }
    void PushBack(const T& item)
    {
        Storage.ResizeNoConstruct(this, Storage.Size + 1);
        new (&Storage.Data[Storage.Size - 1]) T(item);
    }

private:
    ArrayDataBase<T, AllocatorLH<T, Stat>, SizePolicy> Storage;
};

namespace GFx {

class ASStringManager;

// src: PC_PDB_2019 0x1421aca00, layout inferred from string reference operations
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode();

private:
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    void Release() { pNode->Release(); }

    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        node->AddRef();
        pNode->Release();
        pNode = node;
        return *this;
    }

private:
    ASStringNode* pNode;
};

// src: reasoned names for the string manager and its embedded empty node
class ASStringManager {
public:
    ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

private:
    MemoryHeap* pHeap;
    void* pStringSet;
    void* pNodePages;
    void* pTextPages;
    void* pFreeNodes;
    void* pFreeText;
    uintptr_t ReservedManagerState;
    uintptr_t ReservedPageState;
    ASStringNode EmptyStringNode;
};

namespace AS3 {

class VM;
class Class;
namespace Instances {
namespace fl {
class XML;
class XMLAttr;
class Namespace;
}
}

namespace Abc {
enum NamespaceKind { NS_Public };
}

// src: PC_PDB_2019 0x142063980, built-in string count from the constructor specialization
class StringManager {
public:
    ASString CreateEmptyString() const { return pManager->CreateEmptyString(); }

private:
    ASStringNode* Builtins[65];
    ASStringManager* pManager;
};

// src: PC_PDB_2019 0x142080fd0
class Value {
public:
    static const Value& GetUndefined();
    void Assign(const Value& other);

private:
    uint64_t Flags;
    uint64_t Payload;
};

// src: PC_PDB_2019 0x1420b77d0, other member names inferred from use
class VM {
public:
    Pickable<Instances::fl::Namespace> MakeNamespace(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix) const;
    StringManager& GetStringManager() const { return *pStringManager; }
    MemoryHeap* GetHeap() const { return pHeap; }

private:
    uintptr_t ReservedVMState;
    uintptr_t ReservedExecutionState;
    StringManager* pStringManager;
    void* pUI;
    void* pCollector;
    void* pFileLoader;
    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x1420c6790, count and tag meanings inferred from reference operations
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() const
    {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
    void Release() const
    {
        if ((reinterpret_cast<uintptr_t>(this) & 1) == 0 && (RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

protected:
    virtual ~RefCountBaseGC();
    virtual void ForEachChild_GC() const;
    virtual void Finalize_GC();

private:
    void ReleaseInternal() const;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    void* pCollector;
    mutable unsigned RefCount;
    unsigned RootIndex;
};

template <class T>
class SPtr {
public:
    template <class U>
    SPtr(const Pickable<U>& pointer) : pObject(static_cast<T*>(pointer.GetPtr())) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

private:
    T* pObject;
};

namespace InstanceTraits {

// src: PC_PDB_2019 0x142168280, VM member inferred from heap access
class Traits {
public:
    VM& GetVM() const { return *pVM; }

private:
    uintptr_t ReservedLifetimeState;
    uintptr_t ReservedCollectorLink;
    uintptr_t ReservedCollectorOwner;
    uintptr_t ReservedRootState;
    uintptr_t ReservedClassState;
    uintptr_t ReservedSlotState;
    uintptr_t ReservedSlotStorage;
    uintptr_t ReservedSlotCapacity;
    uintptr_t ReservedPropertyState;
    uintptr_t ReservedPropertyStorage;
    uintptr_t ReservedPropertyCapacity;
    uintptr_t ReservedNamespaceState;
    uintptr_t ReservedParentState;
    uintptr_t ReservedTypeState;
    uintptr_t ReservedMemberState;
    uintptr_t ReservedTraitState;
    VM* pVM;
};
}

namespace Classes {
namespace fl {

// src: reasoned names based on the XML settings used to filter copied children
class XML {
public:
    uintptr_t ReservedLifetimeState;
    uintptr_t ReservedCollectorLink;
    uintptr_t ReservedCollectorOwner;
    uintptr_t ReservedRootState;
    uintptr_t ReservedClassState;
    uintptr_t ReservedTraitState;
    uintptr_t ReservedSlotState;
    uintptr_t ReservedPrototypeState;
    uintptr_t ReservedConstructorState;
    uintptr_t ReservedMemberState;
    bool IgnoreComments;
    bool IgnoreProcessingInstructions;
};
}
}

namespace Instances {
namespace fl {

// src: PC_PDB_2019 0x14216cb90, names inferred from namespace assignment
class Namespace : public RefCountBaseGC<328> {
public:
    Namespace& operator=(const Namespace& other)
    {
        if (this != &other) {
            Prefix.Assign(other.Prefix);
            Uri = other.Uri;
            Kind = other.Kind;
            if (other.pOwner)
                other.pOwner->AddRef();
            if (pOwner)
                pOwner->Release();
            pOwner = other.pOwner;
        }
        return *this;
    }

private:
    uint64_t Kind : 4;
    uint64_t NamespaceFlags : 60;
    void* pFactory;
    ASString Uri;
    RefCountVImpl* pOwner;
    Value Prefix;
};

// src: PC_PDB_2019 XML hierarchy. Names of unused virtual slots are provisional.
class Object : public RefCountBaseGC<328> {
protected:
    virtual void AS3Constructor();
    virtual void Call();
    virtual void GetNextDynPropIndex();
    virtual void GetNextPropertyName();
    virtual void GetNextPropertyValue();
    virtual void GetDynamicProperty();
    virtual void FindDynamicSlot();
    virtual void AddDynamicSlotValuePair();
    virtual void InitializeOnDemand();
    virtual void HasProperty();
    virtual void GetProperty();
    virtual void SetProperty();
    virtual void DeleteProperty();
    virtual void ExecutePropertyUnsafe();
    virtual void GetDescendants();
    virtual void ObjectService18();
    virtual void ObjectService19();
    virtual void ObjectService20();
    virtual void ObjectService21();
    virtual void ObjectService22();
    virtual void ObjectService23();
    virtual void ObjectService24();
    virtual void ObjectService25();

    InstanceTraits::Traits* pTraits;
    void* pSlots;
    void* pVTable;
};

class XML : public Object {
public:
    enum Kind { kComment = 3, kProcessingInstruction = 4 };

    virtual Kind GetKind() const;
    virtual void GetName();
    virtual void GetNamespace();
    virtual void GetInScopeNamespaces();
    virtual void FindNamespaceByPrefix();
    virtual void FindNamespaceByURI();
    virtual void GetChildIndex();
    virtual void GetAttributes();
    virtual void ToXMLString();
    virtual Pickable<XML> DeepCopy(XML* parent);

protected:
    ASString Text;
    SPtr<XML> Parent;
};

class XMLAttr : public XML {};

class XMLElement : public XML {
public:
    XMLElement(InstanceTraits::Traits& traits, Namespace& ns, const ASString& text, XML* parent);
    virtual Pickable<XML> DeepCopy(XML* parent);

    void* operator new(size_t size, MemoryHeap* heap)
    {
        return heap->Alloc(size, 0);
    }
    void operator delete(void* memory, MemoryHeap* heap);
    void operator delete(void* memory);

private:
    SPtr<Namespace> Ns;
    ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;
    ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;
};

}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

extern Classes::fl::XML& FUN_1420a3b70(const InstanceTraits::Traits* traits);

namespace Instances {
namespace fl {

extern XMLElement* FUN_142168280(void* memory, InstanceTraits::Traits& traits, Namespace& ns, const ASString& text,
                                 XML* parent);

// src: PC_PDB_2019 0x142184860
Pickable<XML> XMLElement::DeepCopy(XML* parent)
{
    Namespace& ns = *Ns;
    InstanceTraits::Traits& traits = *pTraits;
    void* memory = traits.GetVM().GetHeap()->Alloc(sizeof(XMLElement), 0);
    XMLElement* copy = memory ? FUN_142168280(memory, traits, ns, Text, parent) : 0;

    const size_t attrCount = Attrs.GetSize();
    for (size_t i = 0; i < attrCount; ++i) {
        SPtr<XMLAttr> attr = Attrs[i]->DeepCopy(copy);
        copy->Attrs.PushBack(attr);
        attr.Release();
    }

    const size_t childCount = Children.GetSize();
    for (size_t i = 0; i < childCount; ++i) {
        const Classes::fl::XML& settings = FUN_1420a3b70(&traits);
        if (Children[i]->GetKind() == kComment && settings.IgnoreComments)
            continue;
        if (Children[i]->GetKind() == kProcessingInstruction && settings.IgnoreProcessingInstructions)
            continue;

        SPtr<XML> child = Children[i]->DeepCopy(copy);
        copy->Children.PushBack(child);
        child.Release();
    }

    for (size_t i = 0; i < Namespaces.GetSize(); ++i) {
        VM& vm = pTraits->GetVM();
        ASString uri = vm.GetStringManager().CreateEmptyString();
        Pickable<Namespace> ns = vm.MakeNamespace(Abc::NS_Public, uri, Value::GetUndefined());
        uri.Release();
        SPtr<Namespace> entry = ns;
        *entry = *Namespaces[i];
        copy->Namespaces.PushBack(entry);
        entry.Release();
    }

    return Pickable<XML>(copy);
}

}
}
}
}
}
}   // namespace f4m_142184860

// @f4 0x142184cc0
namespace f4m_142184cc0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30; // +0x30
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

struct Object5
{
    void* m0; // +0x0
};

void* FUN_142168590(void*, void*, void*, void*, void*);

void* FUN_142184cc0(Object* apArg1, Object5* apArg2, void* apArg3)
{
    void* value = apArg1->m28;
    void* result = apArg1->m28->m80->m30->vf10(0 + 0x58, 0);
    if (result != 0)
    {
        void* result2 = FUN_142168590(result, value, &apArg1->m40, &apArg1->m50, apArg3);
        apArg2->m0 = result2;
    }
    else
    {
        apArg2->m0 = 0;
    }
    return apArg2;
}
}   // namespace f4m_142184cc0

// @f4 0x142184d40
namespace f4m_142184d40 {
// src: PC_PDB_2019 type names and XML layout, with inferred fields for the allocator and reference counts.
namespace Scaleform
{
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;
    struct RootStats;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void getUserDebugStats(RootStats* stats) const;
    virtual void releaseCachedMem();
    virtual void ultimateCheck();
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
};

class ASString
{
public:
    ASString(const ASString& text) : pNode(text.pNode)
    {
        ++pNode->RefCount;
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class VM
{
    uintptr_t VMFlags;
    void* File;
    void* Movie;
    void* UI;
    void* StringManager;
    void* Collector;

public:
    MemoryHeap* pHeap;
};

namespace InstanceTraits
{
class Traits
{
    void* VirtualMethods;
    void* GCNext;
    void* GCPrev;
    void* Collector;
    uintptr_t RefCount;
    void* Parent;
    void* Name;
    void* Namespace;
    void* Constructor;
    void* Slots;
    void* VTable;
    void* Interfaces;
    void* TypeInfo;
    uintptr_t Flags;
    uintptr_t FixedMemSize;
    void* Class;

public:
    VM* pVM;
};
}

class Instance
{
public:
    Instance(InstanceTraits::Traits& traits) throw();
    virtual ~Instance();

    void AddRef() const
    {
        const unsigned refCountMask = 0x8FBFFFFF;
        RefCount = (RefCount + 1) & refCountMask;
    }

protected:
    void* GCNext;
    void* GCPrev;
    void* Collector;
    mutable unsigned RefCount;
    InstanceTraits::Traits* pTraits;
    void* Prototype;
    void* DynamicSlots;
};

template <class T>
class SPtr
{
public:
    explicit SPtr(T* value) : pObject(value)
    {
        if (pObject)
            pObject->AddRef();
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: XML and XMLText dispatch tables.
extern const void* const DAT_142ec1950[];
extern const void* const DAT_142ec2050[];

class Object : public Instance
{
protected:
    Object(InstanceTraits::Traits& traits) : Instance(traits) {}
};

class XML : public Object
{
public:
    virtual Pickable<XML> DeepCopy(XML* parent);

protected:
    XML(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : Object(traits), Text(InitializeText(text)), Parent(parent)
    {
    }

    const ASString& InitializeText(const ASString& text)
    {
        const void* table = DAT_142ec1950;
        memcpy(static_cast<void*>(this), &table, sizeof(table));
        return text;
    }

    ASString Text;
    SPtr<XML> Parent;
};

class XMLText : public XML
{
public:
    XMLText(InstanceTraits::Traits& traits, const ASString& text, XML* parent)
        : XML(traits, text, parent)
    {
        const void* table = DAT_142ec2050;
        memcpy(static_cast<void*>(this), &table, sizeof(table));
    }

    virtual Pickable<XML> DeepCopy(XML* parent);

    static void operator delete(void* memory, MemoryHeap* heap);

    static void* operator new(size_t size, MemoryHeap* heap) throw()
    {
        return heap->Alloc(size, nullptr);
    }
};

// src: PC_PDB_2019 0x142184d40
Pickable<XML> XMLText::DeepCopy(XML* parent)
{
    InstanceTraits::Traits& traits = *pTraits;
    return Pickable<XML>(new (traits.pVM->pHeap) XMLText(traits, Text, parent));
}
}
}
}
}
}
}   // namespace f4m_142184d40

// @f4 0x142184e00
namespace f4m_142184e00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142184e00()
{
}
}   // namespace f4m_142184e00

// @f4 0x142184e10
namespace f4m_142184e10 {
// Empty stub: returns immediately without touching any state.
void FUN_142184e10() {
}
}   // namespace f4m_142184e10

// @f4 0x142184e20
namespace f4m_142184e20 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(UPInt index) throw();
};

template <class T, int Stat, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, SizePolicy> >
{
public:
    UPInt GetSize() const { return this->Size; }
    T& operator[](UPInt index) { return this->Data[index]; }
};

namespace GFx { namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x18];
public:
    virtual ~RefCountBaseGC() throw();
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        if (pObject)
            Release();
    }
    void SetNull() throw()
    {
        T* old = pObject;
        if (old)
        {
            if ((uintptr_t)old & 1)
                pObject = (T*)((uintptr_t)old - 1);
            else if (old->RefCount & 0x3FFFFF)
            {
                old->RefCount = old->RefCount - 1;
                old->ReleaseInternal();
            }
            pObject = 0;
        }
    }
    void Release() throw()
    {
        T* p = pObject;
        if ((uintptr_t)p & 1)
            pObject = (T*)((uintptr_t)p - 1);
        else if (p->RefCount & 0x3FFFFF)
        {
            p->RefCount = p->RefCount - 1;
            p->ReleaseInternal();
        }
    }
    T* pObject;
};

namespace Instances { namespace fl {

class XML : public RefCountBaseGC<328>
{
public:
    char pad24[0x48 - 0x28];
    SPtr<XML> pParent;          // 0x48
};

class XMLElement : public XML
{
public:
    virtual void DeleteByIndex(UPInt ind);

    char pad50[0x88 - 0x50];
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;     // 0x88
};

// src: PC_PDB_2019 0x142184e20
void XMLElement::DeleteByIndex(UPInt ind)
{
    if (ind < Children.GetSize())
    {
        XML* pChild = Children[ind].pObject;
        if (pChild)
            pChild->pParent.SetNull();
        Children.RemoveAt(ind);
    }
}

} } } } }
}   // namespace f4m_142184e20

// @f4 0x142184ea0
namespace f4m_142184ea0 {
// Empty stub: returns immediately without touching any state.
void FUN_142184ea0() {
}
}   // namespace f4m_142184ea0

// @f4 0x142184eb0
namespace f4m_142184eb0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142184eb0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p);
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void    RemoveAt(UPInt index);
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
public:
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
private:
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void ReleaseInternal() const;
private:
    void AddRef() const;
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
private:
    struct Pair
    {
    };
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances
{
    namespace fl
    {
        class XMLAttr;
    }
}
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    public:
        typedef ArrayLH<SPtr<Namespace> > NamespaceH;
    public:
        void SetParent(XML* parent) { Parent = parent;}
    protected:
        ASString    Text;
        SPtr<XML>   Parent;
    };
}}
namespace Instances { namespace fl
{
    class XMLElement : public XML
    {
    public:
        virtual void DeleteChildren(XML* child);
    private:
        SPtr<Namespace>         Ns;
        NamespaceH              Namespaces;
        ArrayLH<SPtr<XMLAttr> > Attrs;
        ArrayLH<SPtr<XML> >     Children;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void XMLElement::DeleteChildren(XML* child)
    {
        const UPInt size = Children.GetSize();
        if (child)
        {
            for (UPInt i = 0; i < size; ++i)
            {
                XML* xml = Children[i];
                if (xml == child)
                {
                    if (xml)
                        xml->SetParent(0);
                    Children.RemoveAt(i);
                    break;
                }
            }
        }
        else
        {
            for (UPInt i = 0; i < size; ++i)
            {
                XML* xml = Children[i];
                if (xml)
                    xml->SetParent(0);
            }
            Children.Clear();
        }
    }
}}
}}}
}   // namespace f4m_142184eb0

// @f4 0x142184fe0
namespace f4m_142184fe0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Multiname;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

CheckResult GetArrayInd(const Multiname& prop_name, unsigned long& ind);

namespace Impl {

class SparseArray
{
public:
    enum OP { opInsert, opRemove };
    void RemoveMultipleAt(unsigned long long ind, unsigned long long num, OP op);

    unsigned long long Length;
};

}

class Object
{
public:
    virtual void vfn0();
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    char pad[0x38];
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
public:
};

class Array : public Object
{
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    Impl::SparseArray SA;   // 0x40
};

// src: PC_PDB_2019 0x142184fe0
CheckResult Array::DeleteProperty(const Multiname& prop_name)
{
    unsigned long ind;
    if (GetArrayInd(prop_name, ind).Result)
    {
        if (ind >= SA.Length)
            return false;
        SA.RemoveMultipleAt(ind, 1, Impl::SparseArray::opRemove);
        return true;
    }
    return AS3::Object::DeleteProperty(prop_name);
}

}}}}}
}   // namespace f4m_142184fe0
