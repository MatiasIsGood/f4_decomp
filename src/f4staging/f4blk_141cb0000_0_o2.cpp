// src/f4staging/f4blk_141cb0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141cb0030
namespace f4m_141cb0030 {
class BSEventFlag;

namespace BSResource
{
    class Stream
    {
    public:
        virtual ~Stream();
        virtual void DoOpen();
        virtual void DoClose();
        virtual void DoGetKey();
        virtual void DoGetInfo();
        virtual void DoClone();
        virtual void DoRead();
        virtual void DoReadAt();
        virtual void DoWrite();
        virtual void DoSeek();
        virtual void DoSetEndOfStream();
        virtual void DoPrefetchAt();
        virtual void DoStartBufferedRead(void* apBuffer, uint64_t auiSize, uint64_t auiPos, uint32_t auiPriority,
                                         volatile uint32_t* apuiTag, uint32_t* apuiTagVal, BSEventFlag* apEventFlag);

        uint32_t uiRefCount;
        uint32_t uiFlags;
    };
}

namespace BSTextureStreamer
{
    struct StreamDetailI
    {
        void* pVtable;
        bool bCompressed;
    };

    struct ChunkDesc
    {
        uint64_t uiOffset;
        uint32_t uiSize;
        uint32_t uiUncompSize;
        uint32_t uiFirstMip;
        uint32_t uiLastMip;
    };

    struct PreloadState;
    struct ReadState;

    struct Stream
    {
        StreamDetailI* pStreamDetail;
        const ChunkDesc* pChunkA;
        const uint32_t* puiUncompressedSizesA;
        PreloadState* pPreload;
        ReadState* pRead;
        BSEventFlag* pEventFlag;
        void* pShadowBuffer;
        uint32_t uiShadowBufferSize;
        uint32_t uiShadowAvail;
        uint32_t uiChunkCount;
        uint32_t uiCurrentChunk;
        uint32_t uiCurrentMip;
        uint32_t uiFirstAvailChunk;
        uint32_t uiLastAvailChunk;
    };

    struct ReadState
    {
        void* pBuffers[2];
        BSResource::Stream* spStream;
        char* pCurrentOut;
        uint64_t uiPos;
        volatile uint32_t uiTags[2];
        uint32_t uiTagVals[2];
        uint32_t uiBufferSize;
        uint32_t uiRemainFetch;
        uint32_t uiRemainIn;
        uint32_t uiUncompSize;
        uint32_t uiWhichFetch;
        uint32_t uiWhichWait;
        uint32_t uiToFetch;
        uint32_t uiChunkRemain;
        uint32_t uiChunkToFetch;
        uint32_t uiFetchingChunk;
        uint32_t uiPriority;

        void StartNextFetch(Stream& arStream);
    };
}

// src: PC_PDB_2019 0x141cb0030
void BSTextureStreamer::ReadState::StartNextFetch(BSTextureStreamer::Stream& arStream)
{
    if (uiRemainFetch == 0)
    {
        if (--uiChunkToFetch != 0)
        {
            ++uiFetchingChunk;
            uiRemainFetch = arStream.pChunkA[uiFetchingChunk].uiSize;
            uiPos = arStream.pChunkA[uiFetchingChunk].uiOffset;
        }
    }

    if (uiRemainFetch != 0)
    {
        uiToFetch = arStream.pStreamDetail->bCompressed
            ? ((uiRemainFetch < uiBufferSize) ? uiRemainFetch : uiBufferSize)
            : uiRemainFetch;
        uiWhichFetch ^= 1;
        uiTagVals[uiWhichFetch] = 0;
        uiTags[uiWhichFetch] = 0;

        if ((spStream->uiFlags & 1) == 0)
        {
            spStream->DoStartBufferedRead(
                pBuffers[uiWhichFetch],
                uiToFetch,
                uiPos,
                uiPriority,
                &uiTags[uiWhichFetch],
                &uiTagVals[uiWhichFetch],
                arStream.pEventFlag);
        }

        uiRemainFetch -= uiToFetch;
        uiPos += uiToFetch;
    }
}
}   // namespace f4m_141cb0030

