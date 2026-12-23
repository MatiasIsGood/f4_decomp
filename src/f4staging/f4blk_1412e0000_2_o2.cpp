// src/f4staging/f4blk_1412e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1412e2030
namespace f4m_1412e2030 {
// src: PC_PDB_2019 0x1412e2030

enum ENUM_FORM_ID {};

class BGSBaseAlias;

void* FUN_1405f4950(BGSBaseAlias* apAlias);

class BGSRefCollectionAlias {
public:
    static BGSRefCollectionAlias* IsRefCollectionAlias(BGSBaseAlias* apAlias);
};

class BGSRefAlias {
public:
    static BGSRefAlias* IsRefAlias(BGSBaseAlias* apAlias);
};

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    static ENUM_FORM_ID GetFormTypeByNumericID(unsigned int auiFormID);

    uint64_t f00[3];
    uint16_t f18;
    uint8_t formType; // +0x1a
};

class TESQuest : public TESForm {
public:
    BGSBaseAlias* GetAlias(unsigned int auiAliasID) const;
};

namespace GameScript {

class HandlePolicy {
public:
    virtual ~HandlePolicy();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint64_t EmptyHandle() const; // +0x30 (6)

    bool GetHandleType(uint64_t aHandle, uint32_t& arTypeOut) const;
};

// src: PC_PDB_2019 0x1412e2030
bool HandlePolicy::GetHandleType(uint64_t aHandle, uint32_t& arTypeOut) const
{
    bool bValid = (aHandle != EmptyHandle());
    if (bValid) {
        uint16_t usUpper = static_cast<uint16_t>(aHandle >> 48);
        if (usUpper == 0) {
            uint16_t usAlias = static_cast<uint16_t>(aHandle >> 32);
            uint32_t uiFormID = static_cast<uint32_t>(aHandle);
            if (usAlias != 0xffff) {
                TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
                if (pForm && pForm->formType == 0x50) {
                    BGSBaseAlias* pAlias = static_cast<TESQuest*>(pForm)->GetAlias(usAlias);
                    if (pAlias) {
                        if (FUN_1405f4950(pAlias)) {
                            arTypeOut = 0xa2;
                        } else if (BGSRefCollectionAlias::IsRefCollectionAlias(pAlias)) {
                            arTypeOut = 0xa5;
                        } else if (BGSRefAlias::IsRefAlias(pAlias)) {
                            arTypeOut = 0xa1;
                        } else {
                            bValid = false;
                        }
                    } else {
                        bValid = false;
                    }
                } else {
                    bValid = false;
                }
            } else {
                ENUM_FORM_ID eFormType = TESForm::GetFormTypeByNumericID(uiFormID);
                arTypeOut = eFormType;
                bValid = (eFormType != 0);
            }
        } else if (usUpper == 1) {
            arTypeOut = 0x40;
        } else if (usUpper == 2) {
            arTypeOut = 0xa3;
        } else if (usUpper == 3) {
            arTypeOut = 0xa4;
        } else {
            bValid = false;
        }
    }
    return bValid;
}

} // namespace GameScript
}   // namespace f4m_1412e2030

// @f4 0x1412e2150
namespace f4m_1412e2150 {
// TESForm::GetFormByNumericID (not declared in TESForm.h)
TESForm* FUN_140152c90(unsigned int aiSearchID);

class BGSBaseAlias;

// src: PDB 1.10.155 (base, GetAlias)
class TESQuest : public TESForm
{
public:
    BGSBaseAlias* GetAlias(unsigned int aiAliasID) const;
};

// src: PDB 1.10.155 (vtable, AliasName at 0x08, pOwningQuest at 0x10)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString AliasName;  // 0x08
    TESQuest* pOwningQuest;   // 0x10
};

// src: PC_PDB_2019 0x141b20ae0 (IsLayerInUse)
class BSInputEnableManager
{
public:
    bool IsLayerInUse(unsigned int auiLayerID);
};

extern BSInputEnableManager* DAT_1458d0780;

