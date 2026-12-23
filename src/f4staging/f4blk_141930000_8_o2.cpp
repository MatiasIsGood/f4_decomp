// src/f4staging/f4blk_141930000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141938010
namespace f4m_141938010 {
void FUN_1417c90b0(void*, void*);

void* FUN_141938010(void* apArg1, void* apArg2)
{
    FUN_1417c90b0(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141938010

// @f4 0x141938040
namespace f4m_141938040 {
// FUN_141938040: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141938040(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141938040(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141938040(const uint64_t& t);
}   // namespace f4m_141938040

// @f4 0x1419380a0
namespace f4m_1419380a0 {
struct hkResult {
    int m_enum;
};

struct hkTypeManager {
    struct Type;
};

template <typename T>
struct hkMultiMapOperations {};

struct hkContainerHeapAllocator {};

template <typename K, typename V, typename Ops = hkMultiMapOperations<K>, typename Alloc = hkContainerHeapAllocator>
class hkMultiMap {
public:
    hkResult remove(K key, V val);
};

template <typename K, typename V>
class hkPointerMultiMap {
public:
    hkResult remove(K key, V val);

    hkMultiMap<uint64_t, uint64_t> m_map;
};

// src: PC_PDB_2019 0x1419380a0
template <typename K, typename V>
hkResult hkPointerMultiMap<K, V>::remove(K key, V val) {
    return m_map.remove(static_cast<uint64_t>(key), reinterpret_cast<uint64_t>(val));
}

template hkResult hkPointerMultiMap<unsigned int, hkTypeManager::Type*>::remove(unsigned int key, hkTypeManager::Type* val);
}   // namespace f4m_1419380a0

// @f4 0x1419380c0
namespace f4m_1419380c0 {
class Dummy;
class hkMemoryAllocator;
struct hkStringMapOperations {};

extern hkMemoryAllocator DAT_14382a4d0;     // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

namespace hkString
{
    void strFree(char* s, hkMemoryAllocator& a);
}

struct hkResult
{
    enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};
namespace hkTypeManager { struct Type; }

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    void clear();
    Dummy* getIterator() const;
    Dummy* getNext(Dummy* it) const;
    uint64_t getKey(Dummy* it) const;
    Dummy* findKey(uint64_t key) const;
    void remove(Dummy* it);
    hkBool isValid(Dummy* it) const;
    char data[24];
};

template <typename V, typename Alloc>
class hkStringMap
{
public:
    typedef Dummy* Iterator;
    Iterator getIterator() const { return m_map.getIterator(); }
    const char* getKey(Iterator i) const { return (const char*)m_map.getKey(i); }
    Iterator getNext(Iterator i) const { return m_map.getNext(i); }
    hkBool isValid(Iterator i) const { return m_map.isValid(i); }
    void clear() { m_map.clear(); }
    Iterator findKey(const char* key) const { return m_map.findKey((uint64_t)key); }
    void remove(Iterator i) { m_map.remove(i); }

    hkCachedHashMap<hkStringMapOperations, Alloc> m_map;
};

template <typename V, typename Alloc>
class hkStorageStringMap : public hkStringMap<V, Alloc>
{
public:
    hkResult remove(const char* key);
};

// src: PC_PDB_2019 0x1419380c0
template <typename V, typename Alloc>
hkResult hkStorageStringMap<V, Alloc>::remove(const char* key)
{
    typename hkStringMap<V, Alloc>::Iterator i = this->findKey(key);
    if (this->isValid(i))
    {
        hkString::strFree(const_cast<char*>(this->getKey(i)), hkContainerHeapAllocator().get());
        hkStringMap<V, Alloc>::remove(i);
        return hkResult::HK_SUCCESS;
    }
    return hkResult::HK_FAILURE;
}

template hkResult hkStorageStringMap<hkTypeManager::Type*, hkContainerHeapAllocator>::remove(const char*);
}   // namespace f4m_1419380c0

// @f4 0x141938150
namespace f4m_141938150 {
extern char DAT_14382a4d0;

void* FUN_1417c8d60();
void FUN_141654f60(void* self, const char* name);
void FUN_1417c91b0(void* self, void* arg);

struct Object_141938150
{
    void* unk00;
};

void FUN_141938150(Object_141938150* self, void* arg)
{
    void* result = FUN_1417c8d60();
    FUN_141654f60(result, &DAT_14382a4d0);
    FUN_1417c91b0(self, arg);
}
}   // namespace f4m_141938150

// @f4 0x1419384f0
namespace f4m_1419384f0 {
struct ArgumentList_1419384f0
{
    uint64_t first;
    uint64_t second;
    uint64_t third;
    uint64_t fourth;
};

struct InterfaceObject_1419384f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8(void* arg, ArgumentList_1419384f0* result);
};

struct Context_1419384f0
{
    InterfaceObject_1419384f0* object;
    void* unk08;
};

uint64_t FUN_1419384f0(Context_1419384f0* context)
{
    InterfaceObject_1419384f0* object = context->object;
    ArgumentList_1419384f0 args;
    args.first = 0;
    args.second = 0;
    args.third = 0;
    args.fourth = 0;
    object->unkc8(context->unk08, &args);
    return args.third;
}
}   // namespace f4m_1419384f0

// @f4 0x141938530
namespace f4m_141938530 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
};


