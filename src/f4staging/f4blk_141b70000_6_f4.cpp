// src/f4staging/f4blk_141b70000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x141b768f0
namespace f4m_141b768f0 {
class BSStringPool {public:class Entry;};
class BSFixedString
{
public:
 BSFixedString();
 ~BSFixedString();
 BSFixedString& operator=(const char*);
 BSStringPool::Entry* pData;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer
{
public:T* p;
};
namespace BSResource
{
 enum ErrorCode:unsigned int {kNone=0,kNotExist=1,kInvalidPath=2,kFileError=3,kInvalidType=4,kMemoryError=5,kBusy=6,kInvalidParam=7,kUnsupported=8};
 class Info;
 class Location;
 class StreamBase
 {
 public:
  virtual ~StreamBase();
  virtual ErrorCode DoOpen();
  virtual void DoClose();
  virtual unsigned __int64 DoGetKey()const;
  virtual ErrorCode DoGetInfo(Info&);
  unsigned int uiTotalSize,uiFlags;
 };
 class Stream:public StreamBase
 {
 public:
  virtual void DoClone(BSTSmartPointer<Stream>&)const;
  virtual ErrorCode DoRead(void*,unsigned __int64,unsigned __int64&)const;
  virtual ErrorCode DoReadAt(void*,unsigned __int64,unsigned __int64,unsigned __int64&)const;
  ErrorCode ReadAt(void* buffer,unsigned __int64 offset,unsigned __int64 bytes,unsigned __int64& read)const
  {return (uiFlags&1)?kUnsupported:DoReadAt(buffer,bytes,offset,read);}
 };
 class AsyncStream;
 struct FileID
 {
  FileID():uiFile(0),uiExt(0){}
  unsigned __int64 GetHash()const{return (static_cast<unsigned __int64>(uiExt)<<32)|uiFile;}
  bool operator==(const FileID& other)const{return GetHash()==other.GetHash();}
  bool operator<(const FileID& other)const{return GetHash()<other.GetHash();}
  unsigned int uiFile,uiExt;
 };
 struct ID:FileID
 {
  ID():uiDir(0){}
  bool operator==(const ID& other)const{return (uiDir==other.uiDir)&FileID::operator==(other);}
  bool operator<(const ID& other)const{return (uiDir<other.uiDir)|((uiDir==other.uiDir)&FileID::operator<(other));}
  unsigned int uiDir;
 };
 namespace Archive2
 {
  class DataReader
  {
  public:
   class DataLoader
   {
   public:
    ErrorCode FillIOBuffer(const BSTSmartPointer<Stream>& stream)
    {
     unsigned __int64 read=0;
     ErrorCode result=stream.p->ReadAt(Buffer.pPtr,Position,0x100000,read);
     IOBufferPos=0;Position+=read;IOBufferEnd=read;
     return result;
    }
    ErrorCode GetData(const BSTSmartPointer<Stream>& stream,void* output,unsigned __int64 size)
    {
     char* destination=static_cast<char*>(output); // Q14: declared before result
     ErrorCode result=kNone;
     unsigned __int64 remaining=size; // Q14: separate count, declared after result for register order
     while(remaining && result==kNone)
     {
      if(IOBufferPos==IOBufferEnd)result=FillIOBuffer(stream);
      else
      {
       unsigned __int64 count=IOBufferEnd-IOBufferPos;
       if(remaining<count)count=remaining;
       memcpy_s(destination,remaining,static_cast<char*>(Buffer.pPtr)+IOBufferPos,count);
       IOBufferPos+=count;remaining-=count;destination+=count;
      }
     }
     return result;
    }
    MemoryManager::AutoScrapBuffer Buffer;
    BSTSmartPointer<Stream> spStream;
    unsigned __int64 InitialPosition,Position,IOBufferPos,IOBufferEnd;
   };
   class StringLoader:public DataLoader
   {
   public:
    ErrorCode NextString(const BSTSmartPointer<Stream>&);
    char CurrentString[260];
    unsigned int TotalStrings,NextStringIndex;
    unsigned short CurrentStringLength;
   };
   const char* QCurrentString()const;
   BSTSmartPointer<Stream> spStream;
   DataLoader* pDataLoader;
   StringLoader* pStringLoader;
   unsigned int TotalFiles;
  };
  class Index;
 }
}
namespace BSBTreeFile
{
 template<class Key,unsigned PageSize>struct PageBasics
 {
  struct InteriorNode {Key KeyA[204];unsigned __int64 uiPageIndexA[205];};
  static unsigned int QCount(const void* page){return *reinterpret_cast<const unsigned int*>(static_cast<const char*>(page)+PageSize-4);}
  static unsigned int QPosForKey(const InteriorNode* node,const Key& key)
  {
   unsigned int lower=0,upper=QCount(node);
   while(lower<upper)
   {
    unsigned int middle=(upper+lower)>>1;
    if(key==node->KeyA[middle]){upper=middle;break;}
    if(key<node->KeyA[middle])upper=middle;else lower=middle+1;
   }
   return upper;
  }
 };
 template<class Entry,class Key,unsigned PageSize>struct PGFSEDL:PageBasics<Key,PageSize>
 {
  typedef Entry EntryType;
  struct LeafNode {Entry EntryA[102];};
  static bool Search(const LeafNode*,const Key&,unsigned int&);
 };
 template<class Pager,class Impl,unsigned MaxDepth>class BPTree:public Impl
 {
 public:
  class PagePtr
  {
  public:
   PagePtr():pV(0){}
   union {typename Impl::InteriorNode* pIN;typename Impl::LeafNode* pLN;void* pV;};
   typename Impl::InteriorNode* QInterior()const{typename Impl::InteriorNode* node=pIN;return (Impl::QCount(node)&0x80000000)?0:node;} // Q14: local copy gives the conditional move
  };
  struct Cursor
  {
   struct PageEntry {PagePtr pPage;unsigned __int64 uiPageIndex;PageEntry():uiPageIndex(0){}};
   __declspec(align(8)) struct Positions {unsigned int uiPos[MaxDepth];}; // Q14: 8-byte alignment lets the zero fill inline as qword stores
   Cursor():uiDepth(0){memset(&uiPosA,0,sizeof(uiPosA));}
   void Clear()
   {
    if(uiDepth)
    {
     unsigned int last=uiDepth-1;
     do {PageA[last].uiPageIndex=0;uiPosA.uiPos[last]=0;}while(last--);
     uiDepth=0;
    }
   }
   PageEntry PageA[MaxDepth];Positions uiPosA;unsigned int uiDepth;
  };
  bool CursorInsertAt(Cursor&,const typename Impl::EntryType&,typename Impl::EntryType&,bool);
  Pager* pFPol;PagePtr pRoot;unsigned __int64 uiRootPageIndex;unsigned int uiActive,uiDepth;
 };
}
struct BSTSmallIndexScatterTableUtil {};
template<class KeyPointer,class Access>struct BSTSmallIndexScatterTableTraits
{
 typedef Access Accessor;
};
template<class Traits>class BSTSmallIndexScatterTable:public BSTSmallIndexScatterTableUtil,public Traits::Accessor
{
public:
 unsigned int* pTableA;
 unsigned int uiSize,uiMask,uiAvail,uiLastFree;
};
namespace BSResource {namespace Archive2 {
 class RegisteredEvent;class ClearRegistryEvent;
 class Index:public BSTEventSink<RegisteredEvent>,public BSTEventSink<ClearRegistryEvent>
 {
 public:
  class Pager;
  struct NameIDAccess {};
  struct Loose {Location* pLocation;BSFixedString NameText;};
  struct EntryHeader
  {
   EntryHeader():DataFileIndex(0),ChunkCount(0),ChunkOffsetOrType(16){}
   ID NameID;unsigned char DataFileIndex,ChunkCount;unsigned short ChunkOffsetOrType;
  };
  class Entry:public EntryHeader
  {
  public:
   Entry():EntryHeader(),StringName(){}
   ~Entry(){if(ChunkOffsetOrType==0)reinterpret_cast<Loose*>(Buffer)->~Loose();}
   char Buffer[16];BSFixedString StringName;
  };
  typedef BSBTreeFile::BPTree<Pager,BSBTreeFile::PGFSEDL<Entry,ID,4096>,16> Tree;
  class CursorWithEntry:public Tree::Cursor {public:CursorWithEntry():Tree::Cursor(),E(){}~CursorWithEntry(){Clear();}Entry E;};
  BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<ID*,NameIDAccess> > NameTable;
  BSTSmartPointer<Stream> DataFileA[256];
  BSTSmartPointer<AsyncStream> AsyncDataFileA[256];
  ID DataFileNameIDA[256];unsigned int DataFileCount;
  Tree Tr;BSReadWriteLock Lock;
  ErrorCode AddDataFromReader(const DataReader&,unsigned int);
 };
}}
// src: PC_PDB_2019 0x141b768f0
BSResource::ErrorCode BSResource::Archive2::Index::AddDataFromReader(const DataReader& arReader,unsigned int aDataFileIndex)
{
 Entry e;CursorWithEntry cursor;ErrorCode s=kNone;unsigned int ignored=0;
 for(unsigned int i=0;i<arReader.TotalFiles && s==kNone;++i)
 {
  s=arReader.pDataLoader->GetData(arReader.spStream,static_cast<EntryHeader*>(&e),sizeof(EntryHeader));
  if(s==kNone)
  {
   s=arReader.pDataLoader->GetData(arReader.spStream,e.Buffer,sizeof(e.Buffer));
   if(s==kNone)
   {
    s=arReader.pDataLoader->GetData(arReader.spStream,&ignored,sizeof(ignored));
    e.DataFileIndex=static_cast<unsigned char>(aDataFileIndex);
    const char* name=arReader.QCurrentString();
    if(name)
    {
     e.StringName=name;
     s=arReader.pStringLoader?arReader.pStringLoader->NextString(arReader.spStream):kUnsupported;
    }
    Tree& tree=Tr;
    unsigned int depth=0;bool found=false;
    if(cursor.PageA[0].pPage.pV!=tree.pRoot.pV){cursor.PageA[0].pPage=tree.pRoot;cursor.PageA[0].uiPageIndex=tree.uiRootPageIndex;}
    do
    {
     unsigned int current=depth;
     Tree::PagePtr& page=cursor.PageA[current].pPage;
     Tree::InteriorNode* node=page.QInterior();
     if(node)
     {
      unsigned int pos=Tree::QPosForKey(node,e.NameID);
      cursor.uiPosA.uiPos[current]=pos;++depth;
      if(cursor.PageA[depth].uiPageIndex!=node->uiPageIndexA[pos])
      {
       cursor.PageA[depth].pPage.pV=reinterpret_cast<void*>(node->uiPageIndexA[pos]);
       cursor.PageA[depth].uiPageIndex=node->uiPageIndexA[pos];
      }
     }
     else {found=Tree::Search(page.pLN,e.NameID,cursor.uiPosA.uiPos[current]);++depth;}
    }while(depth<tree.uiDepth);
    cursor.uiDepth=depth;
    tree.CursorInsertAt(cursor,e,cursor.E,found);
   }
  }
 }
 return s;
}
static_assert(sizeof(BSResource::Archive2::DataReader)==32,"Reader size");
static_assert(sizeof(BSResource::Archive2::Index::Entry)==40,"Entry size");
static_assert(sizeof(BSResource::Archive2::Index::CursorWithEntry)==368,"Cursor with entry size");
static_assert(offsetof(BSResource::Archive2::Index,Tr)==7224,"Tree offset");
static_assert(sizeof(BSResource::Archive2::Index)==7264,"Index size");

static_assert(sizeof(BSFixedString)==8,"Fixed string size");
static_assert(sizeof(MemoryManager::AutoScrapBuffer)==8,"Scrap buffer size");
static_assert(sizeof(BSResource::FileID)==8,"File ID size");
static_assert(sizeof(BSResource::ID)==12,"Resource ID size");
static_assert(sizeof(BSResource::Stream)==16,"Stream size");
static_assert(sizeof(BSResource::Archive2::DataReader::DataLoader)==48,"Data loader size");
static_assert(sizeof(BSResource::Archive2::DataReader::StringLoader)==320,"String loader size");
static_assert(sizeof(BSResource::Archive2::Index::EntryHeader)==16,"Entry header size");
static_assert(sizeof(BSResource::Archive2::Index::Loose)==16,"Loose payload size");
static_assert(sizeof(BSResource::Archive2::Index::Tree::Cursor)==328,"Tree cursor size");
static_assert(sizeof(BSResource::Archive2::Index::Tree)==32,"Tree size");
static_assert(offsetof(BSResource::Archive2::Index,NameTable)==16,"Name table offset");
static_assert(offsetof(BSResource::Archive2::Index,DataFileCount)==7216,"Data file count offset");
}   // namespace f4m_141b768f0

// @f4 0x141b76ed0
namespace f4m_141b76ed0 {
// src: PC_PDB_2019 0x141b76ed0
namespace BSResource {
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;

