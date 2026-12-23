// src/f4staging/f4blk_1406a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <atomic>
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x1406ad100
namespace f4m_1406ad100 {
// src: PC_PDB_2019 0x1406ad100

// The interface every piece of package data implements.
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual bool Compare(const IPackageData* apCompare) const;
};

// A resolved package target: what the package acts on.
class PackageTarget
{
public:
    bool Compare(PackageTarget* apTarget);
};

// The name of the package-data type this selector stores.
extern const BSFixedString kPackageDataTargetSelectorTypeName;

// Package data that carries a name; the low two bits of the name are flags.
template <class T>
class BGSNamedPackageData : public T
{
public:
    uintptr_t m_name;   // 0x08
};

// Package data holding a pointer to a package target.
template <class Base, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<Base>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    Target* m_pPointer;   // 0x10
};

// Tells whether this package data differs from apCompare: another name, or another target.
template <class Base, class Target, const BSFixedString& TypeName>
bool BGSPackageDataPointerTemplate<Base, Target, TypeName>::Compare(const IPackageData* apCompare) const
{
    const BGSNamedPackageData<Base>* pNamed =
        dynamic_cast<const BGSNamedPackageData<Base>*>(apCompare);
    bool bDiffers = pNamed == 0 || ((pNamed->m_name ^ this->m_name) & ~(uintptr_t)3) != 0;
    if (bDiffers << 1)
        return bDiffers;

    const BGSPackageDataPointerTemplate* pOther =
        dynamic_cast<const BGSPackageDataPointerTemplate*>(apCompare);
    if (pOther == 0 || this->m_pPointer->Compare(pOther->m_pPointer))
        return true;
    return false;
}

template class BGSPackageDataPointerTemplate<IPackageData, PackageTarget,
                                             kPackageDataTargetSelectorTypeName>;
}   // namespace f4m_1406ad100

// @f4 0x1406ad1a0
namespace f4m_1406ad1a0 {
extern unsigned char DAT_143734e60[];
extern unsigned char DAT_143735140[];
extern unsigned char DAT_1437351e0[];

__int64 FUN_142936c62(__int64, int, __int64, __int64, int);
bool FUN_140726b70(__int64, __int64);

struct IPackageData;
struct IPackageDataAIWorldLocationHandle;
struct PackageLocation;
struct BSFixedString;

// src: PDB 1.10.155  kPackageDataLocationTypeName
extern const BSFixedString kPackageDataLocationTypeName;

template <class T, class U, const BSFixedString& Name>
struct BGSPackageDataPointerTemplate
{
    bool Compare(const IPackageData* apCompare) const;
};

// src: PDB 1.10.155  BGSNamedPackageData<IPackageDataAIWorldLocationHandle>
struct PackageDataLocation
{
    unsigned char reserved[8];
    const void* vftable;
    PackageLocation* nameAndFlags;
};

// src: PDB 1.10.155  BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>
struct NamedPackageData
{
    unsigned char reserved[0x10];
    const void* vftable;
    PackageLocation* location;
};

// src: PC_PDB_2019 0x1406ad1a0
bool BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::Compare(const IPackageData* apCompare) const
{
    const PackageDataLocation* self = (const PackageDataLocation*)this;
    NamedPackageData* named = (NamedPackageData*)FUN_142936c62(
        (__int64)apCompare, 0, (__int64)DAT_143734e60, (__int64)DAT_1437351e0, 0);
    bool result = named == nullptr
        || (((__int64)named->vftable ^ (__int64)self->vftable) & ~(__int64)3) != 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (!result)
    {
        NamedPackageData* casted = (NamedPackageData*)FUN_142936c62(
            (__int64)apCompare, 0, (__int64)DAT_143734e60, (__int64)DAT_143735140, 0);
        if (casted != nullptr)
        {
            if (FUN_140726b70((__int64)self->nameAndFlags, (__int64)casted->location))
                return true;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            return false;
        }
        return true;
    }
    return result;
}
}   // namespace f4m_1406ad1a0

