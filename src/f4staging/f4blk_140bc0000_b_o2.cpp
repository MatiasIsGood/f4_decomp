// src/f4staging/f4blk_140bc0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140bcb190
namespace f4m_140bcb190 {
void FUN_142110390(void*, const char*, int);

void FUN_140bcb190(void* apArg1)
{
    FUN_142110390(apArg1, "BackLevel", 0xa);
    FUN_142110390(apArg1, "HolotapeActivate", 0xd);
}
}   // namespace f4m_140bcb190

// @f4 0x140bcb1d0
namespace f4m_140bcb1d0 {
char* FUN_14204c570();
void FUN_14204f6a0(char*, uint32_t, char*);
extern char DAT_145a68e50[];
extern char DAT_145a68e58[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bcb1d0(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x30));
    if (value1 != 0xA) {
        if (value1 == 0xD) {
            char* result3 = FUN_14204c570();
            FUN_14204f6a0(result3, 6, DAT_145a68e58);
        }
        return;
    }
    char* result2 = FUN_14204c570();
    FUN_14204f6a0(result2, 6, DAT_145a68e50);
}
}   // namespace f4m_140bcb1d0

// @f4 0x140bcb4e0
namespace f4m_140bcb4e0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140bcb4e0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140bcb4e0

// @f4 0x140bcb510
namespace f4m_140bcb510 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140bcb510(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140bcb510

// @f4 0x140bcb530
namespace f4m_140bcb530 {
struct Player140bcb530 {
    char pad000[0xe0];
    void* current;   // e0
};

struct Manager140bcb530 {
    char pad000[0xa40];
    void* handler;   // a40
};

extern Player140bcb530* DAT_145a68e40;
extern void* DAT_145a68d48;
extern Manager140bcb530* DAT_145aa4388;
void* FUN_14056eb10(void* handler);

void* FUN_140bcb530()
{
    if (DAT_145a68e40)
        return DAT_145a68e40->current;
    void* v = DAT_145a68d48;
    if (v)
        return v;
    void* h = DAT_145aa4388->handler;
    if (h)
        return FUN_14056eb10(h);
    return 0;
}
}   // namespace f4m_140bcb530

// @f4 0x140bcb580
namespace f4m_140bcb580 {
extern unsigned int DAT_145a68f30;

struct Pair0bcb {
    int k;
    int v;
};

extern Pair0bcb DAT_145a68f10[4];

int __fastcall fn_140bcb580(int x) {
    if (!(DAT_145a68f30 & 1)) {
        DAT_145a68f30 |= 1;
        DAT_145a68f10[0].k = 2;
        DAT_145a68f10[0].v = 3;
        DAT_145a68f10[1].k = 3;
        DAT_145a68f10[1].v = 4;
        DAT_145a68f10[2].k = 4;
        DAT_145a68f10[2].v = 5;
        DAT_145a68f10[3].k = 5;
        DAT_145a68f10[3].v = 6;
    }
    for (unsigned int i = 0; i < 4; ++i) {
        if (x == DAT_145a68f10[i].k) {
            return DAT_145a68f10[i].v;
        }
    }
    return -1;
}
}   // namespace f4m_140bcb580

// @f4 0x140bcb6b0
namespace f4m_140bcb6b0 {
extern __int64 DAT_145a68e40;
__int64 FUN_1400892e0(__int64);
__int64 FUN_1400c0c70(__int64, __int64);
void FUN_140bcb610();

__int64 FUN_140bcb6b0(__int64 value)
{
    FUN_140bcb610();
    __int64 result = DAT_145a68e40;
    if (result != 0) {
        result = FUN_1400892e0(*(__int64*)((char*)result + 0x100));
        if (result != 0) {
            return FUN_1400c0c70(result, value);
        }
    }
    return result;
}
}   // namespace f4m_140bcb6b0

// @f4 0x140bcb700
namespace f4m_140bcb700 {
// Returns the game setting object.  src: traced callee
extern "C" uint32_t FUN_1403080b0(void* pFirst, void* pSecond);

// Clamps the slot index.  src: symbol (?GetClampedSlot@@YAII_N@Z)
uint32_t GetClampedSlot(uint32_t uSlot, bool bFlag);

// The first global object.  src: data in the executable
extern "C" void* DAT_145a68c38;
// The second global object.  src: data in the executable
extern "C" void* DAT_145a68e40;

// The object holding the flag word.  src: reasoned name
struct FlagObject {
    uint8_t m_pad00[0x14];
    volatile uint32_t m_uFlags14;   // +0x14
};

// Returns the clamped slot for the current setting.  src: reasoned name
//
// The flag word is volatile, so it keeps the game's 32-bit `mov ebx, [rdx+0x14]`
// plus byte-wide `and bl, 1` instead of cl's narrowed `movzx ebx, byte [...]`.
// Both globals are hoisted into locals first so the loads stay in the game's
// order (rdx, then rcx, then ebx).
uint32_t FUN_140bcb700()
{
    void* pFirst = DAT_145a68c38;
    void* pSecond = DAT_145a68e40;

    FlagObject* pObject = (FlagObject*)pSecond;
    bool bFlag = (pObject->m_uFlags14 & 1) != 0;

    uint32_t uSlot = FUN_1403080b0(pFirst, pSecond);

    return GetClampedSlot(uSlot, bFlag);
}
}   // namespace f4m_140bcb700

// @f4 0x140bcb740
namespace f4m_140bcb740 {
extern char DAT_145a68c40[0x104];
extern char DAT_142d26d80[];
extern char* DAT_143730b20;
extern char* DAT_143731bd0;
extern unsigned __int64 DAT_145a68f38;
extern void* DAT_145a68c38;
extern void* DAT_145a68e40;

int BSsprintf(char* buffer, size_t size, char const* format, ...);

enum LOCK_LEVEL
{
    LOCK_LEVEL_NONE = 0,
    LOCK_LEVEL_ADVANCED = 1
};

class TESObjectREFR
{
public:
    char pad00[0x14];
    unsigned int flags;
    unsigned int GetFlags() const { return flags; }
};

class BGSTerminal
{
public:
    LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR* ref);
};

namespace GamePlayFormulas
{
    unsigned int GetHackingWordLength(LOCK_LEVEL level, bool advanced);
}

inline unsigned __int64 GetPwdPos()
{
    return DAT_145a68f38;
}

namespace TerminalMenuUtils
{
    char const* GetLoginScreenText();
}

// src: PC_PDB_2019 0x140bcb740
char const* TerminalMenuUtils::GetLoginScreenText()
{
    char* text = DAT_145a68c40;
    if (!DAT_145a68c40[0]) {
        BSsprintf(text, 0x104, DAT_142d26d80, DAT_143731bd0, DAT_143730b20);
        _strupr_s(text, 0x104);
        DAT_145a68f38 = strlen(text) - 1;
    }
    TESObjectREFR* ref = (TESObjectREFR*)DAT_145a68e40;
    BGSTerminal* terminal = (BGSTerminal*)DAT_145a68c38;
    bool advanced = (ref->GetFlags() & 1) != 0;
    unsigned int count = GamePlayFormulas::GetHackingWordLength(terminal->GetHackDifficultyLockLevel(ref), advanced);
    unsigned __int64 pos = GetPwdPos();
    memset(text + pos, '*', count);
    text[GetPwdPos() + count] = 0;
    return text;
}
}   // namespace f4m_140bcb740

