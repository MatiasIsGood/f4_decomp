// src/f4staging/f4blk_140320000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x14032f090
namespace f4m_14032f090 {
int FUN_141b42170(void* candidate);

// Selects one of the two 64-byte records behind the header; request 1 falls
// back to the first record when its candidate is unavailable.
void* FUN_14032f090(char* self, int which)
{
    int index = which;

    if (index == 1) {
        if (FUN_141b42170(self + 0x98) == 0) {
            index = 0;
        }
    }

    return self + 0x50 + static_cast<long long>(index) * 64;
}
}   // namespace f4m_14032f090

// @f4 0x14032f0e0
namespace f4m_14032f0e0 {
struct ModelName {
    const char* text;
};

struct ModelSlot {
    const void* dispatch;
    ModelName name;
    uint64_t modelData[6];
};

uint32_t FUN_141b42170(const ModelName*);

struct ModelOwner {
    uint8_t formData[0x150];
    ModelSlot models[2];

    ModelSlot* FUN_14032f0e0(int32_t index);
};

ModelSlot* ModelOwner::FUN_14032f0e0(int32_t index)
{
    if (index == 1 && !FUN_141b42170(&models[1].name)) {
        index = 0;
    }
    return &models[index];
}
}   // namespace f4m_14032f0e0

// @f4 0x14032f130
namespace f4m_14032f130 {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

extern "C" uint32_t FUN_141b42170(const void* str);
extern const char DAT_142c4bb83[];

struct BGSModelMaterialSwapVtbl
{
    char pad00[0x38];
    const char* (*getModel)(void*);
};

struct BGSModelMaterialSwap
{
    BGSModelMaterialSwapVtbl* vtbl;
    char pad08[0x38];
};

struct TESObject
{
    char pad00[0x20];
};

struct TESRaceForm
{
    char pad00[0x10];
};

struct BGSBipedObjectForm
{
    char pad00[0x10];
};

struct TESObjectARMA : TESObject, TESRaceForm, BGSBipedObjectForm
{
    char pad40[0x10];
    BGSModelMaterialSwap bipedModel[3];

    const char* GetBipedModel(SEX aeSex);
};

// src: PC_PDB_2019 0x14032f130
const char* TESObjectARMA::GetBipedModel(SEX aeSex)
{
    int index = (int)aeSex;
    if (aeSex == SEX_FEMALE)
    {
        uint32_t length = FUN_141b42170((const uint8_t*)this + 0x98);
        if (length == 0)
            index = 0;
    }

    BGSModelMaterialSwap* model = (BGSModelMaterialSwap*)((uint8_t*)this + 0x50 + ((uint64_t)index << 6));
    if (model != 0)
        return model->vtbl->getModel(model);
    return DAT_142c4bb83;
}
}   // namespace f4m_14032f130

// @f4 0x14032f190
namespace f4m_14032f190 {
int FUN_141b42170(void* entry);

void* FUN_14032f190(uint8_t* base, int index)
{
    int slot = index;
    int zero = 0;
    void* result = 0;

    if (index == 1)
    {
        if (!FUN_141b42170(base + 0x118))
            slot = zero;
    }

    int64_t offset = (int64_t)slot << 6;
    if (FUN_141b42170(base + 0xd8 + offset))
        result = base + 0xd0 + offset;

    return result;
}
}   // namespace f4m_14032f190

// @f4 0x14032f210
namespace f4m_14032f210 {
// The element's vtable; slot 8 is at +0x40.  src: reasoned name
struct ElementVtbl {
    void* m_pad000[8];
    void (*Apply)(void* pSelf, void* pArg);   // +0x40
};

// One 64-byte element.  src: reasoned name
struct Element {
    ElementVtbl* m_pVTable;   // +0x00
    uint8_t m_pad008[0x38];
};

// The object holding the element array at +0x50.  src: reasoned name
struct ElementOwner {
    uint8_t m_pad000[0x50];
    Element m_elements[1];
};

// The follow-up call.  src: traced callee
extern "C" void FUN_14032f260(void* pSelf, int index, bool bFlag);

// Applies the element handler and then the follow-up.  src: reasoned name
void FUN_14032f210(ElementOwner* self, int index, void* pArg)
{
    Element* pElement = &self->m_elements[index];
    pElement->m_pVTable->Apply(pElement, pArg);
    FUN_14032f260(self, index, true);
}
}   // namespace f4m_14032f210

