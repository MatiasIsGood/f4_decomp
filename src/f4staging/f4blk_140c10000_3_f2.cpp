// src/f4staging/f4blk_140c10000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include "BSFixedString.h"

// @f4 0x140c130e0
namespace f4m_140c130e0 {
struct PipboyValue {
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void NotifyChange();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> struct PipboyPrimitive : PipboyValue {
  T value;
  void set(T next) {
    if (value != next) {
      value = next;
      NotifyChange();
    }
  }
};
typedef const char *Key;
struct ValueEntry {
  Key key;
  PipboyValue *value;
  ValueEntry *next;
};
extern void FUN_141b10830(unsigned *, Key, unsigned);
struct MemberMap {
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  ValueEntry *sentinel;
  void *allocation;
  ValueEntry *entries;

  bool find(const Key &key, ValueEntry *&result) {
    unsigned hash;
    FUN_141b10830(&hash, key, 0);
    if (entries) {
      ValueEntry *entry = entries + (static_cast<size_t>(capacity - 1) & hash);
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            result = entry;
            return result != 0;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return false;
  }
  template <class T> PipboyPrimitive<T> *get(const Key &key) {
    PipboyValue *value = 0;
    ValueEntry *entry = 0;
    if (find(key, entry))
      value = entry->value;
    return static_cast<PipboyPrimitive<T> *>(value);
  }
};
struct PipboyObject : PipboyValue {
  MemberMap members;
  template <class T> PipboyPrimitive<T> *get(const Key &key) {
    return members.get<T>(key);
  }
};
extern Key DAT_145a693a8, DAT_145a69390, DAT_145a69398;
extern unsigned FUN_140af1660();
extern PipboyObject *FUN_140c12fd0(PipboyObject *, unsigned);
extern int FUN_140c0b750(float, float);

void FUN_140c130e0(PipboyObject *current, PipboyObject *comparison) {
  float total = 0.0f, previous = 0.0f;
  for (unsigned i = 0; i < FUN_140af1660(); ++i) {
    PipboyObject *a = FUN_140c12fd0(current, i + 1);
    if (a)
      total += a->get<float>(DAT_145a693a8)->value;
    PipboyObject *b = FUN_140c12fd0(comparison, i + 1);
    if (b)
      previous += b->get<float>(DAT_145a693a8)->value;
  }
  for (unsigned i = 0; i < FUN_140af1660(); ++i) {
    PipboyObject *a = FUN_140c12fd0(current, i + 1);
    if (a) {
      PipboyPrimitive<float> *difference = a->get<float>(DAT_145a69390);
      PipboyPrimitive<int> *rating = a->get<int>(DAT_145a69398);
      if (difference && rating) {
        difference->set(total - previous);
        rating->set(FUN_140c0b750(total, previous));
      }
    }
  }
}
}   // namespace f4m_140c130e0

// @f4 0x140c133a0
namespace f4m_140c133a0 {
// src: PC_PDB_2019 0x140c133a0

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void SetDirty();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad08[0x10];
    void SetValue(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            SetDirty();
        }
    }

    T Value;   // +0x18
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad08[0x10];
    PipboyMemberMap Members;   // +0x18
};

namespace InventoryUserUIUtils
{
    unsigned int GetNumDamagePositions();
}

PipboyObject* FUN_140c12fd0(PipboyObject* apItemObj, unsigned int auiIndex);   // GetItemCardDamageEntry

extern "C" BSFixedString DAT_145a693a8;   // damage value member
extern "C" BSFixedString DAT_145a69390;   // difference member
extern "C" BSFixedString DAT_145a69398;   // difference state member

namespace
{
void InitResistComparisonDifference(PipboyObject* apItemObj)
{
    for (unsigned int i = 0; i < InventoryUserUIUtils::GetNumDamagePositions();) {
        PipboyObject* pEntry = FUN_140c12fd0(apItemObj, ++i);
        if (pEntry) {
            const float fValue = pEntry->GetPrimitiveMember<float>(DAT_145a693a8)->Value;
            PipboyPrimitiveValue<float>* pDifference = pEntry->GetPrimitiveMember<float>(DAT_145a69390);
            PipboyPrimitiveValue<unsigned int>* pState = pEntry->GetPrimitiveMember<unsigned int>(DAT_145a69398);
            if (pDifference && pState) {
                pDifference->SetValue(fValue);
                pState->SetValue(fValue == 0.0f ? 0 : 3);
            }
        }
    }
}
}
}   // namespace f4m_140c133a0

// @f4 0x140c135b0
namespace f4m_140c135b0 {
struct PipboyValue {
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void NotifyChange();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> struct PipboyPrimitive : PipboyValue {
  T value;
  void set(T next) {
    if (value != next) {
      value = next;
      NotifyChange();
    }
  }
};
typedef const char *Key;
struct ValueEntry {
  Key key;
  PipboyValue *value;
  ValueEntry *next;
};
extern void FUN_141b10830(unsigned *, Key, unsigned);
struct MemberMap {
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  ValueEntry *sentinel;
  void *allocation;
  ValueEntry *entries;

  bool find(const Key &key, ValueEntry *&result) {
    unsigned hash;
    FUN_141b10830(&hash, key, 0);
    if (entries) {
      ValueEntry *entry = entries + (static_cast<size_t>(capacity - 1) & hash);
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            result = entry;
            return result != 0;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return false;
  }
  template <class T> PipboyPrimitive<T> *get(const Key &key) {
    PipboyValue *value = 0;
    ValueEntry *entry = 0;
    if (find(key, entry))
      value = entry->value;
    return static_cast<PipboyPrimitive<T> *>(value);
  }
};
struct PipboyObject : PipboyValue {
  MemberMap members;
  template <class T> PipboyPrimitive<T> *get(const Key &key) {
    return members.get<T>(key);
  }
};
extern Key DAT_145a693a8, DAT_145a69390, DAT_145a69398;
extern unsigned FUN_140af1660();
extern PipboyObject *FUN_140c12fd0(PipboyObject *, unsigned);
extern int FUN_140c0b750(float, float);

void FUN_140c135b0(PipboyObject *current, PipboyObject *comparison) {
  for (unsigned i = 0; i < FUN_140af1660(); ++i) {
    PipboyObject *a = FUN_140c12fd0(current, i + 1);
    if (a) {
      float value = a->get<float>(DAT_145a693a8)->value;
      PipboyObject *b = FUN_140c12fd0(comparison, i + 1);
      float previous = b ? b->get<float>(DAT_145a693a8)->value : 0.0f;
      PipboyPrimitive<float> *difference = a->get<float>(DAT_145a69390);
      PipboyPrimitive<int> *rating = a->get<int>(DAT_145a69398);
      if (difference && rating) {
        difference->set(difference->value - previous);
        rating->set(FUN_140c0b750(value, value - difference->value));
      }
    }
  }
}
}   // namespace f4m_140c135b0
