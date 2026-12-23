// src/f4staging/f4blk_140310000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"

// @f4 0x14031e050
namespace f4m_14031e050 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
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

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool FUN_14031d180(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void FUN_14031dd20();  // grows the table
    void FUN_14031e050(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::FUN_14031e050(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!FUN_14031d180(entries, hash, key, value, flag))
        FUN_14031dd20();
}
}   // namespace f4m_14031e050

// @f4 0x14031e180
namespace f4m_14031e180 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14031e180(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14031e180

// @f4 0x14031e1d0
namespace f4m_14031e1d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14031e1d0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14031e1d0

// @f4 0x14031e250
namespace f4m_14031e250 {
extern "C" void FUN_140324310(void* self);
extern "C" void FUN_14015b610(void* self);
extern "C" void FUN_140153d70(void* self, bool flag);
extern "C" void* DAT_142c78b28;
extern "C" void* DAT_142c78e68;

struct TESLevSpell_14031e250 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x4d];
    void* vtable68;
};

extern "C" TESLevSpell_14031e250* FUN_14031e250(TESLevSpell_14031e250* self)
{
    FUN_140324310(self);
    FUN_14015b610(&self->vtable68);
    self->vtable = &DAT_142c78b28;
    self->vtable68 = &DAT_142c78e68;
    self->unk1a = 0x55;
    FUN_140153d70(self, true);
    return self;
}
}   // namespace f4m_14031e250

// @f4 0x14031e2b0
namespace f4m_14031e2b0 {
struct Object
{
	void** pVtable;
	char pad08[0x60];
	void** pVtable68;
};
extern void* DAT_142c78b28[];
extern void* DAT_142c78e68[];
void FUN_140152220(Object* apThis);
void FUN_14015b640(void* apThis);
void FUN_140324400(Object* apThis);

void FUN_14031e2b0(Object* apThis)
{
	apThis->pVtable = DAT_142c78b28;
	apThis->pVtable68 = DAT_142c78e68;
	FUN_140152220(apThis);
	FUN_14015b640(&apThis->pVtable68);
	FUN_140324400(apThis);
}
}   // namespace f4m_14031e2b0

// @f4 0x14031e770
namespace f4m_14031e770 {
class SpellItem : public TESForm {
public:
	virtual ~SpellItem();
};

class TESLevSpell;

// src: PC_PDB_2019 0x14031e770
class TESLevSpell {
public:
	SpellItem* GetLeveledSpell(int aeSchool, short asLevel);
};

void FUN_14031ee00(TESLevSpell* self, int aeSchool, short asLevel, TESForm** presultForm, short* pLevel, bool abFlag);

SpellItem* TESLevSpell::GetLeveledSpell(int aeSchool, short asLevel)
{
	TESForm* presultForm = nullptr;
	short scount;
	FUN_14031ee00(this, aeSchool, asLevel, &presultForm, &scount, true);
	if (presultForm)
		return dynamic_cast<SpellItem*>(presultForm);
	return nullptr;
}
}   // namespace f4m_14031e770

// @f4 0x14031e7d0
namespace f4m_14031e7d0 {
// src: PC_PDB_2019 0x14031e7d0

class SpellItem : public TESForm
{
public:
    virtual ~SpellItem();
};

class TESGlobal;
struct ContainerItemExtra;

struct LEVELED_OBJECT
{
    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
};

class TESLeveledList : public BaseFormComponent
{
public:
    bool GetUseAll();

    TESGlobal* pChanceGlobal;
    void* pKeywordChanceA;
    LEVELED_OBJECT* pLeveledListA;
    LEVELED_OBJECT** pScriptAddedListA;
    unsigned char ucScriptListCount;
    unsigned char ucBaseListCount;
    unsigned char cChanceNone;
    unsigned char cLLFlags;
    unsigned char cMaxUseAllCount;
};

class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject();
    char padBoundObject[0x48];
};

namespace MagicSystem
{
    enum School
    {
        kSchoolNone = 0
    };
}

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void* FUN_141b0efd0(void* aPool, unsigned int aSize, unsigned int aAlign, bool aClear);
extern void FUN_141b0f450(void* aBuffer, void* aFence);

