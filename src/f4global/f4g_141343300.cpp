#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <ctype.h>
class BSLog {
public:
    char storage[0x58];
    BSLog(const char*,const char*,bool,unsigned,unsigned);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
class ScrapHeap {
public:
    void* Allocate(size_t, size_t);
    void Deallocate(void*);
};
extern void FUN_141b41ca0(BSFixedString*);
extern void FUN_141b41e60(BSFixedString*);
extern const char* FUN_141b41fe0(const BSFixedString*);
extern const char DAT_142d90db4[], DAT_142d90ca0[];
int FormatTextBuffer(char*, size_t, const char*, ...);
namespace BSScript {
struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual unsigned __int64 EmptyHandle() const;
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void GetHandleName(unsigned __int64,BSFixedString&);
};
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
    volatile long refCount;
};
}
struct VMRef {
    BSScript::IVirtualMachine* pObject;
    VMRef(BSScript::IVirtualMachine* const& src) : pObject(0) {
        if (src) { pObject = src; _InterlockedIncrement(&pObject->refCount); }
    }
    ~VMRef() { if (pObject) { long refs = _InterlockedDecrement(&pObject->refCount); if (!refs) delete pObject; } }
    BSScript::IVirtualMachine* operator->() const { return pObject; }
};
struct GameVM {
    char eventSinks[0xb0];
    BSScript::IVirtualMachine* impl;
};
extern GameVM* DAT_1458d3308;
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

struct ObjectLogKernelEntry {
  unsigned __int64 key;
  BSLog *log;
  ObjectLogKernelEntry *next;
};
struct ObjectLogKernelNoOp {};
struct ObjectLogKernel;
extern bool FUN_141346140(ObjectLogKernel *, struct ObjectLogKernelEntry *, unsigned,
                          const unsigned __int64 &, BSLog *const &, struct ObjectLogKernelNoOp &);
extern void FUN_1413484a0(ObjectLogKernel *);

struct ObjectLogKernel {
  typedef ObjectLogKernelEntry Entry;
  typedef ObjectLogKernelNoOp NoOp;
  unsigned state, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const unsigned __int64 &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline bool Get(unsigned __int64 key, BSLog *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->log;
    return exists;
  }
  __forceinline void Insert(const unsigned __int64& key, BSLog *const &value, unsigned hash) {
    NoOp noop;
    while (!FUN_141346140(this, entries, hash, key, value, noop))
      FUN_1413484a0(this);
  }

};
struct ObjectLogMap { void* policy; ObjectLogKernel kernel; };
namespace GameScript {
class Profiler {
    virtual ~Profiler();
    BSSpinLock kDataLock;
    BSLog* pGlobalProfilingLog;
    char kWatchedStacks[48], kWatchedScripts[48];
    ObjectLogMap kWatchedObjects;
public:
    void RegisterObjectForProfile(unsigned __int64 ahCObj);
};
// src: PC_PDB_2019 0x141343300
void Profiler::RegisterObjectForProfile(unsigned __int64 ahCObj) {
    VMRef vm(DAT_1458d3308->impl);
    const unsigned __int64 handle = ahCObj;
    if (handle != vm->GetObjectHandlePolicy()->EmptyHandle()) {
        BSAutoLock<BSSpinLock> lock(kDataLock);
        BSLog* plog;
        if (!kWatchedObjects.kernel.Get(handle, plog) || !plog) {
            BSFixedString sobjName;
            FUN_141b41ca0(&sobjName);
            vm->GetObjectHandlePolicy()->GetHandleName(handle, sobjName);
            unsigned bytes = static_cast<unsigned>(strlen(FUN_141b41fe0(&sobjName))) + 5;
            char* name = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(bytes,8));
            FormatTextBuffer(name,bytes,DAT_142d90db4,FUN_141b41fe0(&sobjName));
            unsigned length = bytes - 1;
            if (length >= 36) { name[36] = 0; length = 36; }
            for (unsigned i = 0; i < length; ++i) {
                char c = name[i];
                if (c != '_' && !isalnum(c)) name[i] = '_';
            }
            plog = new BSLog(name,DAT_142d90ca0,false,4,2048);
            kWatchedObjects.kernel.Insert(ahCObj,plog,ObjectLogKernel::Hash(handle));
            MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(name);
            FUN_141b41e60(&sobjName);
        }
    }
}
}
