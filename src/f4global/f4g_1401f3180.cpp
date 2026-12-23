#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

#include "BSReadWriteLock.h"
#include "BSIntrusiveRefCounted.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "Workshop_ExtraData.h"
#include "NiPointer.h"

class BGSKeyword;

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock *pLock;
};

class BaseExtraList {
public:
    BSExtraData *GetExtraData(unsigned char acType) const;
    BSExtraData *head;
    BSExtraData **tail;
    unsigned char *flags;
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    bool GetBendableSplineInfo(float *apfThickness, float *apfSlack, NiPoint3 *apHalfExtents, bool *apDetachedEnd) const;
    __forceinline BSExtraData *GetByType(unsigned char acType) const {
        BSAutoReadLock locker(ExtraRWLock);
        return ExtraData.GetExtraData(acType);
    }
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

// Slot one takes a keyword and instance data. The interface declares that slot without parameters.
struct KeywordQuery {
    virtual ~KeywordQuery();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const void *apInstanceData) const;
};

// The keyword base needs a typed second slot for the virtual query.
class KeywordReference : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public KeywordQuery {};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(RefrHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

class ConsoleLog {
public:
    void PrintLine(const char *apFormat, ...);
};
extern ConsoleLog *DAT_1458e0ae0;

class NiFile {
public:
    enum OpenMode { READ_ONLY, WRITE_ONLY, APPEND_ONLY, READ_WRITE };
    virtual ~NiFile();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual uint64_t WriteImpl(const void *apBuffer, uint64_t auiBytes);
    uint64_t Write(const void *apBuffer, uint64_t auiBytes) {
        uint64_t uiBytes = WriteImpl(apBuffer, auiBytes);
        absoluteCurrentPos += uiBytes;
        return uiBytes;
    }
    uint64_t absoluteCurrentPos;
    uint64_t bufferAllocSize, bufferReadSize, pos, currentFilePos;
    char *buffer;
    uint32_t systemFileFlags;
    void *systemFile;
    int mode;
    bool good;
};

class BSFile : public NiFile {
public:
    BSFile(const char *apName, NiFile::OpenMode aeMode, uint64_t auiBufferSize, bool abTextMode);
    virtual ~BSFile();
    void Close();
    template <class T> BSFile &operator<<(const T &arValue) {
        lastResult = Write(&arValue, sizeof(T));
        return *this;
    }
    bool useAuxBuffer;
    char *auxBuffer;
    int auxTrueFilePos;
    uint32_t auxBufferMinIndex, auxBufferMaxIndex;
    char fileName[260];
    uint64_t lastResult;
    char pad178[0x1b0 - 0x178];
};

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();
    void *scrapHeap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T entries[N];
        Page *next;
    };
    struct Iterator {
        T *value;
        Page *page;
        Iterator(T *apValue, Page *apPage) : value(apValue), page(apPage) {}
        void advance() {
            if (++value >= page->entries + N) {
                page = page->next;
                if (page)
                    value = page->entries;
            }
        }
    };
    BSTObjectArena() : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0), size(0) {}
    ~BSTObjectArena();
    uint32_t GetSize() const { return size; }
    Iterator end() const {
        T *current = endPos;
        if (tail && current >= tail->entries + N && tail->next)
            current = tail->next->entries;
        return Iterator(current, 0);
    }
    Iterator begin() const { return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head); }
    Page *head;
    Page **next;
    Page *tail;
    Page *freePages;
    T *endPos;
    T *beginPos;
    uint32_t size;
};

typedef BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> RefArena;

typedef BSTArray<PowerUtils::PowerGrid *, BSTArrayHeapAllocator> GridArray;
static inline bool GridEmpty(const GridArray &grids) { return grids.size == 0; }
static inline PowerUtils::PowerGrid **GridBegin(const GridArray &grids) {
    return GridEmpty(grids) ? 0 : static_cast<PowerUtils::PowerGrid **>(grids.data);
}
static inline PowerUtils::PowerGrid **GridEnd(const GridArray &grids) {
    if (GridEmpty(grids))
        return 0;
    return static_cast<PowerUtils::PowerGrid **>(grids.data) + grids.size;
}