// @f4 0x1406ad240
namespace f4m_1406ad240 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1406ad240(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1406ad240

// @f4 0x1406ad290
namespace f4m_1406ad290 {
// Does nothing (an empty override or callback).
void FUN_1406ad290()
{
}
}   // namespace f4m_1406ad290

// @f4 0x1406ad2a0
namespace f4m_1406ad2a0 {
// Does nothing (an empty override or callback).
void FUN_1406ad2a0()
{
}
}   // namespace f4m_1406ad2a0

// @f4 0x1406ad2b0
namespace f4m_1406ad2b0 {
// Does nothing (an empty override or callback).
void FUN_1406ad2b0()
{
}
}   // namespace f4m_1406ad2b0

// @f4 0x1406ad2c0
namespace f4m_1406ad2c0 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_143735040[];
extern unsigned char DAT_143734e60[];

void FUN_1406ad2c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142936c62(arg2, 0, reinterpret_cast<uintptr_t>(DAT_143734e60), reinterpret_cast<uintptr_t>(DAT_143735040), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value2;
    return;
}
}   // namespace f4m_1406ad2c0

// @f4 0x1406ad300
namespace f4m_1406ad300 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_143734fa0[];
extern unsigned char DAT_143734e60[];

void FUN_1406ad300(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142936c62(arg2, 0, reinterpret_cast<uintptr_t>(DAT_143734e60), reinterpret_cast<uintptr_t>(DAT_143734fa0), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value2;
    return;
}
}   // namespace f4m_1406ad300

// @f4 0x1406ad340
namespace f4m_1406ad340 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_143734f00[];
extern unsigned char DAT_143734e60[];

void FUN_1406ad340(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142936c62(arg2, 0, reinterpret_cast<uintptr_t>(DAT_143734e60), reinterpret_cast<uintptr_t>(DAT_143734f00), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value2;
    return;
}
}   // namespace f4m_1406ad340

// @f4 0x1406ad380
namespace f4m_1406ad380 {
extern "C" void* DAT_143735240;
extern "C" void* DAT_143734e60;
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void FUN_1407293e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* FUN_141b0efd0(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void* FUN_140729200(void* self);
extern "C" void FUN_1407297d0(void* self, void* ptr);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1406ad380 {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" void FUN_1406ad380(Cls_1406ad380* self, void* obj)
{
    void* casted = FUN_142936c62(obj, nullptr, &DAT_143734e60, &DAT_143735240, 0);
    if (casted == nullptr) {
        return;
    }
    void* rsi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(casted) + 0x10);
    if (rsi == nullptr) {
        return;
    }
    void* rdi = self->ptr10;
    if (rdi != nullptr) {
        FUN_1407293e0(rdi);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
    }
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* rax = FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0);
    void* rbx = nullptr;
    if (rax != nullptr) {
        rbx = FUN_140729200(rax);
    }
    self->ptr10 = rbx;
    FUN_1407297d0(rbx, rsi);
}
}   // namespace f4m_1406ad380

// @f4 0x1406ad480
namespace f4m_1406ad480 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    virtual void vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_143734e60[];
extern unsigned char DAT_143735140[];
extern unsigned char DAT_1438cc980[];
void* FUN_1407264f0(void*);
void FUN_140726960(void*, void*, int);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
Object* FUN_142936c62(void*, int, void*, void*, int);

void FUN_1406ad480(Object2* apArg1, void* apArg2)
{
    Object* result = (Object*)(FUN_142936c62(apArg2, 0, DAT_143734e60, DAT_143735140, 0));
    void* value12 = 0;
    if (result != 0)
    {
        void* value10 = 0;
        void* value11 = result->m18;
        if (value11 != 0)
        {
            void* value4 = value11;
            if (apArg1->m10 != 0)
            {
                void* value2 = value11;
                apArg1->m10->vf0(0 + 1);
                value4 = value2;
            }
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result4 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0);
            void* value8 = 0;
            if (result4 != 0)
            {
                void* result5 = FUN_1407264f0(result4);
                value8 = result5;
            }
            apArg1->m10 = (Object3*)value8;
            FUN_140726960(value8, value4, 0);
            value10 = value8;
            value11 = value4;
        }
        value12 = value10;
    }
}
}   // namespace f4m_1406ad480

