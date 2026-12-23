// src/f4staging/f4blk_141060000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410670f0
namespace f4m_1410670f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410670f0

// @f4 0x1410671f0
namespace f4m_1410671f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410671f0

// @f4 0x1410672f0
namespace f4m_1410672f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410672f0

// @f4 0x1410674f0
namespace f4m_1410674f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410674f0

// @f4 0x1410675f0
namespace f4m_1410675f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410675f0

// @f4 0x1410677f0
namespace f4m_1410677f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410677f0

// @f4 0x1410678f0
namespace f4m_1410678f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410678f0

// @f4 0x141067af0
namespace f4m_141067af0 {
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
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141067af0

// @f4 0x141067bf0
namespace f4m_141067bf0 {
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
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141067bf0

// @f4 0x141067cf0
namespace f4m_141067cf0 {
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
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141067cf0

// @f4 0x141067df0
namespace f4m_141067df0 {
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
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141067df0

// @f4 0x141067ef0
namespace f4m_141067ef0 {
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

class CombatMagicCasterScript;

template <class Base, class Caster>
class CombatInventoryItemMagicT : public Base
{
public:
	CombatInventoryItemMagicT();
	virtual ~CombatInventoryItemMagicT();
};

// src: RTTI
template <>
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141067ef0

// @f4 0x141067ff0
namespace f4m_141067ff0 {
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
CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141067ff0