void FUN_141938530(Object* apArg1)
{
    apArg1->m0->vf29();
}
}   // namespace f4m_141938530

// @f4 0x141938550
namespace f4m_141938550 {
// One declared member descriptor occupies 0x20 bytes.
struct hkDataClass_MemberInfo {
    uint8_t reserved[0x20];
};

// A (non-owning) view of the array the descriptors are written into.
struct hkArrayBase_hkDataClass_MemberInfo {
    hkDataClass_MemberInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// The implementation object behind hkDataClass.  Only the two virtual slots used
// by the function are given meaningful names; the earlier slots are unnamed.
class hkDataClassImpl {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int index, hkDataClass_MemberInfo* info) const = 0;
};

struct hkDataClass {
    hkDataClassImpl* m_impl;
};

// FUN_141938550: copy every declared member descriptor of a class into minfos.
void FUN_141938550(const hkDataClass* self, hkArrayBase_hkDataClass_MemberInfo& minfos)
{
    const int count = self->m_impl->getNumDeclaredMembers();
    for (int i = 0; i < count; ++i) {
        self->m_impl->getDeclaredMemberInfo(i, minfos.m_data + i);
    }
}
}   // namespace f4m_141938550

// @f4 0x1419385d0
namespace f4m_1419385d0 {
namespace hkTypeManager { struct Type; }
class hkDataWorld;

struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
    const char* m_name;
    const class hkDataClassImpl* m_owner;
    const hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

class hkDataClassImpl
{
public:
    virtual ~hkDataClassImpl() {}
    virtual hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl* getParent() const = 0;
    virtual hkBool isSuperClass(const hkDataClassImpl*) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int, hkDataClass_MemberInfo&) const = 0;
};

class hkDataClass
{
public:
    struct Cinfo
    {
        struct Member
        {
            hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
            const char* name;
            const hkTypeManager::Type* type;
            const void* valuePtr;
        };

        const char* name;
        int version;
        const char* parent;
        hkArray<Member, hkContainerHeapAllocator> members;
    };

    void getCinfo(Cinfo& cinfo) const;

private:
    hkDataClassImpl* m_impl;
};

// src: PC_PDB_2019 0x1419385d0
void hkDataClass::getCinfo(Cinfo& cinfo) const
{
    cinfo.name = m_impl->getName();
    cinfo.version = m_impl->getVersion();
    cinfo.parent = m_impl->getParent() ? m_impl->getParent()->getName() : 0;

    int numMembers = m_impl->getNumDeclaredMembers();
    cinfo.members.setSize(numMembers);
    for (int i = 0; i < numMembers; ++i)
    {
        hkDataClass_MemberInfo msrc;
        m_impl->getDeclaredMemberInfo(i, msrc);
        Cinfo::Member& mdst = cinfo.members[i];
        const char* n = msrc.m_name;
        const hkTypeManager::Type* t = msrc.m_type;
        mdst.name = n;
        mdst.type = t;
    }
}
}   // namespace f4m_1419385d0