// @f4 0x1406ad540
namespace f4m_1406ad540 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void FUN_141b41ca0(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { FUN_141b41ca0(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    virtual ~BGSPackageDataBool();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad540
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataBool, IPackageData>::Create() const;
}   // namespace f4m_1406ad540

// @f4 0x1406ad5c0
namespace f4m_1406ad5c0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void FUN_141b41ca0(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { FUN_141b41ca0(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataFloat : public BGSNamedPackageData<IPackageData> {
public:
    BGSPackageDataFloat() : value(0.0f) {}
    virtual ~BGSPackageDataFloat();
private:
    float value;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad5c0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataFloat, IPackageData>::Create() const;
}   // namespace f4m_1406ad5c0

// @f4 0x1406ad640
namespace f4m_1406ad640 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void FUN_141b41ca0(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { FUN_141b41ca0(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData> {
public:
    BGSPackageDataInt() : value(0) {}
    virtual ~BGSPackageDataInt();
private:
    int value;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad640
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataInt, IPackageData>::Create() const;
}   // namespace f4m_1406ad640

// @f4 0x1406ad6c0
namespace f4m_1406ad6c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7BGSPackageDataLocation@@6B@
extern const void* const DAT_142ceea18[];
// src: RTTI vtable ??_7BGSPackageDataLocation@@6BIPackageData@@@
extern const void* const DAT_142ceea48[];

// BGSPackageDataLocation (src: RTTI), 0x20 bytes
struct BGSPackageDataLocation {
    const void* const* vtable;
    const void* const* vtableIPackageData;
    char unknown10[0x10];
};

// base class constructor
void FUN_1406ab230(BGSPackageDataLocation* object);

// src: RTTI (allocates and constructs a BGSPackageDataLocation)
void* CreateBGSPackageDataLocation()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    BGSPackageDataLocation* object = static_cast<BGSPackageDataLocation*>(FUN_141b0efd0(DAT_1438cc980, sizeof(BGSPackageDataLocation), 0, false));
    if (object) {
        FUN_1406ab230(object);
        object->vtable = DAT_142ceea18;
        object->vtableIPackageData = DAT_142ceea48;
        return &object->vtableIPackageData;
    }
    return 0;
}
}   // namespace f4m_1406ad6c0

// @f4 0x1406ad730
namespace f4m_1406ad730 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class PackageLocation;

class BGSPackageDataLocationWrapper : public IPackageDataAIWorldLocationHandle {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    BGSPackageDataLocationWrapper() : location(0) {}
    virtual ~BGSPackageDataLocationWrapper();
    PackageLocation* location;
};

template<class Base>
class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};

template <class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1406ad730
IPackageData* BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>::Create() const
{
    return new BGSPackageDataLocationWrapper;
}
}   // namespace f4m_1406ad730

// @f4 0x1406ad7a0
namespace f4m_1406ad7a0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void FUN_141b41ca0(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { FUN_141b41ca0(this); }
};

class IPackageData {
public:
    virtual ~IPackageData();
};
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};
class IAITarget : public IAIWorldLocationHandle, public IPackageData {};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataRefOLD : public BGSNamedPackageData<IAITarget> {
public:
    BGSPackageDataRefOLD() : value(0) {}
    virtual ~BGSPackageDataRefOLD();
private:
    unsigned value;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad7a0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>::Create() const;
}   // namespace f4m_1406ad7a0

// @f4 0x1406ad840
namespace f4m_1406ad840 {
struct MemoryManager;

struct PackageTargetSelector
{
    const void* dispatchTable;
    void* target;
    uint32_t targetType;
    uint32_t flags;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142ceebd8[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_1406ab190(PackageTargetSelector* selector);

PackageTargetSelector* FUN_1406ad840()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    PackageTargetSelector* selector = static_cast<PackageTargetSelector*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(PackageTargetSelector), 0, false));
    if (selector)
    {
        FUN_1406ab190(selector);
        selector->dispatchTable = DAT_142ceebd8;
        return selector;
    }
    return 0;
}
}   // namespace f4m_1406ad840

// @f4 0x1406ad8b0
namespace f4m_1406ad8b0 {
struct BSFixedString;
struct IAIWorldLocation;

// Factory creator for world locations; Destroy is the third virtual slot.
struct WorldLocationCreator {
    virtual void ReserveSlot0() = 0;
    virtual void ReserveSlot1() = 0;
    virtual void Destroy(const IAIWorldLocation* aCreatedObject) = 0;
};

void* FUN_140005480(void);
WorldLocationCreator* FUN_140004370(void* aManager, const BSFixedString* aIdentifier);

// BSTCreateFactoryManager<BSFixedString,IAIWorldLocation,16>::Destroy  // src: PDB 1.10.155
void FUN_1406ad8b0(const BSFixedString* arIdentifier, const IAIWorldLocation* apCreatedObject)
{
    void* manager = FUN_140005480();
    WorldLocationCreator* factory = FUN_140004370(manager, arIdentifier);
    if (factory)
        factory->Destroy(apCreatedObject);
}
}   // namespace f4m_1406ad8b0

// @f4 0x1406ad8f0
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad8f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void FUN_1406ad8f0(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad8f0
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad910
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad910 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void FUN_1406ad910(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad910
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad930
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad930 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void FUN_1406ad930(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad930
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad950
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad950 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void FUN_1406ad950(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad950
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad970
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad970 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void FUN_1406ad970(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad970
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad990
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad990 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void FUN_1406ad990(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad990
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad9b0
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
namespace f4m_1406ad9b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
class IPackageData {
public:
    virtual ~IPackageData();
};
#endif

void FUN_1406ad9b0(void*, IPackageData* product)
{
    delete product;
}
}   // namespace f4m_1406ad9b0
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad9d0
namespace f4m_1406ad9d0 {
extern "C" void* FUN_140005480();
extern "C" void* FUN_140004370(void* a, void* b);

extern "C" void FUN_1406ad9d0(void* self)
{
    if (self == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void* (__fastcall *FnB8)(void*);
    void* r = reinterpret_cast<FnB8>(vtable[0xb8 / 8])(self);
    void* a = FUN_140005480();
    void* obj = FUN_140004370(a, r);
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (__fastcall *Fn10)(void*, void*);
        reinterpret_cast<Fn10>(vt[0x10 / 8])(obj, self);
    }
}
}   // namespace f4m_1406ad9d0

// @f4 0x1406ada20
namespace f4m_1406ada20 {
// Returns zero.
int FUN_1406ada20() { return 0; }
}   // namespace f4m_1406ada20

// @f4 0x1406ada30
namespace f4m_1406ada30 {
// Returns zero.
int FUN_1406ada30() { return 0; }
}   // namespace f4m_1406ada30

// @f4 0x1406ada40
namespace f4m_1406ada40 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1406ada40(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1406ada40

// @f4 0x1406adac0
namespace f4m_1406adac0 {
// Does nothing (an empty override or callback).
void FUN_1406adac0()
{
}
}   // namespace f4m_1406adac0

// @f4 0x1406adad0
namespace f4m_1406adad0 {
// Does nothing (an empty override or callback).
void FUN_1406adad0()
{
}
}   // namespace f4m_1406adad0

// @f4 0x1406adae0
namespace f4m_1406adae0 {
// Does nothing (an empty override or callback).
void FUN_1406adae0()
{
}
}   // namespace f4m_1406adae0

// @f4 0x1406adaf0
namespace f4m_1406adaf0 {
struct Part;
void FUN_140729a00(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_1406adaf0();
};

// Hands the part on when there is one.
void Owner::FUN_1406adaf0()
{
    if (part)
        FUN_140729a00(part);
}
}   // namespace f4m_1406adaf0

// @f4 0x1406adb00
namespace f4m_1406adb00 {
struct Part;
void FUN_140726d10(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_1406adb00();
};

// Hands the part on when there is one.
void Owner::FUN_1406adb00()
{
    if (part)
        FUN_140726d10(part);
}
}   // namespace f4m_1406adb00

// @f4 0x1406adb10
namespace f4m_1406adb10 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void FUN_1406ae110();  // vtable slot 6
    virtual void FUN_1406ae120();  // vtable slot 7
    virtual void FUN_1406adf90();  // vtable slot 8
    virtual void FUN_1406adb10();  // vtable slot 9
    virtual bool FUN_1406adfc0();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::FUN_1406adb10()
{
}
}   // namespace f4m_1406adb10

// @f4 0x1406adb20
namespace f4m_1406adb20 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_1406adb20(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_1406adb20

// @f4 0x1406adb40
namespace f4m_1406adb40 {
enum CHUNK_ID {
    CHUNK_CNAM = 0x4d414e43
};

class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, uint32_t aiSize);
    bool NextChunk();
};

class PackageDataInt {
public:
    void* vftable;
    uint64_t unk08;
    int32_t data;

    void FUN_1406adb40(TESFile* apFile);
};

// src: reasoned
void PackageDataInt::FUN_1406adb40(TESFile* apFile) {
    if (apFile->GetTESChunk() == CHUNK_CNAM) {
        struct DataStruct {
            int32_t data;
        } dataStruct;
        memset(&dataStruct, 0, sizeof(dataStruct));
        apFile->GetChunkData(&dataStruct, sizeof(dataStruct));
        apFile->NextChunk();
        this->data = dataStruct.data;
    }
}
}   // namespace f4m_1406adb40

// @f4 0x1406adb90
namespace f4m_1406adb90 {
// src: RTTI BGSPackageDataSaveableTemplate<IPackageData, float, ...>, virtual slot 13
class BGSPackageDataFloatTemplate {
public:
    void* unk00;
    void* unk08;
    float unk10;

    void FUN_1406adb90(void* stream);
};

int FUN_1401316e0(void* stream);
void FUN_140131730(void* stream);
void FUN_1401317f0(void* stream, void* dst, unsigned int size);

// Loads the float value from a 'CNAM' sub-record when the stream is positioned on one.
void BGSPackageDataFloatTemplate::FUN_1406adb90(void* stream)
{
    if (FUN_1401316e0(stream) == 0x4d414e43) {
        float value;
        memset(&value, 0, sizeof(value));
        FUN_1401317f0(stream, &value, sizeof(value));
        FUN_140131730(stream);
        unk10 = value;
    }
}
}   // namespace f4m_1406adb90

// @f4 0x1406adbf0
namespace f4m_1406adbf0 {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool FUN_1406adbf0();  // vtable slot 3
    virtual uint32_t FUN_1406a9ab0();  // vtable slot 6
    virtual bool FUN_1406a9b30();  // vtable slot 8
    virtual void FUN_1406a9b40();  // vtable slot 9
    virtual uint32_t FUN_1406a9b50();  // vtable slot 10
};

// Always answers false for this class.
bool BGSPackageDataRefOLD::FUN_1406adbf0()
{
    return false;
}
}   // namespace f4m_1406adbf0

// @f4 0x1406adc00
namespace f4m_1406adc00 {
struct TESFile;

// Engine string handle: the low bits of the stored pointer are flag bits.
struct BSFixedString {
    uint64_t bits;
};

void FUN_141b41e70(BSFixedString* name, const char* text);

struct NamedPackageRecord {
    uint64_t field_00;
    uint64_t nameHandle;
};

uint32_t FUN_1401316e0(TESFile* file);
void FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void FUN_140131730(TESFile* file);

// Reads the optional name chunk and the flag chunk from a record.
void FUN_1406adc00(NamedPackageRecord* record, TESFile* file) {
    if (FUN_1401316e0(file) == 0x4d414e42) {
        char text[0x104];
        FUN_1401317f0(file, text, 0x104);
        FUN_140131730(file);
        BSFixedString name;
        name.bits = record->nameHandle & 0xfffffffffffffffcull;
        FUN_141b41e70(&name, text);
        record->nameHandle = (record->nameHandle & 3) | name.bits;
    }
    if (FUN_1401316e0(file) == 0x4d414e50) {
        uint32_t enabled = 0;
        FUN_1401317f0(file, &enabled, 4);
        FUN_140131730(file);
        if (enabled != 0) {
            record->nameHandle |= 1;
        } else {
            record->nameHandle &= 0xfffffffffffffffeull;
        }
    }
}
}   // namespace f4m_1406adc00

// @f4 0x1406adce0
namespace f4m_1406adce0 {
struct TESFile;

// Engine string handle: the low bits of the stored pointer are flag bits.
struct BSFixedString {
    uint64_t bits;
};

void FUN_141b41e70(BSFixedString* name, const char* text);

struct NamedPackageRecord {
    uint64_t field_00;
    uint64_t nameHandle;
};

uint32_t FUN_1401316e0(TESFile* file);
void FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void FUN_140131730(TESFile* file);

// Reads the optional name chunk and the flag chunk from a record.
void FUN_1406adce0(NamedPackageRecord* record, TESFile* file) {
    if (FUN_1401316e0(file) == 0x4d414e42) {
        char text[0x104];
        FUN_1401317f0(file, text, 0x104);
        FUN_140131730(file);
        BSFixedString name;
        name.bits = record->nameHandle & 0xfffffffffffffffcull;
        FUN_141b41e70(&name, text);
        record->nameHandle = (record->nameHandle & 3) | name.bits;
    }
    if (FUN_1401316e0(file) == 0x4d414e50) {
        uint32_t enabled = 0;
        FUN_1401317f0(file, &enabled, 4);
        FUN_140131730(file);
        if (enabled != 0) {
            record->nameHandle |= 1;
        } else {
            record->nameHandle &= 0xfffffffffffffffeull;
        }
    }
}
}   // namespace f4m_1406adce0

// @f4 0x1406addc0
namespace f4m_1406addc0 {
struct TESFile;

// Engine string handle: the low bits of the stored pointer are flag bits.
struct BSFixedString {
    uint64_t bits;
};

void FUN_141b41e70(BSFixedString* name, const char* text);

struct NamedPackageRecord {
    uint64_t field_00;
    uint64_t nameHandle;
};

uint32_t FUN_1401316e0(TESFile* file);
void FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void FUN_140131730(TESFile* file);

// Reads the optional name chunk and the flag chunk from a record.
void FUN_1406addc0(NamedPackageRecord* record, TESFile* file) {
    if (FUN_1401316e0(file) == 0x4d414e42) {
        char text[0x104];
        FUN_1401317f0(file, text, 0x104);
        FUN_140131730(file);
        BSFixedString name;
        name.bits = record->nameHandle & 0xfffffffffffffffcull;
        FUN_141b41e70(&name, text);
        record->nameHandle = (record->nameHandle & 3) | name.bits;
    }
    if (FUN_1401316e0(file) == 0x4d414e50) {
        uint32_t enabled = 0;
        FUN_1401317f0(file, &enabled, 4);
        FUN_140131730(file);
        if (enabled != 0) {
            record->nameHandle |= 1;
        } else {
            record->nameHandle &= 0xfffffffffffffffeull;
        }
    }
}
}   // namespace f4m_1406addc0

// @f4 0x1406adea0
namespace f4m_1406adea0 {
extern "C" {
    void FUN_1406adc00(void* param);
}

struct TargetObject {
    const void* vtable;
};

void FUN_1406adea0(void* param_rcx, void* param_rdx) {
    FUN_1406adc00(param_rcx);

    void* rbx = param_rcx;
    void* rdi = param_rdx;

    void* vtable_ptr_addr = (uint8_t*)rbx - 8;
    void* vtable_ptr = *(void**)vtable_ptr_addr;

    typedef void (*VirtualFuncPtr)(void*, void*);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(*(void**)((uintptr_t)vtable_ptr + 0x60));

    func(vtable_ptr_addr, rdi);
}
}   // namespace f4m_1406adea0

// @f4 0x1406aded0
namespace f4m_1406aded0 {
extern "C" {
    void FUN_1406adce0(void* param);
}

struct TargetObject {
    const void* vtable;
};

void FUN_1406aded0(void* param_rcx, void* param_rdx) {
    FUN_1406adce0(param_rcx);

    const void* vtable = *(const void**)((uint8_t*)param_rcx);
    void* param_rbx = param_rdx;

    typedef void (*VirtualFuncPtr)(void*, void*);
    const void** vtable_ptr = (const void**)vtable;
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);

    func(param_rcx, param_rbx);
}
}   // namespace f4m_1406aded0

// @f4 0x1406adf00
namespace f4m_1406adf00 {
extern "C" {
    void FUN_1406adce0(void* param);
}

struct TargetObject {
    const void* vtable;
};

void FUN_1406adf00(void* param_rcx, void* param_rdx) {
    FUN_1406adce0(param_rcx);

    const void* vtable = *(const void**)((uint8_t*)param_rcx);
    void* param_rbx = param_rdx;

    typedef void (*VirtualFuncPtr)(void*, void*);
    const void** vtable_ptr = (const void**)vtable;
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);

    func(param_rcx, param_rbx);
}
}   // namespace f4m_1406adf00

// @f4 0x1406adf30
namespace f4m_1406adf30 {
extern "C" {
    void FUN_1406adce0(void* param);
}

struct TargetObject {
    const void* vtable;
};

void FUN_1406adf30(void* param_rcx, void* param_rdx) {
    FUN_1406adce0(param_rcx);

    const void* vtable = *(const void**)((uint8_t*)param_rcx);
    void* param_rbx = param_rdx;

    typedef void (*VirtualFuncPtr)(void*, void*);
    const void** vtable_ptr = (const void**)vtable;
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);

    func(param_rcx, param_rbx);
}
}   // namespace f4m_1406adf30

// @f4 0x1406adf60
namespace f4m_1406adf60 {
// The sub-object's vtable: slot 4 takes the argument.  src: reasoned name
struct SubVtbl {
    void* m_pad00[4];
    void (*slot4)(void* self, void* pArg);   // +0x20
};

// The sub-object located just before the function's receiver.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVTable;   // +0x00
};

// Prepares the receiver for the update.  src: traced callee
extern "C" void FUN_1406addc0(void* self, void* pArg);

// Runs the update on the owning object.
// src: RTTI (BGSPackageDataPointerTemplate, virtual function slot 2)
void FUN_1406adf60(void* self, void* pArg)
{
    FUN_1406addc0(self, pArg);

    SubObject* pSub = (SubObject*)((char*)self - 8);
    pSub->m_pVTable->slot4(pSub, pArg);
}
}   // namespace f4m_1406adf60

// @f4 0x1406adf90
namespace f4m_1406adf90 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void FUN_1406ae110();  // vtable slot 6
    virtual void FUN_1406ae120();  // vtable slot 7
    virtual void FUN_1406adf90();  // vtable slot 8
    virtual void FUN_1406adb10();  // vtable slot 9
    virtual bool FUN_1406adfc0();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::FUN_1406adf90()
{
}
}   // namespace f4m_1406adf90

