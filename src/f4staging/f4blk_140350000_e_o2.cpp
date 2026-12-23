// src/f4staging/f4blk_140350000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include <stdint.h>

// @f4 0x14035e010
namespace f4m_14035e010 {
// src: PC_PDB_2019 0x14035e010

template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    namespace Archive2
    {
        struct ClearRegistryEvent;
    }

    enum ErrorCode
    {
        ERROR_FLAG_NONE = 0
    };

    struct FileID
    {
        unsigned int uiFile;    // 0x0
        unsigned int uiExt;     // 0x4

        FileID() : uiFile(0), uiExt(0) {}
        FileID(unsigned int auiFile, unsigned int auiExt);
        // Q14: 64-bit conversion/assignment reproduces the engine's compose-and-split FileID copy.
        operator unsigned long long() const { return ((unsigned long long)uiExt << 32) | uiFile; }
        FileID& operator=(unsigned long long auiRaw)
        {
            uiFile = (unsigned int)auiRaw;
            uiExt = (unsigned int)(auiRaw >> 32);
            return *this;
        }
        FileID& operator=(const FileID& aRhs) { return *this = (unsigned long long)aRhs; }
    };

    struct ID : public FileID
    {
        unsigned int uiDir;     // 0x8

        ID() : FileID(), uiDir(0) {}
        ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt)
            : FileID(auiFile, auiExt), uiDir(auiDir) {}
    };

    template <class T0> class EntryDB;
    template <class T0, class T1> struct EntryDBTraits { struct CArgs; };
    template <class T0, class T1> class Entry;
    template <class T0, class T1> class RHandleType { public: void* pEntry; };
}

namespace BSPrecomputedVisibility
{
    class CellVisibilityData;

    namespace BSVisDB
    {
        struct DBTraits;

        BSResource::ErrorCode Request(const BSResource::ID& aID,
            BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> >& arHandle,
            unsigned int auiPriority);
    }

    typedef BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSVisDB::DBTraits, BSResource::EntryDB<BSVisDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSVisDB::DBTraits> > CellVisibilityHandle;
}

namespace BSBTreeFile
{
    template <class Key, class Value, unsigned int PageSize>
    struct PGFSEDL
    {
        typedef Key KeyType;

        struct LeafNode
        {
            union
            {
                Key Entries[PageSize / sizeof(Key)];   // 0x0
                struct
                {
                    Key unkEntries[PageSize / sizeof(Key) - 1];
                    unsigned long long unk0FF0;        // 0xFF0
                    unsigned int unk0FF8;              // 0xFF8
                    unsigned int uiCount;              // 0xFFC, bit 31 marks a leaf
                };
            };

            unsigned int QCount() const { return uiCount & 0x7FFFFFFF; }
            Key QEntry(unsigned int auiIndex) const { return Entries[auiIndex]; }
        };
    };

    template <class Pager, class Format, unsigned int Depth>
    class BPTree
    {
    public:
        typedef typename Format::LeafNode LeafNode;

        struct PageEntry
        {
            typename Format::LeafNode* pPage;   // 0x0
            unsigned long long uiPageID;        // 0x8
        };

        struct Cursor
        {
            PageEntry PageA[Depth];             // 0x0
            unsigned int uiPosA[Depth];         // 0x30
            unsigned int uiDepth;               // 0x3c
        };

        void* pPager;                           // 0x0
        typename Format::LeafNode* pRoot;       // 0x8
        unsigned long long uiRootPageID;        // 0x10
        unsigned int unk18;                     // 0x18
        unsigned int uiDepth;                   // 0x1c

        bool CursorGoto(Cursor& aCursor, const typename Format::KeyType& aKey) const;

        // Q14: early-return helper with out-params reproduces the inlined cursor validity check (setb/test/je and register order).
        bool QCursorLeafPos(const Cursor& aCursor, const LeafNode*& apLeaf, unsigned int& auiPos) const
        {
            if (aCursor.uiDepth != uiDepth)
                return false;
            apLeaf = aCursor.PageA[uiDepth - 1].pPage;
            auiPos = aCursor.uiPosA[uiDepth - 1];
            return auiPos < apLeaf->QCount();
        }
    };
}

namespace BGSCombinedCellGeometryDB
{
    class CDXInfoKey
    {
    public:
        unsigned long long HighBits;            // 0x0
        unsigned long long LowBits;             // 0x8

        static unsigned int TypeToExt(unsigned int auiType);
    };

    class LoadTask
    {
    public:
        void* pTaskVTable;                      // 0x0
        union                                   // 0x8: task key with IO priority in the top byte
        {
            unsigned long long uiTaskKey;
            struct
            {
                unsigned long long uiKey : 56;
                unsigned long long uiPriority : 8;
            };
        };
        unsigned char unk010[0x110];            // 0x10
        BSPrecomputedVisibility::CellVisibilityHandle hVis;   // 0x120
    };

