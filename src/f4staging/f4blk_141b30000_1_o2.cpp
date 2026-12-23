// src/f4staging/f4blk_141b30000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

// @f4 0x141b310b0
namespace f4m_141b310b0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_141b31330(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141b310b0(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_141b31330(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141b310b0

// @f4 0x141b311e0
namespace f4m_141b311e0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141b30e00(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141b311e0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141b30e00(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141b311e0

// @f4 0x141b31330
namespace f4m_141b31330 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141b30e60(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141b31330(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141b30e60(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141b31330

// @f4 0x141b31480
namespace f4m_141b31480 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141b31480
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141b30520(HashMap_141b31480* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141b30fa0(HashMap_141b31480* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141b31480(HashMap_141b31480* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141b30520(map, map->entries, hash, key, value, &existed))
    {
        FUN_141b30fa0(map);
    }
}
}   // namespace f4m_141b31480

// @f4 0x141b31510
namespace f4m_141b31510 {
struct HashMap_141b31510
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141b30690(HashMap_141b31510* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141b310b0(HashMap_141b31510* map);

void FUN_141b31510(HashMap_141b31510* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141b30690(map, map->entries, keyHash, key, value, &result))
        FUN_141b310b0(map);
}
}   // namespace f4m_141b31510

// @f4 0x141b31600
namespace f4m_141b31600 {
extern "C" __declspec(dllimport) long strtol(const char* str, char** endptr, int base);

extern "C" uint32_t DAT_143846610;
extern "C" uint32_t DAT_143846614;
extern "C" const char DAT_142e0dda0[];
extern "C" const char DAT_142e0e310[];
extern "C" const char DAT_142e0e350[];
extern "C" const char DAT_142e0e3d0[];
extern "C" const char DAT_142e0e408[];
extern "C" void* DAT_142e0e448;

struct Device_141b31600 {
    void* vtbl;                  
    uint32_t unk08;              
    uint32_t unk0c;              
    uint64_t unk10;              
    uint32_t unk18;              
    uint32_t unk1c;              
    uint32_t unk20;              
    uint32_t unk24;              
    void* unk28;                 
    uint64_t unk30;              
    uint32_t unk38;              
    uint32_t unk3c;              
    uint64_t unk40;              
    uint32_t unk48;              
    uint32_t unk4c;              
    uint32_t unk50;              
    uint32_t unk54;              
    void* unk58;                 
    uint64_t unk60;              
    uint32_t unk68;              
    uint32_t unk6c;              
};

struct LayoutData_141b31600 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
};

void FUN_141b40260(LayoutData_141b31600* dest, const char* source, size_t length);
void FUN_141b2fb80(Device_141b31600* device, LayoutData_141b31600* data);
void FUN_141b31740(Device_141b31600* device, LayoutData_141b31600* data);
void FUN_141b40310(LayoutData_141b31600* data);

Device_141b31600* FUN_141b31600(Device_141b31600* device)
{
    device->unk08 = 0;
    device->unk0c = 0;
    (&device->unk28)[0] = &DAT_143846610;
    device->unk1c = 0;
    device->unk20 = 0;
    device->unk24 = 0;
    device->unk38 = 0;
    device->unk3c = 0;
    (&device->unk4c)[0] = 0;
    device->unk50 = 0;
    device->unk54 = 0;
    (&device->unk68)[0] = 0;
    device->unk6c = 0;
    device->unk58 = &DAT_143846614;
    device->vtbl = &DAT_142e0e448;

    char buffer[16];
    LayoutData_141b31600 local30;
    LayoutData_141b31600 local68;

    FUN_141b40260(&local68, DAT_142e0dda0, 0x56c);
    FUN_141b2fb80(device, &local68);

    char* end = buffer + 8;
    if (GetKeyboardLayoutNameA(buffer)) {
        uint16_t layout = (uint16_t)strtol(buffer, &end, 16);
        const char* name;
        switch (layout) {
        case 0x407: name = DAT_142e0e310; break;
        case 0x40c: name = DAT_142e0e350; break;
        case 0x410: name = DAT_142e0e3d0; break;
        case 0x80a: name = DAT_142e0e408; break;
        default: goto cleanup;
        }
        FUN_141b40260(&local30, name, strlen(name));
        FUN_141b31740(device, &local30);
        FUN_141b40310(&local30);
    }
cleanup:
    FUN_141b40310(&local68);
    return device;
}
}   // namespace f4m_141b31600

// @f4 0x141b31740
namespace f4m_141b31740 {
class BSFixedStringCS {
public:
  BSFixedStringCS() throw();
  BSFixedStringCS(const char *) throw();
  ~BSFixedStringCS() throw();
  BSFixedStringCS &operator=(const BSFixedStringCS &) throw();
  BSFixedStringCS &operator=(BSFixedStringCS &&) throw();
  const char *data;
};

class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual bool IsGood() const;
  unsigned __int64 GetLine(char *pBuffer, unsigned __int64 uiMaxBytes) throw();
};

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue) throw();
}

template <class K, class V> class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  void *hashPolicy;
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *find(const K &key) const throw() {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *result = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            result = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return result;
  }
  bool GetAt(const K &key, V &value) const throw() {
    Entry *entry = find(key);
    bool found = entry != 0;
    if (found)
      value = entry->value;
    return found;
  }
};

class BSInputDevice {
public:
  struct InputButton {
    BSFixedStringCS strName;
    float fHeldDownSecs;
    unsigned uiKeycode;
  };
  virtual void Initialize() = 0;
  int eDeviceType;
  int iDeviceID;
  BSTHashMap<unsigned, InputButton *> deviceButtons;
  BSTHashMap<BSFixedStringCS, unsigned> buttonNameIDMap;
};

class BSKeyboardDevice : public BSInputDevice {
protected:
  void LoadLocaleDiffsFromStream(NiBinaryStream &arStream);
};

// src: PC_PDB_2019 0x141b31740
void BSKeyboardDevice::LoadLocaleDiffsFromStream(NiBinaryStream &arStream) {
  if (!arStream.IsGood())
    return;
  char pbufferA[1024] = {0};
  char tempString[1024];
  while (arStream.GetLine(pbufferA, sizeof(pbufferA))) {
    char *pcontext = 0;
    BSFixedStringCS localeButtonName;
    unsigned uihardwareVal = 0;
    strncpy_s(tempString, sizeof(tempString), pbufferA, sizeof(tempString) - 1);
    tempString[1023] = 0;
    localeButtonName = BSFixedStringCS(strtok_s(tempString, "\t\r", &pcontext));
    sscanf_s(strtok_s(0, "\t\r", &pcontext), "%x", &uihardwareVal);
    InputButton *pbutton;
    if (deviceButtons.GetAt(uihardwareVal, pbutton))
      pbutton->strName = localeButtonName;
  }
}
}   // namespace f4m_141b31740

// @f4 0x141b31910
namespace f4m_141b31910 {
extern "C" {
    extern const void* DAT_142e0db18[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b2ffb0(void* p);
    void FUN_141b2eab0(void* p);
    void FUN_141b2e9f0(void* p);
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* FUN_141b31910(Obj* self, uint32_t flags) {
    self->vptr = DAT_142e0db18;
    FUN_141b2ffb0(self);
    FUN_141b2eab0(&self->m48);
    FUN_141b2e9f0(&self->m18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141b31910

// @f4 0x141b31990
namespace f4m_141b31990 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141b32460(ConstructedObject* object);

extern const char DAT_142e0e488;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141b31990(ConstructedObject* object)
{
    FUN_141b32460(object);
    object->vtable = &DAT_142e0e488;
    return object;
}
}   // namespace f4m_141b31990

// @f4 0x141b319c0
namespace f4m_141b319c0 {
extern void* DAT_142e0db18[];
void FUN_141b2ffb0(void* apThis);
void FUN_141b2eab0(void* apThis);
void FUN_141b2e9f0(void* apThis);

void FUN_141b319c0(void** apThis)
{
	*apThis = DAT_142e0db18;
	FUN_141b2ffb0(apThis);
	FUN_141b2eab0(reinterpret_cast<char*>(apThis) + 0x48);
	FUN_141b2e9f0(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace f4m_141b319c0

// @f4 0x141b31a00
namespace f4m_141b31a00 {
class BSPCVirtualKeyboardDevice;

void FUN_141b31a00(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace f4m_141b31a00

// @f4 0x141b31a10
namespace f4m_141b31a10 {
class BSPCVirtualKeyboardDevice;

void FUN_141b31a10(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace f4m_141b31a10

// @f4 0x141b31a20
namespace f4m_141b31a20 {
class BSPCVirtualKeyboardDevice;

void FUN_141b31a20(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace f4m_141b31a20

// @f4 0x141b31a30
namespace f4m_141b31a30 {
class BSPCVirtualKeyboardDevice;

void FUN_141b31a30(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace f4m_141b31a30

// @f4 0x141b31a40
namespace f4m_141b31a40 {
class BSPCVirtualKeyboardDevice;

void FUN_141b31a40(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace f4m_141b31a40

// @f4 0x141b31a50
namespace f4m_141b31a50 {
class BSPCVirtualKeyboardDevice;

void FUN_141b31a50(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace f4m_141b31a50

// @f4 0x141b31a60
namespace f4m_141b31a60 {
class BSPCVirtualKeyboardDevice;

void FUN_141b31a60(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace f4m_141b31a60

// @f4 0x141b31a70
namespace f4m_141b31a70 {
struct Member_141b31a70
{
    void FUN_141b2eab0(); // destructor of the member at 0x48
    void FUN_141b2e9f0(); // destructor of the member at 0x18

    uint8_t unk00[0x30];
};

// src: RTTI
class BSInputDevice
{
public:
    BSInputDevice() {}
    virtual ~BSInputDevice() {}

    void FUN_141b31a70();
    void FUN_141b2ffb0(); // releases the device's bindings

    uint8_t          unk08[0x10];
    Member_141b31a70 first;  // 0x18
    Member_141b31a70 second; // 0x48
};

// Destructor.
void BSInputDevice::FUN_141b31a70()
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->BSInputDevice::BSInputDevice();
    FUN_141b2ffb0();
    second.FUN_141b2eab0();
    first.FUN_141b2e9f0();
}
}   // namespace f4m_141b31a70

// @f4 0x141b31aa0
namespace f4m_141b31aa0 {
extern "C" {
    extern const void* DAT_142e0db18[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b2ffb0(void* p);
    void FUN_141b2eab0(void* p);
    void FUN_141b2e9f0(void* p);
    void FUN_141b0f450(void* a, void* b);
    void FUN_141b0f2e0(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* FUN_141b31aa0(Obj* self, uint32_t flags) {
    self->vptr = DAT_142e0db18;
    FUN_141b2ffb0(self);
    FUN_141b2eab0(&self->m48);
    FUN_141b2e9f0(&self->m18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141b31aa0

// @f4 0x141b31b20
namespace f4m_141b31b20 {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 uiValue;
};
extern void* DAT_142e0e4d8[];
void FUN_141b2e200(Object* apThis);

Object* FUN_141b31b20(Object* apThis)
{
	FUN_141b2e200(apThis);
	apThis->pVtable = DAT_142e0e4d8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141b31b20

// @f4 0x141b31b60
namespace f4m_141b31b60 {
// Vtables of the handler and its base class.  src: RTTI (class keys)
extern "C" char DAT_142e0e4d8[];   // ??_7BSPCGamepadDeviceHandler@@6B@
extern "C" char DAT_142e0db18[];   // ??_7BSInputDevice@@6B@

// Releases the gamepad device at +0xb0.  src: reasoned name
struct Device;

struct DeviceVtbl {
    void* pad000[4];                       // +0x00 .. +0x1f
    void (*release)(Device* self, int mode);   // +0x20
};

struct Device {
    DeviceVtbl* vtable;
};

// Destroys the object's base state.  src: reasoned name
void FUN_141b2ffb0(void* self);

// Destroys the member at +0x48.  src: reasoned name
void FUN_141b2eab0(void* member);

// Destroys the member at +0x18.  src: reasoned name
void FUN_141b2e9f0(void* member);

// Gamepad device handler object.  src: reasoned name
struct GamepadHandler {
    void** vtable;          // +0
    char pad008[0xa8];
    Device* device;         // +0xb0
};

// Tears the gamepad handler down.  src: reasoned name
void FUN_141b31b60(GamepadHandler* self)
{
    self->vtable = (void**)DAT_142e0e4d8;

    Device* device = self->device;
    if (device)
        device->vtable->release(device, 1);

    self->vtable = (void**)DAT_142e0db18;
    FUN_141b2ffb0(self);
    FUN_141b2eab0((char*)self + 0x48);
    FUN_141b2e9f0((char*)self + 0x18);
}
}   // namespace f4m_141b31b60

// @f4 0x141b31bc0
namespace f4m_141b31bc0 {
class Object_141b31bc0 {
public:
    virtual void Slot00();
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
};

void FUN_141b32bf0(Object_141b31bc0* object);

// src: reasoned; FUN_141b32bf0, then vtable slot 14. Name unknown.
void FUN_141b31bc0(Object_141b31bc0* object)
{
    FUN_141b32bf0(object);
    object->Slot14();
}
}   // namespace f4m_141b31bc0

// @f4 0x141b31bf0
namespace f4m_141b31bf0 {
// src: reasoned layout from this function: the gamepad device (slot 3 says it is connected, slot 1 polls it)
class GamepadDevice {
public:
    virtual void v00();
    virtual void v01(float time);
    virtual void v02();
    virtual bool v03();

    uint32_t unk08;
    int32_t userIndex;   // 0C
    uint8_t unk10[0x9c];
    bool enabled;        // AC
};

// src: RTTI (.?AVBSPCGamepadDeviceHandler@@, a BSInputDevice); fields from this function; slot 14 resets it
class BSPCGamepadDeviceHandlerView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();

    uint32_t unk08;
    int32_t userIndex;      // 0C
    uint8_t unk10[0x9c];
    bool enabled;           // AC
    uint8_t unkAD[3];
    GamepadDevice* device;  // B0
};

extern bool DAT_143846340;   // whether gamepad input is allowed

// src: RTTI (slot 1 of BSPCGamepadDeviceHandler's vtable); the function's name is not known. Copies the enabled flag
// and user index to the device, resets the handler (slot 14) unless it is enabled with a user and input is allowed,
// and polls a connected device with the frame time.
void FUN_141b31bf0(BSPCGamepadDeviceHandlerView* handler, float time)
{
    if (handler->device) {
        handler->device->enabled = handler->enabled;
        handler->device->userIndex = handler->userIndex;
    }
    if (!handler->enabled || handler->userIndex == -1 || !DAT_143846340) {
        handler->v14();
    }
    if (handler->device && handler->device->v03() && DAT_143846340) {
        handler->device->v01(time);
    }
}
}   // namespace f4m_141b31bf0

// @f4 0x141b31c90
namespace f4m_141b31c90 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x10
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void FUN_141b31c90(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_141b31c90(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_141b31c90

// @f4 0x141b31cb0
namespace f4m_141b31cb0 {
// src: RTTI — BSPCGamepadDeviceHandler, virtual function slot 5.
// The forwarded object's slot at vtable +0x28 is modelled as onDeviceChange.
class GamepadForwardTarget {
public:
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void onDeviceChange() {}
};

// src: RTTI — BSPCGamepadDeviceHandler stand-in (only the fields this function needs).
class BSPCGamepadDeviceHandler {
public:
    char unk00[0xb0];
    GamepadForwardTarget* target;   // +0xb0

    void FUN_141b31cb0();
};

void BSPCGamepadDeviceHandler::FUN_141b31cb0() {
    if (target)
        target->onDeviceChange();
}
}   // namespace f4m_141b31cb0

// @f4 0x141b31cd0
namespace f4m_141b31cd0 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x30
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void FUN_141b31cd0(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_141b31cd0(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_141b31cd0

// @f4 0x141b31f20
namespace f4m_141b31f20 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x38
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void FUN_141b31f20(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_141b31f20(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_141b31f20

// @f4 0x141b31f40
namespace f4m_141b31f40 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x40
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void FUN_141b31f40(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_141b31f40(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_141b31f40

// @f4 0x141b31f60
namespace f4m_141b31f60 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x48
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void FUN_141b31f60(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_141b31f60(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_141b31f60

// @f4 0x141b31f80
namespace f4m_141b31f80 {
// Real name: BSPCGamepadDeviceHandler::ResetDeviceLight  // src: PDB 1.10.155
class BSPCGamepadDeviceDelegate
{
public:
    virtual void Initialize() {}
    virtual void Poll(float) {}
    virtual void Shutdown() {}
    virtual bool IsConnected() { return false; }
    virtual void dtr_BSInputDevice() {}
    virtual void ClearInputState() {}
    virtual void SetVibration(float, float) {}
    virtual void SetDirectionRepeatRates(float, float, bool) {}
    virtual void RestoreDirectionRepeatRates(bool) {}
    virtual void SetDeviceLight(const unsigned int (*)[3]) {}
    virtual void ResetDeviceLight() {}
};

class BSPCGamepadDeviceHandler
{
public:
    unsigned char basePadding[0xb0];
    BSPCGamepadDeviceDelegate* pCurrentPCGamePadDelegate;
};

void FUN_141b31f80(BSPCGamepadDeviceHandler* handler)
{
    BSPCGamepadDeviceDelegate* delegate = handler->pCurrentPCGamePadDelegate;
    if (delegate != nullptr)
        delegate->ResetDeviceLight();
}
}   // namespace f4m_141b31f80

// @f4 0x141b31fa0
namespace f4m_141b31fa0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e0e5d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141b31fa0();
};
// Base class constructor.
void FUN_141b2e200(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141b31fa0()
{
    FUN_141b2e200(this);
    vftable = DAT_142e0e5d8;
    return this;
}
}   // namespace f4m_141b31fa0

// @f4 0x141b31fd0
namespace f4m_141b31fd0 {
struct DispatchObject141b31fd0 { const void* dispatch; };
extern const char DAT_142e0e558[];
void FUN_141b2e200(DispatchObject141b31fd0* self);

DispatchObject141b31fd0* FUN_141b31fd0(DispatchObject141b31fd0* self)
{
    FUN_141b2e200(self);
    self->dispatch = DAT_142e0e558;
    return self;
}
}   // namespace f4m_141b31fd0