// @f4 0x141938700
namespace f4m_141938700 {
class hkDataClass {
public:
    void* m_impl;
};

class hkDataWorld {
public:
    virtual void setClassVersion(hkDataClass& klass, int newVersion);
};

// src: PC_PDB_2019 0x141938700
void hkDataWorld::setClassVersion(hkDataClass& klass, int newVersion) {}
}   // namespace f4m_141938700

// @f4 0x141938710
namespace f4m_141938710 {
class hkDataClass;

class hkDataWorld
{
public:
    virtual void removeClass(hkDataClass& klass);
};

// src: PC_PDB_2019 0x141938710
void hkDataWorld::removeClass(hkDataClass& klass)
{
}
}   // namespace f4m_141938710

// @f4 0x141938720
namespace f4m_141938720 {
// src: PC_PDB_2019 0x141938720
class hkDataClass;
namespace hkTypeManager { struct Type; }
class hkDataWorld {
public:
    virtual void addClassMember(hkDataClass& klass, char const* name, hkTypeManager::Type* type, void const* valuePtr);
};

void hkDataWorld::addClassMember(hkDataClass& klass, char const* name, hkTypeManager::Type* type, void const* valuePtr) {}
}   // namespace f4m_141938720

// @f4 0x141938730
namespace f4m_141938730 {
struct Obj_141938730
{
    void FUN_141938730();
};

void Obj_141938730::FUN_141938730()
{
}
}   // namespace f4m_141938730

// @f4 0x141938740
namespace f4m_141938740 {
// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClass {
public:
    uint8_t m_data[8];
};

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataObject {
public:
    uint8_t m_data[8];
};

class hkDataObjectImpl;

// src: reasoned (the temp allocator tag)
struct hkContainerTempAllocator {
};

// src: PC_PDB_2019 (hkArray<T,Allocator>)
template <class T, class Allocator>
class hkArray {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkDataWorld), 16 bytes
class hkDataWorld {
public:
    virtual void renameClassMember(hkDataClass& klass, const char* oldName, const char* newName);
};

// The base world does not implement this operation.
// src: PC_PDB_2019 0x141938740
void hkDataWorld::renameClassMember(hkDataClass& klass, const char* oldName, const char* newName)
{
}
}   // namespace f4m_141938740

// @f4 0x141938750
namespace f4m_141938750 {
// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClass {
public:
    uint8_t m_data[8];
};

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataObject {
public:
    uint8_t m_data[8];
};

class hkDataObjectImpl;

// src: reasoned (the temp allocator tag)
struct hkContainerTempAllocator {
};

// src: PC_PDB_2019 (hkArray<T,Allocator>)
template <class T, class Allocator>
class hkArray {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkDataWorld), 16 bytes
class hkDataWorld {
public:
    virtual void setClassMemberDefault(hkDataClass& klass, const char* name, const void* valuePtr);
};

// The base world does not implement this operation.
// src: PC_PDB_2019 0x141938750
void hkDataWorld::setClassMemberDefault(hkDataClass& klass, const char* name, const void* valuePtr)
{
}
}   // namespace f4m_141938750

// @f4 0x141938760
namespace f4m_141938760 {
// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClass {
public:
    uint8_t m_data[8];
};

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataObject {
public:
    uint8_t m_data[8];
};

class hkDataObjectImpl;

// src: reasoned (the temp allocator tag)
struct hkContainerTempAllocator {
};