// @f4 0x141cb0140
namespace f4m_141cb0140 {
struct Cls_141cb0140 {
    void* unk00;
    uint8_t unk08[0x28];
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" bool FUN_141cb0140(Cls_141cb0140* self)
{
    void* obj = self->unk00;
    void** vtbl = *reinterpret_cast<void***>(obj);
    uint64_t r = reinterpret_cast<uint64_t(*)(void*)>(vtbl[0x0a])(obj);

    void* obj2 = self->unk00;
    void** vtbl2 = *reinterpret_cast<void***>(obj2);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl2[0x04])(obj2, self->unk38);

    void* obj3 = self->unk00;
    void** vtbl3 = *reinterpret_cast<void***>(obj3);
    reinterpret_cast<void(*)(void*, void*)>(vtbl3[0x0b])(obj3, self->unk30);

    void* obj4 = self->unk00;
    void** vtbl4 = *reinterpret_cast<void***>(obj4);
    bool b = reinterpret_cast<bool(*)(void*)>(vtbl4[0x0c])(obj4);

    if (b) {
        void* obj5 = self->unk00;
        void** vtbl5 = *reinterpret_cast<void***>(obj5);
        uint32_t r2 = reinterpret_cast<uint32_t(*)(void*)>(vtbl5[0x0a])(obj5);
        self->unk3c = r2 - static_cast<uint32_t>(r);
    }
    return b;
}
}   // namespace f4m_141cb0140

// @f4 0x141cb01c0
namespace f4m_141cb01c0 {
// src: PC_PDB_2019 0x141cb01c0

extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct Ctx { uint32_t old; };

namespace BSTextureStreamer {

// Stand-in for the stream detail interface: only the virtual slots used here are given signatures.
struct StreamDetailI {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4(uint32_t size) = 0;
    virtual bool v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual char* v10() = 0;
    virtual void v11(void* buffer) = 0;
    virtual bool v12() = 0;
};

struct Stream {
    StreamDetailI* pStreamDetail;        // 0x00
    const void* pChunkA;                 // 0x08
    const uint32_t* puiUncompressedSizesA; // 0x10
    void* pPreload;                      // 0x18
    void* pRead;                         // 0x20
    void* pEventFlag;                    // 0x28
    void* pShadowBuffer;                 // 0x30
    uint32_t uiShadowBufferSize;         // 0x38
    uint32_t uiShadowAvail;              // 0x3c
    uint32_t uiChunkCount;               // 0x40
    uint32_t uiCurrentChunk;             // 0x44
    uint32_t uiCurrentMip;               // 0x48
    uint32_t uiFirstAvailChunk;          // 0x4c
    uint32_t uiLastAvailChunk;           // 0x50
};

bool DecompressThroughShadowBuffer(Stream& aStream, char*& arpRealOut)
{
    Ctx ctx;
    ctx.old = DAT_146a8c9c0;
    DAT_146a8c9c0 = 42;

    char* previous = aStream.pStreamDetail->v10();
    char* out = arpRealOut;
    aStream.pStreamDetail->v4(aStream.uiShadowBufferSize);
    aStream.pStreamDetail->v11(aStream.pShadowBuffer);
    bool result = aStream.pStreamDetail->v12();
    while (result) {
        char* current = aStream.pStreamDetail->v10();
        size_t count = static_cast<size_t>(current - previous);
        previous = aStream.pStreamDetail->v10();
        memcpy_s(out, count, aStream.pShadowBuffer, count);
        out += count;
        aStream.pStreamDetail->v4(aStream.uiShadowBufferSize);
        aStream.pStreamDetail->v11(aStream.pShadowBuffer);
        if (!aStream.pStreamDetail->v5())
            break;
        result = aStream.pStreamDetail->v12();
        if (result != true)
            break;
    }
    arpRealOut = out;
    DAT_146a8c9c0 = ctx.old;
    return result;
}

} // namespace BSTextureStreamer
}   // namespace f4m_141cb01c0