// @f4 0x140bcb980
namespace f4m_140bcb980 {
void FUN_140097c20(char*, char*, char*);
char* FUN_14008acc0(char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bcb980(char* arg0, char* arg1)
{
    uint64_t out1;
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x1A));
        if (value2 == 0x32) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            *reinterpret_cast<char**>(value3) = value1;
            char* value4 = *reinterpret_cast<char**>((arg1 + 0x8));
            char* value5 = *reinterpret_cast<char**>((arg0 + 0x10));
            char* value6 = *reinterpret_cast<char**>((value4 + 0x18));
            char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
            FUN_140097c20(value6, value7, value5);
            char* value9 = *reinterpret_cast<char**>((arg1 + 0x8));
            char* value10 = *reinterpret_cast<char**>((value9 + 0x18));
            char* result11 = FUN_14008acc0(value10, &out1);
            char* value12 = *reinterpret_cast<char**>((arg0 + 0x18));
            uint32_t value13 = *reinterpret_cast<uint32_t*>(result11);
            *reinterpret_cast<uint32_t*>(value12) = value13;
        }
    }
    return 0;
}
}   // namespace f4m_140bcb980

// @f4 0x140bcb9f0
namespace f4m_140bcb9f0 {
void FUN_140bcb820(uint32_t* first, uint32_t* second, uint8_t* third);

// Calls the worker with three scratch values, the first zeroed.
void FUN_140bcb9f0()
{
    uint32_t first = 0;
    uint32_t second;
    uint8_t third;
    FUN_140bcb820(&first, &second, &third);
}
}   // namespace f4m_140bcb9f0

