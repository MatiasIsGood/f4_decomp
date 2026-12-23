// src/f4staging/f4blk_142790000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x14279a000
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14279a000 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14279a000
extern unsigned char DAT_1438be1b0[];
extern BSFixedString DAT_14671eb98;

void FUN_141b10830(unsigned int& aOut, unsigned __int64 aKey, unsigned int aSeed);  // BSCRC32::GenerateCRC
void FUN_141b41d70(BSFixedString* aThis, const BSFixedString* aSrc);                // BSFixedString::BSFixedString
void FUN_141b41e60(BSFixedString* aThis);                                          // BSFixedString::~BSFixedString
void FUN_141b41ed0(BSFixedString* aThis, const BSFixedString* aSrc);                // BSFixedString::operator=
const char* FUN_141b41fe0(const BSFixedString* aThis);                              // BSFixedString::QString
void FUN_141b14580(ScrapHeap* aHeap, void* aMem);                                   // ScrapHeap::Deallocate

struct Entry
{
	BSFixedString key;
	void* value;
	Entry* next;
};

struct NoOp {};

struct Base8
{
	void* prefix;
};

namespace BSScript
{
	class ObjectTypeInfo
	{
	public:
		virtual void* Dtor(unsigned int aFlags) = 0;
		long uiRefCount;
		char pad0C[0x34];
		unsigned int uiFlags;
	};
}

struct ObjectPtr;
struct Table
{
	unsigned int pad00;
	unsigned int capacity;
	unsigned int freeCount;
	unsigned int lastFree;
	Entry* terminator;
	ScrapHeap* scrapHeap;
	Entry* entries;

	static unsigned int CalcHash(const BSFixedString& aKey)
	{
		unsigned int hash;
		FUN_141b10830(hash, (unsigned __int64)aKey.pData, 0);
		return hash;
	}

	template <class P> __forceinline bool Get(const BSFixedString& aKey, P& aValue) const
	{
		unsigned int uiPad; if (&uiPad == 0) return false;
		unsigned int hash;
		FUN_141b10830(hash, (unsigned __int64)aKey.pData, 0);
		Entry* result = 0;
		if (entries)
		{
			Entry* e = &entries[hash & (capacity - 1)];
			if (e && e->next)
			{
				do
				{
					if (e->key.pData == aKey.pData)
					{
						result = e;
						break;
					}
					e = e->next;
				} while (e && e != terminator);
			}
		}
		bool found = result != 0;
		if (found)
			aValue.Assign(*(BSScript::ObjectTypeInfo**)&result->value);
		return found;
	}
};

struct Map
{
	void* prefix;
	Table table;
};

struct ScrapEntry
{
	BSFixedString key;
	unsigned char value;
	ScrapEntry* next;
};

void FUN_142793690(BSFixedString* aKey, unsigned char* aValue);

struct ScrapTable
{
	unsigned int pad00;
	unsigned int capacity;
	unsigned int freeCount;
	unsigned int lastFree;
	ScrapEntry* terminator;
	ScrapHeap* scrapHeap;
	ScrapEntry* entries;

	__forceinline void Clear()
	{
		if (entries)
		{
			unsigned int n = capacity;
			if (n)
			{
				ScrapEntry* e = entries;
				do
				{
					--n;
					if (e->next)
					{
						FUN_142793690(&e->key, &e->value);
						e->next = 0;
						FUN_141b41e60(&e->key);
					}
					++e;
				} while (n);
			}
			FUN_141b14580(scrapHeap, entries);
			entries = 0;
		}
		capacity = 0;
		*(unsigned __int64*)&freeCount = 0;
	}
};

struct ScrapMap
{
	void* prefix;
	ScrapTable table;
};

struct ObjectPtr
{
	BSScript::ObjectTypeInfo* p;

	ObjectPtr() : p(0) {}
	~ObjectPtr()
	{
		BSScript::ObjectTypeInfo* q = p;
		if (q && _InterlockedDecrement(&q->uiRefCount) == 0)
			q->Dtor(1);
	}
	void Assign(BSScript::ObjectTypeInfo* const& aNew)
	{
		if (aNew != p)
		{
			BSScript::ObjectTypeInfo* old = p;
			BSScript::ObjectTypeInfo* q = aNew;
			if (q)
				_InterlockedIncrement(&q->uiRefCount);
			p = q;
			if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
				old->Dtor(1);
		}
	}
	void Set(BSScript::ObjectTypeInfo* aNew)
	{
		if (aNew != p)
		{
			BSScript::ObjectTypeInfo* old = p;
			if (aNew)
				_InterlockedIncrement(&aNew->uiRefCount);
			p = aNew;
			if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
				old->Dtor(1);
		}
	}
};

