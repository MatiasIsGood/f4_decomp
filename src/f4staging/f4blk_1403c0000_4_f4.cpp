// src/f4staging/f4blk_1403c0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1403c4120
namespace f4m_1403c4120 {
extern void FUN_141b107a0(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class NiNode;
class BSOcclusionShape;
class BSMultiBoundRoom;
class BSPortalGraph;
class ExtraDataList;
class TESObjectREFR;
class TESObjectCELL;

template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &rhs) : value(rhs.value) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class NiAVObject {
public:
  char pad0[0x28];
  NiNode *parent;
  char pad1[0xb0 - 0x30];
  NiPoint3 world;
};

class BSOcclusionShape {
public:
  char pad0[0x10];
  NiPoint3 center;
};

class BSMultiBoundNode {
public:
  long references;
  virtual ~BSMultiBoundNode();
  virtual void DeleteThis();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void Reserved8();
  virtual void Reserved9();
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual void Reserved17();
  virtual void Reserved18();
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void Reserved43();
  virtual void Reserved44();
  virtual void Reserved45();
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual void Reserved59();
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual BSMultiBoundRoom *GetMultiBound();
  virtual bool Test(const NiPoint3 &);
  virtual void Reserved69();
  virtual int Test2(const NiPoint3 &);
};

class TESObjectREFR {
public:
  char pad0[0x10];
  unsigned flags;
  char pad1[0x100 - 0x14];
  ExtraDataList *extra;
  RefHandle GetHandle();
  bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }
};

extern BSOcclusionShape *FUN_140090b10(ExtraDataList *self);
extern void FUN_140480b20(TESObjectREFR *self, TESObjectREFR *apRef);
extern void FUN_141caae10(BSMultiBoundRoom *self, BSOcclusionShape *apOccluder);
extern BSPortalGraph *FUN_1404949c0(void *self);
extern NiNode *FUN_140267610(const TESObjectCELL *self);
extern void FUN_1403c8650(TESObjectCELL *const apCell, TESObjectREFR *const apRef, NiAVObject *const apChild, BSPortalGraph *const apPortalGraph);
extern bool FUN_1403c86f0(TESObjectCELL *const apCell, BSMultiBoundNode *const apRoomNode, TESObjectREFR *const apRef, NiAVObject *const apChild, BSPortalGraph *const apPortalGraph);

struct RoomPtr {
  BSMultiBoundNode *ptr;
  RoomPtr() : ptr(0) {}
  ~RoomPtr() {
    if (ptr && !_InterlockedDecrement(&ptr->references))
      ptr->DeleteThis();
  }
  BSMultiBoundNode *operator->() const { return ptr; }
  operator bool() const { return ptr != 0; }
};

struct RoomEntry {
  unsigned key;
  BSMultiBoundNode *value;
  RoomEntry *next;
};

struct RoomTable {
  unsigned pad0[3];
  unsigned capacity;
  unsigned pad1[2];
  RoomEntry *sentinel;
  void *allocator;
  RoomEntry *entries;
  __forceinline RoomEntry *Find(const RefHandle &key) const {
    unsigned hash;
    FUN_141b107a0(hash, key.value, 0);
    RoomEntry *found = 0;
    if (entries) {
      RoomEntry *slot = entries + (size_t(hash) & (capacity - 1));
      if (slot && slot->next) {
        do {
          if (slot->key == key.value) {
            found = slot;
            break;
          }
          slot = slot->next;
        } while (slot && slot != sentinel);
      }
    }
    return found;
  }
  bool Get(const RefHandle &key, RoomPtr &out) const {
    RoomEntry *found = Find(key);
    if (found && found->value) {
      out.ptr = found->value;
      _InterlockedIncrement(&out.ptr->references);
    }
    return found != 0;
  }
};

struct LoadedCellData {
  char pad0[0x60];
  RoomTable rooms;
  char pad1[0x1b8 - 0x60 - sizeof(RoomTable)];
  BSPortalGraph *portalGraph;
};
class TESWorldSpace {
public:
  char pad0[0x168];
  RoomTable *rooms;
};
struct PortalGraphData {
  char pad0[0x38];
  unsigned count;
};

class TESObjectCELL {
public:
  char pad0[0x40];
  unsigned short cellFlags;
  char pad1[0xc8 - 0x42];
  TESWorldSpace *pWorldSpace;
  LoadedCellData *pLoadedData;
  bool AttachObjectToRoom(TESObjectREFR *apRef, NiAVObject *apRef3D,
                          TESObjectREFR *apBoundRef, bool &arFoundRoom,
                          bool aMultipleRoomTest);
};

// src: PC_PDB_2019 0x1403c4120
bool TESObjectCELL::AttachObjectToRoom(TESObjectREFR *apRef, NiAVObject *apRef3D,
                                       TESObjectREFR *apBoundRef,
                                       bool &arFoundRoom,
                                       bool aMultipleRoomTest) {
  MemoryContext context(0x67);
  RoomPtr room;
  RoomTable *table = (cellFlags & 1) ? &pLoadedData->rooms : pWorldSpace->rooms;
  table->Get(apBoundRef->GetHandle(), room);
  bool result = false;
  if (room) {
    if (room->GetMultiBound() && !apBoundRef->IsDeleted()) {
      BSPortalGraph *graph = pLoadedData ? pLoadedData->portalGraph : 0;
      if (!graph)
        graph = (!(cellFlags & 1) && pWorldSpace) ? FUN_1404949c0(pWorldSpace) : 0;
      if (aMultipleRoomTest && ((PortalGraphData *)graph)->count &&
          apRef3D->parent != FUN_140267610(this)) {
        FUN_1403c8650(this, apRef, apRef3D, graph);
        arFoundRoom = true;
        result = true;
      } else {
        const NiPoint3 &pos = apRef3D->world;
        NiPoint3 center = pos;
        bool bOcc = false;
        if (BSOcclusionShape *occ = FUN_140090b10(apRef->extra)) {
          center = occ->center;
          bOcc = true;
        }
        if (room->Test(center) ||
            (aMultipleRoomTest && room->Test2(pos))) {
          FUN_140480b20(apRef, apBoundRef);
          if (aMultipleRoomTest && arFoundRoom &&
              apRef3D->parent != FUN_140267610(this)) {
            FUN_1403c8650(this, apRef, apRef3D, graph);
            result = true;
          } else {
            BSMultiBoundRoom *mb = room->GetMultiBound();
            if (bOcc) {
              FUN_141caae10(mb, FUN_140090b10(apRef->extra));
              result = true;
            } else {
              bool ok = FUN_1403c86f0(this, room.ptr, apRef, apRef3D, graph);
              arFoundRoom = true;
              result = !(aMultipleRoomTest && !ok);
            }
          }
        }
      }
    }
  }
  return result;
}
}   // namespace f4m_1403c4120
