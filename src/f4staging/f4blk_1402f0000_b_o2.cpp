// src/f4staging/f4blk_1402f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>

// @f4 0x1402fb090
namespace f4m_1402fb090 {
template <class CharT, int N>
class DynamicMemoryManagementPol
{
};

template <class CharT, int N, template <class, int> class AllocPol>
class BSStringT : public AllocPol<CharT, N>
{
public:
    CharT* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    int32_t SPrintF(const char* apFmt, ...);
};

class ExtraDataList
{
public:
    int16_t GetCount() const;
};

class Projectile
{
public:
    uint8_t pad00[0x260];
    uint64_t uiFlags;

    bool IsDisabled() const { return (uiFlags & 0x200) != 0; }
};

class TESObjectREFR
{
public:
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
    virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
    virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
    virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218();
    virtual void v220(); virtual void v228(); virtual void v230(); virtual void v238();
    virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258();
    virtual void v260(); virtual void v268(); virtual void v270(); virtual void v278();
    virtual void v280(); virtual void v288(); virtual void v290(); virtual void v298();
    virtual void v2a0(); virtual void v2a8(); virtual void v2b0(); virtual void v2b8();
    virtual void v2c0(); virtual void v2c8(); virtual void v2d0(); virtual void v2d8();
    virtual void v2e0(); virtual void v2e8(); virtual void v2f0(); virtual void v2f8();
    virtual void v300(); virtual void v308(); virtual void v310(); virtual void v318();
    virtual void v320(); virtual void v328(); virtual void v330(); virtual void v338();
    virtual void v340(); virtual void v348(); virtual void v350(); virtual void v358();
    virtual void v360(); virtual void v368(); virtual void v370(); virtual void v378();
    virtual void v380(); virtual void v388(); virtual void v390(); virtual void v398();
    virtual void v3a0(); virtual void v3a8(); virtual void v3b0(); virtual void v3b8();
    virtual void v3c0(); virtual void v3c8(); virtual void v3d0(); virtual void v3d8();
    virtual void v3e0(); virtual void v3e8(); virtual void v3f0(); virtual void v3f8();
    virtual void v400(); virtual void v408(); virtual void v410(); virtual void v418();
    virtual void v420(); virtual void v428(); virtual void v430(); virtual void v438();
    virtual void v440(); virtual void v448(); virtual void v450(); virtual void v458();
    virtual void v460(); virtual void v468(); virtual void v470(); virtual void v478();
    virtual void v480(); virtual void v488(); virtual void v490(); virtual void v498();
    virtual void v4a0(); virtual void v4a8(); virtual void v4b0(); virtual void v4b8();
    virtual void v4c0(); virtual void v4c8(); virtual void v4d0(); virtual void v4d8();
    virtual void v4e0(); virtual void v4e8(); virtual void v4f0(); virtual void v4f8();
    virtual void v500(); virtual void v508(); virtual void v510(); virtual void v518();
    virtual void v520(); virtual void v528(); virtual void v530(); virtual void v538();
    virtual void v540(); virtual void v548(); virtual void v550(); virtual void v558();
    virtual void v560(); virtual void v568(); virtual void v570(); virtual void v578();
    virtual void v580(); virtual void v588(); virtual void v590(); virtual void v598();
    virtual void v5a0(); virtual void v5a8();
    virtual Projectile* AsProjectile();

    uint8_t pad08[0xf8];
    ExtraDataList* spExtraList;

    const char* GetDisplayFullName();
    bool IsCrimeToActivate();
};

struct BGSProjectileData
{
    uint32_t uiFlags;
};

class BGSProjectile
{
public:
    virtual ~BGSProjectile();
    uint8_t pad08[0xb8];
    BGSProjectileData Data;

    bool CanBeDisabled() const { return ((Data.uiFlags >> 5) & 1) != 0; }
    bool CanBePickedUp() const { return ((Data.uiFlags >> 6) & 1) != 0; }