// @f4 0x14032f260
namespace f4m_14032f260 {
// 260-character formatting buffer. FormatFixedString260 writes the formatted
// text into it and leaves the resulting character pointer in "text".
class FixedStringBuffer260
{
public:
    FixedStringBuffer260() : text(0), length(0) {}
    char buffer[260];   // +0x000
    char* text;         // +0x108
    uint32_t length;    // +0x110
};

namespace BSResource
{
    struct ID
    {
        ID(const char* name);
        int8_t unk_00[0x10];
    };

    class IEntryDB
    {
    public:
        bool ExistsIn(const ID& id) const;
    };
}

class TESNPC
{
public:
    static void GetChargenModelName(char* buffer, unsigned int size, const char* model, bool unk);
};

int FormatFixedString260(FixedStringBuffer260* out, const char* format, ...);

extern BSResource::IEntryDB* DAT_1458cd0a0;

// Model data stored once per gender slot.
class TESModel
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual const char* GetModelName();
    uint8_t unk_08[0x24];
    uint8_t flags;      // +0x2c
    uint8_t unk_2d[0x13];
};

// Model swap slot paired with each model, also one per gender.
class TESModelSwap
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_18();
    virtual void Unk_10();
    virtual void Unk_20() throw();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void SetModelName(const char* name);
    uint8_t unk_08[0x38];
};

class TESObjectARMA
{
public:
    uint8_t unk_00[0x50];
    TESModel models[2];       // +0x50
    TESModelSwap swaps[2];    // +0xd0
};

void FUN_14032f260(TESObjectARMA* self, int index, bool useChargen)
{
    TESModel* model = &self->models[index];
    const char* source = model->GetModelName();
    if (!source || !*source)
        return;

    char name[260] = {0};
    bool exists = model->flags & 1;
    if (useChargen)
    {
        FixedStringBuffer260 path;
        if (name[0] == 0)
            TESNPC::GetChargenModelName(name, 260, source, false);
        FormatFixedString260(&path, "Meshes\\%s", name);
        const char* pathText = path.text;
        if (pathText == 0) pathText = "";
        BSResource::IEntryDB* db = DAT_1458cd0a0;
        exists = db->ExistsIn(BSResource::ID(pathText));
    }

    if (exists != false)
    {
        if (!name[0])
            TESNPC::GetChargenModelName(name, 260, source, false);
        self->swaps[index].SetModelName(name);
        model->flags |= 1;
    }
    else
    {
        self->swaps[index].SetModelName("");
        model->flags &= ~1;
    }
}
}   // namespace f4m_14032f260

// @f4 0x14032f3b0
namespace f4m_14032f3b0 {
class BSFixedString {
public:
  const void *pData;
  BSFixedString(const char *) throw();
  ~BSFixedString() throw();
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(float a, float b, float c) {
    x = a;
    y = b;
    z = c;
  }
  explicit NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  bool nearlyEqual(const NiPoint3A &other) const {
    __m128 difference = _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
    __m128 magnitude =
        _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), difference), difference);
    return (_mm_movemask_ps(_mm_cmple_ps(magnitude, _mm_set1_ps(0.0001f))) &
            7) == 7;
  }
};
extern NiPoint3 DAT_145c08da0;
extern const char DAT_142c4bb83[];
template <int N> class BSStaticStringT {
public:
  char storage[N];
  char *pString;
  unsigned short sLen, sMaxLen;
  BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
  const char *c_str() const { return pString ? pString : DAT_142c4bb83; }
};
namespace BSResource {
class NameContext {
public:
  char cBuff[260];
  const char *pName;
};
} // namespace BSResource
namespace BSModelDB {
class NameContext : public BSResource::NameContext {
public:
  NameContext(const char *) throw();
  ~NameContext() throw();
};
} // namespace BSModelDB
namespace Json {
enum ValueType { nullValue };
class Value {
public:
  void *value_;
  unsigned type_;
  void *comments_;
  size_t start_, limit_;
  Value(ValueType) throw();
  ~Value() throw();
  unsigned size() const throw();
  Value &operator[](unsigned) throw();
  const Value &operator[](const char *) const throw();
  const char *asCString() const throw();
  float asFloat() const throw();
};
} // namespace Json
bool ReadJSONFile(const char *, Json::Value &) throw();
int FormatTextBuffer(char *, size_t, const char *, ...) throw();
extern bool FUN_141b458a0(const char *, BSStaticStringT<260> &,
                          BSStaticStringT<260> &) throw();
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *) throw();
extern void FUN_141b0f2e0(MemoryManager *, void *, bool) throw();
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool) throw();
static inline MemoryManager *memoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
extern char DAT_1436e408c;
struct ScaleKernel;
struct NoOpPreviousValue {};
extern void FUN_1400ab530(ScaleKernel *) throw();
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned) throw();
extern bool FUN_14032fd40(ScaleKernel *, void *, unsigned,
                          const BSFixedString &, const NiPoint3 &,
                          NoOpPreviousValue &) throw();
