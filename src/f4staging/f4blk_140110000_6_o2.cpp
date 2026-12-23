// src/f4staging/f4blk_140110000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <ctype.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140116020
namespace f4m_140116020 {
typedef void *HANDLE;
static const unsigned MAX_PATH = 260;
struct FILETIME {
  unsigned long low, high;
};
struct WIN32_FIND_DATAA {
  unsigned long dwFileAttributes;
  FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  unsigned long nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
  char cFileName[260], cAlternateFileName[14];
};
extern "C" __declspec(dllimport) long __stdcall
CompareFileTime(const FILETIME *, const FILETIME *);
enum {
  FILE_ATTRIBUTE_ARCHIVE = 0x20,
  FILE_ATTRIBUTE_NORMAL = 0x80,
  FILE_ATTRIBUTE_SPARSE_FILE = 0x200
};

class NiFile {
public:
  enum OpenMode { ReadOnly };
};
extern void *FUN_1400030d0(size_t);
class TESFile {
public:
  char fileData[0x310];
  FILETIME lastWriteTime;
  char headerData[0x3c0 - 0x318];
  TESFile(const char *, const char *, unsigned, NiFile::OpenMode,
          TESFile *) throw();
  bool CloseTES(bool) throw();
  bool GetMaster() const throw();
  static void *operator new(size_t size) throw() { return FUN_1400030d0(size); }
  static void operator delete(void *);
};
class BSSystemFile {
public:
  enum ErrorCode { Success };
};
class BSSystemDir;
extern void FUN_141b56a10(BSSystemDir *, const char *) throw();
class BSSystemDir {
public:
  char directory[MAX_PATH];
  HANDLE handle;
  WIN32_FIND_DATAA entry;
  bool firstEntry;
  int error;
  explicit BSSystemDir(const char *path) { FUN_141b56a10(this, path); }
  ~BSSystemDir() throw();
  BSSystemFile::ErrorCode NextEntry(bool &) throw();
};
struct FileInfo {
  FILETIME accessTime, writeTime, creationTime;
  unsigned __int64 size;
};
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool) throw();
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *) throw();
typedef BSSimpleList<TESFile *> FileListNode;
static inline void *AllocateNode() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return DAT_1438cc980.Allocate(sizeof(FileListNode), 0, false);
}
struct FileNode : FileListNode {
  FileNode(TESFile *file) {
    m_item = file;
    m_pkNext = 0;
  }
  static void *operator new(size_t) throw() { return AllocateNode(); }
  static void operator delete(void *);
};
__forceinline void AppendFile(FileListNode *node, TESFile *file) {
  if (!file)
    return;
  while (node->m_pkNext)
    node = node->m_pkNext;
  if (node->m_item)
    node->m_pkNext = new FileNode(file);
  else
    node->m_item = file;
}
__forceinline void PrependFile(FileListNode *node, TESFile *file) {
  if (!file)
    return;
  if (node->m_item) {
    FileListNode *copy = new FileNode(node->m_item);
    copy->m_pkNext = node->m_pkNext;
    node->m_pkNext = copy;
  }
  node->m_item = file;
}
class TESDataHandler {
public:
  char formState[0xfb0];
  FileListNode listFiles;
  TESFile *GetListFile(const char *) throw();
  __forceinline void InsertFile(TESFile *file, const FileInfo &info) {
    FileListNode *prev = 0;
    FileListNode *node = &listFiles;
    for (; node && node->m_item; prev = node, node = node->m_pkNext) {
      TESFile *other = node->m_item;
      if ((other->GetMaster() && file->GetMaster()) ||
          (!other->GetMaster() && !file->GetMaster())) {
        if (CompareFileTime(&other->lastWriteTime, &info.writeTime) >= 0) {
          PrependFile(node, file);
          return;
        }
      } else if (file->GetMaster()) {
        PrependFile(node, file);
        return;
      }
    }
    if (prev)
      AppendFile(prev, file);
    else
      AppendFile(&listFiles, file);
  }
  void FindAndInsertFiles(const char *) throw();
};
// src: PC_PDB_2019 0x140116020
void TESDataHandler::FindAndInsertFiles(const char *apDirectory) throw() {
  BSSystemDir dir(apDirectory);
  if (dir.error)
    return;
  bool bcomplete = false;
  while (!dir.NextEntry(bcomplete) && !bcomplete) {
    if (!(dir.entry.dwFileAttributes &
          (FILE_ATTRIBUTE_ARCHIVE | FILE_ATTRIBUTE_NORMAL |
           FILE_ATTRIBUTE_SPARSE_FILE)))
      continue;
    const char *extension = 0;
    const char *p = dir.entry.cFileName + 1;
    for (int ch = dir.entry.cFileName[0]; ch; ch = *p++)
      if (ch == '.')
        extension = p;
    if (!extension || tolower(extension[0]) != 'e' ||
        tolower(extension[1]) != 's')
      continue;
    int type = tolower(extension[2]);
    if ((type != 'm' && type != 'p' && type != 'l') || extension[3])
      continue;
    FileInfo info;
    info.creationTime = dir.entry.ftCreationTime;
    info.accessTime = dir.entry.ftLastAccessTime;
    info.writeTime = dir.entry.ftLastWriteTime;
    info.size = (static_cast<unsigned __int64>(dir.entry.nFileSizeHigh) << 32) |
                dir.entry.nFileSizeLow;
    if (!info.size || GetListFile(dir.entry.cFileName))
      continue;
    TESFile *file = new TESFile(apDirectory, dir.entry.cFileName, 0x800,
                                NiFile::ReadOnly, 0);
    file->CloseTES(false);
    InsertFile(file, info);
  }
}
}   // namespace f4m_140116020

