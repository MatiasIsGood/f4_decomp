// src/f4staging/f4blk_1406a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406ac000
namespace f4m_1406ac000 {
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
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataInt_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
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
}   // namespace f4m_1406ac000

// @f4 0x1406ac050
namespace f4m_1406ac050 {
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
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataLocation_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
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
}   // namespace f4m_1406ac050

// @f4 0x1406ac0a0
namespace f4m_1406ac0a0 {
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
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataLocationWrapper_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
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
}   // namespace f4m_1406ac0a0

// @f4 0x1406ac0f0
namespace f4m_1406ac0f0 {
struct MemoryManager;
class IPackageData;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Creator interface for a record type.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
IBSTCreator<IPackageData>* FUN_1406ac0f0(IBSTCreator<IPackageData>* creator, uint8_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1)
    {
        FreeMemory(creator);
    }
    return creator;
}
}   // namespace f4m_1406ac0f0

// @f4 0x1406ac140
namespace f4m_1406ac140 {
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
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataTargetSelector_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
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
}   // namespace f4m_1406ac140

// @f4 0x1406ac190
namespace f4m_1406ac190 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

extern const void* const DAT_142cee638[];
extern const void* const DAT_142cee6a8[];
extern const void* const DAT_142cee048[];
extern const void* const DAT_142cee0b8[];

struct PackageName
{
    uintptr_t taggedEntry;
};

void FUN_141b41e60(PackageName* name);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct NamedPackage
{
    const void* const* vtable;
    PackageName name;

    void Release()
    {
        vtable = DAT_142cee6a8;
        FUN_141b41e60(&name);
        vtable = DAT_142cee048;
    }
};

struct ReferencePackageData
{
    const void* const* targetVtable;
    NamedPackage package;

    ReferencePackageData* FUN_1406ac190(unsigned int destructionFlags);
};