    FileID& operator=(const FileID& arOther) {
        unsigned __int64 uiPacked = (static_cast<unsigned __int64>(arOther.uiExt) << 32) | arOther.uiFile;
        uiFile = static_cast<unsigned int>(uiPacked);
        uiExt = static_cast<unsigned int>(uiPacked >> 32);
        return *this;
    }
};

struct ID : FileID {
    unsigned int uiDir;

    ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
};

namespace Archive2 {
class Index {
public:
    struct EntryHeader {
        ID NameID;
        unsigned char DataFileIndex;
        unsigned char ChunkCount;
        unsigned short ChunkOffsetOrType;
    };

    class Entry : public EntryHeader {
    public:
        char Buffer[16];
        BSFixedString StringName;

        Entry(const Entry& arOther);
    };
};
}
}

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    struct InteriorNode {
        enum {
            eMaxKeys = (PageSize - sizeof(unsigned int) - sizeof(unsigned __int64)) /
                       (sizeof(Key) + sizeof(unsigned __int64))
        };
        Key KeyA[eMaxKeys];
        unsigned __int64 uiPageIndexA[eMaxKeys + 1];
    };

    static unsigned int* QFlagsAddr(void* apPage) {
        return static_cast<unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }

    static const unsigned int* QFlagsAddr(const void* apPage) {
        return static_cast<const unsigned int*>(apPage) + PageSize / sizeof(unsigned int) - 1;
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    enum {
        eMaxEntries = ((PageSize - sizeof(unsigned int)) / sizeof(Entry)) & ~1u
    };

    struct LeafNode {
        Entry EntryA[eMaxEntries];
    };

    static unsigned int QActiveCount(const LeafNode* apNode) {
        return *PageBasics<Key, PageSize>::QFlagsAddr(apNode) & 0x7fffffffu;
    }

    static void SetActiveCount(LeafNode* apNode, unsigned int auiCount) {
        *PageBasics<Key, PageSize>::QFlagsAddr(apNode) = auiCount | 0x80000000u;
    }

    static void MoveToNode(LeafNode* __restrict apDest, unsigned int auiDestPos,
                           LeafNode* __restrict apSrc, unsigned int auiSourcePos,
                           unsigned int auiCount) {
        if (auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memcpy_s(&apDest->EntryA[auiDestPos], uiBytes, &apSrc->EntryA[auiSourcePos], uiBytes);
        }
    }

    static void MoveRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiDest,
                          unsigned int auiCount) {
        const unsigned int uiDelta = auiDest - auiStart;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void MoveLeft(LeafNode* apNode, unsigned int auiDest, unsigned int auiStart,
                         unsigned int auiCount) {
        const unsigned int uiDelta = auiStart - auiDest;
        if (uiDelta && auiCount) {
            unsigned int uiBytes = auiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void ShiftRight(LeafNode* apNode, unsigned int auiStart, unsigned int auiEnd) {
        const unsigned int uiCount = auiEnd - auiStart;
        if (uiCount) {
            unsigned int uiBytes = uiCount * static_cast<unsigned int>(sizeof(Entry));
            memmove_s(apNode->EntryA + auiStart + 1, uiBytes, apNode->EntryA + auiStart, uiBytes);
        }
    }

    static bool BalancedInsert(LeafNode* __restrict apLeft, LeafNode* __restrict apRight,
                               LeafNode* __restrict apNode, const Entry& arEntry,
                               unsigned int auiPos,
                               typename PageBasics<Key, PageSize>::InteriorNode* __restrict apParent,
                               unsigned int auiParentPos, unsigned int& aruiDirtyFlags);
};

// src: PC_PDB_2019 0x141b76ed0
template<>
bool PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>::BalancedInsert(
    LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode,
    const BSResource::Archive2::Index::Entry& arEntry, unsigned int auiPos,
    PageBasics<BSResource::ID, 4096>::InteriorNode* __restrict apParent,
    unsigned int auiParentPos, unsigned int& aruiDirtyFlags) {
    unsigned int uiLeftCount = apLeft ? QActiveCount(apLeft) : eMaxEntries;
    unsigned int uiRightCount = apRight ? QActiveCount(apRight) : eMaxEntries;
    bool bResult = false;

    if (uiRightCount < eMaxEntries) {
        const unsigned int uiNewCount = (uiRightCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        MoveRight(apRight, 0, uiMove, uiRightCount);
        if (auiPos <= uiNewCount) {
            MoveToNode(apRight, 0, apNode, uiNewCount, uiMove);
            ShiftRight(apNode, auiPos, uiNewCount);
            new (&apNode->EntryA[auiPos]) BSResource::Archive2::Index::Entry(arEntry);
        } else {
            const unsigned int uiRightPos = auiPos - uiNewCount;
            MoveToNode(apRight, 0, apNode, uiNewCount + 1, uiRightPos - 1);
            new (&apRight->EntryA[uiRightPos - 1]) BSResource::Archive2::Index::Entry(arEntry);
            MoveToNode(apRight, uiRightPos, apNode, auiPos, eMaxEntries - auiPos);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apRight, uiRightCount + uiMove);
        apParent->KeyA[auiParentPos] = apNode->EntryA[uiNewCount].NameID;
        aruiDirtyFlags = 2;
        bResult = true;
    } else if (uiLeftCount < uiRightCount) {
        const unsigned int uiNewCount = (uiLeftCount + eMaxEntries) / 2;
        const unsigned int uiMove = eMaxEntries - uiNewCount;
        if (uiMove <= auiPos) {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, uiMove);
            const unsigned int uiLeftKeep = auiPos - uiMove;
            MoveLeft(apNode, 0, uiMove, uiLeftKeep);
            new (apNode->EntryA + auiPos - uiMove) BSResource::Archive2::Index::Entry(arEntry);
            MoveLeft(apNode, uiLeftKeep + 1, auiPos, eMaxEntries - auiPos);
        } else {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, auiPos);
            unsigned int uiInsertPos = uiLeftCount + auiPos;
            unsigned int uiRem = uiMove - auiPos;
            new (&apLeft->EntryA[uiInsertPos]) BSResource::Archive2::Index::Entry(arEntry);
            ++uiInsertPos;
            --uiRem;
            MoveToNode(apLeft, uiInsertPos, apNode, auiPos, uiRem);
            MoveLeft(apNode, 0, uiRem + auiPos, uiNewCount + 1);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apLeft, uiLeftCount + uiMove);
        apParent->KeyA[auiParentPos - 1] = apLeft->EntryA[uiLeftCount + uiMove - 1].NameID;
        aruiDirtyFlags = 1;
        bResult = true;
    } else {
        aruiDirtyFlags = 0;
    }
    return bResult;
}
}
}   // namespace f4m_141b76ed0
