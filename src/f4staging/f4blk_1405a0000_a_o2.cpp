// src/f4staging/f4blk_1405a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1405aa0f0
namespace f4m_1405aa0f0 {
struct Object
{
	unsigned int u0;
	unsigned char u4;
};


Object* FUN_1405aa0f0(Object* apThis)
{
	apThis->u0 = 0xffffffff;
	apThis->u4 = 0;
	return apThis;
}
}   // namespace f4m_1405aa0f0

// @f4 0x1405aa110
namespace f4m_1405aa110 {
// A 32-bit value at +0x0 with a flag at +0x4 saying it is set.
struct OptionalInt_1405aa110
{
	int m_value;  // 00
	bool m_set;   // 04

	OptionalInt_1405aa110* FUN_1405aa110(int a_value);
};

// Stores the value, marks it set and returns the object.
OptionalInt_1405aa110* OptionalInt_1405aa110::FUN_1405aa110(int a_value)
{
	m_value = a_value;
	m_set = true;
	return this;
}
}   // namespace f4m_1405aa110

// @f4 0x1405aa220
namespace f4m_1405aa220 {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Appends a copy of the item; nothing happens when the array cannot grow.
    void Add(const T& aItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1) {
            new (&static_cast<T*>(this->data)[uiIndex]) T(aItem);
        }
    }
};

class BSFixedString {
public:
    const char* QString() const;

    const char* pData;
};

class TESFile;

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t GetFormType() const { return cFormType; }

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class BGSAction : public TESForm {};

class TESIdleForm : public TESForm {
public:
    void* pConditions;
    uint64_t uiData;
    void* pChildIdles;
    TESIdleForm* pParentIdle;
    TESIdleForm* pPrevIdle;
    BSFixedString BehaviorGraphName;
    BSFixedString AnimEventName;
    BSFixedString AnimFileName;
};

class IDLE_ANIM_ROOT;

class TESIdleManager {
public:
    void AddLoadedIdle(TESIdleForm* apIdle);
    IDLE_ANIM_ROOT* AddIdleAnimRoot(const char* apBehaviorGraphName);
    void AddIdleForAction(TESIdleForm* apIdle, const BGSAction* apAction, IDLE_ANIM_ROOT* apRoot);

    uint64_t uiSingletonData;
    uint64_t IdleArrayMap[5];
    BSTArray<TESIdleForm*> LoadedIdleArray;
};

enum {
    FORM_TYPE_ACTION = 6
};

// Records a loaded idle; an idle whose parent is an action is filed under that action.
// src: PC_PDB_2019 0x1405aa220
void TESIdleManager::AddLoadedIdle(TESIdleForm* apIdle) {
    if (apIdle) {
        LoadedIdleArray.Add(apIdle);
        uint32_t uiparent = (uint32_t)(uintptr_t)apIdle->pParentIdle;
        TESForm::AddCompileIndex(uiparent, apIdle->GetFile(-1));
        TESForm* pParent = TESForm::GetFormByNumericID(uiparent);
        if (pParent && pParent->GetFormType() == FORM_TYPE_ACTION) {
            AddIdleForAction(apIdle, static_cast<BGSAction*>(pParent),
                             AddIdleAnimRoot(apIdle->BehaviorGraphName.QString()));
            apIdle->pParentIdle = nullptr;
        }
    }
}
}   // namespace f4m_1405aa220

// @f4 0x1405aa300
namespace f4m_1405aa300 {
struct Member1405aa300 {
    uint64_t value;
};
struct Owner1405aa300 {
    uint8_t pad00[0x30];
    Member1405aa300 member;   // 0x30
};
void FUN_1405ac920(Member1405aa300* member, void* const* item);

void FUN_1405aa300(Owner1405aa300* owner, void* item)
{
    FUN_1405ac920(&owner->member, &item);
}
}   // namespace f4m_1405aa300

