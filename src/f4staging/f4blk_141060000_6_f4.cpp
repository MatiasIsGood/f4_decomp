// src/f4staging/f4blk_141060000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410660f0
namespace f4m_1410660f0 {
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
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410660f0

// @f4 0x1410661f0
namespace f4m_1410661f0 {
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
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
	CombatInventoryItemMagic() : i4c(0) {}
	virtual ~CombatInventoryItemMagic();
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410661f0

// @f4 0x1410663f0
namespace f4m_1410663f0 {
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
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterArmor;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410663f0

// @f4 0x1410664f0
namespace f4m_1410664f0 {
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
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterBoundItem;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410664f0

// @f4 0x1410665f0
namespace f4m_1410665f0 {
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
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterChameleon;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410665f0

// @f4 0x1410666f0
namespace f4m_1410666f0 {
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
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterCloak;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410666f0

// @f4 0x1410667f0
namespace f4m_1410667f0 {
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
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterDisarm;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410667f0

// @f4 0x1410668f0
namespace f4m_1410668f0 {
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
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterInvisibility;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410668f0

// @f4 0x1410669f0
namespace f4m_1410669f0 {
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
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterLight;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410669f0

// @f4 0x141066af0
namespace f4m_141066af0 {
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
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterOffensive;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141066af0

// @f4 0x141066bf0
namespace f4m_141066bf0 {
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
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterParalyze;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141066bf0

// @f4 0x141066cf0
namespace f4m_141066cf0 {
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
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterReanimate;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141066cf0

// @f4 0x141066df0
namespace f4m_141066df0 {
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
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterRestore;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141066df0

// @f4 0x141066ff0
namespace f4m_141066ff0 {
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
class CombatInventoryItemPotion : public CombatInventoryItem
{
public:
	CombatInventoryItemPotion() : i4c(0) {}
	virtual ~CombatInventoryItemPotion();
	char pad38[0x14];
	__int64 i4c;
};
#pragma pack(pop)

class CombatMagicCasterStagger;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141066ff0
