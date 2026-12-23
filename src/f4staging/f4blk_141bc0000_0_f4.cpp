// src/f4staging/f4blk_141bc0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141bc02d0
namespace f4m_141bc02d0 {
// src: PC_PDB_2019 0x141bc02d0

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    template<class T> void WriteArray(const T* values, unsigned int count) { absoluteCurrentPos += DoWrite(values, count * static_cast<unsigned int>(sizeof(T))); }
    size_t absoluteCurrentPos;
};

class NiObject;
class NiStream;
struct NiStreamVTable
{
    void* preceding[11];
    void (*SaveLinkID)(NiStream*, NiObject*);
};
class NiStream
{
public:
    NiStreamVTable* vtable;
    void SaveLinkID(NiObject* object) { vtable->SaveLinkID(this, object); }
    void SaveCString(const char*);
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& stream);
    unsigned int refCount;
};
class NiAVObject : public NiObject {};
class NiAVObjectPalette : public NiObject
{
protected:
    void FUN_141bc9ac0(NiStream&);
};
class BSFixedString
{
    const char* data;
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
    const char* QString() const;
};
class BSTDefaultScatterTable;
template<class Key, class Value, class Policy> class BSTHashMap
{
public:
    struct Entry { Key key; Value value; Entry* next; };
    unsigned char prefix[12];
    unsigned int capacity, freeCount;
    unsigned char allocatorState[20];
    Entry* entries;
    class Iterator
    {
    public:
        Entry* current;
        Entry* limit;
        void SkipEmpty() { while (current < limit && !current->next) ++current; }
        void Advance() { do { ++current; } while (current < limit && !current->next); }
    };
    Iterator Begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.current = entries;
            it.limit = entries + capacity;
            do { if (it.current >= it.limit) break; if (it.current->next) break; ++it.current; } while (it.current >= it.current);
        }
        return it;
    }
    Entry* End() const { return entries ? entries + capacity : 0; }
};
class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual void SaveBinary(NiStream& stream);
    BSTHashMap<BSFixedString, NiAVObject*, BSTDefaultScatterTable> m_kHash;
    NiAVObject* m_pkScene;
};
static_assert(sizeof(NiDefaultAVObjectPalette) == 72, "packet layout");

void NiDefaultAVObjectPalette::SaveBinary(NiStream& stream)
{
    NiAVObjectPalette::FUN_141bc9ac0(stream);
    stream.SaveLinkID(m_pkScene);
    unsigned int uiCount = m_kHash.capacity - m_kHash.freeCount;
    stream.m_pkOstr->Write(uiCount);
    if (uiCount)
    {
        auto it = m_kHash.Begin();
        auto* end = m_kHash.End();
        while (it.current != end)
        {
            BSFixedString key;
            NiAVObject* value = 0;
            if (it.current)
            {
                key = it.current->key;
                value = it.current->value;
            }
            stream.SaveCString(key.QString());
            stream.SaveLinkID(value);
            it.Advance();
        }
    }
}
}   // namespace f4m_141bc02d0

// @f4 0x141bc0400
namespace f4m_141bc0400 {
class NiStream;

namespace BSStringPool {
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& kString);

    BSStringPool::Entry* pData;
};

struct BSTScatterTableDefaultKVStorage {};

template<class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template<class Entry>
struct BSTScatterTableHeapAllocator
{
    unsigned __int64 uiPad;
    Entry* pEntries;
};

template<class Key, class Value>
class BSTDefaultScatterTable
{
public:
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;

    // forward iterator over the occupied slots
    struct Iterator
    {
        Iterator() : m_pCur(0), m_pEnd(0) {}
        Iterator(Entry* pCur, Entry* pEnd) : m_pCur(pCur), m_pEnd(pEnd) {}
        bool AtEmpty() const { return m_pCur < m_pEnd && !m_pCur->pNext; }
        Iterator& operator++()
        {
            do
            {
                ++m_pCur;
            } while (m_pCur < m_pEnd && !m_pCur->pNext);
            return *this;
        }
        bool operator!=(const Iterator& kOther) const { return m_pCur != kOther.m_pCur; }

        Entry* m_pCur;
        Entry* m_pEnd;
    };

    Iterator begin() const
    {
        Iterator kIter;
        if (m_kAllocator.pEntries)
        {
            kIter.m_pEnd = m_kAllocator.pEntries + m_uiCapacity;
            kIter.m_pCur = m_kAllocator.pEntries;
            while (kIter.AtEmpty())
                ++kIter.m_pCur;
        }
        return kIter;
    }
    Iterator end() const
    {
        if (m_kAllocator.pEntries)
        {
            Entry* pEnd = m_kAllocator.pEntries + m_uiCapacity;
            return Iterator(pEnd, pEnd);
        }
        return Iterator(0, 0);
    }
    unsigned int size() const { return m_uiCapacity - m_uiFree; }
    bool empty() const { return size() == 0; }

    unsigned int m_uiPad;
    unsigned int m_uiCapacity;
    unsigned int m_uiFree;
    unsigned int m_uiLastFree;
    Entry* m_pSentinel;
    BSTScatterTableHeapAllocator<Entry> m_kAllocator;
};

template<class Key, class Value, template<class, class> class Table>
class BSTHashMap
{
public:
    unsigned __int64 uiPad;
    Table<Key, Value> kTable;
};

class NiObjectNET
{
public:
    void* vtable;
    unsigned __int64 uiRefCount;
    BSFixedString m_kName;
};

class NiAVObject : public NiObjectNET
{
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual bool IsEqual(NiObject* pObject);

    unsigned __int64 uiRefCount;
};