struct GridIterator {
    PowerUtils::PowerGrid **current;
    GridIterator(PowerUtils::PowerGrid **p) : current(p) {}
    PowerUtils::PowerGrid *operator*() const { return *current; }
    GridIterator &operator++() { ++current; return *this; }
    bool operator!=(const GridIterator &other) const { return current != other.current; }
};

struct GatherGridItems {
    RefArena *gridReferencesA;
    RefArena *wiresA;
    uint32_t *powerGridCount;
};
struct GatherOffGridItems {
    RefArena *gridReferencesA;
    RefArena *offGridReferencesA;
};
struct GatherWireEndpoints {
    RefrHandle *hendpoint1;
    uint32_t *linkType1;
    RefrHandle *hendpoint2;
    uint32_t *linkType2;
};
struct ExportGrid {
    BSFile *exportFile;
};

// The grid visitors take their captures first and return the loop continuation flag.
extern int FUN_14021ba50(GatherGridItems *self, PowerUtils::PowerGrid *apGrid);
extern void FUN_140225b60(ExtraDataList *self, GatherOffGridItems &arFunctor, BGSKeyword *apKeyword);
extern int BSsprintf(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);
extern void FUN_14021b820(BSFile &arFile, TESObjectREFR &arRefr);
// The link visitor takes the wire list followed by the four captured references.
extern void FUN_140227a60(ExtraDataList *self, GatherWireEndpoints &arFunctor);
extern int FUN_14021bde0(ExportGrid *self, PowerUtils::PowerGrid *apGrid);

extern BGSKeyword *DAT_1458dfde8;
extern BGSKeyword *DAT_1458dff40;

static __forceinline void GatherEndpoints(TESObjectREFR &wire, RefrHandle &hendpoint2, RefrHandle &hendpoint1)
{
    uint32_t linkType1;
    uint32_t linkType2;
    ExtraDataList *pWireData = wire.spExtraList.pPtr;
    hendpoint2.iBits = DAT_1438cce04.iBits;
    hendpoint1.iBits = DAT_1438cce04.iBits;
    linkType1 = 0;
    linkType2 = 0;
    GatherWireEndpoints endpoints = { &hendpoint1, &linkType1, &hendpoint2, &linkType2 };
    FUN_140227a60(pWireData, endpoints);
}

static inline bool IsWorkshop(TESObjectREFR &arRefr)
{
    return DAT_1458dfde8 && reinterpret_cast<const KeywordReference &>(arRefr).HasKeyword(DAT_1458dfde8, 0);
}

