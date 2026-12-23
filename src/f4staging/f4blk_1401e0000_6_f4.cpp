// src/f4staging/f4blk_1401e0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdlib>
#include <new>

// @f4 0x1401e63e0
namespace f4m_1401e63e0 {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TexEntry;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TexEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            TexEntry* pEnt = pEntry;
            if (pEnt) {
                EntryDB<BSTextureDB::DBTraits>* pDB = DAT_1458d0800;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEnt)) {
                    // The ring slot before the current one; kept as add/and like the shipped code.
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 63;
                    pDB->aQueues[ruiPrev & 63].Push(pEnt);
                }
            }
        }
    };
}

class ScreenSplatterTextureManager {
public:
    BSResource::RHandleType<TexEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Handles[3];
    bool bComplete[3];
    ~ScreenSplatterTextureManager();
};

// src: PC_PDB_2019 0x1401e63e0
ScreenSplatterTextureManager::~ScreenSplatterTextureManager() {
}
}   // namespace f4m_1401e63e0

// @f4 0x1401e6b20
namespace f4m_1401e6b20 {
class BSFixedString  // src: RTTI
{
public:
	~BSFixedString();

	BSFixedString* FUN_141b41ca0();  // construct empty
	BSFixedString& FUN_141b41ed0(const BSFixedString& a_rhs);  // assign
	uint32_t FUN_141b42170() const;  // length

	const char* data;  // 00
};

struct NameEntry
{
	BSFixedString name;       // 00
	BSFixedString shortName;  // 08
};

struct NameTable
{
	NameEntry* FUN_14055f600(int32_t a_index);
};

struct SceneRoot
{
	void* FUN_141c93980(const BSFixedString& a_name, bool a_recursive, bool a_exact);
};

void* FUN_1401e6b20(NameTable* a_table, SceneRoot* a_root, const int32_t* a_index, bool a_short)
{
	void* result = 0;
	if (*a_index < 0x1A) {
		BSFixedString name;
		name.FUN_141b41ca0();
		if (a_table) {
			NameEntry* entry = a_table->FUN_14055f600(*a_index);
			if (entry)
				name.FUN_141b41ed0(a_short ? entry->shortName : entry->name);
		}
		if (name.FUN_141b42170())
			result = a_root->FUN_141c93980(name, true, true);
	}
	return result;
}
}   // namespace f4m_1401e6b20

// @f4 0x1401e6f70
namespace f4m_1401e6f70 {
class BSFixedString
{
public:
    explicit BSFixedString(const char* text);

private:
    const void* entry;
};

class BGSEquipSlot;

struct EquipSlotData
{
    BGSEquipSlot* slot;
    BSFixedString node;
};

class BGSEquipIndex
{
public:
    unsigned int GetIndex() const { return index; }

private:
    unsigned int index;
};

struct EquipSlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

class TESRace
{
public:
    const BSFixedString& GetEquipSlotNode(BGSEquipIndex equipIndex) const;

private:
    unsigned char precedingRaceData[0x5d8];
    EquipSlotArray equipSlots;
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern "C" void FUN_142b57d10();

// src: PC_PDB_2019 0x1401e6f70
const BSFixedString& TESRace::GetEquipSlotNode(BGSEquipIndex equipIndex) const
{
    const unsigned int index = equipIndex.GetIndex();
    if (index < equipSlots.size)
        return static_cast<const EquipSlotData*>(equipSlots.data)[index].node;

    const unsigned int initialized = DAT_1458d4178;
    if (!(initialized & 1))
    {
        DAT_1458d4178 = initialized | 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        std::atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_1401e6f70