namespace GameScript
{
    // src: PC_PDB_2019 0x1412e2150 (virtual slots 0..6)
    class HandlePolicy
    {
    public:
        virtual ~HandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& aruiType) const;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 aHandle) const;
        virtual unsigned __int64 EmptyHandle() const;
    };

    namespace
    {
        // src: PC_PDB_2019 0x1412e4cf0
        TESObjectREFR* GetInventoryObjectRefr(unsigned short ausInventoryID, unsigned int auiContainerID);

        // Q14: bool helper preserves the game's shr/test sequence on iFormFlags bit 21
        inline bool IsFormStillLoading(const TESForm* apForm)
        {
            return ((apForm->iFormFlags >> 21) & 1) != 0;
        }
    }
}

// src: PC_PDB_2019 0x1412e2150
bool GameScript::HandlePolicy::IsHandleLoaded(unsigned __int64 auiHandle) const
{
    bool bLoaded = (auiHandle == EmptyHandle());
    if (!bLoaded)
    {
        unsigned short usType = static_cast<unsigned short>(auiHandle >> 48);
        if (usType == 0)
        {
            unsigned short usAliasID = static_cast<unsigned short>(auiHandle >> 32);
            unsigned int uiFormID = static_cast<unsigned int>(auiHandle);
            if (usAliasID == 0xFFFF)
            {
                TESForm* pForm = FUN_140152c90(uiFormID);
                bLoaded = pForm && !IsFormStillLoading(pForm);
            }
            else
            {
                TESForm* pForm = FUN_140152c90(uiFormID);
                BGSBaseAlias* pAlias = 0;
                if (pForm && pForm->cFormType == 0x50)
                {
                    pAlias = static_cast<TESQuest*>(pForm)->GetAlias(usAliasID);
                }
                bLoaded = pAlias && !IsFormStillLoading(pAlias->pOwningQuest);
            }
        }
        else if (usType == 1)
        {
            TESObjectREFR* pRefr = GetInventoryObjectRefr(
                static_cast<unsigned short>(auiHandle >> 32),
                static_cast<unsigned int>(auiHandle));
            bLoaded = pRefr && !IsFormStillLoading(pRefr);
        }
        else if (usType == 2)
        {
            TESForm* pForm = FUN_140152c90(static_cast<unsigned int>(auiHandle));
            bLoaded = pForm && !IsFormStillLoading(pForm);
        }
        else if (usType == 3)
        {
            bLoaded = DAT_1458d0780->IsLayerInUse(static_cast<unsigned int>(auiHandle));
        }
    }
    return bLoaded;
}
}   // namespace f4m_1412e2150