// src: PC_PDB_2019 (hkArray<T,Allocator>)
template <class T, class Allocator>
class hkArray {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkDataWorld), 16 bytes
class hkDataWorld {
public:
    virtual void findObjectsByBaseClass(const char* baseClassName, hkArray<hkDataObjectImpl*, hkContainerTempAllocator>& objectsOut) const;
};

// The base world does not implement this operation.
// src: PC_PDB_2019 0x141938760
void hkDataWorld::findObjectsByBaseClass(const char* baseClassName, hkArray<hkDataObjectImpl*, hkContainerTempAllocator>& objectsOut) const
{
}
}   // namespace f4m_141938760

// @f4 0x141938770
namespace f4m_141938770 {
// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClass {
public:
    uint8_t m_data[8];
};

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataObject {
public:
    uint8_t m_data[8];
};

class hkDataObjectImpl;

// src: reasoned (the temp allocator tag)
struct hkContainerTempAllocator {
};

// src: PC_PDB_2019 (hkArray<T,Allocator>)
template <class T, class Allocator>
class hkArray {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkDataWorld), 16 bytes
class hkDataWorld {
public:
    virtual void removeClassMember(hkDataClass& klass, const char* name);
};

// The base world does not implement this operation.
// src: PC_PDB_2019 0x141938770
void hkDataWorld::removeClassMember(hkDataClass& klass, const char* name)
{
}
}   // namespace f4m_141938770

// @f4 0x141938780
namespace f4m_141938780 {
// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClass {
public:
    uint8_t m_data[8];
};

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataObject {
public:
    uint8_t m_data[8];
};

class hkDataObjectImpl;

// src: reasoned (the temp allocator tag)
struct hkContainerTempAllocator {
};

// src: PC_PDB_2019 (hkArray<T,Allocator>)
template <class T, class Allocator>
class hkArray {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkDataWorld), 16 bytes
class hkDataWorld {
public:
    virtual void castObject(hkDataObject& obj, const hkDataClass& objClass);
};

// The base world does not implement this operation.
// src: PC_PDB_2019 0x141938780
void hkDataWorld::castObject(hkDataObject& obj, const hkDataClass& objClass)
{
}
}   // namespace f4m_141938780

// @f4 0x141938790
namespace f4m_141938790 {
// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClass {
public:
    uint8_t m_data[8];
};

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataObject {
public:
    uint8_t m_data[8];
};

class hkDataObjectImpl;

// src: reasoned (the temp allocator tag)
struct hkContainerTempAllocator {
};

// src: PC_PDB_2019 (hkArray<T,Allocator>)
template <class T, class Allocator>
class hkArray {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkDataWorld), 16 bytes
class hkDataWorld {
public:
    virtual void findObjectsByExactClass(const char* className, hkArray<hkDataObjectImpl*, hkContainerTempAllocator>& objectsOut) const;
};

// The base world does not implement this operation.
// src: PC_PDB_2019 0x141938790
void hkDataWorld::findObjectsByExactClass(const char* className, hkArray<hkDataObjectImpl*, hkContainerTempAllocator>& objectsOut) const
{
}
}   // namespace f4m_141938790

// @f4 0x1419387a0
namespace f4m_1419387a0 {
void FUN_1419387a0()
{
}
}   // namespace f4m_1419387a0

// @f4 0x1419387b0
namespace f4m_1419387b0 {
struct Obj_1419387b0
{
    void* FUN_1419387b0();
};

void* Obj_1419387b0::FUN_1419387b0()
{
    return 0;
}
}   // namespace f4m_1419387b0

// @f4 0x141938920
namespace f4m_141938920 {
void FUN_141938d00(void*);

void* FUN_141938920(void* apArg1)
{
    FUN_141938d00(apArg1);
    return apArg1;
}
}   // namespace f4m_141938920

// @f4 0x141938940
namespace f4m_141938940 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_141938d20(void*, void*, void*, void*);

void* FUN_141938940(void* apArg1, Object* apArg2, void* apArg3)
{
    FUN_141938d20(apArg1, apArg2->m0, apArg2->m8, apArg3);
    return apArg1;
}
}   // namespace f4m_141938940

