// src/f4staging/f4blk_1400c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <ctype.h>
#include <string.h>

// @f4 0x1400cf140
namespace f4m_1400cf140 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESForm*, TESForm*>: tells whether two items are the same.
struct TESFormEqualFunctor {
    bool operator()(const TESForm* a, const TESForm* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_1400cf140(TESFormPtrArray& array, TESForm*& key, TESFormEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESForm**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1400cf140

// @f4 0x1400cf1a0
namespace f4m_1400cf1a0 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1400cf1a0(TESFormPtrArray& array, TESForm*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESForm**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1400cf1a0

// @f4 0x1400cf200
namespace f4m_1400cf200 {
struct Object;
struct ObjectEntry
{
    Object* object;
    void* metadata;
};

struct ObjectEntries
{
    ObjectEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    bool FUN_1400cf200(Object* const& object) const;
};

bool ObjectEntries::FUN_1400cf200(Object* const& object) const
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        if (object == entries[index].object)
            found = index;
    }
    return found != UINT32_MAX;
}
}   // namespace f4m_1400cf200

// @f4 0x1400cf250
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1400cf250 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_1400cf250(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1400cf250
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400cf310
namespace f4m_1400cf310 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_1400cf310(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1400cf310

// @f4 0x1400cf3d0
namespace f4m_1400cf3d0 {
class BGSKeyword : public TESForm
{
public:
	virtual ~BGSKeyword();
};

bool FUN_140d06bc0(void* a_stream, uint32_t* a_formID);
TESForm* FUN_140152c90(uint32_t a_formID);

bool FUN_1400cf3d0(void* a_stream, BGSKeyword** a_spell)
{
	uint32_t formID = 0;
	bool result = FUN_140d06bc0(a_stream, &formID);
	*a_spell = dynamic_cast<BGSKeyword*>(FUN_140152c90(formID));
	return result;
}
}   // namespace f4m_1400cf3d0

// @f4 0x1400cf430
namespace f4m_1400cf430 {
class BGSKeyword : public TESForm
{
public:
	virtual ~BGSKeyword();
};

bool FUN_140d06bc0(void* a_stream, uint32_t* a_formID);
TESForm* FUN_140152c90(uint32_t a_formID);

bool FUN_1400cf430(void* a_stream, BGSKeyword** a_spell)
{
	uint32_t formID = 0;
	bool result = FUN_140d06bc0(a_stream, &formID);
	*a_spell = dynamic_cast<BGSKeyword*>(FUN_140152c90(formID));
	return result;
}
}   // namespace f4m_1400cf430

// @f4 0x1400cf490
namespace f4m_1400cf490 {
// Reads a form ID from the function's variable (a_form receives the BGSProjectile it resolves to, null when it is not
// a projectile) and returns whether the read succeeded.

class TESForm  // src: RTTI
{
public:
	virtual void Unk00();

	uint64_t unk08;  // 08
};

class BGSProjectile : public TESForm  // src: RTTI
{
public:
	uint64_t unk10;  // 10
};

TESForm* FUN_140152c90(uint32_t a_formID);

struct Source1400cf490
{
	bool FUN_140d06bc0(uint32_t* a_formID);

	uint64_t unk00;  // 00
};

bool FUN_1400cf490(Source1400cf490* a_source, BGSProjectile** a_projectile)
{
	uint32_t formID = 0;
	bool ok = a_source->FUN_140d06bc0(&formID);
	*a_projectile = dynamic_cast<BGSProjectile*>(FUN_140152c90(formID));
	return ok;
}
}   // namespace f4m_1400cf490

// @f4 0x1400cf4f0
namespace f4m_1400cf4f0 {
class BGSSoundOutput : public TESForm
{
public:
	virtual ~BGSSoundOutput();
};

bool FUN_140d06bc0(void* a_stream, uint32_t* a_formID);
TESForm* FUN_140152c90(uint32_t a_formID);

bool FUN_1400cf4f0(void* a_stream, BGSSoundOutput** a_spell)
{
	uint32_t formID = 0;
	bool result = FUN_140d06bc0(a_stream, &formID);
	*a_spell = dynamic_cast<BGSSoundOutput*>(FUN_140152c90(formID));
	return result;
}
}   // namespace f4m_1400cf4f0

// @f4 0x1400cf550
namespace f4m_1400cf550 {
class BGSVoiceType : public TESForm
{
public:
	virtual ~BGSVoiceType();
};

bool FUN_140d06bc0(void* a_stream, uint32_t* a_formID);
TESForm* FUN_140152c90(uint32_t a_formID);

bool FUN_1400cf550(void* a_stream, BGSVoiceType** a_spell)
{
	uint32_t formID = 0;
	bool result = FUN_140d06bc0(a_stream, &formID);
	*a_spell = dynamic_cast<BGSVoiceType*>(FUN_140152c90(formID));
	return result;
}
}   // namespace f4m_1400cf550

// @f4 0x1400cf5b0
namespace f4m_1400cf5b0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1400cb860(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1400cbab0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_1400cf5b0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1400cb860(list, key, 0, last);
            if (found != 0) {
                FUN_1400cbab0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1400cbab0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1400cf5b0

// @f4 0x1400cf630
namespace f4m_1400cf630 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_1400cb950(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_1400cbb40(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_1400cf630(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_1400cb950(list, context, 0, last);
            if (pivot != 0)
                FUN_1400cbb40(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_1400cbb40(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1400cf630

// @f4 0x1400cf6b0
namespace f4m_1400cf6b0 {
template <unsigned N> class BSTSmallArrayHeapAllocator {};

template <class T, class Allocator>
class BSTArray
{
public:
	uint8_t storage[0x18];
	uint32_t uiSize;  // 18
};

template <class T> struct ArrayQuickSortFunctor { uint8_t unused; };

class ExtraLinkedRef
{
public:
	struct LinkedRef { uint64_t raw[2]; };
};

template <class T, class F, class A> unsigned ArrayPartitionRecursive(BSTArray<T, A>& arArray, const F& arFunctor, unsigned auiLow, unsigned auiHigh);
template <class T, class F, class A> void ArrayQuickSortRecursive(BSTArray<T, A>& arArray, const F& arFunctor, unsigned auiLow, unsigned auiHigh);

template <class T, class A> void QuickSort(BSTArray<T, A>& arArray);

// src: PC_PDB_2019 0x1400cf6b0
template <>
void QuickSort<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >(BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >& arArray)
{
	typedef ExtraLinkedRef::LinkedRef T;
	typedef BSTSmallArrayHeapAllocator<16> A;
	ArrayQuickSortFunctor<T> kFunctor = {};
	const unsigned uiSize = arArray.uiSize;
	if (uiSize > 1) {
		const unsigned uiHigh = uiSize - 1;
		if (uiHigh > 0) {
			const unsigned uiPivot = ArrayPartitionRecursive<T, ArrayQuickSortFunctor<T>, A>(arArray, kFunctor, 0, uiHigh);
			if (uiPivot > 0)
				ArrayQuickSortRecursive<T, ArrayQuickSortFunctor<T>, A>(arArray, kFunctor, 0, uiPivot - 1);
			if (uiPivot < arArray.uiSize - 1)
				ArrayQuickSortRecursive<T, ArrayQuickSortFunctor<T>, A>(arArray, kFunctor, uiPivot + 1, uiHigh);
		}
	}
}
}   // namespace f4m_1400cf6b0

// @f4 0x1400cf730
namespace f4m_1400cf730 {
// src: reasoned (a 16-byte entry keyed at 0x00)
struct Entry_1400cf730
{
    void*    key;
    uint64_t value;
};

// src: reasoned
struct List_1400cf730
{
    bool FUN_1400cf730(void* const* key);
    void FUN_1400db700(uint32_t index, uint32_t count); // removes entries

    Entry_1400cf730* data; // 0x00
    uint64_t         unk08;
    uint32_t         size; // 0x10
};

// Removes the entry with the key; returns whether there was one.
bool List_1400cf730::FUN_1400cf730(void* const* key)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (*key == data[i].key)
            index = i;
    }
    if (index != 0xFFFFFFFF)
        FUN_1400db700(index, 1);
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1400cf730

// @f4 0x1400cf7a0
namespace f4m_1400cf7a0 {
// The container this remove belongs to is not modelled by the shared headers yet.
// Its element buffer sits at 0x08 and its BSTArrayBase count at 0x18.
struct ItemArray
{
    void* unknown00;
    void** data;
    uint32_t capacity;
    uint32_t unknown14;
    BSTArrayBase base;
};

// Removes one element equal to item by moving the last element into its
// slot, then reports whether the element was present.
bool FUN_1400cf7a0(ItemArray* array, void* const& item)
{
    uint32_t size = array->base.size;
    uint32_t index = static_cast<uint32_t>(-1);

    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (array->data[i] == item)
        {
            index = i;
        }
    }

    if (index != -1)
    {
        uint32_t count = 1;
        if (size - index - 1 < count)
        {
            count = size - index - 1;
        }
        array->base.MoveItems(array->data, index, size - count, count, static_cast<uint32_t>(sizeof(void*)));
        --array->base.size;
    }

    return index != -1;
}
}   // namespace f4m_1400cf7a0

// @f4 0x1400cf840
namespace f4m_1400cf840 {
// The container this remove belongs to is not modelled by the shared headers yet.
// Its element buffer sits at 0x08 and its BSTArrayBase count at 0x18.
struct ItemArray
{
    void* unknown00;
    void** data;
    uint32_t capacity;
    uint32_t unknown14;
    BSTArrayBase base;
};

// Removes one element equal to item by moving the last element into its
// slot, then reports whether the element was present.
bool FUN_1400cf840(ItemArray* array, void* const& item)
{
    uint32_t size = array->base.size;
    uint32_t index = static_cast<uint32_t>(-1);

    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (array->data[i] == item)
        {
            index = i;
        }
    }

    if (index != -1)
    {
        uint32_t count = 1;
        if (size - index - 1 < count)
        {
            count = size - index - 1;
        }
        array->base.MoveItems(array->data, index, size - count, count, static_cast<uint32_t>(sizeof(void*)));
        --array->base.size;
    }

    return index != -1;
}
}   // namespace f4m_1400cf840

// @f4 0x1400cf8e0
namespace f4m_1400cf8e0 {
class ScrapHeap {
public:
  void *FUN_141b13f70(uint64_t aSize, uint64_t aAlignment);
  void FUN_141b14580(void *apMem);
};
class MemoryManager {
public:
  static void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

extern const char DAT_142c4e300[];
extern const char DAT_142c4c178[];

class BSString {
public:
  char *pString;
  unsigned short usLen;
  unsigned short usMaxLen;
  bool FUN_140044040(const char *apString, uint64_t auiMaxLen);
  BSString &FUN_14006e150(const char *apString);
  uint64_t FUN_14006e420() const;
  __forceinline const char *c_str() const { return pString ? pString : ""; }
  __forceinline unsigned length() const {
    if (usLen == 0xFFFF)
      return (unsigned)strlen(pString);
    return usLen;
  }
  __forceinline void SetAt(uint64_t i, char c) {
    if (pString && i < length()) {
      pString[i] = c;
      if (!c)
        usLen = (unsigned short)(i <= 0xFFFF ? i : 0xFFFF);
    }
  }
};
extern int FormatBSString(BSString *, const char *, ...);

namespace {
struct BaseNameParserFunc {
  BSString cBaseName;
  __forceinline const char *operator()(const char *apTag) {
    if (apTag && cBaseName.length() && !_stricmp(apTag, "BaseName"))
      return cBaseName.c_str();
    return 0;
  }
};
} // namespace

// src: PC_PDB_2019 0x1400cf8e0
template <class F> void ReplaceTagsWithText(BSString &aInOutText, F &arReplaceFunc) {
  if (!strchr(aInOutText.c_str(), '<'))
    return;
  unsigned size = aInOutText.length() + 1;
  char *copy = (char *)GetMemoryManager().GetThreadScrapHeap()->FUN_141b13f70(size, 8);
  strcpy_s(copy, size, aInOutText.c_str());
  aInOutText.FUN_140044040("", 0);
  char *cursor = copy;
  char *open = strchr(copy, '<');
  while (open) {
    char *close = strchr(open, '>');
    if (close) {
      *close = 0;
      char *dot = strchr(open, '.');
      if (dot && dot > close)
        dot = 0;
      char *eq = strchr(open, '=');
      if (eq && eq > close)
        eq = 0;
      if (dot) {
        *dot = 0;
        ++dot;
      }
      if (eq) {
        *eq = 0;
        ++eq;
      }
      bool capitalize = false;
      if (dot) {
        char *flag = strstr(dot, DAT_142c4e300);
        if (flag) {
          capitalize = true;
          *flag = 0;
        }
      }
      const unsigned char *text = (const unsigned char *)arReplaceFunc(open + 1);
      if (text) {
        *open = 0;
        aInOutText.FUN_14006e150(cursor);
        unsigned pos = 0;
        if (capitalize)
          pos = (unsigned)aInOutText.FUN_14006e420();
        aInOutText.FUN_14006e150((const char *)text);
        if (capitalize && *text && !isupper(*text))
          aInOutText.SetAt(pos, (char)toupper(*text));
        cursor = close + 1;
        open = strchr(cursor, '<');
        continue;
      }
      *close = '>';
      if (dot)
        dot[-1] = '.';
      if (eq)
        eq[-1] = '=';
    }
    *open = 0;
    aInOutText.FUN_14006e150(cursor);
    aInOutText.FUN_14006e150(DAT_142c4c178);
    cursor = open + 1;
    open = strchr(cursor, '<');
  }
  aInOutText.FUN_14006e150(cursor);
  GetMemoryManager().GetThreadScrapHeap()->FUN_141b14580(copy);
}

template void ReplaceTagsWithText<BaseNameParserFunc>(BSString &, BaseNameParserFunc &);
}   // namespace f4m_1400cf8e0

// @f4 0x1400cfc50
namespace f4m_1400cfc50 {
// ReplaceTagsWithText<TextPairParserFunc> (src: PDB 1.10.155, function name): copies the text into a scrap
// buffer, then rebuilds it with each <tag.member=label> replaced by what the functor gives for it ("Cap" in the member
// capitalizes the first letter of the replacement); a tag the functor does not know, and any other '<', is copied as
// it is. The functor is a class in an anonymous namespace of the game's source, so the target keeps its placeholder.
// src: f4decomp symbol map (ScrapHeap::Allocate and Deallocate, MemoryManager::GetThreadScrapHeap and
//      UpdateInitState, BSStringT::Set, QLength and operator+=)
// src: PDB 1.10.155 (MemoryManager::Instance, BSStringT's template arguments, members and member functions,
//      TextPairParserFunc and its operator(), the parameter names)

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment);
    void Deallocate(void* apMemory);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};

template <class, int> class DynamicMemoryManagementPol;
template <class, int, template <class, int> class> class BSStringT;

template <>
class BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    bool Set(const char* apString, size_t aMaxLength);
    const char* QString() const { return pString ? pString : ""; }
    size_t QByteLength() const { return sLen == 0xFFFF ? strlen(pString) : sLen; }
    size_t QByteLengthWithNull() const { return QByteLength() + 1; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    void SetLength(size_t auiLength) { sLen = static_cast<unsigned short>(auiLength <= 0xFFFF ? auiLength : 0xFFFF); }
    void SetChar(size_t auiIndex, const char& arChar)
    {
        if (pString && auiIndex < QLength())
        {
            pString[auiIndex] = arChar;
            if (arChar == 0)
                SetLength(auiIndex);
        }
    }
    BSStringT& operator+=(const char* apString);

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class TextPairParserFunc
{
public:
    // TextPairParserFunc::operator() (src: PDB 1.10.155), local to the game's ExtraDataObjects.cpp
    const char* FUN_1400d51f0(const char* apTag, const char* apSubTag, const char* apLabel);
};

void FUN_1400cfc50(BSString& aInOutText, TextPairParserFunc& arReplaceFunc)
{
    if (!strchr(aInOutText.QString(), '<'))
        return;

    unsigned int uiBufferSize = static_cast<unsigned int>(aInOutText.QByteLengthWithNull());
    char* pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
    strcpy_s(pBuffer, uiBufferSize, aInOutText.QString());
    aInOutText.Set("", 0);

    char* pText = pBuffer;
    char* pTagStart = strchr(pBuffer, '<');
    while (pTagStart)
    {
        bool bReplaced = false;
        char* pTagEnd = strchr(pTagStart, '>');
        if (pTagEnd)
        {
            *pTagEnd = 0;
            char* pMember = strchr(pTagStart, '.');
            if (pMember && pMember > pTagEnd)
                pMember = NULL;
            char* pLabel = strchr(pTagStart, '=');
            if (pLabel && pLabel > pTagEnd)
                pLabel = NULL;
            if (pMember)
                *pMember++ = 0;
            if (pLabel)
                *pLabel++ = 0;

            bool bCapitalize = false;
            if (pMember)
            {
                char* pCap = strstr(pMember, "Cap");
                if (pCap)
                {
                    bCapitalize = true;
                    *pCap = 0;
                }
            }

            const char* pReplacement = arReplaceFunc.FUN_1400d51f0(pTagStart + 1, pMember, pLabel);
            if (pReplacement)
            {
                *pTagStart = 0;
                aInOutText += pText;
                unsigned int uiStart = 0;
                if (bCapitalize)
                    uiStart = static_cast<unsigned int>(aInOutText.QLength());
                aInOutText += pReplacement;
                if (bCapitalize && *pReplacement && !isupper(static_cast<unsigned char>(*pReplacement)))
                    aInOutText.SetChar(uiStart, static_cast<char>(toupper(static_cast<unsigned char>(*pReplacement))));
                pText = pTagEnd + 1;
                bReplaced = true;
            }
            else
            {
                *pTagEnd = '>';
                if (pMember)
                    pMember[-1] = '.';
                if (pLabel)
                    pLabel[-1] = '=';
            }
        }
        if (!bReplaced)
        {
            *pTagStart = 0;
            aInOutText += pText;
            aInOutText += "<";
            pText = pTagStart + 1;
        }
        pTagStart = strchr(pText, '<');
    }
    aInOutText += pText;
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}
}   // namespace f4m_1400cfc50

// @f4 0x1400cff80
namespace f4m_1400cff80 {
struct ByteWriter_1400cff80
{
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

struct Quad_1400cff80
{
    uint32_t a, b, c, d;
};

void FUN_140d0a110(ByteWriter_1400cff80* writer, uint32_t newCapacity);

void FUN_1400cff80(ByteWriter_1400cff80* writer, const Quad_1400cff80* value)
{
    uint32_t newSize = writer->size + 16;
    if (newSize > writer->capacity)
        FUN_140d0a110(writer, newSize);
    Quad_1400cff80* dst = (Quad_1400cff80*)(writer->data + writer->size);
    *dst = *value;
    writer->size = newSize;
}
}   // namespace f4m_1400cff80

// @f4 0x1400cffe0
namespace f4m_1400cffe0 {
struct WriteBuffer
{
	void* unk00;
	uint8_t* data;
	uint32_t capacity;
	uint32_t position;
};

void FUN_140d0a110(WriteBuffer* buffer, uint32_t requiredSize);

// Appends an 8-byte value, growing the buffer first when it would not fit.
void FUN_1400cffe0(WriteBuffer* buffer, uint64_t value)
{
	uint32_t end = buffer->position + sizeof(uint64_t);
	if (end > buffer->capacity)
		FUN_140d0a110(buffer, end);
	*reinterpret_cast<uint64_t*>(buffer->data + buffer->position) = value;
	buffer->position = end;
}
}   // namespace f4m_1400cffe0
