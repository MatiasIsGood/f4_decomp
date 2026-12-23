// src/f4staging/f4blk_141000000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1410013b0
namespace f4m_1410013b0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
class BSFixedString {
public:
    BSFixedString(const char*);
    const char* data;
};
class CombatBlackboardFlag;
class CombatBlackboardManager { public: void AddFlag(const CombatBlackboardFlag*); };
template<class T> class BSTSingletonImplicit { public: static T& QInstance(); };
class ScriptContextGuard {
    unsigned int previous;
public:
    ScriptContextGuard(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScriptContextGuard() { DAT_146a8c9c0 = previous; }
};
class CombatBlackboardFlag {
public:
    BSFixedString Name;
    unsigned int uiFlag;
    CombatBlackboardFlag(const char* apName, unsigned int auiIndex);
};
// src: PC_PDB_2019 0x1410013b0
CombatBlackboardFlag::CombatBlackboardFlag(const char* apName, unsigned int auiIndex) : Name(apName) {
    uiFlag = 1u << auiIndex;
    ScriptContextGuard context(0x71);
    BSTSingletonImplicit<CombatBlackboardManager>::QInstance().AddFlag(this);
}
}   // namespace f4m_1410013b0

// @f4 0x141001480
namespace f4m_141001480 {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(char* apManager, uint32_t* apInitState);
extern void FUN_141b0f2e0(char* apManager, void* apMemory, bool abAligned);

static inline void DeallocateMemory(void* apMemory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, apMemory, false);
}

class CombatBlackboardMemberBase
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void DestroyValue(void* apValue) const; // +0x20
};

struct ScatterEntry
{
    const CombatBlackboardMemberBase* key; // +0x00
    uint32_t value;                        // +0x08
    ScatterEntry* next;                    // +0x10
};

struct ScatterTable
{
    uint32_t unk00;        // +0x00 (at +0x08 of CombatBlackboard)
    uint32_t capacity;     // +0x04 (at +0x0c)
    uint8_t pad08[0x18];   // +0x08..+0x1f
    ScatterEntry* entries; // +0x20 (at +0x28)

    void FUN_1410028f0();

    ~ScatterTable()
    {
        FUN_1410028f0();
    }

    struct iterator
    {
        ScatterEntry* cur;
        ScatterEntry* end;

        iterator(ScatterEntry* apCur, ScatterEntry* apEnd) : cur(apCur), end(apEnd) {}

        bool operator!=(const iterator& arOther) const { return cur != arOther.cur; }

        iterator& operator++()
        {
            do
            {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }
    };

    iterator begin()
    {
        ScatterEntry* cur = 0;
        ScatterEntry* end = 0;
        if (entries)
        {
            cur = entries;
            end = entries + capacity;
            bool occupied = false;
            while (!occupied)
            {
                if (cur >= end || cur->next)
                    occupied = true;
                else
                    ++cur;
            }
        }
        return iterator(cur, end);
    }

    iterator end()
    {
        ScatterEntry* endPtr = entries ? entries + capacity : 0;
        return iterator(endPtr, endPtr);
    }
};

struct BlackboardBuffer
{
    uint8_t* data;     // +0x00 (at +0x30)
    uint64_t capacity; // +0x08 (at +0x38)

    void Clear()
    {
        DeallocateMemory(data);
        data = 0;
        capacity = 0;
    }

    ~BlackboardBuffer()
    {
        DeallocateMemory(data);
    }
};

class CombatBlackboard
{
public:
    uint64_t unk00;          // +0x00
    ScatterTable members;    // +0x08
    BlackboardBuffer buffer; // +0x30

    ~CombatBlackboard();
};

// src: PC_PDB_2019 0x141001480
CombatBlackboard::~CombatBlackboard()
{
    for (ScatterTable::iterator it = members.begin(); it != members.end(); ++it)
    {
        const CombatBlackboardMemberBase* member = 0;
        uint32_t offset = 0;
        if (it.cur)
        {
            member = it.cur->key;
            offset = it.cur->value;
        }
        if ((offset & 0xf0000000u) == 0)
        {
            member->DestroyValue(buffer.data + offset);
        }
    }
    buffer.Clear();
}
}   // namespace f4m_141001480