extern void FUN_1403306e0(ScaleKernel *) throw();
struct ScaleKernel {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  void *sentinel, *allocator, *entries;
  ScaleKernel()
      : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_1436e408c),
        entries(0) {}
  void Set(const BSFixedString &key, const NiPoint3 &point) {
    unsigned hash;
    NoOpPreviousValue previous;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
    unsigned bucketHash = hash;
    while (!FUN_14032fd40(this, entries, bucketHash, key, point, previous))
      FUN_1403306e0(this);
  }
};
class ScaleMap {
public:
  void *policy;
  ScaleKernel kernel;
  __forceinline void *operator new(size_t n) throw() {
    return FUN_141b0efd0(memoryManager(), n, 0, false);
  }
  void operator delete(void *p) throw() {
    FUN_141b0f2e0(memoryManager(), p, false);
  }
  ~ScaleMap() { FUN_1400ab530(&kernel); }
};
class BGSModelMaterialSwap {
public:
  struct Methods {
    void *base[7];
    const char *(*GetModel)(BGSModelMaterialSwap *);
  } *methods;
  char modelData[56];
};
enum SEX { male, female };
class TESObjectARMA {
public:
  char formData[80];
  BGSModelMaterialSwap bipedModel[2];
  char otherModels[328];
  ScaleMap *pScaleModifiers[2];
  bool ImportBoneScaleModifiers(SEX, bool);
};
// src: PC_PDB_2019 0x14032f3b0
bool TESObjectARMA::ImportBoneScaleModifiers(SEX aeSex, bool aClearIfNotFound) {
  if (aClearIfNotFound && pScaleModifiers[aeSex]) {
    delete pScaleModifiers[aeSex];
    pScaleModifiers[aeSex] = 0;
  }
  bool imported = false;
  BGSModelMaterialSwap &model = bipedModel[aeSex];
  const char *name = model.methods->GetModel(&model);
  if (name && *name) {
    BSStaticStringT<260> cbuf, cext;
    FUN_141b458a0(name, cbuf, cext);
    BSModelDB::NameContext ctx(cbuf.c_str());
    char cpath[260];
    FormatTextBuffer(cpath, sizeof(cpath), "%s.sclp", ctx.pName);
    Json::Value kroot(Json::nullValue);
    if (ReadJSONFile(cpath, kroot) && kroot.size()) {
      delete pScaleModifiers[aeSex];
      pScaleModifiers[aeSex] = new ScaleMap;
      unsigned count = kroot.size();
      for (unsigned i = 0; i < count; ++i) {
        const Json::Value &entry = kroot[i];
        BSFixedString cbone(entry["Name"].asCString());
        const Json::Value &scale = entry["Scale"];
        NiPoint3A kvec(scale["x"].asFloat() - 1.0f, scale["y"].asFloat() - 1.0f,
                       scale["z"].asFloat() - 1.0f);
        if (!kvec.nearlyEqual(NiPoint3A(DAT_145c08da0)))
          pScaleModifiers[aeSex]->kernel.Set(cbone, kvec);
        imported = true;
      }
    }
  }
  return imported;
}
}   // namespace f4m_14032f3b0