// @f4 0x1406adfa0
namespace f4m_1406adfa0 {
// FUN_1406adfa0: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1406adfa0 {
    Handle_1406adfa0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1406adfa0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle_1406adfa0 FUN_1406adfa0();
};

Handle_1406adfa0 Object_1406adfa0::FUN_1406adfa0()
{
    return Handle_1406adfa0(handle);
}
}   // namespace f4m_1406adfa0

// @f4 0x1406adfb0
namespace f4m_1406adfb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_1406adfb0(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1406adfb0

// @f4 0x1406adfc0
namespace f4m_1406adfc0 {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void FUN_1406ae110();  // vtable slot 6
    virtual void FUN_1406ae120();  // vtable slot 7
    virtual void FUN_1406adf90();  // vtable slot 8
    virtual void FUN_1406adb10();  // vtable slot 9
    virtual bool FUN_1406adfc0();  // vtable slot 12
};

// Always answers false for this class.
bool IPackageData::FUN_1406adfc0()
{
    return false;
}
}   // namespace f4m_1406adfc0

// @f4 0x1406adfd0
namespace f4m_1406adfd0 {
class BSFixedString;
extern const BSFixedString DAT_145a02fa8;

class IAITarget;
class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeShift>
class BSUntypedPointerHandle;

template <class Object, class Handle>
class BSPointerHandle;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

template <class Base, class Value, const BSFixedString& TypeName, const Value* DefaultValue>
class BGSPackageDataBasicTemplate;

template <>
class BGSPackageDataBasicTemplate<IAITarget, ReferenceHandle, DAT_145a02fa8, nullptr> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataBasicTemplate<IAITarget, ReferenceHandle, DAT_145a02fa8, nullptr>::GetTypeName() const
{
    return DAT_145a02fa8;
}
}   // namespace f4m_1406adfd0