// @f4 0x140116460
namespace f4m_140116460 {
class TESFile;typedef BSSimpleList<TESFile*> List;
class TESFile{public:bool FUN_140131f50();void FUN_14012f7e0(List*,unsigned);unsigned FUN_14012f9f0();TESFile* FUN_14012f980(unsigned);};
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;
inline void* Allocate(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}inline void Free(void* p){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(p,false);}
void FUN_14012b960(List*,bool,bool);
struct Node:List{Node(TESFile* p){m_item=p;m_pkNext=0;}static void* operator new(size_t n){return Allocate(n);}};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{};
class TESDataHandler{public:unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50,unk58;void* objects;Array forms[159];void* regions;unsigned long long cells0,cells8,cells10,addons0,addons8,addons10,bad0,bad8,bad10;unsigned nextID;void* active;List files;void SortFileListByParentage();};
// src: PC_PDB_2019 0x140116460
void TESDataHandler::SortFileListByParentage(){List* head=&files;List* current=head;while(current){if(!current->m_pkNext&&!current->m_item)break;TESFile* file=current->m_item;bool moved=false;if(file->FUN_140131f50()){file->FUN_14012f7e0(head,0);unsigned i=0;if(file->FUN_14012f9f0()){do{TESFile* parent=file->FUN_14012f980(++i);if(parent){List* found=current;while(found&&found->m_item!=parent)found=found->m_pkNext;if(found){List* next=current->m_pkNext;if(next||current->m_item){List* node=current;List* prev=current;while(node&&node->m_item!=parent){prev=node;node=node->m_pkNext;}if(node){if(node==current){if(next){current->m_pkNext=next->m_pkNext;current->m_item=next->m_item;next->m_pkNext=0;FUN_14012b960(next,false,false);Free(next);}else current->m_item=0;}else{prev->m_pkNext=node->m_pkNext;node->m_pkNext=0;FUN_14012b960(node,false,false);Free(node);}}if(current->m_item){List* added=new Node(current->m_item);added->m_pkNext=current->m_pkNext;current->m_pkNext=added;}}current->m_item=parent;moved=true;}}}while(i<file->FUN_14012f9f0());}}if(!moved)current=current->m_pkNext;}}
}   // namespace f4m_140116460

// @f4 0x1401166b0
namespace f4m_1401166b0 {
class TESDataHandler;
class TESFile;

struct LoadedFileListEntry {
    TESFile* file;
    LoadedFileListEntry* next;
};

bool FUN_14012f7e0(TESFile* file, LoadedFileListEntry* loadedFiles, bool);

// src: reasoned name from resolving each file's master names against the loaded file list.
void ResolveLoadedFileMasters(TESDataHandler* dataHandler)
{
    LoadedFileListEntry* loadedFiles = reinterpret_cast<LoadedFileListEntry*>(
        reinterpret_cast<unsigned char*>(dataHandler) + 0xfb0);
    for (LoadedFileListEntry* entry = loadedFiles; entry; entry = entry->next) {
        if (!entry->next && !entry->file) {
            break;
        }
        FUN_14012f7e0(entry->file, loadedFiles, false);
    }
}
}   // namespace f4m_1401166b0

// @f4 0x140116710
namespace f4m_140116710 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);

struct Entry;
struct EntryNode;
typedef void (*NodeCallback)(EntryNode *, void *);
extern void FUN_14012b960(EntryNode *, NodeCallback, void *);
extern void FUN_14012b770(EntryNode *, Entry *const &, NodeCallback, void *);

struct EntryNode {
  Entry *item;
  EntryNode *next;

  EntryNode(Entry *entry) : item(entry), next(0) {}

  void dispose() {
    next = 0;
    FUN_14012b960(this, 0, 0);
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, this, false);
  }
};

struct EntryOwner {
  unsigned char state[0xfb0];
  EntryNode entries;
};