// @f4 0x1412e2240
namespace f4m_1412e2240 {
extern unsigned char DAT_1458d0780[];
__int64 FUN_140152c90(int);
__int64 FUN_1405d98e0(__int64, int);
__int64 FUN_1412e4c10(__int64, __int64);
unsigned char FUN_141b20ae0(__int64, __int64);

unsigned char FUN_1412e2240(__int64 a0, __int64 a1)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1014;
    unsigned int v1023;
    __int64 v1024;
    unsigned char v1039;
    __int64 v1044;
    unsigned char v1054;
    __int64 v1061;
    unsigned char v1070;
    unsigned int v1071;
    __int64 v1076;
    unsigned char v1085;
    __int64 v1086;
    unsigned char v1087;
    unsigned char t20;
    v1003 = (__int64)((__int64)(a1));
    v1004 = (__int64)((unsigned __int64)(v1003) >> (unsigned char)48);
    if ((unsigned short)(v1004) == (unsigned short)0) {
        v1005 = (__int64)((__int64)(a1));
        v1006 = (unsigned int)((int)65535);
        v1007 = (__int64)((unsigned __int64)(v1005) >> (unsigned char)32);
        v1008 = (unsigned int)((unsigned int)(a1));
        if ((unsigned short)(v1007) != (unsigned short)(v1006)) {
            v1009 = (unsigned int)((unsigned int)0);
            v1014 = (__int64)FUN_140152c90((int)((int)(v1008)));
            if (v1014 != (__int64)0) {
                if ((unsigned char)*(unsigned char*)((char*)(v1014) + 26) == (unsigned char)80) {
                    v1023 = (unsigned int)((unsigned short)(v1007));
                    v1024 = (__int64)(v1014);
                    v1014 = (__int64)FUN_1405d98e0((__int64)(v1024), (int)((int)(v1023)));
                    v1009 = (__int64)(v1014);
                }
            }
            v1039 = (unsigned char)(v1009 != (__int64)0);
            return (unsigned char)(v1039);
        }
        v1044 = (__int64)FUN_140152c90((int)((int)(v1008)));
        v1054 = (unsigned char)(v1044 != (__int64)0);
        return (unsigned char)(v1054);
    }
    if ((unsigned short)(v1004) == (unsigned short)1) {
        v1061 = (__int64)FUN_1412e4c10((__int64)((unsigned __int64)(a1) >> (unsigned char)32), (__int64)(a1));
        v1070 = (unsigned char)(v1061 != (__int64)0);
        return (unsigned char)(v1070);
    }
    if ((unsigned short)(v1004) == (unsigned short)2) {
        v1071 = (unsigned int)((unsigned int)(a1));
        v1076 = (__int64)FUN_140152c90((int)((int)(v1071)));
        v1085 = (unsigned char)(v1076 != (__int64)0);
        return (unsigned char)(v1085);
    }
    if ((unsigned short)(v1004) == (unsigned short)3) {
        v1086 = (__int64)((__int64)(*(__int64*)DAT_1458d0780));
        t20 = (unsigned char)FUN_141b20ae0((__int64)(v1086), (__int64)((__int64)(a1)));
        return (unsigned char)(t20);
    }
    v1087 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1087);
}
}   // namespace f4m_1412e2240

// @f4 0x1412e2310
namespace f4m_1412e2310 {
// GameScript::HandlePolicy, virtual function slot 5.  src: RTTI (GameScript::HandlePolicy vftable)

extern void* DAT_1458cf080;
bool FUN_14011b060(void* a1, uint64_t a2);

struct GameScript {
    bool HandlePolicy(uint64_t a2);
};

bool GameScript::HandlePolicy(uint64_t a2) {
    uint16_t policy = static_cast<uint16_t>(a2 >> 48);
    return policy == 1 || (policy == 0 && FUN_14011b060(DAT_1458cf080, a2));
}
}   // namespace f4m_1412e2310

// @f4 0x1412e2350
namespace f4m_1412e2350 {
// Returns the constant.
uint64_t FUN_1412e2350()
{
    return 0xffff00000000ULL;
}
}   // namespace f4m_1412e2350

// @f4 0x1412e2630
namespace f4m_1412e2630 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_1412e2630(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*, uint32_t, void*)>(p0))[1](p0, 0x40, p1);
}
}   // namespace f4m_1412e2630

// @f4 0x1412e2730
namespace f4m_1412e2730 {
class DispatchInterface1412e2730_10 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1412e4cf0(uint64_t, uint32_t);

uint64_t FUN_1412e2730(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1412e2730_10*>(arg1)->Invoke();
    if (!(static_cast<uint32_t>((arg2 >> 0x30)) != 1)) {
        const uint64_t callResult2 = FUN_1412e4cf0((arg2 >> 0x20), static_cast<uint32_t>(arg2));
        if (!(callResult2 == 0)) {
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(callResult2 + 0x14);
            return (static_cast<uint64_t>(value4) | 0xffff00000000ULL);
        }
        return callResult1;
    }
    return callResult1;
}
}   // namespace f4m_1412e2730

