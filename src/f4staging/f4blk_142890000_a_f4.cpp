// src/f4staging/f4blk_142890000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x14289a9f0
namespace f4m_14289a9f0 {
// src: PC_PDB_2019 0x14289a9f0 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and template argument names and the layouts of the
// stand-in types; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class and its member); a private stand-in until include/ has the constructors and destructor
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* QString() const;

    BSStringPool::Entry* pData;   // 00
};

// src: PDB 1.10.155 (operator== over two BSFixedString, the free function), with the body of the game's own copy
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PDB 1.10.155 (class template and its members)
template <class T>
class BSTListNode
{
public:
    BSTListNode* pNext;   // 00
    BSTListNode* pPrev;   // 08
    T Data;               // 10
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor and the comparison with its parameter)
template <class T>
class BSTListConstIterator
{
    template <class TElement, template <class> class TAllocator>
    friend class BSTList;

protected:
    BSTListConstIterator(BSTListNode<T>* apCurrent) : pCurrent(apCurrent) {}

public:
    BSTListConstIterator(const BSTListConstIterator& aOther) : pCurrent(aOther.pCurrent) {}
    ~BSTListConstIterator() {}

    bool operator!=(const BSTListConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

    BSTListNode<T>* pCurrent;   // 00
};

// src: PDB 1.10.155 (class template, base, the constructors and the destructor, the dereference and the increment)
template <class T>
class BSTListIterator : public BSTListConstIterator<T>
{
    template <class TElement, template <class> class TAllocator>
    friend class BSTList;

private:
    BSTListIterator(BSTListNode<T>* apCurrent);

public:
    BSTListIterator(const BSTListIterator& aOther) : BSTListConstIterator<T>(aOther) {}
    ~BSTListIterator() {}

    BSTListIterator& operator++()
    {
        pCurrent = pCurrent->pNext;
        return *this;
    }

    T& operator*() const { return pCurrent->Data; }
};

// src: PDB 1.10.155 (the constructor of the iterator, a private member)
template <class T>
BSTListIterator<T>::BSTListIterator(BSTListNode<T>* apCurrent) : BSTListConstIterator<T>(apCurrent)
{
}

// src: PDB 1.10.155 (class template, from its instance over BSFixedString; the size, 0x1)
template <class T>
class BSTListHeapAllocator
{
};

// src: PDB 1.10.155 (class template, base and member)
template <class T, template <class> class TAllocator>
class BSTList : protected TAllocator<T>
{
private:
    void AddBack(BSTListNode<T>* apNode);

public:
    BSTList();
    ~BSTList();

    bool AddBack();
    bool AddBack(const T& aValue);

    BSTListIterator<T> Begin() { return BSTListIterator<T>(pList ? pList->pNext : 0); }
    BSTListConstIterator<T> Begin() const;
    BSTListIterator<T> End() { return BSTListIterator<T>(pList); }
    BSTListConstIterator<T> End() const;

    BSTListNode<T>* pList;   // 00
};

class BSShaderData;
class BSThread;

namespace BSResource
{
    // src: PC_PDB_2019 0x141b7cd40
    const char* PrepareName(char* apBuffer, unsigned int auiBufferSize, const char* apName, const char* apPrefix);

    // src: PDB 1.10.155 (class, members and the constructor with its parameters)
    struct FileID
    {
        FileID();
        FileID(const char* apPath);
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;   // 00
        unsigned int uiExt;    // 04
    };

    // src: PDB 1.10.155 (class, base and member)
    struct ID : public FileID
    {
        ID();
        ID(const char* apDir, const char* apFile);
        ID(const char* apPath);
        ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt);

        unsigned int uiDir;   // 08
    };

    // src: PDB 1.10.155 (class, members, the constructor with its parameters and QName)
    class NameContext
    {
    public:
        NameContext(const char* apNameText, const char* apPrefix)
        {
            pName = PrepareName(cBuff, 0x104, apNameText, apPrefix);
        }

        const char* QName() const { return pName; }

        char cBuff[260];        // 000
        const char* pName;      // 108
    };
}

// src: PDB 1.10.155 (class and its member)
class BSDirectoryMonitor
{
public:
    BSDirectoryMonitor();
    ~BSDirectoryMonitor();

    BSThread* pThread;   // 00
};

// src: PDB 1.10.155 (the nested class BSTextureDB::NameContext, its base, the constructor and its parameter; the
// rest of BSTextureDB is not needed here)
class BSTextureDB
{
public:
    struct NameContext : public BSResource::NameContext
    {
        NameContext(const char* apName) : BSResource::NameContext(apName, "textures\\") {}
    };
};

class BSResourceReloadManager;