BSScript::ObjectTypeInfo* FUN_14275a510(void* aThis, const BSFixedString* aName);  // ObjectTypeInfo::ObjectTypeInfo
char FUN_142756690(Table* aThis, Entry* aEntries, unsigned int aHash, const BSFixedString* aKey, const ObjectPtr* aValue, NoOp* aPrev);  // SetAt
void FUN_142768e00(Table* aThis);                                                   // Rehash
void FUN_1426f4a20(BSScript::ObjectTypeInfo* aThis, bool aFlag);                    // ObjectTypeInfo::Clear

struct BSScrapArray_FS : public BSScrapArrayAllocator, public BSTArrayBase
{
	__forceinline void Add(const BSFixedString& aItem)
	{
		unsigned int idx = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, 8);
		if (idx != 0xFFFFFFFF)
		{
			BSFixedString* pSlot = (BSFixedString*)data + idx;
			if (pSlot)
				FUN_141b41d70(pSlot, &aItem);
		}
	}
};

namespace BSScript
{
	class ErrorLogger;

	namespace UnlinkedTypes
	{
		struct Object
		{
			char pad00[0x90];
			ScrapMap Variables;
			BSFixedString sName;
			BSFixedString sParentName;
			BSFixedString sAutoStateName;
			unsigned char bConst;
			char padD9[3];
			unsigned int uiUserFlags;
			char padE0[0x30];
			ScrapMap Properties;
			char pad140[0x60];
			ScrapMap EmptyState;
			ScrapMap States;
			char pad200[0x38];
			BSFixedString sDocString;
		};
	}

	namespace Internal
	{
		struct LinkedType
		{
			BSFixedString sName;
			char pad08[8];
			ScrapMap Variables;
			BSFixedString sAutoStateName;
			char pad48[0x120];
			ScrapMap Properties;
			ScrapMap States;
			char pad1C8[0x20];
			BSFixedString sDocString;
			char pad1F0[0x30];
			unsigned int uiUserFlags;
			bool bValid;
			unsigned char bConst;
			char pad226[0xA];
		};
	}

	class ILoader
	{
	public:
		virtual void Slot0() = 0;
		virtual void Slot1() = 0;
		virtual void Slot2() = 0;
		virtual bool Load(const char* aName, UnlinkedTypes::Object& aOut) = 0;
	};

	class LinkerProcessor
	{
	public:
		void* vtbl;
		void* pVM;
		ErrorLogger& rErrorHandler;
		ILoader* pLoader;
		void* pTypeLinkedCallback;
		bool bForceReload;
		char pad29[7];
		BSScrapArray_FS LoadedParentsA;
		BSScrapArray_FS ObjectsToTypecheckA;
		BSScrapArray_FS ProcessQueueA;
		Map& rClassMap;
		Map& rStructMap;

	protected:
		void LoadAndLinkClass(BSFixedString const& asName, bool abForceReload);
	};
}

struct LinkerFunctor
{
	BSScript::LinkerProcessor* p;
	BSScript::UnlinkedTypes::Object* o;
	BSScript::Internal::LinkedType* l;
};
struct CopyKV
{
	ScrapMap* dest;
};

void FUN_1427a5e60(BSScript::Internal::LinkedType* aThis);                                   // LinkedType::LinkedType
void FUN_142799190(BSScript::Internal::LinkedType* aThis);                                   // LinkedType::~LinkedType
void FUN_1427a61d0(BSScript::UnlinkedTypes::Object* aThis);                                  // Object::Object
void FUN_14278ed20(BSScript::UnlinkedTypes::Object* aThis);                                  // Object::~Object
bool FUN_14279a590(BSScript::LinkerProcessor* aThis, BSScript::Internal::LinkedType* aOut, const BSFixedString* aParent);   // LinkParent
bool FUN_14279a8d0(BSScript::LinkerProcessor* aThis, BSScript::UnlinkedTypes::Object* aObj, BSScript::Internal::LinkedType* aOut);   // ConvertObjectVariables
bool FUN_14279abf0(BSScript::LinkerProcessor* aThis, BSScript::UnlinkedTypes::Object* aObj, BSScript::Internal::LinkedType* aOut);   // ConvertProperties
bool FUN_14279acf0(BSScript::LinkerProcessor* aThis, BSScript::UnlinkedTypes::Object* aObj, BSScript::Internal::LinkedType* aOut);   // ConvertStaticFunctions
bool FUN_14279adf0(BSScript::LinkerProcessor* aThis, BSScript::UnlinkedTypes::Object* aObj, const BSFixedString* aState, BSScript::Internal::LinkedType* aOut);   // ConvertState
void FUN_14279b1b0(BSScript::LinkerProcessor* aThis, BSScript::UnlinkedTypes::Object* aObj, BSScript::Internal::LinkedType* aOut);   // ConvertPropertyGroupData
void FUN_14279b610(BSScript::LinkerProcessor* aThis, BSScript::UnlinkedTypes::Object* aObj, const ObjectPtr* aInfo, bool aForce);   // ConvertChildStructs
bool FUN_1426f51d0(BSScript::ObjectTypeInfo* aThis, BSScript::Internal::LinkedType* aLinked, BSScript::ErrorLogger* aLogger);   // CopyFromLinkedData
void FUN_1427a0d00(ScrapTable* aThis, CopyKV* aFunctor);                                     // ForEachImpl<CopyKV>
void FUN_1427aaf80(ScrapTable* aThis, unsigned int aCount);                                  // ReserveImpl (IFunction map)
void FUN_1427aaee0(ScrapTable* aThis, unsigned int aCount);                                  // ReserveImpl (state map)
void FUN_1427a1130(ScrapTable* aThis, LinkerFunctor* aFunctor);                              // ForEachImpl (states)