// @f4 0x1405aa330
namespace f4m_1405aa330 {
struct FUN_1405aa330_Source {
    char unknown0[0x28];
    uint32_t index;
};

struct FUN_1405aa330_Table {
    char unknown0[8];
    void** slots;
    uint32_t unknown10;
    uint32_t size;
    uint32_t used;
};

void FUN_1401e2400(FUN_1405aa330_Table* table, uint32_t size);

// Stores the value in the table slot named by the source's index, growing the table and counting newly used slots.
void FUN_1405aa330(void* unused, void* value, FUN_1405aa330_Source* source, FUN_1405aa330_Table* table)
{
    if (value && source && table) {
        uint32_t index = source->index;
        if (index >= table->size) {
            FUN_1401e2400(table, index + 1);
        }
        if (index >= table->size) {
            table->size = index + 1;
            table->used++;
        } else if (!table->slots[index]) {
            table->used++;
        }
        table->slots[index] = value;
    }
}
}   // namespace f4m_1405aa330

// @f4 0x1405aa550
namespace f4m_1405aa550 {
class TESForm;
struct FormList {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t count;
};
TESForm* FUN_1401e21e0(FormList* list, uint32_t index);

// True when form is one of the list's entries.
bool FUN_1405aa550(void* unused, TESForm* form, FormList* list) {
    bool found = false;
    if (form && list) {
        uint32_t count = list->count;
        for (uint32_t i = 0; i < count && !found; ++i) {
            if (FUN_1401e21e0(list, i) == form) {
                found = true;
            }
        }
    }
    return found;
}
}   // namespace f4m_1405aa550

// @f4 0x1405aa8a0
namespace f4m_1405aa8a0 {
struct TESForm;
struct NiFormArray;
extern "C" TESForm* FUN_1401e21e0(NiFormArray* array, unsigned index);

// A form stored in an idle animation array.
struct TESForm
{
	virtual void Release(int deleteForm) = 0;
};

// An array of forms owned by an idle animation root.
struct NiFormArray
{
	void* vptr;
	TESForm** m_pBase;
	unsigned m_uiReserved;
	unsigned m_uiSize;
	unsigned m_uiESize;

	void ResetCounts()
	{
		m_uiSize = 0;
		m_uiESize = 0;
	}
};

// A root idle entry holds the normal and alternate animation arrays.
struct IDLE_ANIM_ROOT
{
	NiFormArray ActionAnimA;
	NiFormArray ActionAnimB;
};

// A hash bucket entry in the case-insensitive idle array map.
struct NiTMapItem
{
	NiTMapItem* m_pkNext;
	const char* m_key;
	IDLE_ANIM_ROOT* m_val;
};

// The case-insensitive map from animation names to idle roots.
struct BSTCaseInsensitiveStringMap
{
	virtual void UnusedVirtual();
	virtual unsigned KeyToHashIndex(const char* key);

	unsigned m_uiHashSize;
	NiTMapItem** m_ppkHashTable;

	NiTMapItem* First()
	{
		for (unsigned i = 0; i < m_uiHashSize; ++i)
			if (m_ppkHashTable[i])
				return m_ppkHashTable[i];
		return 0;
	}

	IDLE_ANIM_ROOT* Next(NiTMapItem*& position)
	{
		NiTMapItem* node = position;
		IDLE_ANIM_ROOT* value = node->m_val;
		if (node->m_pkNext)
			position = node->m_pkNext;
		else
		{
			unsigned index = KeyToHashIndex(node->m_key) + 1;
			for (; index < m_uiHashSize; ++index)
			{
				position = m_ppkHashTable[index];
				if (position)
					return value;
			}
			position = 0;
		}
		return value;
	}
};

struct TESIdleManager
{
	void* m_unusedBase;
	BSTCaseInsensitiveStringMap IdleArrayMap;
	char m_padding[0x20];
	void DestroyRootIdleArrayForms(); // src: PC_PDB_2019 0x1405aa8a0
};

void TESIdleManager::DestroyRootIdleArrayForms()
{
	NiTMapItem* position = IdleArrayMap.First();
	while (position)
	{
		IDLE_ANIM_ROOT* value = IdleArrayMap.Next(position);
		if (value)
		{
			unsigned count = value->ActionAnimA.m_uiSize;
			for (unsigned i = 0; i < count; ++i)
			{
				TESForm* form = FUN_1401e21e0(&value->ActionAnimA, i);
				if (form)
					form->Release(1);
			}
			for (unsigned j = 0; j < value->ActionAnimA.m_uiSize; ++j)
				value->ActionAnimA.m_pBase[j] = nullptr;
			value->ActionAnimA.ResetCounts();

			unsigned count2 = value->ActionAnimB.m_uiSize;
			for (unsigned k = 0; k < count2; ++k)
			{
				TESForm* form = FUN_1401e21e0(&value->ActionAnimB, k);
				if (form)
					form->Release(1);
			}
			for (unsigned m = 0; m < value->ActionAnimB.m_uiSize; ++m)
				value->ActionAnimB.m_pBase[m] = nullptr;
			value->ActionAnimB.m_uiSize = 0;
			value->ActionAnimB.m_uiESize = 0;
		}
	}
}
}   // namespace f4m_1405aa8a0