// @f4 0x140bcba20
namespace f4m_140bcba20 {
// src: PC_PDB_2019 0x140bcba20 (declaration types; members are read and written at byte offsets)

class TESObjectCONT;

class TESBoundObject140bcba20 {
public:
    uint8_t unk00[0x10];
};

class TESFurniture : public TESBoundObject140bcba20 {
public:
    TESObjectCONT* GetContainer() const;
};

class TESObjectREFR140bcba20 {
public:
    uint8_t unk00[0xe0];
    TESBoundObject140bcba20* objectReference;  // E0: base object

    TESBoundObject140bcba20* GetObjectReference() const { return objectReference; }
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern NiPointer<TESObjectREFR140bcba20> DAT_145a68e40;  // the terminal reference

namespace TerminalMenuUtils {
    bool HasHolotapeSlot();
}

bool TerminalMenuUtils::HasHolotapeSlot()
{
    return DAT_145a68e40 && static_cast<const TESFurniture*>(DAT_145a68e40->GetObjectReference())->GetContainer();
}
}   // namespace f4m_140bcba20

// @f4 0x140bcba60
namespace f4m_140bcba60 {
extern void* DAT_1458d0ac8;
extern void* DAT_145a68e48;

void* FUN_14204c570();
void FUN_14204cb90(void*, void*, int);
void FUN_142107210(void*);
void FUN_14210ebf0(void*);

void FUN_140bcba60(void* object)
{
    if (object != 0) {
        FUN_14210ebf0(object);
    }
    if (DAT_145a68e48 != 0) {
        FUN_142107210(DAT_145a68e48);
    }
    DAT_145a68e48 = object;
    void* value = DAT_1458d0ac8;
    FUN_14204cb90(value, FUN_14204c570(), 3);
}
}   // namespace f4m_140bcba60

// @f4 0x140bcbac0
namespace f4m_140bcbac0 {
extern "C" void* DAT_145a68e48;
extern "C" void* DAT_1458d0ac8;
extern "C" void* FUN_14204c570();
extern "C" void FUN_14204cb90(void* self, void* arg, int flag);

extern "C" void FUN_140bcbac0(void* param)
{
    if (DAT_145a68e48 == param) {
        void* rbx = DAT_1458d0ac8;
        void* rax = FUN_14204c570();
        FUN_14204cb90(rbx, rax, 1);
    }
}
}   // namespace f4m_140bcbac0

// @f4 0x140bcbb10
namespace f4m_140bcbb10 {
uint32_t FUN_141b12c80(uint32_t limit);

// An array of pointers, laid out as the engine's dynamic array.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void*& operator[](uint32_t index) { return static_cast<void**>(data)[index]; }
};

struct Owner {
    void FUN_140bcbb10();

    void* unk00;
    PointerArray items;
};

// Shuffles the items: each one changes places with one picked by the number routine.
void Owner::FUN_140bcbb10()
{
    for (uint32_t i = 0; i < items.size; ++i) {
        uint32_t other = FUN_141b12c80(items.size);
        if (i != other) {
            void*& first = items[i];
            void*& second = items[other];
            void* saved = first;
            first = second;
            second = saved;
        }
    }
}
}   // namespace f4m_140bcbb10

// @f4 0x140bcbb70
namespace f4m_140bcbb70 {
// Recomputes a count from the player's perks: starts from the default (DAT_142c4b1b4), lets entry point 0x7e adjust
// it for the perk owner in DAT_145aa4388 (FUN_140560d00), and stores it clamped to 1..5 in DAT_143782940. Real
// names unknown.

struct Actor140bcbb70;
extern const float DAT_142c4b1b4;
extern Actor140bcbb70* DAT_145aa4388;
extern uint32_t DAT_143782940;
void FUN_140560d00(uint32_t entryPoint, Actor140bcbb70* perkOwner, float* value);

void UpdateCount140bcbb70()
{
    float value = DAT_142c4b1b4;
    FUN_140560d00(0x7e, DAT_145aa4388, &value);
    uint32_t count = (uint32_t)value;
    count = count > 5 ? 5 : count;
    DAT_143782940 = count < 1 ? 1 : count;
}
}   // namespace f4m_140bcbb70