// src: PDB 1.10.155 (the class template, from its instance BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>; the
// size, 0x1; the template parameter name is ours)
template <class T0>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (the class template, from its instance BSTSDMTraits<BSResourceReloadManager,
// BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager> >; the size, 0x1; the template parameter names are ours)
template <class T0, class TOp>
struct BSTSDMTraits
{
};

// src: PDB 1.10.155 (the class template, from its instance over the traits above; the bases; the size, 0x1; the template
// parameter name is ours)
template <class T0>
struct BSTSingletonSDMBase : public T0, private BSTSingletonSDMOpStaticBuffer<BSResourceReloadManager>
{
};

// src: PDB 1.10.155 (the class template, from its instance BSTSingletonSDM<BSResourceReloadManager,
// BSTSingletonSDMOpStaticBuffer>; the base; the size, 0x1; the template parameter names are ours)
template <class T0, template <class> class TOp>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T0, TOp<T0> > >
{
};

// src: PDB 1.10.155 (class, the nested struct, members and the member function)
class BSResourceReloadManager : public BSTSingletonSDM<BSResourceReloadManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    struct MaterialReloadData;

    BSResourceReloadManager();
    ~BSResourceReloadManager();

private:
    void RegisterTextureForReload(const char* apTexturePath);

public:
    BSTList<BSFixedString, BSTListHeapAllocator> PendingTextures;                                // 08
    BSTList<BSResourceReloadManager::MaterialReloadData, BSTListHeapAllocator> PendingMaterials;   // 10
    BSDirectoryMonitor TextureDirectoryMonitor;                                                    // 18
    BSDirectoryMonitor MaterialDirectoryMonitor;                                                   // 20
    BSSpinLock ListLock;                                                                           // 28
};

// src: PDB 1.10.155 (the nested struct and its members)
struct BSResourceReloadManager::MaterialReloadData
{
    BSFixedString MaterialPath;      // 00
    BSResource::ID MaterialResID;    // 08
    BSShaderData* pShaderData;       // 18
};

void BSResourceReloadManager::RegisterTextureForReload(const char* apTexturePath)
{
    BSAutoLock<BSSpinLock> autoLock(ListLock);
    BSTextureDB::NameContext ctx(apTexturePath);
    BSFixedString texturePath(ctx.QName());

    for (BSTListIterator<BSFixedString> itor = PendingTextures.Begin(); itor != PendingTextures.End(); ++itor)
    {
        if (*itor == texturePath)
            return;
    }
    PendingTextures.AddBack(texturePath);
}
}   // namespace f4m_14289a9f0

// @f4 0x14289aaf0
namespace f4m_14289aaf0 {
class BSFixedString {
public:
  void *entry;
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *QString() const;
};
namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
  FileID(const FileID &r) : uiFile(r.uiFile), uiExt(r.uiExt) {}
};
struct ID : FileID {
  unsigned uiDir;
  ID(const char *);
};
const char *PrepareName(char *, unsigned, const char *, const char *);
} // namespace BSResource
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(void *, size_t, unsigned, bool);
class BSResourceReloadManager {
  struct MaterialReloadData {
    BSFixedString name;
    BSResource::ID id;
    void *shader;
    MaterialReloadData(const BSFixedString &n)
        : name(n), id(n.QString()), shader(0) {}
  };
  struct Node {
    Node *next, *prev;
    MaterialReloadData value;
    static Node *Allocate() {
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
      return static_cast<Node *>(
          FUN_141b0efd0(DAT_1438cc980, sizeof(Node), 0, false));
    }
  };
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    Node *current;
    Iterator(Node *n) : current(n) {}
    void operator++() { current = current->next; }
  };
  void *singleton, *PendingTextures;
  Node *PendingMaterials;
  void *TextureDirectoryMonitor, *MaterialDirectoryMonitor;
  BSSpinLock ListLock;
  Iterator begin() const {
    return Iterator(PendingMaterials ? PendingMaterials->next : 0);
  }
  Iterator end() const { return Iterator(PendingMaterials); }
  void RegisterMaterialForReload(const char *);
};
// src: PC_PDB_2019 0x14289aaf0
void BSResourceReloadManager::RegisterMaterialForReload(
    const char *apMaterialPath) {
  BSAutoLock<BSSpinLock> lock(ListLock);
  struct {
    char buffer[260];
    const char *name;
  } ctx;
  ctx.name = BSResource::PrepareName(ctx.buffer, sizeof ctx.buffer,
                                     apMaterialPath, "materials\\");
  BSFixedString materialPath(ctx.name);
  Iterator itor = begin();
  for (; itor.current != end().current; ++itor)
    if (itor.current->value.name.entry == materialPath.entry)
      return;
  MaterialReloadData data(materialPath);
  if (!PendingMaterials) {
    PendingMaterials = Node::Allocate();
    if (!PendingMaterials)
      return;
    PendingMaterials->next = PendingMaterials;
    PendingMaterials->prev = PendingMaterials;
  }
  if (PendingMaterials) {
    Node *node = Node::Allocate();
    if (node) {
      new (&node->value) MaterialReloadData(data);
      node->next = PendingMaterials;
      node->prev = PendingMaterials->prev;
      PendingMaterials->prev->next = node;
      PendingMaterials->prev = node;
    }
  }
}
}   // namespace f4m_14289aaf0