// @f4 0x1410017d0
namespace f4m_1410017d0 {
class BGSLoadGameBuffer {
public:
  unsigned LoadVariableSizedValue();
  void LoadDataEndian(void *, unsigned, unsigned);
  char buffer[0x20];
  unsigned iBufferSize, iBufferPosition;
};
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
class BSFixedStringCS : public BSFixedString {
public:
  BSFixedStringCS() { FUN_141b41ca0(this); }
  ~BSFixedStringCS() { FUN_141b41e60(this); }
};
extern void FUN_140d06d40(BGSLoadGameBuffer *, BSFixedStringCS &);
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

class CombatBehaviorStack {
public:
  unsigned char *pBuffer;
  unsigned uiBufferSize, uiSize;
  void CheckBuffer(unsigned size);
  unsigned Push(unsigned size) {
    unsigned end = uiSize + ((size + 3) & ~3u);
    CheckBuffer(end);
    unsigned offset = uiSize;
    uiSize = end;
    return offset;
  }
};
class CombatBlackboardMemberBase {
public:
  virtual ~CombatBlackboardMemberBase();
  virtual unsigned GetDataSize() const;
  virtual void CopyData() const;
  virtual void ConstructData(void *) const;
  virtual void DestroyData(void *) const;
  virtual void ResetData(void *) const;
  virtual void SaveGame(void *, const void *) const;
  virtual void LoadGame(BGSLoadGameBuffer *, void *) const;
  BSFixedString Name;
};

template <class K, class V> struct BlackboardTable {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  unsigned allocatorState, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(K key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool FindEntry(K const &key, Entry *&found) const {
    unsigned hash = Hash(key);
    found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        while (e && !(e->key == key)) {
          Entry *next = e->next;
          e = (next && next != sentinel) ? next : 0;
        }
        found = e;
      }
    }
    return found != 0;
  }
  bool Find(K const &key, V &out) const {
    Entry *found;
    bool valid = FindEntry(key, found);
    if (valid)
      out = found->value;
    return valid;
  }
};
class CombatBlackboardManager {
public:
  struct {
    void *mapBase;
    BlackboardTable<BSStringPool::Entry *, CombatBlackboardMemberBase const *>
        table;
  } MemberMap;
};
extern CombatBlackboardManager &FUN_14088d9d0();
typedef BlackboardTable<const CombatBlackboardMemberBase *, unsigned>
    MemberTable;
extern void FUN_14088dca0(MemberTable *);
class MemberOffsets : public MemberTable {
public:
  __forceinline void Insert(const CombatBlackboardMemberBase *member,
                            unsigned offset) {
    unsigned hash = Hash(member);
    Entry *freeEntry;
    while (true) {
      Entry *table = entries;
      if (table) {
        const unsigned mask = capacity - 1;
        Entry *slot = table + ((capacity - 1) & (size_t)hash);
        if (!slot->next) {
          Entry *last = sentinel;
          slot->key = member;
          slot->value = offset;
          slot->next = last;
          --freeCount;
          return;
        }
        Entry *it = slot;
        do {
          if (it->key == member) {
            it->value = offset;
            return;
          }
          it = it->next;
        } while (it != sentinel);
        unsigned remaining = freeCount;
        freeEntry = 0;
        if (remaining) {
          while (!freeEntry) {
            freeIndex = (freeIndex - 1) & mask;
            if (!table[freeIndex].next)
              freeEntry = &table[freeIndex];
          }
          freeCount = remaining - 1;
          unsigned oldHash = Hash(slot->key);
          Entry *home = table + (oldHash & (capacity - 1));
          if (slot == home) {
            Entry *next = slot->next;
            freeEntry->key = member;
            freeEntry->value = offset;
            freeEntry->next = next;
            slot->next = freeEntry;
          } else {
            while (home->next != slot)
              home = home->next;
            memcpy_s(freeEntry, sizeof(Entry), slot, sizeof(Entry));
            home->next = freeEntry;
            slot->next = sentinel;
            slot->key = member;
            slot->value = offset;
          }
          return;
        }
      }
      FUN_14088dca0(this);
    }
  }
};
class CombatBlackboard {
public:
  struct {
    void *mapBase;
    MemberOffsets table;
  } Map;
  CombatBehaviorStack Stack;
  unsigned __int64 Lock;
  unsigned uiFlags;
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410017d0
void CombatBlackboard::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  unsigned count = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < count; ++i) {
    BSFixedStringCS memberName;
    FUN_140d06d40(apLoadGameBuffer, memberName);
    CombatBlackboardManager &manager = FUN_14088d9d0();
    const CombatBlackboardMemberBase *member = 0;
    manager.MemberMap.table.Find(memberName.pData, member);
    bool skip = !member;
    unsigned size = apLoadGameBuffer->LoadVariableSizedValue();
    unsigned start = apLoadGameBuffer->iBufferPosition;
    unsigned uioffset;
    if (member) {
      CombatBehaviorStack &stack = Stack;
      unsigned memberSize = member->GetDataSize();
      uioffset = stack.Push(memberSize);
      void *data = Stack.pBuffer + uioffset;
      member->ConstructData(data);
      member->LoadGame(apLoadGameBuffer, data);
    }
    if (apLoadGameBuffer->iBufferPosition < start + size)
      apLoadGameBuffer->iBufferPosition = start + size;
    if (!skip)
      Map.table.Insert(member, uioffset);
  }
  apLoadGameBuffer->LoadDataEndian(&uiFlags, sizeof(uiFlags), sizeof(uiFlags));
}
}   // namespace f4m_1410017d0