// @f4 0x1405aaa20
namespace f4m_1405aaa20 {
struct MemoryManager;
struct NamedEntry;
struct EntryIndex;

struct EntryCatalog
{
    void* vtable;
    EntryIndex* index;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

NamedEntry* FUN_1405aac80(EntryCatalog* catalog, const char* name);
NamedEntry* FUN_1405aa020(void* storage, const char* name);
void FUN_1405ae200(EntryIndex** index, const char* name, NamedEntry* entry);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* AllocateNamedEntry()
{
    const size_t entrySize = 0x48;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, entrySize, 0, false);
}

NamedEntry* FUN_1405aaa20(EntryCatalog* catalog, const char* name)
{
    struct LookupResult { NamedEntry* entry; } result = { 0 };
    if (name && *name)
    {
        if (NamedEntry* existing = FUN_1405aac80(catalog, name))
            return existing;
        if (void* storage = AllocateNamedEntry())
            result.entry = FUN_1405aa020(storage, name);
        FUN_1405ae200(&catalog->index, name, result.entry);
    }
    return result.entry;
}
}   // namespace f4m_1405aaa20

// @f4 0x1405aaac0
namespace f4m_1405aaac0 {
struct Arg1;

struct Member48_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x48];
	Member48_Arg1 k48;
};

unsigned __int64 FUN_141b41fe0(void*);
unsigned int FUN_1405aaa20(unsigned __int64, unsigned __int64);

unsigned int FUN_1405aaac0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (apArg1)
	{
	unsigned __int64 r0 = FUN_141b41fe0(&apArg1->k48);
	unsigned __int64 v0 = r0;
	return FUN_1405aaa20(auiArg0, r0);

	}
	return 0;
}
}   // namespace f4m_1405aaac0

// @f4 0x1405aab00
namespace f4m_1405aab00 {
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* QString() const throw();
    const char* data;
};

class NiAVObject;
class IDLE_ANIM_ROOT;

class TESForm
{
public:
    char pad00[0x1a];
    unsigned char cFormType;      // 0x1a
};

class TESModel
{
public:
    static const char* GetModel(TESForm* apForm) throw();
};

class TESNPC : public TESForm
{
public:
    bool GetRootBehaviorGraphName(BSFixedString& arName) const throw();
};

class TESIdleManager
{
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(TESForm* apForm) const throw();
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* apName) const throw();
private:
    static void GetBehaviorGraphNameFromModelAnd3D(const char* apModel, const NiAVObject* ap3D, BSFixedString& arName) throw();
};

// src: PC_PDB_2019 0x1405aab00
IDLE_ANIM_ROOT* TESIdleManager::GetIdleAnimRoot(TESForm* apForm) const throw()
{
    if (apForm)
    {
        BSFixedString rootname;
        unsigned int type = apForm->cFormType;
        switch (type)
        {
        case 0x2d:
            static_cast<TESNPC*>(apForm)->GetRootBehaviorGraphName(rootname);
            break;
        case 0x51:
            rootname = *reinterpret_cast<BSFixedString*>(reinterpret_cast<char*>(apForm) + 0x48);
            break;
        default:
            GetBehaviorGraphNameFromModelAnd3D(TESModel::GetModel(apForm), 0, rootname);
            break;
        }
        return GetIdleAnimRoot(rootname.QString());
    }
    return 0;
}
}   // namespace f4m_1405aab00

// @f4 0x1405aabb0
namespace f4m_1405aabb0 {
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* QString() const throw();
    const char* data;
};

class NiAVObject;
class IDLE_ANIM_ROOT;

class TESForm
{
public:
    virtual ~TESForm() throw();
    char pad08[0x12];
    unsigned char cFormType;      // 0x1a
};

class TESModel
{
public:
    static const char* GetModel(TESForm* apForm) throw();
};

class TESNPC : public TESForm
{
public:
    bool GetRootBehaviorGraphName(BSFixedString& arName) const throw();
};