    // src: PC_PDB_2019 0x1402fb090
    virtual bool GetActivateText(TESObjectREFR* apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol>& arstrResultString);
};

extern const char* DAT_14372fcf8;
extern const char* DAT_14372fc08;
extern const char* DAT_14372f590;
extern char DAT_142c72c30[];
extern char DAT_142c72c24[];

// src: PC_PDB_2019 0x1402fb090
bool BGSProjectile::GetActivateText(TESObjectREFR* apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol>& arstrResultString)
{
    int32_t iCount = apItemActivated ? apItemActivated->spExtraList->GetCount() : 0;
    Projectile* pProj = apItemActivated->AsProjectile();

    bool bResult = true;
    if (pProj && CanBeDisabled() && !pProj->IsDisabled())
    {
        arstrResultString.SPrintF(DAT_142c72c24, apItemActivated->GetDisplayFullName(), DAT_14372fcf8);
    }
    else if (CanBePickedUp())
    {
        bool bCrime = apItemActivated->IsCrimeToActivate();
        if (iCount > 1)
        {
            arstrResultString.SPrintF(DAT_142c72c30, apItemActivated->GetDisplayFullName(), bCrime ? DAT_14372f590 : DAT_14372fc08, iCount);
        }
        else
        {
            arstrResultString.SPrintF(DAT_142c72c24, apItemActivated->GetDisplayFullName(), bCrime ? DAT_14372f590 : DAT_14372fc08);
        }
    }
    else
    {
        bResult = false;
    }

    return bResult;
}
}   // namespace f4m_1402fb090

// @f4 0x1402fb1a0
namespace f4m_1402fb1a0 {
class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    TESForm* pObject;                   // 0x00
    TBO_InstanceData* pInstanceData;    // 0x08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* GetObject() const { return (T*)pObject; }
    typename T::InstanceData* GetInstanceData() const { return (typename T::InstanceData*)pInstanceData; }
};

struct RangedData_1402fb1a0
{
    char pad00[0x2c];
    uint8_t ucNumProjectiles;           // 0x2c
};

class TESObjectWEAP
{
public:
    struct InstanceData
    {
        char pad00[0x98];
        RangedData_1402fb1a0* pRangedData;  // 0x98
    };

    float GetShotsPerSecond(const InstanceData* apInstanceData) const;

    char pad00[0x198];
    InstanceData weaponData;            // 0x198
};

extern uint8_t DAT_142c7f04c;           // default projectile count

class BGSProjectile
{
public:
    unsigned int GetPreCloneCount(const BGSObjectInstanceT<TESObjectWEAP>& arSourceWeapon);

    char pad00[0xc0];
    uint32_t uiFlags;                   // 0xc0 (BGSProjectileData)
};

// src: PC_PDB_2019 0x1402fb1a0
unsigned int BGSProjectile::GetPreCloneCount(const BGSObjectInstanceT<TESObjectWEAP>& arSourceWeapon)
{
    TESObjectWEAP* weapon = arSourceWeapon.GetObject();
    if (!weapon || (uiFlags & 0x7f0000) == 0x80000)
        return 0;
    TESObjectWEAP::InstanceData* data = arSourceWeapon.GetInstanceData();
    uint8_t numProjectiles = DAT_142c7f04c;
    RangedData_1402fb1a0* ranged = data ? data->pRangedData : 0;
    if (!ranged)
        ranged = weapon->weaponData.pRangedData;
    if (ranged)
        numProjectiles = ranged->ucNumProjectiles;
    unsigned int count = (unsigned int)(int64_t)(weapon->GetShotsPerSecond(data) * (float)numProjectiles);
    if (count > 16)
        return 16;
    return count < 1 ? 1 : count;
}
}   // namespace f4m_1402fb1a0

// @f4 0x1402fb240
namespace f4m_1402fb240 {
struct VirtualTarget_1402fb240 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* argument, uint32_t count, void* tag, uint64_t reserved);
};

struct CallbackHost_1402fb240 {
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
    uint64_t unk80;    
    uint64_t unk88;    
    uint64_t unk90;    
    uint64_t unk98;    
    uint64_t unka0;    
    uint64_t unka8;    
    uint64_t unkb0;    
    uint64_t unkb8;    
    VirtualTarget_1402fb240 unkc0;  
};