// @f4 0x141cb0300
namespace f4m_141cb0300 {
struct BPTree;
struct PagerCursor;
struct NativeDesc;
struct BSResourceID;

extern "C" bool FUN_141cb5540(BPTree* tree, PagerCursor* cursor, const BSResourceID* id);
extern "C" void FUN_141cb5bb0(BPTree* tree, PagerCursor* cursor, NativeDesc* desc);

// State captured by the pager's remove-through-cursor callback.  // src: PDB 1.10.155
struct PagerRemoveContext
{
    void* pager;          // +0   owner whose B+ tree starts 0x999f8 bytes in
    NativeDesc* desc;     // +8   descriptor mapped to the resource
    PagerCursor* cursor;  // +10  position of the resource in the tree
};

// Removes the given resource id from the pager's B+ tree.  // src: PDB 1.10.155
__int64 FUN_141cb0300(PagerRemoveContext* self, const BSResourceID* id)
{
    if (FUN_141cb5540((BPTree*)((char*)self->pager + 0x999f8), self->cursor, id))
        FUN_141cb5bb0((BPTree*)((char*)self->pager + 0x999f8), self->cursor, self->desc);
    return 1;
}
}   // namespace f4m_141cb0300

// @f4 0x141cb0590
namespace f4m_141cb0590 {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    std::aligned_storage<0x200, 8>::type managerState;

    ResourcePriorityQueue& GetPriorityQueue()
    {
        return *reinterpret_cast<ResourcePriorityQueue*>(&managerState + 1);
    }
};

extern ResourceManager* DAT_1458d0800;
void FUN_14010d0b0(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;
    bool FUN_141cb0590(Resource* const& entry) const;
};

