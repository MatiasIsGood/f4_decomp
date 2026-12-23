// src/f4staging/f4blk_1414a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

// @f4 0x1414af0b0
namespace f4m_1414af0b0 {
struct Slot_1414af0b0 {
    uint64_t f0;
};

struct Block_1414af0b0 {
    Slot_1414af0b0 slots[32];
    Block_1414af0b0* next;
};

struct BlockQueue_1414af0b0 {
    Block_1414af0b0* head;
    Block_1414af0b0** tailPtr;
    Block_1414af0b0* tail;
    Block_1414af0b0* freeList;
    Slot_1414af0b0* writeCur;
    Slot_1414af0b0* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_1414af0b0* blk);
    void FUN_1414af0b0();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_1414af0b0::FUN_1414af0b0() {
    while (count != 0) {
        ++readCur;
        Slot_1414af0b0* end = reinterpret_cast<Slot_1414af0b0*>(&head->next);
        if (readCur >= end) {
            Block_1414af0b0* next = *reinterpret_cast<Block_1414af0b0**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_1414af0b0* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_1414af0b0* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_1414af0b0

// @f4 0x1414af1e0
namespace f4m_1414af1e0 {
struct Object;

struct Member10_Object
{
	char data[0x38];
};

struct Member48_Object
{
	char data[0x38];
};

struct Member80_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	Member48_Object k48;
	Member80_Object k80;
};

extern unsigned __int64 DAT_145b02980;
extern void* DAT_142dba140[];
extern void* DAT_142c56428[];
void FUN_141b714c0();
void FUN_1414af0b0(void*);

void FUN_1414af1e0(Object* apThis)
{
	apThis->pVtable = DAT_142dba140;
	FUN_141b714c0();
	FUN_1414af0b0(&apThis->k80);
	FUN_1414af0b0(&apThis->k48);
	FUN_1414af0b0(&apThis->k10);
	apThis->pVtable = DAT_142c56428;
	DAT_145b02980 = 0;
}
}   // namespace f4m_1414af1e0

// @f4 0x1414af2a0
namespace f4m_1414af2a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x37];
    unsigned char m48; // +0x48
    uint8_t pad49[0x37];
    unsigned char m80; // +0x80
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c56428[];
extern unsigned char DAT_142dba140[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145b02980;
void* FUN_1414af0b0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b714c0(Object*, int);

void* FUN_1414af2a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dba140;
    FUN_141b714c0(apArg1, apArg2);
    FUN_1414af0b0(&apArg1->m80);
    FUN_1414af0b0(&apArg1->m48);
    FUN_1414af0b0(&apArg1->m10);
    apArg1->m0 = DAT_142c56428;
    DAT_145b02980 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1414af2a0

// @f4 0x1414af340
namespace f4m_1414af340 {
void* FUN_1414afaa0(void*, void*);

int FUN_1414af340(void* apArg1, void* apArg2)
{
    void* result = FUN_1414afaa0(apArg1, apArg2);
    if (result != 0)
    {
        *(void**)result = *(void**)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x30);
    value--;
    return value;
}
}   // namespace f4m_1414af340

// @f4 0x1414af370
namespace f4m_1414af370 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_1414af370() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_1414af370() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1414af370

// @f4 0x1414af3e0
namespace f4m_1414af3e0 {
struct _1414af3e0_Item {
    uint8_t data[0x8];
};

struct _1414af3e0_Page {
    _1414af3e0_Item items[32];
    _1414af3e0_Page* next;
};


struct _1414af3e0_ChunkQueue {
    _1414af3e0_Page* head;
    _1414af3e0_Page** tailNext;
    _1414af3e0_Page* tail;
    _1414af3e0_Page* freeList;
    _1414af3e0_Item* headPtr;
    _1414af3e0_Item* tailEnd;
    uint32_t count;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall FUN_141b137e0(_1414af3e0_ChunkQueue* q, _1414af3e0_Page* page);

// Drains remaining items and releases or recycles queued pages.
void _1414af3e0_ChunkQueue::Clear(bool freeChunks) {
    while (count != 0) {
        ++tailEnd;
        if (tailEnd >= head->items + 32) {
            _1414af3e0_Page* nxt = head->next;
            if (head == tail) {
                headPtr = NULL;
                tailEnd = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                tailEnd = (_1414af3e0_Item*)nxt;
            }
            if (freeChunks) {
                FUN_141b137e0(this, head);
            } else {
                head->next = freeList;
                freeList = head;
            }
            head = nxt;
        }
        --count;
    }
    while (head) {
        _1414af3e0_Page* nxt = head->next;
        if (head == tail) {
            headPtr = NULL;
            tailEnd = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            tailEnd = (_1414af3e0_Item*)nxt;
        }
        if (freeChunks) {
            FUN_141b137e0(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nxt;
    }
    tail = NULL;
    headPtr = NULL;
    tailEnd = NULL;
    tailNext = &head;
    if (freeChunks) {
        while (freeList) {
            _1414af3e0_Page* nxt = freeList->next;
            FUN_141b137e0(this, freeList);
            freeList = nxt;
        }
    }
}
}   // namespace f4m_1414af3e0

// @f4 0x1414af510
namespace f4m_1414af510 {
extern "C" void FUN_141b137e0(void* q, void* page);

struct Page_1414af510 {
    uint64_t items[32];
    Page_1414af510* next;
};

struct ChunkQueue_1414af510 {
    Page_1414af510* head;
    Page_1414af510** tailNext;
    Page_1414af510* tail;
    Page_1414af510* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1414af510(ChunkQueue_1414af510* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_1414af510* cur = q->head;
    uint64_t* pageEnd = cur->items + 32;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_1414af510* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        FUN_141b137e0(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_1414af510* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_1414af510

// @f4 0x1414af600
namespace f4m_1414af600 {
// BSTSingletonSDM<AnimationFileListener,BSTSingletonSDMOpStaticBuffer>::InitSDM  // src: PDB 1.10.155
extern unsigned __int64 DAT_145b02980;
extern unsigned char DAT_145b02990[];

extern "C" unsigned __int64 FUN_1414aefb0(unsigned char* pBuffer);

void FUN_1414af600(void)
{
    if (DAT_145b02980 == 0)
        DAT_145b02980 = FUN_1414aefb0(DAT_145b02990);
}
}   // namespace f4m_1414af600

// @f4 0x1414af630
namespace f4m_1414af630 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145b02980;
extern SingletonSource DAT_145b02990;
Singleton* FUN_1414aefb0(SingletonSource* source);

// Creates the global object on first use.
void FUN_1414af630()
{
    if (!DAT_145b02980)
        DAT_145b02980 = FUN_1414aefb0(&DAT_145b02990);
}
}   // namespace f4m_1414af630

// @f4 0x1414af660
namespace f4m_1414af660 {
// `anonymous_namespace'::AnimationFileListener: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_AnimationFileListener {
public:
    virtual ~Anonymous_namespace_AnimationFileListener();
};

extern Anonymous_namespace_AnimationFileListener* g_145b02980;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::AnimationFileListener,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_AnimationFileListenerSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_AnimationFileListenerSDM::KillSDM()
{
    if (g_145b02980) {
        g_145b02980->~Anonymous_namespace_AnimationFileListener();
        g_145b02980 = nullptr;
    }
}
}   // namespace f4m_1414af660

// @f4 0x1414af690
namespace f4m_1414af690 {
// `anonymous_namespace'::AnimationFileListener: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_AnimationFileListener {
public:
    virtual ~Anonymous_namespace_AnimationFileListener();
};

extern Anonymous_namespace_AnimationFileListener* g_145b02980;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::AnimationFileListener,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::AnimationFileListener>>>
struct Anonymous_namespace_AnimationFileListenerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_AnimationFileListenerSDMBase::KillSDM()
{
    if (g_145b02980) {
        g_145b02980->~Anonymous_namespace_AnimationFileListener();
        g_145b02980 = nullptr;
    }
}
}   // namespace f4m_1414af690

// @f4 0x1414af6e0
namespace f4m_1414af6e0 {
class BSFixedString;

// src: PDB 1.10.155 - the sink's answer to an event: carry on, or stop the notification.
enum BSEventNotifyControl
{
    BSEventNotifyControl_kContinue = 0,
    BSEventNotifyControl_kStop = 1
};

template <class TEvent>
class BSTEventSource;

namespace BSResource
{
    // src: PDB 1.10.155
    enum ErrorCode
    {
        EC_FILE_ERROR = 3,
        EC_INVALID_PARAM = 7
    };

    // src: PDB 1.10.155
    struct ID
    {
        unsigned __int64 data[2];
    };

    namespace Archive2
    {
        // src: PDB 1.10.155 - walks the file names of an opened archive.
        class DataReader
        {
        public:
            const char* QCurrentString() const;
            unsigned int QCurrentStringLength() const;
            ErrorCode NextString() const;

        private:
            unsigned __int64 m_spStream;
            unsigned __int64 m_pDataLoader;
            unsigned __int64 m_pStringLoader;
            unsigned int m_totalFiles;
        };

        // src: PDB 1.10.155
        struct RegisteredEvent
        {
            DataReader Reader;            // 0x00
            BSResource::ID NameID;        // 0x20
            const char* pNameText;        // 0x30
            unsigned int ContentsFormat;  // 0x38
            unsigned int FileCount;       // 0x3c
        };
    }
}

// src: PDB 1.10.155 - a subgraph is identified by the number at the end of its file name.
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;

    SubgraphIdentifier(unsigned __int64 identifier);
};

// src: PDB 1.10.155 - the fixed-length string the path helpers fill in: a 260 character buffer, the
// pointer to the part in use (the buffer itself, or a name that did not fit) and its length. The
// buffer is 16 byte aligned, the way the helpers expect it.
struct __declspec(align(16)) BSStaticStringT
{
    char sBuffer[260];       // 0x000
    char* pString;           // 0x108
    unsigned short sLen;     // 0x110
    unsigned short sMaxLen;  // 0x112

    void Clear()
    {
        pString = nullptr;
        sLen = 0;
        sMaxLen = 0;
    }
};

// The three parts one archive entry name is split into, emptied together before the helpers
// fill them in.
struct FilePathStrings
{
    BSStaticStringT file;   // 0x000
    BSStaticStringT path;   // 0x120
    BSStaticStringT ext;    // 0x240

    FilePathStrings()
    {
        path.Clear();
        file.Clear();
        ext.Clear();
    }
};

// src: PDB 1.10.155 - the arena that collects the subgraphs of one kind of animation file.
struct BSTObjectArena
{
    unsigned char m_storage[0x38];
};

// src: PC_PDB_2019 0x141b457e0 - splits a path into its directory and its file name.
bool FUN_141b457e0(const char* pPath, BSStaticStringT& pathOut, BSStaticStringT& fileOut);
// src: PC_PDB_2019 0x141b458a0 - splits a file name into its stem and its extension.
bool FUN_141b458a0(const char* pPath, BSStaticStringT& fileOut, BSStaticStringT& extOut);
// src: PC_PDB_2019 0x1414afaa0 - Reserve: hands out the next free slot of the arena.
void* FUN_1414afaa0(BSTObjectArena* pArena);
// src: PC_PDB_2019 0x1414a5c60 - the animation database name, kept as an interned string.
const BSFixedString& FUN_1414a5c60();
// src: PC_PDB_2019 0x14164aef0 - the relative path of the animation speed information data.
const char* FUN_14164aef0();
// src: PC_PDB_2019 0x14160e020 - the relative path of the animation offset data.
const char* GetMeshesAnimTextDataAnimationOffsetsPath();
// src: PC_PDB_2019 0x1416ab5c0 - the relative path of the animation stance data.
const char* GetMeshesAnimTextDataAnimationStanceDataPath();
// src: PC_PDB_2019 0x141b42020 - compares an interned string with a plain one.
bool operator==(const BSFixedString& lhs, const char* rhs);

// The archive the animation system reads whole, and the suffix that marks a DLC archive carrying
// animation data.
extern const char* DAT_143828f38;  // "Fallout4 - Animations.ba2"
extern const char* DAT_143828f50;  // "Main.ba2"

// src: PC_PDB_2019 0x1414af6e0 - the sink slot the archives notify when a file was registered.
class AnimationFileListener
{
public:
    BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent& arEvt,
                                      BSTEventSource<BSResource::Archive2::RegisteredEvent>* arSource);

private:
    unsigned __int64 m_vftable;            // 0x00
    unsigned __int64 m_singletonStorage;   // 0x08
    BSTObjectArena AnimationOffsetSubgraphsWithFileA;  // 0x10
    BSTObjectArena SpeedInfoSubgraphsWithFileA;        // 0x48
    BSTObjectArena StanceSubgraphsWithFileA;           // 0x80
};

// src: PC_PDB_2019 0x1414af6e0
BSEventNotifyControl AnimationFileListener::ProcessEvent(const BSResource::Archive2::RegisteredEvent& arEvt,
                                                         BSTEventSource<BSResource::Archive2::RegisteredEvent>*)
{
    // Only the animation archive and the DLC archives that end in "Main.ba2" carry animation files.
    bool bIsAnimationArchive = _stricmp(DAT_143828f38, arEvt.pNameText) == 0;
    if (!bIsAnimationArchive)
    {
        const size_t nameLen = strlen(arEvt.pNameText);
        const size_t suffixLen = strlen(DAT_143828f50);
        if (nameLen > suffixLen)
            bIsAnimationArchive = _stricmp(&arEvt.pNameText[nameLen - suffixLen], DAT_143828f50) == 0;
    }
    if (!bIsAnimationArchive)
        return BSEventNotifyControl_kContinue;

    for (const char* pEntry = arEvt.Reader.QCurrentString();
         arEvt.Reader.QCurrentStringLength() != 0;
         pEntry = arEvt.Reader.QCurrentString())
    {
        FilePathStrings paths;

        if (FUN_141b458a0(pEntry, paths.file, paths.ext))
        {
            const char* pExt = paths.ext.pString ? paths.ext.pString : "";
            if (operator==(FUN_1414a5c60(), pExt))
            {
                const char* pFileName = paths.file.pString ? paths.file.pString : "";
                if (FUN_141b457e0(pFileName, paths.path, paths.file))
                {
                    if (_stricmp(GetMeshesAnimTextDataAnimationOffsetsPath(), paths.path.pString ? paths.path.pString : "") == 0)
                    {
                        SubgraphIdentifier subgraphID(_strtoui64(paths.file.pString ? paths.file.pString : "", nullptr, 10));
                        void* pSlot = FUN_1414afaa0(&AnimationOffsetSubgraphsWithFileA);
                        if (pSlot)
                            *(unsigned __int64*)pSlot = subgraphID.ulIdentifier;
                    }
                    else if (_stricmp(FUN_14164aef0(), paths.path.pString ? paths.path.pString : "") == 0)
                    {
                        SubgraphIdentifier speedInfoID(_strtoui64(paths.file.pString ? paths.file.pString : "", nullptr, 10));
                        void* pSlot = FUN_1414afaa0(&SpeedInfoSubgraphsWithFileA);
                        if (pSlot)
                            *(unsigned __int64*)pSlot = speedInfoID.ulIdentifier;
                    }
                    else if (_stricmp(GetMeshesAnimTextDataAnimationStanceDataPath(), paths.path.pString ? paths.path.pString : "") == 0)
                    {
                        SubgraphIdentifier stanceID(_strtoui64(paths.file.pString ? paths.file.pString : "", nullptr, 10));
                        void* pSlot = FUN_1414afaa0(&StanceSubgraphsWithFileA);
                        if (pSlot)
                            *(unsigned __int64*)pSlot = stanceID.ulIdentifier;
                    }
                }
            }
        }

        arEvt.Reader.NextString();
    }

    return BSEventNotifyControl_kContinue;
}
}   // namespace f4m_1414af6e0

// @f4 0x1414afa20
namespace f4m_1414afa20 {
// The page allocator of an object arena: pages from the game heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaHeapAlloc {
public:
    // BSTObjectArenaHeapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b137e0(void* block);
};

// class key unknown (no RTTI)
class SubgraphIdentifier {
public:
    uint8_t bytes[0x8];  // src: reasoned (the page holds 32 items)
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        FUN_141b137e0(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_1414afa20

// @f4 0x1414afaa0
namespace f4m_1414afaa0 {
// One block of the pool: 32 slots and the link to the next block.
struct Block1414afaa0 {
    void* slots[32];
    Block1414afaa0* next;
};

struct SlotPool1414afaa0 {
    void* unk00;
    Block1414afaa0** tailLink;
    Block1414afaa0* current;
    Block1414afaa0* freeBlocks;
    void** cursor;
    Block1414afaa0* first;
    uint32_t count;
};

Block1414afaa0* FUN_141b13790(SlotPool1414afaa0* pool, uint32_t size);

// Hands out the next free slot, starting a new block when the current one is full.
void** FUN_1414afaa0(SlotPool1414afaa0* pool)
{
    if (!pool->current || pool->cursor == pool->current->slots + 32) {
        Block1414afaa0* block = pool->freeBlocks;
        if (block)
            pool->freeBlocks = block->next;
        else
            block = FUN_141b13790(pool, sizeof(Block1414afaa0));
        if (block) {
            block->next = nullptr;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->slots;
        if (!pool->first)
            pool->first = block;
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1414afaa0

// @f4 0x1414afb60
namespace f4m_1414afb60 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_1414afb60() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_1414afb60() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1414afb60
