// src/f4staging/f4blk_141060000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410653f0
namespace f4m_1410653f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410653f0

// @f4 0x1410654f0
namespace f4m_1410654f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410654f0

// @f4 0x1410655f0
namespace f4m_1410655f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410655f0

// @f4 0x1410656f0
namespace f4m_1410656f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410656f0

// @f4 0x1410657f0
namespace f4m_1410657f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410657f0

// @f4 0x1410658f0
namespace f4m_1410658f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410658f0

// @f4 0x1410659f0
namespace f4m_1410659f0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_1410659f0

// @f4 0x141065af0
namespace f4m_141065af0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141065af0

// @f4 0x141065bf0
namespace f4m_141065bf0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141065bf0

// @f4 0x141065cf0
namespace f4m_141065cf0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141065cf0

// @f4 0x141065df0
namespace f4m_141065df0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141065df0

// @f4 0x141065ef0
namespace f4m_141065ef0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141065ef0

// @f4 0x141065ff0
namespace f4m_141065ff0 {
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
CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>::CombatInventoryItemMagicT()
{
}
}   // namespace f4m_141065ff0