class TESLevSpell : public TESBoundObject, public TESLeveledList
{
public:
    virtual ~TESLevSpell();
    BSSimpleList<SpellItem*>* GetLeveledSpells(MagicSystem::School aeSchool, short asLevel);

private:
    void CalculateCurrentForm(MagicSystem::School aeSchool, unsigned short asLevel, TESForm*& arOutForm, unsigned short& arLevel, bool abUseAll);
};

BSSimpleList<SpellItem*>* TESLevSpell::GetLeveledSpells(MagicSystem::School aeSchool, short asLevel)
{
    BSSimpleList<SpellItem*>* pResult = nullptr;

    if (GetUseAll())
    {
        LEVELED_OBJECT* pLeveledList = pLeveledListA;
        if (pLeveledList != nullptr)
        {
            for (unsigned char ucIndex = 0; ucIndex < ucBaseListCount; ++ucIndex)
            {
                    LEVELED_OBJECT* pEntry = &pLeveledList[ucIndex];
                    SpellItem* pSpell = nullptr;
                    TESLevSpell* pSubList;
                    TESForm* pCurrentForm;
                    unsigned short usLevel;

                    if (pResult == nullptr)
                    {
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        void* pMemory = FUN_141b0efd0(DAT_1438cc980, 0x10, 0, false);
                        if (pMemory != nullptr)
                        {
                            pResult = (BSSimpleList<SpellItem*>*)pMemory;
                            pResult->m_item = nullptr;
                            pResult->m_pkNext = nullptr;
                        }
                        else
                        {
                            pResult = nullptr;
                        }
                    }

                    pSpell = dynamic_cast<SpellItem*>(pEntry->pForm);
                    if (pSpell != nullptr)
                    {
                        if (pResult->m_item != nullptr)
                        {
                            if (DAT_1438cce00 != 2)
                                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                            void* pMemory = FUN_141b0efd0(DAT_1438cc980, 0x10, 0, false);
                            BSSimpleList<SpellItem*>* pNewNode;
                            if (pMemory != nullptr)
                            {
                                pNewNode = (BSSimpleList<SpellItem*>*)pMemory;
                                pNewNode->m_item = pResult->m_item;
                                pNewNode->m_pkNext = nullptr;
                            }
                            else
                            {
                                pNewNode = nullptr;
                            }
                            pNewNode->m_pkNext = pResult->m_pkNext;
                            pResult->m_pkNext = pNewNode;
                            pResult->m_item = pSpell;
                        }
                        else
                        {
                            pResult->m_item = pSpell;
                        }
                    }
                    else
                    {
                        pSubList = dynamic_cast<TESLevSpell*>(pEntry->pForm);
                        if (pSubList != nullptr)
                        {
                            pCurrentForm = nullptr;
                            pSubList->CalculateCurrentForm(aeSchool, (unsigned short)asLevel, pCurrentForm, usLevel, true);
                            if (pCurrentForm != nullptr)
                            {
                                pSpell = dynamic_cast<SpellItem*>(pCurrentForm);
                                if (pSpell != nullptr)
                                {
                                    if (pResult->m_item != nullptr)
                                    {
                                        if (DAT_1438cce00 != 2)
                                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                                        void* pMemory = FUN_141b0efd0(DAT_1438cc980, 0x10, 0, false);
                                        BSSimpleList<SpellItem*>* pNewNode;
                                        if (pMemory != nullptr)
                                        {
                                            pNewNode = (BSSimpleList<SpellItem*>*)pMemory;
                                            pNewNode->m_item = pResult->m_item;
                                            pNewNode->m_pkNext = nullptr;
                                        }
                                        else
                                        {
                                            pNewNode = nullptr;
                                        }
                                        pNewNode->m_pkNext = pResult->m_pkNext;
                                        pResult->m_pkNext = pNewNode;
                                        pResult->m_item = pSpell;
                                    }
                                    else
                                    {
                                        pResult->m_item = pSpell;
                                    }
                                }
                            }
                        }
                    }

            }
        }
    }
    else
    {
        TESForm* pCurrentForm = nullptr;
        unsigned short usLevel;
        CalculateCurrentForm(aeSchool, (unsigned short)asLevel, pCurrentForm, usLevel, true);

        if (pCurrentForm != nullptr)
        {
            SpellItem* pSpell = dynamic_cast<SpellItem*>(pCurrentForm);
            if (pSpell != nullptr)
            {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                void* pMemory = FUN_141b0efd0(DAT_1438cc980, 0x10, 0, false);
                if (pMemory != nullptr)
                {
                    pResult = (BSSimpleList<SpellItem*>*)pMemory;
                    pResult->m_item = nullptr;
                    pResult->m_pkNext = nullptr;
                }
                else
                {
                    pResult = nullptr;
                }

                if (pResult->m_item != nullptr)
                {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    void* pMemory2 = FUN_141b0efd0(DAT_1438cc980, 0x10, 0, false);
                    BSSimpleList<SpellItem*>* pNewNode = (BSSimpleList<SpellItem*>*)pMemory2;
                    if (pNewNode != nullptr)
                    {
                        pNewNode->m_item = pResult->m_item;
                        pNewNode->m_pkNext = nullptr;
                    }
                    pNewNode->m_pkNext = pResult->m_pkNext;
                    pResult->m_pkNext = pNewNode;
                    pResult->m_item = pSpell;
                }
                else
                {
                    pResult->m_item = pSpell;
                }
            }
        }
    }

    return pResult;
}
}   // namespace f4m_14031e7d0

