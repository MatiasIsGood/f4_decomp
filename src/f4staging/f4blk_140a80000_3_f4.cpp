// src/f4staging/f4blk_140a80000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140a83bc0
namespace f4m_140a83bc0 {
class BSFixedString {void* pData;public: ~BSFixedString();};
struct ApplyColorUpdateEvent;
class HUDQuestVaultBoySwfName;
template<class T> class BSTEventSink {public: virtual ~BSTEventSink() {}};
template<class T> class BSTEventSource {public: void UnregisterSink(BSTEventSink<T>*);};
struct HUDQuestEventSource {unsigned char owner[16];BSTEventSource<HUDQuestVaultBoySwfName> source;};
extern HUDQuestEventSource* DAT_145a61b80;
template<class T> class BSTOptional
{
    unsigned __int64 storage;
    bool initialized;
public:
    ~BSTOptional() {if(initialized) {reinterpret_cast<T*>(&storage)->~T();initialized=false;}}
};
template<class T> class BSTValueEventSink : public BSTEventSink<T>
{
    struct BSTEventValueData {BSTOptional<BSFixedString> OptionalValue;bool EventReceived;} EventDataStruct;
    BSSpinLock DataLock;
public:
    virtual ~BSTValueEventSink() {if(DAT_145a61b80) DAT_145a61b80->source.UnregisterSink(this);}
};
class BSGFxDisplayObject {unsigned char displayLayout[72];public: virtual ~BSGFxDisplayObject();};
class BSGFxShaderFXTarget : public BSGFxDisplayObject,public BSTEventSink<ApplyColorUpdateEvent> {unsigned char shaderLayout[88];};
class HUDComponentBase : public BSGFxShaderFXTarget {unsigned char componentLayout[72];public: virtual ~HUDComponentBase();};
class HUDQuestVaultBoy : public HUDComponentBase
{
    BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
    bool QueueUnloadSwfAfterFadeOut;
public:
    virtual ~HUDQuestVaultBoy();
};
// src: PC_PDB_2019 0x140a83bc0
HUDQuestVaultBoy::~HUDQuestVaultBoy() {}
}   // namespace f4m_140a83bc0

// @f4 0x140a83c50
namespace f4m_140a83c50 {
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *);
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  const char *mValue;
  unsigned __int64 DataAux;
  explicit Value(unsigned aType) throw() : pObjectInterface(0), Type(aType) {}
  bool IsManaged(unsigned bit) const { return (Type >> bit) & 1; }
  ~Value() {
    if (IsManaged(6)) {
      pObjectInterface->ObjectRelease(this, (void *)mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform

class BSFixedString {
public:
  BSFixedString(const BSFixedString &arOther) throw();
  ~BSFixedString() throw();
  const char *QString() const throw();
  const char *pString;
};

template <class T> struct BSTOptional {
  BSTOptional(const BSTOptional &o) throw() : engaged(false) {
    if (o.engaged) {
      new (storage) T(*reinterpret_cast<const T *>(o.storage));
      engaged = true;
    }
  }
  ~BSTOptional() throw() {
    if (engaged)
      reinterpret_cast<T *>(storage)->~T();
  }
  T *operator->() throw() { return reinterpret_cast<T *>(storage); }
  __declspec(align(8)) char storage[sizeof(T)];
  bool engaged;
};

template <class T> struct BSTValueEventSinkData {
  BSTOptional<T> value;
  bool changed;
};

template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw() {}
};
struct HUDQuestVaultBoySwfName;
template <class E> class BSTValueEventSink : public BSTEventSink<E> {
public:
  __forceinline BSTValueEventSinkData<BSFixedString> ConsumeData() throw() {
    BSAutoLock<BSSpinLock> locker(lock);
    BSTValueEventSinkData<BSFixedString> copy(data);
    data.changed = false;
    return copy;
  }
  BSTValueEventSinkData<BSFixedString> data;
  BSSpinLock lock;
};

class BSGFxObject {
public:
  char value[0x30];
  bool Invoke(const char *name, Scaleform::GFx::Value *presult) throw();
  bool Invoke(const char *name, Scaleform::GFx::Value *presult, const Scaleform::GFx::Value *pargs, unsigned nargs) throw();
};
class BSGFxDisplayObject : public BSGFxObject {
public:
  virtual ~BSGFxDisplayObject();
  char displayState[16];
};
class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
  char shaderState[0xb0 - 0x48];
};
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
  virtual void UpdateDisplayObject() throw();
  void SetWidgetDisplayEnabled(bool aEnabled) throw();
  bool IsWidgetDisplayEnabled() const throw();
  char componentState[0xec - 0xb0];
  unsigned int uiDisplayState;
  char componentTail[0xf8 - 0xf0];
};

class HUDQuestVaultBoy : public HUDComponentBase {
public:
  BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;
  bool QueueUnloadSwfAfterFadeOut;

protected:
  virtual void UpdateDisplayObject() throw();
};

// src: PC_PDB_2019 0x140a83c50
void HUDQuestVaultBoy::UpdateDisplayObject() {
  BSTValueEventSinkData<BSFixedString> swfName(QuestVaultBoySwfName.ConsumeData());
  if (swfName.changed) {
    bool bHasName = swfName.value.engaged;
    if (bHasName) {
      Scaleform::GFx::Value arg(6);
      arg.mValue = swfName.value->QString();
      Invoke("SWFLoad", 0, &arg, 1);
    }
    QueueUnloadSwfAfterFadeOut = !bHasName;
    SetWidgetDisplayEnabled(bHasName);
  }
  if (QueueUnloadSwfAfterFadeOut && uiDisplayState == 1 && !IsWidgetDisplayEnabled()) {
    QueueUnloadSwfAfterFadeOut = false;
    Invoke("SWFUnload", 0);
  }
  HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a83c50