void BSScript::LinkerProcessor::LoadAndLinkClass(BSFixedString const& asName, bool abForceReload)
{
	ObjectPtr pobjTypeInfo;
	bool bFound = rClassMap.table.Get(asName, pobjTypeInfo);
	if (!bFound || !pobjTypeInfo.p)
	{
		void* pMem = MemoryManager::Instance().Allocate(0x58, 0, false);
		ObjectTypeInfo* pNew = pMem ? FUN_14275a510(pMem, &asName) : 0;
		pobjTypeInfo.Set(pNew);

		Table* pTable = &rClassMap.table;
		unsigned int hash = Table::CalcHash(asName);
		NoOp prev;
		while (!FUN_142756690(pTable, pTable->entries, hash, &asName, &pobjTypeInfo, &prev))
			FUN_142768e00(pTable);
	}

	unsigned int uiState = pobjTypeInfo.p->uiFlags & 3;
	if (uiState == 0 || (abForceReload && uiState != 1))
	{
		FUN_1426f4a20(pobjTypeInfo.p, true);

		Internal::LinkedType linkData;
		FUN_1427a5e60(&linkData);
		linkData.bValid = false;
		FUN_141b41ed0(&linkData.sName, &asName);
		linkData.uiUserFlags = 0;
		pobjTypeInfo.p->uiFlags = (pobjTypeInfo.p->uiFlags & ~2u) | 1;

		UnlinkedTypes::Object unlinkedClass;
		FUN_1427a61d0(&unlinkedClass);
		const char* pszName = FUN_141b41fe0(&asName);
		if (pLoader->Load(pszName, unlinkedClass))
		{
			linkData.bValid = true;
			FUN_14279b610(this, &unlinkedClass, &pobjTypeInfo, abForceReload);
			if (!FUN_14279a590(this, &linkData, &unlinkedClass.sParentName)) linkData.bValid = false;
			linkData.uiUserFlags = unlinkedClass.uiUserFlags;
			linkData.bConst = unlinkedClass.bConst;
			FUN_141b41ed0(&linkData.sAutoStateName, &unlinkedClass.sAutoStateName);
			FUN_141b41ed0(&linkData.sDocString, &unlinkedClass.sDocString);

			linkData.Variables.table.Clear();
			CopyKV copy = { &linkData.Variables };
			FUN_1427a0d00(&unlinkedClass.Variables.table, &copy);

			if (!FUN_14279a8d0(this, &unlinkedClass, &linkData)) linkData.bValid = false;
			FUN_1427aaf80(&linkData.Properties.table, (unlinkedClass.Properties.table.capacity - unlinkedClass.Properties.table.freeCount) * 2 - unlinkedClass.EmptyState.table.freeCount + unlinkedClass.EmptyState.table.capacity);
			if (!FUN_14279abf0(this, &unlinkedClass, &linkData)) linkData.bValid = false;
			if (!FUN_14279acf0(this, &unlinkedClass, &linkData)) linkData.bValid = false;
			if (!FUN_14279adf0(this, &unlinkedClass, &DAT_14671eb98, &linkData)) linkData.bValid = false;
			FUN_1427aaee0(&linkData.States.table, unlinkedClass.States.table.capacity - unlinkedClass.States.table.freeCount);
			LinkerFunctor functor = { this, &unlinkedClass, &linkData };
			FUN_1427a1130(&unlinkedClass.States.table, &functor);
			FUN_14279b1b0(this, &unlinkedClass, &linkData);
		}
		else
		{
			linkData.bValid = false;
		}

		FUN_1426f51d0(pobjTypeInfo.p, &linkData, &rErrorHandler);
		if ((pobjTypeInfo.p->uiFlags & 3) == 3)
		{
			ObjectsToTypecheckA.Add(unlinkedClass.sName);
		}
		FUN_14278ed20(&unlinkedClass);
		FUN_142799190(&linkData);
	}
}
}   // namespace f4m_14279a000
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
