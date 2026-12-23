// src/f4staging/f4blk_1406b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1406be060
namespace f4m_1406be060 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_1406b88d0(void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_1406be060()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_1406b88d0(result);
    }
}
}   // namespace f4m_1406be060

// @f4 0x1406be0b0
namespace f4m_1406be0b0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() {}
    virtual IProcedureTreeExecState* Create() = 0;
    void* unk08;
    uint32_t unk10;
};

class BGSProcedureTreeStackedExecState : public IProcedureTreeExecState
{
public:
    BGSProcedureTreeStackedExecState()
    {
        unk08 = 0;
        unk10 = 0;
    }
    virtual IProcedureTreeExecState* Create();
};

// Allocates and constructs a stacked execution state.
IProcedureTreeExecState* FUN_1406be0b0()
{
    void* memory = AllocateMemory(sizeof(BGSProcedureTreeStackedExecState));
    return memory ? new (memory) BGSProcedureTreeStackedExecState : 0;
}
}   // namespace f4m_1406be0b0

// @f4 0x1406be110
namespace f4m_1406be110 {
class MemoryManager;
class BGSProcedureUseIdleMarkerExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureUseIdleMarkerExecState* FUN_140709830(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureUseIdleMarkerExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureUseIdleMarkerExecState* BSTDerivedCreator<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x48;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140709830(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406be110

// @f4 0x1406be160
namespace f4m_1406be160 {
class MemoryManager;
class BGSProcedureUseMagicExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureUseMagicExecState* FUN_14070cdd0(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureUseMagicExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureUseMagicExecState* BSTDerivedCreator<BGSProcedureUseMagicExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x60;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14070cdd0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406be160

// @f4 0x1406be1b0
namespace f4m_1406be1b0 {
class MemoryManager;
class BGSProcedureUseWeaponExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureUseWeaponExecState* FUN_1407115c0(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureUseWeaponExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureUseWeaponExecState* BSTDerivedCreator<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x50;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1407115c0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406be1b0

// @f4 0x1406be200
namespace f4m_1406be200 {
// src: RTTI (?$BSTDerivedCreator@VBGSProcedureWaitExecState@@ virtual slot 1)

class BGSProcedureWaitExecState {
public:
    BGSProcedureWaitExecState() : unk08(-1.0f) {}
    virtual ~BGSProcedureWaitExecState() {}

    float unk08;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, void* guard);

BGSProcedureWaitExecState* FUN_1406be200()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = DAT_1438cc980.Allocate(0x10, 0, false);
    if (mem != 0) {
        return new (mem) BGSProcedureWaitExecState();
    }
    return 0;
}
}   // namespace f4m_1406be200

// @f4 0x1406be260
namespace f4m_1406be260 {
class MemoryManager;
class BGSProcedureWanderExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureWanderExecState* FUN_140715090(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureWanderExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureWanderExecState* BSTDerivedCreator<BGSProcedureWanderExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x30;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140715090(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406be260

// @f4 0x1406be2d0
namespace f4m_1406be2d0 {
// src: RTTI (class key)
class IProcedureTreeExecState;

// class key unknown (no RTTI)
class BSFixedString;

// Makes and destroys objects of type T.  src: modding community (Buffout 4 PDB)
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    // src: reasoned (creator slot 1)
    virtual T* CreateImpl() const = 0;
    // src: reasoned (creator slot 2)
    virtual void DestroyImpl(T* object) const = 0;
};

// src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit;

// The creators registered for each key.  src: modding community (Buffout 4 PDB)
template <class Key, class Factory, uint32_t Size, template <class> class Singleton>
class BSTFactoryManager;

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> IProcedureTreeExecStateFactoryManager;

template <>
class BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<IProcedureTreeExecState>* FUN_1406beae0(BSFixedString& key);
};

template <>
class BSTSingletonImplicit<IProcedureTreeExecStateFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static IProcedureTreeExecStateFactoryManager* FUN_1406bf130();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a IProcedureTreeExecState with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<BSFixedString, IProcedureTreeExecState, 256>::Destroy(BSFixedString& key, IProcedureTreeExecState* object)
{
    IBSTCreator<IProcedureTreeExecState>* factory = BSTSingletonImplicit<IProcedureTreeExecStateFactoryManager>::FUN_1406bf130()->FUN_1406beae0(key);
    if (factory) {
        factory->DestroyImpl(object);
    }
}
}   // namespace f4m_1406be2d0

// @f4 0x1406be310
#pragma push_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")
namespace f4m_1406be310 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAIWorldLocation_DESTRUCTOR_DECLARED
#define IAIWorldLocation_DESTRUCTOR_DECLARED
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
#endif

void FUN_1406be310(void*, IAIWorldLocation* product)
{
    delete product;
}
}   // namespace f4m_1406be310
#pragma pop_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")

// @f4 0x1406be330
#pragma push_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")
namespace f4m_1406be330 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAIWorldLocation_DESTRUCTOR_DECLARED
#define IAIWorldLocation_DESTRUCTOR_DECLARED
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
#endif

void FUN_1406be330(void*, IAIWorldLocation* product)
{
    delete product;
}
}   // namespace f4m_1406be330
#pragma pop_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")

// @f4 0x1406be350
#pragma push_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")
namespace f4m_1406be350 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAIWorldLocation_DESTRUCTOR_DECLARED
#define IAIWorldLocation_DESTRUCTOR_DECLARED
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
#endif

void FUN_1406be350(void*, IAIWorldLocation* product)
{
    delete product;
}
}   // namespace f4m_1406be350
#pragma pop_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")

// @f4 0x1406be370
#pragma push_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")
namespace f4m_1406be370 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAIWorldLocation_DESTRUCTOR_DECLARED
#define IAIWorldLocation_DESTRUCTOR_DECLARED
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
};
#endif

void FUN_1406be370(void*, IAIWorldLocation* product)
{
    delete product;
}
}   // namespace f4m_1406be370
#pragma pop_macro("IAIWorldLocation_DESTRUCTOR_DECLARED")

// @f4 0x1406be390
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be390 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be390(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be390
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be3b0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be3b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be3b0(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be3b0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be3d0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be3d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be3d0(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be3d0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be3f0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be3f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be3f0(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be3f0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be410
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be410 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be410(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be410
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be430
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be430 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be430(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be430
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be450
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be450 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be450(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be450
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be470
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be470 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be470(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be470
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be490
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be490 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be490(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be490
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be4b0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be4b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be4b0(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be4b0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be4d0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be4d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be4d0(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be4d0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be4f0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be4f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be4f0(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be4f0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be510
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be510 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be510(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be510
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be530
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be530 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be530(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be530
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be550
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be550 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be550(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be550
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be570
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be570 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be570(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be570
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be590
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be590 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be590(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be590
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be5b0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be5b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be5b0(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be5b0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be5d0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be5d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be5d0(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be5d0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be5f0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be5f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be5f0(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be5f0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be610
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be610 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be610(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be610
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be630
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be630 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be630(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be630
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be650
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be650 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be650(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be650
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be670
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be670 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be670(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be670
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be690
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be690 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be690(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be690
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be6b0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be6b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be6b0(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be6b0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be6d0
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
namespace f4m_1406be6d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
};
#endif

void FUN_1406be6d0(void*, IProcedureTreeItem* product)
{
    delete product;
}
}   // namespace f4m_1406be6d0
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be6f0
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
namespace f4m_1406be6f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
};
#endif

void FUN_1406be6f0(void*, IProcedureTreeItem* product)
{
    delete product;
}
}   // namespace f4m_1406be6f0
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be710
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be710 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be710(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be710
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be730
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
namespace f4m_1406be730 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
};
#endif

void FUN_1406be730(void*, IProcedureTreeItem* product)
{
    delete product;
}
}   // namespace f4m_1406be730
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be750
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be750 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be750(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be750
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be770
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
namespace f4m_1406be770 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
};
#endif

void FUN_1406be770(void*, IProcedureTreeItem* product)
{
    delete product;
}
}   // namespace f4m_1406be770
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be790
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be790 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be790(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be790
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be7b0
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
namespace f4m_1406be7b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
};
#endif

void FUN_1406be7b0(void*, IProcedureTreeItem* product)
{
    delete product;
}
}   // namespace f4m_1406be7b0
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be7d0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be7d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be7d0(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be7d0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be7f0
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be7f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be7f0(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be7f0
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be810
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be810 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be810(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be810
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be830
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be830 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be830(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be830
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be850
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be850 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be850(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be850
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be870
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
namespace f4m_1406be870 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
#endif

void FUN_1406be870(void*, IProcedureTreeExecState* product)
{
    delete product;
}
}   // namespace f4m_1406be870
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be890
namespace f4m_1406be890 {
extern "C" void* FUN_1406bf130();
extern "C" void* FUN_1406beae0(void* self, void* arg);

extern "C" void FUN_1406be890(void* self)
{
    if (self == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void* (__fastcall *Fn28)(void*);
    void* rbx = reinterpret_cast<Fn28>(vtable[5])(self);
    void* rax = FUN_1406bf130();
    void* obj = FUN_1406beae0(rax, rbx);
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (__fastcall *Fn10)(void*, void*);
        reinterpret_cast<Fn10>(vt[2])(obj, self);
    }
}
}   // namespace f4m_1406be890

// @f4 0x1406be920
namespace f4m_1406be920 {
class IProcedureTreeItem;

bool FUN_1406be920(const IProcedureTreeItem*)
{
    return false;
}
}   // namespace f4m_1406be920

// @f4 0x1406be930
namespace f4m_1406be930 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1406be9a0(void*);

void FUN_1406be930(Object* apArg1)
{
    FUN_1406be9a0(&apArg1->m8);
}
}   // namespace f4m_1406be930

// @f4 0x1406be940
namespace f4m_1406be940 {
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

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_1406be940(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1406be940

// @f4 0x1406be9a0
namespace f4m_1406be9a0 {
// FUN_1406be9a0: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 256 entries (field names after CommonLibF4); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool FUN_1406be9a0(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0x1800];
    Entry* entries;
};

bool ScatterTable::FUN_1406be9a0(const uint64_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1406be9a0

// @f4 0x1406bea40
namespace f4m_1406bea40 {
class IProcedureTreeItem;

bool FUN_1406bea40(const IProcedureTreeItem*)
{
    return false;
}
}   // namespace f4m_1406bea40

// @f4 0x1406bea50
namespace f4m_1406bea50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
};

void* FUN_1406bea50(UnkObject* self) {
    return &self->unk14;
}
}   // namespace f4m_1406bea50

// @f4 0x1406bea60
namespace f4m_1406bea60 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void* Get() = 0;  // vtable +0x18
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_1406bea60();
};

// The part's value, or null when there is no part.
void* Owner::FUN_1406bea60()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1406bea60

// @f4 0x1406bea80
namespace f4m_1406bea80 {
class BGSTopicSubtypeUnion;

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual const BGSTopicSubtypeUnion* GetDialogueTopicSelection() const;
};

struct ChildInfo
{
    void* pUnknown00;
    IProcedureTreeExecState* spState;
};

// src: PC_PDB_2019 0x1406bea80
// children array: pointer, capacity, size
class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState
{
public:
    ChildInfo* pChildren;
    unsigned int uiCapacity;
    unsigned int uiUnknown14;
    unsigned int uiSize;
    bool empty() const { return uiSize == 0; }
    ChildInfo* begin() const { return empty() ? 0 : pChildren; }
    ChildInfo* end() const { return empty() ? 0 : pChildren + uiSize; }
    virtual const BGSTopicSubtypeUnion* GetDialogueTopicSelection() const;
};

const BGSTopicSubtypeUnion* BGSProcedureTreeSimultaneousExecState::GetDialogueTopicSelection() const
{
    const BGSTopicSubtypeUnion* r = 0;
    for (ChildInfo* it = begin(), *e = end(); it != e; ++it) {
        if (it->spState) {
            r = it->spState->GetDialogueTopicSelection();
            if (r) break;
        }
    }
    return r;
}
}   // namespace f4m_1406bea80

// @f4 0x1406beae0
namespace f4m_1406beae0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1406beae0 { uint64_t key; void* value; Entry_1406beae0* next; };

struct Table_1406beae0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1406beae0* sentinel;
    uint8_t pad18[0x1800];
    Entry_1406beae0* entries;

    __forceinline Entry_1406beae0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1406beae0* result = 0;
        if (entries) {
            Entry_1406beae0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1406beae0 {
    uint8_t pad0[0x8];
    Table_1406beae0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1406beae0(Owner_1406beae0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1406beae0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1406beae0

// @f4 0x1406beb70
namespace f4m_1406beb70 {
class BGSProcedureTreeBranch;

int FUN_1406beb70(const BGSProcedureTreeBranch*)
{
    return 0;
}
}   // namespace f4m_1406beb70

// @f4 0x1406beb80
namespace f4m_1406beb80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_1406beb80(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_1406beb80

// @f4 0x1406beb90
namespace f4m_1406beb90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1406beb90(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1406beb90

// @f4 0x1406beba0
namespace f4m_1406beba0 {
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void* Get() = 0;  // vtable +0x20
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_1406beba0();
};

// The part's value, or null when there is no part.
void* Owner::FUN_1406beba0()
{
    return part ? part->Get() : 0;
}
}   // namespace f4m_1406beba0

// @f4 0x1406bebc0
namespace f4m_1406bebc0 {
class IProcedureTreeExecState  // src: RTTI
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual IProcedureTreeExecState* Unk04();
};

struct ChildState
{
    void* unk00;
    IProcedureTreeExecState* state;
};

struct ChildStateArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ChildState* begin() { return size == 0 ? 0 : static_cast<ChildState*>(data); }
    ChildState* end() { return size == 0 ? 0 : static_cast<ChildState*>(data) + size; }

};

class BGSProcedureTreeSimultaneousExecState  // src: RTTI
{
public:
    virtual ~BGSProcedureTreeSimultaneousExecState();

    ChildStateArray children;

    IProcedureTreeExecState* FUN_1406bebc0();
};

IProcedureTreeExecState* BGSProcedureTreeSimultaneousExecState::FUN_1406bebc0()
{
    IProcedureTreeExecState* result = 0;
    for (ChildState& child : children)
    {
        if (child.state)
        {
            result = child.state->Unk04();
            if (result)
                break;
        }
    }
    return result;
}
}   // namespace f4m_1406bebc0

// @f4 0x1406bec20
namespace f4m_1406bec20 {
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
ScatterEntry24* FUN_1406bec20(ScatterTable24* table, ScatterEntry24* entries)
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
}   // namespace f4m_1406bec20

// @f4 0x1406bec80
namespace f4m_1406bec80 {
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
ScatterEntry24* FUN_1406bec80(ScatterTable24* table, ScatterEntry24* entries)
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
}   // namespace f4m_1406bec80

// @f4 0x1406bece0
namespace f4m_1406bece0 {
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
ScatterEntry24* FUN_1406bece0(ScatterTable24* table, ScatterEntry24* entries)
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
}   // namespace f4m_1406bece0

// @f4 0x1406bed40
namespace f4m_1406bed40 {
class IProcedureTreeItem;

bool FUN_1406bed40(const IProcedureTreeItem*)
{
    return false;
}
}   // namespace f4m_1406bed40

// @f4 0x1406bed50
namespace f4m_1406bed50 {
extern "C" uint64_t FUN_1406bed50(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1406bed50

// @f4 0x1406bed70
namespace f4m_1406bed70 {
extern "C" uint64_t FUN_1406bed70(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1406bed70

// @f4 0x1406bed90
namespace f4m_1406bed90 {
extern "C" uint64_t FUN_1406bed90(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1406bed90

// @f4 0x1406bedb0
namespace f4m_1406bedb0 {
extern "C" uint64_t FUN_1406bedb0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1406bedb0

// @f4 0x1406bedd0
namespace f4m_1406bedd0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1406bedd0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1406bedd0

// @f4 0x1406bede0
namespace f4m_1406bede0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1406bede0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1406bede0

// @f4 0x1406bedf0
namespace f4m_1406bedf0 {
// src: reasoned name

extern unsigned char DAT_1438ccff0[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bedf0(char* rcx)
{
    return FUN_141b41ed0(DAT_1438ccff0, rcx);
}
}   // namespace f4m_1406bedf0

// @f4 0x1406bee00
namespace f4m_1406bee00 {
// src: reasoned name

extern unsigned char DAT_1438cd008[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bee00(char* rcx)
{
    return FUN_141b41ed0(DAT_1438cd008, rcx);
}
}   // namespace f4m_1406bee00

// @f4 0x1406bee10
namespace f4m_1406bee10 {
// src: reasoned name

extern unsigned char DAT_1458cd030[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bee10(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd030, rcx);
}
}   // namespace f4m_1406bee10

// @f4 0x1406bee20
namespace f4m_1406bee20 {
// src: reasoned name

extern unsigned char DAT_1458cd050[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bee20(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd050, rcx);
}
}   // namespace f4m_1406bee20

// @f4 0x1406bee30
namespace f4m_1406bee30 {
// src: reasoned name

extern unsigned char DAT_145a030a8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bee30(char* rcx)
{
    return FUN_141b41ed0(DAT_145a030a8, rcx);
}
}   // namespace f4m_1406bee30

// @f4 0x1406bee40
namespace f4m_1406bee40 {
// src: reasoned name

extern unsigned char DAT_145a030b8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bee40(char* rcx)
{
    return FUN_141b41ed0(DAT_145a030b8, rcx);
}
}   // namespace f4m_1406bee40

// @f4 0x1406bee50
namespace f4m_1406bee50 {
// src: reasoned name

extern unsigned char DAT_145a030d8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bee50(char* rcx)
{
    return FUN_141b41ed0(DAT_145a030d8, rcx);
}
}   // namespace f4m_1406bee50

// @f4 0x1406bee60
namespace f4m_1406bee60 {
// src: reasoned name

extern unsigned char DAT_145a030c8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bee60(char* rcx)
{
    return FUN_141b41ed0(DAT_145a030c8, rcx);
}
}   // namespace f4m_1406bee60

// @f4 0x1406bee70
namespace f4m_1406bee70 {
// src: reasoned name

extern unsigned char DAT_1458cd120[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bee70(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd120, rcx);
}
}   // namespace f4m_1406bee70

// @f4 0x1406bee80
namespace f4m_1406bee80 {
// src: reasoned name

extern unsigned char DAT_145a030e8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bee80(char* rcx)
{
    return FUN_141b41ed0(DAT_145a030e8, rcx);
}
}   // namespace f4m_1406bee80

// @f4 0x1406bee90
namespace f4m_1406bee90 {
// src: reasoned name

extern unsigned char DAT_145a030f8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bee90(char* rcx)
{
    return FUN_141b41ed0(DAT_145a030f8, rcx);
}
}   // namespace f4m_1406bee90

// @f4 0x1406beea0
namespace f4m_1406beea0 {
// src: reasoned name

extern unsigned char DAT_145a03108[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406beea0(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03108, rcx);
}
}   // namespace f4m_1406beea0

// @f4 0x1406beeb0
namespace f4m_1406beeb0 {
// src: reasoned name

extern unsigned char DAT_145a03118[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406beeb0(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03118, rcx);
}
}   // namespace f4m_1406beeb0

// @f4 0x1406beec0
namespace f4m_1406beec0 {
// src: reasoned name

extern unsigned char DAT_145a03128[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406beec0(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03128, rcx);
}
}   // namespace f4m_1406beec0

// @f4 0x1406beed0
namespace f4m_1406beed0 {
// src: reasoned name

extern unsigned char DAT_145a03140[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406beed0(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03140, rcx);
}
}   // namespace f4m_1406beed0

// @f4 0x1406beee0
namespace f4m_1406beee0 {
// src: reasoned name

extern unsigned char DAT_145a03160[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406beee0(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03160, rcx);
}
}   // namespace f4m_1406beee0

// @f4 0x1406beef0
namespace f4m_1406beef0 {
// src: reasoned name

extern unsigned char DAT_1458cd180[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406beef0(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd180, rcx);
}
}   // namespace f4m_1406beef0

// @f4 0x1406bef00
namespace f4m_1406bef00 {
// src: reasoned name

extern unsigned char DAT_145a03170[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bef00(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03170, rcx);
}
}   // namespace f4m_1406bef00

// @f4 0x1406bef10
namespace f4m_1406bef10 {
// src: reasoned name

extern unsigned char DAT_145a03180[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bef10(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03180, rcx);
}
}   // namespace f4m_1406bef10

// @f4 0x1406bef20
namespace f4m_1406bef20 {
// src: reasoned name

extern unsigned char DAT_145a03190[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bef20(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03190, rcx);
}
}   // namespace f4m_1406bef20

// @f4 0x1406bef30
namespace f4m_1406bef30 {
// src: reasoned name

extern unsigned char DAT_145a031a8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bef30(char* rcx)
{
    return FUN_141b41ed0(DAT_145a031a8, rcx);
}
}   // namespace f4m_1406bef30

// @f4 0x1406bef40
namespace f4m_1406bef40 {
// src: reasoned name

extern unsigned char DAT_145a031b8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bef40(char* rcx)
{
    return FUN_141b41ed0(DAT_145a031b8, rcx);
}
}   // namespace f4m_1406bef40

// @f4 0x1406bef50
namespace f4m_1406bef50 {
// src: reasoned name

extern unsigned char DAT_145a031c8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bef50(char* rcx)
{
    return FUN_141b41ed0(DAT_145a031c8, rcx);
}
}   // namespace f4m_1406bef50

// @f4 0x1406bef60
namespace f4m_1406bef60 {
// src: reasoned name

extern unsigned char DAT_1458cea68[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bef60(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cea68, rcx);
}
}   // namespace f4m_1406bef60

// @f4 0x1406bef70
namespace f4m_1406bef70 {
// src: reasoned name

extern unsigned char DAT_1458ceae8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bef70(char* rcx)
{
    return FUN_141b41ed0(DAT_1458ceae8, rcx);
}
}   // namespace f4m_1406bef70

// @f4 0x1406bef80
namespace f4m_1406bef80 {
// src: reasoned name

extern unsigned char DAT_1459da1c8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bef80(char* rcx)
{
    return FUN_141b41ed0(DAT_1459da1c8, rcx);
}
}   // namespace f4m_1406bef80

// @f4 0x1406bef90
namespace f4m_1406bef90 {
// src: reasoned name

extern unsigned char DAT_145a031e0[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bef90(char* rcx)
{
    return FUN_141b41ed0(DAT_145a031e0, rcx);
}
}   // namespace f4m_1406bef90

// @f4 0x1406befa0
namespace f4m_1406befa0 {
// src: reasoned name

extern unsigned char DAT_145a031f8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406befa0(char* rcx)
{
    return FUN_141b41ed0(DAT_145a031f8, rcx);
}
}   // namespace f4m_1406befa0

// @f4 0x1406befb0
namespace f4m_1406befb0 {
// src: reasoned name

extern unsigned char DAT_1458ceb98[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406befb0(char* rcx)
{
    return FUN_141b41ed0(DAT_1458ceb98, rcx);
}
}   // namespace f4m_1406befb0

// @f4 0x1406befc0
namespace f4m_1406befc0 {
// src: reasoned name

extern unsigned char DAT_1458ceba8[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406befc0(char* rcx)
{
    return FUN_141b41ed0(DAT_1458ceba8, rcx);
}
}   // namespace f4m_1406befc0

// @f4 0x1406befd0
namespace f4m_1406befd0 {
// src: reasoned name

extern unsigned char DAT_1458cd130[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406befd0(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd130, rcx);
}
}   // namespace f4m_1406befd0

// @f4 0x1406befe0
namespace f4m_1406befe0 {
// src: reasoned name

extern unsigned char DAT_1458cd168[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406befe0(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd168, rcx);
}
}   // namespace f4m_1406befe0

// @f4 0x1406beff0
namespace f4m_1406beff0 {
// src: reasoned name

extern unsigned char DAT_1458cd170[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406beff0(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd170, rcx);
}
}   // namespace f4m_1406beff0