// @f4 0x1412e2e10
namespace f4m_1412e2e10 {
typedef unsigned __int64 Handle;
struct Overwrite {};
extern void FUN_1400244d0(BSSpinLock *, const char *);
extern void FUN_141b10830(unsigned *, Handle, unsigned);
extern __declspec(thread) unsigned DAT_146a8c9c0;
template <class V> struct Record {
  Handle key;
  V value;
  Record *next;
};
template <class V> struct RegistryMap {
  typedef Record<V> Entry;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  unsigned hash(Handle key) const {
    unsigned code;
    FUN_141b10830(&code, key, 0);
    return code;
  }
  bool lookup(Handle key, V &value) const {
    unsigned code = hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (code & (capacity - 1));
      if (e && e->next)
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
typedef RegistryMap<unsigned> Counts;
typedef RegistryMap<bool> Flags;
extern bool FUN_1412e6640(Counts *, Counts::Entry *, unsigned, const Handle &,
                          const unsigned &, const Overwrite &);
extern bool FUN_1412e67b0(Flags *, Flags::Entry *, unsigned, const Handle &,
                          const bool &, const Overwrite &);
extern void FUN_1412e7e40(Counts *);
extern void FUN_1412e7f50(Flags *);
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() { DAT_146a8c9c0 = previous; }
};
struct ScopedLock {
  BSSpinLock *guard;
  explicit ScopedLock(BSSpinLock &l) : guard(&l) { FUN_1400244d0(guard, 0); }
  void release() {
    if (guard) {
      long n = guard->lockCount;
      long left = n - 1;
      if (!left) {
        guard->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long *)&guard->lockCount, left, n);
      } else
        _InterlockedDecrement((long *)&guard->lockCount);
    }
  }
};
template <class T> struct HandleMap {
  void *policy;
  T table;
};
namespace GameScript {
struct HandlePolicy {
  void *dispatch;
  BSSpinLock lock;
  HandleMap<Counts> persistRefCount;
  HandleMap<Flags> queuedPromotes;
  void ReleaseHandle(Handle key);
};
} // namespace GameScript
// src: RTTI and modding community, HandlePolicy virtual slot 14
void GameScript::HandlePolicy::ReleaseHandle(Handle key) {
  const Handle lookupKey = key;
  ScopedLock locker(this->lock);
  unsigned count;
  Counts &counts = persistRefCount.table;
  if (counts.lookup(lookupKey, count) && count) {
    MemoryContext context(18);
    if (count != 1 && count != ~0u) {
      --count;
      unsigned hash = counts.hash(lookupKey);
      Overwrite overwrite;
      while (
          !FUN_1412e6640(&counts, counts.entries, hash, key, count, overwrite))
        FUN_1412e7e40(&counts);
    } else {
      Flags &flags = queuedPromotes.table;
      bool marked;
      if (flags.lookup(lookupKey, marked) && marked) {
        unsigned code = flags.hash(lookupKey);
        if (flags.entries) {
          Flags::Entry *e = flags.entries + (code & (flags.capacity - 1));
          if (e->next) {
            Flags::Entry *previous = 0;
            do {
              if (e->key == lookupKey) {
                Flags::Entry *next = e->next;
                if (next == flags.sentinel) {
                  if (previous)
                    previous->next = flags.sentinel;
                  e->next = 0;
                } else {
                  e->next = 0;
                  memcpy_s(e, sizeof(*e), next, sizeof(*next));
                  next->next = 0;
                }
                ++flags.freeCount;

                break;
              }
              previous = e;
              e = e->next;
            } while (e != flags.sentinel);
          }
        }
      } else {
        bool value = false;
        unsigned hash = flags.hash(lookupKey);
        Overwrite overwrite;
        while (
            !FUN_1412e67b0(&flags, flags.entries, hash, key, value, overwrite))
          FUN_1412e7f50(&flags);
      }
      {
        unsigned code = counts.hash(lookupKey);
        if (counts.entries) {
          Counts::Entry *e = counts.entries + (code & (counts.capacity - 1));
          if (e->next) {
            Counts::Entry *previous = 0;
            do {
              if (e->key == lookupKey) {
                Counts::Entry *next = e->next;
                if (next == counts.sentinel) {
                  if (previous)
                    previous->next = counts.sentinel;
                  e->next = 0;
                } else {
                  e->next = 0;
                  memcpy_s(e, sizeof(*e), next, sizeof(*next));
                  next->next = 0;
                }
                ++counts.freeCount;

                break;
              }
              previous = e;
              e = e->next;
            } while (e != counts.sentinel);
          }
        }
      }
    }
    context.restore();
  }
  locker.release();
}
}   // namespace f4m_1412e2e10
