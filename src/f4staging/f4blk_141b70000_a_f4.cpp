// src/f4staging/f4blk_141b70000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"

// @f4 0x141b7a0c0
namespace f4m_141b7a0c0 {
extern "C" unsigned int DAT_143845978;

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
    uint32_t m_threadId;
    uint32_t m_lock;
};

struct BSAutoWriteLock {
    BSReadWriteLock* m_lock;
    BSAutoWriteLock(BSReadWriteLock& lock) : m_lock(&lock) {
        m_lock->LockForWrite();
    }
    ~BSAutoWriteLock() {
        if (m_lock) {
            m_lock->UnlockWrite();
        }
    }
};

class BSTSmallIndexScatterTableUtil {
public:
    static void InitializeToUnoccupied(unsigned int* table, unsigned int size);
};

namespace BSResource {
    struct ID {
        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };

    class StreamBase {
    public:
        virtual ~StreamBase();
        uint32_t m_totalSize;
        long m_flags;

        void DecRef() {
            long oldVal;
            long newVal;
            long cur = m_flags;
            do {
                oldVal = cur;
                newVal = oldVal - 0x1000;
                cur = _InterlockedCompareExchange(&m_flags, newVal, oldVal);
            } while (cur != oldVal);
            if ((newVal & 0xfffff000) == 0) {
                delete this;
            }
        }
    };

    template <class T>
    class SmartPtr {
    public:
        T* m_ptr;
        void Reset() {
            if (m_ptr) {
                T* p = m_ptr;
                m_ptr = 0;
                p->DecRef();
            }
        }
    };

    namespace Archive2 {
        class Index;
    }
}

namespace BSBTreeFile {
    template <class TEntry, class TID, uint32_t Size>
    struct PGFSEDL {};

    template <class TPager, class TNode, uint32_t Depth>
    class BPTree {
    public:
        struct PageSlot {
            uint64_t a;
            void* page;
            PageSlot() : a(0), page(0) {}
        };

        struct Cursor {
            PageSlot slots[Depth];
            uint32_t indices[Depth];
            uint32_t depth;

            Cursor() {
                std::memset(indices, 0, 32);
                std::memset(indices + 8, 0, 32);
                depth = 0;
            }
            ~Cursor() {
                if (depth != 0) {
                    uint32_t i = depth - 1;
                    do {
                        slots[i].page = 0;
                        indices[i] = 0;
                    } while (i-- != 0);
                }
            }
        };

        struct NOOPFunctor {};

        template <class TFunctor>
        void CursorClearEach(Cursor& cursor, TFunctor& func);

        uint8_t m_data[0x20];
    };
}

namespace BSResource {
namespace Archive2 {

struct BSTSmallIndexScatterTable {
    unsigned int* m_table;
    unsigned int m_size;
    unsigned int m_pad0c;
    unsigned int m_freeCount;
    unsigned int m_freeIdx;

    void Clear() {
        if (m_table != &DAT_143845978) {
            BSTSmallIndexScatterTableUtil::InitializeToUnoccupied(m_table, m_size);
            m_freeCount = m_size;
            m_freeIdx = m_size - 1;
        }
    }
};

class Index {
public:
    class Pager {};
    class Entry {};

    uint8_t m_pad0[0x10];
    BSTSmallIndexScatterTable m_nameTable;
    SmartPtr<StreamBase> m_dataFiles[256];
    SmartPtr<StreamBase> m_asyncDataFiles[256];
    uint8_t m_pad1028[0xc00];
    uint32_t m_numDataFiles;
    uint32_t m_pad1c2c;
    BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16> m_tree;
    BSReadWriteLock m_lock;

    uint32_t Clear();
};

uint32_t Index::Clear() {
    BSAutoWriteLock lock(m_lock);
    {
        BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16>::Cursor cursor;
        BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16>::NOOPFunctor noop;
        m_tree.CursorClearEach(cursor, noop);
    }

    for (uint32_t i = 0; i < m_numDataFiles; ++i) {
        m_dataFiles[i].Reset();
        m_asyncDataFiles[i].Reset();
    }
    m_numDataFiles = 0;

    m_nameTable.Clear();

    return 0;
}

}
}
}   // namespace f4m_141b7a0c0

