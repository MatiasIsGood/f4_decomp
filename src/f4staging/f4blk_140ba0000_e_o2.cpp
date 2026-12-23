// src/f4staging/f4blk_140ba0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"

// @f4 0x140bae2e0
namespace f4m_140bae2e0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140bae2e0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140bae2e0

// @f4 0x140bae310
namespace f4m_140bae310 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140bae310(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140bae310

// @f4 0x140bae330
namespace f4m_140bae330 {
struct LocalState_140bae330
{
    uint32_t hash;
    uint32_t unk04;
};

struct HashEntry_140bae330
{
    void* key;
    uint32_t index;
    uint32_t unk0c;
    HashEntry_140bae330* next;
};

struct Node_140bae330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t kind;
};

extern HashEntry_140bae330* DAT_1437820b0;
extern uint32_t DAT_143782094;
extern HashEntry_140bae330* DAT_1437820a0;
extern void* DAT_1459de190;
extern void* DAT_1459de1c8;

extern "C" void FUN_141b10830(LocalState_140bae330*, void*, int, uint8_t);
extern "C" Node_140bae330* FUN_1404b08e0(void*, uint32_t);
extern "C" uint32_t FUN_1404b09c0(Node_140bae330*);
extern "C" int FUN_1404b07c0(Node_140bae330*, void*);
extern "C" const char* FUN_140568f60(Node_140bae330*);
extern "C" void* FUN_141b41d40(void*, const char*);
extern "C" void FUN_141b41fc0(void*, void*);
extern "C" void FUN_141b41e60(void*);

// src: PC_PDB_2019 0x140bae330
bool FUN_140bae330(void* key, uint8_t mode, void* out, uint8_t flag)
{
    LocalState_140bae330 local;
    FUN_141b10830(&local, key, 0, flag);
    HashEntry_140bae330* found = 0;
    HashEntry_140bae330* table = DAT_1437820b0;
    HashEntry_140bae330* entry = table ? &table[(DAT_143782094 - 1) & local.hash] : found;
    if (entry != found && entry->next != found)
    {
        HashEntry_140bae330* sentinel = DAT_1437820a0;
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry != found && entry != sentinel);
    }

    bool result = found != 0;
    if (result)
    {
        result = false;
        uint32_t index = found->index;
        if (index != 0xffffffffu)
        {
            Node_140bae330* node = FUN_1404b08e0(DAT_1459de190, index);
            if (node->kind == 0x5e)
            {
                uint32_t nextIndex = (uint32_t)mode + 1;
                if (FUN_1404b09c0(node) > nextIndex)
                {
                    Node_140bae330* child = FUN_1404b08e0(node, nextIndex);
                    if (child != 0 && child->kind == 4)
                    {
                        if (flag != 0 || FUN_1404b07c0(node, DAT_1459de1c8) < 0)
                        {
                            const char* text = FUN_140568f60(child);
                            void* constructed = FUN_141b41d40(&local, text);
                            FUN_141b41fc0(out, constructed);
                            FUN_141b41e60(&local);
                            result = true;
                        }
                    }
                }
            }
        }
    }
    if (!result)
        result = false;
    return result;
}
}   // namespace f4m_140bae330

// @f4 0x140bae820
namespace f4m_140bae820 {
namespace BSContainer {
enum ForEachResult {
	kStop = 0,
	kContinue = 1
};
}

class TESForm {
public:
	void* vtbl;
	void* unk08;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned short sInGameFormFlags;
	unsigned char cFormType;
};

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	T* begin() const { return !size ? 0 : (T*)data; }
	T* end() const { return !size ? 0 : (T*)data + size; }
};

class TESDataHandler {
public:
	char unk000[0xde8];
	BSTArray<BGSMod::Attachment::Mod*> ModsA;
};

extern TESDataHandler* DAT_1458cf080;

struct InnerLambda {
	void* pCapture0;
	void* pCapture1;
	bool* pbResult;
	TESForm** ppObj;
	void* pCapture3;
	void* pCapture4;

	BSContainer::ForEachResult FUN_140bae940(BGSMod::Attachment::Mod* apMod) const;
};

struct OuterLambda {
	void* pCapture0;
	void* pCapture1;
	bool* pbResult;
	void* pCapture3;
	void* pCapture4;