// @f4 0x140bcbbd0
namespace f4m_140bcbbd0 {
class Actor;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
class MemoryManager {
public:
  void *Allocate(size_t aSize, unsigned int auiAlignment, bool abAlignmentRequired);
  void Deallocate(void *apMem, bool abAlignmentRequired);
};
template <class T, int N> class DynamicMemoryManagementPol {
protected:
  size_t Allocate(size_t count, T *&buffer) {
    if (count > static_cast<size_t>(N))
      count = static_cast<size_t>(N);
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    buffer = static_cast<T *>(reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Allocate(count * sizeof(T), 0, false));
    return buffer ? count : 0;
  }
  void Deallocate(T *&buffer) {
    T *allocation = buffer;
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(allocation, false);
    buffer = 0;
  }
};
template <class T, int N, template <class, int> class Policy> class BSStringT : public Policy<T, N> {
public:
  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  bool Set(const T *apString, unsigned __int64 auiMaxLen = 0) {
    size_t length = apString ? strlen(apString) : 0;
    size_t required = (auiMaxLen ? auiMaxLen : length) + 1;
    T *old = pString;
    if (required > sMaxLen) {
      size_t capacity = this->Allocate(required, pString);
      sMaxLen = static_cast<unsigned short>(capacity <= 65535 ? capacity : 65535);
      if (required > sMaxLen)
        required = sMaxLen;
    }
    if (required <= length)
      length = required - 1;
    if (pString) {
      if (apString && sMaxLen) {
        size_t bound = length > sMaxLen ? sMaxLen : length;
        if (apString + length > pString && pString + bound > apString)
          memmove_s(pString, bound, apString, length);
        else
          memcpy_s(pString, bound, apString, length);
        pString[length] = 0;
        sLen = static_cast<unsigned short>(length > 65535 ? 65535 : length);
      } else {
        if (!apString) {
          if (required) {
            *pString = 0;
            sLen = 0;
          } else {
            sLen = 0;
            sMaxLen = 0;
            pString = 0;
          }
        } else
          sLen = 0;
      }
      if (old != pString && old)
        this->Deallocate(old);
    }
    return length != 0;
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class BSFixedStringCS {
public:
  ~BSFixedStringCS();
  const char *pData;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void clear() {
    if (data) {
      T *p = static_cast<T *>(data);
      unsigned int n = size;
      for (unsigned int i = 0; i < n; ++i)
        p[i].~T();
      Deallocate();
      size = 0;
    }
  }
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT { kModHackingGuesses = 0x7e };
  static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor *apPerkOwner, ...);
};
template <class T> inline T Min(T a, T b) { return a > b ? b : a; }
template <class T> inline T Max(T a, T b) { return a < b ? b : a; }
namespace HackingGame {
struct GameWord {
  BSFixedStringCS Text;
  unsigned int uiPosition;
  bool bRemoved;
};
void Reset();
}
extern BSTArray<HackingGame::GameWord> DAT_145a68e98;
extern BSTArray<unsigned int> DAT_145a68eb0;
extern BSTArray<unsigned int> DAT_145a68ec8;
extern BSString DAT_145a68ee0;
extern unsigned int DAT_145a68d50, DAT_145a68d54;
extern int DAT_14378290c, DAT_143782938, DAT_14378293c;
extern unsigned int DAT_143782940;
extern unsigned __int64 DAT_145a68d58;
extern unsigned char DAT_145a68d46;
extern Actor *DAT_145aa4388;
extern const float DAT_142c4b1b4;
// src: PC_PDB_2019 0x140bcbbd0
void HackingGame::Reset() {
  DAT_145a68e98.clear();
  DAT_145a68eb0.clear();
  DAT_145a68ec8.clear();
  DAT_145a68ee0.Set(0, 624);
  DAT_145a68d50 = 0;
  DAT_145a68d54 = 0;
  float fGuesses = DAT_142c4b1b4;
  DAT_14378290c = -1;
  DAT_143782938 = -1;
  DAT_14378293c = -1;
  BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModHackingGuesses, DAT_145aa4388, &fGuesses);
  DAT_145a68d58 = 0;
  DAT_145a68d46 = 0;
  DAT_143782940 = Max(Min((unsigned int)fGuesses, 5u), 1u);
}
}   // namespace f4m_140bcbbd0
