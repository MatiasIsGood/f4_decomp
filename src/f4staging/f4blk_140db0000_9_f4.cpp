// src/f4staging/f4blk_140db0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x140db90f0
namespace f4m_140db90f0 {
class ActorValueInfo;

class ActorValue {
public:
    uint64_t pad00[0xd0 / 8];
    ActorValueInfo* pExperience;
    uint64_t padD8[(0x100 - 0xd8) / 8];
    ActorValueInfo* pIntelligence;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void ModActorValue(const ActorValueInfo& arInfo, float afDelta);

    float GetClampedActorValue(const ActorValueInfo& arInfo) const;
};

class TESForm {
public:
    uint64_t unk00;
};

class TESObjectREFR : public TESForm {
public:
    uint64_t pad08[(0x58 - 0x08) / 8];
    ActorValueOwner kActorValueOwner;
};

class TESObjectWEAP : public TESForm {
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;

    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* p = pInstanceData;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

class AiFormulas {
public:
    static void ModEarnedExperience(float afIntelligence, float& arfExperience);
};

class Actor;

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        kModExperience = 0x16
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

class Actor : public TESObjectREFR {
public:
    void RewardExperience(float afAmount, bool abDirect, TESObjectREFR* apActionTarget, TESObjectWEAP* apKillWeapon);
};

// src: PC_PDB_2019 0x140db90f0
void Actor::RewardExperience(float afAmount, bool abDirect, TESObjectREFR* apActionTarget, TESObjectWEAP* apKillWeapon) {
    if (afAmount > 0.0f) {
        if (!abDirect) {
            ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
            float fIntel = kActorValueOwner.GetClampedActorValue(*av.pIntelligence);
            AiFormulas::ModEarnedExperience(fIntel, afAmount);
            BGSObjectInstance actionTargetInstance(apActionTarget, 0);
            BGSObjectInstance killWeaponInstance(apKillWeapon, 0);
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModExperience, this, &killWeaponInstance, &actionTargetInstance, &afAmount);
        }
        ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
        kActorValueOwner.ModActorValue(*av.pExperience, afAmount);
    }
}
}   // namespace f4m_140db90f0

// @f4 0x140db93b0
namespace f4m_140db93b0 {
// Gives an actor a new face archetype: drops every face archetype keyword the actor has, adds the new one and
// refreshes the face expression.

// BSTArrayBase constructor, InitialReserve and destructor (not declared in BSTArray.h yet, see its header comment).
void FUN_141b10d00(BSTArrayBase* array);
bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* array);

// The scrap-heap block of a BSTArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArray whose block comes from the scrap heap.  src: modding community (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() { FUN_141b10d00(this); }

    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    bool InitialReserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        return FUN_141b10d50(this, functor, count, sizeof(T));
    }

    bool Contains(const T& item) const
    {
        uint32_t count = size;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                found = i;
            }
        }
        return found != 0xFFFFFFFF;
    }
};

class TBO_InstanceData;

// src: PC_PDB_2019 (class name)
class BGSKeyword {
public:
    // src: modding community (enum and value names)
    enum KeywordType {
        kAnimFaceArchetype = 15
    };

    // src: PC_PDB_2019 0x140569070
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, uint16_t index);
    // src: PC_PDB_2019 0x140568cd0
    bool IsType(KeywordType type) const;
};

// Number of face archetype keywords.  src: reasoned name
extern uint8_t DAT_1459da538;

// src: PC_PDB_2019 (class name)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t refCount;
    uint32_t unk0C;
};

// Receives events of one type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent {
    struct Event;
}

// src: PC_PDB_2019 (class name)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// Something that has keywords.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* instanceData);
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& keywords, const TBO_InstanceData* instanceData) const;
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 0x1403f7040
    void AddKeyword(const BGSKeyword* keyword);
    // src: PC_PDB_2019 0x1403f70e0
    void RemoveKeyword(const BGSKeyword* keyword);
};

// src: PC_PDB_2019 (class name)
class Actor : public TESObjectREFR {
public:
    void ChangeFaceArchetypeExpression(BGSKeyword* archetype);
    // src: PC_PDB_2019 0x140db94f0
    void SetFaceToArchetypeExpression();
};

// src: PC_PDB_2019 0x140db93b0
void Actor::ChangeFaceArchetypeExpression(BGSKeyword* archetype)
{
    BSScrapArray<const BGSKeyword*> keywords;
    keywords.InitialReserve(16);
    CollectAllKeywords(keywords, 0);
    for (uint8_t i = DAT_1459da538; i != 0;) {
        --i;
        const BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAnimFaceArchetype, i);
        if (keywords.Contains(keyword)) {
            RemoveKeyword(keyword);
        }
    }
    if (archetype && archetype->IsType(BGSKeyword::kAnimFaceArchetype)) {
        AddKeyword(archetype);
    }
    SetFaceToArchetypeExpression();
}
}   // namespace f4m_140db93b0

