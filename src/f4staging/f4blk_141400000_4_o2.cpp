// src/f4staging/f4blk_141400000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "NiPoint3.h"

// @f4 0x141404090
namespace f4m_141404090 {
extern const char DAT_142da7fe0[];

bool FUN_140153cc0(void* object) throw();
void FUN_140380570(void* object) throw();
void FUN_141359110(void* object, const char* text, void* self, uint32_t id, uint32_t level) throw();

void FUN_141404090(void* self, uint32_t id, void* object)
{
    if (FUN_140153cc0(object)) {
        FUN_140380570(object);
    } else {
        FUN_141359110(object, DAT_142da7fe0, self, id, 2);
    }
}
}   // namespace f4m_141404090

// @f4 0x141404100
namespace f4m_141404100 {
struct Arg2;
struct Local18;
struct Localm28;
struct Local20;

struct Arg2
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local18
{
	unsigned int u0;
};

struct Localm28
{
	void** pVtable;
	void* p8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Local20
{
	void* p0;
};

extern void* DAT_142db0dd8[];
void FUN_14008e440(unsigned __int64, void*);

unsigned int FUN_141404100(void*, void*, Arg2* apArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm28 kLocalm28;
	Local18 kLocal18;
	Local20 kLocal20;
	unsigned __int64 v0 = apArg2->u100;
	kLocal20.p0 = &kLocal18;
	kLocal18.u0 = 0;
	kLocalm28.pVtable = DAT_142db0dd8;
	kLocalm28.u10 = auiArg3;
	kLocalm28.p8 = &kLocal20;
	kLocalm28.u18 = auiArg4;
	FUN_14008e440(v0, &kLocalm28);
	return kLocal18.u0;
}
}   // namespace f4m_141404100

// @f4 0x141404170
namespace f4m_141404170 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141404170(char* arg0, char* arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg1 + 0x1A));
    char* value2 = value1 == 0x41 ? arg1 : 0;
    if (value2 != 0) {
        char* value3 = *reinterpret_cast<char**>(value2);
        uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, uint32_t)>(value2))[192](value2, 0);
        if (result4 == 0) {
            char* value5 = *reinterpret_cast<char**>(arg0);
            *reinterpret_cast<uint32_t*>(value5) += 1;
        }
    }
    return 1;
}
}   // namespace f4m_141404170