// @f4 0x14289ad30
namespace f4m_14289ad30 {
class BSGeometry;
class NiNode;
class NiAVObject {
public:
  struct Dispatch {
    void *objectMethods[4];
    NiNode *(*asNode)(NiAVObject *);
    void *geometryMethods[3];
    BSGeometry *(*asGeometry)(NiAVObject *);
  } *vt;
};
class NiNode : public NiAVObject {
public:
  char objectData[0x120];
  NiAVObject **children;
  unsigned short capacity, firstAvailable;
};
class BSShaderProperty {
public:
  char base[16];
  BSFixedString name;
  char shadeData[20];
  int iLastRenderPassState;
};
class BSGeometry {
public:
  char objectData[0x130];
  BSShaderProperty *spProperties[2];
};
class BSShaderData {
public:
  void ApplyMaterialData(BSGeometry *, bool);
};
class BSTListHeapAllocator {};
namespace BSResource {
const char *PrepareName(char *, unsigned, const char *, const char *);
struct ID {
  unsigned file, extension, directory;
  ID(const char *);
  unsigned __int64 fileID() const {
    return (static_cast<unsigned __int64>(extension) << 32) | file;
  }
  bool operator==(const ID &rhs) const {
    return (fileID() == rhs.fileID()) & (directory == rhs.directory);
  }
};
} // namespace BSResource
template <class T, class Allocator = BSTListHeapAllocator> class BSTList {
public:
  struct Node {
    Node *next, *prev;
    T value;
  };
  struct iterator {
    Node *current;
    iterator(Node *p) : current(p) {}
    bool operator!=(const iterator &rhs) const {
      return current != rhs.current;
    }
    iterator &operator++() {
      current = current->next;
      return *this;
    }
    T *operator->() const { return &current->value; }
  };
  iterator begin() { return iterator(head ? head->next : 0); }
  iterator end() { return iterator(head); }
  Node *head;
  BSTList() : head(0) {}
  static void freeNode(Node *n) {
    MemoryManager::Instance().Deallocate(n, false);
  }
  bool PopFront(T &value) {
    if (!head || head->next == head)
      return false;
    Node *n = head->next;
    value = n->value;
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->next = n->prev = 0;
    freeNode(n);
    return true;
  }
  void Clear() {
    Node *n = head->next;
    while (n != head) {
      Node *next = n->next;
      freeNode(n);
      n = next;
    }
    head->next = head->prev = head;
  }
  ~BSTList() {
    if (head) {
      Node *sentinel = head;
      Clear();
      freeNode(sentinel);
    }
  }
};
typedef BSTList<NiAVObject *> ObjectList;
// AddFront takes the list first and borrows the object pointer by reference.
// @f4-second-body 0x14289b970
bool FUN_14289b970(ObjectList *stack, NiAVObject *const &aValue) {
  bool added = false;
  typedef ObjectList::Node Node;
  Node *&head = stack->head;
  if (!head) {
    head = static_cast<Node *>(
        MemoryManager::Instance().Allocate(sizeof(Node), 0, false));
    if (head) {
      head->next = head;
      head->prev = head;
    }
  }
  if (head) {
    Node *node = static_cast<Node *>(
        MemoryManager::Instance().Allocate(sizeof(Node), 0, false));
    if (node) {
      new (&node->value) NiAVObject *(aValue);
      node->prev = head;
      node->next = head->next;
      head->next->prev = node;
      head->next = node;
      added = true;
    }
  }
  return added;
}

class BSResourceReloadManager {
  struct MaterialReloadData {
    BSFixedString name;
    BSResource::ID id;
    BSShaderData *shader;
  };
  void *singleton, *PendingTextures;
  BSTList<MaterialReloadData> PendingMaterials;
  void ApplyMaterial(NiAVObject *);
};
// src: PC_PDB_2019 0x14289ad30
void BSResourceReloadManager::ApplyMaterial(NiAVObject *apObject) {
  if (!apObject)
    return;
  BSTList<NiAVObject *> stack;
  FUN_14289b970(&stack, apObject);
  NiAVObject *obj;
  while (stack.PopFront(obj)) {
    NiNode *node = obj->vt->asNode(obj);
    if (node) {
      for (unsigned i = 0; node && i < node->firstAvailable; ++i) {
        NiAVObject *child = node->children[i];
        if (child) {
          apObject = child;
          FUN_14289b970(&stack, apObject);
        }
      }
    } else {
      BSGeometry *geom = obj->vt->asGeometry(obj);
      if (!geom)
        continue;
      BSShaderProperty *prop = geom->spProperties[1];
      if (!prop || !prop->name.QLength())
        continue;
      struct {
        char buffer[260];
        const char *name;
      } ctx;
      ctx.name = BSResource::PrepareName(ctx.buffer, sizeof ctx.buffer,
                                         prop->name.QString(), "materials\\");
      BSResource::ID materialResID(ctx.name);
      for (auto it = PendingMaterials.begin(); it != PendingMaterials.end();
           ++it) {
        if (materialResID == it->id && it->shader) {
          it->shader->ApplyMaterialData(geom, false);
          prop->iLastRenderPassState = 0x7fffffff;
        }
      }
    }
  }
}
}   // namespace f4m_14289ad30