	BSContainer::ForEachResult FUN_140bae820(TESForm* const& arItem) const;
};

// src: PC_PDB_2019 0x140bae820
BSContainer::ForEachResult OuterLambda::FUN_140bae820(TESForm* const& arItem) const
{
	TESForm* pobj = arItem;
	if (pobj && pobj->cFormType == 0x23 && (bool)((pobj->iFormFlags >> 7) & 1)) {
		InnerLambda kInner = { pCapture0, pCapture1, pbResult, &pobj, pCapture3, pCapture4 };
		TESDataHandler* pDataHandler = DAT_1458cf080;
		BGSMod::Attachment::Mod* const* it = pDataHandler->ModsA.begin();
		BGSMod::Attachment::Mod* const* itEnd = pDataHandler->ModsA.end();
		for (; it != itEnd; ++it) {
			if (*it && kInner.FUN_140bae940(*it) == BSContainer::kStop)
				break;
		}
		return *pbResult ? BSContainer::kStop : BSContainer::kContinue;
	}
	return BSContainer::kStop;
}
}   // namespace f4m_140bae820

// @f4 0x140bae940
namespace f4m_140bae940 {
extern "C" void* DAT_143759ae8;
extern "C" unsigned int DAT_143759acc;
extern "C" void* DAT_143759ad8;

class ExtraDataList;
class TESObjectMISC;

class TESForm {
public:
    char pad0[0xc0];
    unsigned short m_keywordIndex;
};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
public:
    bool CanBeUsedOnForm(TESForm*, ExtraDataList const&) const;
    TESObjectMISC* GetLooseMod() const;
};
}
}

class BGSKeyword {
public:
    enum KeywordType : unsigned int { kModAssociation = 2 };
    static BGSKeyword* GetTypedKeywordByIndex(BGSKeyword::KeywordType, unsigned short);
};

class BotObject {
public:
    char pad0[0x4c];
    unsigned char m_placementIndex;
};

class BuildABot {
public:
    static bool CanModBePlacedAtIdx(BGSMod::Attachment::Mod const&, unsigned char);
};

class FirstObject {
public:
    virtual void* f00(); virtual void* f01(); virtual void* f02(); virtual void* f03();
    virtual void* f04(); virtual void* f05(); virtual void* f06(); virtual void* f07();
    virtual void* f08(); virtual void* f09(); virtual void* f10(); virtual void* f11();
    virtual void* f12(); virtual void* f13(); virtual void* f14(); virtual void* f15();
    virtual void* f16(); virtual void* f17(); virtual void* f18(); virtual void* f19();
    virtual void* f20(); virtual void* f21(); virtual void* f22(); virtual void* f23();
    virtual void* f24(); virtual void* f25(); virtual void* f26(); virtual void* f27();
    virtual void* f28(); virtual void* f29(); virtual TESForm* getExtra();
};

class SecondObject {
public:
    char pad0[0x100];
    ExtraDataList* m_extra;
};

enum ForEachResult { kStop = 0, kContinue = 1 };

struct Entry {
    void* m_key;
    Entry* m_next;
};

struct CaptureFirst { FirstObject* object; };
struct CaptureSecond { SecondObject* object; };
struct ModHolder { TESObjectMISC* value; };
struct KeywordHolder { BGSKeyword* value; };
struct BotHolder { BotObject* value; };

extern "C" void FUN_141b10830(unsigned int&, unsigned __int64, unsigned int);
extern "C" bool FUN_1409e9560(BGSMod::Attachment::Mod const&, unsigned char);

__forceinline bool IsModListed(void* form)
{
    unsigned int crc;
    FUN_141b10830(crc, (unsigned __int64)form, 0);
    Entry* buckets = (Entry*)DAT_143759ae8;
    if (!buckets)
        return false;
    unsigned int mask = DAT_143759acc - 1;
    Entry* node = (Entry*)((char*)buckets + ((unsigned __int64)(crc & mask) << 4));
    if (!node)
        return false;
    if (!node->m_next)
        return false;
    Entry* stop = (Entry*)DAT_143759ad8;
    do
    {
        if (node->m_key == form)
            return true;
        node = node->m_next;
        if (!node)
            return false;
    } while (node != stop);
    return false;
}

