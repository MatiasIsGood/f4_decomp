// src/f4staging/f4blk_1421e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421e3040
namespace f4m_1421e3040 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeShape.cpp, TreeCacheShapeLayer::updateSortKey (and GetShapeNodeData/GetMeshProvider/GetMorphRatio)
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.h (EntryRef), Render_Bundle.h (SortKey, BundleEntry::ClearBundle), Render_TreeCacheNode.h
// src: PC_PDB_2019 0x1421e3040

typedef unsigned int UInt32;
typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;

namespace Scaleform {

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    mutable unsigned RefCount;
    void AddRef() const { ++RefCount; }
    void Release() const;
};

template<class C> class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    void Clear()
    {
        if (pObject) pObject->Release();
        pObject = 0;
    }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }
};

template<class T> struct ListNode
{
    T* pPrev;
    T* pNext;
};

namespace Render {

enum SortKeyType { SortKey_None, SortKey_PrimitiveFill, SortKey_MeshProvider };

typedef void* SortKeyData;

struct SortKeyInterface
{
    SortKeyType Type;
    unsigned    Flags;

    virtual ~SortKeyInterface() {}
    virtual void AddRef(SortKeyData) {}
    virtual void Release(SortKeyData) {}
};

class BundleEntry;
class TreeCacheNode;
class TreeCacheRoot;
class Image;
class ShapeMeshProvider;
class Renderer2DImpl;

class Bundle : public RefCountNTSImpl
{
public:
    void RemoveEntry(BundleEntry* entry);
};

class SortKey
{
protected:
    SortKeyInterface* pImpl;
    SortKeyData       Data;

    void addRef() const  { pImpl->AddRef(Data); }
    void release() const { pImpl->Release(Data); }
public:
    SortKey(const SortKey& src) : pImpl(src.pImpl), Data(src.Data) { addRef(); }
    ~SortKey() { release(); }

    SortKeyType GetType() const { return pImpl->Type; }

    SortKey& operator = (const SortKey& src)
    {
        src.addRef();
        release();
        pImpl = src.pImpl;
        Data  = src.Data;
        return *this;
    }
};

class BundleEntry
{
private:
    BundleEntry*  pNextPattern;
public:
    BundleEntry*  pChain;
    UInt16        ChainHeight;
    UInt16        IndexHint;
    SortKey       Key;
    Ptr<Bundle>   pBundle;
    bool          Removed;
    TreeCacheNode* pSourceNode;

    inline void    ClearBundle();
    inline void    clearBundlePtr();
};

void BundleEntry::ClearBundle()
{
    if (pBundle)
    {
        Ptr<Bundle> oldBundle = pBundle;
        oldBundle->RemoveEntry(this);
    }
    clearBundlePtr();
}

inline void BundleEntry::clearBundlePtr()
{
    pBundle.Clear(); IndexHint = 0;
}

namespace ContextImpl {

class Entry;
struct SnapshotPage;
struct EntryPage;
class Snapshot;

class EntryData
{
public:
    virtual ~EntryData();
};

class Entry
{
public:
    Entry* pPrev;
    Entry* pNext;
    EntryData* pNative;
    void* pRenderer;
    Entry* pParent;
    void* PNode[2];

    inline const EntryData* GetDisplayDataBase() const;
};

struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryData* pData[72];

    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage : public ListNode<EntryPage>
{
    unsigned UseCount;
    Snapshot* pSnapshot;
    SnapshotPage* pSnapshotPage;
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[72];
};

class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryData* GetDisplayData() const
    {
        return pPage->pDisplaySnapshotPage->GetCleanData(Index);
    }
};

const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}

}

class TreeNode : public ContextImpl::Entry
{
public:
    class NodeData : public ContextImpl::EntryData
    {
    public:
        char Pad08[0x90 - 0x08];
        ShapeMeshProvider* pMeshProvider;
        float MorphRatio;
    };
    inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};

class MeshKey
{
public:
    void Release();
};

class HMatrix
{
    void* pHandle;
};

template<class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
};

typedef Rect<float> RectF;

enum { Update_Pattern = 0x1000000, Change_Matrix = 1 };

class TreeCacheRoot
{
public:
    void AddToDepthUpdate(TreeCacheNode* node, unsigned flags);
};

class TreeCacheNode : public ListNode<TreeCacheNode>
{
public:
    virtual ~TreeCacheNode();
    TreeCacheRoot*          pRoot;
    TreeNode*               pNode;
    Renderer2DImpl*         pRenderer2D;
    TreeCacheNode*          pParent;
    void*                   Effects;
private:
    TreeCacheNode*          pMask;
public:
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    unsigned                UpdateFlags;
    TreeCacheNode*          pNextUpdate;
    RectF                   SortParentBounds;
    void*                   Pad68;