// @f4 0x141b7a2b0
namespace f4m_141b7a2b0 {
// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under one memory context.
struct Unknown141b7a2b0ContextScope {
    explicit Unknown141b7a2b0ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown141b7a2b0ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock, f4decomp_symbols.json
struct BSReadWriteLock {
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for writing through the engine's scoped guard.
template <class T>
struct Unknown141b7a2b0WritePolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount> (layout)
template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace MemoryManager {
// src: PC_PDB_2019 MemoryManager::AutoScrapBuffer
class AutoScrapBuffer {
public:
    void* pPtr;
};
}

namespace BSResource {

class Stream;
class AsyncStream;

// The result of a resource operation; 0 is success.  src: PC_PDB_2019 (BSResource::ErrorCode)
enum ErrorCode {
    EC_NONE = 0
};

// src: PC_PDB_2019 BSResource::FileID
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};

// src: PC_PDB_2019 BSResource::ID
struct ID : public FileID {
    unsigned int uiDir;
};

namespace Archive2 {

// Reads the contents of an archive.  src: PC_PDB_2019 BSResource::Archive2::DataReader
class DataReader {
public:
    // src: PC_PDB_2019 BSResource::Archive2::DataReader::DataLoader
    class DataLoader {
    public:
        MemoryManager::AutoScrapBuffer Buffer;
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spStream;
        unsigned __int64 InitialPosition;
        unsigned __int64 Position;
        unsigned __int64 IOBufferPos;
        unsigned __int64 IOBufferEnd;
    };

    // src: PC_PDB_2019 BSResource::Archive2::DataReader::StringLoader
    class StringLoader : public DataLoader {
    public:
        // src: f4decomp_symbols.json (StringLoader::NextString)
        ErrorCode NextString(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& aspStream);

        char CurrentString[260];
        unsigned int TotalStrings;
        unsigned int NextStringIndex;
        unsigned short CurrentStringLength;
    };

    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    DataLoader* pDataLoader;
    StringLoader* pStringLoader;
    unsigned int TotalFiles;
};

// Sent when an archive is registered.  src: PC_PDB_2019 BSResource::Archive2::RegisteredEvent
class RegisteredEvent {
public:
    DataReader Reader;
    ID NameID;
    const char* pNameText;
    unsigned int ContentsFormat;
    unsigned int FileCount;
};

class ClearRegistryEvent;

// The index of every file in the registered archives.  src: PC_PDB_2019 BSResource::Archive2::Index
class Index : public BSTEventSink<RegisteredEvent>, public BSTEventSink<ClearRegistryEvent> {
public:
    class Pager;
    struct Entry;

    // src: PC_PDB_2019 BSResource::Archive2::Index::NameIDAccess
    struct NameIDAccess {
    };

    virtual BSEventNotifyControl ProcessEvent(const RegisteredEvent& arEvent, BSTEventSource<RegisteredEvent>*);

    // src: f4decomp_symbols.json
    unsigned int GetDataFileIndex(const ID& arID);
    ErrorCode AddDataFromReader(const DataReader& arReader, unsigned int auiDataFile);
    void AddDataFile(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& aspStream, const ID& arID, unsigned int auiDataFile);

    // src: PC_PDB_2019 BSTSmallIndexScatterTableUtil
    struct BSTSmallIndexScatterTableUtil {
    };

    // src: PC_PDB_2019 BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSResource::ID *,NameIDAccess> >
    struct NameTableType : public BSTSmallIndexScatterTableUtil, public NameIDAccess {
        unsigned int* pTableA;
        unsigned int uiSize;
        unsigned int uiMask;
        unsigned int uiAvail;
        unsigned int uiLastFree;
    };

    // src: PC_PDB_2019 BSBTreeFile::BPTree<Pager,BSBTreeFile::PGFSEDL<Entry,BSResource::ID,4096>,16>
    struct TreeType {
        Pager* pFPol;
        void* pRoot;
        unsigned __int64 uiRootPageIndex;
        unsigned int uiActive;
        unsigned int uiDepth;
    };