struct Lambda140bae940 {
    CaptureFirst* first;
    CaptureSecond* second;
    unsigned char* result;
    ModHolder* mod;
    KeywordHolder* keyword;
    BotHolder* bot;
    ForEachResult operator()(BGSMod::Attachment::Mod* apForm) const;
};

// src: PC_PDB_2019 0x140bae940
ForEachResult Lambda140bae940::operator()(BGSMod::Attachment::Mod* apForm) const
{
    ExtraDataList* extra = this->second->object->m_extra;
    TESForm* form = this->first->object->getExtra();
    bool usable = apForm->CanBeUsedOnForm(form, *extra);
    TESObjectMISC* loose = apForm->GetLooseMod();
    int ok = loose == this->mod->value
           && BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kModAssociation, apForm->m_keywordIndex) == this->keyword->value
           && !IsModListed(apForm)
           && (!this->bot->value || FUN_1409e9560(*apForm, this->bot->value->m_placementIndex));
    *this->result = (unsigned char)ok;
    return !(usable && *this->result) ? kContinue : kStop;
}
}   // namespace f4m_140bae940

// @f4 0x140baecd0
namespace f4m_140baecd0 {
class BGSKeyword;
class TESBoundObject : public TESForm {};
namespace BGSMod { namespace Attachment {
class Mod : public TESForm {
public:
    bool CanBeUsedOnForm(TESForm*, const ExtraDataList&) const;
    char attachmentData[0xc0 - sizeof(TESForm)];
    unsigned short attachPoint;
};
}}
using BGSMod::Attachment::Mod;
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR*, TESObjectREFR*, const TESForm*);
    char data[0x70];
};
class TESCondition {
public:
    void* head;
    bool IsTrueForAllButFunction(ConditionCheckParams&, unsigned) const;
};
class BGSConstructibleObject : public TESForm {
public:
    char components[0x50 - sizeof(TESForm)];
    void* pRequiredItemA;
    TESCondition Conditions;
    TESForm* pCreatedItem;
    TESForm* GetCreatedItem() const { return pCreatedItem; }
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    static TESForm* CreatedItem(BGSConstructibleObject* recipe) { return recipe ? recipe->GetCreatedItem() : 0; }
};
struct AttachPointChoice { void* object; BGSKeyword* keyword; };
struct RobotModMenu;
struct RobotMenuOperations {
    void* inherited[0x43];
    void (*SetDataForConditionCheck)(RobotModMenu*);
};
struct RobotModMenu {
    RobotMenuOperations* operations;
    char menuState[0x2d0 - 8];
    char ModChoiceArray[0x18];
    char examineState[0x440 - 0x2e8];
    AttachPointChoice* attachPoints;
    unsigned capacity;
    unsigned arrayPadding;
    unsigned size;
    char selection[12];
    unsigned selectedIndex;
};
struct ModTreeNode {
    char nodeData[0x4c];
    unsigned char index;
};
struct ModEntry { Mod* mod; ModEntry* next; };
extern ModTreeNode* DAT_145a5f8b0;
extern unsigned DAT_143759acc;
extern ModEntry* DAT_143759ad8;
extern ModEntry* DAT_143759ae8;
extern TESObjectREFR* DAT_145aa4388;
extern void* DAT_145adc630;
extern void* DAT_145adc638;
extern BGSKeyword* FUN_140569070(int, unsigned short);
extern void FUN_141b10830(unsigned&, uint64_t, unsigned);
extern bool FUN_1409e9560(const Mod&, unsigned char);
extern unsigned char FUN_1402f2980(const TESBoundObject&, const Mod&);
extern unsigned FUN_140b29a20(void*, BGSConstructibleObject*, Mod*, unsigned char);
__forceinline bool IsExcludedMod(Mod* mod) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<uint64_t>(mod), 0);
    if (DAT_143759ae8) {
        ModEntry* entry = DAT_143759ae8 + (hash & (DAT_143759acc - 1));
        if (entry && entry->next) {
            do {
                if (entry->mod == mod) return true;
                entry = entry->next;
            } while (entry && entry != DAT_143759ad8);
        }
    }
    return false;
}
inline const ExtraDataList& GetRobotExtraData(const TESObjectREFR* robot) {
    return *robot->spExtraList.pPtr;
}
struct lambda_c1e4ca27d5152c1e28d8761040ead055 {
    RobotModMenu* menu;
    TESObjectREFR** robot;
    Mod** currentMod;
    TESBoundObject** object;
    int operator()(BGSConstructibleObject* apForm) const;
};
// src: PC_PDB_2019 0x140baecd0
int lambda_c1e4ca27d5152c1e28d8761040ead055::operator()(BGSConstructibleObject* apForm) const {
    BGSConstructibleObject* recipe = !apForm->IsDeleted() ? apForm : 0;
    TESForm* created = BGSConstructibleObject::CreatedItem(recipe);
    if (created && created->cFormType == 0x90) {
        Mod* mod = static_cast<Mod*>(recipe->pCreatedItem);
        if (mod && menu->selectedIndex < menu->size) {
            BGSKeyword* keyword = FUN_140569070(2, mod->attachPoint);
            if (keyword == menu->attachPoints[menu->selectedIndex].keyword) {
                bool passes = true;
                if (recipe->Conditions.head) {
                    menu->operations->SetDataForConditionCheck(menu);
                    ConditionCheckParams params(DAT_145aa4388, DAT_145aa4388, 0);
                    passes = recipe->Conditions.IsTrueForAllButFunction(params, 0x11c0);
                    ConditionCheckParams robotParams(*robot, *robot, 0);
                    passes = passes && recipe->Conditions.IsTrueForAllButFunction(robotParams, 0x11c0);
                    DAT_145adc630 = 0;
                    DAT_145adc638 = 0;
                }
                if ((*currentMod && *currentMod == mod) ||
                    (passes && !IsExcludedMod(mod) && (!DAT_145a5f8b0 || FUN_1409e9560(*mod, DAT_145a5f8b0->index)) &&
                     mod->CanBeUsedOnForm(*object, GetRobotExtraData(*robot)))) {
                    if (recipe->pRequiredItemA) {
                        unsigned char rank = FUN_1402f2980(**object, *mod);
                        do { FUN_140b29a20(menu->ModChoiceArray, recipe, mod, 1); } while (--rank);
                    } else {
                        FUN_140b29a20(menu->ModChoiceArray, recipe, mod, 1);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140baecd0

// @f4 0x140baef70
namespace f4m_140baef70 {
int FUN_140089600(__int64);
__int64 FUN_140344dd0(__int64);
void FUN_140bec360(__int64, __int64, int);

int FUN_140baef70(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 ptr2;
    unsigned int value;
    unsigned int value2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    ptr = *(__int64*)obj2;
    ptr2 = *(__int64*)((char*)obj2 + 8);
    value = 0;
    again:
    if (ptr2 != 0) {
        value2 = FUN_140089600(*(__int64*)((char*)ptr2 + 0x18));
        ptr2 = *(__int64*)((char*)ptr2 + 0x10);
        value = value2;
        if (value2 == 0) goto again;
    }
    if (*(unsigned char*)((char*)ptr + 0x1a) == 35) {
        if (((unsigned char)((unsigned int)*(int*)((char*)ptr + 0x10) >> 7) & 1) != 0) {
            ptr3 = *(__int64*)obj;
            ptr4 = (__int64)(unsigned int)*(int*)((char*)ptr3 + 0x2e8) * 56 + *(__int64*)((char*)ptr3 + 0x2d0);
            if (*(__int64*)ptr4 == FUN_140344dd0(ptr)) {
                ptr5 = *(__int64*)obj;
                if (*(unsigned char*)((char*)((__int64)(unsigned int)*(int*)((char*)ptr5 + 0x2e8) * 56) + *(__int64*)((char*)ptr5 + 0x2d0) + 48) == value) {
                    FUN_140bec360(ptr5, ptr, 1);
                    *(unsigned char*)*(__int64*)((char*)obj + 8) = 1;
                }
            }
        }
    }
    return (unsigned int)(unsigned char)(*(unsigned char*)*(__int64*)((char*)obj + 8) == 0);
}
}   // namespace f4m_140baef70