namespace Workshop {
// src: PC_PDB_2019 0x1401f3180
bool ExportPowerGrid(TESObjectREFR &arRefr, const char *apFileName)
{
    bool bExported = false;
    const bool bWorkshop = IsWorkshop(arRefr);
    const uint8_t invalidName = !apFileName || !*apFileName;
    bool bNoItems = true;
    bool bFileError = true;
    if (bWorkshop) {
        if (invalidName <= 0) {
            ExtraData *pExtra = static_cast<ExtraData *>(arRefr.spExtraList.pPtr->GetByType(0xBF));
            if (pExtra) {
                uint32_t powerGridCount = 0;
                RefArena gridReferencesA;
                RefArena wiresA;
                {
                    GatherGridItems gather = { &gridReferencesA, &wiresA, &powerGridCount };
                    GridIterator it = GridBegin(pExtra->PowerGridA);
                    GridIterator end = GridEnd(pExtra->PowerGridA);
                    GridIterator *pIt = &it;
                    for (; it != end; ++*pIt) {
                        if (!FUN_14021ba50(&gather, *it))
                            break;
                    }
                }
                RefArena offGridReferencesA;
                {
                    GatherOffGridItems gather = { &gridReferencesA, &offGridReferencesA };
                    FUN_140225b60(arRefr.spExtraList.pPtr, gather, DAT_1458dff40);
                }
                bNoItems = !(gridReferencesA.size || offGridReferencesA.size || wiresA.size);
                if (!bNoItems) {
                    char buffer[512];
                    BSsprintf(buffer, sizeof(buffer), "%s.wpg", apFileName);
                    BSFile exportFile(buffer, NiFile::WRITE_ONLY, 0x2800, false);
                    bFileError = !exportFile.good;
                    if (!bFileError) {
                        exportFile << arRefr.GetFormID();
                        exportFile << gridReferencesA.GetSize();
                        for (RefArena::Iterator it = gridReferencesA.begin(), end = gridReferencesA.end();
                             it.value != end.value; it.advance()) {
                            TESObjectREFR *pRef = *it.value;
                            FUN_14021b820(exportFile, *pRef);
                            uint32_t formID = pRef->GetFormID();
                            ConsoleLog *pLog = DAT_1458e0ae0;
                            pLog->PrintLine("Exported Reference: %s(%08x)", pRef->GetFormEditorID(), formID);
                        }
                        exportFile << offGridReferencesA.GetSize();
                        for (RefArena::Iterator it = offGridReferencesA.begin(), end = offGridReferencesA.end();
                             it.value != end.value; it.advance()) {
                            TESObjectREFR *pRef = *it.value;
                            FUN_14021b820(exportFile, *pRef);
                            uint32_t formID = pRef->GetFormID();
                            ConsoleLog *pLog = DAT_1458e0ae0;
                            pLog->PrintLine("Exported Reference: %s(%08x)", pRef->GetFormEditorID(), formID);
                        }
                        exportFile << wiresA.GetSize();
                        for (RefArena::Iterator it = wiresA.begin(), end = wiresA.end();
                             it.value != end.value; it.advance()) {
                            TESObjectREFR *pWire = *it.value;
                            FUN_14021b820(exportFile, *pWire);
                            RefrHandle hendpoint2;
                            RefrHandle hendpoint1;
                            GatherEndpoints(*pWire, hendpoint2, hendpoint1);
                            NiPointer<TESObjectREFR> spendpoint1;
                            FUN_14000ab60(hendpoint1, spendpoint1);
                            NiPointer<TESObjectREFR> spendpoint2;
                            FUN_14000ab60(hendpoint2, spendpoint2);
                            ExtraDataList *pSpline = pWire->spExtraList.pPtr;
                            float thickness = 0.0f;
                            float slack = 0.0f;
                            NiPoint3 halfExtents;
                            float windSensibility = 0.0f;
                            float flexibility = 0.0f;
                            bool endDetached = false;
                            pSpline->GetBendableSplineInfo(&thickness, &slack, &halfExtents, &endDetached);
                            exportFile << spendpoint1->GetFormID() << spendpoint2->GetFormID() << thickness << slack;
                            exportFile.Write(&halfExtents, sizeof(halfExtents));
                            exportFile << windSensibility << flexibility << static_cast<uint32_t>(endDetached);
                            ConsoleLog *pLog = DAT_1458e0ae0;
                            pLog->PrintLine("Exported Wire Reference: %s(%08x)", pWire->GetFormEditorID(), pWire->GetFormID());
                        }
                        exportFile << powerGridCount;
                        {
                            ExportGrid exporter = { &exportFile };
                            GridIterator it = GridBegin(pExtra->PowerGridA);
                            GridIterator end = GridEnd(pExtra->PowerGridA);
                            for (; it != end; ++it) {
                                if (!FUN_14021bde0(&exporter, *it))
                                    break;
                            }
                        }
                        bExported = true;
                    }
                    exportFile.Close();
                }
            }
        }
        if (!bExported) {
            if (invalidName)
                DAT_1458e0ae0->PrintLine("Invalid filename provided.");
            else if (bNoItems)
                DAT_1458e0ae0->PrintLine("The Workshop has no power grid items to export.");
            else if (bFileError)
                DAT_1458e0ae0->PrintLine("Could not create the file '%s'", apFileName);
        }
    } else {
        DAT_1458e0ae0->PrintLine("Reference is not a Workshop Activator.");
    }
    return bExported;
}
}