void FUN_140116710(EntryOwner *owner, Entry *argument, Entry *after) {
  Entry *const entry = argument;
  EntryNode *previous = 0;
  bool removed = false;
  EntryNode *node = &owner->entries;
  while (node) {
    if (node->item == entry) {
      if (previous) {
        if (entry && (previous->next || previous->item)) {
          EntryNode *scan = previous;
          EntryNode *predecessor = previous;
          for (; scan; scan = scan->next) {
            if (scan->item == entry) {
              if (scan == previous) {
                if (EntryNode *following = previous->next) {
                  previous->next = following->next;
                  previous->item = following->item;
                  following->dispose();
                } else {
                  previous->item = 0;
                }
              } else {
                predecessor->next = scan->next;
                scan->dispose();
              }
              break;
            }
            predecessor = scan;
          }
        }
        node = previous->next;
      } else {
        if (entry && (node->next || node->item)) {
          EntryNode *scan = node;
          EntryNode *predecessor = node;
          for (; scan; scan = scan->next) {
            if (scan->item == entry) {
              if (scan == node) {
                if (EntryNode *following = node->next) {
                  node->next = following->next;
                  node->item = following->item;
                  following->dispose();
                } else {
                  node->item = 0;
                }
              } else {
                predecessor->next = scan->next;
                scan->dispose();
              }
              break;
            }
            predecessor = scan;
          }
        }
      }
      removed = true;
    } else if (node->item == after) {
      EntryNode *following = node->next;
      if (!following) {
        if (entry) {
          EntryNode *tail = node;
          while (tail->next)
            tail = tail->next;
          if (tail->item) {
            if (DAT_1438cce00 != 2)
              FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            tail->next =
                new (FUN_141b0efd0(&DAT_1438cc980, sizeof(EntryNode), 0, false))
                    EntryNode(entry);
          } else
            tail->item = entry;
        }
      } else if (following->item != entry) {
        if (!removed)
          FUN_14012b770(following, argument, 0, 0);
        if (entry) {
          if (following->item) {
            if (DAT_1438cce00 != 2)
              FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            EntryNode *old =
                new (FUN_141b0efd0(&DAT_1438cc980, sizeof(EntryNode), 0, false))
                    EntryNode(following->item);
            old->next = following->next;
            following->next = old;
          }
          following->item = entry;
        }
      }
      break;
    } else {
      previous = node;
      node = node->next;
    }
  }
}
}   // namespace f4m_140116710

// @f4 0x140116a70
namespace f4m_140116a70 {
// src: PC_PDB_2019 0x140116a70
// Shared/FileIO/TESDataHandler.cpp
// Creates the thread-safe copy of every loaded file in the handler's file list.

class TESFile
{
public:
    bool GetChecked() const;                            // 0x140132040
    TESFile* GetThreadSafeFile(unsigned int auiFlags);  // 0x1401322b0
};

class TESDataHandler
{
public:
    void CreateThreadSafeFiles();

private:
    unsigned char aucUnknown0000[0xFB0]; // +0x0000
    BSSimpleList<TESFile*> listFiles;    // +0x0FB0
};

// The file reader's per-thread current chunk marker.
extern __declspec(thread) unsigned int DAT_146a8c9c0;

void TESDataHandler::CreateThreadSafeFiles()
{
    unsigned int savedChunk[1];
    savedChunk[0] = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x61;

    for (BSSimpleList<TESFile*>* pNode = &listFiles;
         pNode && (pNode->m_pkNext || pNode->m_item);
         pNode = pNode->m_pkNext)
    {
        TESFile* pFile = pNode->m_item;
        if (pFile->GetChecked())
            pFile->GetThreadSafeFile(0x4000);
    }

    DAT_146a8c9c0 = savedChunk[0];
}
}   // namespace f4m_140116a70

// @f4 0x140116b30
namespace f4m_140116b30 {
struct Item_140116b30 {};

bool FUN_140131f50(Item_140116b30* item);
bool FUN_140132040(Item_140116b30* item);
bool FUN_1401320c0(Item_140116b30* item);

struct Node_140116b30
{
    Item_140116b30* item;   // 0x00
    Node_140116b30* next;   // 0x08
};

struct Owner_140116b30
{
    char pad[0xfb0];
    Node_140116b30 head;    // 0xfb0
    int FUN_140116b30(int mode);
};

int Owner_140116b30::FUN_140116b30(int mode)
{
    int count = 0;
    for (Node_140116b30* n = &head; n; n = n->next) {
        Item_140116b30* item = n->item;
        if (!item)
            break;
        switch (mode) {
        case 0:
            if (FUN_140132040(item))
                ++count;
            break;
        case 1:
            if (FUN_140131f50(item) && FUN_140132040(item))
                ++count;
            break;
        case 2:
            if (!FUN_140131f50(item) && FUN_140132040(item))
                ++count;
            break;
        case 3:
            if (!FUN_140131f50(item) && FUN_1401320c0(item))
                ++count;
            break;
        }
    }
    return count;
}
}   // namespace f4m_140116b30