struct Node_1402fb240 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
    uint64_t unk30;    
    uint64_t unk38;    
    CallbackHost_1402fb240* unk40;  
    uint64_t unk48;    
    uint64_t unk50;    
    uint64_t unk58;    
    uint64_t unk60;    
    uint64_t unk68;    
    uint64_t unk70;    
    uint64_t unk78;    
    uint64_t unk80;    
    uint64_t unk88;    
    uint64_t unk90;    
    uint64_t unk98;    
    uint64_t unka0;    
};

struct KeySlot_1402fb240 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
};

struct CallArg_1402fb240 {
    uint32_t value;    
    uint32_t reserved; 
    uint8_t flags;     
};

uint32_t FUN_1400fead0(Node_1402fb240* node);
void** FUN_14007a5e0(void* argument);
void FUN_1401376b0(void* target, void* key, CallArg_1402fb240* arg);

void FUN_1402fb240(Node_1402fb240* object, void* argument, uint32_t count, void* tag)
{
    Node_1402fb240* node = object;
    Node_1402fb240* previous = node - 1;
    void* key = previous ? (void*)((KeySlot_1402fb240*)node - 1) : 0;

    CallArg_1402fb240 arg;
    arg.value = FUN_1400fead0(previous);
    arg.reserved = 0;
    arg.flags = (arg.flags & 0xfd) | 0x3d;

    void** manager = FUN_14007a5e0(argument);
    FUN_1401376b0(*manager, key, &arg);

    arg.value = 3;
    arg.reserved = 0;
    arg.flags = (arg.flags & 0xfd) | 0x3d;

    manager = FUN_14007a5e0(argument);
    FUN_1401376b0(*manager, node + 1, &arg);

    CallbackHost_1402fb240* host = node->unk40;
    if (host)
        host->unkc0.unk38(argument, count, tag, 0);
}
}   // namespace f4m_1402fb240