class NiAVObjectPalette : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pObject);
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual NiAVObject* GetAVObject(const BSFixedString& kName);
};

class NiDefaultAVObjectPalette : public NiAVObjectPalette
{
public:
    virtual bool IsEqual(NiObject* pObject);

    BSTHashMap<BSFixedString, NiAVObject*, BSTDefaultScatterTable> m_kHash;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc0400
// src: Gamebryo 2.6 source NiDefaultAVObjectPalette.cpp NiDefaultAVObjectPalette::IsEqual
bool NiDefaultAVObjectPalette::IsEqual(NiObject* pObject)
{
    bool bEqual = false;
    if (NiAVObjectPalette::IsEqual(pObject))
    {
        NiDefaultAVObjectPalette* pkDest = static_cast<NiDefaultAVObjectPalette*>(pObject);
        // the game's test (+0x2e..+0x3a): it goes on only when the sizes DIFFER and this table is not empty (Gamebryo 2.6 has the opposite)
        if (pkDest->m_kHash.kTable.size() != m_kHash.kTable.size() && !m_kHash.kTable.empty())
        {
            BSTDefaultScatterTable<BSFixedString, NiAVObject*>::Iterator iter = m_kHash.kTable.begin();
            BSTDefaultScatterTable<BSFixedString, NiAVObject*>::Iterator end = m_kHash.kTable.end();
            bEqual = true;
            while (bEqual && iter != end)
            {
                BSFixedString key;
                if (iter.m_pCur)
                    key = iter.m_pCur->key;
                if (pkDest->GetAVObject(key) == 0)
                    bEqual = false;
                else
                    ++iter;
            }
        }
    }
    return bEqual;
}
}   // namespace f4m_141bc0400

// @f4 0x141bc0680
namespace f4m_141bc0680 {
class NiCloningProcess;
class NiObject;
class NiAVObject;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct NiRTTI;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody();
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &a_cloneData);
  virtual void LoadBinary(NiStream &a_stream);
  virtual void LinkObject(NiStream &a_stream);
  virtual bool RegisterStreamables(NiStream &a_stream);
  virtual void SaveBinary(NiStream &a_stream);
  virtual bool IsEqual(NiObject *a_object);
  virtual void ProcessClone(NiCloningProcess &);
  virtual void PostLinkObject(NiStream&);
  virtual bool StreamCanSkip();
  virtual const NiRTTI* GetStreamableRTTI();
  virtual unsigned GetBlockAllocationSize() const;
  virtual NiObjectGroup* GetGroup() const;
  virtual void SetGroup(NiObjectGroup*);
  virtual NiControllerManager* IsNiControllerManager();
  long m_uiRefCount;
};

extern void FUN_141b10830(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
extern void FUN_141b94ce0(NiObject *self, NiCloningProcess &kCloning);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  static unsigned Hash(NiObject* key) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  Node *Find(NiObject *const &key, unsigned hash) const {
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *const &key, NiObject *&value) const {
    Node *found = Find(key, Hash(key));
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

class NiAVObject : public NiObject {};
class BSFixedString {
    const char* data;
public:
    BSFixedString();
    ~BSFixedString();
};
extern class BSFixedString & FUN_141b41ed0(BSFixedString *self, class BSFixedString const & aRhs);
extern char const * FUN_141b41fe0(BSFixedString const *self);
struct PaletteMap {
  struct Entry { BSFixedString name; NiAVObject* value; Entry* next; };
  void* allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Entry* sentinel;
  void* allocation;
  Entry* entries;
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
  static bool isEmpty(Entry *e, Entry *end) { return e < end && e->next == 0; }
  struct Iterator {
    Entry *current, *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
    void operator++() { do { ++current; } while (isEmpty(current, limit)); }
    void skip() {
      while (isEmpty(current, limit))
        ++current;
    }
  };
  Iterator end() const {
    Entry *last = entries ? entries + capacity : 0;
    Iterator it = {last, last};
    return it;
  }
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.skip();
    }
    return it;
  }
};


class NiAVObjectPalette : public NiObject {
public:
    virtual NiAVObject* GetAVObject(const BSFixedString&);
    virtual void SetAVObject(const BSFixedString&, NiAVObject*);
};
class NiDefaultAVObjectPalette : public NiAVObjectPalette {
public:
    PaletteMap m_kHash;
    NiAVObject* m_pkScene;
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 0x141bc0680
void NiDefaultAVObjectPalette::ProcessClone(NiCloningProcess& kCloning)
{
    FUN_141b94ce0(this, kCloning);
    NiObject* clone = 0;
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(this), 0);
    NiCloningProcess::Node* entry = kCloning.Find(this, hash);
    if (entry)
        clone = entry->value;
    NiDefaultAVObjectPalette* dest = static_cast<NiDefaultAVObjectPalette*>(clone);
    if (m_pkScene) {
        kCloning.Lookup(m_pkScene, clone);
        dest->m_pkScene = static_cast<NiAVObject*>(clone);
    }
    if (!m_kHash.empty()) {
        PaletteMap::Iterator iter = m_kHash.begin();
        PaletteMap::Iterator end = m_kHash.end();
        while (iter != end) {
            BSFixedString key;
            NiAVObject* value = 0;
            if (iter.current) {
                FUN_141b41ed0(&key, iter.current->name);
                value = iter.current->value;
            }
            if (FUN_141b41fe0(&key) && value) {
                NiObject* clonedValue;
                if (kCloning.Lookup(value, clonedValue))
                    dest->SetAVObject(key, static_cast<NiAVObject*>(clonedValue));
            }
            ++iter;
        }
    }
}
}   // namespace f4m_141bc0680