    class CDX :
        public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
        public BSTSingletonSDM<CDX, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        class Pager;

        BSReadWriteLock RWLock;                 // 0xc
        unsigned int Pg;                        // 0x14
        BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3> Tr;   // 0x18

    private:
        void QueueVisibility(BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096>, 3>::Cursor& aCursor, const CDXInfoKey& aCellKey, LoadTask* apLoadTask);
    };

    typedef BSBTreeFile::PGFSEDL<CDXInfoKey, CDXInfoKey, 4096> CDXFormat;

    void CDX::QueueVisibility(BSBTreeFile::BPTree<CDX::Pager, CDXFormat, 3>::Cursor& aCursor, const CDXInfoKey& aCellKey, LoadTask* apLoadTask)
    {
        // Q14: hold HighBits in a local scalar so it stays in a register across CursorGoto (whose body is out of line here).
        const unsigned long long uiStartHighBits = (aCellKey.HighBits & ~0x7F) | 7;
        {
            const CDXInfoKey startVisKey = { uiStartHighBits, 0 };
            Tr.CursorGoto(aCursor, startVisKey);
        }

        const CDXFormat::LeafNode* pLeaf;
        unsigned int uiPos;
        if (Tr.QCursorLeafPos(aCursor, pLeaf, uiPos))
        {
            // Q14: binding to a by-value QEntry result loads both 64-bit fields before the key compare.
            const CDXInfoKey& key = pLeaf->QEntry(uiPos);
            if (key.HighBits == uiStartHighBits)
            {
                BSResource::ID id;
                id = BSResource::ID((unsigned int)(key.LowBits >> 32), (unsigned int)key.LowBits, CDXInfoKey::TypeToExt((unsigned int)key.HighBits & 0x7F));
                BSPrecomputedVisibility::BSVisDB::Request(id, apLoadTask->hVis, (unsigned int)apLoadTask->uiPriority);
            }
        }
    }
}
}   // namespace f4m_14035e010

// @f4 0x14035ee40
namespace f4m_14035ee40 {
extern "C" {
    void* FUN_140369150(void* param);
}

void FUN_14035ee40(void** param_ptr, void* value) {
    void* target = *param_ptr;
    void* result = FUN_140369150(target);
    *(void**)value = result;
}
}   // namespace f4m_14035ee40

// @f4 0x14035ee70
namespace f4m_14035ee70 {
extern "C" void FUN_14036cc50(void* self, void* arg);

struct VTable_14035ee70 {
    uint64_t unk_field_1[10];
    void* (__fastcall* getValue)(void* self);
};

struct Obj_14035ee70 {
    uint64_t unk_field_2[6];
    uint32_t unk_field_3;
    uint32_t state;
};

extern "C" uint32_t FUN_14035ee70(Obj_14035ee70** self, void* obj)
{
    Obj_14035ee70* target = *self;
    uint32_t result = 0;
    if (target->state != 6) {
        VTable_14035ee70* vtbl = *reinterpret_cast<VTable_14035ee70**>(obj);
        void* value = vtbl->getValue(obj);
        if (value != nullptr) {
            FUN_14036cc50(target, value);
        }
    }
    if (target->state == 6) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_14035ee70

// @f4 0x14035eed0
namespace f4m_14035eed0 {
extern "C" {
    void* FUN_140369150(void* param);
}

void FUN_14035eed0(void** param_ptr, void* value) {
    void* target = *param_ptr;
    void* result = FUN_140369150(target);
    *(void**)value = result;
}
}   // namespace f4m_14035eed0

// @f4 0x14035ef10
namespace f4m_14035ef10 {
// src: RTTI
class QueuedFile;
// src: RTTI
class TESBoundObject;
// src: symbol map
struct BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019 0x140160a20
class TESModel
{
public:
    void QueueChildData(QueuedFile* apFile, unsigned int auiFlags) const;  // src: PC_PDB_2019 0x140160a20
};

// src: PC_PDB_2019 0x140152c90
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiID);  // src: PC_PDB_2019 0x140152c90
};

// src: PC_PDB_2019 0x140362930
template <class T>
class BSTScrapSet
{
public:
    // src: symbol map
    struct Entry;
};

// src: PC_PDB_2019 0x140370a10
template <class K, class V, class E, class A, unsigned int N, unsigned int M>
class BSTBTreePolicy
{
public:
    // src: PC_PDB_2019 0x140370a10
    bool SetAtIfNotPresentImpl(const K& arKey, const K& arValue);