// @f4 0x1402fb340
namespace f4m_1402fb340 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402fb340(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402fb340

// @f4 0x1402fb3c0
namespace f4m_1402fb3c0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402fb3c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402fb3c0

// @f4 0x1402fb450
namespace f4m_1402fb450 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402fb450(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402fb450

// @f4 0x1402fb4a0
namespace f4m_1402fb4a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1402fb4a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402fb4a0

// @f4 0x1402fb520
namespace f4m_1402fb520 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402fb520(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402fb520

// @f4 0x1402fb540
namespace f4m_1402fb540 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402fb540(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402fb540

// @f4 0x1402fb670
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSCollisionLayer_DEFINED")
namespace f4m_1402fb670 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSCollisionLayer_DEFINED
#define F4_FORM_REFERENCE_BGSCollisionLayer_DEFINED
class BGSCollisionLayer : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1402fb670(FormReference<BGSCollisionLayer>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSCollisionLayer*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402fb670
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSCollisionLayer_DEFINED")

// @f4 0x1402fb6f0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectWEAP_DEFINED")
namespace f4m_1402fb6f0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectWEAP_DEFINED
#define F4_FORM_REFERENCE_TESObjectWEAP_DEFINED
class TESObjectWEAP : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1402fb6f0(FormReference<TESObjectWEAP>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESObjectWEAP*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402fb6f0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectWEAP_DEFINED")

// @f4 0x1402fb770
namespace f4m_1402fb770 {
class TESForm;
class BGSProjectile;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSProjectile, 51>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(51, this);
}
}   // namespace f4m_1402fb770

// @f4 0x1402fb7e0
namespace f4m_1402fb7e0 {
class TESForm;
class BGSProjectile;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSProjectile, 51>::~ConcreteFormFactory()
{
    FUN_140151c30(51);
    FUN_140151af0(this);
}
}   // namespace f4m_1402fb7e0

// @f4 0x1402fb840
namespace f4m_1402fb840 {
// Looks up a form by its form ID and casts it to BGSCollisionLayer.

class BGSCollisionLayer : public TESForm
{
public:
    virtual ~BGSCollisionLayer();
};

TESForm* FUN_140152c90(uint32_t formID);

BGSCollisionLayer* FUN_1402fb840(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSCollisionLayer*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1402fb840

// @f4 0x1402fb870
namespace f4m_1402fb870 {
// Looks up a form by its form ID and casts it to TESObjectWEAP.

class TESObjectWEAP : public TESForm
{
public:
    virtual ~TESObjectWEAP();
};

TESForm* FUN_140152c90(uint32_t formID);

TESObjectWEAP* FUN_1402fb870(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<TESObjectWEAP*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1402fb870

// @f4 0x1402fb8d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402fb8d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSProjectile;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSProjectile, 51>* FUN_1402fb8d0(ConcreteFormFactory<BGSProjectile, 51>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSProjectile, 51>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402fb8d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402fb940
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402fb940 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSProjectile;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSProjectile, 51>* FUN_1402fb940(ConcreteFormFactory<BGSProjectile, 51>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSProjectile, 51>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402fb940
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402fb9b0
namespace f4m_1402fb9b0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402f9f80(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402fb9b0(void* object, uint32_t flags)
{
    FUN_1402f9f80(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402fb9b0

// @f4 0x1402fbab0
namespace f4m_1402fbab0 {
class MemoryManager;
class BGSProjectile;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProjectile* FUN_1402f9e20(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSProjectile, static_cast<ENUM_FORM_ID>(51)> {
public:
    virtual BGSProjectile* FUN_1402fbab0();
};

// src: RTTI identifies the form factory specialization.
BGSProjectile* ConcreteFormFactory<BGSProjectile, static_cast<ENUM_FORM_ID>(51)>::FUN_1402fbab0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x188;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1402f9e20(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402fbab0

// @f4 0x1402fbb10
namespace f4m_1402fbb10 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSProjectile factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSProjectileFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x33);
}
}   // namespace f4m_1402fbb10

// @f4 0x1402fbb20
namespace f4m_1402fbb20 {
class BGSProjectileFactory
{
public:
    virtual ~BGSProjectileFactory();
    virtual const char* FUN_1402fbb20() const;

private:
    const char* formName;
};

const char* BGSProjectileFactory::FUN_1402fbb20() const
{
    return formName;
}
}   // namespace f4m_1402fbb20

// @f4 0x1402fbb30
namespace f4m_1402fbb30 {
// Reasoned: bit 1 of the flags at 0xc0.
struct FUN_1402fbb30_Object
{
    bool FUN_1402fbb30() const;
    bool IsBit1() const { return bit1 ? true : false; }

    uint8_t  unk00[0xc0];
    uint32_t bit0 : 1; // 0xc0
    uint32_t bit1 : 1;
    uint32_t unkHigh : 30;
};

bool FUN_1402fbb30_Object::FUN_1402fbb30() const
{
    return IsBit1();
}
}   // namespace f4m_1402fbb30

// @f4 0x1402fbb40
namespace f4m_1402fbb40 {
struct Record_1402fbb40
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    unsigned char unk38;
    unsigned char unk39;
    unsigned char unk3a;
    unsigned char unk3b;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
    unsigned char unk3f;
    unsigned char unk40;
    unsigned char unk41;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char unk46;
    unsigned char unk47;
    unsigned char unk48;
    unsigned char unk49;
    unsigned char unk4a;
    unsigned char unk4b;
    unsigned char unk4c;
    unsigned char unk4d;
    unsigned char unk4e;
    unsigned char unk4f;
    unsigned char unk50;
    unsigned char unk51;
    unsigned char unk52;
    unsigned char unk53;
    unsigned char unk54;
    unsigned char unk55;
    unsigned char unk56;
    unsigned char unk57;
    unsigned char unk58;
    unsigned char unk59;
    unsigned char unk5a;
    unsigned char unk5b;
    unsigned char unk5c;
    unsigned char unk5d;
    unsigned char unk5e;
    unsigned char unk5f;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    unsigned char unk64;
    unsigned char unk65;
    unsigned char unk66;
    unsigned char unk67;
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6a;
    unsigned char unk6b;
    unsigned char unk6c;
    unsigned char unk6d;
    unsigned char unk6e;
    unsigned char unk6f;
    unsigned char unk70;
    unsigned char unk71;
    unsigned char unk72;
    unsigned char unk73;
    unsigned char unk74;
    unsigned char unk75;
    unsigned char unk76;
    unsigned char unk77;
    unsigned char unk78;
    unsigned char unk79;
    unsigned char unk7a;
    unsigned char unk7b;
    unsigned char unk7c;
    unsigned char unk7d;
    unsigned char unk7e;
    unsigned char unk7f;
    unsigned char unk80;
    unsigned char unk81;
    unsigned char unk82;
    unsigned char unk83;
    unsigned char unk84;
    unsigned char unk85;
    unsigned char unk86;
    unsigned char unk87;
    unsigned char unk88;
    unsigned char unk89;
    unsigned char unk8a;
    unsigned char unk8b;
    unsigned char unk8c;
    unsigned char unk8d;
    unsigned char unk8e;
    unsigned char unk8f;
    unsigned char unk90;
    unsigned char unk91;
    unsigned char unk92;
    unsigned char unk93;
    unsigned char unk94;
    unsigned char unk95;
    unsigned char unk96;
    unsigned char unk97;
    unsigned char unk98;
    unsigned char unk99;
    unsigned char unk9a;
    unsigned char unk9b;
    unsigned char unk9c;
    unsigned char unk9d;
    unsigned char unk9e;
    unsigned char unk9f;
    unsigned char unka0;
    unsigned char unka1;
    unsigned char unka2;
    unsigned char unka3;
    unsigned char unka4;
    unsigned char unka5;
    unsigned char unka6;
    unsigned char unka7;
    unsigned char unka8;
    unsigned char unka9;
    unsigned char unkaa;
    unsigned char unkab;
    unsigned char unkac;
    unsigned char unkad;
    unsigned char unkae;
    unsigned char unkaf;
    unsigned char unkb0;
    unsigned char unkb1;
    unsigned char unkb2;
    unsigned char unkb3;
    unsigned char unkb4;
    unsigned char unkb5;
    unsigned char unkb6;
    unsigned char unkb7;
    unsigned char unkb8;
    unsigned char unkb9;
    unsigned char unkba;
    unsigned char unkbb;
    unsigned char unkbc;
    unsigned char unkbd;
    unsigned char unkbe;
    unsigned char unkbf;
    bool flag : 1;
};
bool FUN_1402fbb40(const Record_1402fbb40* record)
{
    return record->flag;
}
}   // namespace f4m_1402fbb40

// @f4 0x1402fbb50
namespace f4m_1402fbb50 {
struct Arg1;
struct Type1_98;
struct Object;
struct Type3_230;

struct Arg1
{
	char pad00[0x98];
	Type1_98* p98;
};

struct Type1_98
{
	char pad00[0x2c];
	unsigned char u2c;
};

struct Object
{
	char pad00[0x230];
	Type3_230* p230;
};

struct Type3_230
{
	char pad00[0x2c];
	unsigned char u2c;
};

extern unsigned char DAT_142c7f04c;

unsigned int FUN_1402fbb50(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	Type1_98* v0 = apArg1->p98;
	if (v0)
	{
	return v0->u2c;
	}
	}
	if (apThis->p230)
	{
	return apThis->p230->u2c;
	}
	return DAT_142c7f04c;
}
}   // namespace f4m_1402fbb50

// @f4 0x1402fbb80
namespace f4m_1402fbb80 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSProjectile factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSProjectileFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1402fbb80

// @f4 0x1402fbb90
namespace f4m_1402fbb90 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402fbb90(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402fbb90

// @f4 0x1402fbba0
namespace f4m_1402fbba0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSProjectile factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_1402fbba0(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(32);
}
}   // namespace f4m_1402fbba0

// @f4 0x1402fbbb0
namespace f4m_1402fbbb0 {
struct Record_1402fbbb0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned int flags;
};
unsigned char FUN_1402fbbb0(const Record_1402fbbb0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 9);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1402fbbb0

// @f4 0x1402fbbc0
namespace f4m_1402fbbc0 {
struct Obj {
    char m_pad[0x180];
    int m_value;
};

int FUN_1402fbbc0(Obj* self) { return self->m_value; }
}   // namespace f4m_1402fbbc0

// @f4 0x1402fbbd0
namespace f4m_1402fbbd0 {
// FUN_1402fbbd0: true when any of the given flag bits is set in the 64-bit flags at offset 0x260.  src: reasoned name (placeholder kept)
bool FUN_1402fbbd0(char* self, uint64_t mask)
{
    return (*(uint64_t*)(self + 0x260) & mask) != 0;
}
}   // namespace f4m_1402fbbd0

// @f4 0x1402fbbe0
namespace f4m_1402fbbe0 {
struct Obj {
    char m_pad_0x0[0x248];
    void* m_value;
};

void* FUN_1402fbbe0(Obj* self) { return self->m_value; }
}   // namespace f4m_1402fbbe0

// @f4 0x1402fbbf0
namespace f4m_1402fbbf0 {
struct UnknownRecord
{
    __int64 unk00;
    __int64 unk08;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 unk30;
    int unk38;
};
int FUN_1402fbbf0(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_1402fbbf0

// @f4 0x1402fbc00
namespace f4m_1402fbc00 {
uintptr_t FUN_1402fbc00(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_1402fbc00

// @f4 0x1402fbc10
namespace f4m_1402fbc10 {
struct Obj {
    char m_pad_0x0[0x12c];
    float m_value;
};

float FUN_1402fbc10(Obj* self) { return self->m_value; }
}   // namespace f4m_1402fbc10

// @f4 0x1402fbc20
namespace f4m_1402fbc20 {
struct Obj {
    char m_pad_0x0[0x1c8];
    void* m_value;
};

void* FUN_1402fbc20(Obj* self) { return self->m_value; }
}   // namespace f4m_1402fbc20

// @f4 0x1402fbc30
namespace f4m_1402fbc30 {
struct Obj {
    char m_pad_0x0[0x210];
    void* m_value;
};

void FUN_1402fbc30(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1402fbc30

// @f4 0x1402fbc40
namespace f4m_1402fbc40 {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void FUN_1402fbc40(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1402fbc40

// @f4 0x1402fbc50
namespace f4m_1402fbc50 {
// addr: 0x1402fbc50
// src: reasoned

struct Mod_1402fbc50
{
    float base;
    uint32_t pad04;
    uint32_t flags;
    int16_t step;
};

float FUN_1402fbc50(const Mod_1402fbc50* mod, float a, float b, uint8_t index)
{
    float value = (float)mod->step * 0.01f * (float)(index ? index - 1 : 0) + mod->base;
    switch ((uint8_t)(mod->flags >> 11) & 3)
    {
    case 0:
        a = value;
        break;
    case 1:
        a += value * b;
        break;
    case 2:
        a += value;
        break;
    }
    return a;
}
}   // namespace f4m_1402fbc50

// @f4 0x1402fbcc0
namespace f4m_1402fbcc0 {
// src: PC_PDB_2019 0x1402fbcc0
// Shared/TESForms/Objects/BGSMod_Property.cpp

// -0.01f and 0.01f: the step is in hundredths per rank
extern const float DAT_142c72c90;
extern const float DAT_142c4b198;

namespace BGSMod
{
    namespace Property
    {
        // src: PC_PDB_2019 (BGSMod::Property::OP, values from the switch)
        enum OP
        {
            OP_SET = 0,
            OP_MUL_ADD = 1,
            OP_ADD = 2
        };

        // src: PC_PDB_2019
        class Mod
        {
        public:
            union DATATYPE
            {
                int iValue;
                float fValue;
                void* pForm;
            };

            int StepValue(int aiValue, int aiBaseValue, unsigned char acRank) const;

            static int RankSteps(unsigned char acRank) { return acRank ? acRank - 1 : 0; }
            int GetSteppedInt(unsigned char acRank) const { return Data.iValue - (int)(sStep * DAT_142c72c90 * RankSteps(acRank)); }
            float GetSteppedFloat(unsigned char acRank) const { return Data.fValue + sStep * DAT_142c4b198 * RankSteps(acRank); }

            DATATYPE Data;               // 00
            unsigned int uiTarget : 11;  // 08
            unsigned int eOp : 2;
            unsigned int eType : 3;
            short sStep;                 // 0c
        };

        int Mod::StepValue(int aiValue, int aiBaseValue, unsigned char acRank) const
        {
            switch ((OP)eOp)
            {
            case OP_SET:
                aiValue = GetSteppedInt(acRank);
                break;
            case OP_MUL_ADD:
                aiValue += (int)(GetSteppedFloat(acRank) * aiBaseValue);
                break;
            case OP_ADD:
                aiValue += GetSteppedInt(acRank);
                break;
            }
            return aiValue;
        }
    }
}
}   // namespace f4m_1402fbcc0

// @f4 0x1402fbdb0
namespace f4m_1402fbdb0 {
// src: PC_PDB_2019 0x1402fbdb0

class BGSMod { public:
  class Property { public:
    class Mod { public:
      int m_bFlag;
      int m_pad;
      unsigned int m_nMode;
      bool StepValue(bool abValue, bool, unsigned char acRank) const;
    };
  };
};

bool BGSMod::Property::Mod::StepValue(bool abValue, bool, unsigned char acRank) const
{
    bool bFlag = (m_bFlag != 0);
    unsigned char nMode = (m_nMode >> 11) & 3;
    switch (nMode)
    {
    case 0:  return bFlag;
    case 1:  abValue &= bFlag; break;
    case 2:  abValue |= bFlag; break;
    default: break;
    }
    return abValue;
}
}   // namespace f4m_1402fbdb0

// @f4 0x1402fbdf0
namespace f4m_1402fbdf0 {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Object_1402fbdf0
{
    BSFixedString name;     // 0x00
    uint32_t flags;         // 0x08

    void FUN_1402fbdf0(const char* string, uint32_t type);
};

void FUN_1402fc3c0(Object_1402fbdf0* self);

void Object_1402fbdf0::FUN_1402fbdf0(const char* string, uint32_t type)
{
    FUN_1402fc3c0(this);
    name = string;
    flags = (flags & 0xffff67ff) | (((type & 3) | 0xc) << 11);
}
}   // namespace f4m_1402fbdf0

// @f4 0x1402fbe50
namespace f4m_1402fbe50 {
extern unsigned int FUN_140152c90(unsigned int value);
unsigned int FUN_1402fbe50(const unsigned int* value)
{
    return FUN_140152c90(*value);
}
}   // namespace f4m_1402fbe50

// @f4 0x1402fbf80
namespace f4m_1402fbf80 {
// src: reasoned name for the form component base and form identifier
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    const void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
};

namespace BSStreamer
{
// src: PC_PDB_2019 0x1402fbf80
class ScrapHeap;

class ScrapAllocator
{
    ScrapHeap* heap;
};

template <class Allocator>
class BaseT
{
public:
    // src: reasoned name for writing the byte representation of a value
    template <class T>
    BaseT& operator<<(T value)
    {
        const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&value);
        for (size_t index = 0; index < sizeof(T); ++index) {
            *cursor = bytes[index];
            ++cursor;
        }
        return *this;
    }

private:
    unsigned char* buffer;
    unsigned char* end;
    unsigned char* cursor;
    Allocator allocator;
};

class ScrapStreamer : public BaseT<ScrapAllocator>
{
};
}

namespace BGSMod
{
namespace Property
{
// src: PC_PDB_2019 0x1402fbf80
class Mod
{
public:
    void Save(BSStreamer::ScrapStreamer& arStream) const;

private:
    // src: reasoned names for the raw payload and its form pointer interpretation
    struct ValueWords
    {
        uint32_t low;
        uint32_t high;
    };

    union DATATYPE
    {
        ValueWords words;
        TESForm* form;
    };

    enum { kForm = 4 };

    mutable DATATYPE Data;
    // src: reasoned name for the packed property fields
    struct PropertyBits
    {
        unsigned int uiTarget : 11;
        unsigned int eOp : 2;
        unsigned int eType : 3;
    } bits;
    short sStep;
};
}
}


// src: PC_PDB_2019 0x1402fbf80
void BGSMod::Property::Mod::Save(BSStreamer::ScrapStreamer& arStream) const
{
    const PropertyBits property = bits;
    TESForm* form = nullptr;
    if (property.eType == kForm) {
        form = Data.form;
        Data.words.low = form ? form->formID : 0;
    }

    const float step = static_cast<float>(sStep) * 0.01f;
    const uint32_t high = Data.words.high;
    const uint32_t low = Data.words.low;
    const unsigned int target = property.uiTarget;
    const unsigned int operation = property.eOp;
    arStream << static_cast<unsigned int>(property.eType) << operation << target << low << high;
    arStream << step;

    if (form) {
        Data.form = form;
    }
}
}   // namespace f4m_1402fbf80