ReferencePackageData* ReferencePackageData::FUN_1406ac190(unsigned int destructionFlags)
{
    package.name.taggedEntry &= ~uintptr_t(3);
    targetVtable = DAT_142cee638;
    package.Release();
    targetVtable = DAT_142cee0b8;

    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406ac190

// @f4 0x1406ac220
namespace f4m_1406ac220 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();
void FUN_141b41e60(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        FUN_141b41e60(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* FUN_1406ac220(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::FUN_1406ac220(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac220

// @f4 0x1406ac2a0
namespace f4m_1406ac2a0 {
// src: PC_PDB_2019 0x1406ac2a0
// BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::`scalar deleting destructor'

class BSFixedString { public: ~BSFixedString() throw(); };
class MemoryManager {
public: void Deallocate(void*, bool) throw();
protected: static void UpdateInitState(char*, unsigned int*) throw();
friend void* FUN_1406ac2a0(void*, unsigned int);
};
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern "C" char DAT_142cee8d8[];
extern "C" char DAT_142cee908[];
extern "C" char DAT_142cee048[];
extern "C" char DAT_142cee0b8[];

// src: PC_PDB_2019 0x1406ac2a0
void* FUN_1406ac2a0(void* p, unsigned int flags)
{
    *(void**)p = DAT_142cee8d8;
    *(void**)((char*)p + 8) = DAT_142cee908;
    *(unsigned __int64*)((char*)p + 0x10) &= 0xfffffffffffffffcULL;
    ((BSFixedString*)((char*)p + 0x10))->~BSFixedString();
    *(void**)((char*)p + 8) = DAT_142cee048;
    *(void**)p = DAT_142cee0b8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(p, false);
    }
    return p;
}
}   // namespace f4m_1406ac2a0

// @f4 0x1406ac330
namespace f4m_1406ac330 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

extern const void* const DAT_142cee638[];
extern const void* const DAT_142cee6a8[];
extern const void* const DAT_142cee048[];
extern const void* const DAT_142cee0b8[];

struct PackageName
{
    uintptr_t taggedEntry;
};

void FUN_141b41e60(PackageName* name);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct NamedPackage
{
    const void* const* vtable;
    PackageName name;

    void Release()
    {
        vtable = DAT_142cee6a8;
        FUN_141b41e60(&name);
        vtable = DAT_142cee048;
    }
};

struct ReferencePackageData
{
    const void* const* targetVtable;
    NamedPackage package;

    ReferencePackageData* FUN_1406ac330(unsigned int destructionFlags);
};

ReferencePackageData* ReferencePackageData::FUN_1406ac330(unsigned int destructionFlags)
{
    package.name.taggedEntry &= ~uintptr_t(3);
    targetVtable = DAT_142cee638;
    package.Release();
    targetVtable = DAT_142cee0b8;

    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406ac330

// @f4 0x1406ac3c0
namespace f4m_1406ac3c0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();
void FUN_141b41e60(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        FUN_141b41e60(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* FUN_1406ac3c0(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::FUN_1406ac3c0(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac3c0

// @f4 0x1406ac440
namespace f4m_1406ac440 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();
void FUN_141b41e60(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        FUN_141b41e60(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* FUN_1406ac440(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::FUN_1406ac440(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac440

// @f4 0x1406ac4c0
namespace f4m_1406ac4c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1406ab8c0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406ac4c0(void* object, uint32_t flags)
{
    FUN_1406ab8c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ac4c0

// @f4 0x1406ac520
namespace f4m_1406ac520 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1406ab950(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406ac520(void* object, uint32_t flags)
{
    FUN_1406ab950(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406ac520

// @f4 0x1406ac580
namespace f4m_1406ac580 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();
void FUN_141b41e60(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        FUN_141b41e60(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* FUN_1406ac580(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::FUN_1406ac580(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac580

// @f4 0x1406ac600
namespace f4m_1406ac600 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();
void FUN_141b41e60(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        FUN_141b41e60(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* FUN_1406ac600(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::FUN_1406ac600(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac600

// @f4 0x1406ac680
namespace f4m_1406ac680 {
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

// src: RTTI (BSTDerivedCreator<BGSPackageDataBool, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataBool_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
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
}   // namespace f4m_1406ac680

// @f4 0x1406ac6d0
namespace f4m_1406ac6d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeCreator(void* creator)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, creator, false);
}

class IPackageData;

template<class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Product* Create() = 0;

    IBSTCreator* FUN_1406ac6d0(uint32_t flags);
};

template<>
IBSTCreator<IPackageData>* IBSTCreator<IPackageData>::FUN_1406ac6d0(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
        FreeCreator(this);
    return this;
}
}   // namespace f4m_1406ac6d0

// @f4 0x1406ac720
namespace f4m_1406ac720 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeCreator(void* creator)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, creator, false);
}

class IPackageData;

template<class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Product* Create() = 0;

    IBSTCreator* FUN_1406ac720(uint32_t flags);
};

template<>
IBSTCreator<IPackageData>* IBSTCreator<IPackageData>::FUN_1406ac720(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
        FreeCreator(this);
    return this;
}
}   // namespace f4m_1406ac720

// @f4 0x1406ac770
namespace f4m_1406ac770 {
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

// src: RTTI (BSTDerivedCreator<BGSPackageDataLocation, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataLocation_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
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
}   // namespace f4m_1406ac770

// @f4 0x1406ac7c0
namespace f4m_1406ac7c0 {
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

// src: RTTI (BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataLocationWrapper_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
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
}   // namespace f4m_1406ac7c0

// @f4 0x1406ac810
namespace f4m_1406ac810 {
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

// src: RTTI (BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataRefOLD_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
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
}   // namespace f4m_1406ac810

// @f4 0x1406ac860
namespace f4m_1406ac860 {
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

// src: RTTI (BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataTargetSelector_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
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
}   // namespace f4m_1406ac860

// @f4 0x1406ac8b0
namespace f4m_1406ac8b0 {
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

// src: RTTI (IBSTCreator<IPackageData> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IPackageData>* IBSTCreator_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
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
}   // namespace f4m_1406ac8b0

// @f4 0x1406ac900
namespace f4m_1406ac900 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();
void FUN_141b41e60(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        FUN_141b41e60(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* FUN_1406ac900(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::FUN_1406ac900(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac900

// @f4 0x1406ac980
namespace f4m_1406ac980 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();
void FUN_141b41e60(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        FUN_141b41e60(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* FUN_1406ac980(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::FUN_1406ac980(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406ac980

// @f4 0x1406aca00
namespace f4m_1406aca00 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();
void FUN_141b41e60(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        FUN_141b41e60(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* FUN_1406aca00(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::FUN_1406aca00(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace f4m_1406aca00

// @f4 0x1406aca80
namespace f4m_1406aca80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1406ab950(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406aca80(void* object, uint32_t flags)
{
    FUN_1406ab950(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406aca80

// @f4 0x1406acae0
namespace f4m_1406acae0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1406a9fb0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406acae0(void* object, uint32_t flags)
{
    FUN_1406a9fb0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406acae0

// @f4 0x1406acb40
namespace f4m_1406acb40 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

extern const void* const DAT_142cee638[];
extern const void* const DAT_142cee6a8[];
extern const void* const DAT_142cee048[];
extern const void* const DAT_142cee0b8[];

struct PackageName
{
    uintptr_t taggedEntry;
};

void FUN_141b41e60(PackageName* name);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct NamedPackage
{
    const void* const* vtable;
    PackageName name;

    void Release()
    {
        vtable = DAT_142cee6a8;
        FUN_141b41e60(&name);
        vtable = DAT_142cee048;
    }
};

struct ReferencePackageData
{
    const void* const* targetVtable;
    NamedPackage package;

    ReferencePackageData* FUN_1406acb40(unsigned int destructionFlags);
};

ReferencePackageData* ReferencePackageData::FUN_1406acb40(unsigned int destructionFlags)
{
    package.name.taggedEntry &= ~uintptr_t(3);
    targetVtable = DAT_142cee638;
    package.Release();
    targetVtable = DAT_142cee0b8;

    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1406acb40

// @f4 0x1406acbd0
namespace f4m_1406acbd0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1406ab8c0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406acbd0(void* object, uint32_t flags)
{
    FUN_1406ab8c0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406acbd0

// @f4 0x1406acc30
namespace f4m_1406acc30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142cee0b8[];
extern uint8_t DAT_142cee048[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1406acc30(void** self, uint32_t flags) {
    self[1] = DAT_142cee048;
    self[0] = DAT_142cee0b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1406acc30

// @f4 0x1406acc90
namespace f4m_1406acc90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cee0b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406acc90(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cee0b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406acc90

// @f4 0x1406acce0
namespace f4m_1406acce0 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *item, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];
extern "C" char DAT_142cee048;

struct CreatorStub
{
    // src: RTTI vtable ??_7?$IBSTCreator@VMovementMessage@@@@6B@ - restores the creator vtable, then frees the
    // block through the shared pool when the low bit of the flag asks for it.
    void *FUN_1406acce0(unsigned char flag);
};

void *CreatorStub::FUN_1406acce0(unsigned char flag)
{
    *(void **)this = &DAT_142cee048;

    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }

    return this;
}
}   // namespace f4m_1406acce0

// @f4 0x1406acd30
namespace f4m_1406acd30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142cee0b8[];
extern uint8_t DAT_142cee048[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1406acd30(void** self, uint32_t flags) {
    self[1] = DAT_142cee048;
    self[0] = DAT_142cee0b8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1406acd30

// @f4 0x1406acd90
namespace f4m_1406acd90 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407293e0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1406acd90(void* object, uint32_t flags)
{
    FUN_1407293e0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1406acd90

// @f4 0x1406ace00
namespace f4m_1406ace00 {
extern "C" void* DAT_143735100;
extern "C" void* DAT_143734e60;
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* targetType, int flag);

struct Cls_1406ace00 {
    uint8_t unk00[8];
    uint64_t unk08;
};

extern "C" bool FUN_1406ace00(Cls_1406ace00* self, void* obj)
{
    void* result = FUN_142936c62(obj, nullptr, &DAT_143734e60, &DAT_143735100, 0);
    if (result != nullptr) {
        uint64_t v = *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(result) + 0x10);
        v ^= self->unk08;
        if ((v & ~0x3ULL) == 0) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1406ace00

// @f4 0x1406ace60
namespace f4m_1406ace60 {
// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData();
};

// src: RTTI
template <class Base>
class BGSNamedPackageData : public Base
{
public:
    bool FUN_1406ace60(IPackageData* other) const;

    uintptr_t name; // 0x08, low two bits are flags
};

// True unless the other data is a named package data with the same name.
template <>
bool BGSNamedPackageData<IPackageData>::FUN_1406ace60(IPackageData* other) const
{
    BGSNamedPackageData* named = dynamic_cast<BGSNamedPackageData*>(other);
    if (named && ((named->name ^ name) & ~static_cast<uintptr_t>(3)) == 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_1406ace60

// @f4 0x1406acec0
namespace f4m_1406acec0 {
extern "C" void* DAT_1437351e0;
extern "C" void* DAT_143734e60;
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* targetType, int flags);

struct Cls_1406acec0 {
    uint8_t unk00[8];
    uint64_t unk08;
};

extern "C" bool FUN_1406acec0(Cls_1406acec0* self, void* obj)
{
    int flags = 0;
    void* result = FUN_142936c62(obj, nullptr, &DAT_143734e60, &DAT_1437351e0, flags);
    if (result != nullptr) {
        uint64_t v = *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(result) + 0x10);
        v ^= self->unk08;
        if ((v & ~0x3ULL) == 0) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1406acec0

// @f4 0x1406acf20
namespace f4m_1406acf20 {
extern unsigned char DAT_143734e60[];
extern unsigned char DAT_143735040[];
extern unsigned char DAT_143735100[];

// Runtime helper used by dynamic_cast; returns a pointer to the requested subobject.
extern "C" struct PackageView* FUN_142936c62(const void* object, int vfOffset,
                                             const unsigned char* fromType,
                                             const unsigned char* toType,
                                             int isReference);

// Layout of a package datum: AI-world-location and package vtables, name/flags word, value.
struct PackageView {
    void*    locationVftable;  // 0x00
    void*    packageVftable;   // 0x08
    uint64_t nameAndFlags;     // 0x10
    uint32_t data;             // 0x18
};

// Local holder that keeps the comparison result in a register across the branch.
struct CompareResult {
    bool value;
};

// src: PDB 1.10.155  BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,kPackageDataRefTypeName,0>::Compare
struct BGSPackageDataBasicTemplate {
    bool Compare(const void* apCompare);
};

bool BGSPackageDataBasicTemplate::Compare(const void* apCompare)
{
    PackageView* thisView = (PackageView*)this;
    PackageView* named = FUN_142936c62(apCompare, 0, DAT_143734e60, DAT_143735100, 0);
    CompareResult holder;
    holder.value = (named == nullptr) ||
        (((named->nameAndFlags ^ (uint64_t)thisView->packageVftable) & ~3ULL) != 0);
    bool result = holder.value;
    if (!result)
    {
        PackageView* typed = FUN_142936c62(apCompare, 0, DAT_143734e60, DAT_143735040, 0);
        result = (typed == nullptr) || ((uint32_t)thisView->nameAndFlags != typed->data);
    }
    return result;
}
}   // namespace f4m_1406acf20

// @f4 0x1406acfc0
namespace f4m_1406acfc0 {
// src: PC_PDB_2019 (BSFixedString: one pool entry pointer; equal when the entries match, the low two bits aside)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return (((uintptr_t)pData ^ (uintptr_t)arRhs.pData) & ~(uintptr_t)3) == 0; }

    void* pData;
};

// src: PC_PDB_2019 (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
    virtual bool Compare(const IPackageData* apCompare) const;
};

// src: PC_PDB_2019 (BGSNamedPackageData<T>: the name at 0x8)
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual bool Compare(const IPackageData* apCompare) const
    {
        const BGSNamedPackageData* pNamed = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        if (pNamed && pNamed->sName == sName)
            return false;
        return true;
    }

    BSFixedString sName;
};

extern const BSFixedString kPackageDataIntTypeName;
extern const int iPackageDataIntDefault;

// src: PC_PDB_2019 (BGSPackageDataBasicTemplate<T, DataT, TypeName, Default>: the value at 0x10)
template <class T, class DataT, const BSFixedString& TypeName, const DataT* Default>
class BGSPackageDataBasicTemplate : public BGSNamedPackageData<T>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    DataT Data;
};

// Whether the other package data differs from this one (in name, type or value).
// src: PC_PDB_2019 0x1406acfc0
template <class T, class DataT, const BSFixedString& TypeName, const DataT* Default>
bool BGSPackageDataBasicTemplate<T, DataT, TypeName, Default>::Compare(const IPackageData* apCompare) const
{
    const bool bNameDiffers = BGSNamedPackageData<T>::Compare(apCompare);
    bool bDiffers = bNameDiffers;
    if (!bNameDiffers)
    {
        const BGSPackageDataBasicTemplate* pOther = dynamic_cast<const BGSPackageDataBasicTemplate*>(apCompare);
        bDiffers = !pOther || Data != pOther->Data;
    }
    return bDiffers;
}

template class BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>;
}   // namespace f4m_1406acfc0