// @f4 0x14032f810
namespace f4m_14032f810 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
bool FUN_140137540(const char* path);

struct Slot_14032f810 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual const char* GetName();
    char pad[0x38];
};

struct Owner_14032f810 {
    char pad0[0x42];
    uint8_t counts[2];
    char pad1[0x50 - 0x44];
    Slot_14032f810 slots[2];

    void FUN_14032f810();
};

void Owner_14032f810::FUN_14032f810()
{
    for (int i = 0; i < 2; ++i) {
        int idx = i & 1;
        uint8_t count = 0;
        const char* name = slots[idx].GetName();
        if (name && *name) {
            size_t len = strlen(name);
            if (name[len - 6] == '_') {
                char buf[260];
                FormatTextBuffer(buf, 260, "%s\\%s", "Meshes", name);
                size_t n = strlen(buf);
                for (count = 0; count <= 9; ++count) {
                    buf[n - 5] = (char)('0' + count);
                    if (!FUN_140137540(buf))
                        break;
                }
            }
        }
        counts[idx] = count;
    }
}
}   // namespace f4m_14032f810

// @f4 0x14032f910
namespace f4m_14032f910 {
void* FUN_1404b09c0(void* entry);

class Owner {
public:
    void* FUN_14032f910(int index);
};

void* Owner::FUN_14032f910(int index)
{
    void* entry = ((void**)((uint8_t*)this + 0x1e0))[index];
    if (entry != nullptr)
    {
        return FUN_1404b09c0(entry);
    }
    return nullptr;
}
}   // namespace f4m_14032f910

// @f4 0x14032f930
namespace f4m_14032f930 {
struct Object;
struct Arg2;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Arg2
{
	unsigned __int64 u0;
};



Object* FUN_14032f930(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	apThis->u0 = auiArg1;
	apThis->u8 = apArg2->u0;
	return apThis;
}
}   // namespace f4m_14032f930

// @f4 0x14032f950
namespace f4m_14032f950 {
// TESNPC::GetChargenModelName  // src: PDB 1.10.155
void FUN_1405b31a0(char* nameBuffer, unsigned int bufferSize, char* modelName, bool useDefault);

// <lambda_5bbfc2ca2213cd11744c5fe683b51275>::operator()  // src: PDB 1.10.155
// Fills the chargen model name buffer when it is empty and returns it.
char* FUN_14032f950(char** capture)
{
    char* nameBuffer = capture[0];
    if (*nameBuffer == 0)
        FUN_1405b31a0(nameBuffer, 0x104u, capture[1], false);
    return capture[0];
}
}   // namespace f4m_14032f950

// @f4 0x14032f9a0
namespace f4m_14032f9a0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14032f9a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14032f9a0

// @f4 0x14032fa20
namespace f4m_14032fa20 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14032fa20(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14032fa20

// @f4 0x14032faa0
namespace f4m_14032faa0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14032faa0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14032faa0

// @f4 0x14032fb30
namespace f4m_14032fb30 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14032fb30(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14032fb30

// @f4 0x14032fb50
namespace f4m_14032fb50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14032fb50(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14032fb50

// @f4 0x14032fbc0
namespace f4m_14032fbc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14032fbc0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14032fbc0

// @f4 0x14032fc10
namespace f4m_14032fc10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14032fc10(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14032fc10

// @f4 0x14032fc70
namespace f4m_14032fc70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14032fc70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14032fc70

// @f4 0x14032fcc0
namespace f4m_14032fcc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14032fcc0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14032fcc0

// @f4 0x14032fec0
namespace f4m_14032fec0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1403306e0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14032fd40(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14032fec0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14032fd40(table, table->entries, keyHash, key, value, extra)) {
        FUN_1403306e0(table);
    }
}
}   // namespace f4m_14032fec0

// @f4 0x14032ff60
namespace f4m_14032ff60 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14032ff60(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14032ff60