class BehaviorForm_1405aabb0 : public TESForm
{
public:
    char pad1b[0x40 - 0x1b];
    BSFixedString behaviorGraphName;   // 0x48
};

struct OBJ_REFR
{
    char pad00[0x20];
    TESForm* pBaseForm;           // 0x20
    char pad28[8];
};

class TESObjectREFR : public TESForm
{
public:
    virtual void vf1() throw();
    virtual void vf2() throw();
    virtual void vf3() throw();
    virtual void vf4() throw();
    virtual void vf5() throw();
    virtual void vf6() throw();
    virtual void vf7() throw();
    virtual void vf8() throw();
    virtual void vf9() throw();
    virtual void vf10() throw();
    virtual void vf11() throw();
    virtual void vf12() throw();
    virtual void vf13() throw();
    virtual void vf14() throw();
    virtual void vf15() throw();
    virtual void vf16() throw();
    virtual void vf17() throw();
    virtual void vf18() throw();
    virtual void vf19() throw();
    virtual void vf20() throw();
    virtual void vf21() throw();
    virtual void vf22() throw();
    virtual void vf23() throw();
    virtual void vf24() throw();
    virtual void vf25() throw();
    virtual void vf26() throw();
    virtual void vf27() throw();
    virtual void vf28() throw();
    virtual void vf29() throw();
    virtual void vf30() throw();
    virtual void vf31() throw();
    virtual void vf32() throw();
    virtual void vf33() throw();
    virtual void vf34() throw();
    virtual void vf35() throw();
    virtual void vf36() throw();
    virtual void vf37() throw();
    virtual void vf38() throw();
    virtual void vf39() throw();
    virtual void vf40() throw();
    virtual void vf41() throw();
    virtual void vf42() throw();
    virtual void vf43() throw();
    virtual void vf44() throw();
    virtual void vf45() throw();
    virtual void vf46() throw();
    virtual void vf47() throw();
    virtual void vf48() throw();
    virtual void vf49() throw();
    virtual void vf50() throw();
    virtual void vf51() throw();
    virtual void vf52() throw();
    virtual void vf53() throw();
    virtual void vf54() throw();
    virtual void vf55() throw();
    virtual void vf56() throw();
    virtual void vf57() throw();
    virtual void vf58() throw();
    virtual void vf59() throw();
    virtual void vf60() throw();
    virtual void vf61() throw();
    virtual void vf62() throw();
    virtual void vf63() throw();
    virtual void vf64() throw();
    virtual void vf65() throw();
    virtual void vf66() throw();
    virtual void vf67() throw();
    virtual void vf68() throw();
    virtual void vf69() throw();
    virtual void vf70() throw();
    virtual void vf71() throw();
    virtual void vf72() throw();
    virtual void vf73() throw();
    virtual void vf74() throw();
    virtual void vf75() throw();
    virtual void vf76() throw();
    virtual void vf77() throw();
    virtual void vf78() throw();
    virtual void vf79() throw();
    virtual void vf80() throw();
    virtual void vf81() throw();
    virtual void vf82() throw();
    virtual void vf83() throw();
    virtual void vf84() throw();
    virtual void vf85() throw();
    virtual void vf86() throw();
    virtual void vf87() throw();
    virtual void vf88() throw();
    virtual void vf89() throw();
    virtual void vf90() throw();
    virtual void vf91() throw();
    virtual void vf92() throw();
    virtual void vf93() throw();
    virtual void vf94() throw();
    virtual void vf95() throw();
    virtual void vf96() throw();
    virtual void vf97() throw();
    virtual void vf98() throw();
    virtual void vf99() throw();
    virtual void vf100() throw();
    virtual void vf101() throw();
    virtual void vf102() throw();
    virtual void vf103() throw();
    virtual void vf104() throw();
    virtual void vf105() throw();
    virtual void vf106() throw();
    virtual void vf107() throw();
    virtual void vf108() throw();
    virtual void vf109() throw();
    virtual void vf110() throw();
    virtual void vf111() throw();
    virtual void vf112() throw();
    virtual void vf113() throw();
    virtual void vf114() throw();
    virtual void vf115() throw();
    virtual void vf116() throw();
    virtual void vf117() throw();
    virtual void vf118() throw();
    virtual void vf119() throw();
    virtual void vf120() throw();
    virtual void vf121() throw();
    virtual void vf122() throw();
    virtual void vf123() throw();
    virtual void vf124() throw();
    virtual void vf125() throw();
    virtual void vf126() throw();
    virtual void vf127() throw();
    virtual void vf128() throw();
    virtual void vf129() throw();
    virtual void vf130() throw();
    virtual void vf131() throw();
    virtual void vf132() throw();
    virtual void vf133() throw();
    virtual void vf134() throw();
    virtual void vf135() throw();
    virtual void vf136() throw();
    virtual void vf137() throw();
    virtual void vf138() throw();
    virtual void vf139() throw();
    virtual NiAVObject* Get3D() const throw();   // 0x460
    virtual void vg141() throw();
    virtual void vg142() throw();
    virtual void vg143() throw();
    virtual void vg144() throw();
    virtual void vg145() throw();
    virtual void vg146() throw();
    virtual void vg147() throw();
    virtual void vg148() throw();
    virtual void vg149() throw();
    virtual void SetBehaviorGraphName(const BSFixedString& arName) throw();  // 0x4b0