// @f4 0x1414041b0
namespace f4m_1414041b0 {
struct Arg2;
struct Local18;
struct Localm28;
struct Local20;

struct Arg2
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local18
{
	unsigned int u0;
};

struct Localm28
{
	void** pVtable;
	void* p8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Local20
{
	void* p0;
};

extern void* DAT_142db0df0[];
void FUN_14008e440(unsigned __int64, void*);

unsigned int FUN_1414041b0(void*, void*, Arg2* apArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm28 kLocalm28;
	Local18 kLocal18;
	Local20 kLocal20;
	unsigned __int64 v0 = apArg2->u100;
	kLocal20.p0 = &kLocal18;
	kLocal18.u0 = 0;
	kLocalm28.pVtable = DAT_142db0df0;
	kLocalm28.u10 = auiArg3;
	kLocalm28.p8 = &kLocal20;
	kLocalm28.u18 = auiArg4;
	FUN_14008e440(v0, &kLocalm28);
	return kLocal18.u0;
}
}   // namespace f4m_1414041b0

// @f4 0x141404240
namespace f4m_141404240 {
// src: PC_PDB_2019 0x141404240

// Papyrus native ObjectReference.CountLinkedRefChain: walks the linked-ref chain for a keyword, stopping on a repeat.

extern char DAT_142db0e08;

struct TESObjectREFR;
struct BGSKeyword;

struct ICachedErrorMessage {
    void* vtable;
};

struct CachedErrorMessageImpl : ICachedErrorMessage {
    void* lambda;
    BSFixedString name;
};

struct CountLambda {
    unsigned int* maxExpected;
};

struct VirtualMachine {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void LogError(const ICachedErrorMessage& message, unsigned int stackId, int severity);
};

struct BTreeNode {
    TESObjectREFR* keys[6];
    BTreeNode* children[7];
    unsigned int count;
};

struct ScrapSet {
    char allocBase[8];
    unsigned int size;
    unsigned int depth;
    BTreeNode* root;
    void* last;
};

void FUN_14270a120(ICachedErrorMessage* message);
void FUN_14270a140(ICachedErrorMessage* message);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);
TESObjectREFR* FUN_140481000(TESObjectREFR* self, BGSKeyword* keyword);
void FUN_141b13830(ScrapSet* set);
void* FUN_141b138a0(ScrapSet* set, unsigned int size);
bool FUN_1400674e0(ScrapSet* set, TESObjectREFR** key, TESObjectREFR** value);
void FUN_140065150(ScrapSet* set);

unsigned int FUN_141404240(VirtualMachine* vm, unsigned int stackId, TESObjectREFR* self, BGSKeyword* keyword, unsigned int maxExpected)
{
    if (maxExpected > 0x80) {
        maxExpected = 0x80;
        CountLambda lambda;
        lambda.maxExpected = &maxExpected;
        CachedErrorMessageImpl message;
        FUN_14270a120(&message);
        message.vtable = &DAT_142db0e08;
        message.lambda = &lambda;
        FUN_141b41ca0(&message.name);
        vm->LogError(message, stackId, 1);
        FUN_141b41e60(&message.name);
        FUN_14270a140(&message);
    }
    TESObjectREFR* pnext = FUN_140481000(self, keyword);
    ScrapSet alreadyFoundSet;
    FUN_141b13830(&alreadyFoundSet);
    alreadyFoundSet.size = 0;
    alreadyFoundSet.depth = 6;
    alreadyFoundSet.root = 0;
    alreadyFoundSet.last = 0;
    BTreeNode* root = (BTreeNode*)FUN_141b138a0(&alreadyFoundSet, 0x80);
    root->count = 0;
    root->children[0] = 0;
    alreadyFoundSet.root = root;
    while (pnext != 0 && alreadyFoundSet.size < maxExpected) {
        FUN_1400674e0(&alreadyFoundSet, &pnext, &pnext);
        pnext = FUN_140481000(pnext, keyword);
        if (pnext == 0)
            break;
        BTreeNode* node = alreadyFoundSet.root;
        while (node != 0) {
            unsigned int count = node->count;
            unsigned int low = 0;
            unsigned int high = count;
            while (low < high) {
                unsigned int mid = (low + high) >> 1;
                if ((uintptr_t)pnext <= (uintptr_t)node->keys[mid])
                    high = mid;
                else
                    low = mid + 1;
            }
            if (high < count && node->keys[high] == pnext) {
                pnext = 0;
                break;
            }
            node = node->children[high];
        }
    }
    unsigned int result = alreadyFoundSet.size;
    FUN_140065150(&alreadyFoundSet);
    return result;
}
}   // namespace f4m_141404240

// @f4 0x1414043f0
namespace f4m_1414043f0 {
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" const char DAT_142da8020[];

extern "C" void* FUN_1414043f0(uint32_t** self, void* out)
{
    char buffer[0x400];
    uint32_t value = **self;
    FUN_1400431d0(buffer, 0x400, DAT_142da8020, 0x80, value);
    return FUN_141b41e70(out, buffer);
}
}   // namespace f4m_1414043f0

// @f4 0x141404440
namespace f4m_141404440 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};


struct TESObjectREFR;

void FUN_14270a120(CachedErrorMessageBase* object);
void FUN_14270a140(CachedErrorMessageBase* object);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);
NiPoint3* FUN_140408bd0(TESObjectREFR* object, NiPoint3* center);
void FUN_140e37ec0(AIProcess* process, Actor* owner, NiPoint3* center, int soundLevel, TESObjectREFR* object);
extern char DAT_142d8dce0;
extern char DAT_142da8058;

// Papyrus native: raises a detection event from the owner actor at the reference's center.
void FUN_141404440(VirtualMachine* vm, unsigned int stackId, TESObjectREFR* object, Actor* owner, int soundLevel)
{
    if (owner != nullptr) {
        AIProcess* process = owner->pCurrentProcess;
        if (process != nullptr) {
            NiPoint3 center;
            NiPoint3* centerPoint = FUN_140408bd0(object, &center);
            FUN_140e37ec0(process, owner, centerPoint, soundLevel, object);
        }
    } else {
        CachedErrorMessageImpl errorMessage;
        FUN_14270a120(&errorMessage);
        errorMessage.vtable = &DAT_142d8dce0;
        errorMessage.message = &DAT_142da8058;
        FUN_141b41ca0(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        FUN_141b41e60(&errorMessage.name);
        FUN_14270a140(&errorMessage);
    }
}
}   // namespace f4m_141404440

