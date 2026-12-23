// src/f4staging/f4blk_141070000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14107a010
namespace f4m_14107a010 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61668;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_14107a010(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61668;
        return object;
    }
    return 0;
}


}   // namespace f4m_14107a010

// @f4 0x14107a0c0
namespace f4m_14107a0c0 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d63168;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_14107a0c0(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d63168;
        return object;
    }
    return 0;
}


}   // namespace f4m_14107a0c0

// @f4 0x14107a170
namespace f4m_14107a170 {

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d5c768;
extern char DAT_142d61068;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct WordPair {
    uint32_t first;
    uint32_t second;
};

struct CopiedObject {
    const void* vtable;
    char base_fields[0x30];
    void* field_38;
    uint32_t field_40;
    uint32_t field_44;
    uint32_t field_48;
    WordPair field_4c;
};

void FUN_14104da80(CopiedObject* object, const CopiedObject* source);

// Allocates a 0x58-byte object, copy-constructs it from the source and returns it.
CopiedObject* FUN_14107a170(const CopiedObject* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CopiedObject* object = static_cast<CopiedObject*>(FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false));
    if (object) {
        FUN_14104da80(object, source);
        object->vtable = &DAT_142d5c768;
        object->field_38 = source->field_38;
        object->field_40 = source->field_40;
        object->field_44 = source->field_44;
        object->field_48 = source->field_48;
        object->field_4c = source->field_4c;
        object->vtable = &DAT_142d61068;
        return object;
    }
    return 0;
}


}   // namespace f4m_14107a170

// @f4 0x14107a240
namespace f4m_14107a240 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410653f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410653f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a240

// @f4 0x14107a290
namespace f4m_14107a290 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410654f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410654f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a290

// @f4 0x14107a2e0
namespace f4m_14107a2e0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410655f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410655f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a2e0

// @f4 0x14107a330
namespace f4m_14107a330 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410656f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410656f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a330

// @f4 0x14107a380
namespace f4m_14107a380 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410657f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410657f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a380

// @f4 0x14107a3d0
namespace f4m_14107a3d0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410658f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410658f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a3d0

// @f4 0x14107a420
namespace f4m_14107a420 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410659f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410659f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a420

// @f4 0x14107a470
namespace f4m_14107a470 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141065af0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141065af0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a470

// @f4 0x14107a4c0
namespace f4m_14107a4c0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141065bf0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141065bf0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a4c0

// @f4 0x14107a510
namespace f4m_14107a510 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141065cf0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141065cf0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a510

// @f4 0x14107a560
namespace f4m_14107a560 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141065df0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141065df0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a560

// @f4 0x14107a5b0
namespace f4m_14107a5b0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141065ef0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141065ef0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a5b0

// @f4 0x14107a600
namespace f4m_14107a600 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141065ff0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141065ff0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a600

// @f4 0x14107a650
namespace f4m_14107a650 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410660f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410660f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a650

// @f4 0x14107a6a0
namespace f4m_14107a6a0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410661f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410661f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a6a0

// @f4 0x14107a6f0
namespace f4m_14107a6f0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemMagic;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410662f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410662f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a6f0

// @f4 0x14107a740
namespace f4m_14107a740 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410663f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410663f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a740

// @f4 0x14107a790
namespace f4m_14107a790 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410664f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410664f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a790

// @f4 0x14107a7e0
namespace f4m_14107a7e0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410665f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410665f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a7e0

// @f4 0x14107a830
namespace f4m_14107a830 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410666f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410666f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a830

// @f4 0x14107a880
namespace f4m_14107a880 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410667f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410667f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a880

// @f4 0x14107a8d0
namespace f4m_14107a8d0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410668f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410668f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a8d0

// @f4 0x14107a920
namespace f4m_14107a920 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410669f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410669f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a920

// @f4 0x14107a970
namespace f4m_14107a970 {
struct MemoryManager;
struct OffensivePotionItem;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
OffensivePotionItem* FUN_141066af0(void* storage);

inline void* AllocateCombatItem(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

OffensivePotionItem* FUN_14107a970()
{
    const size_t itemSize = 0x58;
    void* storage = AllocateCombatItem(itemSize);
    return storage ? FUN_141066af0(storage) : 0;
}
}   // namespace f4m_14107a970

// @f4 0x14107a9c0
namespace f4m_14107a9c0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141066bf0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141066bf0(memory);
    }
    return 0;
}
}   // namespace f4m_14107a9c0

// @f4 0x14107aa10
namespace f4m_14107aa10 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141066cf0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141066cf0(memory);
    }
    return 0;
}
}   // namespace f4m_14107aa10

// @f4 0x14107aa60
namespace f4m_14107aa60 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141066df0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141066df0(memory);
    }
    return 0;
}
}   // namespace f4m_14107aa60

// @f4 0x14107aab0
namespace f4m_14107aab0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141066ef0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141066ef0(memory);
    }
    return 0;
}
}   // namespace f4m_14107aab0

// @f4 0x14107ab00
namespace f4m_14107ab00 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterStagger;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141066ff0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141066ff0(memory);
    }
    return 0;
}
}   // namespace f4m_14107ab00

// @f4 0x14107ab50
namespace f4m_14107ab50 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterSummon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410670f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410670f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107ab50

// @f4 0x14107aba0
namespace f4m_14107aba0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterTargetEffect;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410671f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410671f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107aba0

// @f4 0x14107abf0
namespace f4m_14107abf0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemPotion;

class CombatMagicCasterWard;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410672f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410672f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107abf0

// @f4 0x14107ac40
namespace f4m_14107ac40 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterArmor;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410673f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410673f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107ac40

// @f4 0x14107ac90
namespace f4m_14107ac90 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterBoundItem;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410674f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410674f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107ac90

// @f4 0x14107ace0
namespace f4m_14107ace0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterChameleon;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410675f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410675f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107ace0

// @f4 0x14107ad30
namespace f4m_14107ad30 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterCloak;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410676f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410676f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107ad30

// @f4 0x14107ad80
namespace f4m_14107ad80 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterDisarm;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410677f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410677f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107ad80

// @f4 0x14107add0
namespace f4m_14107add0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterInvisibility;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410678f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410678f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107add0

// @f4 0x14107ae20
namespace f4m_14107ae20 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterLight;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410679f0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_1410679f0(memory);
    }
    return 0;
}
}   // namespace f4m_14107ae20

// @f4 0x14107ae70
namespace f4m_14107ae70 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterOffensive;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141067af0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141067af0(memory);
    }
    return 0;
}
}   // namespace f4m_14107ae70

// @f4 0x14107aec0
namespace f4m_14107aec0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterParalyze;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141067bf0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141067bf0(memory);
    }
    return 0;
}
}   // namespace f4m_14107aec0

// @f4 0x14107af10
namespace f4m_14107af10 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterReanimate;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141067cf0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141067cf0(memory);
    }
    return 0;
}
}   // namespace f4m_14107af10

// @f4 0x14107af60
namespace f4m_14107af60 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterRestore;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141067df0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141067df0(memory);
    }
    return 0;
}
}   // namespace f4m_14107af60

// @f4 0x14107afb0
namespace f4m_14107afb0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatInventoryItemScroll;

class CombatMagicCasterScript;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatInventoryItemMagicT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141067ef0(void* memory);  // CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x58, 0, false);
    if (memory) {
        return FUN_141067ef0(memory);
    }
    return 0;
}
}   // namespace f4m_14107afb0
