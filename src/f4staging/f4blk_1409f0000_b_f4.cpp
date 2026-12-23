// src/f4staging/f4blk_1409f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1409fbb40
namespace f4m_1409fbb40 {
struct BSFixedString {
  const char *text;
};

extern void FUN_141b10830(unsigned *result, const char *key, unsigned seed);

template <class Value> struct PropertyIndex {
  struct Entry {
    BSFixedString key;
    Value value;
    Entry *next;
  };
  unsigned long long tableStorage;
  unsigned allocation;
  unsigned capacity;
  unsigned freeCount;
  unsigned freePosition;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *locate(const BSFixedString &key) const {
    unsigned hash;
    FUN_141b10830(&hash, key.text, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key.text == key.text) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  bool find(const BSFixedString &key, Value &result) const {
    Entry *found = locate(key);
    bool present = found != 0;
    if (present)
      result = found->value;
    return present;
  }
};

struct JsonValue;
struct BinarySerializer;
struct PipboyValue {
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame() = 0;
  virtual void Serialize(JsonValue *) = 0;
  virtual void SerializeChanges(BinarySerializer *, bool) = 0;
  virtual unsigned char GetType() = 0;
  virtual void changed() = 0;
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};

template <class T> struct PipboyScalar : PipboyValue {
  T value;
  void set(T replacement) {
    if (value != replacement) {
      value = replacement;
      changed();
    }
  }
};

class PipboyObject : public PipboyValue {
public:
  PropertyIndex<PipboyValue *> fields;
  template <class T> T *get(const BSFixedString &name) const {
    PipboyValue *property = 0;
    fields.find(name, property);
    return static_cast<T *>(property);
  }
};

class PipboyRadioData {
public:
    const PipboyObject *GetRadioStation(unsigned int auiId) const;
};

struct PipboyDataManager {
    char pad[0xa28];
    PipboyRadioData RadioData;
};

class BGSNote;
class PlayerCharacter {
public:
    void StopHolotape(BGSNote *apHolotape);
};

struct RadioState {
    char pad[0x1ac];
    float fFrequency;
};

namespace RadioManager {
void EnablePlayerRadio(bool abEnable, bool abPlayOnOffSound);
}

class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned long long aSize, unsigned int auiAlignment, bool abAlignmentRequired);

class PipboyCommandResult {
public:
    PipboyCommandResult(unsigned int auiCommandId, bool abSuccess, bool abRefresh);
    static void *operator new(size_t aSize) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), aSize, 0, false);
    }
    char data[0x10];
};

class PipboyCommand {
public:
    virtual ~PipboyCommand();
    unsigned int uiCommandId;
    char pad[0x28 - 0xc];
};

class ToggleRadioStationCommand : public PipboyCommand {
public:
    virtual const PipboyCommandResult *DoExecute();
    unsigned int uiRadioStationId;
};

extern PipboyDataManager *DAT_1458d0af0;
extern RadioState *DAT_1459d9dd0;
extern PlayerCharacter *DAT_145aa4388;
extern BSFixedString DAT_145a69e08, DAT_145a69e10;

// src: PC_PDB_2019 0x1409fbb40
const PipboyCommandResult *ToggleRadioStationCommand::DoExecute() {
    const PipboyObject *station = DAT_1458d0af0->RadioData.GetRadioStation(uiRadioStationId);
    float frequency = station->get<PipboyScalar<float> >(DAT_145a69e08)->value;
    bool active = station->get<PipboyScalar<bool> >(DAT_145a69e10)->value;
    if (active) {
        RadioManager::EnablePlayerRadio(false, true);
    } else {
        RadioManager::EnablePlayerRadio(true, true);
        DAT_1459d9dd0->fFrequency = frequency;
        DAT_145aa4388->StopHolotape(0);
    }
    return new PipboyCommandResult(uiCommandId, true, false);
}
}   // namespace f4m_1409fbb40