// @f4 0x14031eb20
namespace f4m_14031eb20 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__int64 FUN_14031e7d0(__int64, int, int);
void FUN_14031f430(__int64);
__int64 FUN_141b0efd0(__int64, int, int, int);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);

__int64 FUN_14031eb20(__int64 a0)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    unsigned int v1012;
    unsigned int v1013;
    unsigned int v1014;
    __int64 v1015;
    __int64 v1020;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    unsigned int v1047;
    __int64 v1048;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    unsigned int v1079;
    __int64 v1080;
    unsigned int v1081;
    unsigned int v1082;
    __int64 v1087;
    __int64 v1096;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1115;
    __int64 v1116;
    __int64 v1130;
    unsigned int v1131;
    __int64 v1132;
    __int64 v1146;
    __int64 v1160;
    __int64 v1161;
    __int64 v1175;
    unsigned int v1176;
    __int64 v1177;
    __int64 v1194;
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (__int64)((__int64)(a0));
    v1011 = (unsigned int)((unsigned int)(v1009));
    v1012 = (unsigned int)((unsigned int)(v1009));
    do {
        v1013 = (unsigned int)((unsigned int)0);
        v1014 = (unsigned int)(v1012);
        v1015 = (__int64)(v1010);
        v1020 = (__int64)FUN_14031e7d0((__int64)(v1015), (int)((int)(v1014)), (int)((int)(v1013)));
        v1029 = (__int64)(v1020);
        v1030 = (__int64)(v1020);
        if (v1020 != (__int64)0) {
            do {
                v1031 = (__int64)(*(__int64*)((char*)(v1029)));
                if (v1031 != (__int64)0) {
                    bool notFound;
                    if (v1011 == (__int64)0) {
                        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                            v1032 = (__int64)((__int64)DAT_1438cce00);
                            v1033 = (__int64)((__int64)DAT_1438cc980);
                            FUN_141b0f450((__int64)(v1033), (__int64)(v1032));
                        }
                        v1047 = (unsigned int)((unsigned int)0);
                        v1048 = (__int64)((__int64)DAT_1438cc980);
                        v1049 = (unsigned int)((unsigned int)0);
                        v1050 = (unsigned int)(v1047 + (unsigned int)16);
                        v1020 = (__int64)FUN_141b0efd0((__int64)(v1048), (int)((int)(v1050)), (int)((int)(v1049)), (int)((int)(v1047)));
                        v1011 = (__int64)(v1020);
                        if (v1020 != (__int64)0) {
                            *(__int64*)((char*)(v1020)) = (__int64)(v1009);
                            *(__int64*)((char*)(v1020) + 8) = (__int64)(v1009);
                        } else {
                            v1011 = (__int64)(v1009);
                        }
                        notFound = true;
                    } else {
                        v1063 = (__int64)(v1011);
                        L14031ebd0:;
                        if ((__int64)*(__int64*)((char*)(v1063)) != v1031) {
                            v1063 = (__int64)(*(__int64*)((char*)(v1063) + 8));
                            if (v1063 != (__int64)0) goto L14031ebd0;
                        }
                        notFound = (v1063 == (__int64)0);
                    }
                    if (!notFound) goto L14031ec45;
                    if ((__int64)*(__int64*)((char*)(v1011)) != v1009) {
                        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                            v1064 = (__int64)((__int64)DAT_1438cce00);
                            v1065 = (__int64)((__int64)DAT_1438cc980);
                            FUN_141b0f450((__int64)(v1065), (__int64)(v1064));
                        }
                        v1079 = (unsigned int)((unsigned int)0);
                        v1080 = (__int64)((__int64)DAT_1438cc980);
                        v1081 = (unsigned int)((unsigned int)0);
                        v1082 = (unsigned int)(v1079 + (unsigned int)16);
                        v1087 = (__int64)FUN_141b0efd0((__int64)(v1080), (int)((int)(v1082)), (int)((int)(v1081)), (int)((int)(v1079)));
                        v1096 = (__int64)(v1087);
                        if (v1087 != (__int64)0) {
                            v1097 = (__int64)(*(__int64*)((char*)(v1011)));
                            *(__int64*)((char*)(v1096) + 8) = (__int64)(v1009);
                            *(__int64*)((char*)(v1096)) = (__int64)(v1097);
                        } else {
                            v1096 = (__int64)(v1009);
                        }
                        v1020 = (__int64)(*(__int64*)((char*)(v1011) + 8));
                        *(__int64*)((char*)(v1096) + 8) = (__int64)(v1020);
                        *(__int64*)((char*)(v1011) + 8) = (__int64)(v1096);
                    }
                    *(__int64*)((char*)(v1011)) = (__int64)(v1031);
                }
                L14031ec45:;
                v1029 = (__int64)(*(__int64*)((char*)(v1029) + 8));
            } while (v1029 != (__int64)0);
            if ((__int64)*(__int64*)((char*)(v1030) + 8) != v1009) {
                do {
                    v1098 = (__int64)(*(__int64*)((char*)(v1030) + 8));
                    v1099 = (__int64)(*(__int64*)((char*)(v1098) + 8));
                    *(__int64*)((char*)(v1098) + 8) = (__int64)(v1009);
                    v1100 = (__int64)(*(__int64*)((char*)(v1030) + 8));
                    if (v1100 != (__int64)0) {
                        v1101 = (__int64)(v1100);
                        FUN_14031f430((__int64)(v1101));
                        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                            v1115 = (__int64)((__int64)DAT_1438cce00);
                            v1116 = (__int64)((__int64)DAT_1438cc980);
                            FUN_141b0f450((__int64)(v1116), (__int64)(v1115));
                        }
                        v1130 = (__int64)((__int64)DAT_1438cc980);
                        v1131 = (unsigned int)((unsigned int)0);
                        v1132 = (__int64)(v1100);
                        FUN_141b0f2e0((__int64)(v1130), (__int64)(v1132), (int)((int)(v1131)));
                    }
                    *(__int64*)((char*)(v1030) + 8) = (__int64)(v1099);
                } while (v1099 != (__int64)0);
            }
            v1146 = (__int64)(v1030);
            *(__int64*)((char*)(v1030)) = (__int64)(v1009);
            FUN_14031f430((__int64)(v1146));
            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                v1160 = (__int64)((__int64)DAT_1438cce00);
                v1161 = (__int64)((__int64)DAT_1438cc980);
                FUN_141b0f450((__int64)(v1161), (__int64)(v1160));
            }
            v1175 = (__int64)((__int64)DAT_1438cc980);
            v1176 = (unsigned int)((unsigned int)0);
            v1177 = (__int64)(v1030);
            FUN_141b0f2e0((__int64)(v1175), (__int64)(v1177), (int)((int)(v1176)));
        }
        v1012 = (unsigned int)(v1012 + (unsigned int)1);
    } while ((int)(v1012) < (int)5);
    v1194 = (__int64)(v1011);
    return (__int64)(v1194);
}
}   // namespace f4m_14031eb20