bool SetResourcePriority::FUN_141cb0590(Resource* const& entry) const
{
    Resource* resource = entry;
    if (resource)
        FUN_14010d0b0(&DAT_1458d0800->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace f4m_141cb0590

// @f4 0x141cb0620
namespace f4m_141cb0620 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141cb0620(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141cb0620

// @f4 0x141cb0640
namespace f4m_141cb0640 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void FUN_1400ee6d0(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141cb0640(void* item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_141cb0640

// @f4 0x141cb0670
namespace f4m_141cb0670 {
void* FUN_141cb9c60(void* object, const unsigned char* key);
void FUN_141cb2b80(void* entry, unsigned char key);

// src: reasoned; looks the key up and, when found, passes the key byte on to FUN_141cb2b80. Name unknown.
void FUN_141cb0670(void* object, const unsigned char* key)
{
    void* entry = FUN_141cb9c60(object, key);
    if (entry) {
        FUN_141cb2b80(entry, *key);
    }
}
}   // namespace f4m_141cb0670

// @f4 0x141cb06d0
namespace f4m_141cb06d0 {
// src: PC_PDB_2019 0x141cb06d0
class BSFixedString
{
public:
    ~BSFixedString();
    void* pData;
};

namespace BSGraphics { struct TextureHeader; }
namespace BSResource { struct ID { unsigned int iFile; unsigned int iExt; unsigned int iDir; }; }

namespace BSTextureStreamer {
class Pager;
template <class H> struct NativeDesc
{
    char data[0x78];
    BSFixedString kName; // 0x78
};
}

namespace BSBTreeFile {

template <class T, class K, unsigned int N> struct PGFSEDL
{
    struct LeafNode
    {
        T EntryA[30];
        char pad[0xffc - sizeof(T) * 30];
        unsigned int uiCount; // 0xffc, high bit = leaf flag
    };
    template <class F> static void ClearEach(LeafNode* apNode, F& arFunctor);
};

template <class P, class S, unsigned int M> struct BPTree
{
    struct NOOPFunctor {};
};

template <class T, class K, unsigned int N>
template <class F>
void PGFSEDL<T, K, N>::ClearEach(LeafNode* apNode, F& arFunctor)
{
    unsigned int n = apNode->uiCount & 0x7fffffff;
    for (unsigned int i = 0; i < n; ++i)
        apNode->EntryA[i].~T();
    apNode->uiCount = 0x80000000;
}

typedef PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096> TexturePGFSEDL;
template void TexturePGFSEDL::ClearEach<BPTree<BSTextureStreamer::Pager, TexturePGFSEDL, 16>::NOOPFunctor>(TexturePGFSEDL::LeafNode*, BPTree<BSTextureStreamer::Pager, TexturePGFSEDL, 16>::NOOPFunctor&);

}
}   // namespace f4m_141cb06d0

// @f4 0x141cb09d0
namespace f4m_141cb09d0 {
// src: PC_PDB_2019 0x141cb09d0 (BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate)

struct NiTextureStub : NiRefObject {
    void ReleaseVia(NiTextureStub*& slot) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            slot->DeleteThis();
    }
};

template <class T>
struct NiPointerNoDtor {
    NiPointerNoDtor& operator=(const NiPointerNoDtor& rkPointer) {
        T* pOld = m_pObject;
        if (pOld != rkPointer.m_pObject) {
            if (rkPointer.m_pObject)
                rkPointer.m_pObject->IncRefCount();
            m_pObject = rkPointer.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

struct EntryStub {
    uint8_t m_unk00[0x20];
    NiPointerNoDtor<NiTextureStub> m_spTexture;  // +0x20
};

struct HandleStub {
    EntryStub* m_pEntry;
};

struct CreateLambdaStub {
    uint8_t m_unk[1];
};

extern int FUN_141b6e290(EntryStub* entry);
extern void FUN_141b6dca0(EntryStub* entry);
extern void FUN_141cb0410(const CreateLambdaStub* create, NiPointerNoDtor<NiTextureStub>* out);

bool FUN_141cb09d0(void* self, HandleStub* arHandle, const CreateLambdaStub* arCreate)
{
    bool result = false;
    if (arHandle->m_pEntry && FUN_141b6e290(arHandle->m_pEntry) == 1) {
        NiPointerNoDtor<NiTextureStub> created = { nullptr };
        FUN_141cb0410(arCreate, &created);

        NiPointerNoDtor<NiTextureStub>* __restrict dst = &arHandle->m_pEntry->m_spTexture;
        *dst = created;

        NiTextureStub* toRelease = created.m_pObject;
        FUN_141b6dca0(arHandle->m_pEntry);

        result = true;
        if (toRelease)
            toRelease->ReleaseVia(created.m_pObject);
    }
    return result;
}
}   // namespace f4m_141cb09d0

// @f4 0x141cb0c70
namespace f4m_141cb0c70 {
void FUN_141cb0c90(void* self, void** value);

void FUN_141cb0c70(void* self, void* value)
{
    void* saved = value;
    FUN_141cb0c90((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_141cb0c70

// @f4 0x141cb0c90
namespace f4m_141cb0c90 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSResource {
// The id of a resource file.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (12 bytes)
struct ID {
    uint32_t file;
    uint32_t extension;
    uint32_t directory;
};
}

namespace BSGraphics {
// The header of a texture.  src: modding community (Buffout 4 PDB, name)
struct TextureHeader;
}

namespace BSTextureStreamer {
// The description of a texture in the streamer's file.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct NativeDesc;

// The tree of textures in the streamer's file.  src: modding community (Buffout 4 PDB, name:
// BSBTreeFile::BPTree<BSTextureStreamer::Pager,...,16>)
class TextureTree {
public:
    // A place in the tree.  src: modding community (Buffout 4 PDB, name)
    struct Cursor;

    // BSBTreeFile::BPTree<...>::CursorGoto  // src: modding community (Buffout 4 PDB)
    bool FUN_141cb5540(Cursor& cursor, const BSResource::ID& id);
    // BSBTreeFile::BPTree<...>::CursorRemoveAt  // src: modding community (Buffout 4 PDB)
    void FUN_141cb5bb0(Cursor& cursor, NativeDesc<BSGraphics::TextureHeader>& desc);
};

// The texture streamer.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its tree at +0x999f8)
class Manager {
public:
    uint8_t pad00000[0x999f8];
    TextureTree tree;
};
}

// A hash table: a set of resource ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ResourceIDSet {
public:
    struct Entry {
        BSResource::ID key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BSResource::ID,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_141cb0c90(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_b4ccce7bfc1f0eaf25b9bd0b5299d209_: removes each texture id from the tree (its type has no name in C++).
struct RemoveTextures {
    void operator()(const BSResource::ID& id) const
    {
        if (manager->tree.FUN_141cb5540(cursor, id)) {
            manager->tree.FUN_141cb5bb0(cursor, desc);
        }
    }

    BSTextureStreamer::Manager* manager;
    BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>& desc;
    BSTextureStreamer::TextureTree::Cursor& cursor;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BSResource::ID const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ResourceIDSet::FUN_141cb0c90<SetForEachConstShimFunctor<RemoveTextures>>(SetForEachConstShimFunctor<RemoveTextures>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_141cb0c90

// @f4 0x141cb0d60
namespace f4m_141cb0d60 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt90(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[20]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[19]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[19]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[18] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[19] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[18] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_141cb0d60

// @f4 0x141cb0dd0
namespace f4m_141cb0dd0 {
struct TaggedRBNode_141cb0dd0 {
    TaggedRBNode_141cb0dd0** rootPtr;
    uint64_t entryField0;
    TaggedRBNode_141cb0dd0* left;
    TaggedRBNode_141cb0dd0* right;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141cb0dd0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141cb0dd0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141cb0dd0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void FUN_141cb19f0(TaggedRBNode_141cb0dd0*& root, TaggedRBNode_141cb0dd0* node);
extern void FUN_141cb18e0(TaggedRBNode_141cb0dd0*& root, TaggedRBNode_141cb0dd0* node);

static inline void RotateInline(TaggedRBNode_141cb0dd0*& root, TaggedRBNode_141cb0dd0* node) {
    TaggedRBNode_141cb0dd0* y = node->right;
    TaggedRBNode_141cb0dd0* p = node->GetParent();
    TaggedRBNode_141cb0dd0* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft_141cb0dd0(TaggedRBNode_141cb0dd0*& root, TaggedRBNode_141cb0dd0*& x, TaggedRBNode_141cb0dd0*& xParent) {
    TaggedRBNode_141cb0dd0* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode_141cb0dd0* wl = w->left;
    TaggedRBNode_141cb0dd0* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            FUN_141cb19f0(root, w);
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        FUN_141cb18e0(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141cb0dd0

// @f4 0x141cb0f10
namespace f4m_141cb0f10 {
class RBNodeLocal;

extern "C" {
void __fastcall FUN_141cb1950(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
void __fastcall FUN_141cb1a60(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
}

class RBNodeLocal {
public:
    uint8_t pad00[0x90];
    uint64_t uiParentPtrAndBlackBit;
    RBNodeLocal* pLeftChild;
    RBNodeLocal* pRightChild;

    __forceinline bool IsBlack() const { return (uiParentPtrAndBlackBit & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentPtrAndBlackBit & 1ULL); }
    __forceinline void SetBlack() { uiParentPtrAndBlackBit |= 1ULL; }
    __forceinline void SetRed() { uiParentPtrAndBlackBit &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack ? (uiParentPtrAndBlackBit | 1ULL) : (uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline RBNodeLocal* GetParent() const {
        return reinterpret_cast<RBNodeLocal*>(uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline void SetParent(RBNodeLocal* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pLeftChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pRightChild; }
};

struct DirRL {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pRightChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pLeftChild; }
};

template <typename Dir>
static __forceinline void RotateInline(RBNodeLocal*& arpTreeRoot, RBNodeLocal* apNode) {
    RBNodeLocal* pPivot = Dir::Right(apNode);
    RBNodeLocal* pParent = apNode->GetParent();
    RBNodeLocal* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x141cb0f10
bool FUN_141cb0f10(RBNodeLocal*& arpTreeRoot, RBNodeLocal*& arpChild, RBNodeLocal*& arpParent) {
    RBNodeLocal* pSibling = DirLR::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        FUN_141cb1950(&arpTreeRoot, arpParent);
        pSibling = DirLR::Right(arpParent);
    }
    RBNodeLocal* pNear = DirLR::Left(pSibling);
    RBNodeLocal* pFar = DirLR::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            FUN_141cb1a60(&arpTreeRoot, pSibling);
            pSibling = DirLR::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirLR::Right(pSibling)) {
            DirLR::Right(pSibling)->SetBlack();
        }
        FUN_141cb1950(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace f4m_141cb0f10