    char pad_1b[0xc0 - 0x1b - 0x8 + 0x8 - 0x8 + 0x0];
    OBJ_REFR data;                // 0xc0
};

class TESIdleManager
{
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const TESObjectREFR& arObjectToFindRoot) const throw();
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* apName) const throw();
private:
    static void GetBehaviorGraphNameFromModelAnd3D(const char* apModel, const NiAVObject* ap3D, BSFixedString& arName) throw();
};

// src: PC_PDB_2019 0x1405aabb0
IDLE_ANIM_ROOT* TESIdleManager::GetIdleAnimRoot(const TESObjectREFR& arObjectToFindRoot) const throw()
{
    BSFixedString rootname;
    TESObjectREFR& ref = const_cast<TESObjectREFR&>(arObjectToFindRoot);
    TESForm* pBase = ref.data.pBaseForm;
    NiAVObject* p3D = ref.Get3D();
    unsigned int type = pBase->cFormType;
    switch (type)
    {
    case 0x2d:
        static_cast<TESNPC*>(pBase)->GetRootBehaviorGraphName(rootname);
        break;
    case 0x51:
        rootname = static_cast<BehaviorForm_1405aabb0*>(pBase)->behaviorGraphName;
        break;
    default:
        GetBehaviorGraphNameFromModelAnd3D(TESModel::GetModel(pBase), p3D, rootname);
        break;
    }
    ref.SetBehaviorGraphName(rootname);
    return GetIdleAnimRoot(rootname.QString());
}
}   // namespace f4m_1405aabb0

// @f4 0x1405aac80
namespace f4m_1405aac80 {
class IDLE_ANIM_ROOT;

// src: Gamebryo (NiTMapItem)
template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

// src: Gamebryo (NiTMapBase: hashing and key comparison are virtual)
template <class TKEY, class TVAL>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashCode(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    bool GetAt(TKEY key, TVAL& val) const
    {
        const unsigned int uiIndex = KeyToHashCode(key);
        for (NiTMapItem<TKEY, TVAL>* pkItem = m_ppkHashTable[uiIndex]; pkItem; pkItem = pkItem->m_pkNext)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
        }
        return false;
    }

    unsigned int m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
    unsigned int m_uiCount;
};

// src: PC_PDB_2019 (BSTCaseInsensitiveStringMap<T>: a string-keyed NiTMap)
template <class T>
class BSTCaseInsensitiveStringMap : public NiTMapBase<const char*, T>
{
};

// src: PC_PDB_2019 (BSTSingletonSDM base; only its size is needed here)
struct BSTSingletonSDMBase
{
    char cSingletonData[8];
};

// src: PC_PDB_2019 (TESIdleManager, 72 bytes: IdleArrayMap at 0x8)
class TESIdleManager : public BSTSingletonSDMBase
{
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* apBehaviorGraphName) const;

    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> IdleArrayMap;   // 0x08
};

// The idle root of a behavior graph name, or null for an empty name or an unknown one.
// src: PC_PDB_2019 0x1405aac80
IDLE_ANIM_ROOT* TESIdleManager::GetIdleAnimRoot(const char* apBehaviorGraphName) const
{
    IDLE_ANIM_ROOT* pRoot = 0;
    if (apBehaviorGraphName && *apBehaviorGraphName)
        IdleArrayMap.GetAt(apBehaviorGraphName, pRoot);
    return pRoot;
}
}   // namespace f4m_1405aac80

