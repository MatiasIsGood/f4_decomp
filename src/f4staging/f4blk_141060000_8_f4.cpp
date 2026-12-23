// src/f4staging/f4blk_141060000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410680f0
namespace f4m_1410680f0 {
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
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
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
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410680f0

// @f4 0x1410681f0
namespace f4m_1410681f0 {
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
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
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
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410681f0

// @f4 0x1410682f0
namespace f4m_1410682f0 {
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
	CombatInventoryItemScroll() : i4c(0) {}
	virtual ~CombatInventoryItemScroll();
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
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410682f0

// @f4 0x1410683f0
namespace f4m_1410683f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410683f0

// @f4 0x1410684f0
namespace f4m_1410684f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410684f0

// @f4 0x1410685f0
namespace f4m_1410685f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410685f0

// @f4 0x1410686f0
namespace f4m_1410686f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410686f0

// @f4 0x1410687f0
namespace f4m_1410687f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410687f0

// @f4 0x1410688f0
namespace f4m_1410688f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410688f0

// @f4 0x1410689f0
namespace f4m_1410689f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410689f0

// @f4 0x141068bf0
namespace f4m_141068bf0 {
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
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141068bf0

// @f4 0x141068cf0
namespace f4m_141068cf0 {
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
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141068cf0

// @f4 0x141068df0
namespace f4m_141068df0 {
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
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141068df0

// @f4 0x141068ff0
namespace f4m_141068ff0 {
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
CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141068ff0
