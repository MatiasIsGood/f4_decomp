// src/f4staging/f4blk_140cf0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x140cf1130
namespace f4m_140cf1130 {
extern __declspec(thread) int DAT_146a8c9c0;     // memory context (TLS)
extern __declspec(thread) void* DAT_146a8cb20;   // TLS pointer tested before the screenshot

struct AutoMemContext
{
	AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
	~AutoMemContext() { DAT_146a8c9c0 = iOld; }
	int iOld;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(const NiPointer& rhs)
	{
		if (m_pObject != rhs.m_pObject)
		{
			T* pOld = m_pObject;
			T* pNew = rhs.m_pObject;
			if (pNew) pNew->IncRefCount();
			m_pObject = pNew;
			if (pOld) pOld->DecRefCount();
		}
		return *this;
	}
	T* m_pObject;
};

class NiTexture : public NiRefObject {};

namespace BSGraphics { enum Usage { USAGE_DEFAULT = 0 }; }
namespace ScreenShot { void BufferScreenShot(NiPointer<NiTexture>& rspTexture, unsigned int uiWidthDiv, unsigned int uiHeightDiv, BSGraphics::Usage eUsage); }

class Sky { public: void Update(float afTime); };
struct SkyOwner_145aa4288 { char pad[0x98]; Sky* pSky; };
extern SkyOwner_145aa4288* DAT_145aa4288;
extern float DAT_145aa4260;

class BGSSaveLoadManager
{
public:
	void BufferSceneScreenShot();
	char pad[0x198];
	NiPointer<NiTexture> spScreenshot;   // 198
};

// src: PC_PDB_2019 0x140cf1130
void BGSSaveLoadManager::BufferSceneScreenShot()
{
	AutoMemContext kMemContext(0x59);
	DAT_145aa4288->pSky->Update(DAT_145aa4260);
	NiPointer<NiTexture> ptextureScreenshot;
	if (DAT_146a8cb20)
		ScreenShot::BufferScreenShot(ptextureScreenshot, 1, 3, (BSGraphics::Usage)3);
	spScreenshot = ptextureScreenshot;
}
}   // namespace f4m_140cf1130

// @f4 0x140cf1c80
namespace f4m_140cf1c80 {
extern void FUN_141b10830(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);

class BSFixedString {
public:
  const char *pData;
  BSFixedString();
  BSFixedString(const char *);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  unsigned QLength() const;
  bool operator==(const BSFixedString &o) const { return pData == o.pData; }
  bool operator!=(const BSFixedString &o) const { return pData != o.pData; }
};

enum BSEventNotifyControl { kContinue = 0, kStopSending = 1 };
template <class T> class BSTEventSource;
namespace SPECIALMenuEvent {
struct NameChangedEvent {
  const char *name;
  bool bChanged;
};
}
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &arEvent, BSTEventSource<T> *);
};

struct PlayerEntry {
  unsigned __int64 key;
  BSFixedString value;
  PlayerEntry *next;
};
struct PlayerMap {
  void *mapBase;
  unsigned traits, capacity, freeCount, lastFree;
  PlayerEntry *sentinel;
  void *allocator;
  PlayerEntry *entries;
  __forceinline bool find(const unsigned __int64 &key, PlayerEntry *&found) const {
    unsigned hash;
    FUN_141b10830(hash, key, 0);
    found = 0;
    if (entries) {
      PlayerEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool get(const unsigned __int64 &key, BSFixedString &out) const {
    PlayerEntry *entry;
    bool found = find(key, entry);
    if (found)
      out = entry->value;
    return found;
  }
};

extern const char *DAT_143731870;

class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
  char pad08[0x70 - 8];
  PlayerMap PlayerIDNameMap;
  char pad_after[0xd0 - 0x70 - sizeof(PlayerMap)];
  unsigned __int64 CurrentPlayerID;
  void CreateNewPlayerID();
  virtual BSEventNotifyControl ProcessEvent(const SPECIALMenuEvent::NameChangedEvent &arEvent,
                                            BSTEventSource<SPECIALMenuEvent::NameChangedEvent> *);
};

// src: PC_PDB_2019 0x140cf1c80
BSEventNotifyControl BGSSaveLoadManager::ProcessEvent(const SPECIALMenuEvent::NameChangedEvent &arEvent,
                                                      BSTEventSource<SPECIALMenuEvent::NameChangedEvent> *) {
  if (arEvent.bChanged) {
    BSFixedString currentname;
    if (!CurrentPlayerID ||
        (PlayerIDNameMap.get(CurrentPlayerID, currentname) && currentname.QLength() &&
         currentname != BSFixedString(arEvent.name) && currentname != BSFixedString(DAT_143731870)))
      CreateNewPlayerID();
  }
  return kContinue;
}
}   // namespace f4m_140cf1c80