// @f4 0x141938970
namespace f4m_141938970 {
void FUN_141938d20(void*);

void* FUN_141938970(void* apArg1)
{
    FUN_141938d20(apArg1);
    return apArg1;
}
}   // namespace f4m_141938970

// @f4 0x141938990
namespace f4m_141938990 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141938990(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m0 != 0);
    return apArg2;
}
}   // namespace f4m_141938990

// @f4 0x1419389b0
namespace f4m_1419389b0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_1419389b0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_1419389b0()
{
    return form;
}
}   // namespace f4m_1419389b0

// @f4 0x1419389c0
namespace f4m_1419389c0 {
// src: PC_PDB_2019 0x1419389c0  void* hkClassMemberAccessor::getAddress() const
struct FUN_1419389c0
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_1419389c0::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1419389c0

// @f4 0x1419389d0
namespace f4m_1419389d0 {
// src: PC_PDB_2019 0x1419389d0  void* hkClassMemberAccessor::getAddress() const
struct FUN_1419389d0
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_1419389d0::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1419389d0

// @f4 0x1419389e0
namespace f4m_1419389e0 {
struct PointerArray_1419389e0 {
    void** data;
};

void** FUN_1419389e0(const PointerArray_1419389e0* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_1419389e0

// @f4 0x141938a00
namespace f4m_141938a00 {
struct PointerArray_141938a00 {
    void** data;
};

void** FUN_141938a00(const PointerArray_141938a00* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_141938a00

// @f4 0x141938a20
namespace f4m_141938a20 {
struct PointerArray_141938a20 {
    void** data;
};

void** FUN_141938a20(const PointerArray_141938a20* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_141938a20

// @f4 0x141938a40
namespace f4m_141938a40 {
class hkBool { public: unsigned char value; };
class hkClassMemberAccessor { public: hkBool* address; hkBool& asBool(int index) const; };
// src: PC_PDB_2019 0x141938a40
hkBool& hkClassMemberAccessor::asBool(int index) const { return address[index]; }
}   // namespace f4m_141938a40

// @f4 0x141938a50
namespace f4m_141938a50 {
// An array of 32-bit elements: the block pointer comes first.
struct IntArray {
    int* m_data;   // +0x00
};

// src: no development-build name is bound to this address
int* FUN_141938a50(const IntArray* self, int index)
{
    return self->m_data + index;
}
}   // namespace f4m_141938a50

// @f4 0x141938a70
namespace f4m_141938a70 {
// src: PC_PDB_2019 0x141938a70

// A 16-bit float as the engine's classes store it.
class hkHalf
{
public:
    unsigned short m_value;  // 0x00
};

class hkClassMemberAccessor
{
public:
    hkHalf& asHalf(int index) const;

    void* m_data;                  // 0x00: the member's storage
    unsigned char m_unk008[0x08];  // 0x08
};

hkHalf& hkClassMemberAccessor::asHalf(int index) const
{
    return static_cast<hkHalf*>(m_data)[index];
}
}   // namespace f4m_141938a70

// @f4 0x141938a90
namespace f4m_141938a90 {
// src: PC_PDB_2019 0x141938a90
// hkClassMemberAccessor::asUint32

class hkClassMember;

class hkClassMemberAccessor
{
public:
    unsigned int& asUint32(int index) const;

private:
    void* m_address;                    // 0x00
    const hkClassMember* m_member;      // 0x08
};

unsigned int& hkClassMemberAccessor::asUint32(int index) const
{
    return reinterpret_cast<unsigned int*>(m_address)[index];
}
}   // namespace f4m_141938a90

// @f4 0x141938ab0
namespace f4m_141938ab0 {
// src: PC_PDB_2019 0x141938ab0

class hkClassMember;

class hkClassMemberAccessor
{
public:
    unsigned int& FUN_141938ab0(int index) const;

    void* m_address;
    const hkClassMember* m_member;
};

unsigned int& hkClassMemberAccessor::FUN_141938ab0(int index) const
{
    return ((unsigned int*)m_address)[index];
}
}   // namespace f4m_141938ab0

// @f4 0x141938ad0
namespace f4m_141938ad0 {
struct PointerArray_141938ad0 {
    void** data;
};

void** FUN_141938ad0(const PointerArray_141938ad0* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_141938ad0

// @f4 0x141938af0
namespace f4m_141938af0 {
struct PointerArray_141938af0 {
    void** data;
};

void** FUN_141938af0(const PointerArray_141938af0* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_141938af0

// @f4 0x141938b10
namespace f4m_141938b10 {
struct PointerArray_141938b10 {
    void** data;
};

void** FUN_141938b10(const PointerArray_141938b10* array, int index)
{
    return array->data + index;
}
}   // namespace f4m_141938b10

// @f4 0x141938b30
namespace f4m_141938b30 {
class hkClassMember;

// An accessor that reads one element of a reflected class member as a primitive.
class hkClassMemberAccessor {
public:
    short& asInt16(int index) const;

private:
    void* m_address;                  // +0x00
    const hkClassMember* m_member;    // +0x08
};

// src: PC_PDB_2019 0x141938b30
short& hkClassMemberAccessor::asInt16(int index) const
{
    return ((short*)m_address)[index];
}
}   // namespace f4m_141938b30

// @f4 0x141938b50
namespace f4m_141938b50 {
struct StrView16 {
    uint16_t* data;
};

uint16_t* FUN_141938b50(StrView16* self, int32_t index) {
    return self->data + index;
}
}   // namespace f4m_141938b50

// @f4 0x141938b70
namespace f4m_141938b70 {
// FUN_141938b70: hkClassMemberAccessor::asInt8(int index) const.
// m_address holds the base of the member data; index selects a signed byte in it.
// Returns a reference to that byte (base + index), without reading its value.
signed char& FUN_141938b70(void* self, int index)
{
    return ((signed char*)(*(void**)self))[index];
}
}   // namespace f4m_141938b70

// @f4 0x141938b80
namespace f4m_141938b80 {
// src: PC_PDB_2019 0x141938b80
// The first argument points at the accessor; its first field is the base
// address of the reflected member's storage. Index it as bytes.
unsigned char& FUN_141938b80(void* self, int index)
{
    return (*static_cast<unsigned char**>(self))[index];
}
}   // namespace f4m_141938b80

// @f4 0x141938b90
namespace f4m_141938b90 {
struct Table_141938b90
{
    void* data;
};

void* FUN_141938b90(Table_141938b90* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace f4m_141938b90

// @f4 0x141938bb0
namespace f4m_141938bb0 {
struct Container_141938bb0 {
    void* data;
};

void* FUN_141938bb0(const Container_141938bb0* container, int index)
{
    return (char*)container->data + (int64_t)index * 3 * 8;
}
}   // namespace f4m_141938bb0

// @f4 0x141938bd0
namespace f4m_141938bd0 {
struct Table_141938bd0
{
    void* data;
};

void* FUN_141938bd0(Table_141938bd0* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace f4m_141938bd0

// @f4 0x141938bf0
namespace f4m_141938bf0 {
struct Table_141938bf0
{
    void* data;
};

void* FUN_141938bf0(Table_141938bf0* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace f4m_141938bf0

// @f4 0x141938c10
namespace f4m_141938c10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Matrix3
{
    uint8_t unknown000[0x30];
};

struct hkClassMemberAccessor
{
    void* m_address;
    uint8_t unknown008[0x8];
};

Matrix3& FUN_141938c10(const hkClassMemberAccessor* object, int index)
{
    return ((Matrix3*)object->m_address)[index];
}
}   // namespace f4m_141938c10

// @f4 0x141938c30
namespace f4m_141938c30 {
// src: PC_PDB_2019 0x141938c30
//
// Returns the transform stored at the given index in the member's array.

class hkClassMemberAccessor {
public:
    struct Vector4 {
        float m_x, m_y, m_z, m_w;   // +0x00
    };

    struct Transform {
        Vector4 r[3];   // +0x00
        Vector4 t;      // +0x30
    };

    void* m_address;          // +0x00
    const void* m_member;     // +0x08

    Transform& asTransform(int index) const;
};

hkClassMemberAccessor::Transform& hkClassMemberAccessor::asTransform(int index) const
{
    return ((Transform*)m_address)[index];
}
}   // namespace f4m_141938c30

// @f4 0x141938c50
namespace f4m_141938c50 {
// src: PC_PDB_2019 0x141938c50

struct hkVector4
{
    float m_x;   // 0x00
    float m_y;   // 0x04
    float m_z;   // 0x08
    float m_w;   // 0x0c
};

class hkClassMember;

class hkClassMemberAccessor
{
public:
    struct Matrix3
    {
        hkVector4 v[3];   // 0x00
    };

    Matrix3 &asRotation(int index) const;

private:
    void *m_address;                // 0x00
    const hkClassMember *m_member;  // 0x08
};

hkClassMemberAccessor::Matrix3 &hkClassMemberAccessor::asRotation(int index) const
{
    return ((Matrix3 *)m_address)[index];
}
}   // namespace f4m_141938c50

// @f4 0x141938c70
namespace f4m_141938c70 {
// addr: 0x141938c70
// src: FUN

struct ClassMemberAccessor_141938c70 {
    void* address;
    const void* member;
};

const void* FUN_1417c4cb0(const void* member);
void FUN_141938970(ClassMemberAccessor_141938c70* out, void* address, const void* structClass, const char* name);

ClassMemberAccessor_141938c70* FUN_141938c70(
    const ClassMemberAccessor_141938c70* self,
    ClassMemberAccessor_141938c70* out,
    const char* name)
{
    FUN_141938970(out, self->address, FUN_1417c4cb0(self->member), name);
    return out;
}
}   // namespace f4m_141938c70

// @f4 0x141938cc0
namespace f4m_141938cc0 {
struct SourceObject_141938cc0 {
    void* unk00;
    void* source;
};

void* FUN_1417c4cb0(void* arg);

void FUN_141938d70(void* dest, void* first, void* second);

void* FUN_141938cc0(SourceObject_141938cc0* holder, void* dest)
{
    void* computed = FUN_1417c4cb0(holder->source);
    FUN_141938d70(dest, holder->unk00, computed);
    return dest;
}
}   // namespace f4m_141938cc0

// @f4 0x141938d00
namespace f4m_141938d00 {
struct Holder_141938d00
{
    void* data;      
    void* owner;     
};

struct Owner_141938d00
{
    uint8_t unk00[0x1e];
    uint16_t offset;   
};

void FUN_141938d00(Holder_141938d00* holder, uint64_t base, Owner_141938d00* owner)
{
    uint64_t offset = owner->offset;
    holder->owner = owner;
    holder->data = (void*)(base + offset);
}
}   // namespace f4m_141938d00

// @f4 0x141938d20
namespace f4m_141938d20 {
struct Result_141938d20
{
    void* data;           
    void* object;         
};

struct SourceObject_141938d20
{
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint32_t unk18;       
    uint16_t unk1c;       
    uint16_t offset;      
};

SourceObject_141938d20* FUN_1414ff7a0(void* arg3, void* arg4);

void FUN_141938d20(Result_141938d20* result, uint8_t* base, void* arg3, void* arg4)
{
    result->data = 0;
    SourceObject_141938d20* source = FUN_1414ff7a0(arg3, arg4);
    result->object = source;
    if (source != 0)
        result->data = base + source->offset;
}
}   // namespace f4m_141938d20

// @f4 0x141938d70
namespace f4m_141938d70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_141938d70(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_141938d70

// @f4 0x141938d90
namespace f4m_141938d90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* FUN_141938d90(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_141938d90