// @f4 0x140db94f0
namespace f4m_140db94f0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
  ScrapHeap *pScrapHeap;
  void *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() throw() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
  void Deallocate() throw();
};
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *DAT_142c49db8[];
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned reserve) throw() {
    FUN_141b10d00(this);
    struct Functor {
      const void *const *methods;
      BSScrapArrayAllocator *allocator;
    };
    Functor functor = {DAT_142c49db8, this};
    FUN_141b10d50(this, &functor, reserve, sizeof(T));
  }

  __forceinline ~BSScrapArray() throw() {
    T *p = static_cast<T *>(pBuffer);
    if (p) {
      for (unsigned i = 0, n = size; i < n; ++i, ++p)
        p->~T();
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};

class BGSKeyword {
public:
  enum KeywordType { FaceArchetype = 15 };
  static BGSKeyword *GetTypedKeywordByIndex(KeywordType, unsigned short);
  struct Methods {
    void *other[58];
    const char *(*GetFormEditorID)(BGSKeyword *);
  };
  Methods *methods;
};
class Actor;
class BSFixedString {
  const char *pData;

public:
  BSFixedString(const char *);
  ~BSFixedString();
  const char *QString() const;
};
class AIProcess {
public:
  bool TransitionToExpression(Actor &, const BSFixedString &);
};
enum SEX { Male, Female };
class TESNPC {
public:
  SEX GetSex();
};

class KeywordSource {
public:
  struct Methods {
    void *preceding[2];
    void (*Collect)(KeywordSource *, BSScrapArray<BGSKeyword *> &, bool);
  };
  Methods *methods;
};
class Actor {
  char refState[0x50];
  KeywordSource keywords;
  char referenceData[0x88];
  TESNPC *pObjectReference;
  char actorState[0x218];
  AIProcess *pCurrentProcess;

public:
  void SetFaceToArchetypeExpression();
};
extern unsigned char DAT_1459da538;
extern const char *DAT_1437152b8;
extern int FUN_1400431d0(char *, size_t, const char *, ...);

namespace DynamicIdleDataSingleton {
const BSFixedString &QDefaultArchetype();
const BSFixedString &QFaceArchetypePrefix();
} // namespace DynamicIdleDataSingleton
// src: PC_PDB_2019 0x140db94f0
void Actor::SetFaceToArchetypeExpression() {
  BSScrapArray<BGSKeyword *> keywordsAppliedA(16);
  keywords.methods->Collect(&keywords, keywordsAppliedA, false);
  unsigned char count = DAT_1459da538;
  bool success = false;
  char buffer[256];
  if (count) {
    for (unsigned char i = 0; i < count; ++i) {
      BGSKeyword *key =
          BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::FaceArchetype, i);
      unsigned found = ~0u;
      unsigned n = 0;
      unsigned length = keywordsAppliedA.size;
      if (length) {
        BGSKeyword **cursor =
            static_cast<BGSKeyword **>(keywordsAppliedA.pBuffer);
        for (; n < length && found == ~0u; ++n, ++cursor)
          if (*cursor == key)
            found = n;
      }
      if (found != ~0u && pCurrentProcess) {
        if (pObjectReference->GetSex() == 1) {
          FUN_1400431d0(buffer, sizeof(buffer), "%s%s", DAT_1437152b8,
                        key->methods->GetFormEditorID(key));
          {
            AIProcess *process = pCurrentProcess;
            success =
                process->TransitionToExpression(*this, BSFixedString(buffer));
          }
        }
        if (!success) {
          AIProcess *process = pCurrentProcess;
          success = process->TransitionToExpression(
              *this, BSFixedString(key->methods->GetFormEditorID(key)));
        }
        i = count;
      }
    }
  }
  if (!success && pCurrentProcess) {
    if (pObjectReference->GetSex() == 1) {
      FUN_1400431d0(buffer, sizeof(buffer), "%s%s%s", DAT_1437152b8,
                    DynamicIdleDataSingleton::QFaceArchetypePrefix().QString(),
                    DynamicIdleDataSingleton::QDefaultArchetype().QString());
      {
        AIProcess *process = pCurrentProcess;
        success = process->TransitionToExpression(*this, BSFixedString(buffer));
      }
    }
    if (!success) {
      FUN_1400431d0(buffer, sizeof(buffer), "%s%s",
                    DynamicIdleDataSingleton::QFaceArchetypePrefix().QString(),
                    DynamicIdleDataSingleton::QDefaultArchetype().QString());
      AIProcess *process = pCurrentProcess;
      process->TransitionToExpression(*this, BSFixedString(buffer));
    }
  }
}
}   // namespace f4m_140db94f0