// @f4 0x1405aaee0
namespace f4m_1405aaee0 {
class TESForm;

// src: PC_PDB_2019 layout (size 0x20, base NiTLargePrimitiveArray<TESForm*>); contents not used here
class NiFormArray
{
public:
    char pad00[0x20];
};

struct IDLE_ANIM_ROOT
{
    char pad00[0x20];
    NiFormArray LooseIdleArray;         // 0x20
};

template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;               // 0x00
    TKEY m_key;                         // 0x08
    TVAL m_val;                         // 0x10
};

template <class TKEY, class TVAL>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    bool GetAt(TKEY key, TVAL& val) const
    {
        uint32_t uiIndex = KeyToHashIndex(key);
        NiTMapItem<TKEY, TVAL>* pkItem = m_ppkHashTable[uiIndex];
        while (pkItem)
        {
            if (IsKeysEqual(key, pkItem->m_key))
            {
                val = pkItem->m_val;
                return true;
            }
            pkItem = pkItem->m_pkNext;
        }
        return false;
    }

protected:
    virtual uint32_t KeyToHashIndex(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    uint32_t m_uiHashSize;                      // 0x08
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;    // 0x10
    uint32_t m_uiCount;                         // 0x18
};

template <class T>
class BSTCaseInsensitiveStringMap : public NiTMapBase<const char*, T>
{
public:
    bool m_bCopy;                       // 0x20
};

class TESIdleManager
{
public:
    NiFormArray* GetLooseIdleArray(const char* apBehaviorGraphName) const;

    char pad00[0x08];
    BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*> IdleArrayMap;     // 0x08
    char pad30[0x18];                                               // 0x30 LoadedIdleArray
};

// src: PC_PDB_2019 0x1405aaee0
NiFormArray* TESIdleManager::GetLooseIdleArray(const char* apBehaviorGraphName) const
{
    NiFormArray* pResult = 0;
    if (apBehaviorGraphName && *apBehaviorGraphName)
    {
        IDLE_ANIM_ROOT* pRoot = 0;
        if (IdleArrayMap.GetAt(apBehaviorGraphName, pRoot) && pRoot)
            pResult = &pRoot->LooseIdleArray;
    }
    return pResult;
}
}   // namespace f4m_1405aaee0

// @f4 0x1405aaf80
namespace f4m_1405aaf80 {
void* FUN_1405aab00(void* self);

// Returns the entry sitting past the header of the object found for the
// given side, or null when there is none.
void* FUN_1405aaf80(void* self, void* other)
{
    void* result = NULL;

    if (other != NULL) {
        void* found = FUN_1405aab00(self);
        if (found != NULL) {
            result = static_cast<char*>(found) + 0x20;
        }
    }

    return result;
}
}   // namespace f4m_1405aaf80

// @f4 0x1405aafb0
namespace f4m_1405aafb0 {
class TESForm;

template <class T>
class NiTLargePrimitiveArray
{
public:
    virtual ~NiTLargePrimitiveArray();

    T FUN_1401e21e0(uint32_t index) const;

    void SetAt(uint32_t index, T element)
    {
        if (index >= size)
        {
            size = index + 1;
            if (element != 0)
                ++usedCount;
        }
        else if (element != 0)
        {
            if (base[index] == 0)
                ++usedCount;
        }
        else if (base[index] != 0)
        {
            --usedCount;
        }
        base[index] = element;
    }

    T* base;
    uint32_t maxSize;
    uint32_t size;
    uint32_t usedCount;
    uint32_t growBy;
};

struct FormListMap
{
    NiTLargePrimitiveArray<TESForm*>* FUN_1405aab00(TESForm* form);
    void FUN_1405aafb0(TESForm* form);
};

void FormListMap::FUN_1405aafb0(TESForm* form)
{
    if (form)
    {
        NiTLargePrimitiveArray<TESForm*>* list = FUN_1405aab00(form);
        if (list)
        {
            uint32_t count = list->size;
            for (uint32_t i = 0; i < count; ++i)
            {
                if (list->FUN_1401e21e0(i) == form)
                    list->SetAt(i, 0);
            }
        }
    }
}
}   // namespace f4m_1405aafb0