    NameTableType NameTable;
    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> DataFileA[256];
    BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> AsyncDataFileA[256];
    ID DataFileNameIDA[256];
    unsigned int DataFileCount;
    TreeType Tr;
    BSReadWriteLock Lock;
};

// Adds the files of a newly registered general archive to the index, then rewinds the archive's readers.
// src: PC_PDB_2019 0x141b7a2b0
BSEventNotifyControl Index::ProcessEvent(const RegisteredEvent& arEvent, BSTEventSource<RegisteredEvent>*)
{
    if (arEvent.ContentsFormat == 0x4c524e47) {  // "GNRL" as the bytes are stored
        Unknown141b7a2b0ContextScope scope(9);
        BSAutoLock<BSReadWriteLock, Unknown141b7a2b0WritePolicy> guard(Lock);
        const unsigned int uiDataFile = GetDataFileIndex(arEvent.NameID);
        if (AddDataFromReader(arEvent.Reader, uiDataFile) == EC_NONE) {
            AddDataFile(arEvent.Reader.spStream, arEvent.NameID, uiDataFile);
        }
        DataReader::DataLoader* pDataLoader = arEvent.Reader.pDataLoader;
        pDataLoader->IOBufferPos = pDataLoader->IOBufferEnd;
        pDataLoader->Position = pDataLoader->InitialPosition;
        DataReader::StringLoader* pStringLoader = arEvent.Reader.pStringLoader;
        if (pStringLoader) {
            pStringLoader->IOBufferPos = pStringLoader->IOBufferEnd;
            pStringLoader->Position = pStringLoader->InitialPosition;
            pStringLoader->NextStringIndex = 0;
            pStringLoader->CurrentStringLength = 0;
            pStringLoader->NextString(arEvent.Reader.spStream);
        }
    }
    return BSEventNotify_Continue;
}

}
}
}   // namespace f4m_141b7a2b0

// @f4 0x141b7a7b0
namespace f4m_141b7a7b0 {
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
class BSReadWriteLock {public: void LockForWrite(); void UnlockWrite(); unsigned int uiWriterThread,uiLock;};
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
  FileID& operator=(const FileID& other){const unsigned __int64 hash=other.GetHash();uiFile=static_cast<unsigned int>(hash);uiExt=static_cast<unsigned int>(hash>>32);return *this;} // Q14: copy through the 64-bit hash
  unsigned __int64 GetHash()const{return (static_cast<unsigned __int64>(uiExt)<<32)|uiFile;}
  bool operator==(const FileID& other)const{return GetHash()==other.GetHash();}
  bool operator<(const FileID& other)const{return GetHash()<other.GetHash();}
  unsigned int uiFile,uiExt;
 };
 struct ID:FileID
 {
  ID():uiDir(0){}
  ID(const char* __restrict apDirectory,const char* __restrict apFile);
  ID& operator=(const ID& other){uiDir=other.uiDir;FileID::operator=(other);return *this;} // Q14: directory copied first
  bool operator==(const ID& other)const{return (uiDir==other.uiDir)&FileID::operator==(other);}
  bool operator<(const ID& other)const{return (uiDir<other.uiDir)|((uiDir==other.uiDir)&FileID::operator<(other));}
  unsigned int uiDir;
 };
 namespace Archive2
 {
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
  struct Chunk {unsigned __int64 uiDataFileOffset;unsigned int uiCompressedSize,uiUncompressedSize;};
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
  class CursorWithEntry:public Tree::Cursor {public:CursorWithEntry():Tree::Cursor(),E(){}Entry E;}; // no destructor Clear(): the caller clears before unlocking
  BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<ID*,NameIDAccess> > NameTable;
  BSTSmartPointer<Stream> DataFileA[256];
  BSTSmartPointer<AsyncStream> AsyncDataFileA[256];
  ID DataFileNameIDA[256];unsigned int DataFileCount;
  Tree Tr;BSReadWriteLock Lock;
  unsigned int GetDataFileIndex(const ID&);
  void AddDataFile(const BSTSmartPointer<Stream>&,const ID&,unsigned int);
 };
}}
namespace BSResource
{
 class ArchiveFoundStreamCB
 {
 public:
  virtual ~ArchiveFoundStreamCB();
  virtual void ArchiveFoundStream(const char*,const char*,const ID&)=0;
 };
 namespace Archive2
 {
  class BSALoader
  {
  public:
   struct Header {unsigned int uiFileID,uiVersion,uiOffset,uiFlags,uiDirectoryCount,uiFileCount,uiDirectoryNameLength,uiFileNameLength,uiTypeFlags;};
   struct DirectoryEntry {unsigned __int64 uiHash;unsigned int uiCount,uiOffset;};
   struct FileEntry {unsigned __int64 uiHash;unsigned int uiSize,uiOffset;};
   BSALoader(const BSTSmartPointer<Stream>&,bool);
   bool QFlag(unsigned int aBit)const{return ((Data.uiFlags>>aBit)&1)!=0;}
   Header Data;
   const BSTSmartPointer<Stream>* pStream;
   MemoryManager::AutoScrapBuffer DirectoryBuffer;
   MemoryManager::AutoScrapBuffer NameBuffer;
   const DirectoryEntry* pDirectoryA;
   const char* pDirectoryNames;
   const char* pFileNames;
   const FileEntry* pFileA;
   ErrorCode eError;
  };
  class Manager
  {
  public:
   ErrorCode RegisterBSA(const BSTSmartPointer<Stream>&,const ID&,ArchiveFoundStreamCB*);
   char pad0[8];
   Index Registry;
  };
 }
}
// src: PC_PDB_2019 0x141b7a7b0
BSResource::ErrorCode BSResource::Archive2::Manager::RegisterBSA(const BSTSmartPointer<Stream>& arspStream,const ID& aNameID,ArchiveFoundStreamCB* apCB)
{
 BSALoader bsa(arspStream,false);
 ErrorCode e=bsa.eError;
 if(e==kNone)
 {
  Index::CursorWithEntry cursor;
  Index::Entry entry;
  const char* directoryName=bsa.pDirectoryNames;
  const char* fileName=bsa.pFileNames;
  Registry.Lock.LockForWrite();
  Index& registry=Registry; // Q14: reference bound after the lock call
  unsigned int dataFileIndex=registry.GetDataFileIndex(aNameID);
  entry.ChunkCount=1;
  for(unsigned int i=0,fileIndex=0;i<bsa.Data.uiDirectoryCount;++i)
  {
   for(unsigned int j=0;j<bsa.pDirectoryA[i].uiCount;++j,++fileIndex) // Q14: file counter advanced in the loop header
   {
    entry.NameID=ID(directoryName,fileName);
    entry.DataFileIndex=static_cast<unsigned char>(dataFileIndex);
    const BSALoader::FileEntry& file=bsa.pFileA[fileIndex];
    Index::Chunk& chunk=*reinterpret_cast<Index::Chunk*>(entry.Buffer);
    chunk.uiDataFileOffset=file.uiOffset&0x7fffffff;
    if(bsa.QFlag(2))
    {
     chunk.uiCompressedSize=file.uiSize&0x3fffffff;
     chunk.uiUncompressedSize=0;
    }
    else
    {
     chunk.uiCompressedSize=0;
     chunk.uiUncompressedSize=file.uiSize&0x3fffffff;
    }
    if(bsa.QFlag(8))
     entry.ChunkOffsetOrType|=0x8000;
    if(bsa.QFlag(4))
    {
     char fullPath[0x103];
     strcpy_s(fullPath,sizeof(fullPath),directoryName);
     strcat_s(fullPath,sizeof(fullPath),"\\");
     strcat_s(fullPath,sizeof(fullPath),fileName);
     entry.StringName=fullPath;
    }
    if(apCB)
     apCB->ArchiveFoundStream(directoryName,fileName,entry.NameID);
    Index::Tree& tree=registry.Tr;
    unsigned int depth=0;bool found=false;
    if(cursor.PageA[0].pPage.pV!=tree.pRoot.pV){cursor.PageA[0].pPage=tree.pRoot;cursor.PageA[0].uiPageIndex=tree.uiRootPageIndex;}
    do
    {
     unsigned int current=depth;
     Index::Tree::PagePtr& page=cursor.PageA[current].pPage;
     Index::Tree::InteriorNode* node=page.QInterior();
     if(node)
     {
      unsigned int pos=Index::Tree::QPosForKey(node,entry.NameID);
      cursor.uiPosA.uiPos[current]=pos;++depth;
      if(cursor.PageA[depth].uiPageIndex!=node->uiPageIndexA[pos])
      {
       cursor.PageA[depth].pPage.pV=reinterpret_cast<void*>(node->uiPageIndexA[pos]);
       cursor.PageA[depth].uiPageIndex=node->uiPageIndexA[pos];
      }
     }
     else {found=Index::Tree::Search(page.pLN,entry.NameID,cursor.uiPosA.uiPos[current]);++depth;}
    }while(depth<tree.uiDepth);
    cursor.uiDepth=depth;
    tree.CursorInsertAt(cursor,entry,cursor.E,found);
    fileName+=strlen(fileName)+1;
   }
   directoryName+=strlen(directoryName)+1;
  }
  registry.AddDataFile(arspStream,aNameID,static_cast<unsigned char>(dataFileIndex));
  cursor.Clear();
  Registry.Lock.UnlockWrite();
 }
 return e;
}
}   // namespace f4m_141b7a7b0