    bool Insert(K aKey)
    {
        return SetAtIfNotPresentImpl(aKey, aKey);
    }
};

typedef BSTBTreePolicy<TESBoundObject*, TESBoundObject*, BSTScrapSet<TESBoundObject*>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> BoundObjectSet_14035ef10;

// Reference view: base object at 0xe0, model lookup in vtable slot 144.
class Ref_14035ef10
{
public:
    virtual void unk00(); virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unka0(); virtual void unka8(); virtual void unkb0(); virtual void unkb8();
    virtual void unkc0(); virtual void unkc8(); virtual void unkd0(); virtual void unkd8();
    virtual void unke0(); virtual void unke8(); virtual void unkf0(); virtual void unkf8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158();
    virtual void unk160(); virtual void unk168(); virtual void unk170(); virtual void unk178();
    virtual void unk180(); virtual void unk188(); virtual void unk190();
    virtual Ref_14035ef10* unk198();
    virtual void unk1a0(); virtual void unk1a8(); virtual void unk1b0(); virtual void unk1b8();
    virtual void unk1c0(); virtual void unk1c8(); virtual void unk1d0(); virtual void unk1d8();
    virtual void unk1e0(); virtual void unk1e8(); virtual void unk1f0(); virtual void unk1f8();
    virtual void unk200(); virtual void unk208(); virtual void unk210(); virtual void unk218();
    virtual void unk220(); virtual void unk228(); virtual void unk230(); virtual void unk238();
    virtual void unk240(); virtual void unk248(); virtual void unk250(); virtual void unk258();
    virtual void unk260(); virtual void unk268(); virtual void unk270(); virtual void unk278();
    virtual void unk280(); virtual void unk288(); virtual void unk290(); virtual void unk298();
    virtual void unk2a0(); virtual void unk2a8(); virtual void unk2b0(); virtual void unk2b8();
    virtual void unk2c0(); virtual void unk2c8(); virtual void unk2d0(); virtual void unk2d8();
    virtual void unk2e0(); virtual void unk2e8(); virtual void unk2f0(); virtual void unk2f8();
    virtual void unk300(); virtual void unk308(); virtual void unk310(); virtual void unk318();
    virtual void unk320(); virtual void unk328(); virtual void unk330(); virtual void unk338();
    virtual void unk340(); virtual void unk348(); virtual void unk350(); virtual void unk358();
    virtual void unk360(); virtual void unk368(); virtual void unk370(); virtual void unk378();
    virtual void unk380(); virtual void unk388(); virtual void unk390(); virtual void unk398();
    virtual void unk3a0(); virtual void unk3a8(); virtual void unk3b0(); virtual void unk3b8();
    virtual void unk3c0(); virtual void unk3c8(); virtual void unk3d0(); virtual void unk3d8();
    virtual void unk3e0(); virtual void unk3e8(); virtual void unk3f0(); virtual void unk3f8();
    virtual void unk400(); virtual void unk408(); virtual void unk410(); virtual void unk418();
    virtual void unk420(); virtual void unk428(); virtual void unk430(); virtual void unk438();
    virtual void unk440(); virtual void unk448(); virtual void unk450(); virtual void unk458();
    virtual void unk460(); virtual void unk468(); virtual void unk470(); virtual void unk478();
    virtual TESModel* unk480() const;

    uint8_t pad08[0xe0 - 0x08];
    TESBoundObject* pBaseObject;
};

// Captured state: queued file (by reference), visited set, queue flags.
struct Captures_14035ef10
{
    QueuedFile** ppFile;
    BoundObjectSet_14035ef10* pVisited;
    uint32_t uiFlags;
};

// Queues the model of each newly seen base object for the given form id.
// src: PC_PDB_2019 0x14035ef10
int FUN_14035ef10(const Captures_14035ef10* self, uint32_t aID, void* __formal)
{
    Ref_14035ef10* form = (Ref_14035ef10*)TESForm::GetFormByNumericID(aID);
    if (form)
    {
        Ref_14035ef10* ref = form->unk198();
        if (ref)
        {
            if (self->pVisited->Insert(ref->pBaseObject))
            {
                if (const TESModel* model = ref->unk480())
                    model->QueueChildData(*self->ppFile, self->uiFlags);
            }
        }
    }
    return 1;
}
}   // namespace f4m_14035ef10

// @f4 0x14035efc0
namespace f4m_14035efc0 {
struct Registry;
struct RegisteredItem;

extern Registry* DAT_1458e3f88;

void FUN_14036df80(Registry* registry, RegisteredItem* item, uint64_t id);

// Hands out ids from a shared counter.
struct IdAssigner
{
    uint64_t* nextId;

    void FUN_14035efc0(RegisteredItem* item);
};

// Registers the item under the next id, then advances the counter.
void IdAssigner::FUN_14035efc0(RegisteredItem* item)
{
    FUN_14036df80(DAT_1458e3f88, item, *nextId);
    ++*nextId;
}
}   // namespace f4m_14035efc0