// @f4 0x14031ed20
namespace f4m_14031ed20 {
// TESLevSpell virtual slot 11: recognized spell category check. // src: RTTI (owner in pack.json)

struct TESLevSpell {
    bool IsSpecialCategory(unsigned int value);
};

bool TESLevSpell::IsSpecialCategory(unsigned int value)
{
    return value == 0x19 || value == 0x55;
}
}   // namespace f4m_14031ed20

// @f4 0x14031ed40
namespace f4m_14031ed40 {
void FUN_140152a00(void*, void*);
void FUN_14015d490(void*, void*);

void FUN_14031ed40(void* apArg1, void* apArg2)
{
    FUN_140152a00(apArg1, apArg2);
    FUN_14015d490((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031ed40

// @f4 0x14031ed80
namespace f4m_14031ed80 {
void FUN_140152a90(void*, void*);
void FUN_14015d5a0(void*, void*);

void FUN_14031ed80(void* apArg1, void* apArg2)
{
    FUN_140152a90(apArg1, apArg2);
    FUN_14015d5a0((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031ed80

// @f4 0x14031edc0
namespace f4m_14031edc0 {
void FUN_140152bb0(void*, void*);
void FUN_14015d6b0(void*, void*);

void FUN_14031edc0(void* apArg1, void* apArg2)
{
    FUN_140152bb0(apArg1, apArg2);
    FUN_14015d6b0((uint8_t*)apArg1 + 0x68, apArg2);
}
}   // namespace f4m_14031edc0

// @f4 0x14031ee00
namespace f4m_14031ee00 {
class ActorValueInfo;
class TESBoundObject : public TESForm {
  char objectState[0x68 - sizeof(TESForm)];
};
namespace MagicSystem {
enum School : int;
}
class MagicItem : public TESForm {
public:
  const ActorValueInfo *GetAssociatedSkill() const {
    struct Virtuals {
      void *formMethods[122];
      const ActorValueInfo *(*getAssociatedSkill)(const MagicItem *);
    };
    return (*reinterpret_cast<Virtuals *const *>(this))
        ->getAssociatedSkill(this);
  }
};
struct LEVELED_OBJECT {
  TESForm *form;
  struct ContainerItemExtra *itemExtra;
  unsigned short count, level;
  signed char chanceNone;
};
class BaseFormComponent;
class TESLeveledList {
public:
  virtual ~TESLeveledList();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent(TESForm *);
  virtual void CopyComponent(BaseFormComponent *);
  virtual void CopyComponent(BaseFormComponent *, TESForm *);
  virtual unsigned char GetChanceNone();

public:
  bool GetCalcAllBelow();

protected:
  struct TESGlobal *chanceGlobal;
  void *keywordChances;
  LEVELED_OBJECT *entries;
  LEVELED_OBJECT **scriptAddedLists;
  unsigned char scriptListCount, entryCount, chanceNone, listFlags,
      maxUseAllCount;
};
class TESLevSpell : public TESBoundObject, public TESLeveledList {
  void CalculateCurrentForm(MagicSystem::School, unsigned short, TESForm *&,
                            unsigned short &, bool);
};
extern unsigned int FUN_141b12c80(unsigned int aMax);
extern MagicSystem::School FUN_14007bd40(ActorValueInfo const *apSkill);

// src: PC_PDB_2019 0x14031ee00
void TESLevSpell::CalculateCurrentForm(MagicSystem::School aeSchool,
                                       unsigned short asLevel,
                                       TESForm *&apOutForm,
                                       unsigned short &asOutCount,
                                       bool abRecurse) {
  apOutForm = 0;
  asOutCount = 0;
  unsigned char chance = GetChanceNone();
  if (chance && static_cast<int>(FUN_141b12c80(-1) % 100) < chance)
    return;
  unsigned first = -1;
  unsigned short level = 0;
  unsigned char choices = 1;
  LEVELED_OBJECT *objects = entries;
  for (unsigned i = 0; i < entryCount; ++i) {
    LEVELED_OBJECT &entry = objects[i];
    MagicItem *spell = dynamic_cast<MagicItem *>(entry.form);
    unsigned short entryLevel = entry.level;
    if (entryLevel > asLevel ||
        (spell && FUN_14007bd40(spell->GetAssociatedSkill()) != aeSchool))
      break;
    if (entryLevel > level && (!level || !GetCalcAllBelow())) {
      choices = 1;
      first = i;
      level = entryLevel;
    } else {
      ++choices;
    }
  }
  if (first > 255)
    return;
  LEVELED_OBJECT &choice = objects[first + FUN_141b12c80(-1) % choices];
  TESForm *result = choice.form;
  unsigned short count = choice.count;
  TESLevSpell *nested = dynamic_cast<TESLevSpell *>(result);
  if (nested && abRecurse) {
    TESForm *psubform = 0;
    unsigned short ussubcount = 0;
    nested->CalculateCurrentForm(aeSchool, asLevel, psubform, ussubcount,
                                 abRecurse);
    result = psubform;
    count *= ussubcount;
  }
  apOutForm = result;
  asOutCount = count;
}
}   // namespace f4m_14031ee00