// @f4 0x1406adfe0
namespace f4m_1406adfe0 {
class BSFixedString;
extern const BSFixedString DAT_145a02fc0;

class IPackageData;
extern const int iPackageDataIntDefault;

template <class Base, class Value, const BSFixedString& TypeName, const Value* DefaultValue>
class BGSPackageDataBasicTemplate;

template <>
class BGSPackageDataBasicTemplate<IPackageData, int, DAT_145a02fc0, &iPackageDataIntDefault> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataBasicTemplate<IPackageData, int, DAT_145a02fc0, &iPackageDataIntDefault>::GetTypeName() const
{
    return DAT_145a02fc0;
}
}   // namespace f4m_1406adfe0

// @f4 0x1406adff0
namespace f4m_1406adff0 {
class BSFixedString;
extern const BSFixedString DAT_145a02fb0;

class IPackageData;
extern const float fPackageDataFloatDefault;

template <class Base, class Value, const BSFixedString& TypeName, const Value* DefaultValue>
class BGSPackageDataBasicTemplate;

template <>
class BGSPackageDataBasicTemplate<IPackageData, float, DAT_145a02fb0, &fPackageDataFloatDefault> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataBasicTemplate<IPackageData, float, DAT_145a02fb0, &fPackageDataFloatDefault>::GetTypeName() const
{
    return DAT_145a02fb0;
}
}   // namespace f4m_1406adff0
