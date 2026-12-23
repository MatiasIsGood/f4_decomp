// src/f4staging/f4blk_141060000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410690f0
namespace f4m_1410690f0 {
extern volatile long DAT_145c08e70;
void FUN_1402f7b50(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct ItemData
{
	char data[0x14];
	ItemData() { FUN_1402f7b50(this, 0, 0); }
};
struct Pair
{
	void* p;
	int i;
	Pair() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	ItemData kData;
	int i24;
	Pair kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterSummon;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410690f0

// @f4 0x1410691f0
namespace f4m_1410691f0 {
extern volatile long DAT_145c08e70;
void FUN_1402f7b50(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct ItemData
{
	char data[0x14];
	ItemData() { FUN_1402f7b50(this, 0, 0); }
};
struct Pair
{
	void* p;
	int i;
	Pair() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	ItemData kData;
	int i24;
	Pair kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterTargetEffect;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410691f0

// @f4 0x1410692f0
namespace f4m_1410692f0 {
extern volatile long DAT_145c08e70;
void FUN_1402f7b50(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct ItemData
{
	char data[0x14];
	ItemData() { FUN_1402f7b50(this, 0, 0); }
};
struct Pair
{
	void* p;
	int i;
	Pair() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	ItemData kData;
	int i24;
	Pair kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff() : i4c(0) {}
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterWard;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410692f0

// @f4 0x141069420
namespace f4m_141069420 {
extern "C" long DAT_145c08e70;

class TESForm;
class TBO_InstanceData;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class CombatInventoryItem : public NiRefObject {
public:
    CombatInventoryItem() : instance(0, 0) {}
    virtual ~CombatInventoryItem();
    BGSObjectInstance instance;
    struct Sub { uint32_t a; uint32_t b; void* c; uint32_t d; uint32_t e; Sub() : b(0), c(0), d(0) {} } sub20;
    uint64_t unk38;
    uint64_t unk40;
};

class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    CombatInventoryItemMagic();
    virtual ~CombatInventoryItemMagic();
    struct Sub48 { uint32_t a; uint32_t b; uint32_t c; Sub48() : b(0), c(0) {} } sub48;
};

// src: PC_PDB_2019 0x141069420
CombatInventoryItemMagic::CombatInventoryItemMagic()
{
}
}   // namespace f4m_141069420

// @f4 0x141069620
namespace f4m_141069620 {
extern volatile long DAT_145c08e70;
void FUN_1402f7b50(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct ItemData
{
	char data[0x14];
	ItemData() { FUN_1402f7b50(this, 0, 0); }
};
struct Pair
{
	void* p;
	int i;
	Pair() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	ItemData kData;
	int i24;
	Pair kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemScroll : public CombatInventoryItem
{
public:
	CombatInventoryItemScroll();
	virtual ~CombatInventoryItemScroll();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)


// src: RTTI
CombatInventoryItemScroll::CombatInventoryItemScroll() : i4c(0)
{
}
}   // namespace f4m_141069620

// @f4 0x141069720
namespace f4m_141069720 {
extern volatile long DAT_145c08e70;
void FUN_1402f7b50(void* apThis, void* apA, void* apB);

class NiRefObject
{
public:
	NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
	virtual ~NiRefObject();
	volatile long m_uiRefCount;
};

struct ItemData
{
	char data[0x14];
	ItemData() { FUN_1402f7b50(this, 0, 0); }
};
struct Pair
{
	void* p;
	int i;
	Pair() : p(0), i(0) {}
};

class CombatInventoryItem : public NiRefObject
{
public:
	CombatInventoryItem() : i24(0) {}
	virtual ~CombatInventoryItem();
	ItemData kData;
	int i24;
	Pair kPair;
};

#pragma pack(push, 4)
class CombatInventoryItemStaff : public CombatInventoryItem
{
public:
	CombatInventoryItemStaff();
	virtual ~CombatInventoryItemStaff();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)


// src: RTTI
CombatInventoryItemStaff::CombatInventoryItemStaff() : i4c(0)
{
}
}   // namespace f4m_141069720

// @f4 0x1410697c0
namespace f4m_1410697c0 {
class MagicItem;

extern volatile long DAT_145c08e70;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterArmor : public CombatMagicCaster
{
public:
    CombatMagicCasterArmor(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterArmor();
};

// src: RTTI
CombatMagicCasterArmor::CombatMagicCasterArmor(CombatInventoryItemMagic* a_item) :
    CombatMagicCaster(a_item)
{
}
}   // namespace f4m_1410697c0

// @f4 0x141069850
namespace f4m_141069850 {
class MagicItem;

extern volatile long DAT_145c08e70;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer_141069850
{
public:
    NiPointer_141069850(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer_141069850<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterBoundItem : public CombatMagicCaster
{
public:
    CombatMagicCasterBoundItem(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterBoundItem();
};

// src: RTTI
CombatMagicCasterBoundItem::CombatMagicCasterBoundItem(CombatInventoryItemMagic* a_item) :
    CombatMagicCaster(a_item)
{
}
}   // namespace f4m_141069850

// @f4 0x1410698e0
namespace f4m_1410698e0 {
class MagicItem;

extern volatile long DAT_145c08e70;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer_1410698e0
{
public:
    NiPointer_1410698e0(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer_1410698e0<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterChameleon : public CombatMagicCaster
{
public:
    CombatMagicCasterChameleon(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterChameleon();
};

// src: RTTI
CombatMagicCasterChameleon::CombatMagicCasterChameleon(CombatInventoryItemMagic* a_item) :
    CombatMagicCaster(a_item)
{
}
}   // namespace f4m_1410698e0

// @f4 0x141069970
namespace f4m_141069970 {
class MagicItem;

extern volatile long DAT_145c08e70;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer_141069970
{
public:
    NiPointer_141069970(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer_141069970<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterCloak : public CombatMagicCaster
{
public:
    CombatMagicCasterCloak(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterCloak();
};

// src: RTTI
CombatMagicCasterCloak::CombatMagicCasterCloak(CombatInventoryItemMagic* a_item) :
    CombatMagicCaster(a_item)
{
}
}   // namespace f4m_141069970

// @f4 0x141069a90
namespace f4m_141069a90 {
class MagicItem;

extern volatile long DAT_145c08e70;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer_141069a90
{
public:
    NiPointer_141069a90(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer_141069a90<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterInvisibility : public CombatMagicCaster
{
public:
    CombatMagicCasterInvisibility(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterInvisibility();
};

// src: RTTI
CombatMagicCasterInvisibility::CombatMagicCasterInvisibility(CombatInventoryItemMagic* a_item) :
    CombatMagicCaster(a_item)
{
}
}   // namespace f4m_141069a90

// @f4 0x141069b20
namespace f4m_141069b20 {
class MagicItem;

extern volatile long DAT_145c08e70;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer_141069b20
{
public:
    NiPointer_141069b20(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer_141069b20<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterLight : public CombatMagicCaster
{
public:
    CombatMagicCasterLight(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterLight();
};

// src: RTTI
CombatMagicCasterLight::CombatMagicCasterLight(CombatInventoryItemMagic* a_item) :
    CombatMagicCaster(a_item)
{
}
}   // namespace f4m_141069b20

// @f4 0x141069c80
namespace f4m_141069c80 {
class MagicItem;

extern volatile long DAT_145c08e70;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer_141069c80
{
public:
    NiPointer_141069c80(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer_141069c80<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterParalyze : public CombatMagicCaster
{
public:
    CombatMagicCasterParalyze(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterParalyze();
};

// src: RTTI
CombatMagicCasterParalyze::CombatMagicCasterParalyze(CombatInventoryItemMagic* a_item) :
    CombatMagicCaster(a_item)
{
}
}   // namespace f4m_141069c80

// @f4 0x141069d40
namespace f4m_141069d40 {
class MagicItem;

extern volatile long DAT_145c08e70;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer_141069d40
{
public:
    NiPointer_141069d40(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer_141069d40<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterScript : public CombatMagicCaster
{
public:
    CombatMagicCasterScript(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterScript();
};

// src: RTTI
CombatMagicCasterScript::CombatMagicCasterScript(CombatInventoryItemMagic* a_item) :
    CombatMagicCaster(a_item)
{
}
}   // namespace f4m_141069d40

// @f4 0x141069dd0
namespace f4m_141069dd0 {
class MagicItem;

extern volatile long DAT_145c08e70;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer_141069dd0
{
public:
    NiPointer_141069dd0(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer_141069dd0<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterStagger : public CombatMagicCaster
{
public:
    CombatMagicCasterStagger(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterStagger();
};

// src: RTTI
CombatMagicCasterStagger::CombatMagicCasterStagger(CombatInventoryItemMagic* a_item) :
    CombatMagicCaster(a_item)
{
}
}   // namespace f4m_141069dd0

// @f4 0x141069e60
namespace f4m_141069e60 {
class MagicItem;

extern volatile long DAT_145c08e70;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer_141069e60
{
public:
    NiPointer_141069e60(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer_141069e60<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterSummon : public CombatMagicCaster
{
public:
    CombatMagicCasterSummon(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterSummon();
};

// src: RTTI
CombatMagicCasterSummon::CombatMagicCasterSummon(CombatInventoryItemMagic* a_item) :
    CombatMagicCaster(a_item)
{
}
}   // namespace f4m_141069e60

// @f4 0x141069ef0
namespace f4m_141069ef0 {
class MagicItem;

extern volatile long DAT_145c08e70;

// src: RTTI
class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer_141069ef0
{
public:
    NiPointer_141069ef0(T* a_object) :
        m_pObject(a_object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI
class CombatInventoryItemMagic : public NiRefObject
{
public:
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual MagicItem* GetMagicItem();
};

// src: RTTI
class CombatMagicCaster : public NiRefObject
{
public:
    CombatMagicCaster(CombatInventoryItemMagic* a_item) :
        inventoryItem(a_item)
    {
        magicItem = inventoryItem->GetMagicItem();
    }
    virtual ~CombatMagicCaster();

    NiPointer_141069ef0<CombatInventoryItemMagic> inventoryItem;  // 10
    MagicItem* magicItem;                               // 18
};

// src: RTTI
class CombatMagicCasterTargetEffect : public CombatMagicCaster
{
public:
    CombatMagicCasterTargetEffect(CombatInventoryItemMagic* a_item);
    virtual ~CombatMagicCasterTargetEffect();
};

// src: RTTI
CombatMagicCasterTargetEffect::CombatMagicCasterTargetEffect(CombatInventoryItemMagic* a_item) :
    CombatMagicCaster(a_item)
{
}
}   // namespace f4m_141069ef0