    unsigned    GetFlags() const { return Flags; }
    TreeCacheNode* GetParent() const { return pParent; }
};

class TreeCacheMeshBase : public TreeCacheNode
{
public:
    BundleEntry SorterShapeNode;
    HMatrix     M;
};

class TreeCacheShapeLayer : public TreeCacheMeshBase
{
public:
    bool    HasParentShapeCache() const { return pNode == 0; }

    const TreeNode::NodeData* GetShapeNodeData() const
    {
        TreeNode* node = HasParentShapeCache() ? GetParent()->pNode : pNode;
        return (const TreeNode::NodeData*)node->GetDisplayData();
    }

    ShapeMeshProvider* GetMeshProvider() const
    {
        return GetShapeNodeData()->pMeshProvider;
    }

    inline float GetMorphRatio() const
    {
        return GetShapeNodeData()->MorphRatio;
    }

    static SortKey CreateSortKey(TreeCacheNode* refNode,
                                 ShapeMeshProvider* provider, unsigned drawLayer,
                                 unsigned flags, Ptr<Image>* gradientImage,
                                 float morphRatio);

    void updateSortKey();

private:
    unsigned getLayer() const { return Layer; }

    Ptr<MeshKey>    pMeshKey;
    Ptr<Image>      pGradient;
    bool            ComplexShape;
    unsigned        Layer;
};

void TreeCacheShapeLayer::updateSortKey()
{
    SorterShapeNode.ClearBundle();

    SorterShapeNode.Key = CreateSortKey(this, GetMeshProvider(), getLayer(),
                                        GetFlags(), &pGradient, GetMorphRatio());
    ComplexShape = (SorterShapeNode.Key.GetType() == SortKey_MeshProvider);

    pMeshKey.Clear();

    if (pRoot && GetParent())
        pRoot->AddToDepthUpdate(GetParent(), Update_Pattern | Change_Matrix);
}

}}
}   // namespace f4m_1421e3040

// @f4 0x1421e3a50
namespace f4m_1421e3a50 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }
        void AppendString(const char* putf8str, SPInt utf8StrSz = -1);
        String& operator+=(const char* psrc)
        {
            AppendString(psrc);
            return *this;
        }

        DataDesc* pData;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }
            ASStringManager* GetManager() const { return pNode->pManager; }
            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            __forceinline ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            __forceinline ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            __forceinline ASString CreateString(const String& str) { return CreateString(str.ToCStr(), str.GetSize()); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
        };

        class ASMovieRootBase
        {
        public:
            UByte GetAVMVersion() const { return AVMVersion; }

            void* unk00[4];
            UByte AVMVersion;
        };

        class AvmDisplayObjBase
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void GetAbsolutePath(String* ppath) const;
        };

        // stand-in: only the movie root and the AVM object offset are reached here
        class DisplayObject
        {
        public:
            ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
            bool HasAvmObject() const { return AvmObjOffset != 0; }
            AvmDisplayObjBase* GetAvmObjImpl() const { return reinterpret_cast<AvmDisplayObjBase*>((UByte*)this + ((UPInt)AvmObjOffset << 2)); }

            void* unk00[4];
            ASMovieRootBase* pASRoot;
            void* unk28[8];
            UByte unk68[5];
            UByte AvmObjOffset;
        };

        class CharacterHandle
        {
        public:
            CharacterHandle(const ASString& name, DisplayObject* pparent, DisplayObject* pcharacter);

            int RefCount;
            DisplayObject* pCharacter;
            ASString Name;
            ASString NamePath;
            ASString OriginalName;
        };

        // src: PC_PDB_2019 0x1421e3a50
        CharacterHandle::CharacterHandle(const ASString& name, DisplayObject* pparent, DisplayObject* pcharacter)
            : Name(name), NamePath(name.GetManager()->CreateEmptyString()), OriginalName(name)
        {
            RefCount = 1;
            pCharacter = pcharacter;
            if (pcharacter && pcharacter->GetASMovieRoot()->GetAVMVersion() == 1)
            {
                String path;
                if (pparent)
                {
                    if (pparent->HasAvmObject())
                        pparent->GetAvmObjImpl()->GetAbsolutePath(&path);
                    path += ".";
                }
                path += Name.ToCStr();
                NamePath = name.GetManager()->CreateString(path);
            }
        }
    }
}
}   // namespace f4m_1421e3a50