// @f4 0x141404d40
namespace f4m_141404d40 {
// The callee takes the target, a byte-sized mode, an enable flag, the source
// object and the value.  src: reasoned name
extern "C" void FUN_141404b00(void* target, unsigned char mode, bool enabled, void* source, uint32_t value);

// Applies the mode and value to the target on behalf of the source.
// src: reasoned name
void FUN_141404d40(void* source, uint32_t value, void* target, bool mode)
{
    FUN_141404b00(target, mode, true, source, value);
}
}   // namespace f4m_141404d40

// @f4 0x141404d70
namespace f4m_141404d70 {
// src: PC_PDB_2019 0x1414055e0
// GameScript::`anonymous namespace'::mem_ObjectReference_EnableLinkChain
// (Game/Script/Bindings/BGSTESObjectREFRBindings.cpp)

class BGSKeyword;

namespace BSScript
{
	class IVirtualMachine;
}

class TESObjectREFR
{
public:
	TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) throw();
};

struct BSTObjectArenaScrapAllocBase
{
	BSTObjectArenaScrapAllocBase();

	void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
	void* Allocate(unsigned int auiSize) const throw();
};

template <class T>
class BSTScrapSet
{
public:
	struct Entry
	{
	};
};

template <class Key, class Value, class EntryT, class Allocator, unsigned int NODE_SIZE, unsigned int FLAGS>
class BSTBTreePolicy : public Allocator
{
public:
	struct Node
	{
		Key keys[6];
		Node* children[7];
		unsigned int uiCount;
	};

	BSTBTreePolicy() : uiSize(0), uiMaxKeys(6), pRoot(0), pFreeNode(0)
	{
		Node* pNode = (Node*)this->Allocate(NODE_SIZE);
		pNode->uiCount = 0;
		pNode->children[0] = 0;
		pRoot = pNode;
	}

	~BSTBTreePolicy();

	bool SetAtImpl(const Key& arKey, const Value& arValue) throw();

	bool Contains(const Key& arKey) const
	{
		for (const Node* pNode = pRoot; pNode; )
		{
			unsigned int uiLow = 0;
			unsigned int uiHigh = pNode->uiCount;
			if (uiHigh)
			{
				do
				{
					unsigned int uiMid = (uiLow + uiHigh) >> 1;
					if (arKey <= pNode->keys[uiMid])
						uiHigh = uiMid;
					else
						uiLow = uiMid + 1;
				} while (uiLow < uiHigh);
				if (uiHigh < pNode->uiCount && pNode->keys[uiHigh] == arKey)
					return true;
			}
			pNode = pNode->children[uiHigh];
		}
		return false;
	}

	unsigned int uiSize;
	unsigned int uiMaxKeys;
	Node* pRoot;
	Node* pFreeNode;
};

void FUN_141404b00(TESObjectREFR* apRef, bool abFadeIn, bool abUnused, BSScript::IVirtualMachine* apVM, unsigned int auiStackID) throw();

namespace GameScript
{
	namespace
	{
		void mem_ObjectReference_EnableLinkChain(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, BGSKeyword* arg1, bool arg2)
		{
			TESObjectREFR* pnext = apSelf->GetLinkedRef(arg1);
			BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> alreadyFoundSet;
			while (pnext)
			{
				alreadyFoundSet.SetAtImpl(pnext, pnext);
				FUN_141404b00(pnext, arg2, false, apVM, auiStackID);
				pnext = pnext->GetLinkedRef(arg1);
				if (pnext && alreadyFoundSet.Contains(pnext))
					pnext = 0;
			}
		}
	}
}
}   // namespace f4m_141404d70

// @f4 0x141404ed0
namespace f4m_141404ed0 {
void FUN_141404b00(void* a1, unsigned char a2, unsigned char a3, void* a4, int a5);

void FUN_141404ed0(void* a1, int a2, void* a3, unsigned char a4)
{
    FUN_141404b00(a3, a4, 0, a1, a2);
}
}   // namespace f4m_141404ed0
